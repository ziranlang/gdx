#ifndef GDX_BOUNDING_BOX_H
#define GDX_BOUNDING_BOX_H

/* libGDX keeps these derived values until update(), even if a client writes
 * through the public min and max vectors. */
static void bounds_size(zx_value box, ZxMathVec3 lo, ZxMathVec3 hi) {
  ZxMathVec3 sum = zx_vec3_add(lo, hi);
  v3_store(u_get(box, "__center"),
           zx_vec3_scale(zx_vec3((float)sum.x, (float)sum.y, (float)sum.z), 0.5));
  v3_store(u_get(box, "__dimensions"), zx_vec3_sub(hi, lo));
}

static void bounds_update(zx_value box) {
  bounds_size(box, v3_coords(u_get(box, "min")), v3_coords(u_get(box, "max")));
}

static int bounds_valid(zx_value box) {
  ZxMathVec3 a = v3_coords(u_get(box, "min")), b = v3_coords(u_get(box, "max"));
  return a.x <= b.x && a.y <= b.y && a.z <= b.z;
}

static void bounds_clear(zx_value box, int infinite) {
  float low = infinite ? INFINITY : 0, high = infinite ? -INFINITY : 0;
  v3_store(u_get(box, "min"), zx_vec3(low, low, low));
  v3_store(u_get(box, "max"), zx_vec3(high, high, high));
  v3_store(u_get(box, "__center"), zx_vec3(0, 0, 0));
  v3_store(u_get(box, "__dimensions"), zx_vec3(0, 0, 0));
}

static void bounds_set(zx_value box, zx_value a, zx_value b) {
  zx_value lo = u_get(box, "min"), hi = u_get(box, "max");
  static const char *const axes[] = {"x", "y", "z"};
  /* Read the upper bound after setting min, since either input may be min. */
  for (int i = 0; i < 3; ++i) {
    const char *k = axes[i];
    float x = u_num(a, k), y = u_num(b, k);
    u_number(lo, k, x < y ? x : y);
    x = u_num(a, k);
    y = u_num(b, k);
    u_number(hi, k, x > y ? x : y);
  }
  bounds_update(box);
}

static float bounds_low(float low, float first) {
  return low > first ? first : low;
}

static float bounds_high(float high, float last) {
  return high > last ? high : last;
}

/* The same as setting the corners with set(), which reads min after it has set it. */
static void bounds_extend(zx_value box, ZxMathVec3 a, ZxMathVec3 b) {
  zx_value min = u_get(box, "min"), max = u_get(box, "max");
  ZxMathVec3 lo = v3_coords(min), hi = v3_coords(max);
  hi = zx_vec3(bounds_high(hi.x, b.x), bounds_high(hi.y, b.y), bounds_high(hi.z, b.z));
  lo = zx_vec3(bounds_low(lo.x, a.x), bounds_low(lo.y, a.y), bounds_low(lo.z, a.z));
  lo = zx_vec3(lo.x < hi.x ? lo.x : hi.x, lo.y < hi.y ? lo.y : hi.y,
               lo.z < hi.z ? lo.z : hi.z);
  hi = zx_vec3(lo.x > hi.x ? lo.x : hi.x, lo.y > hi.y ? lo.y : hi.y,
               lo.z > hi.z ? lo.z : hi.z);
  v3_store(min, lo);
  v3_store(max, hi);
  bounds_size(box, lo, hi);
}

static void bounds_transform(zx_value box, zx_value source, zx_value matrix,
                             int replace) {
  ZxMathVec3 lo = v3_coords(u_get(source, "min")), hi = v3_coords(u_get(source, "max"));
  if (replace) {
    bounds_clear(box, 1);
  }
  zx_value point = v3_new_value(lo);
  for (int i = 0; i < 8; ++i) {
    /* ext(box, matrix) reads live corners, even when the box extends itself. */
    if (!replace && zxv_equal(box, source)) {
      lo = v3_coords(u_get(source, "min"));
      hi = v3_coords(u_get(source, "max"));
    }
    v3_store(point,
             zx_vec3(i & 4 ? hi.x : lo.x, i & 2 ? hi.y : lo.y, i & 1 ? hi.z : lo.z));
    gdx_transform3(point, u_get(matrix, "val"), GDX_MUL);
    ZxMathVec3 transformed = v3_coords(point);
    bounds_extend(box, transformed, transformed);
  }
}

enum {
  BB_SET,
  BB_EXT,
  BB_INF,
  BB_CLR,
  BB_UPDATE,
  BB_VALID,
  BB_CONTAINS,
  BB_INTERSECTS,
  BB_MUL,
  BB_TEXT
};

