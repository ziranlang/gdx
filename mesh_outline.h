#ifndef GDX_MESH_OUTLINE_H
#define GDX_MESH_OUTLINE_H

/* Shape builders that show a camera frustum or the normals of a mesh as lines. */
#define SHAPE_BUILDERS G3D_UTILS "shapebuilders."

static zx_value outline_point(void) {
  return zxv_call0(zxv_import("./vector3.c", "Vector3"));
}

static zx_value outline_color(double r, double g, double b) {
  return zxv_call(zxv_import("./color.c", "Color"),
                  zxv_list(zxv_number((float)r), zxv_number((float)g),
                           zxv_number((float)b), zxv_number(1)));
}

static zx_value outline_half(zx_value from, zx_value to) {
  zx_value out = outline_point();
  zxv_method1(out, "set", to);
  zxv_method1(out, "sub", from);
  return zxv_method1(out, "scl", zxv_number(0.5));
}

static zx_value outline_middle(zx_value from, zx_value to) {
  zx_value out = outline_point();
  zxv_method1(out, "set", from);
  return zxv_method1(out, "add", outline_half(from, to));
}

static zx_value outline_center(zx_value a, zx_value b, zx_value c) {
  return zxv_method1(outline_middle(a, b), "add", outline_half(b, c));
}

static void outline_line(zx_value target, zx_value from, zx_value to, zx_value color) {
  gdx_invoke(target, "line", zxv_list(from, color, to, color));
}

