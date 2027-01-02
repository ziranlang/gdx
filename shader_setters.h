#ifndef GDX_SHADER_SETTERS_H
#define GDX_SHADER_SETTERS_H

/* The setters of DefaultShader. Each one copies a value of the camera, the
 * renderable or its attributes to the uniform that it is registered for. */
enum {
  SET_NONE,
  SET_CAMERA_MATRIX,
  SET_CAMERA_POSITION,
  SET_CAMERA_VECTOR,
  SET_NEAR_FAR,
  SET_WORLD,
  SET_CAMERA_WORLD,
  SET_NORMALS,
  SET_BONES,
  SET_SHININESS,
  SET_COLOR,
  SET_TEXTURE,
  SET_REGION,
  SET_AMBIENT,
  SET_CUBEMAP
};

typedef struct {
  const char *name;
  int op;
  const char *key;
} ShaderSetter;

static const ShaderSetter shader_setters[] = {
    {"projTrans", SET_CAMERA_MATRIX, "projection"},
    {"viewTrans", SET_CAMERA_MATRIX, "view"},
    {"projViewTrans", SET_CAMERA_MATRIX, "combined"},
    {"cameraPosition", SET_CAMERA_POSITION, NULL},
    {"cameraDirection", SET_CAMERA_VECTOR, "direction"},
    {"cameraUp", SET_CAMERA_VECTOR, "up"},
    {"cameraNearFar", SET_NEAR_FAR, NULL},
    {"worldTrans", SET_WORLD, NULL},
    {"viewWorldTrans", SET_CAMERA_WORLD, "view"},
    {"projViewWorldTrans", SET_CAMERA_WORLD, "combined"},
    {"normalMatrix", SET_NORMALS, NULL},
    {"shininess", SET_SHININESS, "Shininess"},
    {"diffuseColor", SET_COLOR, "Diffuse"},
    {"diffuseTexture", SET_TEXTURE, "Diffuse"},
    {"diffuseUVTransform", SET_REGION, "Diffuse"},
    {"specularColor", SET_COLOR, "Specular"},
    {"specularTexture", SET_TEXTURE, "Specular"},
    {"specularUVTransform", SET_REGION, "Specular"},
    {"emissiveColor", SET_COLOR, "Emissive"},
    {"emissiveTexture", SET_TEXTURE, "Emissive"},
    {"emissiveUVTransform", SET_REGION, "Emissive"},
    {"reflectionColor", SET_COLOR, "Reflection"},
    {"reflectionTexture", SET_TEXTURE, "Reflection"},
    {"reflectionUVTransform", SET_REGION, "Reflection"},
    {"normalTexture", SET_TEXTURE, "Normal"},
    {"normalUVTransform", SET_REGION, "Normal"},
    {"ambientTexture", SET_TEXTURE, "Ambient"},
    {"ambientUVTransform", SET_REGION, "Ambient"},
    {"environmentCubemap", SET_CUBEMAP, NULL}};

static zx_value setter_global(zx_value global, zx_value args) {
  return global;
}

/* GlobalSetter and LocalSetter are bases: an app assigns its own set(). */
static zx_value setter_base(zx_value global, zx_value args) {
  zx_value self = zxv_record("isGlobal", zxv_bind(setter_global, global));
  gdx_implement(self, SHADERS "BaseShader.Setter");
  return gdx_identify(self, zxv_truth(global) ? SHADERS "BaseShader.GlobalSetter"
                                              : SHADERS "BaseShader.LocalSetter");
}

static zx_value texture_type(const char *name) {
  return u_get(zxv_import("./records.c", "TextureAttribute"), name);
}

static zx_value color_type(const char *name) {
  return u_get(zxv_import("./records.c", "ColorAttribute"), name);
}

static zx_value float_type(const char *name) {
  return u_get(zxv_import("./records.c", "FloatAttribute"), name);
}

static zx_value cubemap_type(void) {
  return u_get(zxv_import("./records.c", "CubemapAttribute"), "EnvironmentMap");
}

static zx_value blending_type(void) {
  return u_get(zxv_import("./records.c", "BlendingAttribute"), "Type");
}

/* kind: 0 directional, 1 point, 2 spot. */
static zx_value light_type(int kind) {
  return u_get(kind == 0   ? zxv_import("./records.c", "DirectionalLightsAttribute")
               : kind == 1 ? zxv_import("./records.c", "PointLightsAttribute")
                           : zxv_import("./records.c", "SpotLightsAttribute"),
               "Type");
}

