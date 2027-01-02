#ifndef GDX_MATRIX4_TRANSFORM_H
#define GDX_MATRIX4_TRANSFORM_H

enum {
  M4_SCL,
  M4_SCALE,
  M4_TRANSLATE,
  M4_LERP,
  M4_DET3,
  M4_SX,
  M4_SY,
  M4_SZ,
  M4_SX2,
  M4_SY2,
  M4_SZ2,
  M4_GET_SCALE,
  M4_ORTHO,
  M4_ORTHO2D,
  M4_PROJECTION,
  M4_EULER,
  M4_EULER_RAD,
  M4_TO_ROTATION,
  M4_TO_ROTATION_RAD,
  M4_ROTATE,
  M4_ROTATE_RAD
};

static float mat4_scale_row(ZxMat3f m, int row, int squared) {
  if (!squared && fabs(m.v[row + 3 * ((row + 1) % 3)]) <= .000001f &&
      fabs(m.v[row + 3 * ((row + 2) % 3)]) <= .000001f) {
    return fabs(m.v[row * 4]);
  }
  float length = zx_mat3f_component(m, row, m.v[row], m.v[row + 3], m.v[row + 6]);
  return squared ? length : (float)sqrt(length);
}

static zx_value mat4_projection(zx_value self, zx_value args, int op) {
  float left = u_at_number(args, 0), right = u_at_number(args, 1);
  float bottom = u_at_number(args, 2), top = u_at_number(args, 3);
  int short_form = u_is_undefined(u_at(args, 4));
  float near = short_form ? 0 : u_at_number(args, 4),
        far = short_form ? 1 : u_at_number(args, 5);
  mat4_identity(self);
  if (op == M4_ORTHO2D) {
    /* This overload supplies x, y, width, height. */
    top += right;
    float width = bottom;
    bottom = right;
    right = left + width;
  }
  if (op == M4_PROJECTION) {
    if (short_form) {
      near = left;
      far = right;
      float focal = 1.0 / tan((bottom * (M_PI / 180)) / 2.0);
      mat4_store(self, 0, focal / top);
      mat4_store(self, 5, focal);
    } else {
      mat4_store(self, 0, 2 * near / (right - left));
      mat4_store(self, 5, 2 * near / (top - bottom));
      mat4_store(self, 8, (right + left) / (right - left));
      mat4_store(self, 9, (top + bottom) / (top - bottom));
    }
    mat4_store(self, 10, (far + near) / (near - far));
    mat4_store(self, 11, -1);
    mat4_store(self, 14, 2 * far * near / (near - far));
    return mat4_store(self, 15, 0);
  }
  mat4_store(self, 0, 2 / (right - left));
  mat4_store(self, 5, 2 / (top - bottom));
  mat4_store(self, 10, -2 / (far - near));
  mat4_store(self, 12, -(right + left) / (right - left));
  mat4_store(self, 13, -(top + bottom) / (top - bottom));
  return mat4_store(self, 14, -(far + near) / (far - near));
}

static zx_value mat4_post_basis(zx_value self, ZxMat3f r) {
  zx_value values = u_get(self, "val");
  /* Postmultiply the basis and projective row. Translation stays untouched. */
  ZxMat3f basis = zx_mat3f_product(gdx_mat4_basis(values), r);
  float x = u_at_number(values, 3), y = u_at_number(values, 7),
        z = u_at_number(values, 11);
  ZxMat3f transposed = zx_mat3f_transpose(r);
  for (int i = 0; i < 9; ++i) {
    mat4_store(self, i + i / 3, basis.v[i]);
  }
  for (int i = 0; i < 3; ++i) {
    mat4_store(self, 3 + 4 * i, zx_mat3f_component(transposed, i, x, y, z));
  }
  return self;
}

