#ifndef GDX_MATRIX4_ALGEBRA_H
#define GDX_MATRIX4_ALGEBRA_H
#include "../math/ziran_matrix4.h"

enum { M4_DET, M4_INV, M4_MUL, M4_LEFT, M4_NORMAL };

static ZxMat4f mat4_read(zx_value values) {
  if (u_is_null(values) || u_is_undefined(values)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  if (zxv_length(values) < 16) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  ZxMat4f m;
  gdx_read_numbers(m.v, values, 16) return m;
}

static zx_value mat4_algebra(zx_value binding, zx_value args) {
  int arrays = zxv_is_number(binding);
  int op = arrays ? (int)u_value_number(binding) : u_int(binding, 1);
  zx_value self = arrays ? zxv_undefined() : u_at(binding, 0);
  zx_value values = arrays ? u_at(args, 0) : u_get(self, "val");
  ZxMat4f a = mat4_read(values);
  if (op == M4_DET) {
    return zxv_number(zx_mat4f_det(a));
  }
  if (op == M4_MUL || op == M4_LEFT) {
    ZxMat4f b = mat4_read(arrays ? u_at(args, 1) : u_get(u_at(args, 0), "val"));
    a = op == M4_LEFT ? zx_mat4f_product(b, a) : zx_mat4f_product(a, b);
  } else {
    if (op == M4_NORMAL) {
      /* The translation is cleared even when inversion fails. */
      for (int i = 12; i < 15; ++i) {
        mat4_store(self, i, a.v[i] = 0);
      }
    }
    if (!zx_mat4f_inverse(a, &a)) {
      if (arrays) {
        return zxv_boolean(0);
      }
      zxv_throw(zxv_record("name", zxv_string("RuntimeException"), "message",
                           zxv_string("non-invertible matrix")));
    }
  }
  for (int i = 0; i < 16; ++i) {
    int from = op == M4_NORMAL ? i / 4 + (i % 4) * 4 : i;
    zxv_set(values, zxv_number(i), zxv_number(a.v[from]));
  }
  if (arrays) {
    return op == M4_INV ? zxv_boolean(1) : zxv_undefined();
  }
  return self;
}

static const char *const mat4_operations[] = {"det", "inv", "mul", "mulLeft",
                                              "toNormalMatrix"};

static void mat4_share_algebra(zx_value methods) {
  for (int i = 0; i <= M4_NORMAL; ++i) {
    gdx_share(methods, mat4_operations[i], mat4_algebra, i, 0);
  }
}

/* The functions of the class work on arrays. */
static void mat4_bind_arrays(zx_value type) {
  for (int i = 0; i <= M4_MUL; ++i) {
    u_set(type, mat4_operations[i], zxv_bind(mat4_algebra, zxv_number(i)));
  }
}
#endif
