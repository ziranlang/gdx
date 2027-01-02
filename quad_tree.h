#ifndef GDX_QUAD_TREE_H
#define GDX_QUAD_TREE_H

/* Child order is observable in query results, ties and reuse after reset. */
static const char *quad_sides[] = {"nw", "sw", "ne", "se"};
static zx_value quad_new(zx_value pool, zx_value args);
static void quad_insert(zx_value self, float value, float x, float y);

static void quad_bounds(zx_value self, float x, float y, float w, float h) {
  u_number(self, "x", x);
  u_number(self, "y", y);
  u_number(self, "width", w);
  u_number(self, "height", h);
}

static zx_value quad_storage(int n) {
  if (n < 0) {
    contract_error("NegativeArraySizeException");
  }
  zx_value values = zxv_array();
  gdx_extend(values, n, zxv_number(0));
  return values;
}

static void quad_route(zx_value self, float value, float px, float py) {
  float x = u_num(self, "x"), y = u_num(self, "y"), w = (float)u_num(self, "width") / 2,
        h = (float)u_num(self, "height") / 2;
  int side = (px < x + w ? 0 : 2) + (py < y + h ? 1 : 0);
  zx_value child = u_get(self, quad_sides[side]);
  if (u_is_null(child)) {
    zx_value pool = u_get(self, "_pool");
    child = zxv_length(pool) ? zxv_method0(pool, "pop") : quad_new(pool, zxv_array());
    quad_bounds(child, side >= 2 ? x + w : x, side % 2 ? y : y + h, w, h);
    u_number(child, "depth", u_num(self, "depth") + 1);
    u_set(self, quad_sides[side], child);
  }
  quad_insert(child, value, px, py);
}

static void quad_insert(zx_value self, float value, float x, float y) {
  int n = u_num(self, "count");
  zx_value data = u_get(self, "values");
  if (n == -1) {
    quad_route(self, value, x, y);
    return;
  }
  if (u_num(self, "depth") < u_num(self, "maxDepth")) {
    if (n == u_num(self, "maxValues")) {
      for (int i = 0; i < n; i += 3) {
        quad_route(self, u_at_number(data, i), u_at_number(data, i + 1),
                   u_at_number(data, i + 2));
      }
      u_number(self, "count", -1);
      quad_route(self, value, x, y);
      return;
    }
  } else if (n == zxv_length(data)) {
    zx_value old = data;
    data = quad_storage(n + 30);
    for (int i = 0; i < n; i++) {
      zxv_set(data, zxv_number(i), u_at(old, i));
    }
    u_set(self, "values", data);
  }
  zxv_set(data, zxv_number(n), zxv_number(value));
  zxv_set(data, zxv_number(n + 1), zxv_number(x));
  zxv_set(data, zxv_number(n + 2), zxv_number(y));
  u_number(self, "count", n + 3);
}

static void quad_reset(zx_value self) {
  if (u_num(self, "count") == -1) {
    zx_value pool = u_get(self, "_pool");
    for (int i = 0; i < 4; i++) {
      zx_value child = u_get(self, quad_sides[i]);
      if (!u_is_null(child)) {
        if (zxv_length(pool) < 4096) {
          u_push(pool, child);
        }
        quad_reset(child);
        u_set(self, quad_sides[i], zxv_null());
      }
    }
  }
  u_number(self, "count", 0);
  int limit = u_num(self, "maxValues");
  if (zxv_length(u_get(self, "values")) > limit) {
    u_set(self, "values", quad_storage(limit));
  }
}

typedef struct {
  float x, y, w, h, cx, cy, r2;
} QuadSearch;

typedef struct {
  float value, x, y, distance;
} QuadHit;

enum { QUAD_RECT, QUAD_RADIUS, QUAD_LEAF };

static void quad_search(zx_value self, int mode, QuadSearch area, zx_value out,
                        QuadHit *nearest) {
  float x = u_num(self, "x"), y = u_num(self, "y"), w = u_num(self, "width"),
        h = u_num(self, "height");
  if (!(x < area.x + area.w && x + w > area.x && y < area.y + area.h &&
        y + h > area.y)) {
    return;
  }
  int n = u_num(self, "count");
  if (n == -1) {
    for (int i = 0; i < 4; i++) {
      zx_value child = u_get(self, quad_sides[i]);
      if (!u_is_null(child)) {
        quad_search(child, mode, area, out, nearest);
      }
    }
    return;
  }
  zx_value data = u_get(self, "values");
  for (int i = 0; i < n; i += 3) {
    float px = u_at_number(data, i + 1), py = u_at_number(data, i + 2);
    float dx = px - area.cx, dy = py - area.cy, d = dx * dx + dy * dy;
    if (mode == QUAD_LEAF) {
      if (d < nearest->distance) {
        nearest->distance = d;
        nearest->value = u_at_number(data, i);
        nearest->x = px;
        nearest->y = py;
      }
      continue;
    }
    if (mode == QUAD_RECT) {
      if (!(px >= area.x && py >= area.y && px <= area.x + area.w &&
            py <= area.y + area.h)) {
        continue;
      }
    } else if (!(d <= area.r2)) {
      continue;
    }
    zxv_method1(out, "add", u_at(data, i));
    zxv_method1(out, "add", zxv_number(px));
    zxv_method1(out, "add", zxv_number(py));
    if (mode == QUAD_RADIUS) {
      zxv_method1(out, "add", zxv_number(d));
    }
  }
}

