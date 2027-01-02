#ifndef GDX_SHAPE_RENDERER_H
#define GDX_SHAPE_RENDERER_H
#define SHAPE_NAME GLUTILS "ShapeRenderer"

/* A shape batch turns outlines and fills into immediate mode vertices. */
enum { SHAPE_NONE = -1, SHAPE_POINT, SHAPE_LINE, SHAPE_FILL };

enum {
  SH_SET_COLOR,
  SH_UPDATE,
  SH_SET_PROJECTION,
  SH_SET_TRANSFORM,
  SH_IDENTITY,
  SH_TRANSLATE,
  SH_ROTATE,
  SH_SCALE,
  SH_AUTO,
  SH_BEGIN,
  SH_SET,
  SH_END,
  SH_FLUSH,
  SH_TYPE,
  SH_DRAWING,
  SH_DISPOSE,
  SH_POINT,
  SH_LINE,
  SH_CURVE,
  SH_TRIANGLE,
  SH_RECT,
  SH_RECT_LINE,
  SH_BOX,
  SH_CROSS,
  SH_ARC,
  SH_CIRCLE,
  SH_ELLIPSE,
  SH_CONE,
  SH_POLYGON,
  SH_POLYLINE
};

static const char *const shape_types[] = {"Point", "Line", "Filled"};

static int shape_type(zx_value self) {
  return u_num(self, "kind");
}

static void shape_begin(zx_value self, int type) {
  if (shape_type(self) != SHAPE_NONE) {
    shape_error("IllegalStateException",
                zxv_string("Call end() before beginning a new shape batch."));
  }
  u_number(self, "kind", type);
  zx_value both = u_get(self, "combined");
  if (zxv_truth(u_get(self, "dirty"))) {
    zxv_method1(both, "set", u_get(self, "projection"));
    zxv_method1(both, "mul", u_get(self, "transform"));
    u_set(self, "dirty", zxv_boolean(0));
  }
  static const int primitive[] = {0, 1, 4};
  imm_begin(u_get(self, "renderer"), both, zxv_number(primitive[type]));
}

static void shape_end(zx_value self) {
  imm_flush(u_get(self, "renderer"));
  u_number(self, "kind", SHAPE_NONE);
}

static void shape_restart(zx_value self, int type) {
  shape_end(self);
  shape_begin(self, type);
}

/* Changes type or matrix, or makes room, before "added" vertices. */
static void shape_check(zx_value self, int preferred, int other, int added) {
  int type = shape_type(self);
  zx_value renderer = u_get(self, "renderer");
  if (type == SHAPE_NONE) {
    shape_error("IllegalStateException", zxv_string("begin must be called first."));
  }
  if (type != preferred && type != other) {
    if (!zxv_truth(u_get(self, "auto"))) {
      zx_value text = zxv_concat(zxv_string("Must call begin(ShapeType."),
                                 zxv_string(shape_types[preferred]));
      if (other != SHAPE_NONE) {
        text = zxv_concat(zxv_concat(text, zxv_string(") or begin(ShapeType.")),
                          zxv_string(shape_types[other]));
      }
      shape_error("IllegalStateException", zxv_concat(text, zxv_string(").")));
    }
    shape_restart(self, preferred);
  } else if (zxv_truth(u_get(self, "dirty")) ||
             u_num(renderer, "limit") - u_num(renderer, "count") < added) {
    shape_restart(self, type);
  }
}

typedef struct {
  float x, y, z;
  double bits;
} ShapeCorner;

static void shape_put(zx_value renderer, float x, float y, float z, double bits) {
  imm_color(renderer, bits);
  imm_vertex(renderer, x, y, z);
}

static void shape_corners(zx_value self, const ShapeCorner *at, const int *order,
                          int count) {
  zx_value renderer = u_get(self, "renderer");
  for (int i = 0; i < count; i++) {
    const ShapeCorner *p = &at[order[i]];
    shape_put(renderer, p->x, p->y, p->z, p->bits);
  }
}

static double shape_bits(zx_value color) {
  return zxv_as_number(zxv_method0(color, "toFloatBits"));
}

static int shape_segments(float value) {
  int count = value;
  return count < 1 ? 1 : count;
}

