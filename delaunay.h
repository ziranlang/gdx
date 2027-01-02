#ifndef GDX_DELAUNAY_H
#define GDX_DELAUNAY_H
#include "predicates_exact.h"

/* libGDX 1.14.2 DelaunayTriangulator (Apache-2.0). Points are added from left to
 * right. Three points at infinity, numbered after the last coordinate, close
 * the hull, so every other test uses exact predicates on real coordinates.
 * The order of the working list decides the order of the result. */
#define DELAUNAY_NAME "com.badlogic.gdx.math.DelaunayTriangulator"

enum { MESH_INSIDE, MESH_COMPLETE, MESH_INCOMPLETE };

typedef struct {
  int *v;
  int n, capacity;
} MeshList;

static void *mesh_alloc(size_t bytes) {
  void *block = malloc(bytes ? bytes : 1);
  if (!block) {
    ix3_error("OutOfMemoryError", "triangulation");
  }
  return block;
}

static void mesh_push(MeshList *list, int a, int b, int c) {
  if (list->n + 3 > list->capacity) {
    int capacity = list->capacity * 2 + 48;
    int *v = mesh_alloc(capacity * sizeof *v);
    for (int i = 0; i < list->n; i++) {
      v[i] = list->v[i];
    }
    free(list->v);
    list->v = v;
    list->capacity = capacity;
  }
  int *at = list->v + list->n;
  at[0] = a;
  at[1] = b;
  at[2] = c;
  list->n += 3;
}

/* An unordered libGDX array fills a gap from its end. */
static void mesh_drop(MeshList *list, int start) {
  int from = list->n - 3 > start + 3 ? list->n - 3 : start + 3;
  for (int i = from; i < list->n; i++) {
    list->v[start + i - from] = list->v[i];
  }
  list->n -= 3;
}

static int mesh_in(int inside) {
  return inside ? MESH_INSIDE : MESH_INCOMPLETE;
}

static int mesh_circle(double xp, double yp, const float *a, const float *b,
                       const float *c) {
  double v[8] = {a[0], a[1], b[0], b[1], c[0], c[1], xp, yp};
  if (circle_exact(v, 0) < 0) {
    return MESH_INSIDE;
  }
  double ax = v[0] - v[4], ay = v[1] - v[5], bx = v[2] - v[4], by = v[3] - v[5];
  double det = ax * by - bx * ay;
  if (det == 0) {
    return MESH_INCOMPLETE;
  }
  double al = ax * ax + ay * ay, bl = bx * bx + by * by;
  double ux = (by * al - ay * bl) / (2 * det), uy = (ax * bl - bx * al) / (2 * det);
  double dx = xp - (v[4] + ux);
  return dx > 0 && dx * dx > ux * ux + uy * uy ? MESH_COMPLETE : MESH_INCOMPLETE;
}

/* A circle through a point at infinity is a half plane. The kinds 0, 2 and 4
 * are the points at the left, right and top. */
static int mesh_half(double xp, double yp, const float *a, const float *b, int kind) {
  double ax = a[0], ay = a[1], bx = b[0], by = b[1];
  double side = orient_exact(ax, ay, bx, by, xp, yp);
  double dx = kind == 0 ? -1 : kind == 2 ? 1 : 0, dy = kind == 4;
  double factor = (bx - ax) * dy - (by - ay) * dx;
  if (side == 0) {
    if (fabs(bx - ax) >= fabs(by - ay)) {
      return mesh_in(ax < bx ? xp > ax && xp < bx : xp > bx && xp < ax);
    }
    return mesh_in(ay < by ? yp > ay && yp < by : yp > by && yp < ay);
  }
  if (factor == 0) {
    return mesh_in(kind != 4 && yp < ay);
  }
  return mesh_in((side < 0) == (factor < 0));
}

static int mesh_test(const float *points, int end, double x, double y, const int *t) {
  int real[3], kinds = 0, n = 0;
  for (int i = 0; i < 3; i++) {
    if (t[i] < end) {
      real[n++] = t[i];
    } else {
      kinds += t[i] - end;
    }
  }
  if (n == 3) {
    return mesh_circle(x, y, points + t[0], points + t[1], points + t[2]);
  }
  if (n == 2) {
    return mesh_half(x, y, points + real[0], points + real[1], kinds);
  }
  if (n == 0) {
    return MESH_INSIDE;
  }
  double dx = x - points[real[0]], dy = y - points[real[0] + 1];
  return mesh_in(kinds == 2 ? dy < 0 : dy > (kinds == 4 ? dx : -dx));
}

static void mesh_swap(float *points, int *order, int a, int b) {
  for (int k = 0; k < 2; k++) {
    float x = points[a + k];
    points[a + k] = points[b + k];
    points[b + k] = x;
  }
  int i = order[a / 2];
  order[a / 2] = order[b / 2];
  order[b / 2] = i;
}

