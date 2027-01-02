#ifndef GDX_PATHS_H
#define GDX_PATHS_H

enum { PATH_BEZIER, PATH_CATMULL, PATH_BSPLINE };

enum { PATH_SET, PATH_VALUE, PATH_DERIVATIVE, PATH_APPROX, PATH_LENGTH, PATH_NEAREST };

/* Use the vector operations so that higher dimensional and user-supplied
 * vectors retain their own storage and arithmetic. */
static void path_term(zx_value out, zx_value tmp, zx_value point, float scale,
                      int first) {
  zx_value v = first ? out : tmp;
  zxv_method1(v, "set", point);
  zxv_method1(v, "scl", zxv_number(scale));
  if (!first) {
    zxv_method1(out, "add", v);
  }
}

static zx_value path_bezier(zx_value out, zx_value tmp, zx_value points, int start,
                            int n, float t, int derivative) {
  if (n < 2 || n > 4) {
    return out;
  }
  float d = 1 - t, w[4] = {1, 0, 0, 0};
  int degree = n - 1 - derivative;
  if (degree == 1) {
    w[0] = d;
    w[1] = t;
  }
  if (degree == 2) {
    w[0] = d * d;
    w[1] = 2 * d * t;
    w[2] = t * t;
  }
  if (degree == 3) {
    w[0] = d * d * d;
    w[1] = 3 * (d * d) * t;
    w[2] = 3 * d * (t * t);
    w[3] = t * t * t;
  }
  for (int i = 0; i <= degree; i++) {
    zx_value p = u_at(points, start + i);
    if (derivative) {
      zx_value v = i ? tmp : out;
      zxv_method1(v, "set", u_at(points, start + i + 1));
      zxv_method1(v, "sub", p);
      if (n > 2) {
        zxv_method1(v, "scl", zxv_number((n - 1) * w[i]));
      }
      if (i) {
        zxv_method1(out, "add", v);
      }
    } else {
      path_term(out, tmp, p, w[i], i == 0);
    }
  }
  return out;
}

static int path_span(int spans, float *t) {
  float u = *t * spans;
  int i = *t >= 1 ? spans - 1 : gdx_to_int(u);
  *t = u - i;
  return i;
}

static zx_value path_cubic(int kind, zx_value out, zx_value tmp, zx_value points, int i,
                           float t, int closed, int derivative) {
  int n = zxv_length(points);
  if (i < 0 || i >= n) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
    return zxv_undefined();
  }
  float t2 = t * t, t3 = t2 * t, d = 1 - t, k = 1.f / 6.f;
  float center, prev, next, last;
  if (kind == PATH_CATMULL) {
    center = derivative ? -5 * t + 4.5f * t2 : 1.5f * t3 - 2.5f * t2 + 1;
    prev = derivative ? -.5f + 2 * t - 1.5f * t2 : -.5f * t3 + t2 - .5f * t;
    next = derivative ? .5f + 4 * t - 4.5f * t2 : -1.5f * t3 + 2 * t2 + .5f * t;
    last = derivative ? -t + 1.5f * t2 : .5f * t3 - .5f * t2;
  } else {
    center = derivative ? 1.5f * t2 - 2 * t : (3 * t3 - 6 * t2 + 4) * k;
    prev = derivative ? -.5f * d * d : d * d * d * k;
    next = derivative ? -1.5f * t2 + t + .5f : (-3 * t3 + 3 * t2 + 3 * t + 1) * k;
    last = derivative ? .5f * t2 : t3 * k;
  }
  path_term(out, tmp, u_at(points, i), center, 1);
  if (closed || i > 0) {
    path_term(out, tmp, u_at(points, (i + n - 1) % n), prev, 0);
  }
  if (closed || i + 1 < n) {
    path_term(out, tmp, u_at(points, (i + 1) % n), next, 0);
  }
  if (closed || i + 2 < n) {
    path_term(out, tmp, u_at(points, (i + 2) % n), last, 0);
  }
  return out;
}

static int path_degree(int degree) {
  if (degree == 3) {
    return 1;
  }
  zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException")));
  return 0;
}

static zx_value path_static(zx_value binding, zx_value args) {
  int kind = u_int(binding, 1), op = u_int(binding, 2), n = zxv_length(args);
  zx_value out = u_at(args, 0), tmp = u_at(args, n - 1);
  if (kind == PATH_BEZIER) {
    return path_bezier(out, tmp, args, 2, n - 3, u_at_number(args, 1), op % 2);
  }
  int has_degree = kind == PATH_BSPLINE && op < 2;
  int indexed = n == 6 + has_degree;
  zx_value points = u_at(args, 2 + indexed);
  if (has_degree && !path_degree(u_int(args, n - 3))) {
    return zxv_undefined();
  }
  int closed = zxv_truth(u_at(args, n - 2));
  float t = u_at_number(args, 1 + indexed);
  int index =
      indexed ? u_int(args, 1) : path_span(zxv_length(points) - (closed ? 0 : 3), &t);
  /* In 1.14.2 only cubic_derivative(out, t, ...) forwards to cubic. */
  int derivative = op == 1 || (op == 3 && indexed);
  return path_cubic(kind, out, tmp, points, index, t, closed, derivative);
}

