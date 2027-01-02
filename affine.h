#ifndef GDX_AFFINE_H
#define GDX_AFFINE_H

#include "matrix_values.h"
#include "matrix_text.h"

static ZxAffine2f affine_read(zx_value m) {
  return (ZxAffine2f){u_num(m, "m00"), u_num(m, "m01"), u_num(m, "m02"),
                      u_num(m, "m10"), u_num(m, "m11"), u_num(m, "m12")};
}

static zx_value affine_write(zx_value self, ZxAffine2f m) {
  u_number(self, "m00", m.a);
  u_number(self, "m01", m.b);
  u_number(self, "m02", m.x);
  u_number(self, "m10", m.c);
  u_number(self, "m11", m.d);
  u_number(self, "m12", m.y);
  return self;
}

static zx_value affine_set_product(zx_value self, zx_value left, zx_value right) {
  /* Unlike mul and preMul, libGDX setToProduct writes each coefficient before
   * evaluating the next. Preserve that ordering when an input is the output. */
  if (!zxv_equal(self, left) && !zxv_equal(self, right)) {
    return affine_write(self,
                        zx_affine2f_product(affine_read(left), affine_read(right)));
  }
  static const char *const fields[] = {"m00", "m01", "m02", "m10", "m11", "m12"};
  for (int i = 0; i < 6; ++i) {
    int row = i < 3 ? 0 : 3, col = i % 3;
    float a = u_num(left, fields[row]), b = u_num(left, fields[row + 1]);
    float x = u_num(right, fields[col]), y = u_num(right, fields[col + 3]);
    float v = a * x + b * y;
    if (col == 2) {
      v += (float)u_num(left, fields[row + 2]);
    }
    u_number(self, fields[i], v);
  }
  return self;
}

enum {
  AF_IDT,
  AF_SET,
  AF_PRODUCT,
  AF_MUL,
  AF_PRE_MUL,
  AF_INV,
  AF_DET,
  AF_IS_IDT,
  AF_IS_TRANSLATION,
  AF_GET_TRANSLATION,
  AF_APPLY,
  AF_SET_TRANSLATION,
  AF_SET_SCALE,
  AF_SET_SHEAR,
  AF_TRANSLATE,
  AF_PRE_TRANSLATE,
  AF_SCALE,
  AF_PRE_SCALE,
  AF_SHEAR,
  AF_PRE_SHEAR,
  AF_TRN_SCL,
  AF_TRN_ROT_SCL,
  AF_TRN_RAD_SCL,
  AF_SET_ROT,
  AF_SET_ROT_RAD,
  AF_ROT,
  AF_ROT_RAD,
  AF_PRE_ROT,
  AF_PRE_ROT_RAD,
  AF_TEXT
};

