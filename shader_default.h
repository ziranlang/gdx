#ifndef GDX_SHADER_DEFAULT_H
#define GDX_SHADER_DEFAULT_H

/* DefaultShader draws the standard materials and lights, and DepthShader draws
 * the depth of a shadow map with the same uniforms. */
typedef struct {
  const char *name, *alias;
} LightInput;

static const LightInput light_inputs[] = {
    {"u_dirLights0color", "u_dirLights[0].color"},
    {"u_dirLights0direction", "u_dirLights[0].direction"},
    {"u_dirLights1color", "u_dirLights[1].color"},
    {"u_pointLights0color", "u_pointLights[0].color"},
    {"u_pointLights0position", "u_pointLights[0].position"},
    {"u_pointLights0intensity", "u_pointLights[0].intensity"},
    {"u_pointLights1color", "u_pointLights[1].color"},
    {"u_spotLights0color", "u_spotLights[0].color"},
    {"u_spotLights0position", "u_spotLights[0].position"},
    {"u_spotLights0intensity", "u_spotLights[0].intensity"},
    {"u_spotLights0direction", "u_spotLights[0].direction"},
    {"u_spotLights0cutoffAngle", "u_spotLights[0].cutoffAngle"},
    {"u_spotLights0exponent", "u_spotLights[0].exponent"},
    {"u_spotLights1color", "u_spotLights[1].color"},
    {"u_fogColor", "u_fogColor"},
    {"u_shadowMapProjViewTrans", "u_shadowMapProjViewTrans"},
    {"u_shadowTexture", "u_shadowTexture"},
    {"u_shadowPCFOffset", "u_shadowPCFOffset"}};

/* In the order of registration. An empty setter leaves the value to the shader. */
typedef struct {
  const char *name, *input;
  int setter;
} ShaderField;

static const ShaderField shader_fields[] = {
    {"u_projTrans", "projTrans", 1},
    {"u_viewTrans", "viewTrans", 1},
    {"u_projViewTrans", "projViewTrans", 1},
    {"u_cameraPosition", "cameraPosition", 1},
    {"u_cameraDirection", "cameraDirection", 1},
    {"u_cameraUp", "cameraUp", 1},
    {"u_cameraNearFar", "cameraNearFar", 1},
    {"u_time", NULL, 0},
    {"u_worldTrans", "worldTrans", 1},
    {"u_viewWorldTrans", "viewWorldTrans", 1},
    {"u_projViewWorldTrans", "projViewWorldTrans", 1},
    {"u_normalMatrix", "normalMatrix", 1},
    {"u_bones", "bones", 0},
    {"u_shininess", "shininess", 1},
    {"u_opacity", "opacity", 0},
    {"u_diffuseColor", "diffuseColor", 1},
    {"u_diffuseTexture", "diffuseTexture", 1},
    {"u_diffuseUVTransform", "diffuseUVTransform", 1},
    {"u_specularColor", "specularColor", 1},
    {"u_specularTexture", "specularTexture", 1},
    {"u_specularUVTransform", "specularUVTransform", 1},
    {"u_emissiveColor", "emissiveColor", 1},
    {"u_emissiveTexture", "emissiveTexture", 1},
    {"u_emissiveUVTransform", "emissiveUVTransform", 1},
    {"u_reflectionColor", "reflectionColor", 1},
    {"u_reflectionTexture", "reflectionTexture", 1},
    {"u_reflectionUVTransform", "reflectionUVTransform", 1},
    {"u_normalTexture", "normalTexture", 1},
    {"u_normalUVTransform", "normalUVTransform", 1},
    {"u_ambientTexture", "ambientTexture", 1},
    {"u_ambientUVTransform", "ambientUVTransform", 1},
    {"u_alphaTest", "alphaTest", 0},
    {"u_ambientCubemap", "ambientCube", 0},
    {"u_environmentCubemap", "environmentCubemap", 1}};

static const char *light_lists[] = {"directionalLights", "pointLights", "spotLights"};
static const char *light_counts[] = {"numDirectionalLights", "numPointLights",
                                     "numSpotLights"};
static const char *light_names[] = {"u_dirLights", "u_pointLights", "u_spotLights"};
static const char *light_keys[] = {"direction",   "position", "intensity",
                                   "cutoffAngle", "exponent", "color"};

/* Where the first light of a kind is, how far the next one is, and the offsets of the
 * values in the order of light_keys. */
enum { PLACE_FIRST, PLACE_SIZE, PLACE_COLOR, PLACE_VALUES };

