#ifndef GDX_GLYPH_LAYOUT_H
#define GDX_GLYPH_LAYOUT_H

/* The same live registry backs Colors and named tags. Initialize it on first
 * access so non-text record users do not need an ObjectMap of colors. */
static zx_value glyph_colors;

static void glyph_colors_reset(zx_value map) {
  static const char *names[] = {
      "CLEAR",     "CLEAR_WHITE", "BLACK",  "WHITE",      "LIGHT_GRAY", "GRAY",
      "DARK_GRAY", "BLUE",        "NAVY",   "ROYAL",      "SLATE",      "SKY",
      "CYAN",      "TEAL",        "GREEN",  "CHARTREUSE", "LIME",       "FOREST",
      "OLIVE",     "YELLOW",      "GOLD",   "GOLDENROD",  "ORANGE",     "BROWN",
      "TAN",       "FIREBRICK",   "RED",    "SCARLET",    "CORAL",      "SALMON",
      "PINK",      "MAGENTA",     "PURPLE", "VIOLET",     "MAROON"};
  zx_value color = zxv_import("./color.c", "Color");
  zxv_method0(map, "clear");
  for (int i = 0; i < u_count(names); i++) {
    zxv_method2(map, "put", zxv_string(names[i]), u_get(color, names[i]));
  }
}

static zx_value glyph_color_map(void) {
  if (u_is_null(glyph_colors)) {
    glyph_colors = zxv_call0(zxv_import("./collections.c", "ObjectMap"));
    glyph_colors_reset(glyph_colors);
  }
  return glyph_colors;
}

static zx_value glyph_color_method(zx_value op, zx_value args) {
  zx_value map = glyph_color_map();
  switch ((int)u_value_number(op)) {
  case 0:
    return map;
  case 1:
    return zxv_method1(map, "get", u_at(args, 0));
  case 2:
    return zxv_method2(map, "put", u_at(args, 0), u_at(args, 1));
  default:
    glyph_colors_reset(map);
    return zxv_undefined();
  }
}

static zx_value glyph_colors_type(void) {
  glyph_colors = zxv_null();
  zx_value type = zxv_object();
  static const char *const names[] = {"getColors", "get", "put", "reset"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(type, names[i], zxv_bind(glyph_color_method, zxv_number(i)));
  }
  return gdx_register(type, "com.badlogic.gdx.graphics.Colors", 0, NULL);
}

static zx_value layout_obtain(void) {
  return zxv_length(glyph_free_runs) ? zxv_method0(glyph_free_runs, "pop")
                                     : glyph_run_new(zxv_null(), zxv_array());
}

static zx_value layout_glyph(zx_value run, int index) {
  return u_at(u_get(u_get(run, "glyphs"), "items"), index);
}

static float layout_width(zx_value data, zx_value glyph) {
  int extent = zxv_truth(u_get(glyph, "fixedWidth"))
                   ? (int)u_num(glyph, "xadvance")
                   : gdx_i32(u_num(glyph, "width") + u_num(glyph, "xoffset"));
  return extent * (float)u_num(data, "scaleX") - (float)u_num(data, "padRight");
}

static void layout_end(zx_value data, zx_value run) {
  int count = u_num(u_get(run, "glyphs"), "size");
  if (!count) {
    return;
  }
  zx_value glyph = layout_glyph(run, count - 1);
  if (!zxv_truth(u_get(glyph, "fixedWidth"))) {
    zxv_set(u_get(u_get(run, "xAdvances"), "items"), zxv_number(count),
            zxv_number(layout_width(data, glyph)));
  }
}

static void layout_copy_range(zx_value dst, zx_value src, int start, int end) {
  zx_value items = u_get(src, "items");
  for (int i = start; i < end; i++) {
    zxv_method1(dst, "add", u_at(items, i));
  }
}

