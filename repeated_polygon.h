#ifndef GDX_REPEATED_POLYGON_H
#define GDX_REPEATED_POLYGON_H

/* RepeatablePolygonSprite from libGDX 1.14.2 (Apache-2.0): a polygon filled with copies
 * of a region. As there, a second polygon adds its parts to those of the first, and the
 * given points are moved to start at zero. */
#define REPEATED_NAME "com.badlogic.gdx.graphics.g2d.RepeatablePolygonSprite"

static float grid_snap(float value, float size) {
  float part = fmodf(value / size, 1);
  return part > 0.99f || part < 0.01f
             ? size * (float)gdx_i32(floor((double)(value / size) + 0.5))
             : value;
}

static void repeated_points(zx_value self, zx_value points) {
  float low[2] = {u_at_number(points, 0), u_at_number(points, 1)};
  int n = zxv_length(points);
  for (int i = 0; i + 1 < n; i++) {
    float value = u_at_number(points, i);
    low[i & 1] = low[i & 1] > value ? value : low[i & 1];
  }
  float last = u_at_number(points, n - 1);
  low[1] = !(n & 1) && low[1] > last ? last : low[1];
  for (int i = 0; i < n; i++) {
    zxv_set(points, zxv_number(i),
            zxv_number((float)((float)u_at_number(points, i) - low[i & 1])));
  }
  u_number(self, "_left", low[0]);
  u_number(self, "_bottom", low[1]);
}

/* The coordinate in one copy of the image, exact at both of its edges. */
static float grid_part(float value, float size, int cell) {
  return value == (cell + 1) * size ? 1
         : value == cell * size     ? 0
                                    : fmodf(value, size) / size;
}

static void repeated_build(zx_value self) {
  zx_value parts = u_get(self, "_parts"), region = u_get(self, "_region"),
           all = zxv_array();
  float width = u_num(self, "_width"), height = u_num(self, "_height"),
        x = u_num(self, "x"), y = u_num(self, "y"), left = u_num(self, "_left"),
        bottom = u_num(self, "_bottom");
  int rows = u_num(self, "_rows");
  u_set(self, "_vertices", all);
  for (int i = 0; i < zxv_length(parts); i++) {
    zx_value part = u_at(parts, i), full = zxv_array();
    if (u_is_null(part)) {
      continue;
    }
    if (!rows) {
      zxv_throw(zxv_record("name", zxv_string("ArithmeticException"), "message",
                           zxv_string("/ by zero")));
    }
    zx_value bits = zxv_method0(u_get(self, "_color"), "toFloatBits");
    float u = zxv_as_number(zxv_method0(region, "getU")),
          v = zxv_as_number(zxv_method0(region, "getV")),
          du = (float)zxv_as_number(zxv_method0(region, "getU2")) - u,
          dv = (float)zxv_as_number(zxv_method0(region, "getV2")) - v;
    for (int j = 0; j < zxv_length(part); j += 2) {
      float px = u_at_number(part, j), py = u_at_number(part, j + 1);
      u_push(full, zxv_number((float)((float)(px + left) + x)));
      u_push(full, zxv_number((float)((float)(py + bottom) + y)));
      u_push(full, bits);
      u_push(full,
             zxv_number((float)(u + (float)(du * grid_part(px, width, i / rows)))));
      u_push(full,
             zxv_number((float)(v + (float)(dv * grid_part(py, height, i % rows)))));
    }
    u_push(all, full);
  }
  u_set(self, "_dirty", zxv_boolean(0));
}

