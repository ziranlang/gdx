#ifndef GDX_BITMAP_FONT_H
#define GDX_BITMAP_FONT_H

#define BITMAP_NAME "com.badlogic.gdx.graphics.g2d.BitmapFont"
#define FONT_CACHE_NAME BITMAP_NAME "Cache"
#define DISTANCE_NAME "com.badlogic.gdx.graphics.g2d.DistanceFieldFont"

static zx_value bitmap_region(zx_value data, zx_value args) {
  zx_value glyph = u_at(args, 0), region = u_at(args, 1);
  if (u_is_null(region) || u_is_null(glyph)) {
    record_null();
  }
  zx_value tex = zxv_method0(region, "getTexture");
  if (u_is_null(tex)) {
    record_null();
  }
  float iw = 1.0f / (float)u_value_number(zxv_method0(tex, "getWidth"));
  float ih = 1.0f / (float)u_value_number(zxv_method0(tex, "getHeight"));
  float u = u_value_number(zxv_method0(region, "getU")),
        v = u_value_number(zxv_method0(region, "getV"));
  float x = u_num(glyph, "srcX"), y = u_num(glyph, "srcY");
  float right = gdx_i32(u_num(glyph, "srcX") + u_num(glyph, "width"));
  float bottom = gdx_i32(u_num(glyph, "srcY") + u_num(glyph, "height"));
  if (!u_is_undefined(u_get(region, "packedHeight"))) {
    float left = u_num(region, "offsetX"), top = u_num(region, "originalHeight") -
                                                 u_num(region, "packedHeight") -
                                                 u_num(region, "offsetY");
    if (left > 0) {
      float w = u_value_number(zxv_method0(region, "getRegionWidth"));
      x -= left;
      right -= left;
      if (x < 0) {
        u_number(glyph, "width", u_num(glyph, "width") + x);
        u_number(glyph, "xoffset", u_num(glyph, "xoffset") - x);
        x = 0;
      }
      if (right > w) {
        u_number(glyph, "width", u_num(glyph, "width") - (right - w));
        right = w;
      }
    }
    if (top > 0) {
      float h = u_value_number(zxv_method0(region, "getRegionHeight"));
      y -= top;
      bottom -= top;
      if (y < 0) {
        u_number(glyph, "height", fmax(0, u_num(glyph, "height") + y));
        y = 0;
      }
      if (bottom > h) {
        u_number(glyph, "height", u_num(glyph, "height") - (bottom - h));
        u_number(glyph, "yoffset", u_num(glyph, "yoffset") + bottom - h);
        bottom = h;
      }
    }
  }
  int flip = zxv_truth(u_get(data, "flipped"));
  u_number(glyph, "u", u + x * iw);
  u_number(glyph, "u2", u + right * iw);
  u_number(glyph, flip ? "v" : "v2", v + y * ih);
  u_number(glyph, flip ? "v2" : "v", v + bottom * ih);
  return zxv_undefined();
}

static void bitmap_fixed(zx_value data, zx_value text) {
  if (u_is_null(text)) {
    record_null();
  }
  int max = 0;
  for (int pass = 0; pass < 2; pass++) {
    for (int i = 0; i < zxv_length(text); i++) {
      zx_value glyph = font_glyph(data, zxv_char_code(text, i), 0, zxv_null());
      if (u_is_null(glyph)) {
        continue;
      }
      int advance = u_num(glyph, "xadvance");
      if (!pass) {
        if (advance > max) {
          max = advance;
        }
        continue;
      }
      u_number(glyph, "xoffset",
               u_num(glyph, "xoffset") + gdx_i32((double)max - advance) / 2);
      u_number(glyph, "xadvance", max);
      u_set(glyph, "kerning", zxv_null());
      u_set(glyph, "fixedWidth", zxv_boolean(1));
    }
  }
}

