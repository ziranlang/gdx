#ifndef GDX_MAP_RENDERER_H
#define GDX_MAP_RENDERER_H

/* The tiled map renderers of libGDX 1.14.2 (Apache-2.0). An app replaces a method such
 * as renderObject by assigning its own. */
#define MAP_PACKAGE "com.badlogic.gdx.maps."
#define RENDERERS MAP_PACKAGE "tiled.renderers."

typedef enum {
  DRAW_BATCH,
  DRAW_ORTHOGONAL,
  DRAW_ISOMETRIC,
  DRAW_STAGGERED,
  DRAW_HEXAGONAL,
  DRAW_CACHED
} MapRendererKind;

static const char *renderer_names[] = {RENDERERS "BatchTiledMapRenderer",
                                       RENDERERS "OrthogonalTiledMapRenderer",
                                       RENDERERS "IsometricTiledMapRenderer",
                                       RENDERERS "IsometricStaggeredTiledMapRenderer",
                                       RENDERERS "HexagonalTiledMapRenderer",
                                       RENDERERS "OrthoCachedTiledMapRenderer"};

typedef struct {
  float x, y, width, height;
} MapArea;

/* What every layer of one kind of renderer needs. */
typedef struct {
  zx_value self, target, vertices, layer, color;
  MapArea view;
  float unit, x, y;
  int kind;
} MapDraw;

static float map_num(zx_value value) {
  return zxv_as_number(value);
}

static float map_ask(zx_value object, const char *name) {
  return zxv_as_number(gdx_invoke(object, name, zxv_array()));
}

/* (int)value in Java */
static int map_whole(float value) {
  return value != value            ? 0
         : value >= 2147483647.0f  ? 2147483647
         : value <= -2147483648.0f ? (-2147483647 - 1)
                                   : (int)value;
}

static int map_from(float value) {
  int at = map_whole(value);
  return at > 0 ? at : 0;
}

static int map_until(int limit, float value) {
  int at = map_whole(value);
  return at < limit ? at : limit;
}

static MapArea map_area(zx_value rectangle) {
  return (MapArea){u_num(rectangle, "x"), u_num(rectangle, "y"),
                   u_num(rectangle, "width"), u_num(rectangle, "height")};
}

static void map_area_set(zx_value rectangle, float x, float y, float width,
                         float height) {
  gdx_invoke(
      rectangle, "set",
      zxv_list(zxv_number(x), zxv_number(y), zxv_number(width), zxv_number(height)));
}

static int map_seen(MapArea view, MapArea area) {
  return view.x < area.x + area.width && view.x + view.width > area.x &&
         view.y < area.y + area.height && view.y + view.height > area.y;
}

static zx_value map_float_color(float r, float g, float b, float a) {
  return gdx_invoke(
      zxv_import("./color.c", "Color"), "toFloatBits",
      zxv_list(zxv_number(r), zxv_number(g), zxv_number(b), zxv_number(a)));
}

static MapDraw map_draw(zx_value self, int kind, zx_value layer) {
  int cached = kind == DRAW_CACHED, image = u_is_function(u_get(layer, "getX"));
  MapDraw d = {.self = self, .layer = layer, .kind = kind};
  d.target = u_get(self, cached ? "_cache" : "batch");
  d.vertices = u_get(self, "_vertices");
  d.unit = u_num(self, "unitScale");
  d.view = map_area(u_get(self, "viewBounds"));
  zx_value tint = zxv_method0(layer, "getCombinedTintColor");
  float base[4] = {1, 1, 1, 1}, own[4];
  static const char *const parts[] = {"r", "g", "b", "a"};
  zx_value color = cached ? tint : zxv_method0(d.target, "getColor");
  for (int i = 0; i < 4; i++) {
    own[i] = u_num(tint, parts[i]);
    base[i] = cached ? 1 : (float)u_num(color, parts[i]);
  }
  float opacity = map_ask(layer, "getOpacity");
  if (image) {
    int clear = zxv_truth(zxv_method0(layer, "supportsTransparency"));
    float dim = clear ? 1 : own[3], fade = clear ? own[3] : 1;
    d.color = map_float_color(base[0] * (own[0] * dim), base[1] * (own[1] * dim),
                              base[2] * (own[2] * dim), base[3] * (opacity * fade));
  } else {
    d.color = map_float_color(base[0] * own[0], base[1] * own[1], base[2] * own[2],
                              cached ? opacity * own[3] : base[3] * own[3] * opacity);
  }
  float px = map_ask(layer, "getParallaxX") - 1,
        py = map_ask(layer, "getParallaxY") - 1;
  if (image) {
    d.x = map_ask(layer, "getX") * d.unit - d.view.x * px;
    d.y = map_ask(layer, "getY") * d.unit - d.view.y * py;
  } else {
    /* Offsets in Tiled go down. */
    d.x = map_ask(layer, "getRenderOffsetX") * d.unit - d.view.x * px;
    d.y = -map_ask(layer, "getRenderOffsetY") * d.unit - d.view.y * py;
  }
  return d;
}