static zx_value path_set(zx_value self, int kind, zx_value args) {
  zx_value points = u_at(args, 0);
  if (kind == PATH_BEZIER) {
    int range = zxv_length(args) == 3 && zxv_is_number(u_at(args, 1));
    /* Points one by one, also when there is only one of them. */
    if (!range &&
        (zxv_length(args) != 1 || (u_is_object(points) && !zxv_is_array(points) &&
                                   u_is_undefined(u_get(points, "items"))))) {
      points = args;
    }
    int start = range ? u_int(args, 1) : 0,
        n = range ? u_int(args, 2) : zxv_length(points);
    if (n < 2 || n > 4) {
      zxv_throw(zxv_record(
          "name", zxv_string("GdxRuntimeException"), "message",
          zxv_string(
              "Only first, second and third degree Bezier curves are supported.")));
      return zxv_undefined();
    }
    zx_value list = u_get(self, "points");
    zxv_method0(list, "clear");
    zxv_method3(list, "addAll", points, zxv_number(start), zxv_number(n));
    points = u_get(list, "items");
  } else {
    int closed = zxv_truth(u_at(args, kind == PATH_BSPLINE ? 2 : 1)),
        n = zxv_length(points);
    int degree = kind == PATH_BSPLINE ? u_int(args, 1) : 3;
    if (!path_degree(degree)) {
      return zxv_undefined();
    }
    u_set(self, "controlPoints", points);
    u_set(self, "continuous", zxv_boolean(closed));
    u_number(self, "spanCount", closed ? n : n - degree);
    if (kind == PATH_BSPLINE) {
      u_number(self, "degree", degree);
      zx_value knots = u_get(self, "knots");
      if (u_is_null(knots)) {
        knots = zxv_call0(zxv_import("./collections.c", "Array"));
        u_set(self, "knots", knots);
      } else {
        zxv_method0(knots, "clear");
      }
      zx_value scratch = zxv_method0(u_at(points, 0), "cpy");
      for (int i = 0; i < n - !closed; i++) {
        zx_value knot = zxv_method0(u_at(points, 0), "cpy");
        path_cubic(kind, knot, scratch, points, i + !closed, 0, closed, 0);
        zxv_method1(knots, "add", knot);
      }
    }
  }
  u_set(self, "_tmp", zxv_method0(u_at(points, 0), "cpy"));
  return self;
}

static float path_dist2(zx_value a, zx_value b) {
  return zxv_as_number(zxv_method1(a, "dst2", b));
}

static float path_project(zx_value a, zx_value b, zx_value v, float epsilon) {
  float ab = path_dist2(a, b) + epsilon, bb = path_dist2(v, b), aa = path_dist2(v, a),
        len = sqrtf(ab);
  float t = (len - (bb + ab - aa) / (2 * len)) / len;
  return t < 0 ? 0 : t > 1 ? 1 : t;
}

static zx_value path_approx(zx_value self, int kind, int op, zx_value args) {
  zx_value v = u_at(args, 0);
  if (kind == PATH_BEZIER) {
    zx_value list = u_get(self, "points");
    return zxv_number(
        path_project(zxv_method0(list, "first"), zxv_method0(list, "peek"), v, 0));
  }
  int spans = u_num(self, "spanCount"), n = spans;
  zx_value points = u_get(self, "controlPoints");
  if (kind == PATH_BSPLINE) {
    zx_value knots = u_get(self, "knots");
    n = u_num(knots, "size");
    points = u_get(knots, "items");
  }
  if (n <= 0) {
    zxv_throw(zxv_record("name", zxv_string("ArithmeticException")));
    return zxv_undefined();
  }
  int argc = gdx_count(args), i = 0;
  if (argc == 2) {
    i = u_int(args, 1);
  } else {
    int start = argc == 3 ? u_int(args, 1) % n : 0,
        count = argc == 3 ? u_int(args, 2) : spans;
    if (start < 0) {
      start += n;
    }
    i = start;
    float best = path_dist2(v, u_at(points, i));
    for (int j = 1; j < count && j < n; j++) {
      int index = (start + j) % n;
      float dist = path_dist2(v, u_at(points, index));
      if (dist < best) {
        best = dist;
        i = index;
      }
    }
  }
  if (op == PATH_NEAREST) {
    return zxv_number(i);
  }
  if (i < 0 || i >= n) {
    zxv_throw(zxv_record("name", zxv_string("IndexOutOfBoundsException")));
    return zxv_undefined();
  }
  int prev = i ? i - 1 : n - 1, next = (i + 1) % n;
  if (!(path_dist2(v, u_at(points, next)) < path_dist2(v, u_at(points, prev)))) {
    next = i;
    i = prev;
  }
  float u = path_project(u_at(points, i), u_at(points, next), v,
                         kind == PATH_BSPLINE ? 1e-10f : 0);
  return zxv_number((i + u) / spans);
}