static zx_value cache_page(zx_value pages, int index) {
  if (index < 0 || index >= zxv_length(pages)) {
    font_error("ArrayIndexOutOfBoundsException", "Invalid font page");
  }
  return u_at(pages, index);
}

static void cache_grow(zx_value self) {
  zx_value pages = u_get(self, "_pages"),
           regions = u_get(u_get(self, "_font"), "_regions");
  while (zxv_length(pages) < u_num(regions, "size")) {
    u_push(pages, zxv_record("vertices", zxv_null(), "used", zxv_number(0), "indices",
                             zxv_array()));
  }
}

static void cache_clear(zx_value self) {
  u_number(self, "_x", 0);
  u_number(self, "_y", 0);
  u_number(self, "_count", 0);
  zx_value used = u_get(self, "_owned"), available = u_get(self, "_free");
  for (int i = 0; i < zxv_length(used); i++) {
    zx_value layout = u_at(used, i);
    glyph_layout_reset(layout, zxv_array());
    u_push(available, layout);
  }
  u_set(self, "_owned", zxv_array());
  zxv_method0(u_get(self, "_layouts"), "clear");
  zx_value pages = u_get(self, "_pages");
  for (int i = 0; i < zxv_length(pages); i++) {
    zx_value p = u_at(pages, i);
    u_number(p, "used", 0);
    u_set(p, "indices", zxv_array());
  }
}

/* Grow each backing array exactly once per layout. getVertices exposes its
 * identity, including unused capacity left by clear(). */
static void cache_reserve(zx_value pages, zx_value layout) {
  int count = zxv_length(pages);
  zx_value runs = u_get(layout, "runs");
  for (int i = 0; i < count; i++) {
    u_number(u_at(pages, i), "extra", 0);
  }
  if (count == 1) {
    u_set(u_at(pages, 0), "extra", u_get(layout, "glyphCount"));
  } else {
    for (int i = 0; i < u_num(runs, "size"); i++) {
      zx_value glyphs = u_get(u_at(u_get(runs, "items"), i), "glyphs");
      for (int j = 0; j < u_num(glyphs, "size"); j++) {
        zx_value glyph = u_at(u_get(glyphs, "items"), j);
        zx_value p = cache_page(pages, u_num(glyph, "page"));
        u_number(p, "extra", u_num(p, "extra") + 1);
      }
    }
  }
  for (int i = 0; i < count; i++) {
    zx_value p = u_at(pages, i), old = u_get(p, "vertices");
    int used = u_num(p, "used");
    double need = used + 20 * u_num(p, "extra");
    if (need < 0 || need > 2147483647) {
      font_error("NegativeArraySizeException", "Invalid glyph count");
    }
    if (!u_is_null(old) && zxv_length(old) >= need) {
      continue;
    }
    zx_value vertices = glyph_array((int)need, zxv_number(0));
    for (int j = 0; j < used; j++) {
      zxv_set(vertices, zxv_number(j), u_at(old, j));
    }
    u_set(p, "vertices", vertices);
  }
}

static float cache_round(float n) {
  if (isnan(n)) {
    return 0;
  }
  if (n >= 2147483647.0) {
    return (float)2147483647;
  }
  if (n <= -2147483648.0) {
    return -2147483648.0f;
  }
  return (float)floor((double)n + 0.5);
}

