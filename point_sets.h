#ifndef GDX_POINT_SETS_H
#define GDX_POINT_SETS_H

/* libGDX 1.14.2 Bresenham2, ConvexHull and EarClippingTriangulator (Apache-2.0).
 * Results are reusable libGDX collections, including the caller-owned line buffer. */
#define GRID_LINE_NAME "com.badlogic.gdx.math.Bresenham2"
#define HULL_NAME "com.badlogic.gdx.math.ConvexHull"
#define EAR_NAME "com.badlogic.gdx.math.EarClippingTriangulator"

static zx_value grid_line(zx_value self, zx_value args) {
  int objects = u_is_object(u_at(args, 0));
  int x = objects ? u_num(u_at(args, 0), "x") : u_int(args, 0);
  int y = objects ? u_num(u_at(args, 0), "y") : u_int(args, 1);
  int end_x = objects ? u_num(u_at(args, 1), "x") : u_int(args, 2);
  int end_y = objects ? u_num(u_at(args, 1), "y") : u_int(args, 3);
  zx_value pool = u_at(args, 4), points = u_at(args, 5);
  if (u_is_undefined(pool)) {
    pool = u_get(self, "__pool");
    points = u_get(self, "__points");
    zxv_method1(pool, "freeAll", points);
    zxv_method0(points, "clear");
  }
  if (u_is_null(pool) || u_is_null(points)) {
    ix3_error("NullPointerException", "line output");
  }
  int dx = gdx_i32((double)end_x - x), dy = gdx_i32((double)end_y - y);
  int sx = (dx > 0) - (dx < 0), sy = (dy > 0) - (dy < 0);
  int width = gdx_i32(fabs((double)dx)), height = gdx_i32(fabs((double)dy));
  int steep = height > width, span = steep ? height : width,
      rise = steep ? width : height;
  int error = 0;
  for (int i = 0;; i++) {
    zx_value point = zxv_method0(pool, "obtain");
    zxv_method2(point, "set", zxv_number(x), zxv_number(y));
    zxv_method1(points, "add", point);
    if (i == span) {
      break;
    }
    error = gdx_i32(error + 2.0 * rise);
    int diagonal = error > span;
    if (diagonal) {
      error = gdx_i32(error - 2.0 * span);
    }
    if (!steep || diagonal) {
      x = gdx_i32((double)x + sx);
    }
    if (steep || diagonal) {
      y = gdx_i32((double)y + sy);
    }
  }
  return points;
}

