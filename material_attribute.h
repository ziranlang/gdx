#ifndef GDX_MATERIAL_ATTRIBUTE_H
#define GDX_MATERIAL_ATTRIBUTE_H
#include "value.h"

/* libGDX assigns attribute bits in class initialization order. Reading a
 * constant alias does not initialize its declaring Java class. */
enum {
  MA_COLOR,
  MA_FLOAT,
  MA_INT,
  MA_BLEND,
  MA_DEPTH,
  MA_DIRECTIONAL,
  MA_POINT,
  MA_SPOT,
  MA_TEXTURE,
  MA_CUBEMAP
};

#include "material_texture.h"

typedef struct {
  const char *name, *alias, *factory;
} MaterialAlias;

static const MaterialAlias material_aliases[] = {
    {"Diffuse", "diffuseColor", "createDiffuse"},
    {"Specular", "specularColor", "createSpecular"},
    {"Ambient", "ambientColor", "createAmbient"},
    {"Emissive", "emissiveColor", "createEmissive"},
    {"Reflection", "reflectionColor", "createReflection"},
    {"AmbientLight", "ambientLightColor", "createAmbientLight"},
    {"Fog", "fogColor", "createFog"},
    {"Shininess", "shininess", "createShininess"},
    {"AlphaTest", "alphaTest", "createAlphaTest"},
    {"CullFace", "cullface", "createCullFace"},
    {"Type", "blended", NULL},
    {"Type", "depthStencil", NULL},
    {"Type", "directionalLights", NULL},
    {"Type", "pointLights", NULL},
    {"Type", "spotLights", NULL},
    {"Diffuse", "diffuseTexture", "createDiffuse"},
    {"Specular", "specularTexture", "createSpecular"},
    {"Bump", "bumpTexture", "createBump"},
    {"Normal", "normalTexture", "createNormal"},
    {"Ambient", "ambientTexture", "createAmbient"},
    {"Emissive", "emissiveTexture", "createEmissive"},
    {"Reflection", "reflectionTexture", "createReflection"},
    {"EnvironmentMap", "environmentCubemap", NULL}};
static const int material_offsets[] = {0, 7, 9, 10, 11, 12, 13, 14, 15, 22, 23};

static int material_bit(uint64_t type) {
  if (!type) {
    return 64;
  }
  int i = 0;
  while (!(type & 1)) {
    i++;
    type >>= 1;
  }
  return i;
}

static zx_value material_lookup(zx_value binding, zx_value args) {
  zx_value names = u_at(binding, 0), key = u_at(args, 0);
  if (u_int(binding, 1)) {
    int bit = material_bit((uint64_t)gdx_long(u_value_number(key)));
    return bit < zxv_length(names) ? u_at(names, bit) : zxv_null();
  }
  if (u_is_null(key) && zxv_length(names)) {
    record_null();
  }
  for (int i = 0; i < zxv_length(names); i++) {
    if (zxv_equal(key, u_at(names, i))) {
      return zxv_number(ldexp(1, i));
    }
  }
  return zxv_number(0);
}

/* An attribute of a program: a class that extends Attribute and registers its type. */
enum { ATTRIBUTE_HASH, ATTRIBUTE_TEXT, ATTRIBUTE_EQUALS };

static zx_value attribute_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), names = u_at(binding, 2), other = u_at(args, 0),
           none = zxv_array();
  int op = u_int(binding, 1),
      bit = material_bit((uint64_t)gdx_long(u_num(self, "type")));
  if (op == ATTRIBUTE_HASH) {
    return zxv_number(7489 * bit);
  }
  if (op == ATTRIBUTE_TEXT) {
    return bit < zxv_length(names) ? u_at(names, bit) : zxv_null();
  }
  return zxv_boolean(zxv_equal(self, other) ||
                     (u_is_object(other) &&
                      zxv_equal(u_get(self, "type"), u_get(other, "type")) &&
                      u_is_function(u_get(other, "hashCode")) &&
                      zxv_equal(gdx_invoke(self, "hashCode", none),
                                gdx_invoke(other, "hashCode", none))));
}