/* Corners go from the lower left one, clockwise. */
static void map_quad(const MapDraw *d, zx_value texture, const float *box, float *u,
                     float *v) {
  static const int right[] = {0, 0, 1, 1}, up[] = {0, 1, 1, 0};
  for (int i = 0; i < 4; i++) {
    zxv_set(d->vertices, zxv_number(i * 5), zxv_number(box[right[i] ? 2 : 0]));
    zxv_set(d->vertices, zxv_number(i * 5 + 1), zxv_number(box[up[i] ? 3 : 1]));
    zxv_set(d->vertices, zxv_number(i * 5 + 2), d->color);
    zxv_set(d->vertices, zxv_number(i * 5 + 3), zxv_number(u[i]));
    zxv_set(d->vertices, zxv_number(i * 5 + 4), zxv_number(v[i]));
  }
  gdx_invoke(d->target, d->kind == DRAW_CACHED ? "add" : "draw",
             zxv_list(texture, d->vertices, zxv_number(0), zxv_number(20)));
}

static void map_swap(float *values, int a, int b) {
  float held = values[a];
  values[a] = values[b];
  values[b] = held;
}

/* Every corner takes the value of the corner that is STEPS further. */
static void map_turn(float *values, int steps) {
  float old[4];
  memcpy(old, values, sizeof old);
  for (int i = 0; i < 4; i++) {
    values[i] = old[(i + steps) % 4];
  }
}

static void map_region_uv(zx_value region, float *u, float *v) {
  float left = map_ask(region, "getU"), right = map_ask(region, "getU2"),
        low = map_ask(region, "getV2"), high = map_ask(region, "getV");
  u[0] = u[1] = left;
  u[2] = u[3] = right;
  v[0] = v[3] = low;
  v[1] = v[2] = high;
}

/* The tile of a cell with its lower left corner at X, Y. */
static void map_draw_cell(const MapDraw *d, zx_value cell, float x, float y) {
  if (file_absent(cell)) {
    return;
  }
  zx_value tile = zxv_method0(cell, "getTile");
  if (file_absent(tile) ||
      (d->kind == DRAW_HEXAGONAL &&
       zxv_truth(zxv_get(
           tile,
           gdx_marker(zxv_string(MAP_PACKAGE "tiled.tiles.AnimatedTiledMapTile")))))) {
    return;
  }
  zx_value region = map_need(zxv_method0(tile, "getTextureRegion")),
           texture = zxv_method0(region, "getTexture");
  float box[4], u[4], v[4];
  box[0] = x + map_ask(tile, "getOffsetX") * d->unit;
  box[1] = y + map_ask(tile, "getOffsetY") * d->unit;
  if (d->kind != DRAW_ORTHOGONAL && d->kind != DRAW_HEXAGONAL) {
    box[0] += d->x;
    box[1] += d->y;
  }
  box[2] = box[0] + map_ask(region, "getRegionWidth") * d->unit;
  box[3] = box[1] + map_ask(region, "getRegionHeight") * d->unit;
  map_region_uv(region, u, v);
  if (d->kind == DRAW_CACHED) {
    float dx = 0.5f / map_ask(texture, "getWidth"),
          dy = 0.5f / map_ask(texture, "getHeight");
    u[0] = u[1] = u[0] + dx;
    u[2] = u[3] = u[2] - dx;
    v[0] = v[3] = v[0] - dy;
    v[1] = v[2] = v[1] + dy;
  }
  if (zxv_truth(zxv_method0(cell, "getFlipHorizontally"))) {
    map_swap(u, 0, 2);
    map_swap(u, 1, 3);
  }
  if (zxv_truth(zxv_method0(cell, "getFlipVertically"))) {
    map_swap(v, 0, 2);
    map_swap(v, 1, 3);
  }
  int turns = map_ask(cell, "getRotation");
  if (turns == 2 || (d->kind != DRAW_HEXAGONAL && (turns == 1 || turns == 3))) {
    map_turn(u, turns);
    map_turn(v, turns);
  }
  map_quad(d, texture, box, u, v);
}

static zx_value map_cell_of(const MapDraw *d, int x, int y) {
  return zxv_method2(d->layer, "getCell", zxv_number(x), zxv_number(y));
}

