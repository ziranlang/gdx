#ifndef GDX_INTERSECTOR_POLYGONS_H
#define GDX_INTERSECTOR_POLYGONS_H

/* libGDX 1.14.2 Intersector.java, Apache-2.0. Projection, clipping and
 * overlap share the scalar edge operations used by the point queries. */
static zx_value ix_translation_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  u_set(self, "normal", zxv_call0(zxv_import("./gdx.c", "Vector2")));
  u_number(self, "depth", 0);
  return gdx_identify(self,
                      "com.badlogic.gdx.math.Intersector.MinimumTranslationVector");
}

static void ix_translation(zx_value mtv, float x, float y, float depth) {
  if (!u_is_null(mtv)) {
    ix_store(u_get(mtv, "normal"), (ZxPoint2f){x, y});
    u_number(mtv, "depth", depth);
  }
}

static zx_value ix_circle_translation(zx_value args, ZxPoint2f a, ZxPoint2f b,
                                      ZxPoint2f c) {
  zx_value mtv = u_at(args, 3);
  ZxPoint2f p = zx_segment_projection(a, b, c, 1);
  float radius = u_num(u_at(args, 2), "radius"), d2 = zx_point2f_distance2(p, c);
  if (!u_is_null(mtv)) {
    float x = p.x - c.x, y = p.y - c.y;
    if (gdx_float_bits(x) == 0 && gdx_float_bits(y) == 0) {
      x = b.y - a.y;
      y = a.x - b.x;
    }
    ix_translation(mtv, x, y, radius - sqrtf(d2));
    zxv_method0(u_get(mtv, "normal"), "nor");
  }
  return zxv_boolean(d2 <= radius * radius);
}

static zx_value ix_convex(zx_value context, zx_value args) {
  zx_value data[2];
  int start[2] = {0, 0}, length[2];
  int sliced = zxv_is_number(u_at(args, 1));
  zx_value mtv = u_at(args, sliced ? 6 : 2);
  if (u_is_undefined(mtv)) {
    mtv = zxv_null();
  }
  for (int k = 0; k < 2; k++) {
    zx_value v = u_at(args, sliced ? 3 * k : k);
    data[k] = zxv_is_array(v) ? v : zxv_method0(v, "getTransformedVertices");
    length[k] = zxv_length(data[k]);
    if (sliced) {
      start[k] = u_int(args, 3 * k + 1);
      length[k] = u_int(args, 3 * k + 2);
      if (start[k] < 0 || length[k] > (int)zxv_length(data[k]) - start[k]) {
        ix3_error("ArrayIndexOutOfBoundsException", "polygon slice");
      }
    }
  }
  ix_translation(mtv, 0, 0, FLT_MAX);
  float best = FLT_MAX;
  /* The second polygon is tested first. Ties preserve its normal. */
  for (int k = 1; k >= 0; k--) {
    for (int i = start[k]; i < start[k] + length[k]; i += 2) {
      ZxPoint2f a = ix_pair(data[k], i);
      /* The upstream slice overload wraps absolute indices modulo count. */
      float x = a.y - (float)u_at_number(data[k], (i + 3) % length[k]);
      float y = (float)u_at_number(data[k], (i + 2) % length[k]) - a.x;
      float norm = sqrtf(x * x + y * y);
      if (!norm) {
        continue;
      }
      x /= norm;
      y /= norm;
      float lo[2] = {FLT_MAX, FLT_MAX}, hi[2] = {-FLT_MAX, -FLT_MAX};
      for (int j = 0; j < 2; j++) {
        for (int v = start[j]; v < start[j] + length[j]; v += 2) {
          ZxPoint2f p = ix_pair(data[j], v);
          float dot = p.x * x + p.y * y;
          lo[j] = fminf(lo[j], dot);
          hi[j] = fmaxf(hi[j], dot);
        }
      }
      if (hi[0] < lo[1] || hi[1] < lo[0]) {
        ix_translation(mtv, 0, 0, 0);
        return zxv_boolean(0);
      }
      if (u_is_null(mtv)) {
        continue;
      }
      float overlap = fminf(hi[0], hi[1]) - fmaxf(lo[0], lo[1]);
      int forward = lo[0] > lo[1];
      if ((lo[0] < lo[1] && hi[0] > hi[1]) || (lo[1] < lo[0] && hi[1] > hi[0])) {
        float left = fabsf(lo[0] - lo[1]), right = fabsf(hi[0] - hi[1]);
        overlap += fminf(left, right);
        if (left <= right) {
          forward = !forward;
        }
      }
      if (overlap < best) {
        best = overlap;
        ix_translation(mtv, forward ? x : -x, forward ? y : -y, best);
      }
    }
  }
  return zxv_boolean(1);
}

