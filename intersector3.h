#ifndef GDX_INTERSECTOR3_H
#define GDX_INTERSECTOR3_H
#include "vector3_values.h"
#include <float.h>

/* Intersector.java, libGDX 1.14.2 (Apache-2.0). Use the shared vector core
 * and round intermediates at the boundaries of Java's float operations. */
enum {
  IX3_SEGMENT_PLANE,
  IX3_LINE_PLANE,
  IX3_RAY_PLANE,
  IX3_PLANES,
  IX3_BOX_PLANE,
  IX3_TRIANGLE,
  IX3_TRIANGLES,
  IX3_SPHERE,
  IX3_BOX,
  IX3_FAST_BOX,
  IX3_ORIENTED,
  IX3_FAST_ORIENTED,
  IX3_FRUSTUM,
  IX3_OVERLAP
};

static ZxMathVec3 ix3_round(ZxMathVec3 v) {
  return zx_vec3((float)v.x, (float)v.y, (float)v.z);
}

static ZxMathVec3 ix3_sub(ZxMathVec3 a, ZxMathVec3 b) {
  return ix3_round(zx_vec3_sub(a, b));
}

static ZxMathVec3 ix3_at(ZxMathVec3 origin, ZxMathVec3 direction, float t) {
  return vector_float_step(origin, direction, t);
}

/* DETAIL is the text of libGDX. For the errors of the JVM itself, which have no text
 * here, it only tells the reader of this code what is missing. */
static void ix3_error(const char *name, const char *detail) {
  int own =
      !strcmp(name, "IllegalArgumentException") || !strcmp(name, "RuntimeException");
  gdx_raise(name, own ? detail : NULL, 0, 0, 0);
}

static zx_value ix3_hit(zx_value out, ZxMathVec3 point) {
  if (!u_is_null(out)) {
    v3_store(out, point);
  }
  return zxv_boolean(1);
}

static void ix3_required(zx_value out) {
  if (u_is_null(out)) {
    ix3_error("NullPointerException", "intersection");
  }
}

static int ix3_inside(ZxMathVec3 p, ZxMathVec3 a, ZxMathVec3 b, ZxMathVec3 c) {
  a = ix3_sub(a, p);
  b = ix3_sub(b, p);
  c = ix3_sub(c, p);
  ZxMathVec3 bc = vector_float_cross(b, c);
  return vector_float_dot(bc, vector_float_cross(c, a)) >= 0 &&
         vector_float_dot(bc, vector_float_cross(a, b)) >= 0;
}

static zx_value ix3_plane(zx_value args, int op) {
  zx_value first = u_at(args, 0);
  int index = op == IX3_LINE_PLANE ? 6 : op == IX3_RAY_PLANE ? 1 : 2;
  zx_value plane = u_at(args, index), out = u_at(args, index + 1);
  ZxMathVec3 n = v3_coords(u_get(plane, "normal")), origin, dir;
  if (op == IX3_LINE_PLANE) {
    origin = vector_static_args(args, 3, 0);
    dir = ix3_sub(vector_static_args(args, 3, 3), origin);
  } else if (op == IX3_SEGMENT_PLANE) {
    origin = v3_coords(first);
    dir = ix3_sub(v3_coords(u_at(args, 1)), origin);
  } else {
    origin = v3_coords(u_get(first, "origin"));
    dir = v3_coords(u_get(first, "direction"));
  }
  float denom = vector_float_dot(dir, n);
  float distance = vector_float_dot(origin, n) + (float)u_num(plane, "d");
  if (denom == 0 && (op == IX3_SEGMENT_PLANE || distance != 0)) {
    return op == IX3_LINE_PLANE ? zxv_number(-1) : zxv_boolean(0);
  }
  float t = denom == 0 ? 0 : -distance / denom;
  if ((op != IX3_LINE_PLANE && t < 0) || (op == IX3_SEGMENT_PLANE && t > 1)) {
    return zxv_boolean(0);
  }
  if (op == IX3_SEGMENT_PLANE) {
    ix3_required(out);
  }
  zx_value hit = ix3_hit(out, ix3_at(origin, dir, t));
  return op == IX3_LINE_PLANE ? zxv_number(t) : hit;
}

