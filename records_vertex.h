#ifndef GDX_RECORDS_VERTEX_H
#define GDX_RECORDS_VERTEX_H
/* Vertex layout metadata only. Buffer allocation, upload and draw entry points
 * are separate graphics-provider capabilities and are not implemented here. */
static zx_value vertex_value(zx_value args);

enum { V_COPY, V_EQUAL, V_KEY, V_BYTES, V_HASH };

static zx_value vertex_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), other = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == V_COPY) {
    return vertex_value(zxv_list(u_get(self, "usage"), u_get(self, "numComponents"),
                                 u_get(self, "type"), u_get(self, "normalized"),
                                 u_get(self, "alias"), u_get(self, "unit")));
  }
  int key =
      ((int)u_num(self, "__usageIndex") << 8) + (gdx_i32(u_num(self, "unit")) & 255);
  if (op == V_KEY) {
    return zxv_number(key);
  }
  if (op == V_BYTES) {
    int type = u_num(self, "type"),
        width = type == 5124 || type == 5125 || type == 5126 || type == 5132 ? 4
                : type == 5122 || type == 5123                               ? 2
                : type == 5120 || type == 5121                               ? 1
                                                                             : 0;
    return zxv_number(gdx_i32((double)width * u_num(self, "numComponents")));
  }
  if (op == V_HASH) {
    zx_value alias = u_get(self, "alias");
    if (u_is_null(alias)) {
      record_null();
    }
    uint32_t hash =
        (uint32_t)key * 541 + (uint32_t)gdx_i32(u_num(self, "numComponents"));
    return zxv_number(gdx_i32(hash * 541 + gdx_java_string_hash(alias)));
  }
  if (!u_is_object(other) || !zxv_truth(u_get(other, "__gdxVertexAttribute"))) {
    return zxv_boolean(0);
  }
  static const char *const fields[] = {"usage", "numComponents", "type", "normalized"};
  for (int i = 0; i < 4; i++) {
    if (!zxv_equal(u_get(self, fields[i]), u_get(other, fields[i]))) {
      return zxv_boolean(0);
    }
  }
  zx_value alias = u_get(self, "alias");
  if (u_is_null(alias)) {
    record_null();
  }
  return zxv_boolean(zxv_equal(alias, u_get(other, "alias")) &&
                     zxv_equal(u_get(self, "unit"), u_get(other, "unit")));
}

static zx_value vertex_value(zx_value args) {
  zx_value self = zxv_object();
  int explicit_type = zxv_length(args) >= 5;
  int usage = gdx_i32(u_at_number(args, 0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"copy", "equals", "getKey", "getSizeInBytes",
                                        "hashCode"};
    gdx_share_number(methods, "usage", 1);
    gdx_share_number(methods, "numComponents", 1);
    gdx_share_number(methods, "type", 1);
    gdx_share_number(methods, "normalized", 4);
    gdx_share_number(methods, "offset", 1);
    gdx_share_number(methods, "unit", 1);
    u_set(methods, "__gdxVertexAttribute", zxv_boolean(1));
    for (int i = 0; i < 5; i++) {
      gdx_share(methods, names[i], vertex_method, i, 0);
    }
    gdx_identify(methods, "com.badlogic.gdx.graphics.VertexAttribute");
  }
  zxv_set_prototype(self, methods);
  zxv_set(self, zxv_string("usage"), gdx_field_number(zxv_number(usage), 1));
  zxv_set(self, zxv_string("numComponents"), gdx_field_number(u_at(args, 1), 1));
  zxv_set(self, zxv_string("type"),
          gdx_field_number(
              explicit_type ? u_at(args, 2) : zxv_number(usage == 4 ? 5121 : 5126), 1));
  zxv_set(self, zxv_string("normalized"),
          gdx_field_number(explicit_type ? u_at(args, 3) : zxv_boolean(usage == 4), 4));
  zxv_set(self, zxv_string("offset"), gdx_field_number(zxv_number(0), 1));
  zxv_set(self, zxv_string("unit"),
          gdx_field_number(u_is_undefined(u_at(args, explicit_type ? 5 : 3))
                               ? zxv_number(0)
                               : u_at(args, explicit_type ? 5 : 3),
                           1));
  u_set(self, "alias", u_at(args, explicit_type ? 4 : 2));

  uint32_t bits = (uint32_t)usage;
  int index = 0;
  if (!bits) {
    index = 32;
  } else {
    while (!(bits & 1)) {
      bits >>= 1;
      index++;
    }
  }
  u_number(self, "__usageIndex", index);

  return self;
}

static zx_value vertex_constructor(zx_value binding, zx_value args) {
  return vertex_value(args);
}

static zx_value vertex_static(zx_value binding, zx_value args) {
  int op = zxv_as_number(binding), unit = gdx_i32(u_at_number(args, 0));
  static const int usage[] = {1, 16, 8, 4, 2, 128, 256, 64},
                   components[] = {3, 2, 3, 4, 4, 3, 3, 2};
  static const char *const aliases[] = {"a_position", "a_texCoord",  "a_normal",
                                        "a_color",    "a_color",     "a_tangent",
                                        "a_binormal", "a_boneWeight"};
  zx_value alias = zxv_string(aliases[op]);
  if (op == 1 || op == 7) {
    alias = zxv_concat(alias, zxv_to_string(zxv_number(unit)));
  } else {
    unit = 0;
  }
  return vertex_value(zxv_list(zxv_number(usage[op]), zxv_number(components[op]), alias,
                               zxv_number(unit)));
}

static zx_value vertex_class(void) {
  zx_value ctor = zxv_bind(vertex_constructor, zxv_undefined());
  static const char *const names[] = {"Position",    "TexCoords",     "Normal",
                                      "ColorPacked", "ColorUnpacked", "Tangent",
                                      "Binormal",    "BoneWeight"};
  for (int i = 0; i < 8; i++) {
    u_set(ctor, names[i], zxv_bind(vertex_static, zxv_number(i)));
  }
  return ctor;
}
#endif