static int ix_float_polygons(zx_value a, zx_value b, int edges_only) {
  zx_value data[] = {u_get(a, "items"), u_get(b, "items")};
  int n[] = {(int)u_num(a, "size"), (int)u_num(b, "size")};
  if (!edges_only) {
    for (int k = 0; k < 2; k++) {
      zx_value test[] = {data[k], zxv_number(0), zxv_number(n[k]), u_at(data[1 - k], 0),
                         u_at(data[1 - k], 1)};
      if (ix_inside(u_array(test, 5))) {
        return 1;
      }
    }
  }
  if (n[0] < 2 || n[1] < 2) {
    ix3_error("ArrayIndexOutOfBoundsException", "polygon vertices");
  }
  ZxPoint2f p = ix_pair(data[0], n[0] - 2);
  for (int i = 0; i < n[0]; i += 2) {
    ZxPoint2f q = ix_pair(data[0], i), r = ix_pair(data[1], n[1] - 2);
    for (int j = 0; j < n[1]; j += 2) {
      ZxPoint2f s = ix_pair(data[1], j);
      if (ix_crossing(p, q, r, s, 2, zxv_null())) {
        return 1;
      }
      r = s;
    }
    p = q;
  }
  return 0;
}

static void ix_append(zx_value data, ZxPoint2f p) {
  u_push(data, zxv_number(p.x));
  u_push(data, zxv_number(p.y));
}

static zx_value ix_polygons(zx_value edges, zx_value args) {
  zx_value a = u_at(args, 0), b = u_at(args, 1), out = u_at(args, 2);
  if (!u_is_undefined(u_get(a, "items"))) {
    return zxv_boolean(ix_float_polygons(a, b, zxv_truth(edges)));
  }
  zx_value current = zxv_method0(a, "getTransformedVertices"),
           clip = zxv_method0(b, "getTransformedVertices");
  int n = zxv_length(clip);
  if (!n) {
    return zxv_boolean(0);
  }
  for (int i = 0; i < n; i += 2) {
    int count = zxv_length(current);
    if (!count) {
      return zxv_boolean(0);
    }
    zx_value next = zxv_array();
    ZxPoint2f p = ix_pair(clip, i), q = ix_pair(clip, (i + 2) % n),
              s = ix_pair(current, count - 2);
    int inside = zx_line_side(q, p, s) > 0;
    for (int j = 0; j < count; j += 2) {
      ZxPoint2f e = ix_pair(current, j);
      int end_inside = zx_line_side(q, p, e) > 0;
      if (inside != end_inside) {
        ZxPoint2f hit;
        if (zx_line_crossing(s, e, p, q, 0, &hit)) {
          int size = zxv_length(next);
          if (inside || size < 2 || u_at_number(next, size - 2) != hit.x ||
              u_at_number(next, size - 1) != hit.y) {
            ix_append(next, hit);
          }
        }
      }
      if (end_inside) {
        ix_append(next, e);
      }
      s = e;
      inside = end_inside;
    }
    current = next;
  }
  int count = zxv_length(current);
  if (count >= 6 && u_at_number(current, 0) == u_at_number(current, count - 2) &&
      u_at_number(current, 1) == u_at_number(current, count - 1)) {
    count -= 2;
  }
  if (count < 6) {
    return zxv_boolean(0);
  }
  if (!u_is_null(out)) {
    zxv_method0(out, "resetTransformations");
    zx_value dest = zxv_method0(out, "getVertices");
    int replace = zxv_length(dest) != count;
    if (replace) {
      dest = zxv_array();
    }
    for (int i = 0; i < count; i++) {
      zxv_set(dest, zxv_number(i), u_at(current, i));
    }
    if (replace) {
      zxv_method1(out, "setVertices", dest);
    }
  }
  return zxv_boolean(1);
}
#endif
