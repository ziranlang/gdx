#ifndef GDX_POLYGON_H
#define GDX_POLYGON_H
#include "../math/ziran_polygon.h"
#include "angles.h"

static void poly_error(const char *type, const char *message) {
  zxv_throw(zxv_record("name", zxv_string(type), "message", zxv_string(message)));
}

static void poly_range(zx_value v, int offset, int count) {
  int n = zxv_length(v);
  if (offset < 0 || count < 0 || offset > n || count > n - offset) {
    poly_error("ArrayIndexOutOfBoundsException", "Invalid vertex range");
  }
}

static ZxPoint2f poly_point(zx_value v, int i) {
  return (ZxPoint2f){(float)u_at_number(v, i), (float)u_at_number(v, i + 1)};
}

static void poly_write(zx_value v, int i, ZxPoint2f p) {
  zxv_set(v, zxv_number(i), zxv_number(p.x));
  zxv_set(v, zxv_number(i + 1), zxv_number(p.y));
}

static ZxPoint2f poly_vector(zx_value point) {
  return (ZxPoint2f){(float)u_num(point, "x"), (float)u_num(point, "y")};
}

static zx_value poly_output(zx_value out, ZxPoint2f p) {
  u_number(out, "x", p.x);
  u_number(out, "y", p.y);
  return out;
}

static ZxPolygonMoments poly_moments(zx_value v, int start, int count) {
  poly_range(v, start, count);
  if (count < 2) {
    poly_error("ArrayIndexOutOfBoundsException", "Missing closing vertex");
  }
  ZxPolygonMoments m = {0};
  ZxPoint2f last = poly_point(v, start + count - 2);
  for (int i = start; i <= start + count - 2; i += 2) {
    ZxPoint2f next = poly_point(v, i);
    zx_polygon_edge(&m, last, next);
    last = next;
  }
  return m;
}

static void poly_reset(zx_value state) {
  u_number(state, "x", 0);
  u_number(state, "y", 0);
  u_number(state, "ox", 0);
  u_number(state, "oy", 0);
  u_number(state, "sx", 1);
  u_number(state, "sy", 1);
  u_number(state, "angle", 0);
  u_number(state, "dirty", 1);
}

static void poly_vertices(zx_value state, zx_value v, int line) {
  if (u_is_null(v)) {
    poly_error("NullPointerException", "vertices");
  }
  if (zxv_length(v) < (line ? 4 : 6)) {
    poly_error("IllegalArgumentException",
               line ? "polylines must contain at least 2 points."
                    : "polygons must contain at least 3 points.");
  }
  u_set(state, "local", v);
  u_number(state, "dirty", 1);
}

static zx_value poly_world(zx_value state, int line) {
  zx_value world = u_get(state, "world");
  if (!u_num(state, "dirty")) {
    return world;
  }
  u_number(state, "dirty", 0);
  zx_value v = u_get(state, "local");
  int n = zxv_length(v);
  /* Only Polyline retains a larger world buffer after setVertices. */
  if (u_is_undefined(world) || zxv_length(world) < n ||
      (!line && zxv_length(world) != n)) {
    world = zxv_array();
    gdx_extend(world, n, zxv_number(0));
    u_set(state, "world", world);
  }
  ZxPoint2f pivot = {u_num(state, "ox"), u_num(state, "oy")};
  ZxPoint2f scale = {u_num(state, "sx"), u_num(state, "sy")};
  ZxPoint2f offset = {u_num(state, "x"), u_num(state, "y")};
  float rotation = u_num(state, "angle");
  float c = gdx_sin(rotation, 1, 1), s = gdx_sin(rotation, 1, 0);
  for (int i = 0; i < n; i += 2) {
    if (i + 1 >= n) {
      poly_error("ArrayIndexOutOfBoundsException", "Missing vertex coordinate");
    }
    poly_write(world, i,
               zx_point2f_transform(poly_point(v, i), pivot, scale, offset, c, s));
  }
  return world;
}