static const char *const light_places[3][8] = {
    {"dirLightsLoc", "dirLightsSize", "dirLightsColorOffset",
     "dirLightsDirectionOffset", NULL, NULL, NULL, NULL},
    {"pointLightsLoc", "pointLightsSize", "pointLightsColorOffset", NULL,
     "pointLightsPositionOffset", "pointLightsIntensityOffset", NULL, NULL},
    {"spotLightsLoc", "spotLightsSize", "spotLightsColorOffset",
     "spotLightsDirectionOffset", "spotLightsPositionOffset",
     "spotLightsIntensityOffset", "spotLightsCutoffAngleOffset",
     "spotLightsExponentOffset"}};

static int64_t type_bits(zx_value type) {
  return gdx_long(zxv_as_number(type));
}

static zx_value cull_type(void) {
  return u_get(zxv_import("./records.c", "IntAttribute"), "CullFace");
}

static zx_value depth_type(void) {
  return u_get(zxv_import("./records.c", "DepthTestAttribute"), "Type");
}

/* Attribute classes take their mask bits in the order of first use. These reads
 * follow the static fields of DefaultShader. */
static int64_t shader_prepare(void) {
  int64_t known = type_bits(blending_type());
  known |= type_bits(texture_type("Diffuse"));
  known |= type_bits(color_type("Diffuse")) | type_bits(color_type("Specular"));
  known |= type_bits(float_type("Shininess"));
  cull_type();
  depth_type();
  return known;
}

static zx_value prefix_flag(zx_value text, const char *name) {
  return draw_text(draw_text(draw_text(text, "#define "), name), "Flag\n");
}

static zx_value prefix_number(zx_value text, const char *name, zx_value number) {
  text = draw_text(draw_text(text, "#define "), name);
  return draw_text(draw_text_number(draw_text(text, " "), zxv_as_number(number)), "\n");
}

static zx_value prefix_lights(zx_value text, zx_value renderable, zx_value config,
                              zx_value attributes) {
  text = prefix_flag(prefix_flag(text, "lighting"), "ambientCubemap");
  for (int i = 0; i < 3; i++) {
    text = prefix_number(text, light_counts[i], u_get(config, light_counts[i]));
  }
  if (attribute_has(attributes, color_type("Fog"))) {
    text = prefix_flag(text, "fog");
  }
  if (!u_is_null(u_get(u_get(renderable, "environment"), "shadowMap"))) {
    text = prefix_flag(text, "shadowMap");
  }
  if (attribute_has(attributes, cubemap_type())) {
    text = prefix_flag(text, "environmentCubemap");
  }
  return text;
}

static zx_value draw_layout(zx_value renderable) {
  return zxv_method0(draw_mesh(renderable), "getVertexAttributes");
}

static zx_value shader_prefix(zx_value shared, zx_value renderable, zx_value config) {
  zx_value attributes = u_get(shared, "attributes"), text = zxv_string("");
  shader_prepare();
  attributes_combine(attributes, draw_need(renderable));
  zx_value layout = draw_layout(renderable), bones = u_get(renderable, "bones");
  int64_t mask = draw_mask(attributes), vertex = draw_mask(layout);

  const struct {
    int bits, any;
    const char *name;
  } usages[] = {{1, 0, "position"},
                {6, 1, "color"},
                {256, 0, "binormal"},
                {128, 0, "tangent"},
                {8, 0, "normal"}};

  for (int i = 0; i < u_count(usages); i++) {
    int64_t found = vertex & usages[i].bits;
    if (usages[i].any ? found != 0 : found == usages[i].bits) {
      text = prefix_flag(text, usages[i].name);
    }
  }
  if ((mask_has(vertex, 8) || mask_has(vertex, 384)) &&
      !u_is_null(u_get(renderable, "environment"))) {
    text = prefix_lights(text, renderable, config, attributes);
  }
  int count = zxv_as_number(zxv_method0(layout, "size"));
  for (int i = 0; i < count; i++) {
    zx_value attr = zxv_method1(layout, "get", zxv_number(i));
    if (u_num(attr, "usage") == 16) {
      text = draw_text_number(draw_text(text, "#define texCoord"), u_num(attr, "unit"));
      text = draw_text(text, "Flag\n");
    }
  }
  if (!u_is_null(bones)) {
    for (int i = 0; i < u_num(config, "numBoneWeights"); i++) {
      text = draw_text_number(draw_text(text, "#define boneWeight"), i);
      text = draw_text(text, "Flag\n");
    }
  }
  if (mask_has(mask, type_bits(blending_type()))) {
    text = prefix_flag(text, "blended");
  }
  static const char *const textures[][2] = {
      {"Diffuse", "diffuseTexture"},       {"Specular", "specularTexture"},
      {"Normal", "normalTexture"},         {"Emissive", "emissiveTexture"},
      {"Reflection", "reflectionTexture"}, {"Ambient", "ambientTexture"}};
  for (int i = 0; i < u_count(textures); i++) {
    if (mask_has(mask, type_bits(texture_type(textures[i][0])))) {
      text = prefix_flag(text, textures[i][1]);
      text = draw_text(draw_text(text, "#define "), textures[i][1]);
      text = draw_text(text, "Coord texCoord0\n");
    }
  }
  static const char *const colors[][2] = {{"Diffuse", "diffuseColor"},
                                          {"Specular", "specularColor"},
                                          {"Emissive", "emissiveColor"},
                                          {"Reflection", "reflectionColor"}};
  for (int i = 0; i < u_count(colors); i++) {
    if (mask_has(mask, type_bits(color_type(colors[i][0])))) {
      text = prefix_flag(text, colors[i][1]);
    }
  }
  if (mask_has(mask, type_bits(float_type("Shininess")))) {
    text = prefix_flag(text, "shininess");
  }
  if (mask_has(mask, type_bits(float_type("AlphaTest")))) {
    text = prefix_flag(text, "alphaTest");
  }
  if (!u_is_null(bones) && u_num(config, "numBones") > 0) {
    text = prefix_number(text, "numBones", u_get(config, "numBones"));
  }
  return text;
}

