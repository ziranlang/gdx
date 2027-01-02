#ifndef GDX_VECTOR4_H
#define GDX_VECTOR4_H
#include "vector_values.h"

typedef struct {
  float v[4];
} GdxVec4;

static GdxVec4 v4_read(zx_value value) {
  if (u_is_null(value)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  return (GdxVec4){
      {u_num(value, "x"), u_num(value, "y"), u_num(value, "z"), u_num(value, "w")}};
}

static GdxVec4 v4_tuple(zx_value args, int start) {
  GdxVec4 v;
  for (int i = 0; i < 4; ++i) {
    v.v[i] = u_at_number(args, start + i);
  }
  return v;
}

static GdxVec4 v4_splat(float x) {
  return (GdxVec4){{x, x, x, x}};
}

static GdxVec4 v4_args(zx_value args, int setting) {
  zx_value first = u_at(args, 0);
  if (zxv_is_array(first)) {
    if (zxv_length(first) < 4) {
      zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
    }
    return v4_tuple(first, 0);
  }
  int count = zxv_length(args);
  if (!count) {
    return v4_splat(0);
  }
  if (zxv_is_number(first)) {
    return count == 1 ? v4_splat(u_at_number(args, 0)) : v4_tuple(args, 0);
  }
  GdxVec4 result = v4_read(first);
  if (setting && count > 1) {
    if (count == 3) {
      result.v[2] = u_at_number(args, 1);
    }
    result.v[3] = u_at_number(args, count - 1);
  }
  return result;
}

static zx_value v4_store(zx_value self, GdxVec4 v) {
  static const char *const fields[] = {"x", "y", "z", "w"};
  for (int i = 0; i < 4; ++i) {
    u_number(self, fields[i], v.v[i]);
  }
  return self;
}

static float v4_dot(GdxVec4 a, GdxVec4 b) {
  return a.v[0] * b.v[0] + a.v[1] * b.v[1] + a.v[2] * b.v[2] + a.v[3] * b.v[3];
}

enum {
  V4_LEN,
  V4_LEN2,
  V4_DST,
  V4_DST2,
  V4_DOT,
  V4_SET,
  V4_COPY,
  V4_ZERO,
  V4_ADD,
  V4_SUB,
  V4_SCALE,
  V4_MUL_ADD,
  V4_LERP,
  V4_INTERPOLATE,
  V4_NOR,
  V4_LIMIT,
  V4_LIMIT2,
  V4_LENGTH,
  V4_LENGTH2,
  V4_CLAMP,
  V4_UNIT,
  V4_IS_ZERO,
  V4_EPSILON,
  V4_LINE,
  V4_COLLINEAR,
  V4_OPPOSITE_LINE,
  V4_PERPENDICULAR,
  V4_SAME,
  V4_OPPOSITE
};

static zx_value v4_measure(int op, GdxVec4 a, GdxVec4 b) {
  if (op == V4_DOT) {
    return zxv_number(v4_dot(a, b));
  }
  if (op == V4_DST || op == V4_DST2) {
    for (int i = 0; i < 4; ++i) {
      a.v[i] -= b.v[i];
    }
  }
  float squared = v4_dot(a, a);
  return zxv_number(op == V4_LEN || op == V4_DST ? (float)sqrt(squared) : squared);
}

static int v4_line(GdxVec4 a, GdxVec4 b, float epsilon) {
  /* Only compare ratios for nonzero components of the receiver. */
  int seen = 0;
  float reference = 0;
  for (int i = 0; i < 4; ++i) {
    if (fabs(a.v[i]) <= epsilon) {
      if (!(fabs(b.v[i]) <= epsilon)) {
        return 0;
      }
    } else {
      float ratio = a.v[i] / b.v[i];
      if (seen && !(fabs(reference - ratio) <= epsilon)) {
        return 0;
      }
      if (!seen) {
        reference = ratio;
        seen = 1;
      }
    }
  }
  return 1;
}

static zx_value v4_create(GdxVec4 value);

static zx_value v4_method(zx_value binding, zx_value args) {
  int op = u_int(binding, 1);
  zx_value self = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  if (u_int(binding, 2)) {
    return v4_measure(op, v4_tuple(args, 0), v4_tuple(args, 4));
  }
  GdxVec4 a = v4_read(self);
  if (op == V4_COPY) {
    return v4_create(a);
  }
  if (op == V4_ZERO) {
    return v4_store(self, v4_splat(0));
  }
  if (op == V4_SET) {
    return v4_store(self, v4_args(args, 1));
  }
  if (op == V4_EPSILON && u_is_null(first)) {
    return zxv_boolean(0);
  }
  if (op >= V4_NOR && op <= V4_IS_ZERO) {
    float squared = v4_dot(a, a), x = u_at_number(args, 0);
    if (op == V4_UNIT) {
      return zxv_boolean(fabs(squared - 1) < (u_is_undefined(first) ? 1e-9f : x));
    }
    if (op == V4_IS_ZERO) {
      return zxv_boolean(u_is_undefined(first)
                             ? !a.v[0] && !a.v[1] && !a.v[2] && !a.v[3]
                             : squared < x);
    }
    float factor;
    if (op == V4_NOR) {
      if (squared == 0 || squared == 1) {
        return self;
      }
      factor = 1.0f / (float)sqrt(squared);
    } else {
      float target = op == V4_LIMIT2 || op == V4_LENGTH2 ? x : x * x;
      if (op == V4_CLAMP) {
        float max = u_at_number(args, 1);
        if (squared > max * max) {
          target = max * max;
        } else if (!(squared < target)) {
          return self;
        }
      }
      if (op == V4_LIMIT || op == V4_LIMIT2) {
        if (!(squared > target)) {
          return self;
        }
      } else if (squared == 0 || squared == target) {
        return self;
      }
      factor = (float)sqrt(target / squared);
    }
    for (int i = 0; i < 4; ++i) {
      a.v[i] *= factor;
    }
    return v4_store(self, a);
  }
  GdxVec4 b = v4_args(args, 0);
  if (op <= V4_DOT) {
    return v4_measure(op, a, b);
  }
  if (op >= V4_EPSILON) {
    int index = zxv_is_number(first) ? 4 : 1;
    float epsilon =
        u_is_undefined(u_at(args, index)) ? 1e-6f : u_at_number(args, index);
    if (op == V4_EPSILON) {
      for (int i = 0; i < 4; ++i) {
        if (fabs(a.v[i] - b.v[i]) > epsilon) {
          return zxv_boolean(0);
        }
      }
      return zxv_boolean(1);
    }
    float dot = v4_dot(a, b);
    if (op == V4_SAME) {
      return zxv_boolean(dot > 0);
    }
    if (op == V4_OPPOSITE) {
      return zxv_boolean(dot < 0);
    }
    if (op == V4_PERPENDICULAR) {
      return zxv_boolean(fabs(dot) <= epsilon);
    }
    int aligned = v4_line(a, b, epsilon);
    return zxv_boolean(aligned &&
                       (op == V4_LINE || (op == V4_COLLINEAR ? dot > 0 : dot < 0)));
  }
  GdxVec4 multiplier = v4_splat(0);
  float alpha = 0;
  if (op == V4_MUL_ADD) {
    multiplier =
        zxv_is_number(second) ? v4_splat(u_at_number(args, 1)) : v4_read(second);
  }
  if (op == V4_LERP || op == V4_INTERPOLATE) {
    alpha = u_at_number(args, 1);
    if (op == V4_INTERPOLATE) {
      alpha = u_value_number(zxv_method1(u_at(args, 2), "apply", zxv_number(alpha)));
    }
  }
  for (int i = 0; i < 4; ++i) {
    if (op == V4_ADD) {
      a.v[i] += b.v[i];
    } else if (op == V4_SUB) {
      a.v[i] -= b.v[i];
    } else if (op == V4_SCALE) {
      a.v[i] *= b.v[i];
    } else if (op == V4_MUL_ADD) {
      a.v[i] += b.v[i] * multiplier.v[i];
    } else {
      a.v[i] += alpha * (b.v[i] - a.v[i]);
    }
  }
  return v4_store(self, a);
}

static const char *const v4_methods[] = {"len",
                                         "len2",
                                         "dst",
                                         "dst2",
                                         "dot",
                                         "set",
                                         "cpy",
                                         "setZero",
                                         "add",
                                         "sub",
                                         "scl",
                                         "mulAdd",
                                         "lerp",
                                         "interpolate",
                                         "nor",
                                         "limit",
                                         "limit2",
                                         "setLength",
                                         "setLength2",
                                         "clamp",
                                         "isUnit",
                                         "isZero",
                                         "epsilonEquals",
                                         "isOnLine",
                                         "isCollinear",
                                         "isCollinearOpposite",
                                         "isPerpendicular",
                                         "hasSameDirection",
                                         "hasOppositeDirection"};

static zx_value v4_shared(void) {
  static zx_value methods;
  if (!gdx_new_methods(&methods)) {
    return methods;
  }
  vector_share(methods, 4);
  for (int i = 0; i <= V4_OPPOSITE; ++i) {
    gdx_share(methods, v4_methods[i], v4_method, i, 0);
  }
  return methods;
}

static zx_value v4_create(GdxVec4 value) {
  return v4_store(vector_fields(4, v4_shared()), value);
}

static zx_value v4_new(zx_value context, zx_value args) {
  return v4_create(v4_args(args, 1));
}

static zx_value v4_constructor(void) {
  zx_value ctor = zxv_bind(v4_new, zxv_undefined());
  static const char *const names[] = {"X", "Y", "Z", "W"};
  for (int i = 0; i < 4; ++i) {
    GdxVec4 axis = v4_splat(0);
    axis.v[i] = 1;
    u_set(ctor, names[i], v4_create(axis));
  }
  u_set(ctor, "Zero", v4_create(v4_splat(0)));
  u_set(ctor, "One", v4_create(v4_splat(1)));
  for (int i = 0; i <= V4_DOT; ++i) {
    u_set(ctor, v4_methods[i], u_bind(v4_method, zxv_undefined(), i, 1));
  }
  return ctor;
}
#endif