static void layout_truncate(zx_value layout, zx_value data, zx_value run, float target,
                            zx_value suffix) {
  zx_value tail = layout_obtain(), glyphs = u_get(run, "glyphs"),
           adv = u_get(run, "xAdvances");
  int count = u_num(glyphs, "size"), length = zxv_length(suffix);
  font_advances(data,
                zxv_list(tail, suffix, zxv_number(0), zxv_number(length), zxv_null()));
  zx_value ends = u_get(tail, "xAdvances"), letters = u_get(tail, "glyphs");
  float reserve = 0, width = u_num(run, "x");
  for (int i = 1; i < u_num(ends, "size"); i++) {
    reserve += (float)u_at_number(u_get(ends, "items"), i);
  }
  target -= reserve;
  int fit = 0;
  while (fit <= count) {
    width += (float)u_at_number(u_get(adv, "items"), fit);
    if (width > target) {
      break;
    }
    fit++;
  }
  int keep = fit > 1 ? fit - 1 : 0;
  zxv_method1(glyphs, "truncate", zxv_number(keep));
  zxv_method1(adv, "truncate", zxv_number(keep ? fit : 0));
  layout_end(data, run);
  layout_copy_range(adv, ends, keep ? 1 : 0, u_num(ends, "size"));
  int remaining = (int)u_num(layout, "glyphCount") - count + keep;
  zx_value colors = u_get(layout, "colors");
  while (u_num(colors, "size") > 2 &&
         u_int(u_get(colors, "items"), (int)u_num(colors, "size") - 2) >= remaining) {
    zxv_method1(colors, "truncate", zxv_number(u_num(colors, "size") - 2));
  }
  layout_copy_range(glyphs, letters, 0, u_num(letters, "size"));
  u_number(layout, "glyphCount", remaining + length);
  glyph_release(tail);
}

static void layout_drop_spaces(zx_value layout, int removed, int next) {
  if (!removed) {
    return;
  }
  int count = (int)u_num(layout, "glyphCount") - removed;
  u_number(layout, "glyphCount", count);
  zx_value colors = u_get(layout, "colors"), items = u_get(colors, "items");
  int index = (int)u_num(colors, "size") - 2;
  if (next) {
    for (; index >= 2 && u_int(items, index) > count - next; index -= 2) {
      zxv_set(items, zxv_number(index), zxv_number(u_int(items, index) - removed));
    }
  } else if (u_int(items, index) > count) {
    zx_value last = u_at(items, index + 1);
    while (index > 0 && u_int(items, index) > count) {
      index -= 2;
    }
    zxv_method1(colors, "truncate", zxv_number(index + 2));
    zxv_set(items, zxv_number(index), zxv_number(count));
    zxv_set(items, zxv_number(index + 1), last);
  }
}

/* Split at a soft break, trimming whitespace on both sides. Only the first
 * advance on the continuation loses its inter-glyph kerning. */
static zx_value layout_split(zx_value layout, zx_value data, zx_value run, int at) {
  zx_value glyphs = u_get(run, "glyphs"), adv = u_get(run, "xAdvances"),
           runs = u_get(layout, "runs");
  zx_value states = zxv_import("./contracts.c", "WrapState"), next = zxv_null();
  u_set(run, "wrapState", u_get(states, "wrapped"));
  int left = at, right = at, n = u_num(glyphs, "size");
  while (left > 0 &&
         font_whitespace((uint16_t)u_num(layout_glyph(run, left - 1), "id"))) {
    left--;
  }
  while (right < n &&
         font_whitespace((uint16_t)u_num(layout_glyph(run, right), "id"))) {
    right++;
  }
  if (right < n) {
    next = layout_obtain();
    u_set(next, "wrapState", u_get(states, "lastWrapped"));
    zx_value newGlyphs = u_get(next, "glyphs"), newAdv = u_get(next, "xAdvances");
    layout_copy_range(newGlyphs, glyphs, 0, left);
    layout_copy_range(newAdv, adv, 0, left + 1);
    zxv_method2(glyphs, "removeRange", zxv_number(0), zxv_number(right - 1));
    zxv_method2(adv, "removeRange", zxv_number(1), zxv_number(right));
    u_set(run, "glyphs", newGlyphs);
    u_set(run, "xAdvances", newAdv);
    u_set(next, "glyphs", glyphs);
    u_set(next, "xAdvances", adv);
    zx_value first = layout_glyph(next, 0);
    float offset =
        zxv_truth(u_get(first, "fixedWidth"))
            ? 0
            : (0 - (float)u_num(first, "xoffset")) * (float)u_num(data, "scaleX");
    zxv_set(u_get(adv, "items"), zxv_number(0),
            zxv_number(offset - (float)u_num(data, "padLeft")));
  } else {
    zxv_method1(glyphs, "truncate", zxv_number(left));
    zxv_method1(adv, "truncate", zxv_number(left + 1));
  }
  layout_drop_spaces(layout, right - left, n - right);
  if (left) {
    layout_end(data, run);
  } else {
    glyph_release(zxv_method0(runs, "pop"));
  }
  return next;
}

