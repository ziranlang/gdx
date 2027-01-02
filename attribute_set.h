#ifndef GDX_ATTRIBUTE_SET_H
#define GDX_ATTRIBUTE_SET_H

/* Keep the libGDX array in type order at every insertion. Replacement keeps
 * the original slot. The mask is independent of iterator mutations. */
enum { AS_BASE, AS_MATERIAL, AS_ENVIRONMENT };

enum {
  AS_MASK,
  AS_HAS,
  AS_SIZE,
  AS_GET,
  AS_SET,
  AS_CLEAR,
  AS_REMOVE,
  AS_COMPARE,
  AS_ORDER,
  AS_ITERATOR,
  AS_SAME,
  AS_EQUALS,
  AS_HASH,
  AS_VALUE_HASH,
  AS_SORT,
  AS_COPY,
  AS_ADD
};

static int64_t attributes_type(zx_value attr) {
  if (u_is_null(attr)) {
    record_null();
  }
  return gdx_long(u_num(attr, "type"));
}

static int attributes_slot(zx_value list, int64_t type) {
  for (int i = 0; i < u_num(list, "size"); i++) {
    zx_value attr = u_at(u_get(list, "items"), i);
    if (attributes_type(attr) == type) {
      return i;
    }
  }
  return -1;
}

static void attributes_set(zx_value self, zx_value attr) {
  int64_t type = attributes_type(attr), mask = gdx_long(u_num(self, "mask"));
  zx_value list = u_get(self, "__attributes");
  int slot = type && (mask & type) == type ? attributes_slot(list, type) : -1;
  if (slot >= 0) {
    zxv_method2(list, "set", zxv_number(slot), attr);
    return;
  }
  int i = u_num(list, "size");
  while (i > 0 && gdx_i32((double)type -
                          attributes_type(u_at(u_get(list, "items"), i - 1))) < 0) {
    i--;
  }
  zxv_method2(list, "insert", zxv_number(i), attr);
  u_number(self, "mask", mask | type);
}

static void attributes_remove(zx_value self, int64_t mask) {
  zx_value list = u_get(self, "__attributes");
  int64_t bits = gdx_long(u_num(self, "mask"));
  for (int i = (int)u_num(list, "size") - 1; i >= 0; i--) {
    int64_t type = attributes_type(u_at(u_get(list, "items"), i));
    if ((mask & type) == type) {
      zxv_method1(list, "removeIndex", zxv_number(i));
      bits &= ~type;
    }
  }
  u_number(self, "mask", bits);
}

static uint32_t attributes_hash(zx_value self) {
  zx_value list = u_get(self, "__attributes");
  uint64_t mask = (uint64_t)gdx_long(u_num(self, "mask")), h = 71 + mask;
  uint32_t m = 1;
  for (int i = 0; i < u_num(list, "size"); i++) {
    zx_value attr = u_at(u_get(list, "items"), i);
    int32_t code = gdx_i32(zxv_as_number(zxv_method0(attr, "hashCode")));
    m = (m * 7u) & 65535u;
    h += mask * (uint64_t)(int64_t)code * m;
  }
  return (uint32_t)(h ^ (h >> 32));
}

static zx_value attributes_compare(zx_value self, zx_value other, int op, int values) {
  int order = op == AS_ORDER;
  if (zxv_equal(self, other)) {
    return order ? zxv_number(0) : zxv_boolean(1);
  }
  if (!u_is_object(other) || u_is_undefined(u_get(other, "__attributes"))) {
    if (order) {
      record_null();
    }
    return zxv_boolean(0);
  }
  if (op == AS_EQUALS && u_num(self, "__setKind") == AS_MATERIAL) {
    if (u_num(other, "__setKind") != AS_MATERIAL) {
      return zxv_boolean(0);
    }
    if (u_is_null(u_get(other, "id"))) {
      record_null();
    }
    if (!zxv_equal(u_get(self, "id"), u_get(other, "id"))) {
      return zxv_boolean(0);
    }
  }
  double a = u_num(self, "mask"), b = u_num(other, "mask");
  if (a != b) {
    return order ? zxv_number(a < b ? -1 : 1) : zxv_boolean(0);
  }
  if (op == AS_SAME && !values) {
    return zxv_boolean(1);
  }
  zx_value left = u_get(self, "__attributes"), right = u_get(other, "__attributes");
  for (int i = 0; i < u_num(left, "size"); i++) {
    zx_value x = u_at(u_get(left, "items"), i),
             y = zxv_method1(right, "get", zxv_number(i));
    if (order) {
      double c = zxv_as_number(zxv_method1(x, "compareTo", y));
      if (c) {
        return zxv_number(c < 0 ? -1 : 1);
      }
    } else if (!zxv_truth(zxv_method1(x, "equals", y))) {
      return zxv_boolean(0);
    }
  }
  return order ? zxv_number(0) : zxv_boolean(1);
}