static void cache_quad(zx_value self, zx_value p, zx_value glyph, float x, float y,
                       zx_value color) {
  zx_value data = u_get(u_get(self, "_font"), "_data"), vertices = u_get(p, "vertices");
  float sx = u_num(data, "scaleX"), sy = u_num(data, "scaleY");
  x += (float)u_num(glyph, "xoffset") * sx;
  y += (float)u_num(glyph, "yoffset") * sy;
  float w = (float)u_num(glyph, "width") * sx, h = (float)u_num(glyph, "height") * sy;
  if (zxv_truth(u_get(self, "_integer"))) {
    x = cache_round(x);
    y = cache_round(y);
    w = cache_round(w);
    h = cache_round(h);
  }
  int at = u_num(p, "used");
  if (at > zxv_length(vertices) - 20) {
    font_error("ArrayIndexOutOfBoundsException", "Insufficient vertex capacity");
  }
  if (zxv_length(u_get(self, "_pages")) > 1) {
    u_push(u_get(p, "indices"), u_get(self, "_count"));
    u_number(self, "_count", u_num(self, "_count") + 1);
  }
  for (int i = 0; i < 4; i++) {
    int right = i >= 2, top = i == 1 || i == 2;
    zxv_set(vertices, zxv_number(at++), zxv_number(right ? x + w : x));
    zxv_set(vertices, zxv_number(at++), zxv_number(top ? y + h : y));
    zxv_set(vertices, zxv_number(at++), color);
    zxv_set(vertices, zxv_number(at++), u_get(glyph, right ? "u2" : "u"));
    zxv_set(vertices, zxv_number(at++), u_get(glyph, top ? "v2" : "v"));
  }
  u_number(p, "used", at);
}

/* Layout color offsets index the full run sequence. Vertices are stored in
 * page order, so tinting walks the original runs with a cursor per page. */
static void cache_visit(zx_value self, zx_value layout, float x, float y,
                        zx_value tint) {
  zx_value runs = u_get(layout, "runs"), pages = u_get(self, "_pages"),
           colors = u_get(layout, "colors");
  int n = u_num(runs, "size"), recolor = !u_is_null(tint);
  if (!n) {
    return;
  }
  if (!recolor) {
    cache_grow(self);
    zxv_method1(u_get(self, "_layouts"), "add", layout);
    cache_reserve(pages, layout);
    y += (float)u_num(u_get(u_get(self, "_font"), "_data"), "ascent");
  }
  int next = 0, index = 0, offset = 0;
  zx_value packed = zxv_number(0), color = zxv_import("./color.c", "Color");
  for (int i = 0; i < n; i++) {
    zx_value run = u_at(u_get(runs, "items"), i), glyphs = u_get(run, "glyphs"),
             advances = u_get(u_get(run, "xAdvances"), "items");
    float gx = x + (float)u_num(run, "x"), gy = y + (float)u_num(run, "y");
    for (int j = 0; j < u_num(glyphs, "size"); j++) {
      if (index++ == next) {
        zx_value bits = zxv_method1(colors, "get", zxv_number(++offset));
        if (recolor) {
          zx_value temp = zxv_call0(color);
          zxv_method2(color, "abgr8888ToColor", temp, bits);
          zxv_method1(temp, "mul", tint);
          packed = zxv_method0(temp, "toFloatBits");
        } else {
          packed = color_float_bits((uint32_t)gdx_i32(u_value_number(bits)));
        }
        next = ++offset < u_num(colors, "size") ? u_int(u_get(colors, "items"), offset)
                                                : -1;
      }
      zx_value glyph = u_at(u_get(glyphs, "items"), j);
      if (u_is_null(glyph)) {
        record_null();
      }
      zx_value p = cache_page(pages, u_num(glyph, "page"));
      if (recolor) {
        int at = u_num(p, "cursor");
        u_number(p, "cursor", at + 20);
        for (int k = 2; k < 20; k += 5) {
          zxv_set(u_get(p, "vertices"), zxv_number(at + k), packed);
        }
      } else {
        gx += (float)u_at_number(advances, j);
        cache_quad(self, p, glyph, gx, gy, packed);
      }
    }
  }
  if (!recolor) {
    u_set(self, "_tint", u_get(color, "WHITE_FLOAT_BITS"));
  }
}