static zx_value draw_lights(zx_value attributes, int kind) {
  zx_value held = attribute_value(attributes, light_type(kind));
  return u_is_null(held) ? held : u_get(held, "lights");
}

static zx_value setter_attribute(zx_value combined, zx_value type) {
  return draw_need(attribute_value(draw_need(combined), type));
}

static void setter_bones(zx_value setter, zx_value shader, int id,
                         zx_value renderable) {
  zx_value data = u_get(setter, "bones"), bones = u_get(draw_need(renderable), "bones");
  int count = u_is_null(bones) ? 0 : zxv_length(bones), size = zxv_length(data);
  for (int i = 0; i < size; i += 16) {
    zx_value bone = i / 16 < count ? u_at(bones, i / 16) : zxv_null();
    zx_value values = u_is_null(bone) ? bone : u_get(bone, "val");
    for (int k = 0; k < 16; k++) {
      zxv_set(data, zxv_number(i + k),
              u_is_null(bone) ? zxv_number(k % 5 == 0) : u_at(values, k));
    }
  }
  program_call(shader, "setUniformMatrix4fv",
               zxv_list(zxv_number(uniform_loc(shader, id)), data, zxv_number(0),
                        zxv_number(size)));
}

/* Lights that have no uniform of their own are added to the ambient light. */
static void setter_ambient(zx_value setter, zx_value shader, int id,
                           zx_value renderable, zx_value combined) {
  zx_value location = zxv_number(uniform_loc(shader, id)),
           cube = u_get(setter, "_cube"), data = u_get(cube, "data");
  if (u_is_null(u_get(draw_need(renderable), "environment"))) {
    zx_value ones = zxv_array();
    gdx_extend(ones, 18, zxv_number(1));
    program_call(shader, "setUniform3fv",
                 zxv_list(location, ones, zxv_number(0), zxv_number(18)));
    return;
  }
  zx_value place = zxv_call0(zxv_import("./vector3.c", "Vector3"));
  zxv_method1(u_get(renderable, "worldTransform"), "getTranslation", place);
  zx_value ambient = attribute_value(combined, color_type("AmbientLight"));
  if (!u_is_null(ambient)) {
    zxv_method1(cube, "set", u_get(ambient, "color"));
  }
  for (int kind = 0; kind < 2; kind++) {
    zx_value lights = draw_lights(combined, kind);
    if (u_is_null(lights)) {
      continue;
    }
    int first = u_num(setter, kind ? "pointLightsOffset" : "dirLightsOffset");
    for (int i = first; i < u_num(lights, "size"); i++) {
      zx_value light = draw_item(lights, i), color = u_get(light, "color");
      zx_value list = kind ? zxv_list(color, u_get(light, "position"), place,
                                      u_get(light, "intensity"))
                           : zxv_list(color, u_get(light, "direction"));
      gdx_invoke(cube, "add", list);
    }
  }
  zxv_method0(cube, "clamp");
  program_call(shader, "setUniform3fv",
               zxv_list(location, data, zxv_number(0), zxv_number(zxv_length(data))));
}

