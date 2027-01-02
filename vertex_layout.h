#ifndef GDX_VERTEX_LAYOUT_H
#define GDX_VERTEX_LAYOUT_H

/* VertexAttributes retains the attributes, but owns the list and assigns
 * byte offsets in declaration order. Unit counts are cached on first use. */
static zx_value layout_units(zx_value self, int usage) {
  const char *key = usage == 16 ? "_textures" : "_weights";
  zx_value cached = u_get(self, key);
  if (!u_is_undefined(cached)) {
    return cached;
  }
  zx_value items = u_get(self, "_layout");
  int count = 0;
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value attr = u_at(items, i);
    if (u_num(attr, "usage") == usage) {
      int n = gdx_i32(u_num(attr, "unit") + 1);
      if (n > count) {
        count = n;
      }
    }
  }
  u_number(self, key, count);
  return zxv_number(count);
}

static zx_value layout_cursor_method(zx_value binding, zx_value args) {
  zx_value cursor = u_at(binding, 0), items = u_get(cursor, "items");
  int op = u_int(binding, 1), index = u_num(cursor, "index");
  if (op == 2) {
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                         zxv_string("Remove not allowed.")));
  }
  if (op == 1 && index >= zxv_length(items)) {
    zxv_throw(zxv_record("name", zxv_string("NoSuchElementException"), "message",
                         zxv_to_string(zxv_number(index))));
  }
  if (!zxv_truth(u_get(cursor, "valid"))) {
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                         zxv_string("#iterator() cannot be used nested.")));
  }
  if (op == 0) {
    return zxv_boolean(index < zxv_length(items));
  }
  u_number(cursor, "index", index + 1);
  return u_at(items, index);
}

static zx_value layout_cursor(zx_value self) {
  zx_value settings = zxv_import("./collections.c", "Collections");
  zx_value cursor = zxv_undefined();
  int pool = !zxv_truth(u_get(settings, "allocateIterators"));
  if (pool) {
    zx_value current = u_get(self, "_active");
    if (!u_is_undefined(current)) {
      u_set(current, "valid", zxv_boolean(0));
    }
    cursor = u_get(self, "_spare");
    u_set(self, "_spare", current);
  }
  if (u_is_undefined(cursor)) {
    cursor = zxv_record("items", u_get(self, "_layout"));
    static const char *const names[] = {"hasNext", "next", "remove"};
    for (int i = 0; i < u_count(names); i++) {
      u_set(cursor, names[i], u_bind(layout_cursor_method, cursor, i, 0));
    }
  }
  u_set(cursor, "valid", zxv_boolean(1));
  u_number(cursor, "index", 0);
  if (pool) {
    u_set(self, "_active", cursor);
  }
  return cursor;
}

static zx_value layout_text(zx_value items) {
  zx_value parts = zxv_list(zxv_string("["));
  static const char *const names[] = {"alias", "usage", "numComponents", "offset"};
  for (int i = 0; i < zxv_length(items); i++) {
    for (int j = 0; j < u_count(names); j++) {
      u_push(parts, zxv_string(j ? ", " : "("));
      u_push(parts, zxv_to_string(u_get(u_at(items, i), names[j])));
    }
    u_push(parts, zxv_string(")\n"));
  }
  u_push(parts, zxv_string("]"));
  return zxv_method1(parts, "join", zxv_string(""));
}