static void shape_need_segments(int segments) {
  if (segments <= 0) {
    shape_error("IllegalArgumentException", zxv_string("segments must be > 0."));
  }
}

static void shape_quad(zx_value self, const ShapeCorner *at) {
  static const int line[] = {0, 1, 1, 2, 2, 3, 3, 0}, fill[] = {0, 1, 2, 2, 3, 0};
  int lines = shape_type(self) == SHAPE_LINE;
  shape_corners(self, at, lines ? line : fill, lines ? 8 : 6);
}

static void shape_rect_line(zx_value self, float x1, float y1, float x2, float y2,
                            float width, double first, double second) {
  static const int line[] = {0, 1, 2, 3, 2, 0, 3, 1}, fill[] = {0, 1, 2, 3, 2, 1};
  shape_check(self, SHAPE_LINE, SHAPE_FILL, 8);
  float tx = y2 - y1, ty = x1 - x2, length = (float)sqrt(tx * tx + ty * ty);
  if (length != 0) {
    tx /= length;
    ty /= length;
  }
  width *= 0.5f;
  tx = tx * width;
  ty = ty * width;
  ShapeCorner at[4] = {{x1 + tx, y1 + ty, 0, first},
                       {x1 - tx, y1 - ty, 0, first},
                       {x2 + tx, y2 + ty, 0, second},
                       {x2 - tx, y2 - ty, 0, second}};
  int lines = shape_type(self) == SHAPE_LINE;
  shape_corners(self, at, lines ? line : fill, lines ? 8 : 6);
}

static void shape_line(zx_value self, const float *p, double first, double second) {
  if (shape_type(self) == SHAPE_FILL) {
    shape_rect_line(self, p[0], p[1], p[3], p[4], 0.75f, first, second);
    return;
  }
  shape_check(self, SHAPE_LINE, SHAPE_NONE, 2);
  zx_value renderer = u_get(self, "renderer");
  shape_put(renderer, p[0], p[1], p[2], first);
  shape_put(renderer, p[3], p[4], p[5], second);
}

static void shape_box(zx_value self, float x, float y, float z, float width,
                      float height, float depth, double bits) {
  /* Corner numbers add one for width, two for height and four for depth. */
  static const int line[] = {0, 1, 1, 5, 5, 4, 4, 0, 0, 2, 2, 3,
                             3, 7, 7, 6, 6, 2, 1, 3, 5, 7, 4, 6};
  static const int fill[] = {0, 1, 3, 0, 3, 2, 5, 4, 7, 7, 4, 6, 4, 0, 2, 4, 2, 6,
                             1, 5, 7, 1, 7, 3, 2, 3, 7, 2, 7, 6, 4, 5, 1, 4, 1, 0};
  int lines = shape_type(self) == SHAPE_LINE;
  shape_check(self, SHAPE_LINE, SHAPE_FILL, lines ? 24 : 36);
  depth = -depth;
  ShapeCorner at[8];
  for (int i = 0; i < 8; i++) {
    at[i].x = i & 1 ? x + width : x;
    at[i].y = i & 2 ? y + height : y;
    at[i].z = i & 4 ? z + depth : z;
    at[i].bits = bits;
  }
  shape_corners(self, at, lines ? line : fill, lines ? 24 : 36);
}

/* Circles and arcs turn a radius vector by a fixed angle per segment. An arc
 * starts and ends at its centre, a circle at its first point. */
static void shape_round(zx_value self, float x, float y, float radius, float theta,
                        float cx, float cy, int segments, int arc, double bits) {
  float cosine = gdx_sin(theta, 0, 1), sine = gdx_sin(theta, 0, 0);
  int lines = shape_type(self) == SHAPE_LINE;
  shape_check(self, SHAPE_LINE, SHAPE_FILL,
              segments * (lines ? 2 : 3) + (lines ? 2 : 3));
  zx_value renderer = u_get(self, "renderer");
  if (lines && arc) {
    shape_put(renderer, x, y, 0, bits);
    shape_put(renderer, x + cx, y + cy, 0, bits);
  }
  int turns = !lines && !arc ? segments - 1 : segments;
  for (int i = 0; i < turns; i++) {
    if (!lines) {
      shape_put(renderer, x, y, 0, bits);
    }
    shape_put(renderer, x + cx, y + cy, 0, bits);
    float old = cx;
    cx = cosine * cx - sine * cy;
    cy = sine * old + cosine * cy;
    shape_put(renderer, x + cx, y + cy, 0, bits);
  }
  if (!lines) {
    shape_put(renderer, x, y, 0, bits);
  }
  shape_put(renderer, x + cx, y + cy, 0, bits);
  shape_put(renderer, x + (arc ? 0 : radius), y + 0.0f, 0, bits);
}