static void quad_radius(zx_value self, float x, float y, float r, zx_value out) {
  QuadSearch area = {x - r, y - r, r * 2, r * 2, x, y, r * r};
  quad_search(self, QUAD_RADIUS, area, out, NULL);
}

/* Start in the containing leaf. A strict improvement in a neighboring
 * quadrant can replace that candidate, while equal distances retain it. */
static zx_value quad_nearest(zx_value self, float x, float y, zx_value out) {
  QuadSearch point = {x, y, 0, 0, x, y, 0};
  QuadHit best = {0, 0, 0, INFINITY};
  quad_search(self, QUAD_LEAF, point, out, &best);
  int found = best.distance != INFINITY;
  if (!found) {
    float span = fmaxf(u_num(self, "width"), u_num(self, "height"));
    best.distance = span * span;
  }
  zxv_method0(out, "clear");
  quad_radius(self, x, y, sqrtf(best.distance), out);
  int n = u_num(out, "size");
  if (!n && !found) {
    return zxv_boolean(0);
  }
  for (int i = 3; i < n; i += 4) {
    float d = zxv_as_number(zxv_method1(out, "get", zxv_number(i)));
    if (d < best.distance) {
      best.distance = d;
      best.value = zxv_as_number(zxv_method1(out, "get", zxv_number(i - 3)));
      best.x = zxv_as_number(zxv_method1(out, "get", zxv_number(i - 2)));
      best.y = zxv_as_number(zxv_method1(out, "get", zxv_number(i - 1)));
    }
  }
  zxv_method0(out, "clear");
  zxv_method1(out, "add", zxv_number(best.value));
  zxv_method1(out, "add", zxv_number(best.x));
  zxv_method1(out, "add", zxv_number(best.y));
  zxv_method1(out, "add", zxv_number(best.distance));
  return zxv_boolean(1);
}

static zx_value quad_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == 0) {
    quad_bounds(self, u_at_number(args, 0), u_at_number(args, 1), u_at_number(args, 2),
                u_at_number(args, 3));
  } else if (op == 1) {
    quad_insert(self, u_at_number(args, 0), u_at_number(args, 1), u_at_number(args, 2));
  } else if (op == 2) {
    quad_reset(self);
  } else if (op == 3) {
    return quad_nearest(self, u_at_number(args, 0), u_at_number(args, 1),
                        u_at(args, 2));
  } else if (zxv_length(args) == 2) {
    zx_value rect = u_at(args, 0);
    QuadSearch area = {u_num(rect, "x"),
                       u_num(rect, "y"),
                       u_num(rect, "width"),
                       u_num(rect, "height"),
                       0,
                       0,
                       0};
    quad_search(self, QUAD_RECT, area, u_at(args, 1), NULL);
  } else {
    quad_radius(self, u_at_number(args, 0), u_at_number(args, 1), u_at_number(args, 2),
                u_at(args, 3));
  }
  return zxv_undefined();
}

static zx_value quad_new(zx_value pool, zx_value args) {
  int limit = gdx_count(args) ? gdx_i32(u_at_number(args, 0) * 3) : 48,
      depth = gdx_count(args) ? u_int(args, 1) : 8;
  zx_value self =
      zxv_record("maxValues", zxv_number(limit), "maxDepth", zxv_number(depth), "depth",
                 zxv_number(0), "values", quad_storage(limit), "_pool", pool, "count",
                 zxv_number(0));
  quad_bounds(self, 0, 0, 0, 0);
  for (int i = 0; i < 4; i++) {
    u_set(self, quad_sides[i], zxv_null());
  }

  zx_value shared;
  if (gdx_class(self, "quad", 0, &shared)) {
    static const char *const methods[] = {"setBounds", "add", "reset", "nearest",
                                          "query"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], quad_method, i, 0);
    }
    gdx_implement(shared, GDX_POOLABLE);
    gdx_identify(shared, "com.badlogic.gdx.utils.QuadTreeFloat");
  }

  return self;
}
#endif
