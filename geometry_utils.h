#ifndef GDX_GEOMETRY_UTILS_H
#define GDX_GEOMETRY_UTILS_H
#include "polygon.h"

enum {
  GU_AREA,
  GU_CENTROID,
  GU_CW,
  GU_CCW,
  GU_SET_CW,
  GU_SET_CCW,
  GU_REVERSE,
  GU_TO,
  GU_FROM,
  GU_INSIDE,
  GU_ROOT,
  GU_COLINEAR,
  GU_TRI_AREA,
  GU_TRI_CENTER,
  GU_TRI_RADIUS,
  GU_QUALITY,
  GU_TRI_CENTROID,
  GU_QUAD
};

static zx_value geometry_vertices(int op, zx_value args) {
  zx_value v = u_at(args, 0);
  int offset = 0, count = zxv_length(v);
  if (!u_is_undefined(u_at(args, 1))) {
    offset = u_int(args, 1);
    count = u_int(args, 2);
  }
  if (op == GU_CENTROID && count < 6) {
    poly_error("IllegalArgumentException",
               "A polygon must have 3 or more coordinate pairs.");
  }
  if (op == GU_AREA || op == GU_CENTROID) {
    ZxPolygonMoments m = poly_moments(v, offset, count);
    if (op == GU_AREA) {
      return zxv_number(fabs(m.twice_area * 0.5f));
    }
    return poly_output(u_at(args, 3), zx_polygon_centroid(m));
  }
  if (op != GU_REVERSE) {
    int clockwise = count >= 6 && poly_moments(v, offset, count).twice_area < 0;
    if (op == GU_CW || op == GU_CCW) {
      return zxv_boolean(op == GU_CW ? clockwise : !clockwise);
    }
    if ((op == GU_SET_CW) == clockwise) {
      return zxv_undefined();
    }
  }
  /* In 1.14.2 the reverse index subtracts the absolute loop index, even
   * when the range has a nonzero offset. This is observable in the prefix. */
  poly_range(v, offset, count);
  for (int i = offset; i < offset + count / 2; i += 2) {
    int other = (offset + count - 2) - i;
    poly_range(v, other, 2);
    ZxPoint2f a = poly_point(v, i), b = poly_point(v, other);
    poly_write(v, i, b);
    poly_write(v, other, a);
  }
  return zxv_undefined();
}

static zx_value geometry_weights(int op, zx_value args) {
  ZxPoint2f w = poly_vector(u_at(args, 0));
  if (op == GU_INSIDE) {
    return zxv_boolean(w.x >= 0 && w.y >= 0 && w.x + w.y <= 1);
  }
  if (op == GU_FROM && u_is_undefined(u_at(args, 4))) {
    return zxv_number(zx_barycentric_value(w, u_at_number(args, 1),
                                           u_at_number(args, 2), u_at_number(args, 3)));
  }
  ZxPoint2f a = poly_vector(u_at(args, 1)), b = poly_vector(u_at(args, 2)),
            c = poly_vector(u_at(args, 3));
  ZxPoint2f result;
  if (op == GU_TO) {
    result = zx_barycentric2f(w, a, b, c);
  } else {
    result.x = zx_barycentric_value(w, a.x, b.x, c.x);
    result.y = zx_barycentric_value(w, a.y, b.y, c.y);
  }
  return poly_output(u_at(args, 4), result);
}

static zx_value geometry_util(zx_value context, zx_value args) {
  int op = zxv_as_number(context);
  if (op <= GU_REVERSE) {
    return geometry_vertices(op, args);
  }
  if (op <= GU_INSIDE) {
    return geometry_weights(op, args);
  }
  if (op == GU_ROOT) {
    return zxv_number(zx_lowest_positive_root(
        u_at_number(args, 0), u_at_number(args, 1), u_at_number(args, 2)));
  }
  ZxPoint2f a = poly_point(args, 0), b = poly_point(args, 2), c = poly_point(args, 4);
  const float tolerance = 1e-6f;
  if (op == GU_COLINEAR) {
    return zxv_boolean(fabs(zx_triangle_turn(a, b, c)) < tolerance);
  }
  if (op == GU_TRI_AREA) {
    return zxv_number(zx_triangle_area(a, b, c));
  }
  if (op == GU_TRI_CENTER) {
    ZxPoint2f center;
    if (!zx_triangle_center(a, b, c, tolerance, &center)) {
      poly_error("IllegalArgumentException", "Triangle points must not be colinear.");
    }
    return poly_output(u_at(args, 6), center);
  }
  if (op == GU_TRI_RADIUS || op == GU_QUALITY) {
    float radius = zx_triangle_radius(a, b, c, tolerance);
    if (op == GU_TRI_RADIUS) {
      return zxv_number(radius);
    }
    float shortest =
        u_min(zx_point2f_distance2(a, b),
              u_min(zx_point2f_distance2(b, c), zx_point2f_distance2(c, a)));
    return zxv_number((float)sqrt(shortest) / radius);
  }
  ZxPoint2f center = zx_triangle_centroid(a, b, c);
  if (op == GU_TRI_CENTROID) {
    return poly_output(u_at(args, 6), center);
  }
  ZxPoint2f d = poly_point(args, 6), second = zx_triangle_centroid(a, c, d);
  float first_area = zx_triangle_area(a, b, c), second_area = zx_triangle_area(a, c, d);
  float sum = first_area + second_area;
  if (sum != 0) {
    center.x = (center.x * first_area + second.x * second_area) / sum;
    center.y = (center.y * first_area + second.y * second_area) / sum;
  }
  return poly_output(u_at(args, 8), center);
}

static zx_value geometry_utilities(void) {
  static const char *const names[] = {"polygonArea",          "polygonCentroid",
                                      "isClockwise",          "isCCW",
                                      "ensureClockwise",      "ensureCCW",
                                      "reverseVertices",      "toBarycoord",
                                      "fromBarycoord",        "barycoordInsideTriangle",
                                      "lowestPositiveRoot",   "colinear",
                                      "triangleArea",         "triangleCircumcenter",
                                      "triangleCircumradius", "triangleQuality",
                                      "triangleCentroid",     "quadrilateralCentroid"};
  zx_value methods = zxv_object();
  for (int i = 0; i <= GU_QUAD; i++) {
    u_set(methods, names[i], zxv_bind(geometry_util, zxv_number(i)));
  }
  return methods;
}
#endif
