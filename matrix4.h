#ifndef GDX_MATRIX4_H
#define GDX_MATRIX4_H

/* The public backing array survives every mutation, including set and idt. */
static zx_value mat4_new(zx_value context, zx_value args);

static zx_value mat4_store(zx_value self, int index, float value) {
  zxv_set(u_get(self, "val"), zxv_number(index), zxv_number(value));
  return self;
}

static zx_value mat4_identity(zx_value self) {
  zx_value values = u_get(self, "val"), zero = zxv_number(0), one = zxv_number(1);
  for (int i = 0; i < 16; ++i) {
    zxv_set(values, zxv_number(i), i % 5 == 0 ? one : zero);
  }
  return self;
}

#include "matrix4_transform.h"
#include "matrix4_algebra.h"
#include "matrix4_view.h"

static zx_value mat4_affine(zx_value self, ZxAffine2f m) {
  mat4_store(self, 0, m.a);
  mat4_store(self, 1, m.c);
  mat4_store(self, 4, m.b);
  mat4_store(self, 5, m.d);
  mat4_store(self, 12, m.x);
  return mat4_store(self, 13, m.y);
}

static zx_value mat4_set(zx_value self, zx_value source, int affine_only) {
  if (u_is_null(source)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  if (u_is_object(source) &&
      zxv_truth(u_get(source, "[[java:com.badlogic.gdx.math.Affine2]]"))) {
    if (!affine_only) {
      mat4_identity(self);
    }
    return mat4_affine(self, affine_read(source));
  }
  zx_value from = zxv_is_array(source) ? source : u_get(source, "val");
  if (u_is_object(source) &&
      zxv_truth(u_get(source, "[[java:com.badlogic.gdx.math.Matrix3]]"))) {
    /* The third column is a 2D translation, not a 3D basis vector. */
    ZxMat3f m = gdx_mat3_read(from);
    mat4_identity(self);
    mat4_affine(self, zx_mat3f_to_affine(m));
    mat4_store(self, 2, m.v[2]);
    mat4_store(self, 6, m.v[5]);
    return mat4_store(self, 15, m.v[8]);
  }
  if (zxv_length(from) < 16) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  if (affine_only) {
    return mat4_affine(self, gdx_mat4_affine(from));
  }
  ZxMat4f m = mat4_read(from);
  zx_value values = u_get(self, "val");
  for (int i = 0; i < 16; ++i) {
    zxv_set(values, zxv_number(i), zxv_number(m.v[i]));
  }
  return self;
}

enum {
  M4_IDT,
  M4_SET,
  M4_SET_AFFINE,
  M4_COPY,
  M4_VALUES,
  M4_EXTRACT,
  M4_TRN,
  M4_SET_TRANSLATION,
  M4_TO_TRANSLATION,
  M4_TO_SCALING,
  M4_TO_BOTH,
  M4_GET_TRANSLATION,
  M4_HAS_TRANSFORM,
  M4_TRA,
  M4_GET_ROTATION
};

static zx_value mat4_pose(zx_value self, zx_value args) {
  int scalar = zxv_is_number(u_at(args, 0));
  int translated = !u_is_undefined(u_at(args, scalar ? 4 : 1));
  int scaled = !u_is_undefined(u_at(args, scalar ? 7 : 2));
  ZxQuatf q = quat_args(args, translated ? (scalar ? 3 : 1) : 0);
  zx_value values = u_get(self, "val");
  quat_matrix(values, q);
  static const char *const axes[] = {"x", "y", "z"};
  for (int col = 0; col < 3; ++col) {
    if (translated) {
      mat4_store(self, col + 12,
                 scalar ? u_at_number(args, col) : u_num(u_at(args, 0), axes[col]));
    }
    if (scaled) {
      float scale =
          scalar ? u_at_number(args, 7 + col) : u_num(u_at(args, 2), axes[col]);
      for (int row = 0; row < 3; ++row) {
        int i = col * 4 + row;
        mat4_store(self, i, scale * (float)u_at_number(values, i));
      }
    }
  }
  return self;
}

static zx_value mat4_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), values = u_get(self, "val");
  int op = u_int(binding, 1);
  static const char *const axes[] = {"x", "y", "z"};
  switch (op) {
  case M4_IDT:
    return mat4_identity(self);
  case M4_COPY:
    return mat4_set(mat4_new(zxv_undefined(), zxv_array()), self, 0);
  case M4_VALUES:
    return values;
  case M4_SET:
    if (zxv_is_number(first) || gdx_is_quaternion(first) ||
        gdx_is_quaternion(u_at(args, 1))) {
      return mat4_pose(self, args);
    }
    if (!u_is_undefined(u_at(args, 3))) {
      mat4_identity(self);
      for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
          mat4_store(self, row + col * 4, u_num(u_at(args, row), axes[col]));
        }
        mat4_store(self, 12 + row, u_num(u_at(args, 3), axes[row]));
      }
      return self;
    }
    return mat4_set(self, first, 0);
  case M4_SET_AFFINE:
    return mat4_set(self, first, 1);
  case M4_GET_ROTATION:
    return quat_store(first,
                      quat_basis(gdx_mat4_basis(values), zxv_truth(u_at(args, 1))));
  case M4_GET_TRANSLATION:
    for (int i = 0; i < 3; ++i) {
      u_number(first, axes[i], (float)u_at_number(values, 12 + i));
    }
    return first;
  case M4_EXTRACT:
    if (u_is_null(first)) {
      zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
    }
    for (int i = 0; i < 12; ++i) {
      if (i >= zxv_length(first)) {
        zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
      }
      zxv_set(first, zxv_number(i), zxv_number((float)u_at_number(values, i + i / 3)));
    }
    return zxv_undefined();
  case M4_HAS_TRANSFORM:
    for (int row = 0; row < 3; ++row) {
      for (int col = 0; col < 3; ++col) {
        float value = u_at_number(values, 4 * col + row);
        if (!(fabs(value - (row == col)) <= 0.000001f)) {
          return zxv_boolean(1);
        }
      }
    }
    return zxv_boolean(0);
  case M4_TRA:
    for (int row = 0; row < 3; ++row) {
      for (int col = row + 1; col < 4; ++col) {
        float a = u_at_number(values, 4 * col + row);
        mat4_store(self, 4 * col + row, u_at_number(values, 4 * row + col));
        mat4_store(self, 4 * row + col, a);
      }
    }
    return self;
  }
  if (op == M4_TO_TRANSLATION || op == M4_TO_SCALING || op == M4_TO_BOTH) {
    mat4_identity(self);
  }
  int vector = u_is_object(first);
  for (int i = 0; i < 3; ++i) {
    float x = vector ? u_num(first, axes[i]) : u_at_number(args, i);
    if (op == M4_TO_SCALING) {
      mat4_store(self, 5 * i, x);
    } else {
      if (op == M4_TRN) {
        x += (float)u_at_number(values, 12 + i);
      }
      mat4_store(self, 12 + i, x);
      if (op == M4_TO_BOTH) {
        mat4_store(self, 5 * i,
                   vector ? u_num(u_at(args, 1), axes[i]) : u_at_number(args, i + 3));
      }
    }
  }
  return self;
}