/* Ordering ignores aliases, whereas equals compares them too. */
static zx_value layout_compare(zx_value self, zx_value other, int order) {
  if (zxv_equal(self, other)) {
    return order ? zxv_number(0) : zxv_boolean(1);
  }
  if (!u_is_object(other) || !zxv_is_array(u_get(other, "_layout"))) {
    if (order) {
      record_null();
    }
    return zxv_boolean(0);
  }
  zx_value left = u_get(self, "_layout"), right = u_get(other, "_layout");
  int n = zxv_length(left), m = zxv_length(right);
  if (n != m) {
    return order ? zxv_number(n - m) : zxv_boolean(0);
  }
  if (!order) {
    for (int i = 0; i < n; i++) {
      if (!zxv_truth(zxv_method1(u_at(left, i), "equals", u_at(right, i)))) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  }
  double a = u_num(self, "_usageMask"), b = u_num(other, "_usageMask");
  if (a != b) {
    return zxv_number(a < b ? -1 : 1);
  }
  static const char *const keys[] = {"usage", "unit", "numComponents", "normalized",
                                     "type"};
  for (int i = n - 1; i >= 0; i--) {
    for (int j = 0; j < u_count(keys); j++) {
      zx_value x = u_get(u_at(left, i), keys[j]), y = u_get(u_at(right, i), keys[j]);
      if (!zxv_equal(x, y)) {
        return zxv_number(j == 3 ? (zxv_truth(x) ? 1 : -1)
                                 : gdx_i32(zxv_as_number(x) - zxv_as_number(y)));
      }
    }
  }
  return zxv_number(0);
}

enum {
  VL_SIZE,
  VL_GET,
  VL_FIND,
  VL_OFFSET,
  VL_MASK,
  VL_PACK,
  VL_BONES,
  VL_TEX,
  VL_HASH,
  VL_TEXT,
  VL_EQUALS,
  VL_ORDER,
  VL_ITER
};

static zx_value layout_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), items = u_get(self, "_layout"), arg = u_at(args, 0);
  int op = u_int(binding, 1), n = zxv_length(items);
  if (op == VL_SIZE) {
    return zxv_number(n);
  }
  if (op == VL_GET) {
    int index = u_int(args, 0);
    if (index < 0 || index >= n) {
      gdx_no_item(index, n);
    }
    return u_at(items, index);
  }
  if (op == VL_FIND || op == VL_OFFSET) {
    for (int i = 0; i < n; i++) {
      zx_value attr = u_at(items, i);
      if (zxv_equal(u_get(attr, "usage"), arg)) {
        return op == VL_FIND ? attr : zxv_number((int)u_num(attr, "offset") / 4);
      }
    }
    if (op == VL_FIND) {
      return zxv_null();
    }
    return u_is_undefined(u_at(args, 1)) ? zxv_number(0) : u_at(args, 1);
  }
  if (op == VL_MASK || op == VL_PACK) {
    double mask = u_num(self, "_usageMask");
    return zxv_number(op == VL_PACK && mask >= 0 ? n * 4294967296.0 + mask : mask);
  }
  if (op == VL_BONES || op == VL_TEX) {
    return layout_units(self, op == VL_BONES ? 64 : 16);
  }
  if (op == VL_HASH) {
    uint64_t h = 61u * (uint64_t)n;
    for (int i = 0; i < n; i++) {
      int32_t code = gdx_i32(zxv_as_number(zxv_method0(u_at(items, i), "hashCode")));
      h = h * 61u + (uint64_t)(int64_t)code;
    }
    return zxv_number(gdx_i32((uint32_t)(h ^ (h >> 32))));
  }
  if (op == VL_TEXT) {
    return layout_text(items);
  }
  if (op == VL_ITER) {
    return layout_cursor(self);
  }
  return layout_compare(self, arg, op == VL_ORDER);
}

static zx_value vertex_layout_new(zx_value binding, zx_value args) {
  zx_value source = zxv_is_array(u_at(args, 0)) ? u_at(args, 0) : args;
  if (zxv_length(source) == 0) {
    zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                         zxv_string("attributes must be >= 1")));
  }
  zx_value items = zxv_array(), self = zxv_record("_layout", items);
  int32_t size = 0, mask = 0;
  for (int i = 0; i < zxv_length(source); i++) {
    zx_value attr = u_at(source, i);
    if (u_is_null(attr)) {
      record_null();
    }
    u_push(items, attr);
    u_number(attr, "offset", size);
    size = gdx_i32((double)size + zxv_as_number(zxv_method0(attr, "getSizeInBytes")));
    mask |= gdx_i32(u_num(attr, "usage"));
  }
  u_number(self, "vertexSize", size);
  u_number(self, "_usageMask", mask);

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"size",           "get",
                                        "findByUsage",    "getOffset",
                                        "getMask",        "getMaskWithSizePacked",
                                        "getBoneWeights", "getTextureCoordinates",
                                        "hashCode",       "toString",
                                        "equals",         "compareTo",
                                        "iterator"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], layout_method, i, 0);
    }
    gdx_identify(methods, "com.badlogic.gdx.graphics.VertexAttributes");
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