static zx_value depth_prefix(zx_value shared, zx_value renderable, zx_value config) {
  zx_value text = shader_prefix(shared, renderable, config);
  return zxv_truth(u_get(config, "depthBufferOnly")) ? text
                                                     : prefix_flag(text, "PackedDepth");
}

static zx_value shader_default_config(int kind, zx_value args) {
  zx_value config = zxv_call(zxv_import("./records.c", "Config"), args);
  if (kind == SHADER_DEPTH) {
    zx_value methods;
    if (gdx_class(config, "depth_config", 0, &methods)) {
      gdx_share_number(methods, "depthBufferOnly", GDX_BOOLEAN);
      gdx_share_number(methods, "defaultAlphaTest", GDX_FLOAT);
      gdx_identify(methods, SHADERS "DepthShader.Config");
    }
    u_set(config, "depthBufferOnly", zxv_boolean(0));
    u_number(config, "defaultAlphaTest", 0.5);
    if (!gdx_count(args)) {
      u_number(config, "defaultCullFace", 1028);
    }
  }
  return config;
}

static zx_value depth_config_new(zx_value context, zx_value args) {
  return shader_default_config(SHADER_DEPTH, args);
}

static zx_value draw_source(int depth, int vertex) {
  return zxv_string(depth    ? vertex ? depth_vertex_source : depth_fragment_source
                    : vertex ? default_vertex_source
                             : default_fragment_source);
}

/* Reads the overloads after the renderable: a config, then a program or a prefix,
 * then the sources of both stages. */
static zx_value default_program(zx_value shared, int kind, zx_value args,
                                zx_value config) {
  zx_value third = u_at(args, 2);
  int count = gdx_count(args), depth = kind == SHADER_DEPTH;
  if (u_is_object(third)) {
    return third;
  }
  zx_value renderable = u_at(args, 0);
  if (count < 3) {
    third = depth ? depth_prefix(shared, renderable, config)
                  : shader_prefix(shared, renderable, config);
  }
  zx_value sources[2];
  static const char *const keys[] = {"vertexShader", "fragmentShader"};
  for (int i = 0; i < 2; i++) {
    zx_value source = count > 3 ? u_at(args, 3 + i) : u_get(config, keys[i]);
    if (count <= 3 && u_is_null(source)) {
      source = draw_source(depth, i == 0);
    }
    sources[i] = zxv_concat(third, source);
  }
  return zxv_call2(zxv_import("./contracts.c", "ShaderProgram"), sources[0],
                   sources[1]);
}

static int layout_number(zx_value renderable, const char *name) {
  return zxv_as_number(gdx_invoke(draw_layout(renderable), name, zxv_array()));
}

static void default_limit(const char *start, int count, int limit) {
  if (count > limit) {
    zx_value text = draw_text_number(zxv_string(start), count);
    text = draw_text_number(draw_text(text, ", max configured: "), limit);
    draw_error("GdxRuntimeException", text);
  }
}