static zx_value mat4_methods(void) {
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"idt",
                                        "set",
                                        "setAsAffine",
                                        "cpy",
                                        "getValues",
                                        "extract4x3Matrix",
                                        "trn",
                                        "setTranslation",
                                        "setToTranslation",
                                        "setToScaling",
                                        "setToTranslationAndScaling",
                                        "getTranslation",
                                        "hasRotationOrScaling",
                                        "tra",
                                        "getRotation"};
    gdx_identify(methods, "com.badlogic.gdx.math.Matrix4");
    for (int i = 0; i <= M4_GET_ROTATION; ++i) {
      gdx_share(methods, names[i], mat4_method, i, 0);
    }
    mat4_share_transforms(methods);
    mat4_share_views(methods);
    mat4_share_algebra(methods);
  }
  return methods;
}

static zx_value mat4_new(zx_value context, zx_value args) {
  zx_value zero = zxv_number(0), one = zxv_number(1);
  zx_value values = zxv_list(one, zero, zero, zero, zero, one, zero, zero, zero, zero,
                             one, zero, zero, zero, zero, one);
  zx_value self = zxv_record("val", values);
  zxv_set_prototype(self, mat4_methods());
  zx_value source = u_at(args, 0);
  if (gdx_is_quaternion(source) || gdx_is_quaternion(u_at(args, 1))) {
    return mat4_pose(self, args);
  }
  return u_is_undefined(source) ? self : mat4_set(self, source, 0);
}

/* Transform only the three coordinates at each stride. Preserve padding,
 * the offset prefix, and any trailing data in the caller's original array. */
static zx_value mat4_array_transform(zx_value binding, zx_value args) {
  zx_value values = u_at(args, 0), points = u_at(args, 1);
  int op = (int)u_value_number(binding);
  int strided = !u_is_undefined(u_at(args, 2));
  int offset = strided ? u_int(args, 2) : 0;
  int count = strided ? u_int(args, 3) : 1;
  int stride = strided ? u_int(args, 4) : 3;
  if (u_is_null(points) || u_is_null(values)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  zx_value v = zxv_object();
  for (int i = 0; i < count; ++i) {
    double index = offset + (double)i * stride;
    if (index < 0 || index + 2 >= zxv_length(points)) {
      zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
    }
    int j = (int)index;
    u_number(v, "x", u_at_number(points, j));
    u_number(v, "y", u_at_number(points, j + 1));
    u_number(v, "z", u_at_number(points, j + 2));
    gdx_transform3(v, values, op);
    zxv_set(points, zxv_number(j), u_get(v, "x"));
    zxv_set(points, zxv_number(j + 1), u_get(v, "y"));
    zxv_set(points, zxv_number(j + 2), u_get(v, "z"));
  }
  return zxv_undefined();
}

static zx_value mat4_constructor(void) {
  zx_value ctor = zxv_bind(mat4_new, zxv_undefined());
  mat4_bind_arrays(ctor);
  u_set(ctor, "mulVec", zxv_bind(mat4_array_transform, zxv_number(GDX_MUL)));
  u_set(ctor, "prj", zxv_bind(mat4_array_transform, zxv_number(GDX_PRJ)));
  u_set(ctor, "rot", zxv_bind(mat4_array_transform, zxv_number(GDX_ROT)));
  static const char *const names[] = {"M00", "M10", "M20", "M30", "M01", "M11",
                                      "M21", "M31", "M02", "M12", "M22", "M32",
                                      "M03", "M13", "M23", "M33"};
  for (int i = 0; i < 16; ++i) {
    u_number(ctor, names[i], i);
  }
  return ctor;
}
#endif