static zx_value affine_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  ZxAffine2f m = affine_read(self);
  int vector = u_is_object(first);
  float x = vector ? u_num(first, "x") : u_at_number(args, 0);
  float y = vector ? u_num(first, "y") : u_at_number(args, 1);
  switch (op) {
  case AF_TEXT: {
    ZxMat3f display = zx_mat3f_from_affine(m);
    /* libGDX 1.14.2 prints a literal 0.1 in the last column. */
    display.v[8] = 0.1f;
    return gdx_matrix_text(display.v, 3, 0);
  }
  case AF_IDT:
    return affine_write(self, (ZxAffine2f){1, 0, 0, 0, 1, 0});
  case AF_SET:
    if (gdx_is_matrix4(first)) {
      return affine_write(self, gdx_mat4_affine(u_get(first, "val")));
    }
    if (zxv_is_array(u_get(first, "val"))) {
      return affine_write(self, zx_mat3f_to_affine(gdx_mat3_read(u_get(first, "val"))));
    }
    return affine_write(self, affine_read(first));
  case AF_PRODUCT:
    return affine_set_product(self, first, u_at(args, 1));
  case AF_MUL:
    return affine_write(self, zx_affine2f_product(m, affine_read(first)));
  case AF_PRE_MUL:
    return affine_write(self, zx_affine2f_product(affine_read(first), m));
  case AF_INV:
  case AF_DET: {
    if (op == AF_DET) {
      return zxv_number(zx_affine2f_det(m));
    }
    if (!zx_affine2f_inverse(m, &m)) {
      zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                           zxv_string("Can't invert a singular affine matrix")));
      return zxv_undefined();
    }
    break;
  }
  case AF_IS_IDT:
  case AF_IS_TRANSLATION:
    return zxv_boolean(m.a == 1 && m.d == 1 && m.b == 0 && m.c == 0 &&
                       (op == AF_IS_TRANSLATION || (m.x == 0 && m.y == 0)));
  case AF_GET_TRANSLATION:
    u_number(first, "x", m.x);
    u_number(first, "y", m.y);
    return first;
  case AF_APPLY:
    u_number(first, "x", m.a * x + m.b * y + m.x);
    u_number(first, "y", m.c * x + m.d * y + m.y);
    return zxv_undefined();
  case AF_SET_TRANSLATION:
    return affine_write(self, (ZxAffine2f){1, 0, x, 0, 1, y});
  case AF_SET_SCALE:
    return affine_write(self, (ZxAffine2f){x, 0, 0, 0, y, 0});
  case AF_SET_SHEAR:
    return affine_write(self, (ZxAffine2f){1, x, 0, y, 1, 0});
  case AF_TRANSLATE:
    m.x += m.a * x + m.b * y;
    m.y += m.c * x + m.d * y;
    break;
  case AF_PRE_TRANSLATE:
    m.x += x;
    m.y += y;
    break;
  case AF_SCALE:
    m.a *= x;
    m.c *= x;
    m.b *= y;
    m.d *= y;
    break;
  case AF_PRE_SCALE:
    m.a *= x;
    m.b *= x;
    m.x *= x;
    m.c *= y;
    m.d *= y;
    m.y *= y;
    break;
  case AF_SHEAR:
    return affine_write(self, (ZxAffine2f){m.a + y * m.b, m.b + x * m.a, m.x,
                                           m.c + y * m.d, m.d + x * m.c, m.y});
  case AF_PRE_SHEAR:
    return affine_write(self,
                        (ZxAffine2f){m.a + x * m.c, m.b + x * m.d, m.x + x * m.y,
                                     m.c + y * m.a, m.d + y * m.b, m.y + y * m.x});
  case AF_TRN_SCL:
  case AF_TRN_ROT_SCL:
  case AF_TRN_RAD_SCL: {
    int scale = (vector ? 1 : 2) + (op != AF_TRN_SCL);
    float sx = vector ? u_num(u_at(args, scale), "x") : u_at_number(args, scale);
    float sy = vector ? u_num(u_at(args, scale), "y") : u_at_number(args, scale + 1);
    float angle = op == AF_TRN_SCL ? 0 : u_at_number(args, scale - 1);
    if (angle == 0) {
      return affine_write(self, (ZxAffine2f){sx, 0, x, 0, sy, y});
    }
    float c = gdx_sin(angle, op == AF_TRN_ROT_SCL, 1),
          s = gdx_sin(angle, op == AF_TRN_ROT_SCL, 0);
    return affine_write(self, (ZxAffine2f){c * sx, -s * sy, x, s * sx, c * sy, y});
  }
  case AF_SET_ROT:
  case AF_SET_ROT_RAD:
  case AF_ROT:
  case AF_ROT_RAD:
  case AF_PRE_ROT:
  case AF_PRE_ROT_RAD: {
    int set = op == AF_SET_ROT || op == AF_SET_ROT_RAD;
    if (!set && x == 0) {
      return self;
    }
    int degrees = op == AF_SET_ROT || op == AF_ROT || op == AF_PRE_ROT;
    int pair = op == AF_SET_ROT && zxv_length(args) == 2;
    float c = pair ? x : gdx_sin(x, degrees, 1), s = pair ? y : gdx_sin(x, degrees, 0);
    if (set) {
      return affine_write(self, (ZxAffine2f){c, -s, 0, s, c, 0});
    }
    if (op == AF_PRE_ROT || op == AF_PRE_ROT_RAD) {
      return affine_write(self,
                          zx_affine2f_product((ZxAffine2f){c, -s, 0, s, c, 0}, m));
    }
    return affine_write(self, (ZxAffine2f){m.a * c + m.b * s, m.b * c - m.a * s, m.x,
                                           m.c * c + m.d * s, m.d * c - m.c * s, m.y});
  }
  }
  return affine_write(self, m);
}

static zx_value affine_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {"idt",
                                          "set",
                                          "setToProduct",
                                          "mul",
                                          "preMul",
                                          "inv",
                                          "det",
                                          "isIdt",
                                          "isTranslation",
                                          "getTranslation",
                                          "applyTo",
                                          "setToTranslation",
                                          "setToScaling",
                                          "setToShearing",
                                          "translate",
                                          "preTranslate",
                                          "scale",
                                          "preScale",
                                          "shear",
                                          "preShear",
                                          "setToTrnScl",
                                          "setToTrnRotScl",
                                          "setToTrnRotRadScl",
                                          "setToRotation",
                                          "setToRotationRad",
                                          "rotate",
                                          "rotateRad",
                                          "preRotate",
                                          "preRotateRad",
                                          "toString"};
    u_set(shared, "[[java:com.badlogic.gdx.math.Affine2]]", zxv_boolean(1));
    for (int i = 0; i <= AF_TEXT; ++i) {
      gdx_share(shared, methods[i], affine_method, i, 0);
    }
    gdx_identify(shared, "com.badlogic.gdx.math.Affine2");
  }
  zxv_set_prototype(self, shared);

  static const char *const fields[] = {"m00", "m01", "m02", "m10", "m11", "m12"};

  for (int i = 0; i < 6; ++i) {
    zx_value initial = zxv_length(args) ? u_get(u_at(args, 0), fields[i])
                                        : zxv_number(i == 0 || i == 4);
    gdx_number_field(self, fields[i], 0, initial);
  }

  return self;
}
#endif