static zx_value default_lights(int kind, int count) {
  zx_value lights = zxv_array(),
           type = kind == 0   ? zxv_import("./vector3.c", "DirectionalLight")
                  : kind == 1 ? zxv_import("./vector3.c", "PointLight")
                              : zxv_import("./vector3.c", "SpotLight");
  for (int i = 0; i < count; i++) {
    u_push(lights, zxv_call0(type));
  }
  return lights;
}

static void default_register(zx_value self, zx_value renderable, zx_value config) {
  zx_value inputs = zxv_import("./records.c", "Inputs"),
           setters = u_get(u_get(self, "_shared"), "setters");
  int lit = zxv_truth(u_get(self, "lighting"));
  for (int i = 0; i < u_count(shader_fields); i++) {
    const ShaderField *field = &shader_fields[i];
    zx_value setter =
        field->setter ? zxv_get(setters, zxv_string(field->input)) : zxv_null();
    int id = -1;
    if (!field->input) {
      id = uniform_add(self, zxv_list(zxv_call1(zxv_import("./records.c", "Uniform"),
                                                zxv_string("u_time"))));
    } else {
      int bones = !strcmp(field->input, "bones"),
          ambient = !strcmp(field->input, "ambientCube"),
          cube = !strcmp(field->input, "environmentCubemap");
      zx_value count = u_get(config, "numBones");
      if (bones) {
        if (u_is_null(u_get(renderable, "bones")) || zxv_as_number(count) <= 0) {
          setter = zxv_undefined();
        } else {
          setter = setter_bones_new(zxv_null(), zxv_list(count));
        }
      } else if (ambient) {
        setter = lit ? setter_ambient_new(zxv_null(),
                                          zxv_list(u_get(config, light_counts[0]),
                                                   u_get(config, light_counts[1])))
                     : zxv_undefined();
      } else if (cube && !zxv_truth(u_get(self, "environmentCubemap"))) {
        setter = zxv_undefined();
      }
      if (!u_is_undefined(setter)) {
        id = uniform_add(self,
                         zxv_list(zxv_get(inputs, zxv_string(field->input)), setter));
      }
    }
    u_number(self, field->name, id);
  }
}

static void default_begin(zx_value self) {
  for (int kind = 0; kind < 3; kind++) {
    zx_value lights = u_get(self, light_lists[kind]);
    for (int i = 0; i < zxv_length(lights); i++) {
      static const double values[3][12] = {{0, 0, 0, 0, -1, 0},
                                           {0, 0, 0, 0, 0, 0, 0},
                                           {0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 1, 0}};
      static const int sizes[] = {6, 7, 12};
      zx_value list = zxv_array();
      for (int k = 0; k < sizes[kind]; k++) {
        u_push(list, zxv_number(values[kind][k]));
      }
      gdx_invoke(u_at(lights, i), "set", list);
    }
  }
  u_set(self, "_lightsSet", zxv_boolean(0));
  int time = u_num(self, "u_time");
  if (uniform_loc(self, time) >= 0) {
    float passed = u_num(self, "_time");
    passed += (float)zxv_as_number(
        gdx_invoke(draw_service("graphics"), "getDeltaTime", zxv_array()));
    u_number(self, "_time", passed);
    uniform_floats(self, time, zxv_list(zxv_number(passed)));
  }
  zx_value weights = u_get(self, "_weights");
  for (int i = 0; !u_is_null(weights) && i < zxv_length(weights); i++) {
    if (u_int(weights, i) >= 0) {
      draw_gl("glVertexAttrib2f",
              zxv_list(u_at(weights, i), zxv_number(0), zxv_number(0)));
    }
  }
}

