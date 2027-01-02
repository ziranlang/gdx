#ifndef GDX_SHADER_INPUTS_H
#define GDX_SHADER_INPUTS_H
#define GDX_SHADERS "com.badlogic.gdx.graphics.g3d.shaders."

static int64_t uniform_mask(zx_value renderable, const char *key) {
  if (u_is_null(renderable)) {
    return 0;
  }
  zx_value set = u_get(renderable, key);
  return u_is_null(set) ? 0 : gdx_long(u_value_number(zxv_method0(set, "getMask")));
}

static zx_value uniform_validate(zx_value self, zx_value args) {
  zx_value item = u_at(args, 2);
  int64_t material = uniform_mask(item, "material"),
          environment = uniform_mask(item, "environment");
  int64_t m = gdx_long(u_num(self, "materialMask")),
          e = gdx_long(u_num(self, "environmentMask")),
          all = gdx_long(u_num(self, "overallMask"));
  return zxv_boolean((material & m) == m && (environment & e) == e &&
                     ((material | environment) & all) == all);
}

static zx_value shader_uniform(zx_value alias, zx_value m, zx_value e,
                               zx_value overall) {
  zx_value self = zxv_record("alias", alias, "materialMask", m, "environmentMask", e);
  u_set(self, "overallMask", overall);
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "validate", uniform_validate);
    gdx_identify(methods, GDX_SHADERS "BaseShader.Validator");
    gdx_identify(methods, GDX_SHADERS "BaseShader.Uniform");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value uniform_new(zx_value context, zx_value args) {
  int n = zxv_length(args);
  zx_value material = zxv_number(0), environment = zxv_number(0),
           overall = zxv_number(0);
  if (n >= 3) {
    material = u_at(args, 1);
    environment = u_at(args, 2);
  }
  if ((n == 2 || n == 4) && !u_is_undefined(u_at(args, n - 1))) {
    overall = u_at(args, n - 1);
  }
  return shader_uniform(u_at(args, 0), material, environment, overall);
}

typedef struct {
  const char *name;
  int source;
  const char *attribute;
} ShaderInput;

static const ShaderInput shader_inputs[] = {
    {"projTrans", -1, NULL},
    {"viewTrans", -1, NULL},
    {"projViewTrans", -1, NULL},
    {"cameraPosition", -1, NULL},
    {"cameraDirection", -1, NULL},
    {"cameraUp", -1, NULL},
    {"cameraNearFar", -1, NULL},
    {"worldTrans", -1, NULL},
    {"viewWorldTrans", -1, NULL},
    {"projViewWorldTrans", -1, NULL},
    {"normalMatrix", -1, NULL},
    {"bones", -1, NULL},
    {"shininess", 0, "Shininess"},
    {"opacity", 1, "Type"},
    {"diffuseColor", 2, "Diffuse"},
    {"diffuseTexture", 3, "Diffuse"},
    {"diffuseUVTransform", 3, "Diffuse"},
    {"specularColor", 2, "Specular"},
    {"specularTexture", 3, "Specular"},
    {"specularUVTransform", 3, "Specular"},
    {"emissiveColor", 2, "Emissive"},
    {"emissiveTexture", 3, "Emissive"},
    {"emissiveUVTransform", 3, "Emissive"},
    {"reflectionColor", 2, "Reflection"},
    {"reflectionTexture", 3, "Reflection"},
    {"reflectionUVTransform", 3, "Reflection"},
    {"normalTexture", 3, "Normal"},
    {"normalUVTransform", 3, "Normal"},
    {"ambientTexture", 3, "Ambient"},
    {"ambientUVTransform", 3, "Ambient"},
    {"alphaTest", -1, NULL},
    {"ambientCube", -1, NULL},
    {"dirLights", -1, NULL},
    {"pointLights", -1, NULL},
    {"spotLights", -1, NULL},
    {"environmentCubemap", -1, NULL},
};

/* First active use of Inputs initializes the declaring attribute classes in
 * field order. All later reads return the same Uniform objects. */
static zx_value shader_input_values(zx_value context) {
  zx_value values = u_at(context, 4);
  if (!zxv_length(values)) {
    zx_value zero = zxv_number(0);
    for (int i = 0; i < u_count(shader_inputs); i++) {
      const ShaderInput *slot = &shader_inputs[i];
      zx_value mask =
          slot->source < 0 ? zero : u_get(u_at(context, slot->source), slot->attribute);
      zx_value name =
          zxv_concat(zxv_string("u_"),
                     zxv_string(!strcmp(slot->name, "ambientCube") ? "ambientCubemap"
                                                                   : slot->name));
      u_push(values, shader_uniform(name, zero, zero, mask));
    }
  }
  return values;
}

static zx_value shader_input_get(zx_value binding, zx_value args) {
  return u_at(shader_input_values(u_at(binding, 0)), u_int(binding, 1));
}

static zx_value shader_inputs_new(zx_value context, zx_value args) {
  shader_input_values(context);
  return gdx_identify(zxv_object(), GDX_SHADERS "DefaultShader.Inputs");
}

static zx_value shader_inputs_class(zx_value context) {
  zx_value type = zxv_bind(shader_inputs_new, context);
  for (int i = 0; i < u_count(shader_inputs); i++) {
    zxv_define_property(type, zxv_string(shader_inputs[i].name),
                        zxv_record("get", u_bind(shader_input_get, context, i, 0)));
  }
  return gdx_register(type, GDX_SHADERS "DefaultShader.Inputs",
                      GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL);
}
#endif