static void shape_ellipse(zx_value self, const float *p, float rotation, int turned,
                          int segments, double bits) {
  shape_need_segments(segments);
  shape_check(self, SHAPE_LINE, SHAPE_FILL, segments * 3);
  zx_value renderer = u_get(self, "renderer");
  float angle = 2 * GDX_PI / segments, width = p[2], height = p[3],
        cx = p[0] + width / 2, cy = p[1] + height / 2, sine = 0, cosine = 1,
        x = width * 0.5f, y = 0;
  if (turned) {
    rotation = GDX_PI * rotation / 180.0f;
    sine = gdx_sin(rotation, 0, 0);
    cosine = gdx_sin(rotation, 0, 1);
  }
  for (int i = 0; i < segments; i++) {
    for (int end = 0; end < 2; end++) {
      if (end || !turned) {
        x = width * 0.5f * gdx_sin((i + end) * angle, 0, 1);
        y = height * 0.5f * gdx_sin((i + end) * angle, 0, 0);
      }
      if (end && shape_type(self) == SHAPE_FILL) {
        shape_put(renderer, cx, cy, 0, bits);
      }
      if (turned) {
        shape_put(renderer, cx + cosine * x - sine * y, cy + sine * x + cosine * y, 0,
                  bits);
      } else {
        shape_put(renderer, cx + x, cy + y, 0, bits);
      }
    }
  }
}

static void shape_cone(zx_value self, const float *p, int segments, double bits) {
  shape_need_segments(segments);
  shape_check(self, SHAPE_LINE, SHAPE_FILL, segments * 4 + 2);
  zx_value renderer = u_get(self, "renderer");
  float angle = 2 * GDX_PI / segments, cosine = gdx_sin(angle, 0, 1),
        sine = gdx_sin(angle, 0, 0), x = p[0], y = p[1], z = p[2], cx = p[3], cy = 0,
        top = z + p[4], ox, oy;
  int lines = shape_type(self) == SHAPE_LINE;
  for (int i = 0; i < (lines ? segments : segments - 1); i++) {
    if (lines) {
      shape_put(renderer, x + cx, y + cy, z, bits);
      shape_put(renderer, x, y, top, bits);
    } else {
      shape_put(renderer, x, y, z, bits);
    }
    shape_put(renderer, x + cx, y + cy, z, bits);
    ox = cx;
    oy = cy;
    cx = cosine * cx - sine * cy;
    cy = sine * ox + cosine * cy;
    shape_put(renderer, x + cx, y + cy, z, bits);
    if (!lines) {
      shape_put(renderer, x + ox, y + oy, z, bits);
      shape_put(renderer, x + cx, y + cy, z, bits);
      shape_put(renderer, x, y, top, bits);
    }
  }
  if (!lines) {
    shape_put(renderer, x, y, z, bits);
  }
  shape_put(renderer, x + cx, y + cy, z, bits);
  shape_put(renderer, x + p[3], y + 0.0f, z, bits);
  if (!lines) {
    shape_put(renderer, x + cx, y + cy, z, bits);
    shape_put(renderer, x + p[3], y + 0.0f, z, bits);
    shape_put(renderer, x, y, top, bits);
  }
}