static void environment_light(zx_value self, zx_value light, int add) {
  static const char *const names[] = {"directionalLights", "pointLights", "spotLights"};
  if (!u_is_object(light) || !zxv_is_number(u_get(light, "lightType"))) {
    gdx_raise("GdxRuntimeException", "Unknown light type", 0, 0, 0);
  }
  int kind = u_num(light, "lightType");
  if (kind < 1 || kind > 3) {
    gdx_raise("GdxRuntimeException", "Unknown light type", 0, 0, 0);
  }
  zx_value cls = u_get(u_get(self, "__registry"), names[kind - 1]);
  unsigned type = material_init(cls);
  zx_value list = u_get(self, "__attributes");
  int index = attributes_slot(list, type);
  if (index < 0 && !add) {
    return;
  }
  zx_value attr =
      index < 0 ? material_new(cls, zxv_array()) : u_at(u_get(list, "items"), index);
  if (index < 0) {
    attributes_set(self, attr);
  }
  zx_value lights = u_get(attr, "lights");
  if (add) {
    zxv_method1(lights, "add", light);
  } else {
    zxv_method2(lights, "removeValue", light, zxv_boolean(0));
    if (!u_num(lights, "size")) {
      attributes_remove(self, type);
    }
  }
}

static void attributes_apply(zx_value self, zx_value args, int start, int op,
                             int copy) {
  zx_value first = u_at(args, start);
  int n = zxv_length(args);
  if (n == start + 1 && zxv_is_array(first)) {
    args = first;
    start = 0;
    n = zxv_length(args);
  } else if (n == start + 1 && u_is_object(first) &&
             u_is_function(u_get(first, "iterator"))) {
    zx_value iter = zxv_method0(first, "iterator");
    while (zxv_truth(zxv_method0(iter, "hasNext"))) {
      zx_value item = zxv_method0(iter, "next");
      if (op == AS_SET) {
        attributes_set(self, copy ? zxv_method0(item, "copy") : item);
      } else {
        environment_light(self, item, op == AS_ADD);
      }
    }
    return;
  }
  for (int i = start; i < n; i++) {
    if (op == AS_SET) {
      attributes_set(self, u_at(args, i));
    } else {
      environment_light(self, u_at(args, i), op == AS_ADD);
    }
  }
}

static zx_value attributes_new(zx_value binding, zx_value args);