static void cache_translate(zx_value self, float dx, float dy) {
  if (!dx && !dy) {
    return;
  }
  if (zxv_truth(u_get(self, "_integer"))) {
    dx = cache_round(dx);
    dy = cache_round(dy);
  }
  u_number(self, "_x", (float)u_num(self, "_x") + dx);
  u_number(self, "_y", (float)u_num(self, "_y") + dy);
  zx_value pages = u_get(self, "_pages");
  for (int i = 0; i < zxv_length(pages); i++) {
    zx_value page = u_at(pages, i), v = u_get(page, "vertices");
    int end = u_num(page, "used");
    for (int j = 0; j < end; j += 5) {
      zxv_set(v, zxv_number(j), zxv_number((float)u_at_number(v, j) + dx));
      zxv_set(v, zxv_number(j + 1), zxv_number((float)u_at_number(v, j + 1) + dy));
    }
  }
}

/* Convert a half-open glyph interval to a span of quads on a single page. */
static void cache_span(zx_value page, int multi, int start, int end, int *first,
                       int *last) {
  if (!multi) {
    *first = start;
    *last = end;
    return;
  }
  zx_value indices = u_get(page, "indices");
  int lo = 0, n = zxv_length(indices);
  while (lo < n && u_int(indices, lo) < start) {
    lo++;
  }
  int hi = lo;
  while (hi < n && u_int(indices, hi) < end) {
    hi++;
  }
  *first = lo;
  *last = hi;
}

static void cache_colors(zx_value self, zx_value args, int alpha) {
  zx_value pages = u_get(self, "_pages"), first = u_at(args, 0), packed = first;
  int n = zxv_length(args), multi = zxv_length(pages) > 1;
  uint32_t high = 0;
  if (alpha) {
    high = (uint32_t)gdx_i32(254.0f * (float)u_value_number(first)) << 24;
  } else if (n == 4) {
    packed = gdx_invoke(zxv_import("./color.c", "Color"), "toFloatBits", args);
  } else if (!zxv_is_number(first)) {
    packed = zxv_method0(first, "toFloatBits");
  }
  for (int i = 0; i < zxv_length(pages); i++) {
    zx_value p = u_at(pages, i), v = u_get(p, "vertices");
    int lo = 0, hi = (int)u_num(p, "used") / 20;
    if (n == 3) {
      cache_span(p, multi, u_int(args, 1), u_int(args, 2), &lo, &hi);
      if (hi > u_num(p, "used") / 20) {
        hi = (int)u_num(p, "used") / 20;
      }
      if (lo < 0 && lo < hi) {
        font_error("ArrayIndexOutOfBoundsException", "Invalid glyph start");
      }
    }
    for (int j = lo * 20 + 2; j < hi * 20; j += 5) {
      if (alpha) {
        packed =
            color_float_bits((gdx_float_bits(u_at_number(v, j)) & 0xffffffu) | high);
      }
      zxv_set(v, zxv_number(j), packed);
    }
  }
}

/* Tells the shader of a distance field font how blurred the edges are. */
static void cache_smooth(zx_value batch, float smoothing) {
  zxv_method0(batch, "flush");
  zxv_method2(zxv_method0(batch, "getShader"), "setUniformf", zxv_string("u_smoothing"),
              zxv_number(smoothing));
}