static void default_material(zx_value self, zx_value attributes) {
  zx_value config = u_get(self, "config"), context = u_get(self, "context"),
           list = u_get(attributes, "__attributes"), type = u_get(self, "_type");
  zx_value cull = u_get(config, "defaultCullFace"),
           test = u_get(config, "defaultDepthFunc"), near = zxv_number(0),
           far = zxv_number(1), write = zxv_boolean(1);
  int64_t blend = type_bits(blending_type());
  if (zxv_as_number(cull) == -1) {
    cull = u_get(type, "defaultCullFace");
  }
  if (zxv_as_number(test) == -1) {
    test = u_get(type, "defaultDepthFunc");
  }
  for (int i = 0; i < u_num(list, "size"); i++) {
    zx_value attr = draw_item(list, i);
    int64_t t = gdx_long(u_num(attr, "type"));
    if (mask_has(blend, t)) {
      gdx_invoke(context, "setBlending",
                 zxv_list(zxv_boolean(1), u_get(attr, "sourceFunction"),
                          u_get(attr, "destFunction")));
      uniform_floats(self, u_num(self, "u_opacity"), zxv_list(u_get(attr, "opacity")));
    } else if (mask_has(t, type_bits(cull_type()))) {
      cull = u_get(attr, "value");
    } else if (mask_has(t, type_bits(float_type("AlphaTest")))) {
      uniform_floats(self, u_num(self, "u_alphaTest"), zxv_list(u_get(attr, "value")));
    } else if (mask_has(t, type_bits(depth_type()))) {
      test = u_get(attr, "depthFunc");
      near = u_get(attr, "depthRangeNear");
      far = u_get(attr, "depthRangeFar");
      write = u_get(attr, "depthMask");
    } else if (!zxv_truth(u_get(config, "ignoreUnimplemented"))) {
      draw_error("GdxRuntimeException",
                 zxv_concat(zxv_string("Unknown material attribute: "),
                            zxv_method0(attr, "toString")));
    }
  }
  gdx_invoke(context, "setCullFace", zxv_list(cull));
  gdx_invoke(context, "setDepthTest", zxv_list(test, near, far));
  gdx_invoke(context, "setDepthMask", zxv_list(write));
}

/* Reports if a light without a source was already switched off in this pass. */
static int light_off(zx_value light, int kind, int set) {
  zx_value color = u_get(light, "color");
  if (kind) {
    int off = u_num(light, "intensity") == 0;
    u_number(light, "intensity", 0);
    return set && off;
  }
  int off = u_num(color, "r") == 0 && u_num(color, "g") == 0 && u_num(color, "b") == 0;
  if (!set || !off) {
    gdx_invoke(color, "set",
               zxv_list(zxv_number(0), zxv_number(0), zxv_number(0), zxv_number(1)));
  }
  return set && off;
}

static void light_upload(zx_value self, zx_value light, int kind, int at) {
  zx_value color = u_get(light, "color");
  float power = kind ? u_num(light, "intensity") : 1;
  program_call(self, "setUniformf",
               zxv_list(zxv_number(at), zxv_number((float)u_num(color, "r") * power),
                        zxv_number((float)u_num(color, "g") * power),
                        zxv_number((float)u_num(color, "b") * power)));
  /* The position comes first and the intensity last. */
  static const int order[] = {1, 0, 3, 4, 2};
  for (int i = 0; i < u_count(order); i++) {
    const char *name = light_places[kind][PLACE_VALUES + order[i]];
    double place = name ? u_num(self, name) : -1;
    if (name && (order[i] != 2 || place >= 0)) {
      program_call(
          self, "setUniformf",
          zxv_list(zxv_number(at + place), u_get(light, light_keys[order[i]])));
    }
  }
}

static void default_light(zx_value self, zx_value renderable, zx_value attributes) {
  int set = zxv_truth(u_get(self, "_lightsSet"));
  for (int kind = 0; kind < 3; kind++) {
    zx_value held = u_get(self, light_lists[kind]),
             sources = draw_lights(attributes, kind);
    int base = u_num(self, light_places[kind][PLACE_FIRST]),
        size = u_num(self, light_places[kind][PLACE_SIZE]),
        count = u_is_null(sources) ? 0 : (int)u_num(sources, "size");
    for (int i = 0; base >= 0 && i < zxv_length(held); i++) {
      zx_value light = u_at(held, i);
      if (i >= count) {
        if (light_off(light, kind, set)) {
          continue;
        }
      } else {
        zx_value source = draw_item(sources, i);
        if (set && zxv_truth(gdx_invoke(light, "equals", zxv_list(source)))) {
          continue;
        }
        gdx_invoke(light, "set", zxv_list(source));
      }
      light_upload(self, light, kind, base + i * size);
      if (size <= 0) {
        break;
      }
    }
  }
  zx_value fog = attribute_value(attributes, color_type("Fog"));
  if (!u_is_null(fog)) {
    uniform_floats(self, u_num(self, "u_fogColor"), zxv_list(u_get(fog, "color")));
  }
  zx_value lights = u_get(renderable, "environment");
  zx_value shadow = u_is_null(lights) ? lights : u_get(lights, "shadowMap");
  if (!u_is_null(shadow)) {
    uniform_matrix(self, u_num(self, "u_shadowMapProjViewTrans"),
                   gdx_invoke(shadow, "getProjViewTrans", zxv_array()));
    zx_value map = gdx_invoke(shadow, "getDepthMap", zxv_array());
    int id = u_num(self, "u_shadowTexture");
    if (uniform_slot(self, id) >= 0) {
      uniform_int(self, id, texture_unit(self, map));
    }
    map = gdx_invoke(shadow, "getDepthMap", zxv_array());
    float width = zxv_as_number(zxv_method0(u_get(map, "texture"), "getWidth"));
    uniform_floats(self, u_num(self, "u_shadowPCFOffset"),
                   zxv_list(zxv_number(1.0f / (2.0f * width))));
  }
  u_set(self, "_lightsSet", zxv_boolean(1));
}