static void shape_curve(zx_value self, const float *p, int segments, double bits) {
  shape_check(self, SHAPE_LINE, SHAPE_NONE, segments * 2 + 2);
  zx_value renderer = u_get(self, "renderer");
  float step = 1.0f / segments, step2 = step * step, step3 = step * step * step,
        pre1 = 3 * step, pre2 = 3 * step2, pre4 = 6 * step2, pre5 = 6 * step3;
  float at[2], d[2], dd[2], ddd[2];
  for (int i = 0; i < 2; i++) {
    float from = p[i], c1 = p[2 + i], c2 = p[4 + i], to = p[6 + i];
    float bend = from - c1 * 2 + c2, turn = (c1 - c2) * 3 - from + to;
    at[i] = from;
    d[i] = (c1 - from) * pre1 + bend * pre2 + turn * step3;
    dd[i] = bend * pre4 + turn * pre5;
    ddd[i] = turn * pre5;
  }
  while (segments-- > 0) {
    shape_put(renderer, at[0], at[1], 0, bits);
    for (int i = 0; i < 2; i++) {
      at[i] += d[i];
      d[i] += dd[i];
      dd[i] += ddd[i];
    }
    shape_put(renderer, at[0], at[1], 0, bits);
  }
  shape_put(renderer, at[0], at[1], 0, bits);
  shape_put(renderer, p[6], p[7], 0, bits);
}

static void shape_path(zx_value self, zx_value args, int closed, double bits) {
  zx_value points = u_at(args, 0);
  int all = zxv_length(args) < 3 || u_is_undefined(u_at(args, 1)),
      offset = all ? 0 : u_int(args, 1),
      count = all ? zxv_length(points) : u_int(args, 2);
  if (count < (closed ? 6 : 4)) {
    shape_error("IllegalArgumentException",
                zxv_string(closed ? "Polygons must contain at least 3 points."
                                  : "Polylines must contain at least 2 points."));
  }
  if (count % 2) {
    shape_error("IllegalArgumentException",
                zxv_string(closed ? "Polygons must have an even number of vertices."
                                  : "Polylines must have an even number of vertices."));
  }
  shape_check(self, SHAPE_LINE, SHAPE_NONE, count);
  zx_value renderer = u_get(self, "renderer");
  int end = offset + count - (closed ? 0 : 2);
  for (int i = offset; i < end; i += 2) {
    /* libGDX closes on the array's first point, whatever the offset. */
    int next = closed && i + 2 >= count ? 0 : i + 2;
    if (i < 0 || (i > next ? i : next) + 1 >= zxv_length(points)) {
      shape_error("ArrayIndexOutOfBoundsException", zxv_string("Shape vertex index"));
    }
    shape_put(renderer, u_at_number(points, i), u_at_number(points, i + 1), 0, bits);
    shape_put(renderer, u_at_number(points, next), u_at_number(points, next + 1), 0,
              bits);
  }
}

static void shape_rect(zx_value self, zx_value args, int n, zx_value color) {
  float p[9];
  int turned = n > 8, colors = turned ? 9 : 4;
  shape_check(self, SHAPE_LINE, SHAPE_FILL, 8);
  for (int i = 0; i < colors; i++) {
    p[i] = u_at_number(args, i);
  }
  ShapeCorner at[4];
  for (int i = 0; i < 4; i++) {
    at[i].z = 0;
    at[i].bits = shape_bits(n > colors ? u_at(args, colors + i) : color);
  }
  if (!turned) {
    for (int i = 0; i < 4; i++) {
      at[i].x = i == 1 || i == 2 ? p[0] + p[2] : p[0];
      at[i].y = i > 1 ? p[1] + p[3] : p[1];
    }
    shape_quad(self, at);
    return;
  }
  float cosine = gdx_sin(p[8], 1, 1), sine = gdx_sin(p[8], 1, 0);
  float fx = -p[2], fy = -p[3], fx2 = p[4] - p[2], fy2 = p[5] - p[3];
  if (p[6] != 1 || p[7] != 1) {
    fx *= p[6];
    fy *= p[7];
    fx2 *= p[6];
    fy2 *= p[7];
  }
  float ox = p[0] + p[2], oy = p[1] + p[3];
  at[0].x = cosine * fx - sine * fy + ox;
  at[0].y = sine * fx + cosine * fy + oy;
  at[1].x = cosine * fx2 - sine * fy + ox;
  at[1].y = sine * fx2 + cosine * fy + oy;
  at[2].x = cosine * fx2 - sine * fy2 + ox;
  at[2].y = sine * fx2 + cosine * fy2 + oy;
  at[3].x = at[0].x + (at[2].x - at[1].x);
  at[3].y = at[2].y - (at[1].y - at[0].y);
  shape_quad(self, at);
}