static zx_value ix3_planes(zx_value args) {
  zx_value a = u_at(args, 0), b = u_at(args, 1), c = u_at(args, 2), out = u_at(args, 3);
  ZxMathVec3 x = v3_coords(u_get(a, "normal")), y = v3_coords(u_get(b, "normal")),
             z = v3_coords(u_get(c, "normal"));
  ZxMathVec3 yz = vector_float_cross(y, z);
  float f = -vector_float_dot(x, yz);
  if (fabsf(f) < 1e-6f) {
    return zxv_boolean(0);
  }
  ix3_required(out);
  ZxMathVec3 result = ix3_round(zx_vec3_scale(vector_float_cross(x, y), u_num(c, "d")));
  result = ix3_at(result, yz, u_num(a, "d"));
  result = ix3_at(result, vector_float_cross(z, x), u_num(b, "d"));
  return ix3_hit(out, zx_vec3_scale(result, 1.0f / f));
}

static zx_value ix3_box_plane(zx_value args) {
  zx_value first = u_at(args, 0), second = u_at(args, 1);
  int box = !u_is_undefined(u_get(first, "__center"));
  ZxMathVec3 center = v3_coords(box ? u_get(first, "__center") : first);
  ZxMathVec3 half = box ? zx_vec3_scale(v3_coords(u_get(first, "__dimensions")), 0.5)
                        : v3_coords(second);
  ZxMathVec3 normal = v3_coords(box ? u_get(second, "normal") : u_at(args, 2));
  float distance = box ? u_num(second, "d") : u_at_number(args, 3);
  float radius =
      vector_float_dot(half, zx_vec3(fabs(normal.x), fabs(normal.y), fabs(normal.z)));
  /* This overload uses n dot center - distance, unlike Plane.distance. */
  return zxv_boolean(fabsf(vector_float_dot(normal, center) - distance) <= radius);
}

static int ix3_triangle(ZxMathVec3 origin, ZxMathVec3 dir, ZxMathVec3 a, ZxMathVec3 b,
                        ZxMathVec3 c, ZxMathVec3 *out) {
  ZxMathVec3 ab = ix3_sub(b, a), ac = ix3_sub(c, a);
  ZxMathVec3 p = vector_float_cross(dir, ac);
  float det = vector_float_dot(ab, p);
  if (fabsf(det) <= 1e-6f) {
    ZxMathVec3 n = vector_float_unit(vector_float_cross(ix3_sub(a, b), ix3_sub(b, c)));
    if (vector_float_dot(n, origin) != vector_float_dot(n, a) ||
        !ix3_inside(origin, a, b, c)) {
      return 0;
    }
    *out = origin;
    return 1;
  }
  float inv = 1.0f / det;
  ZxMathVec3 delta = ix3_sub(origin, a);
  float u = vector_float_dot(delta, p) * inv;
  if (u < 0 || u > 1) {
    return 0;
  }
  ZxMathVec3 q = vector_float_cross(delta, ab);
  float v = vector_float_dot(dir, q) * inv, t = vector_float_dot(ac, q) * inv;
  if (v < 0 || u + v > 1 || t < 0) {
    return 0;
  }
  *out = t <= 1e-6f ? origin : ix3_at(origin, dir, t);
  return 1;
}

static zx_value ix3_triangles(zx_value args, ZxMathVec3 origin, ZxMathVec3 dir) {
  zx_value vertices = u_at(args, 1), indices = u_at(args, 2);
  int indexed = zxv_is_array(indices);
  int list = !indexed && !zxv_is_array(vertices);
  int vectors =
      list || (!indexed && zxv_length(vertices) && u_is_object(u_at(vertices, 0)));
  int stride = indexed ? u_int(args, 3) : 3;
  int length = list ? zxv_as_number(zxv_method0(vertices, "size"))
                    : zxv_length(indexed ? indices : vertices);
  int step = indexed || vectors ? 3 : 9;
  if (length % step) {
    ix3_error("RuntimeException", indexed || vectors
                                      ? "triangle list size is not a multiple of 3"
                                      : "triangles array size is not a multiple of 9");
  }
  ZxMathVec3 best = origin;
  float nearest = FLT_MAX;
  for (int i = 0; i < length; i += step) {
    ZxMathVec3 points[3], hit;
    for (int j = 0; j < 3; j++) {
      if (vectors) {
        zx_value v = list ? zxv_method1(vertices, "get", zxv_number(i + j))
                          : u_at(vertices, i + j);
        if (u_is_null(v)) {
          ix3_error("NullPointerException", "triangle vertex");
        }
        points[j] = v3_coords(v);
        continue;
      }
      int offset =
          indexed ? gdx_i32((double)u_int(indices, i + j) * stride) : i + 3 * j;
      if (offset < 0 || offset > (int)zxv_length(vertices) - 3) {
        ix3_error("ArrayIndexOutOfBoundsException", "vertex index");
      }
      points[j] = vector_static_args(vertices, 3, offset);
    }
    if (ix3_triangle(origin, dir, points[0], points[1], points[2], &hit)) {
      ZxMathVec3 delta = ix3_sub(hit, origin);
      float dist = vector_float_dot(delta, delta);
      if (dist < nearest) {
        nearest = dist;
        best = hit;
      }
    }
  }
  return nearest == FLT_MAX ? zxv_boolean(0)
                            : ix3_hit(u_at(args, indexed ? 4 : 2), best);
}