static void default_places(zx_value self) {
  for (int kind = 0; kind < 3; kind++) {
    const char *const *places = light_places[kind];
    zx_value start = zxv_string(light_names[kind]);
    int first = uniform_loc(self, u_num(self, kind == 0   ? "u_dirLights0color"
                                              : kind == 1 ? "u_pointLights0color"
                                                          : "u_spotLights0color"));
    int next = uniform_loc(self, u_num(self, kind == 0   ? "u_dirLights1color"
                                             : kind == 1 ? "u_pointLights1color"
                                                         : "u_spotLights1color"));
    u_number(self, places[PLACE_FIRST], first);
    u_number(self, places[PLACE_SIZE], next > first ? next - first : 0);
    u_number(self, places[PLACE_COLOR], 0);
    for (int i = 0; i < 5; i++) {
      if (places[PLACE_VALUES + i]) {
        zx_value id = zxv_get(self, draw_text(draw_text(start, "0"), light_keys[i]));
        int location = uniform_loc(self, zxv_as_number(id));
        u_number(self, places[PLACE_VALUES + i],
                 i == 2 && location < 0 ? -1 : location - first);
      }
    }
  }
}

/* The fields before init() are zero. */
static void default_no_places(zx_value self) {
  for (int i = 0; i < 24; i++) {
    const char *name = light_places[i / 8][i % 8];
    if (name) {
      u_number(self, name, 0);
    }
  }
}

static void default_init(zx_value self) {
  zx_value program = u_get(self, "program");
  u_set(self, "program", zxv_null());
  shader_init(self, program, u_get(self, "_renderable"));
  u_set(self, "_renderable", zxv_null());
  default_places(self);
  zx_value weights = u_get(self, "_weights");
  for (int i = 0; !u_is_null(weights) && i < zxv_length(weights); i++) {
    zxv_set(weights, zxv_number(i),
            gdx_invoke(program, "getAttributeLocation",
                       zxv_list(draw_text_number(zxv_string("a_boneWeight"), i))));
  }
}

static int default_can_render(zx_value self, zx_value renderable, int depth) {
  zx_value config = u_get(self, "config"), shared = u_get(self, "_shared"),
           attributes = u_get(shared, "attributes"), bones = u_get(renderable, "bones");
  int64_t mask = gdx_long(u_num(self, "attributesMask"));
  if (!u_is_null(bones) &&
      (zxv_length(bones) > u_num(config, "numBones") ||
       layout_number(renderable, "getBoneWeights") > u_num(config, "numBoneWeights"))) {
    return 0;
  }
  attributes_combine(attributes, renderable);
  if (depth) {
    zx_value diffuse = texture_type("Diffuse");
    int own = mask_has(mask, type_bits(blending_type())) &&
              mask_has(mask, type_bits(diffuse));
    int other = attribute_has(attributes, blending_type()) &&
                attribute_has(attributes, diffuse);
    return own == other && !u_is_null(bones) == (u_num(self, "numBones") > 0);
  }
  int64_t optional = type_bits(cull_type()) | type_bits(depth_type());
  double packed =
      zxv_as_number(zxv_method0(draw_layout(renderable), "getMaskWithSizePacked"));
  return layout_number(renderable, "getTextureCoordinates") ==
             u_num(self, "_coordinates") &&
         mask == (draw_mask(attributes) | optional) &&
         packed == u_num(self, "_vertexMask") &&
         !u_is_null(u_get(renderable, "environment")) ==
             zxv_truth(u_get(self, "lighting"));
}

static void default_render(zx_value self, zx_value renderable, zx_value combined) {
  if (!attribute_has(combined, blending_type())) {
    gdx_invoke(draw_need(u_get(self, "context")), "setBlending",
               zxv_list(zxv_boolean(0), zxv_number(770), zxv_number(771)));
  }
  /* A subclass can replace both. */
  gdx_invoke(self, "bindMaterial", zxv_list(combined));
  if (zxv_truth(u_get(self, "lighting"))) {
    gdx_invoke(self, "bindLights", zxv_list(renderable, combined));
  }
  shader_render(self, renderable, combined);
}