static zx_value repeated_set(zx_value self, zx_value args) {
  zx_value region = u_at(args, 0), points = u_at(args, 1),
           kind = zxv_import("./gdx.c", "Polygon"), cells = u_get(self, "_parts");
  u_set(self, "_region", region);
  repeated_points(self, points);
  zx_value polygon = zxv_call1(kind, points), tile = zxv_call0(kind),
           common = zxv_call0(kind),
           bounds = zxv_method0(polygon, "getBoundingRectangle"),
           triangulator =
               zxv_call0(zxv_import("./geometry.c", "EarClippingTriangulator"));
  float density = gdx_count(args) > 2 ? u_at_number(args, 2) : -1,
        wide = u_num(bounds, "width"), high = u_num(bounds, "height"),
        across = zxv_as_number(zxv_method0(region, "getRegionWidth")),
        ratio = (float)zxv_as_number(zxv_method0(region, "getRegionHeight")) / across;
  density = density == -1 ? wide / across : density;
  float width = wide / density, height = ratio * width;
  int cols = gdx_i32(ceil(density)), rows = gdx_i32(ceil((double)(high / height)));
  u_number(self, "_width", width);
  u_number(self, "_height", height);
  u_number(self, "_rows", rows);
  for (int col = 0; col < cols; col++) {
    for (int row = 0; row < rows; row++) {
      float x = col * width, y = row * height, x2 = (col + 1) * width,
            y2 = (row + 1) * height;
      float corners[] = {x, y, x, y2, x2, y2, x2, y};
      zx_value square = zxv_array();
      for (int i = 0; i < 8; i++) {
        u_push(square, zxv_number(corners[i]));
      }
      zxv_method1(tile, "setVertices", square);
      zxv_method3(zxv_import("./geometry.c", "Intersector"), "intersectPolygons",
                  polygon, tile, common);
      zx_value part = zxv_method0(common, "getVertices");
      if (!zxv_length(part)) {
        u_push(cells, zxv_null());
        continue;
      }
      for (int i = 0; i < zxv_length(part); i++) {
        zxv_set(part, zxv_number(i),
                zxv_number(grid_snap(u_at_number(part, i), i & 1 ? height : width)));
      }
      u_push(cells, part);
      zx_value triangles = zxv_method1(triangulator, "computeTriangles", part);
      u_push(u_get(self, "_indices"), zxv_method0(triangles, "toArray"));
    }
  }
  repeated_build(self);
  return zxv_undefined();
}

static zx_value repeated_draw(zx_value self, zx_value args) {
  if (zxv_truth(u_get(self, "_dirty"))) {
    repeated_build(self);
  }
  zx_value all = u_get(self, "_vertices"), indices = u_get(self, "_indices"),
           zero = zxv_number(0);
  for (int i = 0; i < zxv_length(all); i++) {
    zx_value vertices = u_at(all, i), triangles = u_at(indices, i);
    gdx_invoke(u_at(args, 0), "draw",
               zxv_list(zxv_method0(u_get(self, "_region"), "getTexture"), vertices,
                        zero, zxv_number(zxv_length(vertices)), triangles, zero,
                        zxv_number(zxv_length(triangles))));
  }
  return zxv_undefined();
}

static zx_value repeated_color(zx_value self, zx_value args) {
  u_set(self, "_color", u_at(args, 0));
  u_set(self, "_dirty", zxv_boolean(1));
  return zxv_undefined();
}

static zx_value repeated_position(zx_value self, zx_value args) {
  u_set(self, "x", u_at(args, 0));
  u_set(self, "y", u_at(args, 1));
  u_set(self, "_dirty", zxv_boolean(1));
  return zxv_undefined();
}

static zx_value repeated_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_number(methods, "x", 0);
    gdx_share_number(methods, "y", 0);
    gdx_share_self(methods, "setPolygon", repeated_set);
    gdx_share_self(methods, "draw", repeated_draw);
    gdx_share_self(methods, "setColor", repeated_color);
    gdx_share_self(methods, "setPosition", repeated_position);
    gdx_identify(methods, REPEATED_NAME);
  }
  zxv_set_prototype(self, methods);
  zxv_set(self, zxv_string("x"), gdx_field_number(zxv_number(0), 0));
  zxv_set(self, zxv_string("y"), gdx_field_number(zxv_number(0), 0));
  u_set(self, "_color", u_get(zxv_import("./color.c", "Color"), "WHITE"));
  u_set(self, "_dirty", zxv_boolean(1));
  static const char *const lists[] = {"_parts", "_vertices", "_indices"};
  for (int i = 0; i < 3; i++) {
    u_set(self, lists[i], zxv_array());
  }

  return self;
}
#endif
