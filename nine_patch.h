#ifndef GDX_NINE_PATCH_H
#define GDX_NINE_PATCH_H
#define PATCH_CLASS "com.badlogic.gdx.graphics.g2d.NinePatch"

/* Region order is top to bottom. Vertex storage starts with the bottom row. */
static void patch_split(zx_value r, zx_value args, zx_value tiles[]) {
  int left = u_int(args, 1), right = u_int(args, 2), top = u_int(args, 3),
      bottom = u_int(args, 4);
  int w = u_num(r, "regionWidth"), h = u_num(r, "regionHeight");
  int width[] = {left, gdx_i32((double)w - left - right), right};
  int height[] = {top, gdx_i32((double)h - top - bottom), bottom};
  int x[] = {0, left, gdx_i32((double)w - right)},
      y[] = {0, top, gdx_i32((double)h - bottom)};
  int direction = zxv_truth(zxv_method0(r, "isFlipY")) ? -1 : 1;
  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 3; col++) {
      if (width[col] <= 0 || height[row] <= 0) {
        continue;
      }
      int i = (top == 0 && height[1] == 0 ? 1 : row) * 3 +
              (left == 0 && width[1] == 0 ? 1 : col);
      tiles[i] = region_new(zxv_null(),
                            zxv_list(r, zxv_number(x[col]),
                                     zxv_number(gdx_i32((double)direction * y[row])),
                                     zxv_number(width[col]),
                                     zxv_number(direction * height[row])));
    }
  }
}

static void patch_fail(const char *type, const char *message) {
  zxv_throw(zxv_record("name", zxv_string(type), "message", zxv_string(message)));
}

static void patch_validate(zx_value tiles[], float sizes[]) {
  static const int first[] = {0, 2, 6, 0}, step[] = {3, 3, 1, 1}, dim[] = {0, 1, 3, 2};
  static const char *const errors[] = {"Left side patches must have the same width",
                                       "Right side patches must have the same width",
                                       "Bottom side patches must have the same height",
                                       "Top side patches must have the same height"};
  for (int edge = 0; edge < 4; edge++) {
    for (int j = 0; j < 3; j++) {
      zx_value r = tiles[first[edge] + step[edge] * j];
      if (!u_is_null(r) &&
          u_num(r, edge < 2 ? "regionWidth" : "regionHeight") != sizes[dim[edge]]) {
        patch_fail("GdxRuntimeException", errors[edge]);
      }
    }
  }
}

static void patch_load(zx_value self, zx_value tiles[], int validate) {
  zx_value texture = zxv_null(), vertices = zxv_array(), slots = zxv_array();
  static const int across[] = {0, 4, 1}, down[] = {2, 5, 3};
  float sizes[6] = {0};
  for (int row = 2; row >= 0; row--) {
    for (int col = 0; col < 3; col++) {
      int i = row * 3 + col;
      zx_value r = tiles[i];
      if (u_is_null(r)) {
        continue;
      }
      zx_value source = u_get(r, "texture");
      if (!u_is_null(texture) && !zxv_equal(texture, source)) {
        patch_fail("IllegalArgumentException",
                   "All regions must be from the same texture.");
      }
      texture = source;
      if (u_is_null(texture)) {
        contract_error("NullPointerException");
      }
      int a = across[col], b = down[row];
      sizes[a] = fmaxf(sizes[a], u_num(r, "regionWidth"));
      sizes[b] = fmaxf(sizes[b], u_num(r, "regionHeight"));
      float u = u_num(r, "u"), v = u_num(r, "v2"), u2 = u_num(r, "u2"),
            v2 = u_num(r, "v");
      if (zxv_as_number(
              zxv_method0(zxv_method0(texture, "getMagFilter"), "getGLEnum")) == 9729 ||
          zxv_as_number(
              zxv_method0(zxv_method0(texture, "getMinFilter"), "getGLEnum")) == 9729) {
        if (col == 1 && (!u_is_null(tiles[i - 1]) || !u_is_null(tiles[i + 1]))) {
          float inset = .5f / region_extent(r, 0);
          u += inset;
          u2 -= inset;
        }
        if (row == 1 && (!u_is_null(tiles[i - 3]) || !u_is_null(tiles[i + 3]))) {
          float inset = .5f / region_extent(r, 1);
          v -= inset;
          v2 += inset;
        }
      }
      u_push(slots, zxv_number(i));
      for (int j = 0; j < 4; j++) {
        gdx_extend(vertices, zxv_length(vertices) + 3, zxv_number(0));
        u_push(vertices, zxv_number(j < 2 ? u : u2));
        u_push(vertices, zxv_number(j == 0 || j == 3 ? v : v2));
      }
    }
  }
  if (validate) {
    patch_validate(tiles, sizes);
  }
  zx_value dims = zxv_array();
  for (int i = 0; i < 10; i++) {
    u_push(dims, zxv_number(i < 6 ? sizes[i] : -1));
  }
  u_set(self, "_texture", texture);
  u_set(self, "_slots", slots);
  u_set(self, "_vertices", vertices);
  u_set(self, "_dimensions", dims);
}

