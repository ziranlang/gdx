#ifndef GDX_INTERSECTOR_SPLIT_H
#define GDX_INTERSECTOR_SPLIT_H
#include "float_text.h"

/* The two side buffers of Intersector.SplitTriangle persist across calls.
 * The counts select the live triangles. Unused attributes are not cleared. */
static zx_value ix_split_text(zx_value self, zx_value args) {
  zx_value text = zxv_string("SplitTriangle [front=[");
  for (int side = 0; side < 2; side++) {
    zx_value data = u_get(self, side ? "back" : "front");
    if (side) {
      text = zxv_concat(text, zxv_string("], back=["));
    }
    for (int i = 0; i < zxv_length(data); i++) {
      if (i) {
        text = zxv_concat(text, zxv_string(", "));
      }
      text = zxv_concat(text, gdx_float_text(u_at_number(data, i)));
    }
  }
  static const char *const keys[] = {"numFront", "numBack", "total"};
  text = zxv_concat(text, zxv_string("]"));
  for (int i = 0; i < 3; i++) {
    text = zxv_concat(text, zxv_string(", "));
    text = zxv_concat(text, zxv_string(keys[i]));
    text = zxv_concat(text, zxv_string("="));
    text = zxv_concat(text, zxv_to_string(u_get(self, keys[i])));
  }
  return zxv_concat(text, zxv_string("]"));
}

static zx_value ix_split_new(zx_value context, zx_value args) {
  int size = u_int(args, 0);
  if (size < 0 || size > INT32_MAX / 6) {
    ix3_error("NegativeArraySizeException", "numAttributes");
  }
  zx_value self = zxv_object();
  for (int side = 0; side < 2; side++) {
    zx_value data = zxv_array();
    gdx_extend(data, 6 * size, zxv_number(0));
    u_set(self, side ? "back" : "front", data);
  }
  u_number(self, "numFront", 0);
  u_number(self, "numBack", 0);
  u_number(self, "total", 0);
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "toString", ix_split_text);
    gdx_identify(methods, "com.badlogic.gdx.math.Intersector.SplitTriangle");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static void ix_copy(zx_value dest, int start, zx_value src, int from, int count) {
  if (start + count > zxv_length(dest) || from + count > zxv_length(src)) {
    ix3_error("ArrayIndexOutOfBoundsException", "triangle attributes");
  }
  /* Overlapping moves within a side always shift to the right. */
  for (int i = count - 1; i >= 0; i--) {
    zxv_set(dest, zxv_number(start + i), u_at(src, from + i));
  }
}

static zx_value ix_split(zx_value context, zx_value args) {
  zx_value triangle = u_at(args, 0), plane = u_at(args, 1), split = u_at(args, 2);
  int stride = zxv_length(triangle) / 3;
  if (stride < 3) {
    ix3_error("ArrayIndexOutOfBoundsException", "vertex position");
  }
  ZxMathVec3 normal = v3_coords(u_get(plane, "normal"));
  float distance[3];
  int back[3], n = 0;
  for (int i = 0; i < 3; i++) {
    distance[i] =
        vector_float_dot(normal, vector_static_args(triangle, 3, i * stride)) +
        (float)u_num(plane, "d");
    back[i] = distance[i] < 0;
    n += back[i];
  }
  zx_value buffers[] = {u_get(split, "front"), u_get(split, "back")};
  int single = n == 0 || n == 3;
  u_number(split, "numFront", single ? n == 0 : 3 - n);
  u_number(split, "numBack", single ? n == 3 : n);
  u_number(split, "total", single ? 1 : 3);
  if (single) {
    ix_copy(buffers[back[0]], 0, triangle, 0, zxv_length(triangle));
    return zxv_undefined();
  }
  int offsets[] = {0, 0};
  for (int i = 0; i < 3; i++) {
    int j = (i + 1) % 3, side = back[i];
    ix_copy(buffers[side], offsets[side], triangle, i * stride, stride);
    offsets[side] += stride;
    if (side == back[j]) {
      continue;
    }
    ZxMathVec3 dir = ix3_sub(vector_static_args(triangle, 3, j * stride),
                             vector_static_args(triangle, 3, i * stride));
    float t = -distance[i] / vector_float_dot(dir, normal);
    for (int k = 0; k < stride; k++) {
      float a = u_at_number(triangle, i * stride + k),
            b = u_at_number(triangle, j * stride + k);
      zx_value v = zxv_number(a + t * (b - a));
      for (int s = 0; s < 2; s++) {
        if (offsets[s] >= zxv_length(buffers[s])) {
          ix3_error("ArrayIndexOutOfBoundsException", "triangle attributes");
        }
        zxv_set(buffers[s], zxv_number(offsets[s]++), v);
      }
    }
  }
  /* Emit (a,b,c) and (c,d,a) in the original winding order. */
  zx_value quad = buffers[n == 2];
  ix_copy(quad, 3 * stride, quad, 2 * stride, 2 * stride);
  ix_copy(quad, 5 * stride, quad, 0, stride);
  return zxv_undefined();
}
#endif