static zx_value poly_bounds(zx_value state, zx_value v) {
  int n = zxv_length(v);
  poly_range(v, 0, 2);
  ZxPoint2f lo = poly_point(v, 0), hi = lo;
  for (int i = 2; i < n; i += 2) {
    ZxPoint2f p = poly_point(v, i);
    if (p.x < lo.x) {
      lo.x = p.x;
    }
    if (p.y < lo.y) {
      lo.y = p.y;
    }
    if (p.x > hi.x) {
      hi.x = p.x;
    }
    if (p.y > hi.y) {
      hi.y = p.y;
    }
  }
  zx_value rect = u_get(state, "bounds");
  if (u_is_undefined(rect)) {
    rect = new_rectangle(zxv_undefined(), zxv_array());
    u_set(state, "bounds", rect);
  }
  u_number(rect, "width", hi.x - lo.x);
  u_number(rect, "height", hi.y - lo.y);
  return poly_output(rect, lo);
}

static zx_value poly_length(zx_value state, int scaled) {
  const char *key = scaled ? "scaledLength" : "length";
  zx_value value = u_get(state, key);
  if (!u_is_undefined(value)) {
    return value;
  }
  zx_value v = u_get(state, "local");
  float sx = scaled ? u_num(state, "sx") : 1, sy = scaled ? u_num(state, "sy") : 1;
  float length = 0;
  for (int i = 2, n = zxv_length(v); i < n; i += 2) {
    if (i + 1 >= n) {
      poly_error("ArrayIndexOutOfBoundsException", "Missing vertex coordinate");
    }
    ZxPoint2f a = poly_point(v, i - 2), b = poly_point(v, i);
    a.x *= sx;
    a.y *= sy;
    b.x *= sx;
    b.y *= sy;
    length += (float)sqrt(zx_point2f_distance2(a, b));
  }
  u_number(state, key, length);
  return zxv_number(length);
}

enum {
  P_LOCAL,
  P_WORLD,
  P_BOUNDS,
  P_CONTAINS,
  P_DIRTY,
  P_VERTICES,
  P_ORIGIN,
  P_POSITION,
  P_TRANSLATE,
  P_ROTATION,
  P_ROTATE,
  P_SET_SCALE,
  P_SCALE,
  P_X,
  P_Y,
  P_OX,
  P_OY,
  P_SX,
  P_SY,
  P_ANGLE,
  P_AREA,
  P_COUNT,
  P_SET_VERTEX,
  P_GET_VERTEX,
  P_CENTROID,
  P_RESET,
  P_LENGTH,
  P_SCALED,
  P_CALC,
  P_CALC_SCALED
};

