#ifndef GDX_MESH_ROUND_H
#define GDX_MESH_ROUND_H

/* Ellipse positions are expressed in the supplied tangent plane. The UVs
 * are normalized by the outer ellipse, including on the inner ring. */
static zx_value ring_point(zx_value center, zx_value normal, zx_value tangent,
                           zx_value binormal, float w, float h, float x, float y,
                           float u, float v) {
  static const char *const axis[] = {"x", "y", "z"};
  float point[3];
  for (int i = 0; i < 3; i++) {
    float dx = (float)u_num(tangent, axis[i]) * w * x,
          dy = (float)u_num(binormal, axis[i]) * h * y;
    point[i] = (float)u_num(center, axis[i]) + (dx + dy);
  }
  return shape_info(shape_xyz(point[0], point[1], point[2]), normal, 0.5f + u * x,
                    0.5f + v * y);
}

static void ring_build(zx_value target, float w, float h, float iw, float ih, int steps,
                       zx_value center, zx_value normal, zx_value tangent,
                       zx_value binormal, float from, float to) {
  int filled = iw <= 0 || ih <= 0, outline = !filled && iw == w && ih == h;
  zxv_method1(target, "ensureVertices",
              zxv_number(filled    ? steps + 2
                         : outline ? steps + 1
                                   : 2 * (steps + 1)));
  shape_send(target,
             filled    ? "ensureTriangleIndices"
             : outline ? "ensureIndices"
                       : "ensureRectangleIndices",
             zxv_list(zxv_number(filled ? steps : steps + 1)));
  if (outline && zxv_as_number(zxv_method0(target, "getPrimitiveType")) != 1) {
    builder_error("GdxRuntimeException",
                  "Incorrect primitive type : expect GL_LINES because innerWidth == "
                  "width && innerHeight == height");
  }
  float start = GDX_PI / 180.0f * from, step = GDX_PI / 180.0f * (to - from) / steps;
  zx_value origin =
      zxv_method1(target, "vertex", shape_info(center, normal, 0.5f, 0.5f));
  zx_value prev = zxv_null(), inside = zxv_null();
  for (int i = 0; i <= steps; i++) {
    float angle = start + step * i, x = gdx_sin(angle, 0, 1), y = gdx_sin(angle, 0, 0);
    zx_value outer = zxv_method1(target, "vertex",
                                 ring_point(center, normal, tangent, binormal, w * 0.5f,
                                            h * 0.5f, x, y, 0.5f, 0.5f));
    if (filled) {
      if (i) {
        zxv_method3(target, "triangle", outer, prev, origin);
      }
    } else if (outline) {
      if (i) {
        zxv_method2(target, "line", outer, prev);
      }
    } else {
      zx_value inner =
          zxv_method1(target, "vertex",
                      ring_point(center, normal, tangent, binormal, iw * 0.5f,
                                 ih * 0.5f, x, y, 0.5f * (iw / w), 0.5f * (ih / h)));
      if (i) {
        shape_send(target, "rect", zxv_list(inner, outer, prev, inside));
      }
      inside = inner;
    }
    prev = outer;
  }
}

static void shape_ellipse(zx_value target, zx_value args) {
  int count = zxv_length(args);
  int circle = count % 2 == 0;
  int ring = !circle && (count == 13 || count == 19 ||
                         (count == 7 && zxv_is_number(u_at(args, 3))));
  if (count == 11) {
    /* The division count is the only int. A fractional inner width or
     * center Y rules out one of the two scalar signatures. */
    double width = u_at_number(args, 2), y = u_at_number(args, 4);
    ring = width != trunc(width);
    if (ring == (y != trunc(y))) {
      builder_error("IllegalArgumentException", "Ambiguous ellipse arguments");
    }
  }
  int at = circle ? 2 : ring ? 5 : 3;
  float w = u_at_number(args, 0), h = u_at_number(args, 1);
  if (circle) {
    w *= 2;
    h = w;
  }
  float iw = ring ? u_at_number(args, 2) : 0, ih = ring ? u_at_number(args, 3) : 0;
  int vectors = !zxv_is_number(u_at(args, at)), span = vectors ? 1 : 3;
  zx_value center = vectors ? u_at(args, at) : builder_point(args, at, 3);
  zx_value normal = vectors ? u_at(args, at + 1) : builder_point(args, at + 3, 3);
  zx_value tangent, binormal;
  int next = at + 2 * span;
  if (count > next &&
      (vectors ? !zxv_is_number(u_at(args, next)) : count - next >= 6)) {
    tangent = vectors ? u_at(args, next) : builder_point(args, next, 3);
    binormal = vectors ? u_at(args, next + 1) : builder_point(args, next + 3, 3);
    next += 2 * span;
  } else {
    tangent = zxv_method1(zxv_method0(normal, "cpy"), "crs", shape_xyz(0, 0, 1));
    zx_value other = zxv_method1(zxv_method0(normal, "cpy"), "crs", shape_xyz(0, 1, 0));
    if (zxv_as_number(zxv_method0(other, "len2")) >
        zxv_as_number(zxv_method0(tangent, "len2"))) {
      tangent = other;
    }
    zxv_method0(tangent, "nor");
    binormal = zxv_method1(zxv_method0(tangent, "cpy"), "crs", normal);
    zxv_method0(binormal, "nor");
  }
  ring_build(target, w, h, iw, ih, u_int(args, at - 1), center, normal, tangent,
             binormal, count > next ? u_at_number(args, next) : 0,
             count > next ? u_at_number(args, next + 1) : 360);
}