static void map_orthogonal(MapDraw *d) {
  int cached = d->kind == DRAW_CACHED;
  int across = map_ask(d->layer, "getWidth"), tall = map_ask(d->layer, "getHeight");
  float width = map_ask(d->layer, "getTileWidth") * d->unit,
        height = map_ask(d->layer, "getTileHeight") * d->unit;
  MapArea area = cached ? map_area(u_get(d->self, "cacheBounds")) : d->view;
  int left = map_from((area.x - d->x) / width),
      right = map_until(across, (area.x + area.width + width - d->x) / width),
      low = map_from((area.y - d->y) / height),
      high = map_until(tall, (area.y + area.height + height - d->y) / height);
  if (cached) {
    u_set(d->self, "_more",
          zxv_list(zxv_boolean(left > 0), zxv_boolean(low > 0),
                   zxv_boolean(right < across), zxv_boolean(high < tall)));
    for (int row = high; row >= low; row--) {
      for (int column = left; column < right; column++) {
        map_draw_cell(d, map_cell_of(d, column, row), column * width, row * height);
      }
    }
    return;
  }
  /* The place of a tile is a running sum, as in libGDX. */
  float y = high * height + d->y, start = left * width + d->x;
  for (int row = high; row >= low; row--) {
    float x = start;
    for (int column = left; column < right; column++) {
      map_draw_cell(d, map_cell_of(d, column, row), x, y);
      x += width;
    }
    y -= height;
  }
}

static float map_iso(zx_value inverse, float x, float y, const char *axis) {
  zx_value point = zxv_call3(zxv_import("./vector3.c", "Vector3"), zxv_number(x),
                             zxv_number(y), zxv_number(0));
  zxv_method1(point, "mul", inverse);
  return u_num(point, axis);
}

static zx_value map_iso_inverse(void) {
  zx_value matrix = zxv_call0(zxv_import("./math.c", "Matrix4"));
  float across = (float)(sqrt(2.0) / 2.0), up = (float)(sqrt(2.0) / 4.0);
  zxv_method3(matrix, "scale", zxv_number(across), zxv_number(up), zxv_number(1));
  gdx_invoke(matrix, "rotate",
             zxv_list(zxv_number(0), zxv_number(0), zxv_number(1), zxv_number(-45)));
  return zxv_method0(matrix, "inv");
}

static void map_isometric(MapDraw *d) {
  float width = map_ask(d->layer, "getTileWidth") * d->unit,
        height = map_ask(d->layer, "getTileHeight") * d->unit;
  float across = width * 0.5f, up = height * 0.5f;
  float left = d->view.x - d->x, right = d->view.x + d->view.width - d->x,
        low = d->view.y - d->y, high = d->view.y + d->view.height - d->y;
  zx_value inverse = u_get(d->self, "_inverse");
  int row1 = map_whole(map_iso(inverse, left, low, "y") / width) - 2,
      row2 = map_whole(map_iso(inverse, right, high, "y") / width) + 2,
      column1 = map_whole(map_iso(inverse, left, high, "x") / width) - 2,
      column2 = map_whole(map_iso(inverse, right, low, "x") / width) + 2;
  for (int row = row2; row >= row1; row--) {
    for (int column = column1; column <= column2; column++) {
      map_draw_cell(d, map_cell_of(d, column, row), column * across + row * across,
                    row * up - column * up);
    }
  }
}

static void map_staggered(MapDraw *d) {
  int across = map_ask(d->layer, "getWidth"), tall = map_ask(d->layer, "getHeight");
  float width = map_ask(d->layer, "getTileWidth") * d->unit,
        height = map_ask(d->layer, "getTileHeight") * d->unit;
  float half = width * 0.5f, step = height * 0.5f;
  int left = map_from((d->view.x - half - d->x) / width),
      right =
          map_until(across, (d->view.x + d->view.width + width + half - d->x) / width),
      low = map_from((d->view.y - height - d->y) / height),
      high = map_until(tall, (d->view.y + d->view.height + height - d->y) / step);
  for (int y = high - 1; y >= low; y--) {
    float shift = y % 2 == 1 ? half : 0;
    for (int x = right - 1; x >= left; x--) {
      map_draw_cell(d, map_cell_of(d, x, y), x * width - shift, y * step);
    }
  }
}