static void shape_triangle(zx_value self, zx_value args, int n, zx_value color) {
  static const int line[] = {0, 1, 1, 2, 2, 0}, fill[] = {0, 1, 2};
  shape_check(self, SHAPE_LINE, SHAPE_FILL, 6);
  ShapeCorner at[3];
  for (int i = 0; i < 3; i++) {
    at[i].x = u_at_number(args, i * 2);
    at[i].y = u_at_number(args, i * 2 + 1);
    at[i].z = 0;
    at[i].bits = shape_bits(n > 6 ? u_at(args, 6 + i) : color);
  }
  int lines = shape_type(self) == SHAPE_LINE;
  shape_corners(self, at, lines ? line : fill, lines ? 6 : 3);
}

static float shape_axis(zx_value point, const char *axis) {
  zx_value value = u_get(point, axis);
  return u_is_undefined(value) ? 0 : u_value_number(value);
}

static void shape_draw(zx_value self, int op, zx_value args, int n) {
  zx_value color = u_get(self, "color"), first = u_at(args, 0);
  double bits = shape_bits(color);
  float p[8] = {0};
  int points = u_is_object(first);
  if (op == SH_RECT) {
    shape_rect(self, args, n, color);
    return;
  }
  if (op == SH_TRIANGLE) {
    shape_triangle(self, args, n, color);
    return;
  }
  if (op == SH_POLYGON || op == SH_POLYLINE) {
    shape_path(self, args, op == SH_POLYGON, bits);
    return;
  }
  for (int i = 0; !points && i < 8 && i < n && !u_is_object(u_at(args, i)); i++) {
    p[i] = u_at_number(args, i);
  }
  if (op == SH_LINE) {
    float at[6] = {p[0], p[1], p[2], p[3], p[4], p[5]};
    int flat = n < 6 || u_is_object(u_at(args, 4)), colors = flat ? 4 : 6;
    if (points) {
      static const char *const axes[] = {"x", "y", "z"};
      for (int i = 0; i < 6; i++) {
        at[i] = shape_axis(u_at(args, i / 3), axes[i % 3]);
      }
    } else if (flat) {
      float line[6] = {p[0], p[1], 0, p[2], p[3], 0};
      for (int i = 0; i < 6; i++) {
        at[i] = line[i];
      }
    }
    int tinted = !points && n > colors;
    shape_line(self, at, tinted ? shape_bits(u_at(args, colors)) : bits,
               tinted ? shape_bits(u_at(args, colors + 1)) : bits);
  } else if (op == SH_POINT) {
    float half = 0.75f * 0.5f;
    int type = shape_type(self);
    if (type == SHAPE_LINE) {
      float at[6] = {p[0] - half, p[1] - half, p[2], p[0] + half, p[1] + half, p[2]};
      shape_line(self, at, bits, bits);
    } else if (type == SHAPE_FILL) {
      shape_box(self, p[0] - half, p[1] - half, p[2] - half, 0.75f, 0.75f, 0.75f, bits);
    } else {
      shape_check(self, SHAPE_POINT, SHAPE_NONE, 1);
      shape_put(u_get(self, "renderer"), p[0], p[1], p[2], bits);
    }
  } else if (op == SH_CURVE) {
    shape_curve(self, p, u_int(args, 8), bits);
  } else if (op == SH_RECT_LINE) {
    if (points) {
      zx_value second = u_at(args, 1);
      p[4] = u_at_number(args, 2);
      p[0] = shape_axis(first, "x");
      p[1] = shape_axis(first, "y");
      p[2] = shape_axis(second, "x");
      p[3] = shape_axis(second, "y");
    }
    int tinted = !points && n > 5;
    shape_rect_line(self, p[0], p[1], p[2], p[3], p[4],
                    tinted ? shape_bits(u_at(args, 5)) : bits,
                    tinted ? shape_bits(u_at(args, 6)) : bits);
  } else if (op == SH_BOX) {
    shape_box(self, p[0], p[1], p[2], p[3], p[4], p[5], bits);
  } else if (op == SH_CROSS) {
    float x = points ? shape_axis(first, "x") : p[0],
          y = points ? shape_axis(first, "y") : p[1],
          size = points ? u_at_number(args, 1) : p[2];
    float down[6] = {x - size, y - size, 0, x + size, y + size, 0};
    float up[6] = {x - size, y + size, 0, x + size, y - size, 0};
    shape_line(self, down, bits, bits);
    shape_line(self, up, bits, bits);
  } else if (op == SH_ARC) {
    int segments = n > 5 ? u_int(args, 5)
                         : shape_segments(6 * (float)cbrt(p[2]) * (p[4] / 360.0f));
    shape_need_segments(segments);
    float start = p[3] * (GDX_PI / 180);
    shape_round(self, p[0], p[1], p[2], (2 * GDX_PI * (p[4] / 360.0f)) / segments,
                p[2] * gdx_sin(start, 0, 1), p[2] * gdx_sin(start, 0, 0), segments, 1,
                bits);
  } else if (op == SH_CIRCLE) {
    int segments = n > 3 ? u_int(args, 3) : shape_segments(6 * (float)cbrt(p[2]));
    shape_need_segments(segments);
    shape_round(self, p[0], p[1], p[2], 2 * GDX_PI / segments, p[2], 0, segments, 0,
                bits);
  } else if (op == SH_ELLIPSE) {
    /* A fractional fifth argument can only be a rotation. */
    int rotated = n > 5 || (n == 5 && p[4] != truncf(p[4]));
    float wide = p[2] * 0.5f, tall = p[3] * 0.5f;
    int segments = n == 5 + rotated
                       ? u_int(args, n - 1)
                       : shape_segments(12 * (float)cbrt(wide > tall ? wide : tall));
    shape_ellipse(self, p, p[4], rotated, segments, bits);
  } else if (op == SH_CONE) {
    shape_cone(self, p, n > 5 ? u_int(args, 5) : shape_segments(4 * (float)sqrt(p[3])),
               bits);
  }
}