static void cache_draw(zx_value self, zx_value args) {
  zx_value font = u_get(self, "_font"), smoothing = u_get(font, "_smoothing");
  zx_value batch = u_at(args, 0), pages = u_get(self, "_pages"),
           regions = u_get(u_get(self, "_font"), "_regions"),
           color = u_get(self, "_color");
  int n = zxv_length(args), multi = zxv_length(pages) > 1;
  int modulate = n == 2 && u_at_number(args, 1) != 1;
  float old = u_num(color, "a");
  if (modulate) {
    u_number(color, "a", old * (float)u_at_number(args, 1));
    cache_colors(self, zxv_list(color), 0);
  }
  if (!u_is_undefined(smoothing)) {
    cache_smooth(batch, (float)zxv_as_number(smoothing) *
                            (float)u_num(u_get(font, "_data"), "scaleX"));
  }
  for (int i = 0; i < zxv_length(pages); i++) {
    zx_value page = u_at(pages, i);
    int lo = 0, hi = (int)u_num(page, "used") / 20;
    if (n == 3) {
      cache_span(page, multi, u_int(args, 1), u_int(args, 2), &lo, &hi);
    }
    if (lo == hi && (multi || n != 3)) {
      continue;
    }
    zx_value region = zxv_method1(regions, "get", zxv_number(i));
    zxv_call_receiver(u_get(batch, "draw"), batch,
                      zxv_list(zxv_method0(region, "getTexture"),
                               u_get(page, "vertices"),
                               zxv_number(gdx_i32((double)lo * 20)),
                               zxv_number(gdx_i32(((double)hi - lo) * 20))));
  }
  if (!u_is_undefined(smoothing)) {
    cache_smooth(batch, 0);
  }
  if (modulate) {
    u_number(color, "a", old);
    cache_colors(self, zxv_list(color), 0);
  }
}

static zx_value cache_text(zx_value self, zx_value args) {
  zx_value text = u_at(args, 0), layout = text;
  if (u_is_null(text)) {
    record_null();
  }
  int string = zxv_is_string(text);
  if (string) {
    zx_value available = u_get(self, "_free");
    layout = zxv_length(available) ? zxv_method0(available, "pop")
                                   : glyph_layout_new(zxv_null(), zxv_array());
    u_push(u_get(self, "_owned"), layout);
    int n = zxv_length(args), ranged = n >= 8, at = ranged ? 5 : 3;
    zx_value params = zxv_list(
        u_get(self, "_font"), text, ranged ? u_at(args, 3) : zxv_number(0),
        ranged ? u_at(args, 4) : zxv_number(zxv_length(text)), u_get(self, "_color"));
    u_push(params, n == 3 ? zxv_number(0) : u_at(args, at));
    u_push(params, n == 3 ? zxv_number(8) : u_at(args, at + 1));
    u_push(params, n == 3 ? zxv_boolean(0) : u_at(args, at + 2));
    u_push(params, n == 9 ? u_at(args, 8) : zxv_null());
    glyph_set_text(layout, params);
  }
  cache_visit(self, layout, u_at_number(args, 1), u_at_number(args, 2), zxv_null());
  return string ? layout : zxv_undefined();
}

enum {
  FC_FONT,
  FC_INTEGER,
  FC_USE,
  FC_COUNT,
  FC_VERTICES,
  FC_SIZE,
  FC_LAYOUTS,
  FC_X,
  FC_Y,
  FC_POSITION,
  FC_MOVE,
  FC_COLOR,
  FC_SET_COLOR,
  FC_COLORS,
  FC_ALPHA,
  FC_TINT,
  FC_CLEAR,
  FC_SET,
  FC_ADD,
  FC_DRAW
};