static int layout_lines(zx_value layout, zx_value data, zx_value run, float target,
                        zx_value suffix, float *y) {
  while (!u_is_null(run)) {
    zx_value adv = u_get(u_get(run, "xAdvances"), "items"),
             glyphs = u_get(run, "glyphs");
    float width = (float)u_at_number(adv, 0) + (float)u_at_number(adv, 1);
    int size = u_num(glyphs, "size"), i = 1;
    for (; i < size; i++) {
      if (width + layout_width(data, layout_glyph(run, i)) - 0.0001f > target) {
        break;
      }
      width += (float)u_at_number(adv, i + 1);
    }
    if (i == size) {
      return 0;
    }
    if (!u_is_null(suffix)) {
      layout_truncate(layout, data, run, target, suffix);
      return 1;
    }
    int split = font_wrap(data, glyphs, i + 1);
    run = layout_split(layout, data, run, split == 0 || split >= size ? i : split);
    if (!u_is_null(run)) {
      *y += (float)u_num(data, "down");
      u_number(run, "x", 0);
      u_number(run, "y", *y);
      zxv_method1(u_get(layout, "runs"), "add", run);
    }
  }
  return 0;
}

static int layout_gap(int mode, zx_value glyph) {
  return mode && (!(mode & 1) || u_num(glyph, "id") == 32);
}

static void layout_align(zx_value layout, zx_value data, float target, int align,
                         int mode) {
  zx_value runs = u_get(layout, "runs");
  float widest = 0;
  for (int i = 0; i < u_num(runs, "size"); i++) {
    zx_value run = u_at(u_get(runs, "items"), i),
             adv = u_get(u_get(run, "xAdvances"), "items");
    int n = u_num(u_get(run, "glyphs"), "size"), gaps = 0;
    if (!n) {
      font_error("ArrayIndexOutOfBoundsException", "Empty truncated run");
    }
    float x = u_at_number(adv, 0), edge = 0;
    for (int j = 0; j < n; j++) {
      zx_value glyph = layout_glyph(run, j);
      edge = fmax(edge, x + layout_width(data, glyph));
      x += (float)u_at_number(adv, j + 1);
      if (j < n - 1 && layout_gap(mode, glyph)) {
        gaps++;
      }
    }
    float width = fmax(x, edge);
    zx_value wrap = u_get(run, "wrapState");
    int state = u_is_null(wrap) ? 0 : (int)u_value_number(zxv_method0(wrap, "ordinal"));
    if (gaps && target > width &&
        (mode >= 5 || state == 1 || (state == 2 && mode >= 3))) {
      float pad = (target - width) / gaps;
      for (int j = 0; j < n - 1; j++) {
        if (layout_gap(mode, layout_glyph(run, j))) {
          zxv_set(adv, zxv_number(j + 1),
                  zxv_number((float)u_at_number(adv, j + 1) + pad));
        }
      }
      width = target;
    }
    u_number(run, "width", width);
    widest = fmax(widest, width);
    if (!(align & 8)) {
      u_number(run, "x", (target - width) * (align & 1 ? 0.5f : 1.0f));
    }
  }
  u_number(layout, "width", widest);
}

/* A valid tag returns the position after its closing bracket. Unknown names
 * and malformed hex tags stay in the string as literal glyphs. */
static int layout_tag(zx_value stack, zx_value text, int start, int end) {
  if (start >= end) {
    return -1;
  }
  int first = zxv_char_code(text, start);
  if (first == '[') {
    return -2;
  }
  if (first == ']') {
    if (zxv_length(stack) > 1) {
      zxv_method0(stack, "pop");
    }
    return start + 1;
  }
  int stop = start + 1;
  while (stop < end && zxv_char_code(text, stop) != ']') {
    stop++;
  }
  if (stop == end) {
    return -1;
  }
  if (first == '#') {
    int digits = stop - start - 1;
    if (digits < 1 || digits > 8) {
      return -1;
    }
    uint32_t value = 0;
    for (int i = start + 1; i < stop; i++) {
      int ch = zxv_char_code(text, i);
      if (ch >= '0' && ch <= '9') {
        ch -= '0';
      } else if (ch >= 'a' && ch <= 'f') {
        ch -= 'a' - 10;
      } else if (ch >= 'A' && ch <= 'F') {
        ch -= 'A' - 10;
      } else {
        return -1;
      }
      value = (value << 4) | (uint32_t)ch;
    }
    if (digits < 7) {
      value = (value << ((8 - digits) * 4)) | 255u;
    }
    value = (value >> 24) | ((value >> 8) & 0xff00u) | ((value << 8) & 0xff0000u) |
            (value << 24);
    u_push(stack, zxv_number(gdx_i32(value)));
  } else {
    zx_value name = zxv_method2(text, "slice", zxv_number(start), zxv_number(stop));
    zx_value color = zxv_method1(glyph_color_map(), "get", name);
    if (u_is_null(color)) {
      return -1;
    }
    u_push(stack, zxv_method0(color, "toIntBits"));
  }
  return stop + 1;
}