static zx_value patch_draw(zx_value self, zx_value args) {
  zx_value batch = u_at(args, 0), dims = u_get(self, "_dimensions"),
           slots = u_get(self, "_slots"), vertices = u_get(self, "_vertices");
  int transform = zxv_length(args) == 10;
  float left = u_at_number(dims, 0), right = u_at_number(dims, 1),
        top = u_at_number(dims, 2), bottom = u_at_number(dims, 3);
  float x = u_at_number(args, 1), y = u_at_number(args, 2),
        w = u_at_number(args, transform ? 5 : 3),
        h = u_at_number(args, transform ? 6 : 4);
  float xs[] = {x, x + left, x + w - right}, ys[] = {y + h - top, y + bottom, y};
  float widths[] = {left, w - right - left, right},
        heights[] = {top, h - top - bottom, bottom};
  zx_value tint = zxv_method0(u_get(self, "_color"), "cpy");
  zxv_method1(tint, "mul", zxv_method0(batch, "getColor"));
  zx_value packed = zxv_method0(tint, "toFloatBits");
  float ox = 0, oy = 0, sx = 1, sy = 1, rotation = 0;
  if (transform) {
    ox = x + (float)u_at_number(args, 3);
    oy = y + (float)u_at_number(args, 4);
    sx = u_at_number(args, 7);
    sy = u_at_number(args, 8);
    rotation = u_at_number(args, 9);
  }
  float cs = rotation ? gdx_sin(rotation, 1, 1) : 1,
        sn = rotation ? gdx_sin(rotation, 1, 0) : 0;
  for (int i = 0; i < zxv_length(slots); i++) {
    int slot = u_int(slots, i), row = slot / 3, col = slot % 3;
    for (int j = 0; j < 4; j++) {
      float px = xs[col] + (j >= 2 ? widths[col] : 0),
            py = ys[row] + (j == 1 || j == 2 ? heights[row] : 0);
      if (rotation || sx != 1 || sy != 1) {
        float vx = (px - ox) * sx, vy = (py - oy) * sy;
        px = cs * vx - sn * vy + ox;
        py = sn * vx + cs * vy + oy;
      }
      int offset = i * 20 + j * 5;
      sprite_put(vertices, offset, px);
      sprite_put(vertices, offset + 1, py);
      zxv_set(vertices, zxv_number(offset + 2), packed);
    }
  }
  sprite_submit(batch, u_get(self, "_texture"), vertices);
  return zxv_undefined();
}

static zx_value patch_dimension(zx_value binding, zx_value args) {
  zx_value dims = u_at(binding, 0);
  int index = u_int(binding, 1);
  if (u_int(binding, 2)) {
    sprite_put(dims, index, u_at_number(args, 0));
    return zxv_undefined();
  }
  float value = u_at_number(dims, index);
  return index >= 6 && value == -1 ? u_at(dims, index - 6) : zxv_number(value);
}