static float ix3_axis(ZxMathVec3 v, int i) {
  return i == 0 ? v.x : i == 1 ? v.y : v.z;
}

static zx_value ix3_box(zx_value args, ZxMathVec3 origin, ZxMathVec3 dir) {
  zx_value box = u_at(args, 1), out = u_at(args, 2);
  if (zxv_truth(zxv_method1(box, "contains", u_get(u_at(args, 0), "origin")))) {
    return ix3_hit(out, origin);
  }
  ZxMathVec3 lo = v3_coords(u_get(box, "min")), hi = v3_coords(u_get(box, "max"));
  float nearest = FLT_MAX;
  for (int i = 0; i < 3; i++) {
    float o = ix3_axis(origin, i), d = ix3_axis(dir, i);
    if (d == 0) {
      continue;
    }
    float t = (ix3_axis(d > 0 ? lo : hi, i) - o) / d;
    if (t < 0 || t >= nearest) {
      continue;
    }
    ZxMathVec3 point = ix3_at(origin, dir, t);
    int valid = 1;
    for (int j = 0; j < 3; j++) {
      if (j != i && (ix3_axis(point, j) < ix3_axis(lo, j) ||
                     ix3_axis(point, j) > ix3_axis(hi, j))) {
        valid = 0;
      }
    }
    if (valid) {
      nearest = t;
    }
  }
  if (nearest == FLT_MAX) {
    return zxv_boolean(0);
  }
  ZxMathVec3 point = ix3_at(origin, dir, nearest);
  return ix3_hit(out, zx_vec3(fmin(hi.x, fmax(lo.x, point.x)),
                              fmin(hi.y, fmax(lo.y, point.y)),
                              fmin(hi.z, fmax(lo.z, point.z))));
}

static zx_value ix3_slabs(zx_value args, ZxMathVec3 origin, ZxMathVec3 dir, int op) {
  zx_value first = u_at(args, 1), second = u_at(args, 2);
  int oriented = op != IX3_FAST_BOX;
  int obb = oriented && !u_is_undefined(u_get(first, "__bounds"));
  zx_value box = obb ? u_get(first, "__bounds") : first;
  ZxMathVec3 low, high, delta;
  zx_value matrix = zxv_undefined();
  if (oriented) {
    matrix = u_get(obb ? u_get(first, "transform") : second, "val");
    delta = ix3_sub(vector_static_args(matrix, 3, 12), origin);
    low = v3_coords(u_get(box, "min"));
    high = v3_coords(u_get(box, "max"));
  } else {
    int cached = !u_is_undefined(u_get(first, "__center"));
    ZxMathVec3 center = v3_coords(cached ? u_get(first, "__center") : first);
    ZxMathVec3 half =
        zx_vec3_scale(v3_coords(cached ? u_get(first, "__dimensions") : second), 0.5);
    low = ix3_sub(ix3_sub(center, half), origin);
    high = ix3_sub(ix3_round(zx_vec3_add(center, half)), origin);
  }
  float enter = 0, leave = FLT_MAX;
  for (int i = 0; i < 3; i++) {
    float a = ix3_axis(low, i), b = ix3_axis(high, i);
    if (oriented) {
      ZxMathVec3 axis = vector_static_args(matrix, 3, 4 * i);
      float e = vector_float_dot(axis, delta), f = vector_float_dot(dir, axis);
      if (fabsf(f) <= 1e-6f) {
        if (a - e > 0 || b - e < 0) {
          return zxv_boolean(0);
        }
        continue;
      }
      a = (e + a) / f;
      b = (e + b) / f;
    } else {
      /* The fast overload uses reciprocal multiplication. Parallel rays
       * right on a face produce a NaN interval and fail the final test. */
      float component = ix3_axis(dir, i);
      if (component == 0) {
        if (a >= 0 || b <= 0) {
          return zxv_boolean(0);
        }
        continue;
      }
      float inv = 1.0f / component;
      a *= inv;
      b *= inv;
    }
    enter = fmaxf(enter, fminf(a, b));
    leave = fminf(leave, fmaxf(a, b));
    if (leave < enter) {
      return zxv_boolean(0);
    }
  }
  return op == IX3_ORIENTED
             ? ix3_hit(u_at(args, obb ? 2 : 3), ix3_at(origin, dir, enter))
             : zxv_boolean(1);
}