static zx_value path_eval(zx_value self, int kind, zx_value out, int indexed, int index,
                          float t, int derivative) {
  zx_value tmp = u_get(self, "_tmp");
  if (kind == PATH_BEZIER) {
    zx_value list = u_get(self, "points");
    return path_bezier(out, tmp, u_get(list, "items"), 0, u_num(list, "size"), t,
                       derivative);
  }
  if (kind == PATH_BSPLINE && !path_degree(u_num(self, "degree"))) {
    return zxv_undefined();
  }
  int closed = zxv_truth(u_get(self, "continuous"));
  if (!indexed) {
    index = path_span(u_num(self, "spanCount"), &t);
  }
  return path_cubic(kind, out, tmp, u_get(self, "controlPoints"), index + !closed, t,
                    closed, derivative);
}

static zx_value path_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0);
  int op = u_int(binding, 1), kind = u_int(binding, 2);
  if (op == PATH_SET) {
    return path_set(self, kind, args);
  }
  if (op == PATH_APPROX || op == PATH_NEAREST) {
    return path_approx(self, kind, op, args);
  }
  if (op == PATH_LENGTH) {
    int samples = u_int(args, 0);
    float length = 0;
    if (samples > 1) {
      zx_value tmp = u_get(self, "_tmp"), prev = zxv_method0(tmp, "cpy"),
               cur = zxv_method0(tmp, "cpy");
      for (int i = 0; i < samples; i++) {
        path_eval(self, kind, cur, 0, 0, i / (float)(samples - 1), 0);
        if (i) {
          length += (float)zxv_as_number(zxv_method1(prev, "dst", cur));
        }
        zx_value swap = cur;
        cur = prev;
        prev = swap;
      }
    }
    return zxv_number(length);
  }
  int indexed = zxv_length(args) == 3;
  return path_eval(self, kind, a, indexed, indexed ? u_int(args, 1) : 0,
                   u_at_number(args, 1 + indexed), op == PATH_DERIVATIVE);
}

static zx_value path_new(zx_value context, zx_value args) {
  int kind = zxv_as_number(context);
  static const char *const classes[] = {"com.badlogic.gdx.math.Bezier",
                                        "com.badlogic.gdx.math.CatmullRomSpline",
                                        "com.badlogic.gdx.math.BSpline"};
  zx_value self = gdx_identify(zxv_object(), classes[kind]);
  zx_value methods;
  if (gdx_class(self, "path", kind, &methods)) {
    static const char *const ops[] = {"set",         "valueAt",      "derivativeAt",
                                      "approximate", "approxLength", "nearest"};
    gdx_implement(methods, "com.badlogic.gdx.math.Path");
    for (int i = 0; i < u_count(ops) - (kind == PATH_BEZIER); i++) {
      gdx_share(methods, ops[i], path_method, i, kind);
    }
    gdx_share_again(methods, "locate", "approximate");
  }

  if (kind == PATH_BEZIER) {
    u_set(self, "points", zxv_call0(zxv_import("./collections.c", "Array")));
  } else {
    u_set(self, "controlPoints", zxv_null());
    u_set(self, "continuous", zxv_boolean(0));
    u_number(self, "spanCount", 0);
    if (kind == PATH_BSPLINE) {
      u_number(self, "degree", 0);
      u_set(self, "knots", zxv_null());
    }
  }

  if (gdx_count(args)) {
    return path_set(self, kind, args);
  }
  return self;
}

static zx_value path_type(int kind) {
  zx_value ctor = zxv_bind(path_new, zxv_number(kind));
  static const char *const bezier[] = {"linear",    "linear_derivative",
                                       "quadratic", "quadratic_derivative",
                                       "cubic",     "cubic_derivative"};
  static const char *const spline[] = {"calculate", "derivative", "cubic",
                                       "cubic_derivative"};
  int count = kind == PATH_BEZIER ? 6 : kind == PATH_CATMULL ? 2 : 4;
  for (int i = 0; i < count; i++) {
    u_set(ctor, kind == PATH_BEZIER ? bezier[i] : spline[i],
          u_bind(path_static, zxv_null(), kind, i));
  }
  return ctor;
}
#endif