static zx_value attribute_new(zx_value names, zx_value args) {
  zx_value self = zxv_record("type", u_at(args, 0)), methods;
  if (gdx_class(self, "attribute", 0, &methods)) {
    static const char *const shared[] = {"hashCode", "toString", "equals"};
    for (int i = 0; i < u_count(shared); i++) {
      gdx_share_with(methods, shared[i], attribute_method,
                     zxv_list(zxv_number(i), names));
    }
    gdx_identify(methods, "com.badlogic.gdx.graphics.g3d.Attribute");
  }
  return self;
}

/* A name keeps the bit that it has. */
static zx_value attribute_register(zx_value names, zx_value args) {
  zx_value known = material_lookup(zxv_list(names, zxv_number(0)), args);
  if (zxv_as_number(known)) {
    return known;
  }
  u_push(names, u_at(args, 0));
  return zxv_number(ldexp(1, (int)zxv_length(names) - 1));
}

static zx_value material_registry(void) {
  zx_value names = zxv_array(), type = zxv_bind(attribute_new, names);
  u_set(type, "names", names);
  u_set(type, "register", zxv_bind(attribute_register, names));
  u_set(type, "getAttributeType", u_bind(material_lookup, names, 0, 0));
  u_set(type, "getAttributeAlias", u_bind(material_lookup, names, 1, 0));
  return type;
}

static unsigned material_init(zx_value cls) {
  unsigned first = u_num(cls, "first");
  if (first) {
    return first;
  }
  int kind = u_num(cls, "kind");
  zx_value names = u_get(u_get(cls, "registry"), "names");
  first = 1u << (int)zxv_length(names);
  for (int i = material_offsets[kind]; i < material_offsets[kind + 1]; i++) {
    u_push(names, zxv_string(material_aliases[i].alias));
  }
  u_number(cls, "first", first);
  return first;
}

static int material_is(zx_value cls, uint64_t mask) {
  unsigned first = material_init(cls);
  int kind = u_num(cls, "kind");
  if (kind == MA_BLEND || (kind >= MA_DIRECTIONAL && kind <= MA_SPOT)) {
    return (mask & first) == mask;
  }
  unsigned count = material_offsets[kind + 1] - material_offsets[kind];
  return (mask & (first * ((1u << count) - 1))) != 0;
}

static zx_value material_type(zx_value binding, zx_value args) {
  zx_value cls = u_at(binding, 0);
  int index = u_int(binding, 1);
  if (index < 0) {
    return zxv_boolean(material_is(cls, (uint64_t)gdx_long(u_at_number(args, 0))));
  }
  return zxv_number(material_init(cls) << index);
}

static uint32_t material_hash(zx_value self) {
  uint32_t h = 7489u * material_bit((uint64_t)gdx_long(u_num(self, "type")));
  int kind = u_num(u_get(self, "__attribute"), "kind");
  if (kind >= MA_TEXTURE) {
    uint32_t sampler = descriptor_hash(u_get(self, "textureDescription"));
    if (kind == MA_CUBEMAP) {
      return 967u * h + sampler;
    }
    h = 991u * h + sampler;
    for (int i = 0; i < 4; i++) {
      h = 991u * h + gdx_float_bits(u_num(self, uv_fields[i]));
    }
    return 991u * h + (uint32_t)gdx_i32(u_num(self, "uvIndex"));
  }
  if (kind >= MA_DIRECTIONAL) {
    return material_light_hash(u_get(self, "lights"), h, kind);
  }
  if (kind == MA_COLOR) {
    return 953u * h + (uint32_t)gdx_i32(zxv_as_number(
                          zxv_method0(u_get(self, "color"), "toIntBits")));
  }
  if (kind == MA_FLOAT) {
    return 977u * h + gdx_float_bits(u_num(self, "value"));
  }
  if (kind == MA_INT) {
    return 983u * h + (uint32_t)gdx_i32(u_num(self, "value"));
  }
  if (kind == MA_BLEND) {
    h = 947u * h + zxv_truth(u_get(self, "blended"));
    h = 947u * h + (uint32_t)gdx_i32(u_num(self, "sourceFunction"));
    h = 947u * h + (uint32_t)gdx_i32(u_num(self, "destFunction"));
    return 947u * h + gdx_float_bits(u_num(self, "opacity"));
  }
  h = 971u * h + (uint32_t)gdx_i32(u_num(self, "depthFunc"));
  h = 971u * h + gdx_float_bits(u_num(self, "depthRangeNear"));
  h = 971u * h + gdx_float_bits(u_num(self, "depthRangeFar"));
  return 971u * h + zxv_truth(u_get(self, "depthMask"));
}