static void shape_frustum(zx_value target, zx_value args, int cone) {
  float w = u_at_number(args, 0), half = (float)u_at_number(args, 1) * 0.5f,
        d = u_at_number(args, 2);
  int n = u_int(args, 3), count = zxv_length(args),
      caps = count < 7 || zxv_truth(u_at(args, 6));
  float from = count >= 6 ? u_at_number(args, 4) : 0,
        to = count >= 6 ? u_at_number(args, 5) : 360;
  float start = GDX_PI / 180.0f * from, step = GDX_PI / 180.0f * (to - from) / n;
  zxv_method1(target, "ensureVertices", zxv_number(cone ? n + 2 : 2 * (n + 1)));
  shape_send(target, cone ? "ensureTriangleIndices" : "ensureRectangleIndices",
             zxv_list(zxv_number(n)));
  zx_value upper = zxv_null(), lower = zxv_null();
  if (cone) {
    upper = zxv_method1(target, "vertex",
                        shape_info(shape_xyz(0, half, 0), shape_xyz(0, 1, 0), 0.5f, 0));
  }
  for (int i = 0; i <= n; i++) {
    float angle = start + step * i, u = 1 - (1.0f / n) * i,
          x = gdx_sin(angle, 0, 1) * (w * 0.5f), z = gdx_sin(angle, 0, 0) * (d * 0.5f);
    zx_value normal = zxv_method0(shape_xyz(x, 0, z), "nor");
    zx_value low =
        zxv_method1(target, "vertex", shape_info(shape_xyz(x, -half, z), normal, u, 1));
    if (cone) {
      if (i) {
        zxv_method3(target, "triangle", upper, low, lower);
      }
    } else {
      zx_value high = zxv_method1(target, "vertex",
                                  shape_info(shape_xyz(x, half, z), normal, u, 0));
      if (i) {
        shape_send(target, "rect", zxv_list(upper, high, low, lower));
      }
      upper = high;
    }
    lower = low;
  }
  if (caps) {
    if (!cone) {
      ring_build(target, w, d, 0, 0, n, shape_xyz(0, half, 0), shape_xyz(0, 1, 0),
                 shape_xyz(1, 0, 0), shape_xyz(0, 0, 1), from, to);
    }
    ring_build(target, w, d, 0, 0, n, shape_xyz(0, -half, 0), shape_xyz(0, -1, 0),
               shape_xyz(-1, 0, 0), shape_xyz(0, 0, 1), 180 - to, 180 - from);
  }
}

static void shape_capsule(zx_value target, zx_value args) {
  float diameter = 2 * (float)u_at_number(args, 0),
        height = (float)u_at_number(args, 1) - diameter;
  if (height < 0) {
    builder_error("GdxRuntimeException", "Height must be at least twice the radius");
  }
  zx_value d = zxv_number(diameter), n = u_at(args, 2), zero = zxv_number(0),
           full = zxv_number(360);
  shape_frustum(target,
                zxv_list(d, zxv_number(height), d, n, zero, full, zxv_boolean(0)), 0);
  for (int i = 0; i < 2; i++) {
    zx_value m = zxv_method3(model_matrix(), "setToTranslation", zero,
                             zxv_number((i ? -0.5f : 0.5f) * height), zero);
    shape_sphere(target, zxv_list(m, d, d, d, n, n, zero, full, zxv_number(90 * i),
                                  zxv_number(90 * (i + 1))));
  }
}

/* Orient the local Y axis along the ray. Both solids use the caller's
 * transform, which is restored once the cap has been submitted. */
static void shape_arrow(zx_value target, zx_value args) {
  zx_value start = builder_point(args, 0, 3), end = builder_point(args, 3, 3);
  zx_value up = zxv_method1(end, "sub", start);
  float length = zxv_as_number(zxv_method0(up, "len"));
  float cap = length * (float)u_at_number(args, 6), stem = length - cap;
  float diameter = 2 * (float)(cap * sqrt(1.0f / 3.0f));
  zxv_method0(up, "nor");
  zx_value forward = zxv_method1(zxv_method0(up, "cpy"), "crs", shape_xyz(0, 0, 1));
  if (zxv_truth(zxv_method0(forward, "isZero"))) {
    forward = shape_xyz(1, 0, 0);
  }
  zxv_method1(forward, "crs", up);
  zxv_method0(forward, "nor");
  zx_value left = zxv_method1(zxv_method0(up, "cpy"), "crs", forward);
  zxv_method0(left, "nor");
  zx_value original = zxv_method1(target, "getVertexTransform", model_matrix());
  for (int i = 0; i < 2; i++) {
    zx_value transform = model_matrix(), data = u_get(transform, "val");
    builder_vector(data, 0, 3, left);
    builder_vector(data, 4, 3, up);
    builder_vector(data, 8, 3, forward);
    zx_value offset =
        zxv_method1(zxv_method0(up, "cpy"), "scl", zxv_number(i ? stem : stem * 0.5f));
    zxv_method1(offset, "add", start);
    zxv_method1(transform, "setTranslation", offset);
    zxv_method1(transform, "mul", original);
    zxv_method1(target, "setVertexTransform", transform);
    zx_value width = zxv_number(i ? diameter : diameter * (float)u_at_number(args, 7));
    shape_frustum(target,
                  zxv_list(width, zxv_number(i ? cap : stem), width, u_at(args, 8)), i);
  }
  zxv_method1(target, "setVertexTransform", original);
}
#endif