static zx_value cache_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           pages = u_get(self, "_pages");
  int op = u_int(binding, 1);
  switch (op) {
  case FC_FONT:
    return u_get(self, "_font");
  case FC_INTEGER:
    return u_get(self, "_integer");
  case FC_USE:
    u_set(self, "_integer", first);
    break;
  case FC_COUNT:
    return zxv_number(zxv_length(pages));
  case FC_VERTICES:
  case FC_SIZE:
    return u_get(cache_page(pages, zxv_length(args) ? u_int(args, 0) : 0),
                 op == FC_SIZE ? "used" : "vertices");
  case FC_LAYOUTS:
    return u_get(self, "_layouts");
  case FC_X:
  case FC_Y:
    return u_get(self, op == FC_X ? "_x" : "_y");
  case FC_POSITION:
  case FC_MOVE: {
    float dx = u_at_number(args, 0), dy = u_at_number(args, 1);
    if (op == FC_POSITION) {
      dx -= (float)u_num(self, "_x");
      dy -= (float)u_num(self, "_y");
    }
    cache_translate(self, dx, dy);
    break;
  }
  case FC_COLOR:
    return u_get(self, "_color");
  case FC_SET_COLOR:
    gdx_invoke(u_get(self, "_color"), "set", args);
    break;
  case FC_COLORS:
  case FC_ALPHA:
    cache_colors(self, args, op == FC_ALPHA);
    break;
  case FC_TINT: {
    zx_value tint = zxv_method0(first, "toFloatBits");
    if (u_num(self, "_tint") == u_value_number(tint)) {
      break;
    }
    u_set(self, "_tint", tint);
    for (int i = 0; i < zxv_length(pages); i++) {
      u_number(u_at(pages, i), "cursor", 0);
    }
    zx_value layouts = u_get(self, "_layouts");
    for (int i = 0; i < u_num(layouts, "size"); i++) {
      cache_visit(self, u_at(u_get(layouts, "items"), i), 0, 0, first);
    }
    break;
  }
  case FC_CLEAR:
    cache_clear(self);
    break;
  case FC_SET:
  case FC_ADD:
    if (op == FC_SET) {
      cache_clear(self);
    }
    return cache_text(self, args);
  case FC_DRAW:
    cache_draw(self, args);
    break;
  }
  return zxv_undefined();
}

static zx_value font_cache_new(zx_value context, zx_value args) {
  zx_value self = zxv_object(), font = u_at(args, 0);
  if (u_is_null(font)) {
    record_null();
  }
  u_set(self, "_font", font);
  u_set(self, "_integer",
        u_is_undefined(u_at(args, 1)) ? u_get(font, "_integer") : u_at(args, 1));
  u_set(self, "_pages", zxv_array());
  u_set(self, "_layouts", model_list(1));
  u_set(self, "_color",
        record_color(
            zxv_list(zxv_number(1), zxv_number(1), zxv_number(1), zxv_number(1))));
  u_set(self, "_free", zxv_array());
  u_set(self, "_owned", zxv_array());
  u_number(self, "_tint", 0);
  cache_grow(self);
  cache_clear(self);
  if (!zxv_length(u_get(self, "_pages"))) {
    font_error("IllegalArgumentException",
               "The specified font must contain at least one texture page.");
  }

  zx_value methods;
  if (gdx_class(self, "font_cache", 0, &methods)) {
    static const char *const names[] = {"getFont",
                                        "usesIntegerPositions",
                                        "setUseIntegerPositions",
                                        "getPageCount",
                                        "getVertices",
                                        "getVertexCount",
                                        "getLayouts",
                                        "getX",
                                        "getY",
                                        "setPosition",
                                        "translate",
                                        "getColor",
                                        "setColor",
                                        "setColors",
                                        "setAlphas",
                                        "tint",
                                        "clear",
                                        "setText",
                                        "addText",
                                        "draw"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], cache_method, i, 0);
    }
    gdx_identify(methods, FONT_CACHE_NAME);
  }

  return self;
}

enum {
  BF_DATA,
  BF_REGION,
  BF_REGIONS,
  BF_CACHE,
  BF_NEW,
  BF_INTEGER,
  BF_SET_INTEGER,
  BF_FLIP,
  BF_OWNS,
  BF_SET_OWNS,
  BF_DISPOSE,
  BF_COLOR,
  BF_SET_COLOR,
  BF_FIXED,
  BF_DRAW,
  BF_TEXT,
  BF_METRIC
};