static int material_float_compare(double a, double b) {
  return fabsf((float)a - (float)b) <= 0.000001f ? 0 : a < b ? -1 : 1;
}

static int material_compare(zx_value self, zx_value other, int kind) {
  if (u_is_null(other)) {
    record_null();
  }
  double delta = u_num(self, "type") - u_num(other, "type");
  if (delta != 0) {
    if (kind >= MA_DIRECTIONAL && kind <= MA_TEXTURE) {
      return delta < 0 ? -1 : 1;
    }
    return gdx_i32(delta);
  }
  if (!zxv_equal(u_get(self, "__attribute"), u_get(other, "__attribute"))) {
    json_error("ClassCastException");
  }
  if (kind >= MA_TEXTURE) {
    int cmp = descriptor_compare(u_get(self, "textureDescription"),
                                 u_get(other, "textureDescription"));
    if (cmp || kind == MA_CUBEMAP) {
      return cmp;
    }
    cmp = gdx_i32(u_num(self, "uvIndex") - u_num(other, "uvIndex"));
    for (int i = 0; i < 4 && !cmp; i++) {
      const char *key = uv_fields[(i + 2) % 4];
      cmp = material_float_compare(u_num(self, key), u_num(other, key));
    }
    return cmp;
  }
  if (kind >= MA_DIRECTIONAL) {
    return 0;
  }
  if (kind == MA_COLOR) {
    return gdx_i32(zxv_as_number(zxv_method0(u_get(other, "color"), "toIntBits")) -
                   zxv_as_number(zxv_method0(u_get(self, "color"), "toIntBits")));
  }
  if (kind == MA_FLOAT) {
    return material_float_compare(u_num(self, "value"), u_num(other, "value"));
  }
  if (kind == MA_INT) {
    return gdx_i32(u_num(self, "value") - u_num(other, "value"));
  }
  if (kind == MA_BLEND) {
    int order = zxv_truth(u_get(self, "blended")) - zxv_truth(u_get(other, "blended"));
    if (order) {
      return order;
    }
    delta = u_num(self, "sourceFunction") - u_num(other, "sourceFunction");
    if (delta) {
      return gdx_i32(delta);
    }
    delta = u_num(self, "destFunction") - u_num(other, "destFunction");
    if (delta) {
      return gdx_i32(delta);
    }
    return -material_float_compare(u_num(self, "opacity"), u_num(other, "opacity"));
  }
  delta = u_num(self, "depthFunc") - u_num(other, "depthFunc");
  if (delta) {
    return gdx_i32(delta);
  }
  int order =
      zxv_truth(u_get(other, "depthMask")) - zxv_truth(u_get(self, "depthMask"));
  if (order) {
    return order;
  }
  order = material_float_compare(u_num(self, "depthRangeNear"),
                                 u_num(other, "depthRangeNear"));
  return order ? order
               : material_float_compare(u_num(self, "depthRangeFar"),
                                        u_num(other, "depthRangeFar"));
}

static zx_value material_new(zx_value cls, zx_value args);

static zx_value material_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), cls = u_get(self, "__attribute"),
           other = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == 0) {
    return material_new(cls, zxv_list(self));
  }
  if (op == 1) {
    return zxv_number((int32_t)material_hash(self));
  }
  if (op == 2) {
    return zxv_number(material_compare(self, other, u_num(cls, "kind")));
  }
  if (op == 3) {
    return zxv_method1(u_get(cls, "registry"), "getAttributeAlias",
                       u_get(self, "type"));
  }
  return zxv_boolean(zxv_equal(self, other) ||
                     (u_is_object(other) &&
                      !u_is_undefined(u_get(other, "__attribute")) &&
                      zxv_equal(u_get(self, "type"), u_get(other, "type")) &&
                      material_hash(self) == material_hash(other)));
}