static zx_value mat4_rotate(zx_value self, zx_value args, int op) {
  zx_value first = u_at(args, 0), values = u_get(self, "val");
  int replace = op == M4_TO_ROTATION || op == M4_TO_ROTATION_RAD;
  ZxQuatf q;
  if (gdx_is_quaternion(first)) {
    q = quat_read(first);
  } else if (u_is_object(u_at(args, 1)) || zxv_is_number(u_at(args, 5))) {
    q = quat_cross(args);
  } else {
    float angle = u_at_number(args, u_is_object(first) ? 1 : 3);
    if (angle == 0) {
      return replace ? mat4_identity(self) : self;
    }
    q = quat_axis(args, op == M4_ROTATE_RAD || op == M4_TO_ROTATION_RAD);
  }
  if (replace) {
    quat_matrix(values, q);
    return self;
  }
  return mat4_post_basis(self, zx_quatf_matrix(q));
}

static zx_value mat4_transform_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), values = u_get(self, "val"), first = u_at(args, 0);
  int op = u_int(binding, 1);
  static const char *const axes[] = {"x", "y", "z"};
  if (op >= M4_TO_ROTATION) {
    return mat4_rotate(self, args, op);
  }
  if (op == M4_EULER || op == M4_EULER_RAD) {
    quat_matrix(values, quat_euler(args, op == M4_EULER_RAD));
    return self;
  }
  if (op >= M4_ORTHO) {
    return mat4_projection(self, args, op);
  }
  if (op >= M4_DET3) {
    ZxMat3f m = gdx_mat4_basis(values);
    if (op == M4_DET3) {
      return zxv_number(zx_mat3f_det(m));
    }
    if (op == M4_GET_SCALE) {
      for (int i = 0; i < 3; ++i) {
        u_number(first, axes[i], mat4_scale_row(m, i, 0));
      }
      return first;
    }
    return zxv_number(mat4_scale_row(m, (op - M4_SX) % 3, op >= M4_SX2));
  }
  if (op == M4_LERP) {
    float t = u_at_number(args, 1);
    zx_value other = u_get(first, "val");
    for (int i = 0; i < 16; ++i) {
      mat4_store(self, i,
                 (float)u_at_number(values, i) * (1 - t) +
                     (float)u_at_number(other, i) * t);
    }
    return self;
  }
  float factors[3];
  for (int i = 0; i < 3; ++i) {
    factors[i] = u_is_object(first)
                     ? u_num(first, axes[i])
                     : u_at_number(args, u_is_undefined(u_at(args, 1)) ? 0 : i);
  }
  /* scl edits diagonal entries only. scale multiplies entire columns. */
  if (op == M4_TRANSLATE) {
    for (int i = 0; i < 4; ++i) {
      float sum = (float)u_at_number(values, i) * factors[0] +
                  (float)u_at_number(values, i + 4) * factors[1] +
                  (float)u_at_number(values, i + 8) * factors[2];
      mat4_store(self, 12 + i, (float)u_at_number(values, 12 + i) + sum);
    }
  } else {
    for (int i = 0; i < 12; ++i) {
      if (op == M4_SCALE || i % 5 == 0) {
        mat4_store(self, i, (float)u_at_number(values, i) * factors[i / 4]);
      }
    }
  }
  return self;
}

static void mat4_share_transforms(zx_value methods) {
  static const char *const names[] = {"scl",
                                      "scale",
                                      "translate",
                                      "lerp",
                                      "det3x3",
                                      "getScaleX",
                                      "getScaleY",
                                      "getScaleZ",
                                      "getScaleXSquared",
                                      "getScaleYSquared",
                                      "getScaleZSquared",
                                      "getScale",
                                      "setToOrtho",
                                      "setToOrtho2D",
                                      "setToProjection",
                                      "setFromEulerAngles",
                                      "setFromEulerAnglesRad",
                                      "setToRotation",
                                      "setToRotationRad",
                                      "rotate",
                                      "rotateRad"};
  for (int i = 0; i <= M4_ROTATE_RAD; ++i) {
    gdx_share(methods, names[i], mat4_transform_method, i, 0);
  }
}
#endif