static void outline_frustum(zx_value target, zx_value points, zx_value color,
                            zx_value cross) {
  static const int edges[][2] = {{0, 1}, {1, 2}, {2, 3}, {3, 0}, {4, 5}, {5, 6},
                                 {6, 7}, {7, 4}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
  for (int i = 0; i < 12; i++) {
    outline_line(target, u_at(points, edges[i][0]), u_at(points, edges[i][1]), color);
  }
  static const int crosses[][4] = {
      {1, 0, 3, 2}, {2, 1, 3, 0}, {5, 4, 7, 6}, {6, 5, 7, 4}};
  for (int i = 0; i < 4; i++) {
    const int *c = crosses[i];
    /* Both ends share one scratch vector in libGDX, so the line is a point. */
    outline_middle(u_at(points, c[0]), u_at(points, c[1]));
    zx_value end = outline_middle(u_at(points, c[2]), u_at(points, c[3]));
    outline_line(target, end, end, cross);
  }
}

static zx_value frustum_build(zx_value context, zx_value args) {
  zx_value target = draw_need(u_at(args, 0)), source = draw_need(u_at(args, 1)),
           points = u_get(source, "planePoints");
  if (!u_is_undefined(points)) {
    outline_frustum(target, points, u_at(args, 2), u_at(args, 3));
    return zxv_undefined();
  }
  static const double defaults[][3] = {
      {1, 0.66f, 0}, {1, 0, 0}, {0, 0.66f, 1}, {1, 1, 1}, {0.2f, 0.2f, 0.2f}};
  zx_value colors = zxv_array(), eye = u_get(source, "position");
  for (int i = 0; i < 5; i++) {
    const double *c = defaults[i];
    u_push(colors,
           gdx_count(args) > 2 ? u_at(args, 2 + i) : outline_color(c[0], c[1], c[2]));
  }
  points = u_get(u_get(source, "frustum"), "planePoints");
  outline_frustum(target, points, u_at(colors, 0), u_at(colors, 4));
  for (int i = 0; i < 4; i++) {
    outline_line(target, u_at(points, i), eye, u_at(colors, 1));
  }
  outline_line(target, eye,
               outline_center(u_at(points, 4), u_at(points, 5), u_at(points, 6)),
               u_at(colors, 3));
  float half =
      zxv_as_number(zxv_method0(outline_half(u_at(points, 0), u_at(points, 1)), "len"));
  zx_value up = outline_point(),
           top = outline_center(u_at(points, 0), u_at(points, 1), u_at(points, 2));
  zxv_method1(up, "set", u_get(source, "up"));
  zxv_method1(up, "scl", zxv_number(half * 2));
  zxv_method1(top, "add", up);
  outline_line(target, top, u_at(points, 2), u_at(colors, 2));
  outline_line(target, u_at(points, 2), u_at(points, 3), u_at(colors, 2));
  outline_line(target, u_at(points, 3), top, u_at(colors, 2));
  return zxv_undefined();
}

static int outline_offset(zx_value mesh, int usage) {
  zx_value attr = zxv_method1(mesh, "getVertexAttribute", zxv_number(usage));
  return u_is_null(attr) ? -1 : (int)u_num(attr, "offset") / 4;
}

static zx_value outline_vertex(zx_value values, int at) {
  zx_value out = outline_point();
  if (at + 2 >= zxv_length(values) || at < 0) {
    draw_error("ArrayIndexOutOfBoundsException", zxv_null());
  }
  return zxv_method3(out, "set", u_at(values, at), u_at(values, at + 1),
                     u_at(values, at + 2));
}

static zx_value outline_buffer(zx_value state, const char *key, int size) {
  zx_value held = u_get(state, key);
  if (zxv_length(held) < size) {
    held = zxv_array();
    gdx_extend(held, size, zxv_number(0));
    u_set(state, key, held);
  }
  return held;
}

/* libGDX keeps the index buffer between calls and looks for the first and last
 * vertex in all of it, and it leaves out the last vertex. */
static void outline_normals(zx_value state, zx_value target, zx_value renderable,
                            double length, zx_value args) {
  zx_value part = u_get(renderable, "meshPart"), mesh = draw_need(u_get(part, "mesh"));
  static const int usages[] = {8, 128, 256};
  int position = outline_offset(mesh, 1), offsets[3];
  for (int i = 0; i < 3; i++) {
    offsets[i] = outline_offset(mesh, usages[i]);
  }
  int width = (int)zxv_as_number(zxv_method0(mesh, "getVertexSize")) / 4,
      total = zxv_as_number(zxv_method0(mesh, "getNumIndices"));
  int first = u_num(part, "offset"), count = u_num(part, "size");
  if (total > 0) {
    zx_value order = outline_buffer(state, "indices", total);
    gdx_invoke(mesh, "getIndices",
               zxv_list(zxv_number(first), zxv_number(count), order, zxv_number(0)));
    int least = 32767, most = -32768;
    for (int i = 0; i < zxv_length(order); i++) {
      int value = (int16_t)(uint16_t)u_int(order, i);
      least = value < least ? value : least;
      most = value > most ? value : most;
    }
    first = least;
    count = most - least;
  }
  zx_value values = outline_buffer(state, "vertices", count * width);
  gdx_invoke(mesh, "getVertices",
             zxv_list(zxv_number(first * width), zxv_number(count * width), values,
                      zxv_number(0)));
  zx_value world = u_get(renderable, "worldTransform");
  for (int i = first; i < count; i++) {
    zx_value from = outline_vertex(values, i * width + position), ends[3];
    for (int k = 0; k < 3; k++) {
      if (offsets[k] != -1) {
        zx_value way = outline_vertex(values, i * width + offsets[k]);
        zxv_method1(way, "scl", zxv_number(length));
        ends[k] = outline_point();
        zxv_method1(ends[k], "set", from);
        zxv_method1(ends[k], "add", way);
        zxv_method1(ends[k], "mul", world);
      }
    }
    zxv_method1(from, "mul", world);
    for (int k = 0; k < 3; k++) {
      if (offsets[k] != -1) {
        zxv_method1(target, "setColor", u_at(args, k));
        zxv_method2(target, "line", from, ends[k]);
      }
    }
  }
}

static zx_value normals_build(zx_value state, zx_value args) {
  zx_value target = u_at(args, 0), source = draw_need(u_at(args, 1)),
           colors = zxv_array();
  float length = u_at_number(args, 2);
  for (int i = 0; i < 3; i++) {
    u_push(colors, gdx_count(args) > 3 ? u_at(args, 3 + i)
                                       : outline_color(i == 1, i == 2, i == 0));
  }
  if (!u_is_undefined(u_get(source, "meshPart"))) {
    outline_normals(state, target, source, length, colors);
    return zxv_undefined();
  }
  zx_value found = draw_array(), pool = renderable_pool(1);
  gdx_invoke(source, "getRenderables", zxv_list(found, pool));
  for (int i = 0; i < u_num(found, "size"); i++) {
    outline_normals(state, target, draw_item(found, i), length, colors);
  }
  return zxv_undefined();
}

static zx_value outline_new(zx_value name, zx_value args) {
  zx_value self = zxv_object();
  zxv_set(self, gdx_marker(name), zxv_boolean(1));
  return gdx_identify(self, SHAPE_BUILDERS "BaseShapeBuilder");
}
#endif