static void material_blend(zx_value self, zx_value args, int copy) {
  zx_value first = u_at(args, 0), blend = zxv_boolean(1), source = zxv_number(770),
           dest = zxv_number(771), opacity = zxv_number(1);
  int n = zxv_length(args);
  if (copy) {
    blend = u_get(first, "blended");
    source = u_get(first, "sourceFunction");
    dest = u_get(first, "destFunction");
    opacity = u_get(first, "opacity");
  } else if (n == 1 && zxv_is_number(first)) {
    opacity = first;
  } else if (n == 2 && zxv_value_type(first) == ZXV_BOOLEAN) {
    blend = first;
    opacity = u_at(args, 1);
  } else if (n >= 2) {
    int i = n == 4;
    if (i) {
      blend = first;
    }
    source = u_at(args, i);
    dest = u_at(args, i + 1);
    if (n >= 3) {
      opacity = u_at(args, i + 2);
    }
  }
  gdx_number_field(self, "blended", 4, blend);
  gdx_number_field(self, "sourceFunction", 1, source);
  gdx_number_field(self, "destFunction", 1, dest);
  gdx_number_field(self, "opacity", 0, opacity);
}

static void material_depth(zx_value self, zx_value args, int copy) {
  zx_value first = u_at(args, 0), func = zxv_number(515), near = zxv_number(0),
           far = zxv_number(1), mask = zxv_boolean(1);
  int n = zxv_length(args), i = n == 5;
  if (copy) {
    func = u_get(first, "depthFunc");
    near = u_get(first, "depthRangeNear");
    far = u_get(first, "depthRangeFar");
    mask = u_get(first, "depthMask");
  } else if (n == 1 && zxv_value_type(first) == ZXV_BOOLEAN) {
    mask = first;
  } else if (n) {
    func = u_at(args, i);
    if (n == 2) {
      mask = u_at(args, 1);
    }
    if (n >= 3) {
      near = u_at(args, i + 1);
      far = u_at(args, i + 2);
    }
    if (n >= 4) {
      mask = u_at(args, i + 3);
    }
  }
  gdx_number_field(self, "depthFunc", 1, func);
  gdx_number_field(self, "depthRangeNear", 0, near);
  gdx_number_field(self, "depthRangeFar", 0, far);
  gdx_number_field(self, "depthMask", 4, mask);
}

static const char *material_classes[] = {
    [MA_COLOR] = "com.badlogic.gdx.graphics.g3d.attributes.ColorAttribute",
    [MA_FLOAT] = "com.badlogic.gdx.graphics.g3d.attributes.FloatAttribute",
    [MA_INT] = "com.badlogic.gdx.graphics.g3d.attributes.IntAttribute",
    [MA_BLEND] = "com.badlogic.gdx.graphics.g3d.attributes.BlendingAttribute",
    [MA_DEPTH] = "com.badlogic.gdx.graphics.g3d.attributes.DepthTestAttribute",
    [MA_DIRECTIONAL] =
        "com.badlogic.gdx.graphics.g3d.attributes.DirectionalLightsAttribute",
    [MA_POINT] = "com.badlogic.gdx.graphics.g3d.attributes.PointLightsAttribute",
    [MA_SPOT] = "com.badlogic.gdx.graphics.g3d.attributes.SpotLightsAttribute",
    [MA_TEXTURE] = "com.badlogic.gdx.graphics.g3d.attributes.TextureAttribute",
    [MA_CUBEMAP] = "com.badlogic.gdx.graphics.g3d.attributes.CubemapAttribute"};