static zx_value patch_edit(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), dims = u_get(self, "_dimensions");
  int op = u_int(binding, 1);
  if (op < 2) {
    float a = u_at_number(dims, 2 * op), mid = u_at_number(dims, 4 + op),
          b = u_at_number(dims, 2 * op + 1);
    return zxv_number((float)(a + mid + b));
  }
  if (op == 2) {
    for (int i = 0; i < 4; i++) {
      sprite_put(dims, 6 + i, u_at_number(args, i));
    }
  } else if (op == 3) {
    for (int i = 0; i < 10; i++) {
      float size = u_at_number(dims, i);
      if (i < 6 || size != -1) {
        int axis = i == 2 || i == 3 || i == 5 || i >= 8;
        sprite_put(dims, i, size * (float)u_at_number(args, axis));
      }
    }
  } else {
    zxv_method1(u_get(self, "_color"), "set", u_at(args, 0));
  }
  return zxv_undefined();
}

static zx_value patch_new(zx_value context, zx_value args) {
  zx_value self = zxv_object(), source = u_at(args, 0);
  int count = zxv_length(args), list = zxv_is_array(source) || count == 9;
  zx_value tint =
      zxv_call(zxv_import("./color.c", "Color"),
               zxv_list(zxv_number(1), zxv_number(1), zxv_number(1), zxv_number(1)));
  if (!list && !u_is_null(source) && u_is_function(u_get(source, "getMiddleWidth"))) {
    u_set(self, "_texture", u_get(source, "_texture"));
    u_set(self, "_slots", u_get(source, "_slots"));
    u_set(self, "_dimensions", zxv_method0(u_get(source, "_dimensions"), "slice"));
    u_set(self, "_vertices", zxv_method0(u_get(source, "_vertices"), "slice"));
    zxv_method1(tint, "set", u_get(source, "_color"));
  } else {
    zx_value tiles[9];
    for (int i = 0; i < 9; i++) {
      tiles[i] = zxv_null();
    }
    if (list || (count != 1 && count != 2 && count != 5)) {
      zx_value regions = zxv_is_array(source) ? source : args;
      if (zxv_length(regions) != 9) {
        patch_fail("IllegalArgumentException", "NinePatch needs nine TextureRegions");
      }
      for (int i = 0; i < 9; i++) {
        zx_value tile = u_at(regions, i);
        tiles[i] = u_is_undefined(tile) ? zxv_null() : tile;
      }
    } else {
      if (u_is_null(source) && count == 5) {
        patch_fail("IllegalArgumentException", "region cannot be null.");
      }
      zx_value r = u_is_null(source) || u_is_function(u_get(source, "getRegionWidth"))
                       ? source
                       : region_new(zxv_null(), zxv_list(source));
      if (count == 5) {
        patch_split(r, args, tiles);
      } else {
        tiles[4] = r;
      }
    }
    patch_load(self, tiles, list);
  }
  if (count == 2 && !u_is_undefined(u_at(args, 1))) {
    zxv_method1(tint, "set", u_at(args, 1));
  }
  u_set(self, "_color", tint);
  u_set(self, "getColor", zxv_bind(contract_constant, tint));
  u_set(self, "getTexture", zxv_bind(contract_constant, u_get(self, "_texture")));
  zx_value shared;
  if (gdx_class(self, "patch", 0, &shared)) {
    static const char *const methods[] = {"getTotalWidth", "getTotalHeight",
                                          "setPadding", "scale", "setColor"};
    gdx_share_self(shared, "draw", patch_draw);
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], patch_edit, i, 0);
    }
    gdx_identify(shared, PATCH_CLASS);
  }

  static const char *const getters[] = {
      "getLeftWidth",   "getRightWidth",   "getTopHeight", "getBottomHeight",
      "getMiddleWidth", "getMiddleHeight", "getPadLeft",   "getPadRight",
      "getPadTop",      "getPadBottom"};
  static const char *const setters[] = {
      "setLeftWidth",   "setRightWidth",   "setTopHeight", "setBottomHeight",
      "setMiddleWidth", "setMiddleHeight", "setPadLeft",   "setPadRight",
      "setPadTop",      "setPadBottom"};
  for (int i = 0; i < u_count(getters); i++) {
    u_set(self, getters[i], u_bind(patch_dimension, u_get(self, "_dimensions"), i, 0));
    u_set(self, setters[i], u_bind(patch_dimension, u_get(self, "_dimensions"), i, 1));
  }

  return self;
}
#endif