/* A library sort would order equal coordinates differently. */
static void mesh_sort(float *points, int *order, int lower, int upper) {
  while (lower < upper) {
    float pivot = points[lower];
    int down = lower + 2, up = upper;
    while (down < up) {
      while (down < up && points[down] <= pivot) {
        down += 2;
      }
      while (points[up] > pivot) {
        up -= 2;
      }
      if (down < up) {
        mesh_swap(points, order, down, up);
      }
    }
    if (pivot > points[up]) {
      mesh_swap(points, order, lower, up);
    }
    if (up - lower < upper - up) {
      mesh_sort(points, order, lower, up - 2);
      lower = up + 2;
    } else {
      mesh_sort(points, order, up + 2, upper);
      upper = up - 2;
    }
  }
}

static void mesh_build(const float *points, int start, int end, MeshList *open,
                       MeshList *done) {
  MeshList edges = {0};
  mesh_push(open, end, end + 4, end + 2);
  for (int p = start; p < end; p += 2) {
    double x = points[p], y = points[p + 1];
    edges.n = 0;
    for (int at = open->n - 3; at >= 0; at -= 3) {
      int t[3] = {open->v[at], open->v[at + 1], open->v[at + 2]};
      int state = mesh_test(points, end, x, y, t);
      if (state == MESH_COMPLETE) {
        mesh_push(done, t[0], t[1], t[2]);
      } else if (state == MESH_INSIDE) {
        for (int i = 0; i < 3; i++) {
          mesh_push(&edges, t[i], t[(i + 1) % 3], 0);
        }
      }
      if (state != MESH_INCOMPLETE) {
        mesh_drop(open, at);
      }
    }
    /* Only edges that belong to one removed triangle meet the new point. */
    for (int i = 0; i < edges.n; i += 3) {
      int a = edges.v[i], b = edges.v[i + 1], shared = a < 0;
      for (int j = i + 3; j < edges.n && a >= 0; j += 3) {
        if (a == edges.v[j + 1] && b == edges.v[j]) {
          shared = 1;
          edges.v[j] = -1;
        }
      }
      if (!shared) {
        mesh_push(open, a, b, p);
      }
    }
  }
  free(edges.v);
  for (int i = 0; i < open->n; i += 3) {
    int *t = open->v + i;
    if (t[0] < end && t[1] < end && t[2] < end) {
      mesh_push(done, t[0], t[1], t[2]);
    }
  }
}

static zx_value mesh_compute(zx_value self, zx_value args) {
  zx_value source = u_at(args, 0), triangles = u_get(self, "__triangles");
  int sliced = zxv_is_number(u_at(args, 1)),
      sorted = zxv_truth(u_at(args, sliced ? 3 : 1));
  if (u_is_null(source)) {
    ix3_error("NullPointerException", "points");
  }
  zx_value coords = zxv_is_array(source) ? source : u_get(source, "items");
  int start = sliced ? u_int(args, 1) : 0;
  int count = sliced                 ? u_int(args, 2)
              : zxv_is_array(source) ? (int)zxv_length(coords)
                                     : (int)u_num(source, "size");
  if (count > 32767) {
    ix3_error("IllegalArgumentException", "count must be <= 32767");
  }
  zxv_method0(triangles, "clear");
  if (count < 6) {
    return triangles;
  }
  if (start < 0 || count % 2 || count > (int)zxv_length(coords) - start) {
    ix3_error("ArrayIndexOutOfBoundsException", "point slice");
  }
  float *points = mesh_alloc(count * sizeof *points);
  int *order = mesh_alloc(count / 2 * sizeof *order);
  for (int i = 0; i < count; i++) {
    points[i] = (float)u_at_number(coords, start + i);
  }
  for (int i = 0; i < count / 2; i++) {
    order[i] = i;
  }
  if (!sorted) {
    mesh_sort(points, order, 0, count - 2);
  }
  MeshList open = {0}, done = {0};
  mesh_build(points, 0, count, &open, &done);
  for (int i = 0; i < done.n; i++) {
    zxv_method1(triangles, "add", zxv_number(order[done.v[i] / 2]));
  }
  free(open.v);
  free(done.v);
  free(order);
  free(points);
  return triangles;
}

/* Drops the triangles whose centre lies outside the hull. */
static zx_value mesh_trim(zx_value self, zx_value args) {
  zx_value triangles = u_at(args, 0), points = u_at(args, 1);
  zx_value items = u_get(triangles, "items");
  for (int i = (int)u_num(triangles, "size") - 1; i >= 0; i -= 3) {
    float x = 0, y = 0;
    for (int k = 2; k >= 0; k--) {
      ZxPoint2f p = set_point(points, 2 * u_int(items, i - k));
      x += p.x;
      y += p.y;
    }
    zx_value test[] = {u_at(args, 2), u_at(args, 3), u_at(args, 4), zxv_number(x / 3),
                       zxv_number(y / 3)};
    if (!ix_inside(u_array(test, 5))) {
      for (int k = 0; k < 3; k++) {
        zxv_method1(triangles, "removeIndex", zxv_number(i - k));
      }
    }
  }
  return zxv_undefined();
}

static zx_value mesh_new(zx_value context, zx_value args) {
  /* Unordered, as upstream: removing an index moves the last one into its place. */
  zx_value self =
      zxv_record("__triangles", zxv_call2(zxv_import("./arrays.c", "ShortArray"),
                                          zxv_boolean(0), zxv_number(16)));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "computeTriangles", mesh_compute);
    gdx_share_self(methods, "trim", mesh_trim);
    gdx_identify(methods, DELAUNAY_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