static zx_value material_new(zx_value cls, zx_value args) {
  unsigned start = material_init(cls);
  int kind = u_num(cls, "kind"), n = gdx_count(args);
  zx_value first = u_at(args, 0), self = zxv_object();
  int copy = n == 1 && u_is_object(first);
  if (n == 1 && u_is_null(first) && kind != MA_BLEND) {
    record_null();
  }
  zx_value type = copy ? u_get(first, "type")
                  : (kind <= MA_INT || n == 5 || kind >= MA_TEXTURE)
                      ? first
                      : zxv_number(start);
  if ((kind == MA_COLOR || kind == MA_DEPTH || kind >= MA_TEXTURE) &&
      !material_is(cls, (uint64_t)gdx_long(u_value_number(type)))) {
    gdx_raise("GdxRuntimeException", "Invalid type specified", 0, 0, 0);
  }
  zx_value shared;
  if (gdx_class(self, "material", kind, &shared)) {
    static const char *const methods[] = {"copy", "hashCode", "compareTo", "toString",
                                          "equals"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], material_method, i, 0);
    }
    gdx_implement(shared, "com.badlogic.gdx.graphics.g3d.Attribute");
    gdx_identify(shared, material_classes[kind]);
  }
  u_set(self, "type", type);
  u_set(self, "__attribute", cls);
  if (kind == MA_COLOR) {
    zx_value color = zxv_call0(zxv_import("./color.c", "Color"));
    if (copy) {
      zxv_method1(color, "set", u_get(first, "color"));
    } else if (n == 2 && !u_is_null(u_at(args, 1))) {
      zxv_method1(color, "set", u_at(args, 1));
    } else if (n == 5) {
      gdx_invoke(color, "set",
                 zxv_list(u_at(args, 1), u_at(args, 2), u_at(args, 3), u_at(args, 4)));
    }
    u_set(self, "color", color);
  } else if (kind == MA_INT || kind == MA_FLOAT) {
    gdx_number_field(self, "value", kind == MA_INT,
                     copy     ? u_get(first, "value")
                     : n == 2 ? u_at(args, 1)
                              : zxv_number(0));
  } else if (kind == MA_BLEND) {
    material_blend(self, args, copy);
  } else if (kind == MA_DEPTH) {
    material_depth(self, args, copy);
  } else if (kind >= MA_TEXTURE) {
    material_texture(self, args, copy, kind == MA_CUBEMAP);
  } else {
    zx_value lights = zxv_call1(zxv_import("./collections.c", "Array"), zxv_number(1));
    if (copy) {
      zxv_method1(lights, "addAll", u_get(first, "lights"));
    }
    u_set(self, "lights", lights);
  }

  return self;
}

static zx_value material_factory(zx_value binding, zx_value args) {
  zx_value ctor_args = zxv_array();
  u_push(ctor_args, material_type(binding, args));
  for (int i = 0; i < zxv_length(args); i++) {
    u_push(ctor_args, u_at(args, i));
  }
  return material_new(u_at(binding, 0), ctor_args);
}

static zx_value material_class(zx_value registry, int kind) {
  zx_value cls = zxv_record("registry", registry, "kind", zxv_number(kind), "first",
                            zxv_number(0));
  zx_value ctor = zxv_bind(material_new, cls);
  if (kind >= MA_DIRECTIONAL && kind <= MA_SPOT) {
    u_set(registry, material_aliases[material_offsets[kind]].alias, cls);
  }
  for (int i = material_offsets[kind]; i < material_offsets[kind + 1]; i++) {
    const MaterialAlias *a = &material_aliases[i];
    int index = i - material_offsets[kind];
    zx_value key = zxv_string(a->name);
    zx_value alias = kind >= MA_BLEND && kind <= MA_SPOT
                         ? zxv_string("Alias")
                         : zxv_concat(key, zxv_string("Alias"));
    zxv_set(ctor, alias, zxv_string(a->alias));
    zxv_define_property(ctor, key,
                        zxv_record("get", u_bind(material_type, cls, index, 0),
                                   "enumerable", zxv_boolean(1)));
    if (a->factory) {
      u_set(ctor, a->factory, u_bind(material_factory, cls, index, 0));
    }
  }
  if (kind == MA_COLOR || kind >= MA_BLEND) {
    u_set(ctor, "is", u_bind(material_type, cls, -1, 0));
  }
  return ctor;
}
#endif