static zx_value attributes_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), list = u_get(self, "__attributes"),
           first = u_at(args, 0), second = u_at(args, 1);
  int op = u_int(binding, 1), kind = u_num(self, "__setKind");
  int64_t mask = gdx_long(u_num(self, "mask"));
  if (op == AS_MASK) {
    return zxv_number(mask);
  }
  if (op == AS_SIZE) {
    return u_get(list, "size");
  }
  if (op == AS_ITERATOR) {
    return zxv_method0(list, "iterator");
  }
  if (op == AS_HAS || op == AS_GET) {
    int pair = zxv_length(args) == 2;
    int64_t type = gdx_long(u_at_number(args, pair ? 1 : 0));
    int has = type && (mask & type) == type;
    if (op == AS_HAS) {
      return zxv_boolean(has);
    }
    if (pair && (u_is_null(first) ||
                 (u_is_object(first) && u_is_function(u_get(first, "add"))))) {
      for (int i = 0; i < u_num(list, "size"); i++) {
        zx_value attr = u_at(u_get(list, "items"), i);
        if (attributes_type(attr) & type) {
          if (u_is_null(first)) {
            record_null();
          }
          zxv_method1(first, "add", attr);
        }
      }
      return first;
    }
    int index = has ? attributes_slot(list, type) : -1;
    return index < 0 ? zxv_null() : u_at(u_get(list, "items"), index);
  }
  if (op == AS_COMPARE) {
    return zxv_number(
        gdx_i32((double)attributes_type(first) - attributes_type(second)));
  }
  if (op == AS_ORDER || op == AS_SAME || op == AS_EQUALS) {
    return attributes_compare(self, first, op, zxv_truth(second));
  }
  if (op == AS_HASH || op == AS_VALUE_HASH) {
    uint32_t h = attributes_hash(self);
    if (op == AS_HASH && kind == AS_MATERIAL) {
      if (u_is_null(u_get(self, "id"))) {
        record_null();
      }
      h += 3u * gdx_java_string_hash(u_get(self, "id"));
    }
    return zxv_number((int32_t)h);
  }
  if (op == AS_COPY) {
    return attributes_new(zxv_list(u_get(self, "__registry"), zxv_number(AS_MATERIAL)),
                          zxv_list(self));
  }
  if (op == AS_CLEAR) {
    u_number(self, "mask", 0);
    zxv_method0(list, "clear");
  } else if (op == AS_REMOVE && (kind != AS_ENVIRONMENT || zxv_is_number(first))) {
    attributes_remove(self, gdx_long(u_at_number(args, 0)));
  } else if (op == AS_SET || op == AS_ADD || op == AS_REMOVE) {
    attributes_apply(self, args, 0, op, 0);
    if (op != AS_SET) {
      return self;
    }
  }
  return zxv_undefined();
}

static void attributes_share(zx_value methods, int kind) {
  static const char *const names[] = {"getMask",   "has",
                                      "size",      "get",
                                      "set",       "clear",
                                      "remove",    "compare",
                                      "compareTo", "iterator",
                                      "same",      "equals",
                                      "hashCode",  "attributesHash",
                                      "sort",      "copy",
                                      "add"};
  for (int i = 0; i < u_count(names); i++) {
    if ((i == AS_COPY && kind != AS_MATERIAL) ||
        (i == AS_ADD && kind != AS_ENVIRONMENT)) {
      continue;
    }
    gdx_share(methods, names[i], attributes_method, i, 0);
  }
  static const char *const classes[] = {"com.badlogic.gdx.graphics.g3d.Attributes",
                                        "com.badlogic.gdx.graphics.g3d.Material",
                                        "com.badlogic.gdx.graphics.g3d.Environment"};
  gdx_implement(methods, "com.badlogic.gdx.graphics.g3d.Attributes");
  gdx_identify(methods, classes[kind]);
}

static zx_value attributes_new(zx_value binding, zx_value args) {
  zx_value registry = u_at(binding, 0), first = u_at(args, 0);
  int kind = u_int(binding, 1);
  zx_value list = zxv_call0(zxv_import("./collections.c", "Array"));
  zx_value self = zxv_record("__attributes", list, "mask", zxv_number(0), "__setKind",
                             zxv_number(kind), "__registry", registry);
  zx_value methods;
  if (gdx_class(self, "attributes", kind, &methods)) {
    attributes_share(methods, kind);
  }
  if (kind == AS_ENVIRONMENT) {
    u_set(self, "shadowMap", zxv_null());
  }
  if (kind == AS_MATERIAL) {
    int named = zxv_is_string(first) || u_is_null(first);
    zx_value source = u_at(args, named);
    int copy = u_is_object(source) &&
               zxv_equal(u_get(source, "__setKind"), zxv_number(AS_MATERIAL));
    zx_value id = first;
    if (!named) {
      if (copy) {
        id = u_get(source, "id");
      } else {
        static unsigned counter = 0;
        id = zxv_concat(zxv_string("mtl"), zxv_to_string(zxv_number(++counter)));
      }
    }
    u_set(self, "id", id);
    attributes_apply(self, args, named, AS_SET, copy);
  }
  return self;
}
#endif