static void map_hexagonal(MapDraw *d) {
  int across = map_ask(d->layer, "getWidth"), tall = map_ask(d->layer, "getHeight");
  int even = zxv_truth(u_get(d->self, "_even"));
  float width = map_ask(d->layer, "getTileWidth") * d->unit,
        height = map_ask(d->layer, "getTileHeight") * d->unit,
        side = (float)u_num(d->self, "_side") * d->unit;
  MapArea view = d->view;
  if (zxv_truth(u_get(d->self, "_axisX"))) {
    float lower = (width - side) / 2, upper = (width + side) / 2, half = height * 0.5f;
    int low = map_from((view.y - half - d->y) / height),
        high = map_until(tall, (view.y + view.height + height - d->y) / height),
        left = map_from((view.x - lower - d->x) / upper),
        right = map_until(across, (view.x + view.width + upper - d->x) / upper);
    int late = even == (left % 2 == 0);
    for (int row = high - 1; row >= low; row--) {
      for (int column = left + late; column < right; column += 2) {
        map_draw_cell(d, map_cell_of(d, column, row), upper * column + d->x,
                      half + height * row + d->y);
      }
      for (int column = left + !late; column < right; column += 2) {
        map_draw_cell(d, map_cell_of(d, column, row), upper * column + d->x,
                      height * row + d->y);
      }
    }
    return;
  }
  float lower = (height - side) / 2, upper = (height + side) / 2, half = width * 0.5f;
  int low = map_from((view.y - lower - d->y) / upper),
      high = map_until(tall, (view.y + view.height + upper - d->y) / upper),
      left = map_from((view.x - half - d->x) / width),
      right = map_until(across, (view.x + view.width + width - d->x) / width);
  for (int row = high - 1; row >= low; row--) {
    float shift = (row % 2 == 0) == even ? half : 0;
    for (int column = left; column < right; column++) {
      map_draw_cell(d, map_cell_of(d, column, row), width * column + shift + d->x,
                    upper * row + d->y);
    }
  }
}

static float map_property(zx_value self, const char *name) {
  zx_value properties = zxv_method0(map_need(u_get(self, "map")), "getProperties");
  return map_num(map_need(zxv_method1(properties, "get", zxv_string(name))));
}

/* Where a picture layer goes, which depends on where the tiles start. */
static void map_shift_image(MapDraw *d) {
  if (d->kind == DRAW_STAGGERED) {
    d->x -= map_property(d->self, "tilewidth") * 0.5f * d->unit;
    return;
  }
  if (d->kind != DRAW_ISOMETRIC && d->kind != DRAW_HEXAGONAL) {
    return;
  }
  float tile = map_property(d->self, "tileheight"),
        rows = map_property(d->self, "height"), total = rows * tile * d->unit;
  if (d->kind == DRAW_ISOMETRIC) {
    d->y = d->y - total * 0.5f + tile * 0.5f * d->unit;
  } else if (zxv_truth(u_get(d->self, "_axisX"))) {
    d->y += tile * d->unit * 0.5f;
  } else {
    float side = u_num(d->self, "_side");
    d->y += -(total - (rows * tile * (3.0f / 4.0f) + side * 0.5f) * d->unit);
  }
}

static void map_image_layer(MapDraw *d) {
  zx_value region = zxv_method0(d->layer, "getTextureRegion");
  if (file_absent(region)) {
    return;
  }
  map_shift_image(d);
  int cached = d->kind == DRAW_CACHED,
      across = zxv_truth(zxv_method0(d->layer, "isRepeatX")),
      down = zxv_truth(zxv_method0(d->layer, "isRepeatY"));
  float x2 = d->x + map_ask(region, "getRegionWidth") * d->unit,
        y2 = d->y + map_ask(region, "getRegionHeight") * d->unit;
  MapArea image = {d->x, d->y, x2 - d->x, y2 - d->y},
          area = cached ? map_area(u_get(d->self, "cacheBounds")) : d->view;
  zx_value texture = zxv_method0(region, "getTexture");
  float u[4], v[4];
  map_region_uv(region, u, v);
  if (!across && !down) {
    float box[] = {d->x, d->y, x2, y2};
    if (cached || map_seen(area, image)) {
      map_quad(d, texture, box, u, v);
    }
    return;
  }
  int columns = across ? (int)ceil(area.width / image.width + 4) : 0,
      rows = down ? (int)ceil(area.height / image.height + 4) : 0;
  float left = area.x - fmodf(area.x, image.width),
        low = area.y - fmodf(area.y, image.height);
  for (int i = 0; i <= columns; i++) {
    for (int j = 0; j <= rows; j++) {
      float box[] = {d->x, d->y, x2, y2};
      if (across) {
        box[0] = left + (i - 2) * image.width + fmodf(d->x, image.width);
        box[2] = box[0] + image.width;
      }
      if (down) {
        box[1] = low + (j - 2) * image.height + fmodf(d->y, image.height);
        box[3] = box[1] + image.height;
      }
      MapArea at = {box[0], box[1], box[2] - box[0], box[3] - box[1]};
      if (cached || map_seen(area, at)) {
        map_quad(d, texture, box, u, v);
      }
    }
  }
}
#endif