static zx_value bounds_method(zx_value binding, zx_value args) {
  zx_value box = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  int is_box =
      u_is_object(first) &&
      zxv_truth(u_get(first, "[[java:com.badlogic.gdx.math.collision.BoundingBox]]"));
  switch (op) {
  case BB_TEXT: {
    zx_value out = zxv_concat(zxv_string("["), v3_text(u_get(box, "min")));
    out = zxv_concat(out, zxv_concat(zxv_string("|"), v3_text(u_get(box, "max"))));
    return zxv_concat(out, zxv_string("]"));
  }
  case BB_SET:
    if (zxv_is_array(first) ||
        (u_is_object(first) && u_is_function(u_get(first, "size")) &&
         u_is_function(u_get(first, "get")))) {
      bounds_clear(box, 1);
      int array = zxv_is_array(first);
      int n = array ? zxv_length(first) : zxv_as_number(zxv_method0(first, "size"));
      for (int i = 0; i < n; ++i) {
        zx_value point =
            array ? u_at(first, i) : zxv_method1(first, "get", zxv_number(i));
        if (u_is_null(point)) {
          zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
        }
        ZxMathVec3 v = v3_coords(point);
        bounds_extend(box, v, v);
      }
    } else if (is_box) {
      bounds_set(box, u_get(first, "min"), u_get(first, "max"));
    } else {
      bounds_set(box, first, u_at(args, 1));
    }
    break;
  case BB_MUL:
    bounds_transform(box, box, first, 1);
    break;
  case BB_EXT:
    if (is_box && gdx_is_matrix4(u_at(args, 1))) {
      bounds_transform(box, first, u_at(args, 1), 0);
    } else if (is_box) {
      bounds_extend(box, v3_coords(u_get(first, "min")),
                    v3_coords(u_get(first, "max")));
    } else {
      ZxMathVec3 point = v3_args(args);
      if (zxv_length(args) == 2) {
        float radius = u_at_number(args, 1);
        ZxMathVec3 r = zx_vec3(radius, radius, radius);
        bounds_extend(box, zx_vec3_sub(point, r), zx_vec3_add(point, r));
      } else {
        bounds_extend(box, point, point);
      }
    }
    break;
  case BB_INF:
  case BB_CLR:
    bounds_clear(box, op == BB_INF);
    break;
  case BB_UPDATE:
    bounds_update(box);
    return zxv_undefined();
  case BB_VALID:
    return zxv_boolean(bounds_valid(box));
  case BB_CONTAINS: {
    if (zxv_truth(u_get(
            first, "[[java:com.badlogic.gdx.math.collision.OrientedBoundingBox]]"))) {
      zx_value corners = zxv_method0(first, "getVertices");
      for (int i = 0; i < 8; i++) {
        if (!zxv_truth(zxv_method1(box, "contains", u_at(corners, i)))) {
          return zxv_boolean(0);
        }
      }
      return zxv_boolean(1);
    }
    if (is_box && !bounds_valid(box)) {
      return zxv_boolean(1);
    }
    ZxMathVec3 a = v3_coords(u_get(box, "min")), b = v3_coords(u_get(box, "max"));
    ZxMathVec3 low = v3_coords(is_box ? u_get(first, "min") : first);
    ZxMathVec3 high = is_box ? v3_coords(u_get(first, "max")) : low;
    return zxv_boolean(a.x <= low.x && a.y <= low.y && a.z <= low.z && b.x >= high.x &&
                       b.y >= high.y && b.z >= high.z);
  }
  case BB_INTERSECTS: {
    if (!bounds_valid(box)) {
      return zxv_boolean(0);
    }
    static const char *const axes[] = {"x", "y", "z"};
    for (int i = 0; i < 3; ++i) {
      const char *k = axes[i];
      float delta =
          u_num(u_get(box, "__center"), k) - u_num(u_get(first, "__center"), k);
      float a = u_num(u_get(box, "__dimensions"), k),
            b = u_num(u_get(first, "__dimensions"), k);
      if (!(fabs(delta) <= (a * 0.5f + b * 0.5f))) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  }
  }
  return box;
}

static zx_value bounds_read(zx_value binding, zx_value args) {
  zx_value box = u_at(binding, 0), out = u_at(args, 0);
  int group = u_int(binding, 1), index = u_int(binding, 2);
  if (group == 0) {
    static const char *const axes[] = {"x", "y", "z"};
    return u_get(u_get(box, index < 3 ? "__center" : "__dimensions"), axes[index % 3]);
  }
  if (group == 1) {
    static const char *const fields[] = {"min", "max", "__center", "__dimensions"};
    return v3_store(out, v3_coords(u_get(box, fields[index])));
  }
  ZxMathVec3 lo = v3_coords(u_get(box, "min")), hi = v3_coords(u_get(box, "max"));
  return v3_store(out, zx_vec3(index & 4 ? hi.x : lo.x, index & 2 ? hi.y : lo.y,
                               index & 1 ? hi.z : lo.z));
}

static zx_value bounds_new(zx_value context, zx_value args) {
  zx_value box = zxv_object();
  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {"set",    "ext",     "inf",      "clr",
                                          "update", "isValid", "contains", "intersects",
                                          "mul",    "toString"};
    static const char *const scalars[] = {"getCenterX", "getCenterY", "getCenterZ",
                                          "getWidth",   "getHeight",  "getDepth"};
    static const char *const vectors[] = {"getMin", "getMax", "getCenter",
                                          "getDimensions"};
    static const char *const corners[] = {
        "getCorner000", "getCorner001", "getCorner010", "getCorner011",
        "getCorner100", "getCorner101", "getCorner110", "getCorner111"};
    u_set(shared, "[[java:com.badlogic.gdx.math.collision.BoundingBox]]",
          zxv_boolean(1));
    for (int i = 0; i <= BB_TEXT; ++i) {
      gdx_share(shared, methods[i], bounds_method, i, 0);
    }
    for (int i = 0; i < 6; ++i) {
      gdx_share(shared, scalars[i], bounds_read, 0, i);
    }
    for (int i = 0; i < 4; ++i) {
      gdx_share(shared, vectors[i], bounds_read, 1, i);
    }
    for (int i = 0; i < 8; ++i) {
      gdx_share(shared, corners[i], bounds_read, 2, i);
    }
    gdx_identify(shared, "com.badlogic.gdx.math.collision.BoundingBox");
  }
  zxv_set_prototype(box, shared);

  u_set(box, "min", v3_new_value(zx_vec3(0, 0, 0)));
  u_set(box, "max", v3_new_value(zx_vec3(0, 0, 0)));
  u_set(box, "__center", zxv_object());
  u_set(box, "__dimensions", zxv_object());

  if (zxv_length(args)) {
    gdx_invoke(box, "set", args);
  } else {
    bounds_clear(box, 0);
  }
  return box;
}

#endif