static zx_value glyph_set_text(zx_value self, zx_value args) {
  glyph_layout_reset(self, zxv_array());
  zx_value font = u_at(args, 0), text = u_at(args, 1);
  if (u_is_null(font) || u_is_null(text)) {
    record_null();
  }
  int n = zxv_length(args), ranged = n >= 9, at = ranged ? 4 : 2;
  int start = ranged ? u_int(args, 2) : 0,
      end = ranged ? u_int(args, 3) : zxv_length(text);
  zx_value data = u_get(font, "_data"), colors = u_get(self, "colors"),
           runs = u_get(self, "runs");
  if (start == end) {
    u_set(self, "height", u_get(data, "capHeight"));
    return zxv_undefined();
  }
  if (start < 0 || end > zxv_length(text) || end < start) {
    font_error("StringIndexOutOfBoundsException", "Invalid text range");
  }
  zx_value color = n == 2 ? zxv_method0(font, "getColor") : u_at(args, at);
  if (u_is_null(color)) {
    record_null();
  }
  int align = n == 2 ? 8 : u_int(args, at + 2),
      wrap = n > 2 && zxv_truth(u_at(args, at + 3));
  int mode = n == 10 ? (int)u_value_number(zxv_method0(u_at(args, 8), "ordinal")) : 0;
  zx_value suffix = ranged ? u_at(args, n - 1) : zxv_null();
  float target = n == 2 ? 0 : u_at_number(args, at + 1);
  if (wrap) {
    target = fmax(target, 3.0f * (float)u_num(data, "spaceXadvance"));
  }
  int markup = zxv_truth(u_get(data, "markupEnabled"));
  zx_value current = zxv_method0(color, "toIntBits"), stack = zxv_list(current);
  zxv_method1(colors, "add", zxv_number(0));
  zxv_method1(colors, "add", current);
  float y = 0, down = u_num(data, "down");
  int begin = start;
  zx_value line = zxv_null();
  while (begin < end) {
    int stop = start, newline = 0;
    for (; stop < end; stop++) {
      int ch = zxv_char_code(text, stop);
      if (ch == '\n') {
        newline = 1;
        start = stop + 1;
        break;
      }
      if (markup && ch == '[') {
        int after = layout_tag(stack, text, stop + 1, end);
        if (after >= 0) {
          start = after;
          break;
        }
        if (after == -2) {
          stop++;
        }
      }
    }
    if (stop == end) {
      start = end;
    }
    int finish = newline || start == end;
    zx_value part = layout_obtain(),
             last = u_is_null(line) ? zxv_null()
                                    : zxv_method0(u_get(line, "glyphs"), "peek");
    u_number(part, "x", 0);
    u_number(part, "y", y);
    font_advances(data,
                  zxv_list(part, text, zxv_number(begin), zxv_number(stop), last));
    int size = u_num(u_get(part, "glyphs"), "size"),
        count = (int)u_num(self, "glyphCount") + size;
    u_number(self, "glyphCount", count);
    zx_value next = u_at(stack, zxv_length(stack) - 1);
    if (start < end && u_value_number(next) != u_value_number(current)) {
      int pos = (int)u_num(colors, "size") - 2;
      if (u_int(u_get(colors, "items"), pos) == count) {
        zxv_set(u_get(colors, "items"), zxv_number(pos + 1), next);
      } else {
        zxv_method1(colors, "add", zxv_number(count));
        zxv_method1(colors, "add", next);
      }
      current = next;
    }
    if (!size) {
      glyph_release(part);
    } else if (u_is_null(line)) {
      line = part;
      zxv_method1(runs, "add", line);
    } else {
      zx_value adv = u_get(line, "xAdvances");
      zxv_method0(adv, "pop");
      layout_copy_range(u_get(line, "glyphs"), u_get(part, "glyphs"), 0, size);
      layout_copy_range(adv, u_get(part, "xAdvances"), 0, size + 1);
      glyph_release(part);
    }
    if (finish && !u_is_null(line)) {
      layout_end(data, line);
      if ((wrap || !u_is_null(suffix)) &&
          layout_lines(self, data, line, target, suffix, &y)) {
        break;
      }
    }
    if (newline) {
      line = zxv_null();
      y += stop == begin ? down * (float)u_num(data, "blankLineScale") : down;
    }
    begin = start;
  }
  u_number(self, "height", (float)u_num(data, "capHeight") + (float)fabs(y));
  layout_align(self, data, target, align, mode);
  return zxv_undefined();
}
#endif
