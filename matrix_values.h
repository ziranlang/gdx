#ifndef GDX_MATRIX_VALUES_H
#define GDX_MATRIX_VALUES_H
#include "../math/ziran_matrix3.h"

static ZxMat3f gdx_mat3_read(zx_value values) {
  ZxMat3f m;
  if (u_is_null(values)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  if (zxv_length(values) < 9) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  for (int i = 0; i < 9; ++i) {
    m.v[i] = u_at_number(values, i);
  }
  return m;
}

static zx_value gdx_matrix_vector(zx_value binding, zx_value args) {
  zx_value v = u_at(binding, 0);
  int dimensions = u_int(binding, 1), transpose = u_int(binding, 2);
  ZxMat3f m = gdx_mat3_read(u_get(u_at(args, 0), "val"));
  if (transpose) {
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
