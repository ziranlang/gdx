#ifndef GDX_MATRIX_VALUES_H
#define GDX_MATRIX_VALUES_H
#include "../math/ziran_matrix3.h"

static int gdx_is_quaternion(zx_value object) {
  return u_is_object(object) &&
         zxv_truth(u_get(object, "[[java:com.badlogic.gdx.math.Quaternion]]"));
}

static int gdx_is_matrix4(zx_value object) {
  return u_is_object(object) &&
         zxv_truth(u_get(object, "[[java:com.badlogic.gdx.math.Matrix4]]"));
}

static ZxMat3f gdx_mat4_basis(zx_value values) {
  ZxMat3f m;
  for (int i = 0; i < 9; ++i) {
    m.v[i] = u_at_number(values, i + i / 3);
  }
  return m;
}

static ZxAffine2f gdx_mat4_affine(zx_value values) {
  return (ZxAffine2f){u_at_number(values, 0),  u_at_number(values, 4),
                      u_at_number(values, 12), u_at_number(values, 1),
                      u_at_number(values, 5),  u_at_number(values, 13)};
}

static ZxMat3f gdx_mat3_read(zx_value values) {
  ZxMat3f m;
  if (u_is_null(values)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  if (zxv_length(values) < 9) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  gdx_read_numbers(m.v, values, 9) return m;
}

enum {
  GDX_MUL,
  GDX_TRA_MUL,
  GDX_ROT,
  GDX_UNROTATE,
  GDX_UNTRANSFORM,
  GDX_PRJ,
  GDX_MUL43
};

static zx_value gdx_transform3(zx_value v, zx_value values, int op) {
  if (u_is_null(values)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  if (op == GDX_MUL && zxv_length(values) >= 15) {
    float m[15], x = u_num(v, "x"), y = u_num(v, "y"), z = u_num(v, "z");
    gdx_read_numbers(m, values, 15)
        u_number(v, "x", x * m[0] + y * m[4] + z * m[8] + m[12]);
    u_number(v, "y", x * m[1] + y * m[5] + z * m[9] + m[13]);
    u_number(v, "z", x * m[2] + y * m[6] + z * m[10] + m[14]);
    return v;
  }
  int packed = op == GDX_MUL43;
  int required = packed ? 12 : op == GDX_ROT ? 11 : op == GDX_MUL ? 15 : 16;
  if (zxv_length(values) < required) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  ZxMat3f basis = packed ? gdx_mat3_read(values) : gdx_mat4_basis(values);
  if (op == GDX_TRA_MUL || op == GDX_UNROTATE || op == GDX_UNTRANSFORM) {
    basis = zx_mat3f_transpose(basis);
  }
  float x = u_num(v, "x"), y = u_num(v, "y"), z = u_num(v, "z");
  if (op == GDX_UNTRANSFORM) {
    /* Vector3.untransform in 1.14.2 subtracts M03 from all three components. */
    float translation = u_at_number(values, 12);
    x -= translation;
    y -= translation;
    z -= translation;
  }
  float reciprocal = 1;
  if (op == GDX_PRJ) {
    float a = u_at_number(values, 3), b = u_at_number(values, 7);
    float c = u_at_number(values, 11), d = u_at_number(values, 15);
    reciprocal = 1.0f / (x * a + y * b + z * c + d);
  }
  static const char *const axes[] = {"x", "y", "z"};
  for (int i = 0; i < 3; ++i) {
    float result = zx_mat3f_component(basis, i, x, y, z);
    if (op == GDX_MUL || op == GDX_PRJ || packed) {
      result += (float)u_at_number(values, (packed ? 9 : 12) + i);
    } else if (op == GDX_TRA_MUL) {
      result += (float)u_at_number(values, 3 + 4 * i);
    }
    u_number(v, axes[i], result * reciprocal);
  }
  return v;
}

static zx_value gdx_matrix_vector(zx_value binding, zx_value args) {
  zx_value v = u_at(binding, 0);
  int dimensions = u_int(binding, 1), op = u_int(binding, 2);
  zx_value first = u_at(args, 0);
  if (dimensions == 3 && op == GDX_MUL && gdx_is_quaternion(first)) {
    return zxv_method1(first, "transform", v);
  }
  if (dimensions == 3 && (op >= GDX_ROT || gdx_is_matrix4(first))) {
    return gdx_transform3(v, op == GDX_MUL43 ? first : u_get(first, "val"), op);
  }
  ZxMat3f m = gdx_mat3_read(u_get(first, "val"));
  if (op == GDX_TRA_MUL) {
    m = zx_mat3f_transpose(m);
  }
  float x = u_num(v, "x"), y = u_num(v, "y"), z = dimensions == 3 ? u_num(v, "z") : 1;
  u_number(v, "x", zx_mat3f_component(m, 0, x, y, z));
  u_number(v, "y", zx_mat3f_component(m, 1, x, y, z));
  if (dimensions == 3) {
    u_number(v, "z", zx_mat3f_component(m, 2, x, y, z));
  }
  return v;
}
#endif