static void setter_apply(zx_value setter, zx_value args) {
  zx_value shader = u_at(args, 0), renderable = u_at(args, 2), combined = u_at(args, 3);
  int id = u_int(args, 1), index = u_num(setter, "_index"), op = u_num(setter, "_op");
  const char *key = index < 0 ? NULL : shader_setters[index].key;
  zx_value camera = u_get(shader, "camera"), temp = u_get(setter, "_temp");
  switch (op) {
  case SET_CAMERA_MATRIX:
    uniform_matrix(shader, id, u_get(draw_need(camera), key));
    break;
  case SET_CAMERA_POSITION: {
    zx_value at = u_get(draw_need(camera), "position");
    float far = u_num(camera, "far");
    uniform_floats(shader, id,
                   zxv_list(u_get(at, "x"), u_get(at, "y"), u_get(at, "z"),
                            zxv_number(1.1881f / (far * far))));
    break;
  }
  case SET_CAMERA_VECTOR:
    uniform_floats(shader, id, zxv_list(u_get(draw_need(camera), key)));
    break;
  case SET_NEAR_FAR:
    uniform_floats(shader, id,
                   zxv_list(u_get(draw_need(camera), "near"), u_get(camera, "far")));
    break;
  case SET_WORLD:
    uniform_matrix(shader, id, u_get(draw_need(renderable), "worldTransform"));
    break;
  case SET_CAMERA_WORLD:
    zxv_method1(temp, "set", u_get(draw_need(camera), key));
    zxv_method1(temp, "mul", u_get(draw_need(renderable), "worldTransform"));
    uniform_matrix(shader, id, temp);
    break;
  case SET_NORMALS:
    zxv_method1(temp, "set", u_get(draw_need(renderable), "worldTransform"));
    zxv_method0(temp, "inv");
    zxv_method0(temp, "transpose");
    uniform_matrix(shader, id, temp);
    break;
  case SET_BONES:
    setter_bones(setter, shader, id, renderable);
    break;
  case SET_SHININESS:
    uniform_floats(
        shader, id,
        zxv_list(u_get(setter_attribute(combined, float_type(key)), "value")));
    break;
  case SET_COLOR:
    uniform_floats(
        shader, id,
        zxv_list(u_get(setter_attribute(combined, color_type(key)), "color")));
    break;
  case SET_TEXTURE:
    uniform_int(
        shader, id,
        texture_unit(shader, u_get(setter_attribute(combined, texture_type(key)),
                                   "textureDescription")));
    break;
  case SET_REGION: {
    zx_value held = setter_attribute(combined, texture_type(key));
    uniform_floats(shader, id,
                   zxv_list(u_get(held, "offsetU"), u_get(held, "offsetV"),
                            u_get(held, "scaleU"), u_get(held, "scaleV")));
    break;
  }
  case SET_AMBIENT:
    setter_ambient(setter, shader, id, renderable, combined);
    break;
  case SET_CUBEMAP: {
    zx_value held = attribute_value(draw_need(combined), cubemap_type());
    if (!u_is_null(held)) {
      uniform_int(shader, id, texture_unit(shader, u_get(held, "textureDescription")));
    }
    break;
  }
  }
}

static zx_value setter_set(zx_value setter, zx_value args) {
  setter_apply(setter, args);
  return zxv_undefined();
}

static zx_value setter_new(int op, int index) {
  int global = op >= SET_CAMERA_MATRIX && op <= SET_NEAR_FAR;
  zx_value self = setter_base(zxv_boolean(global), zxv_undefined());
  u_number(self, "_op", op);
  u_number(self, "_index", index);
  if (op == SET_CAMERA_WORLD) {
    u_set(self, "_temp", zxv_call0(zxv_import("./math.c", "Matrix4")));
  } else if (op == SET_NORMALS) {
    u_set(self, "_temp", zxv_call0(zxv_import("./math.c", "Matrix3")));
  }
  zx_value methods;
  if (gdx_class(self, "setter", 0, &methods)) {
    gdx_share_self(methods, "set", setter_set);
  }

  return self;
}

static zx_value setter_bones_new(zx_value context, zx_value args) {
  zx_value self = setter_new(SET_BONES, -1), values = zxv_array();
  int count = u_int(args, 0);
  if (count < 0) {
    draw_error("NegativeArraySizeException", zxv_null());
  }
  gdx_extend(values, count * 16, zxv_number(0));
  u_set(self, "bones", values);
  return gdx_identify(self, SHADERS "DefaultShader.Setters.Bones");
}

static zx_value setter_ambient_new(zx_value context, zx_value args) {
  zx_value self = setter_new(SET_AMBIENT, -1);
  u_set(self, "_cube", zxv_call0(zxv_import("./vector3.c", "AmbientCubemap")));
  u_set(self, "dirLightsOffset", u_at(args, 0));
  u_set(self, "pointLightsOffset", u_at(args, 1));
  return gdx_identify(self, SHADERS "DefaultShader.Setters.ACubemap");
}

/* The setters are made on first use and then stay the same objects. */
static zx_value setter_field(zx_value binding, zx_value args) {
  zx_value made = u_at(binding, 0);
  int index = u_int(binding, 1);
  zx_value held = u_at(made, index);
  if (u_is_null(held)) {
    held = setter_new(shader_setters[index].op, index);
    zxv_set(made, zxv_number(index), held);
  }
  return held;
}

static zx_value setters_new(zx_value context, zx_value args) {
  return gdx_identify(zxv_object(), SHADERS "DefaultShader.Setters");
}

static zx_value setters_class(void) {
  zx_value type = zxv_bind(setters_new, zxv_null()), made = zxv_array();
  for (int i = 0; i < u_count(shader_setters); i++) {
    u_push(made, zxv_null());
    zxv_define_property(type, zxv_string(shader_setters[i].name),
                        zxv_record("get", u_bind(setter_field, made, i, 0)));
  }
  return gdx_register(type, SHADERS "DefaultShader.Setters",
                      GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL);
}
#endif