static zx_value bitmap_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), data = u_get(self, "_data"),
           regions = u_get(self, "_regions"), cache = u_get(self, "_cache"),
           first = u_at(args, 0);
  int op = u_int(binding, 1);
  switch (op) {
  case BF_DATA:
    return data;
  case BF_REGION:
    return zxv_length(args) ? zxv_method1(regions, "get", first)
                            : zxv_method0(regions, "first");
  case BF_REGIONS:
    return regions;
  case BF_CACHE:
    return cache;
  case BF_NEW:
    return font_cache_new(zxv_null(), zxv_list(self));
  case BF_INTEGER:
    return u_get(self, "_integer");
  case BF_SET_INTEGER:
    u_set(self, "_integer", first);
    u_set(cache, "_integer", first);
    break;
  case BF_FLIP:
    return u_get(self, "_flipped");
  case BF_OWNS:
    return u_get(self, "_owns");
  case BF_SET_OWNS:
    u_set(self, "_owns", first);
    break;
  case BF_DISPOSE:
    if (zxv_truth(u_get(self, "_owns"))) {
      for (int i = 0; i < u_num(regions, "size"); i++) {
        zxv_method0(zxv_method0(u_at(u_get(regions, "items"), i), "getTexture"),
                    "dispose");
      }
    }
    break;
  case BF_COLOR:
    return u_get(cache, "_color");
  case BF_SET_COLOR:
    gdx_invoke(cache, "setColor", args);
    break;
  case BF_FIXED:
    bitmap_fixed(data, first);
    break;
  case BF_DRAW: {
    cache_clear(cache);
    zx_value result = cache_text(cache, zxv_method1(args, "slice", zxv_number(1)));
    cache_draw(cache, zxv_list(first));
    return result;
  }
  case BF_TEXT:
    return u_is_null(u_get(data, "name")) ? font_identity(self, BITMAP_NAME "@")
                                          : u_get(data, "name");
  default: {
    static const char *const fields[] = {"scaleX",        "scaleY",  "lineHeight",
                                         "spaceXadvance", "xHeight", "capHeight",
                                         "ascent",        "descent"};
    return u_get(data, fields[op - BF_METRIC]);
  }
  }
  return zxv_undefined();
}

static void bitmap_load_glyph(zx_value data, zx_value regions, zx_value glyph) {
  bitmap_region(data,
                zxv_list(glyph, zxv_method1(regions, "get", u_get(glyph, "page"))));
}

static zx_value font_arguments(zx_value args);

/* Distance field fonts look sharp at any size, but only with smooth textures. */
static void font_smooth(zx_value regions) {
  zx_value linear = u_get(zxv_import("./contracts.c", "TextureFilter"), "Linear");
  for (int i = 0; i < u_num(regions, "size"); i++) {
    zx_value texture =
        zxv_method0(zxv_method1(regions, "get", zxv_number(i)), "getTexture");
    zxv_method2(texture, "setFilter", linear, linear);
  }
}

static zx_value font_smoothing(zx_value binding, zx_value args) {
  if (!zxv_truth(u_at(binding, 1))) {
    return u_get(u_at(binding, 0), "_smoothing");
  }
  u_number(u_at(binding, 0), "_smoothing", (float)u_at_number(args, 0));
  return zxv_undefined();
}