/* A blended part casts a shadow where it passes the alpha test. */
static void depth_render(zx_value self, zx_value renderable, zx_value combined) {
  zx_value blend = attribute_value(combined, blending_type());
  if (u_is_null(blend)) {
    default_render(self, renderable, combined);
    return;
  }
  zx_value limit = float_type("AlphaTest");
  gdx_invoke(combined, "remove", zxv_list(blending_type()));
  int tested = attribute_has(combined, limit);
  if (!tested) {
    gdx_invoke(combined, "set", zxv_list(u_get(self, "_alpha")));
  }
  if (u_num(blend, "opacity") >= u_num(attribute_value(combined, limit), "value")) {
    default_render(self, renderable, combined);
  }
  if (!tested) {
    gdx_invoke(combined, "remove", zxv_list(limit));
  }
  gdx_invoke(combined, "set", zxv_list(blend));
}

enum {
  DEFAULT_INIT,
  DEFAULT_BEGIN,
  DEFAULT_RENDER,
  DEFAULT_DISPOSE,
  DEFAULT_CAN_RENDER,
  DEFAULT_COMPARE,
  DEFAULT_EQUALS,
  DEFAULT_CULL,
  DEFAULT_SET_CULL,
  DEFAULT_TEST,
  DEFAULT_SET_TEST,
  DEFAULT_MATERIAL,
  DEFAULT_LIGHTS
};

static zx_value default_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  zx_value config = u_get(self, "config");
  int op = u_int(binding, 1), depth = u_int(binding, 2) == SHADER_DEPTH;
  switch (op) {
  case DEFAULT_INIT:
    if (gdx_count(args)) {
      shader_init(self, first, u_at(args, 1));
    } else {
      default_init(self);
    }
    break;
  case DEFAULT_BEGIN:
    shader_begin(self, first, u_at(args, 1));
    default_begin(self);
    break;
  case DEFAULT_RENDER:
    if (gdx_count(args) == 1) {
      shader_draw(self, first);
    } else if (depth) {
      depth_render(self, first, u_at(args, 1));
    } else {
      default_render(self, first, u_at(args, 1));
    }
    break;
  case DEFAULT_DISPOSE:
    program_call(self, "dispose", zxv_array());
    shader_dispose(self);
    break;
  case DEFAULT_CAN_RENDER:
    return zxv_boolean(default_can_render(self, draw_need(first), depth));
  case DEFAULT_COMPARE:
    return zxv_number(u_is_null(first) ? -1 : 0);
  case DEFAULT_EQUALS:
    return zxv_boolean(zxv_equal(self, first));
  case DEFAULT_CULL:
  case DEFAULT_TEST: {
    const char *key = op == DEFAULT_CULL ? "defaultCullFace" : "defaultDepthFunc";
    zx_value own = u_get(config, key);
    return zxv_as_number(own) == -1 ? u_get(u_get(self, "_type"), key) : own;
  }
  case DEFAULT_SET_CULL:
    u_set(config, "defaultCullFace", first);
    break;
  case DEFAULT_SET_TEST:
    u_set(config, "defaultDepthFunc", first);
    break;
  case DEFAULT_MATERIAL:
    default_material(self, draw_need(first));
    break;
  case DEFAULT_LIGHTS:
    default_light(self, draw_need(first), draw_need(u_at(args, 1)));
    break;
  }
  return zxv_undefined();
}

