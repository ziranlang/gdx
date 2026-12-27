#ifndef GDX_MATRIX4_VIEW_H
#define GDX_MATRIX4_VIEW_H
#include "../math/ziran_vector3.h"

enum { M4_LOOK, M4_WORLD, M4_DIRECTION, M4_TARGET, M4_AVERAGE, M4_TEXT };

static ZxMathVec3 mat4_vector(zx_value p) {
  return zx_vec3((float)u_num(p, "x"), (float)u_num(p, "y"), (float)u_num(p, "z"));
}

static ZxMathVec3 mat4_unit(ZxMathVec3 v) {
  float x = v.x, y = v.y, z = v.z;
  float n = x * x + y * y + z * z;
  float s = n == 0 || n == 1 ? 1 : 1.0f / (float)sqrt(n);
  return zx_vec3(x * s, y * s, z * s);
}

static ZxMathVec3 mat4_perpendicular(ZxMathVec3 a, ZxMathVec3 b) {
  /* Java rounds the two products separately before subtraction. */
  return mat4_unit(zx_vec3((float)(a.y * b.z) - (float)(a.z * b.y),
                           (float)(a.z * b.x) - (float)(a.x * b.z),
                           (float)(a.x * b.y) - (float)(a.y * b.x)));
}

static zx_value mat4_view(zx_value self, zx_value args, int op) {
  int position = !u_is_undefined(u_at(args, 2));
  zx_value values = u_get(self, "val");
  ZxMathVec3 p = position ? mat4_vector(u_at(args, 0)) : zx_vec3(0, 0, 0);
  ZxMathVec3 direction = mat4_vector(u_at(args, position));
  ZxMathVec3 up = mat4_vector(u_at(args, position + 1));
  if (op == M4_TARGET) {
    p = zx_vec3(u_at_number(values, 12), u_at_number(values, 13),
                u_at_number(values, 14));
  }
  if (op == M4_TARGET || (op == M4_LOOK && position)) {
    direction = zx_vec3_sub(direction, p);
    direction = zx_vec3((float)direction.x, (float)direction.y, (float)direction.z);
  }
  ZxMathVec3 forward = mat4_unit(direction);
  ZxMathVec3 right = mat4_perpendicular(op == M4_WORLD ? forward : direction, up);
  ZxMathVec3 vertical = mat4_perpendicular(right, forward);
  ZxMat3f axes = {{right.x, vertical.x, -forward.x, right.y, vertical.y, -forward.y,
                   right.z, vertical.z, -forward.z}};
  if (op == M4_TARGET || op == M4_DIRECTION) {
    return mat4_post_basis(self, zx_mat3f_transpose(axes));
  }
  mat4_identity(self);
  for (int i = 0; i < 9; ++i) {
    mat4_store(self, i + i / 3, axes.v[i]);
  }
  if (op == M4_WORLD) {
    mat4_store(self, 12, p.x);
    mat4_store(self, 13, p.y);
    mat4_store(self, 14, p.z);
  } else if (position) {
    for (int i = 0; i < 3; ++i) {
      mat4_store(self, 12 + i, zx_mat3f_component(axes, i, -p.x, -p.y, -p.z));
    }
  }
  return self;
}

static zx_value mat4_average(zx_value self, zx_value args) {
  zx_value items = u_at(args, 0), weights = u_at(args, 1);
  int array = zxv_is_array(items), count = array ? zxv_length(items) : 2;
  if (!count) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  float scale[3] = {0}, translation[3] = {0};
  ZxQuatf rotation = {0, 0, 0, 1};
  for (int i = 0; i < count; ++i) {
    zx_value current = array ? u_at(items, i) : i == 0 ? self : items;
    zx_value values = u_get(current, "val");
    ZxMat3f basis = gdx_mat4_basis(values);
    float w;
    if (array) {
      if (u_is_null(weights)) {
        zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
      }
      if (!u_is_undefined(weights) && i >= zxv_length(weights)) {
        zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
      }
      w = u_is_undefined(weights) ? 1.0f / count : u_at_number(weights, i);
    } else {
      w = u_value_number(weights);
      if (i) {
        w = 1 - w;
      }
    }
    for (int j = 0; j < 3; ++j) {
      scale[j] += w * mat4_scale_row(basis, j, 0);
      translation[j] += w * (float)u_at_number(values, 12 + j);
    }
    ZxQuatf q = quat_basis(basis, 0);
    if (array) {
      ZxQuatf term = quat_power(q, w);
      rotation = i ? zx_quatf_product(rotation, term) : term;
    } else {
      rotation = i ? quat_slerp(rotation, q, w) : q;
    }
  }
  mat4_identity(self);
  for (int i = 0; i < 3; ++i) {
    mat4_store(self, 5 * i, scale[i]);
    mat4_store(self, i + 12, translation[i]);
  }
  return mat4_post_basis(self, zx_quatf_matrix(array ? quat_unit(rotation) : rotation));
}

static zx_value mat4_view_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == M4_AVERAGE) {
    return mat4_average(self, args);
  }
  if (op == M4_TEXT) {
    zx_value values = u_get(self, "val"), text = zxv_string("");
    for (int row = 0; row < 4; ++row) {
      for (int col = 0; col < 4; ++col) {
        text = zxv_concat(text, zxv_string(col ? "|" : "["));
        text = zxv_concat(text, gdx_float_text(u_at_number(values, row + col * 4)));
      }
      text = zxv_concat(text, zxv_string("]\n"));
    }
    return text;
  }
  return mat4_view(self, args, op);
}

static void mat4_bind_views(zx_value self) {
  const char *methods[] = {"setToLookAt",        "setToWorld", "rotateTowardDirection",
                           "rotateTowardTarget", "avg",        "toString"};
  for (int i = 0; i <= M4_TEXT; ++i) {
    u_set(self, methods[i], u_bind(mat4_view_method, self, i, 0));
  }
}
#endif
