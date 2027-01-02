#ifndef GDX_INTERSECTOR_H
#define GDX_INTERSECTOR_H
#include "../math/ziran_polygon.h"
#include "intersector3.h"

enum {
  IX_SIDE,
  IX_TRIANGLE,
  IX_POLYGON,
  IX_LINE_DISTANCE,
  IX_DISTANCE,
  IX_NEAREST,
  IX_CIRCLE,
  IX_LINES,
  IX_SEGMENTS,
  IX_RAYS,
  IX_SEG_RECT,
  IX_LINE_POLY,
  IX_SEG_POLY,
  IX_RECT,
  IX_OVERLAP
};

static ZxPoint2f ix_vec(zx_value v) {
  return (ZxPoint2f){u_num(v, "x"), u_num(v, "y")};
}

static ZxPoint2f ix_pair(zx_value args, int start) {
  return (ZxPoint2f){u_at_number(args, start), u_at_number(args, start + 1)};
}

static ZxPoint2f ix_point(zx_value args, int step, int i) {
  return step == 1 ? ix_vec(u_at(args, i)) : ix_pair(args, i * 2);
}

static zx_value ix_store(zx_value out, ZxPoint2f p) {
  return zxv_method2(out, "set", zxv_number(p.x), zxv_number(p.y));
}

/* Polygon.contains uses a different horizontal edge convention. Here a
 * scanline counts crossings to the left and includes the upper endpoint. */
static int ix_inside(zx_value args) {
  zx_value data = u_at(args, 0);
  int flat = zxv_is_array(data);
  int start = flat ? u_int(args, 1) : 0,
      n = flat ? u_int(args, 2) / 2 : (int)u_num(data, "size");
  ZxPoint2f p = flat ? ix_pair(args, 3) : ix_vec(u_at(args, 1));
  if (flat && (start < 0 || start >= (int)zxv_length(data) - 1 ||
               n > (zxv_length(data) - start) / 2)) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  if (flat && n <= 0) {
    return 0;
  }
  ZxPoint2f last =
      flat ? ix_pair(data, start + 2 * (n - 1)) : ix_vec(zxv_method0(data, "peek"));
  int inside = 0;
  for (int i = 0; i < n; i++) {
    ZxPoint2f v = flat ? ix_pair(data, start + 2 * i)
                       : ix_vec(zxv_method1(data, "get", zxv_number(i)));
    if ((v.y < p.y) != (last.y < p.y) &&
        v.x + (p.y - v.y) / (last.y - v.y) * (last.x - v.x) < p.x) {
      inside = !inside;
    }
    last = v;
  }
  return inside;
}

/* Lines have no parameter bounds. For intersectLinePolygon only the
 * first parameter is bounded. Segments require both to be in [0,1]. */
static int ix_crossing(ZxPoint2f a, ZxPoint2f b, ZxPoint2f c, ZxPoint2f d, int bounded,
                       zx_value out) {
  ZxPoint2f hit;
  if (!zx_line_crossing(a, b, c, d, bounded, &hit)) {
    return 0;
  }
  if (!u_is_null(out)) {
    ix_store(out, hit);
  }
  return 1;
}

static int ix_segment_rect(ZxPoint2f a, ZxPoint2f b, zx_value r) {
  ZxPoint2f lower = ix_vec(r), upper = {lower.x + (float)u_num(r, "width"),
                                        lower.y + (float)u_num(r, "height")};
  ZxPoint2f left = {lower.x, upper.y}, right = {upper.x, lower.y};
  return ix_crossing(a, b, lower, left, 2, zxv_null()) ||
         ix_crossing(a, b, lower, right, 2, zxv_null()) ||
         ix_crossing(a, b, right, upper, 2, zxv_null()) ||
         ix_crossing(a, b, left, upper, 2, zxv_null()) ||
         zxv_truth(zxv_method2(r, "contains", zxv_number(a.x), zxv_number(a.y)));
}

static int ix_polygon_edges(ZxPoint2f a, ZxPoint2f b, zx_value polygon, int bounded) {
  zx_value points = zxv_method0(polygon, "getTransformedVertices");
  int n = zxv_length(points);
  if (n < 2 || n % 2) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  ZxPoint2f last = ix_pair(points, n - 2);
  for (int i = 0; i < n; i += 2) {
    ZxPoint2f v = ix_pair(points, i);
    if (ix_crossing(a, b, last, v, bounded, zxv_null())) {
      return 1;
    }
    last = v;
  }
  return 0;
}