static zx_value ix3_frustum(zx_value frustum, zx_value box) {
  zx_value vertices = u_get(box, "__vertices");
  int oriented = zxv_is_array(vertices);
  zx_value points = u_get(frustum, "planePoints");
  for (int i = 0; i < 8; i++) {
    zx_value hit;
    if (oriented) {
      hit = zxv_method1(frustum, "pointInFrustum", u_at(vertices, i));
    } else {
      zx_value lo = u_get(box, "min"), hi = u_get(box, "max");
      hit = zxv_method3(frustum, "pointInFrustum", u_get(i & 4 ? hi : lo, "x"),
                        u_get(i & 2 ? hi : lo, "y"), u_get(i & 1 ? hi : lo, "z"));
    }
    if (zxv_truth(hit) || zxv_truth(zxv_method1(box, "contains", u_at(points, i)))) {
      return zxv_boolean(1);
    }
  }
  return zxv_boolean(0);
}

static zx_value ix3_overlap(zx_value args) {
  zx_value axes = u_at(args, 0);
  for (int i = 0; i < zxv_length(axes); i++) {
    ZxMathVec3 axis = v3_coords(u_at(axes, i));
    float low[2] = {FLT_MAX, FLT_MAX}, high[2] = {-FLT_MAX, -FLT_MAX};
    for (int k = 0; k < 2; k++) {
      zx_value vertices = u_at(args, k + 1);
      for (int j = 0; j < zxv_length(vertices); j++) {
        float p = vector_float_dot(v3_coords(u_at(vertices, j)), axis);
        low[k] = fminf(low[k], p);
        high[k] = fmaxf(high[k], p);
      }
    }
    if (high[0] < low[1] || high[1] < low[0]) {
      return zxv_boolean(0);
    }
  }
  return zxv_boolean(1);
}

static zx_value ix3_method(zx_value binding, zx_value args) {
  int op = zxv_as_number(binding);
  zx_value first = u_at(args, 0), second = u_at(args, 1);
  if (op <= IX3_RAY_PLANE) {
    return ix3_plane(args, op);
  }
  if (op == IX3_PLANES) {
    return ix3_planes(args);
  }
  if (op == IX3_BOX_PLANE) {
    return ix3_box_plane(args);
  }
  if (op == IX3_FRUSTUM) {
    return ix3_frustum(first, second);
  }
  if (op == IX3_OVERLAP) {
    return ix3_overlap(args);
  }
  ZxMathVec3 origin = v3_coords(u_get(first, "origin")),
             dir = v3_coords(u_get(first, "direction"));
  if (op == IX3_TRIANGLE) {
    ZxMathVec3 hit;
    if (ix3_triangle(origin, dir, v3_coords(second), v3_coords(u_at(args, 2)),
                     v3_coords(u_at(args, 3)), &hit)) {
      return ix3_hit(u_at(args, 4), hit);
    }
    return zxv_boolean(0);
  }
  if (op == IX3_TRIANGLES) {
    return ix3_triangles(args, origin, dir);
  }
  if (op == IX3_SPHERE) {
    ZxMathVec3 center = v3_coords(second);
    float along = vector_float_dot(dir, ix3_sub(center, origin));
    ZxMathVec3 offset = ix3_sub(center, ix3_at(origin, dir, along));
    float d2 = vector_float_dot(offset, offset), r = u_at_number(args, 2);
    if (along < 0 || d2 > r * r) {
      return zxv_boolean(0);
    }
    return ix3_hit(u_at(args, 3), ix3_at(origin, dir, along - sqrtf(r * r - d2)));
  }
  if (op == IX3_BOX) {
    return ix3_box(args, origin, dir);
  }
  return ix3_slabs(args, origin, dir, op);
}

static void ix3_register(zx_value type) {
  static const char *const methods[] = {
      "intersectSegmentPlane",      "intersectLinePlane",
      "intersectRayPlane",          "intersectPlanes",
      "intersectBoundsPlaneFast",   "intersectRayTriangle",
      "intersectRayTriangles",      "intersectRaySphere",
      "intersectRayBounds",         "intersectRayBoundsFast",
      "intersectRayOrientedBounds", "intersectRayOrientedBoundsFast",
      "intersectFrustumBounds",     "hasOverlap"};
  for (int i = 0; i < u_count(methods); i++) {
    u_set(type, methods[i], zxv_bind(ix3_method, zxv_number(i)));
  }
}
#endif
