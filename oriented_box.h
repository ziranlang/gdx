#ifndef GDX_ORIENTED_BOX_H
#define GDX_ORIENTED_BOX_H
#include <float.h>

static int oriented_box(zx_value box) {
  return zxv_truth(
      u_get(box, "[[java:com.badlogic.gdx.math.collision.OrientedBoundingBox]]"));
}

static ZxMathVec3 box_vertex(zx_value box, int index) {
  if (oriented_box(box)) {
    return v3_coords(u_at(u_get(box, "__vertices"), index));
  }
  ZxMathVec3 lo = v3_coords(u_get(box, "min")), hi = v3_coords(u_get(box, "max"));
  return zx_vec3(index & 4 ? hi.x : lo.x, index & 2 ? hi.y : lo.y,
                 index & 1 ? hi.z : lo.z);
}

static zx_value box_vectors(int count) {
  zx_value vectors = zxv_array();
  for (int i = 0; i < count; i++) {
    u_push(vectors, v3_new_value(zx_vec3(0, 0, 0)));
  }
  return vectors;
}

/* setBounds only changes the vertices. Updating the transform also refreshes
 * the normalized axes and the inverse used for local-space containment. */
static void oriented_update(zx_value self, zx_value bounds, int refresh) {
  zx_value transform = u_get(self, "transform"), values = u_get(transform, "val");
  zx_value vertices = u_get(self, "__vertices");
  for (int i = 0; i < 8; i++) {
    zx_value vertex = u_at(vertices, i);
    v3_store(vertex, box_vertex(bounds, i));
    gdx_transform3(vertex, values, GDX_MUL);
  }
  if (!refresh) {
    return;
  }
  for (int i = 0; i < 3; ++i) {
    zx_value axis = u_at(u_get(self, "__axes"), i);
    v3_store(axis, vector_static_args(values, 3, 4 * i));
    zxv_method0(axis, "nor");
  }
  zx_value inverse = u_get(self, "__inverse");
  zxv_method1(inverse, "set", transform);
  zxv_method0(inverse, "inv");
}

static int oriented_contains(zx_value self, zx_value other) {
  zx_value bounds = u_get(self, "__bounds"),
           inverse = u_get(u_get(self, "__inverse"), "val");
  int point = !u_is_undefined(u_get(other, "x"));
  zx_value local = zxv_object();
  for (int i = 0; i < (point ? 1 : 8); ++i) {
    v3_store(local, point ? v3_coords(other) : box_vertex(other, i));
    gdx_transform3(local, inverse, GDX_MUL);
    if (!zxv_truth(zxv_method1(bounds, "contains", local))) {
      return 0;
    }
  }
  return 1;
}

static int oriented_intersects(zx_value a, zx_value b) {
  /* Separating axes are both sets of basis vectors and the nine pairwise
   * cross products. A shared face counts as an intersection. */
  ZxMathVec3 axes[15], av[8], bv[8];
  for (int i = 0; i < 8; ++i) {
    av[i] = box_vertex(a, i);
    bv[i] = box_vertex(b, i);
  }
  for (int i = 0; i < 3; ++i) {
    axes[i] = v3_coords(u_at(u_get(a, "__axes"), i));
    axes[3 + i] = oriented_box(b) ? v3_coords(u_at(u_get(b, "__axes"), i))
                                  : zx_vec3(i == 0, i == 1, i == 2);
  }
  for (int i = 0; i < 9; ++i) {
    ZxMathVec3 x = axes[i / 3], y = axes[3 + i % 3];
    axes[6 + i] = zx_vec3((float)(x.y * y.z) - (float)(x.z * y.y),
                          (float)(x.z * y.x) - (float)(x.x * y.z),
                          (float)(x.x * y.y) - (float)(x.y * y.x));
  }
  for (int i = 0; i < 15; ++i) {
    float a0 = FLT_MAX, a1 = -FLT_MAX, b0 = FLT_MAX, b1 = -FLT_MAX;
    for (int j = 0; j < 8; ++j) {
      float p = vector_float_dot(av[j], axes[i]), q = vector_float_dot(bv[j], axes[i]);
      a0 = u_min(p, a0);
      a1 = u_max(p, a1);
      b0 = u_min(q, b0);
      b1 = u_max(q, b1);
    }
    if (a1 < b0 || b1 < a0) {
      return 0;
    }
  }
  return 1;
}

enum {
  OB_VERTICES,
  OB_BOUNDS,
  OB_TRANSFORM,
  OB_SET_BOUNDS,
  OB_SET_TRANSFORM,
  OB_SET,
  OB_MUL,
  OB_CONTAINS,
  OB_INTERSECTS,
  OB_CORNER
};

static zx_value oriented_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           bounds = u_get(self, "__bounds"), transform = u_get(self, "transform");
  int op = u_int(binding, 1);
  switch (op) {
  case OB_VERTICES:
    return u_get(self, "__vertices");
  case OB_BOUNDS:
    return bounds;
  case OB_TRANSFORM:
    return transform;
  case OB_CORNER:
    return v3_store(first, box_vertex(self, u_int(binding, 2)));
  case OB_CONTAINS:
    return zxv_boolean(oriented_contains(self, first));
  case OB_INTERSECTS:
    return zxv_boolean(oriented_intersects(self, first));
  case OB_SET_BOUNDS:
  case OB_SET:
    zxv_method1(bounds, "set", first);
    oriented_update(self, first, 0);
    if (op == OB_SET_BOUNDS) {
      return zxv_undefined();
    }
    first = u_at(args, 1);
    break;
  }
  if (op == OB_MUL) {
    zxv_method1(transform, "mul", first);
  } else {
    zxv_method1(transform, "set", first);
  }
  oriented_update(self, bounds, 1);
  return op == OB_SET ? self : zxv_undefined();
}

static zx_value oriented_new(zx_value context, zx_value args) {
  (void)context;
  zx_value self = zxv_object(), matrix = zxv_import("./math.c", "Matrix4");
  zx_value bounds = bounds_new(zxv_undefined(), zxv_array()),
           transform = zxv_call0(matrix);
  if (zxv_length(args)) {
    zxv_method1(bounds, "set", u_at(args, 0));
  }
  if (zxv_length(args) > 1) {
    zxv_method1(transform, "set", u_at(args, 1));
  }
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"getVertices", "getBounds",    "getTransform",
                                        "setBounds",   "setTransform", "set",
                                        "mul",         "contains",     "intersects"};
    static const char *const corners[] = {
        "getCorner000", "getCorner001", "getCorner010", "getCorner011",
        "getCorner100", "getCorner101", "getCorner110", "getCorner111"};
    u_set(methods, "[[java:com.badlogic.gdx.math.collision.OrientedBoundingBox]]",
          zxv_boolean(1));
    for (int i = 0; i < OB_CORNER; ++i) {
      gdx_share(methods, names[i], oriented_method, i, 0);
    }
    for (int i = 0; i < 8; ++i) {
      gdx_share(methods, corners[i], oriented_method, OB_CORNER, i);
    }
    gdx_identify(methods, "com.badlogic.gdx.math.collision.OrientedBoundingBox");
  }
  zxv_set_prototype(self, methods);

  u_set(self, "__bounds", bounds);
  u_set(self, "transform", transform);
  u_set(self, "__inverse", zxv_call0(matrix));
  u_set(self, "__axes", box_vectors(3));
  u_set(self, "__vertices", box_vectors(8));

  oriented_update(self, bounds, 1);
  return self;
}
#endif