static zx_value default_new(zx_value binding, zx_value args) {
  zx_value shared = u_at(binding, 0), renderable = u_at(args, 0), config;
  int kind = u_int(binding, 1);
  int64_t known = shader_prepare();
  config = gdx_count(args) < 2 ? shader_default_config(kind, zxv_array())
                               : draw_need(u_at(args, 1));
  zx_value program = default_program(shared, kind, args, config),
           self = shader_base_new(zxv_null(), zxv_array()),
           attributes = u_get(shared, "attributes");
  for (int i = 0; i < u_count(light_inputs); i++) {
    zx_value input = zxv_call1(zxv_import("./records.c", "Uniform"),
                               zxv_string(light_inputs[i].alias));
    u_number(self, light_inputs[i].name, uniform_add(self, zxv_list(input)));
  }
  attributes_combine(attributes, draw_need(renderable));
  zx_value lights = u_get(renderable, "environment"),
           bones = u_get(renderable, "bones");
  int lit = !u_is_null(lights), count = u_is_null(bones) ? 0 : zxv_length(bones);
  int64_t optional = type_bits(cull_type()) | type_bits(depth_type());
  int64_t mask = draw_mask(attributes) | optional;
  u_set(self, "_shared", shared);
  u_set(self, "_type", u_get(shared, "type"));
  u_set(self, "config", config);
  u_set(self, "program", program);
  u_set(self, "_renderable", renderable);
  u_set(self, "lighting", zxv_boolean(lit));
  u_set(self, "environmentCubemap",
        zxv_boolean(attribute_has(attributes, cubemap_type())));
  u_number(self, "attributesMask", mask);
  u_set(self, "shadowMap", zxv_boolean(lit && !u_is_null(u_get(lights, "shadowMap"))));
  u_set(self, "ambientCubemap", zxv_call0(zxv_import("./vector3.c", "AmbientCubemap")));
  default_no_places(self);
  u_number(self, "_time", 0);
  u_set(self, "_vertexMask",
        zxv_method0(draw_layout(renderable), "getMaskWithSizePacked"));
  u_number(self, "_coordinates", layout_number(renderable, "getTextureCoordinates"));
  for (int i = 0; i < 3; i++) {
    u_set(self, light_lists[i],
          default_lights(i, lit ? (int)u_num(config, light_counts[i]) : 0));
  }
  if (!zxv_truth(u_get(config, "ignoreUnimplemented")) && !mask_has(known, mask)) {
    zx_value text = zxv_string("Some attributes not implemented yet (");
    draw_error("GdxRuntimeException", draw_text(draw_text_number(text, mask), ")"));
  }
  default_limit("too many bones: ", count, u_num(config, "numBones"));
  default_limit("too many bone weights: ", layout_number(renderable, "getBoneWeights"),
                u_num(config, "numBoneWeights"));
  zx_value weights = zxv_null();
  if (!u_is_null(bones)) {
    weights = zxv_array();
    gdx_extend(weights, u_num(config, "numBoneWeights"), zxv_number(0));
  }
  u_set(self, "_weights", weights);
  default_register(self, renderable, config);

  zx_value methods;
  if (gdx_class(self, "default", kind, &methods)) {
    static const char *const names[] = {"init",
                                        "begin",
                                        "render",
                                        "dispose",
                                        "canRender",
                                        "compareTo",
                                        "equals",
                                        "getDefaultCullFace",
                                        "setDefaultCullFace",
                                        "getDefaultDepthFunc",
                                        "setDefaultDepthFunc",
                                        "bindMaterial",
                                        "bindLights"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], default_method, i, kind);
    }
    gdx_identify(methods, SHADERS "DefaultShader");
    if (kind == SHADER_DEPTH) {
      gdx_identify(methods, SHADERS "DepthShader");
    }
  }

  if (kind == SHADER_DEPTH) {
    u_number(self, "numBones", u_is_null(bones) ? 0 : u_num(config, "numBones"));
    u_set(self, "_alpha",
          zxv_call2(zxv_import("./records.c", "FloatAttribute"),
                    float_type("AlphaTest"), u_get(config, "defaultAlphaTest")));
  }
  return self;
}

static zx_value default_static(zx_value binding, zx_value args) {
  zx_value shared = u_at(binding, 0);
  int kind = u_int(binding, 1), op = u_int(binding, 2);
  if (op < 2) {
    shader_prepare();
    return draw_source(kind == SHADER_DEPTH, op == 0);
  }
  zx_value renderable = u_at(args, 0), config = draw_need(u_at(args, 1));
  return kind == SHADER_DEPTH ? depth_prefix(shared, renderable, config)
                              : shader_prefix(shared, renderable, config);
}

static zx_value default_class(zx_value shared, int kind) {
  zx_value type = u_bind(default_new, shared, kind, 0);
  static const char *const names[] = {"getDefaultVertexShader",
                                      "getDefaultFragmentShader", "createPrefix"};
  for (int i = 0; i < 3; i++) {
    u_set(type, names[i], u_bind(default_static, shared, kind, i));
  }
  if (kind == SHADER_DEFAULT) {
    u_set(shared, "type", type);
    u_number(type, "defaultCullFace", 1029);
    u_number(type, "defaultDepthFunc", 515);
  }
  return gdx_register(
      type, kind == SHADER_DEPTH ? SHADERS "DepthShader" : SHADERS "DefaultShader", 0,
      kind == SHADER_DEPTH ? SHADERS "DefaultShader" : SHADERS "BaseShader");
}
#endif