static zx_value ix_shapes(zx_value args, int op) {
  zx_value a = u_at(args, 0), b = u_at(args, 1), out = u_at(args, 2);
  if (op == IX_OVERLAP && !u_is_undefined(u_get(a, "radius")) &&
      !u_is_undefined(u_get(b, "width"))) {
    ZxPoint2f p = ix_vec(a), low = ix_vec(b);
    float x = low.x + (float)u_num(b, "width"), y = low.y + (float)u_num(b, "height"),
          r = u_num(a, "radius");
    ZxPoint2f nearest = {p.x < low.x ? low.x
                         : p.x > x   ? x
                                     : p.x,
                         p.y < low.y ? low.y
                         : p.y > y   ? y
                                     : p.y};
    return zxv_boolean(zx_point2f_distance2(p, nearest) < r * r);
  }
  zx_value overlap = zxv_method1(a, "overlaps", b);
  if (op == IX_RECT && zxv_truth(overlap)) {
    static const char *const axes[] = {"x", "y"}, *const spans[] = {"width", "height"};
    for (int i = 0; i < 2; i++) {
      float low = fmaxf(u_num(a, axes[i]), u_num(b, axes[i]));
      u_number(out, axes[i], low);
      float end1 = (float)u_num(a, axes[i]) + (float)u_num(a, spans[i]);
      float end2 = (float)u_num(b, axes[i]) + (float)u_num(b, spans[i]);
      u_number(out, spans[i], fminf(end1, end2) - low);
    }
  }
  return overlap;
}

#include "intersector_polygons.h"
#include "intersector_split.h"

static zx_value ix_method(zx_value binding, zx_value args) {
  int op = zxv_as_number(binding);
  if (op == IX_TRIANGLE && u_is_object(u_at(args, 0)) &&
      !u_is_undefined(u_get(u_at(args, 0), "z"))) {
    return zxv_boolean(ix3_inside(v3_coords(u_at(args, 0)), v3_coords(u_at(args, 1)),
                                  v3_coords(u_at(args, 2)), v3_coords(u_at(args, 3))));
  }
  if (op == IX_POLYGON) {
    return zxv_boolean(ix_inside(args));
  }
  if (op == IX_RECT || op == IX_OVERLAP) {
    return ix_shapes(args, op);
  }
  int step = u_is_object(u_at(args, 0)) ? 1 : 2;
  ZxPoint2f a = ix_point(args, step, 0), b = ix_point(args, step, 1);
  if (op == IX_SEG_RECT) {
    return zxv_boolean(ix_segment_rect(a, b, u_at(args, 2 * step)));
  }
  if (op == IX_LINE_POLY || op == IX_SEG_POLY) {
    return zxv_boolean(
        ix_polygon_edges(a, b, u_at(args, 2), op == IX_LINE_POLY ? 1 : 2));
  }
  ZxPoint2f c = ix_point(args, step, 2);
  if (op == IX_CIRCLE && !u_is_undefined(u_get(u_at(args, 2), "radius"))) {
    return ix_circle_translation(args, a, b, c);
  }
  if (op == IX_SIDE) {
    float turn = zx_line_side(a, b, c);
    return zxv_number((turn > 0) - (turn < 0));
  }
  if (op == IX_LINE_DISTANCE) {
    float len = sqrtf(zx_point2f_distance2(a, b));
    return zxv_number(len == 0 ? NAN : fabsf(zx_line_side(a, b, c)) / len);
  }
  if (op == IX_DISTANCE || op == IX_NEAREST || op == IX_CIRCLE) {
    ZxPoint2f near = zx_segment_projection(a, b, c, op == IX_CIRCLE);
    if (op == IX_NEAREST) {
      return ix_store(u_at(args, 3 * step), near);
    }
    float d2 = zx_point2f_distance2(near, c);
    return op == IX_CIRCLE ? zxv_boolean(d2 <= (float)u_at_number(args, 3))
                           : zxv_number(sqrtf(d2));
  }
  ZxPoint2f d = ix_point(args, step, 3);
  if (op == IX_TRIANGLE) {
    int side = zx_line_side(b, c, a) > 0;
    return zxv_boolean(side != (zx_line_side(b, d, a) > 0) &&
                       side == (zx_line_side(c, d, a) > 0));
  }
  if (op == IX_RAYS) {
    return zxv_number(zx_line_parameter(a, b, c, d));
  }
  return zxv_boolean(
      ix_crossing(a, b, c, d, op == IX_LINES ? 0 : 2, u_at(args, 4 * step)));
}

static zx_value intersector_type(void) {
  zx_value type = zxv_object();
  static const char *const names[] = {"pointLineSide",
                                      "isPointInTriangle",
                                      "isPointInPolygon",
                                      "distanceLinePoint",
                                      "distanceSegmentPoint",
                                      "nearestSegmentPoint",
                                      "intersectSegmentCircle",
                                      "intersectLines",
                                      "intersectSegments",
                                      "intersectRayRay",
                                      "intersectSegmentRectangle",
                                      "intersectLinePolygon",
                                      "intersectSegmentPolygon",
                                      "intersectRectangles",
                                      "overlaps"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(type, names[i], zxv_bind(ix_method, zxv_number(i)));
  }
  u_set(type, "intersectPolygons", zxv_bind(ix_polygons, zxv_boolean(0)));
  u_set(type, "intersectPolygonEdges", zxv_bind(ix_polygons, zxv_boolean(1)));
  u_set(type, "overlapConvexPolygons", zxv_bind(ix_convex, zxv_undefined()));
  u_set(type, "splitTriangle", zxv_bind(ix_split, zxv_undefined()));
  ix3_register(type);
  return type;
}
#endif