static int shape_kind(zx_value type) {
  if (u_is_null(type) || u_is_undefined(type)) {
    shape_error("NullPointerException", zxv_string("type is null"));
  }
  return zxv_as_number(zxv_method0(type, "ordinal"));
}

static zx_value shape_method(zx_value binding, zx_value args);

/* ellipse(x, y, width, height, rotation) */
static zx_value shape_rotated_ellipse(zx_value self, zx_value args) {
  float wide = (float)u_at_number(args, 2) * 0.5f;
  float tall = (float)u_at_number(args, 3) * 0.5f;
  int segments = shape_segments(12 * (float)cbrt(wide > tall ? wide : tall));
  return shape_method(zxv_list(self, zxv_number(SH_ELLIPSE), zxv_number(0)),
                      zxv_list(u_at(args, 0), u_at(args, 1), u_at(args, 2),
                               u_at(args, 3), u_at(args, 4), zxv_number(segments)));
}

static zx_value shape_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           transform = u_get(self, "transform");
  int op = u_int(binding, 1), n = zxv_length(args), type = shape_type(self);
  while (n && u_is_undefined(u_at(args, n - 1))) {
    n--;
  }
  if (op >= SH_POINT) {
    shape_draw(self, op, args, n);
    return zxv_undefined();
  }
  if (op >= SH_UPDATE && op <= SH_SCALE) {
    u_set(self, "dirty", zxv_boolean(1));
  }
  if (op == SH_SET_COLOR) {
    gdx_invoke(u_get(self, "color"), "set", args);
  } else if (op == SH_SET_PROJECTION || op == SH_SET_TRANSFORM) {
    zxv_method1(op == SH_SET_PROJECTION ? u_get(self, "projection") : transform, "set",
                first);
  } else if (op == SH_IDENTITY) {
    zxv_method0(transform, "idt");
  } else if (op == SH_TRANSLATE) {
    gdx_invoke(transform, "translate", args);
  } else if (op == SH_ROTATE) {
    gdx_invoke(transform, "rotate", args);
  } else if (op == SH_SCALE) {
    gdx_invoke(transform, "scale", args);
  } else if (op == SH_AUTO) {
    u_set(self, "auto", zxv_boolean(zxv_truth(first)));
  } else if (op == SH_BEGIN) {
    if (!n && !zxv_truth(u_get(self, "auto"))) {
      shape_error("IllegalStateException",
                  zxv_string("autoShapeType must be true to use this method."));
    }
    shape_begin(self, n ? shape_kind(first) : SHAPE_LINE);
  } else if (op == SH_SET) {
    int next = shape_kind(first);
    if (next != type) {
      if (type == SHAPE_NONE || !zxv_truth(u_get(self, "auto"))) {
        shape_error("IllegalStateException",
                    zxv_string(type == SHAPE_NONE ? "begin must be called first."
                                                  : "autoShapeType must be enabled."));
      }
      shape_restart(self, next);
    }
  } else if (op == SH_END) {
    shape_end(self);
  } else if (op == SH_FLUSH) {
    if (type != SHAPE_NONE) {
      shape_restart(self, type);
    }
  } else if (op == SH_TYPE) {
    return type == SHAPE_NONE
               ? zxv_null()
               : u_get(zxv_import("./contracts.c", "ShapeType"), shape_types[type]);
  } else if (op == SH_DRAWING) {
    return zxv_boolean(type != SHAPE_NONE);
  } else if (op == SH_DISPOSE) {
    imm_dispose(u_get(self, "renderer"));
  }
  return zxv_undefined();
}