static zx_value poly_method(zx_value binding, zx_value args) {
  zx_value state = u_at(binding, 0), v = u_get(state, "local"), first = u_at(args, 0);
  int op = u_int(binding, 1), line = u_int(binding, 2);
  if (op >= P_X && op <= P_ANGLE) {
    static const char *const fields[] = {"x", "y", "ox", "oy", "sx", "sy", "angle"};
    return u_get(state, fields[op - P_X]);
  }
  switch (op) {
  case P_LOCAL:
    return v;
  case P_WORLD:
    return poly_world(state, line);
  case P_BOUNDS:
    return poly_bounds(state, poly_world(state, line));
  case P_CONTAINS: {
    /* An open line has no interior in libGDX, including on its segments. */
    if (line) {
      return zxv_boolean(0);
    }
    ZxPoint2f p = u_is_object(first) ? poly_vector(first) : poly_point(args, 0);
    zx_value points = poly_world(state, 0);
    int inside = 0, n = zxv_length(points);
    for (int i = 0; i < n; i += 2) {
      inside ^= zx_horizontal_crossing(poly_point(points, i),
                                       poly_point(points, (i + 2) % n), p);
    }
    return zxv_boolean(inside);
  }
  case P_VERTICES:
    poly_vertices(state, first, line);
    break;
  case P_DIRTY:
    break;
  case P_RESET:
    poly_reset(state);
    break;
  case P_LENGTH:
  case P_SCALED:
    return poly_length(state, op == P_SCALED);
  case P_CALC:
  case P_CALC_SCALED:
    u_set(state, op == P_CALC ? "length" : "scaledLength", zxv_undefined());
    return zxv_undefined();
  case P_COUNT:
    return zxv_number(zxv_length(v) / 2);
  case P_GET_VERTEX:
  case P_SET_VERTEX: {
    int index = u_int(args, 0), count = zxv_length(v) / 2;
    if (index < 0 || index > count || (index == count && op == P_SET_VERTEX)) {
      gdx_raise("IllegalArgumentException", "the vertex # doesn't exist", index, 0, 0);
    }
    if (op == P_GET_VERTEX) {
      zx_value points = poly_world(state, 0);
      poly_range(points, index * 2, 2);
      return poly_output(u_at(args, 1), poly_point(points, index * 2));
    }
    poly_write(v, index * 2, poly_point(args, 1));
    break;
  }
  case P_AREA:
  case P_CENTROID: {
    zx_value points = poly_world(state, 0);
    int n = zxv_length(points);
    if (op == P_CENTROID && n < 6) {
      poly_error("IllegalArgumentException",
                 "A polygon must have 3 or more coordinate pairs.");
    }
    ZxPolygonMoments m = poly_moments(points, 0, n);
    if (op == P_AREA) {
      return zxv_number(fabs(m.twice_area * 0.5f));
    }
    return poly_output(first, zx_polygon_centroid(m));
  }
  case P_ROTATE:
  case P_ROTATION: {
    float angle = u_at_number(args, 0);
    if (op == P_ROTATE) {
      angle += (float)u_num(state, "angle");
    }
    u_number(state, "angle", angle);
    break;
  }
  case P_SCALE:
  case P_SET_SCALE: {
    float x = u_at_number(args, 0), y;
    if (op == P_SCALE) {
      y = x + (float)u_num(state, "sy");
      x += (float)u_num(state, "sx");
    } else {
      y = u_at_number(args, 1);
    }
    u_number(state, "sx", x);
    u_number(state, "sy", y);
    u_set(state, "scaledLength", zxv_undefined());
    break;
  }
  case P_ORIGIN:
  case P_POSITION:
  case P_TRANSLATE: {
    ZxPoint2f p = poly_point(args, 0);
    if (op == P_TRANSLATE) {
      p.x += (float)u_num(state, "x");
      p.y += (float)u_num(state, "y");
    }
    u_number(state, op == P_ORIGIN ? "ox" : "x", p.x);
    u_number(state, op == P_ORIGIN ? "oy" : "y", p.y);
    break;
  }
  }
  u_number(state, "dirty", 1);
  return zxv_undefined();
}

static zx_value poly_new(zx_value context, zx_value args) {
  static const char *const names[] = {"getVertices",
                                      "getTransformedVertices",
                                      "getBoundingRectangle",
                                      "contains",
                                      "dirty",
                                      "setVertices",
                                      "setOrigin",
                                      "setPosition",
                                      "translate",
                                      "setRotation",
                                      "rotate",
                                      "setScale",
                                      "scale",
                                      "getX",
                                      "getY",
                                      "getOriginX",
                                      "getOriginY",
                                      "getScaleX",
                                      "getScaleY",
                                      "getRotation",
                                      "area",
                                      "getVertexCount",
                                      "setVertex",
                                      "getVertex",
                                      "getCentroid",
                                      "resetTransformations",
                                      "getLength",
                                      "getScaledLength",
                                      "calculateLength",
                                      "calculateScaledLength"};
  int line = zxv_truth(context);
  zx_value self = zxv_object(), state = zxv_object();
  poly_reset(state);
  if (u_is_undefined(u_at(args, 0))) {
    u_set(state, "local", zxv_array());
  } else {
    poly_vertices(state, u_at(args, 0), line);
  }
  for (int i = 0; i <= P_CALC_SCALED; ++i) {
    if (i < P_AREA || (line ? i >= P_LENGTH : i < P_LENGTH)) {
      u_set(self, names[i], u_bind(poly_method, state, i, line));
    }
  }
  return gdx_identify(self, line ? "com.badlogic.gdx.math.Polyline"
                                 : "com.badlogic.gdx.math.Polygon");
}
#endif