static zx_value bitmap_new(zx_value context, zx_value args) {
  int distance = zxv_truth(context);
  args = font_arguments(args);
  zx_value self = zxv_object(), data = u_at(args, 0), regions = u_at(args, 1);
  u_set(self, "_data", data);
  u_set(self, "_regions", regions);
  u_set(self, "_flipped", u_get(data, "flipped"));
  u_set(self, "_integer", u_at(args, 2));
  u_set(self, "_owns", u_at(args, 3));
  u_set(self, "_cache", font_cache_new(zxv_null(), zxv_list(self)));
  zx_value pages = u_get(data, "glyphs");
  for (int i = 0; i < zxv_length(pages); i++) {
    zx_value page = u_at(pages, i);
    if (u_is_null(page)) {
      continue;
    }
    for (int j = 0; j < zxv_length(page); j++) {
      zx_value glyph = u_at(page, j);
      if (zxv_value_type(glyph) == ZXV_OBJECT) {
        bitmap_load_glyph(data, regions, glyph);
      }
    }
  }
  zx_value missing = u_get(data, "missingGlyph");
  if (!u_is_null(missing)) {
    bitmap_load_glyph(data, regions, missing);
  }
  if (distance) {
    font_smooth(regions);
    u_number(self, "_smoothing", 0);
  }

  zx_value methods;
  if (gdx_class(self, "bitmap", distance, &methods)) {
    static const char *const names[] = {"getData",
                                        "getRegion",
                                        "getRegions",
                                        "getCache",
                                        "newFontCache",
                                        "usesIntegerPositions",
                                        "setUseIntegerPositions",
                                        "isFlipped",
                                        "ownsTexture",
                                        "setOwnsTexture",
                                        "dispose",
                                        "getColor",
                                        "setColor",
                                        "setFixedWidthGlyphs",
                                        "draw",
                                        "toString",
                                        "getScaleX",
                                        "getScaleY",
                                        "getLineHeight",
                                        "getSpaceXadvance",
                                        "getXHeight",
                                        "getCapHeight",
                                        "getAscent",
                                        "getDescent"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], bitmap_method, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    if (distance) {
      gdx_implement(methods, BITMAP_NAME);
    }
    if (distance) {
      gdx_share(methods, "getDistanceFieldSmoothing", font_smoothing, 0, 0);
      gdx_share(methods, "setDistanceFieldSmoothing", font_smoothing, 1, 0);
    }
    gdx_identify(methods, distance ? DISTANCE_NAME : BITMAP_NAME);
  }

  return self;
}

static zx_value font_shader(zx_value context, zx_value args) {
  zx_value shader = zxv_call2(
      zxv_import("./contracts.c", "ShaderProgram"),
      zxv_string("attribute vec4 a_position;\n"
                 "attribute vec4 a_color;\n"
                 "attribute vec2 a_texCoord0;\n"
                 "uniform mat4 u_projTrans;\n"
                 "varying vec4 v_color;\n"
                 "varying vec2 v_texCoords;\n"
                 "\n"
                 "void main() {\n"
                 "\tv_color = a_color;\n"
                 "\tv_color.a = v_color.a * (255.0/254.0);\n"
                 "\tv_texCoords = a_texCoord0;\n"
                 "\tgl_Position =  u_projTrans * a_position;\n"
                 "}\n"),
      zxv_string("#ifdef GL_ES\n"
                 "\tprecision mediump float;\n"
                 "\tprecision mediump int;\n"
                 "#endif\n"
                 "\n"
                 "uniform sampler2D u_texture;\n"
                 "uniform float u_smoothing;\n"
                 "varying vec4 v_color;\n"
                 "varying vec2 v_texCoords;\n"
                 "\n"
                 "void main() {\n"
                 "\tif (u_smoothing > 0.0) {\n"
                 "\t\tfloat smoothing = 0.25 / u_smoothing;\n"
                 "\t\tfloat distance = texture2D(u_texture, v_texCoords).a;\n"
                 "\t\tfloat alpha = smoothstep(0.5 - smoothing, 0.5 + smoothing, "
                 "distance);\n"
                 "\t\tgl_FragColor = vec4(v_color.rgb, alpha * v_color.a);\n"
                 "\t} else {\n"
                 "\t\tgl_FragColor = v_color * texture2D(u_texture, v_texCoords);\n"
                 "\t}\n"
                 "}\n"));
  if (!zxv_truth(zxv_method0(shader, "isCompiled"))) {
    zxv_throw(
        zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                   zxv_concat(zxv_string("Error compiling distance field shader: "),
                              zxv_method0(shader, "getLog"))));
  }
  return shader;
}

static zx_value distance_class(void) {
  zx_value type = zxv_bind(bitmap_new, zxv_boolean(1));
  u_set(type, "createDistanceFieldShader", zxv_bind(font_shader, zxv_null()));
  return gdx_register(type, DISTANCE_NAME, 0, BITMAP_NAME);
}
#endif