static zx_value shape_get(zx_value binding, zx_value args) {
  return zxv_get(u_at(binding, 0), u_at(binding, 1));
}

static zx_value shape_new(zx_value unused, zx_value args) {
  zx_value limit = u_at(args, 0), shader = u_at(args, 1), one = zxv_number(1),
           no = zxv_boolean(0), yes = zxv_boolean(1);
  zx_value inputs = zxv_list(u_is_undefined(limit) ? zxv_number(5000) : limit, no, yes,
                             zxv_number(0));
  if (!u_is_null(shader) && !u_is_undefined(shader)) {
    u_push(inputs, shader);
  }
  zx_value matrix = zxv_import("./math.c", "Matrix4"),
           self = zxv_record("renderer", imm_new(zxv_null(), inputs), "projection",
                             zxv_call0(matrix), "transform", zxv_call0(matrix),
                             "combined", zxv_call0(matrix), "dirty", yes, "auto", no,
                             "kind", zxv_number(SHAPE_NONE));
  u_set(self, "color",
        zxv_call(zxv_import("./color.c", "Color"), zxv_list(one, one, one, one)));
  zx_value graphics = u_get(zxv_import("./services.c", "services"), "graphics"),
           zero = zxv_number(0);
  gdx_invoke(u_get(self, "projection"), "setToOrtho2D",
             zxv_list(zero, zero, zxv_method0(graphics, "getWidth"),
                      zxv_method0(graphics, "getHeight")));

  zx_value methods;
  if (gdx_class(self, "shape", 0, &methods)) {
    static const char *const names[] = {"setColor",
                                        "updateMatrices",
                                        "setProjectionMatrix",
                                        "setTransformMatrix",
                                        "identity",
                                        "translate",
                                        "rotate",
                                        "scale",
                                        "setAutoShapeType",
                                        "begin",
                                        "set",
                                        "end",
                                        "flush",
                                        "getCurrentType",
                                        "isDrawing",
                                        "dispose",
                                        "point",
                                        "line",
                                        "curve",
                                        "triangle",
                                        "rect",
                                        "rectLine",
                                        "box",
                                        "x",
                                        "arc",
                                        "circle",
                                        "ellipse",
                                        "cone",
                                        "polygon",
                                        "polyline"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], shape_method, i, 0);
    }
    gdx_share_self(methods, "ellipseRotated", shape_rotated_ellipse);
    static const char *const fields[] = {"color", "projection", "transform",
                                         "renderer"};
    static const char *const getters[] = {"getColor", "getProjectionMatrix",
                                          "getTransformMatrix", "getRenderer"};
    for (int i = 0; i < 4; i++) {
      gdx_share_with(methods, getters[i], shape_get, zxv_list(zxv_string(fields[i])));
    }
    gdx_identify(methods, SHAPE_NAME);
  }

  return self;
}
#endif
