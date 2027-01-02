#ifndef GDX_MATRIX3_H
#define GDX_MATRIX3_H
#include "matrix_values.h"
#include "matrix_text.h"

enum {
  M3_IDT,
  M3_SET,
  M3_VALUES,
  M3_MUL,
  M3_MUL_LEFT,
  M3_INV,
  M3_DET,
  M3_TRANSPOSE,
  M3_GET_ROT,
  M3_GET_RAD,
  M3_GET_TRANSLATION,
  M3_GET_SCALE,
  M3_TRN,
  M3_SCL,
  M3_SET_TRANSLATION,
  M3_TRANSLATE,
  M3_SET_SCALE,
  M3_SCALE,
  M3_SET_ROT,
  M3_SET_RAD,
  M3_ROT,
  M3_RAD,
  M3_TEXT
};

static zx_value mat3_write(zx_value self, ZxMat3f m) {
  zx_value values = u_get(self, "val");
  for (int i = 0; i < 9; ++i) {
    zxv_set(values, zxv_number(i), zxv_number(m.v[i]));
  }
  return self;
}

static zx_value mat3_set(zx_value self, zx_value source) {
  if (u_is_null(source)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  if (gdx_is_matrix4(source)) {
    return mat3_write(self, gdx_mat4_basis(u_get(source, "val")));
  }
  if (u_is_object(source) &&
      zxv_truth(u_get(source, "[[java:com.badlogic.gdx.math.Affine2]]"))) {
    return mat3_write(self, zx_mat3f_from_affine(affine_read(source)));
  }
  zx_value from = zxv_is_array(source) ? source : u_get(source, "val"),
           to = u_get(self, "val");
  if (u_is_null(from) || u_is_null(to)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  int n = zxv_length(to);
  if (zxv_length(from) < n) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  for (int i = 0; i < n; ++i) {
    zxv_set(to, zxv_number(i), zxv_number((float)u_at_number(from, i)));
  }
  return self;
}

static zx_value mat3_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), values = u_get(self, "val");
  int op = u_int(binding, 1);
  if (op == M3_VALUES) {
    return values;
  }
  if (op == M3_SET) {
    return mat3_set(self, first);
  }
  ZxMat3f m = gdx_mat3_read(values), t = {{1, 0, 0, 0, 1, 0, 0, 0, 1}};
  int vector = u_is_object(first);
  float x = vector ? u_num(first, "x") : u_at_number(args, 0);
  float y = vector ? u_num(first, "y") : u_at_number(args, 1);
  switch (op) {
  case M3_TEXT:
    return gdx_matrix_text(m.v, 3, 0);
  case M3_IDT:
    return mat3_write(self, t);
  case M3_MUL:
    return mat3_write(self, zx_mat3f_product(m, gdx_mat3_read(u_get(first, "val"))));
  case M3_MUL_LEFT:
    return mat3_write(self, zx_mat3f_product(gdx_mat3_read(u_get(first, "val")), m));
  case M3_DET:
    return zxv_number(zx_mat3f_det(m));
  case M3_INV:
    if (!zx_mat3f_inverse(m, &m)) {
      zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                           zxv_string("Can't invert a singular matrix")));
      return zxv_undefined();
    }
    return mat3_write(self, m);
  case M3_TRANSPOSE:
    return mat3_write(self, zx_mat3f_transpose(m));
  case M3_GET_ROT:
  case M3_GET_RAD: {
    float angle = atan2(m.v[1], m.v[0]);
    return zxv_number(op == M3_GET_RAD ? angle : angle * (180.0f / GDX_PI));
  }
  case M3_GET_TRANSLATION:
    u_number(first, "x", m.v[6]);
    u_number(first, "y", m.v[7]);
    return first;
  case M3_GET_SCALE:
    u_number(first, "x", (float)sqrt(m.v[0] * m.v[0] + m.v[3] * m.v[3]));
    u_number(first, "y", (float)sqrt(m.v[1] * m.v[1] + m.v[4] * m.v[4]));
    return first;
  case M3_TRN:
    m.v[6] += x;
    m.v[7] += y;
    return mat3_write(self, m);
  case M3_SCL:
    m.v[0] *= x;
    m.v[4] *= vector ? y : x;
    return mat3_write(self, m);
  case M3_SET_TRANSLATION:
  case M3_TRANSLATE:
    t.v[6] = x;
    t.v[7] = y;
    break;
  case M3_SET_SCALE:
  case M3_SCALE:
    t.v[0] = x;
    t.v[4] = y;
    break;
  case M3_SET_ROT:
  case M3_SET_RAD:
  case M3_ROT:
  case M3_RAD: {
    /* Axis-angle overloads use MathUtils lookup angles. The planar overloads
     * use Math.sin and Math.cos on radians instead. */
    if (vector) {
      int pair = zxv_length(args) == 3;
      float angle = u_at_number(args, 1);
      float c = pair ? angle : gdx_sin(angle, 1, 1);
      float s = pair ? u_at_number(args, 2) : gdx_sin(angle, 1, 0);
      return mat3_write(self, zx_mat3f_rotation(x, y, u_num(first, "z"), c, s));
    }
    float rad = (op == M3_SET_ROT || op == M3_ROT) ? (GDX_PI / 180.0f) * x : x;
    if (rad == 0 && (op == M3_ROT || op == M3_RAD)) {
      return self;
    }
    t.v[0] = t.v[4] = (float)cos(rad);
    t.v[1] = (float)sin(rad);
    t.v[3] = -t.v[1];
    break;
  }
  }
  int compose = op == M3_TRANSLATE || op == M3_SCALE || op == M3_ROT || op == M3_RAD;
  return mat3_write(self, compose ? zx_mat3f_product(m, t) : t);
}

static zx_value mat3_methods(void) {
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"idt",
                                        "set",
                                        "getValues",
                                        "mul",
                                        "mulLeft",
                                        "inv",
                                        "det",
                                        "transpose",
                                        "getRotation",
                                        "getRotationRad",
                                        "getTranslation",
                                        "getScale",
                                        "trn",
                                        "scl",
                                        "setToTranslation",
                                        "translate",
                                        "setToScaling",
                                        "scale",
                                        "setToRotation",
                                        "setToRotationRad",
                                        "rotate",
                                        "rotateRad",
                                        "toString"};
    gdx_identify(methods, "com.badlogic.gdx.math.Matrix3");
    for (int i = 0; i <= M3_TEXT; ++i) {
      gdx_share(methods, names[i], mat3_method, i, 0);
    }
  }
  return methods;
}

static zx_value mat3_new(zx_value context, zx_value args) {
  zx_value zero = zxv_number(0), one = zxv_number(1);
  zx_value self =
      zxv_record("val", zxv_list(one, zero, zero, zero, one, zero, zero, zero, one));
  zxv_set_prototype(self, mat3_methods());
  zx_value source = u_at(args, 0);
  return u_is_undefined(source) ? self : mat3_set(self, source);
}

static zx_value mat3_constructor(void) {
  zx_value ctor = zxv_bind(mat3_new, zxv_undefined());
  static const char *const names[] = {"M00", "M10", "M20", "M01", "M11",
                                      "M21", "M02", "M12", "M22"};
  for (int i = 0; i < 9; ++i) {
    u_number(ctor, names[i], i);
  }
  return ctor;
}
#endif