static zx_value grid_line_new(zx_value context, zx_value args) {
  zx_value factory = zxv_bind(shape_new, zxv_number(SH_GRID2));
  zx_value self = zxv_record(
      "__points", zxv_call0(zxv_import("./collections.c", "Array")), "__pool",
      zxv_call1(zxv_import("./collections.c", "DefaultPool"), factory));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "line", grid_line);
    gdx_identify(methods, GRID_LINE_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

static ZxPoint2f set_point(zx_value coords, int i) {
  return (ZxPoint2f){(float)u_at_number(coords, i), (float)u_at_number(coords, i + 1)};
}

static zx_value set_slice(zx_value args, int *start, int *count) {
  zx_value source = u_at(args, 0);
  if (u_is_null(source)) {
    ix3_error("NullPointerException", "points");
  }
  int raw = zxv_is_array(source), sliced = zxv_is_number(u_at(args, 1));
  zx_value coords = raw ? source : u_get(source, "items");
  *start = sliced ? u_int(args, 1) : 0;
  *count = sliced ? u_int(args, 2) : raw ? zxv_length(coords) : u_num(source, "size");
  return coords;
}

/* Keep a permutation of coordinate offsets. A stable library sort would change
 * which duplicate survives and which original index appears in the result. */
static void set_swap(zx_value order, int i, int j) {
  zx_value a = u_at(order, i);
  zxv_set(order, zxv_number(i), u_at(order, j));
  zxv_set(order, zxv_number(j), a);
}

static int hull_after(ZxPoint2f a, ZxPoint2f b, int down) {
  return a.x > b.x || (a.x == b.x && (down ? a.y < b.y : a.y > b.y));
}

static void hull_sort(zx_value coords, zx_value order, int down) {
  zx_value ranges = zxv_array();
  u_push(ranges, zxv_number(0));
  u_push(ranges, zxv_number(zxv_length(order) - 1));
  while (zxv_length(ranges)) {
    int right = zxv_as_number(zxv_method0(ranges, "pop"));
    int left = zxv_as_number(zxv_method0(ranges, "pop"));
    while (left < right) {
      ZxPoint2f pivot = set_point(coords, u_int(order, left));
      int i = left, j = right;
      while (i < j) {
        while (i < j && (float)u_at_number(coords, u_int(order, i)) <= pivot.x) {
          i++;
        }
        while (j > left &&
               hull_after(set_point(coords, u_int(order, j)), pivot, down)) {
          j--;
        }
        if (i < j) {
          set_swap(order, i, j);
        }
      }
      if (hull_after(pivot, set_point(coords, u_int(order, j)), down)) {
        set_swap(order, left, j);
      }
      /* Continue with the smaller partition to bound pending ranges. */
      if (j - left < right - j) {
        u_push(ranges, zxv_number(j + 1));
        u_push(ranges, zxv_number(right));
        right = j - 1;
      } else {
        u_push(ranges, zxv_number(left));
        u_push(ranges, zxv_number(j - 1));
        left = j + 1;
      }
    }
  }
}

static zx_value hull_compute(zx_value context, zx_value args) {
  zx_value self = u_at(context, 0), hull = u_get(self, "__hull"),
           indices = u_get(self, "__indices");
  int indexed = zxv_truth(u_at(context, 1)), start, count;
  zx_value coords = set_slice(args, &start, &count);
  if (indexed && count > 32767) {
    ix3_error("IllegalArgumentException", "count must be <= 32767");
  }
  int option = zxv_is_number(u_at(args, 1)) ? 3 : 1;
  int sorted = zxv_truth(u_at(args, option)),
      down = !indexed || zxv_truth(u_at(args, option + 1));
  if (start < 0 || count < 0 || count > (int)zxv_length(coords) - start) {
    ix3_error("ArrayIndexOutOfBoundsException", "point slice");
  }
  zx_value order = zxv_array();
  for (int i = 0; i < count; i += 2) {
    u_push(order, zxv_number(start + i));
  }
  if (!sorted) {
    hull_sort(coords, order, down);
  }
  zxv_method0(hull, "clear");
  if (indexed) {
    zxv_method0(indices, "clear");
  }
  int n = zxv_length(order), used = 0;
  for (int pass = 0; pass < 2; pass++) {
    int threshold = pass ? used + 2 : 4;
    for (int i = pass ? n - 2 : 0; i >= 0 && i < n; i += pass ? -1 : 1) {
      int offset = u_int(order, i);
      ZxPoint2f p = set_point(coords, offset);
      zx_value items = u_get(hull, "items");
      while (used >= threshold && zx_line_side(set_point(items, used - 4),
                                               set_point(items, used - 2), p) <= 0) {
        used -= 2;
      }
      u_number(hull, "size", used);
      zxv_method2(hull, "add", zxv_number(p.x), zxv_number(p.y));
      if (indexed) {
        u_number(indices, "size", used / 2);
        zxv_method1(indices, "add", zxv_number((offset - (sorted ? 0 : start)) / 2));
      }
      used += 2;
    }
  }
  return indexed ? indices : hull;
}

static zx_value hull_new(zx_value context, zx_value args) {
  zx_value self =
      zxv_record("__hull", zxv_call0(zxv_import("./arrays.c", "FloatArray")),
                 "__indices", zxv_call0(zxv_import("./arrays.c", "IntArray")));
  zx_value methods;
  if (gdx_class(self, "hull", 0, &methods)) {
    gdx_share_with(methods, "computePolygon", hull_compute, zxv_list(zxv_boolean(0)));
    gdx_share_with(methods, "computeIndices", hull_compute, zxv_list(zxv_boolean(1)));
    gdx_identify(methods, HULL_NAME);
  }

  return self;
}

/* The ear test uses the clockwise signed area, including points on an edge. */
static int ear_sign(ZxPoint2f a, ZxPoint2f b, ZxPoint2f c) {
  float area = a.x * (c.y - b.y);
  area += b.x * (a.y - c.y);
  area += c.x * (b.y - a.y);
  return (area > 0) - (area < 0);
}

static int ear_kind(zx_value coords, zx_value ring, int n, int i) {
  return ear_sign(set_point(coords, 2 * u_int(ring, (i + n - 1) % n)),
                  set_point(coords, 2 * u_int(ring, i)),
                  set_point(coords, 2 * u_int(ring, (i + 1) % n)));
}

static int ear_select(zx_value coords, zx_value ring, zx_value kinds, int n) {
  int first = -1;
  for (int i = 0; i < n; i++) {
    if (u_int(kinds, i) < 0) {
      continue;
    }
    if (first < 0) {
      first = i;
    }
    int prev = (i + n - 1) % n, next = (i + 1) % n;
    ZxPoint2f a = set_point(coords, 2 * u_int(ring, prev));
    ZxPoint2f b = set_point(coords, 2 * u_int(ring, i));
    ZxPoint2f c = set_point(coords, 2 * u_int(ring, next));
    int blocked = 0;
    for (int j = (next + 1) % n; j != prev; j = (j + 1) % n) {
      if (u_int(kinds, j) > 0) {
        continue;
      }
      ZxPoint2f p = set_point(coords, 2 * u_int(ring, j));
      if (ear_sign(c, a, p) >= 0 && ear_sign(a, b, p) >= 0 && ear_sign(b, c, p) >= 0) {
        blocked = 1;
        break;
      }
    }
    if (!blocked) {
      return i;
    }
  }
  /* The upstream degenerate polygon rule clips the first non-concave tip. */
  return first < 0 ? 0 : first;
}

static zx_value ear_compute(zx_value self, zx_value args) {
  int start, count;
  zx_value coords = set_slice(args, &start, &count);
  if (start < 0 || count < 0 || count > (int)zxv_length(coords) - start) {
    ix3_error("ArrayIndexOutOfBoundsException", "point slice");
  }
  int n = count / 2;
  zx_value triangles = u_get(self, "__triangles"), ring = zxv_array(),
           kinds = zxv_array();
  zxv_method0(triangles, "clear");
  if (n < 3) {
    return triangles;
  }
  ZxPolygonMoments moments = {0};
  for (int i = 0; i < n; i++) {
    zx_polygon_edge(&moments, set_point(coords, start + 2 * ((i + n - 1) % n)),
                    set_point(coords, start + 2 * i));
  }
  for (int i = 0; i < n; i++) {
    u_push(ring, zxv_number(start / 2 + (moments.twice_area < 0 ? i : n - 1 - i)));
  }
  for (int i = 0; i < n; i++) {
    u_push(kinds, zxv_number(ear_kind(coords, ring, n, i)));
  }
  while (n > 3) {
    int i = ear_select(coords, ring, kinds, n);
    zxv_method1(triangles, "add", u_at(ring, (i + n - 1) % n));
    zxv_method1(triangles, "add", u_at(ring, i));
    zxv_method1(triangles, "add", u_at(ring, (i + 1) % n));
    zxv_method2(ring, "splice", zxv_number(i), zxv_number(1));
    zxv_method2(kinds, "splice", zxv_number(i), zxv_number(1));
    n--;
    for (int k = 0; k < 2; k++) {
      int adjacent = (i + n - 1 + k) % n;
      zxv_set(kinds, zxv_number(adjacent),
              zxv_number(ear_kind(coords, ring, n, adjacent)));
    }
  }
  for (int i = 0; i < 3; i++) {
    zxv_method1(triangles, "add", u_at(ring, i));
  }
  return triangles;
}

static zx_value ear_new(zx_value context, zx_value args) {
  zx_value self =
      zxv_record("__triangles", zxv_call0(zxv_import("./arrays.c", "ShortArray")));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "computeTriangles", ear_compute);
    gdx_identify(methods, EAR_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
