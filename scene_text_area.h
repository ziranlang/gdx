#ifndef GDX_SCENE_TEXT_AREA_H
#define GDX_SCENE_TEXT_AREA_H

/* A text area is a field that accepts line breaks. "_lines" holds a start and
 * an end index for every line, computed on drawing. */
static int field_area(zx_value self) {
  return zxv_truth(u_get(self, "_multiline"));
}

/* Character.isLetterOrDigit. Letters with two cases need no table. */
static int field_word(int c) {
  if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
    return 1;
  }
  if (c >= 0x80) {
    zx_value text = zxv_char(c);
    if (!zxv_equal(zxv_method0(text, "toLowerCase"),
                   zxv_method0(text, "toUpperCase"))) {
      return 1;
    }
    const int plain[] = {0x5d0,  0x5ea,  0x620,  0x64a,  0x904,  0x939,
                         0xe01,  0xe30,  0x3041, 0x3096, 0x30a1, 0x30fa,
                         0x3400, 0x4dbf, 0x4e00, 0x9fff, 0xac00, 0xd7a3};
    for (int i = 0; i < u_count(plain); i += 2) {
      if (c >= plain[i] && c <= plain[i + 1]) {
        return 1;
      }
    }
  }
  return zxv_truth(field_digit(zxv_null(), zxv_list(zxv_null(), zxv_number(c))));
}

static int area_size(zx_value self) {
  return zxv_length(u_get(self, "_lines"));
}

static int area_at(zx_value self, int i) {
  return u_at_number(u_get(self, "_lines"), i);
}

static int area_index(zx_value self, int cursor) {
  int i = 0, n = area_size(self);
  while (i < n && cursor > area_at(self, i)) {
    i++;
  }
  return i;
}

static int field_continues(zx_value self, int index, int offset) {
  int n = area_size(self);
  if (!field_word(zxv_char_code(u_get(self, "_text"), index + offset))) {
    return 0;
  }
  if (!field_area(self)) {
    return 1;
  }
  int at = area_index(self, index + offset);
  return at >= n - 2 || area_at(self, at + 1) != index ||
         area_at(self, at + 1) == area_at(self, at + 2);
}

static int area_new_line(zx_value self) {
  zx_value text = u_get(self, "_text");
  int n = zxv_length(text), last = n ? zxv_char_code(text, n - 1) : 0;
  return last == 10 || last == 13;
}

static int area_count(zx_value self) {
  return area_size(self) / 2 + area_new_line(self);
}

/* One visible line at least, or no first line would show the cursor. */
static void area_scroll(zx_value self) {
  int line = u_num(self, "_line"), first = u_num(self, "_firstLine");
  double shown = u_num(self, "_linesShowing");
  shown = shown > 0 ? shown : 1;
  if (line < first) {
    u_number(self, "_firstLine", line);
  } else if (first + shown - 1 < line) {
    u_number(self, "_firstLine", line - shown + 1);
  }
}

static void area_show(zx_value self) {
  int cursor = u_num(self, "_cursor"), at = area_index(self, cursor),
      n = area_size(self);
  /* A word wider than the box ends and starts two lines at the same index. */
  if ((at % 2 == 0 || at + 1 >= n || cursor != area_at(self, at) ||
       area_at(self, at + 1) != area_at(self, at)) &&
      (at / 2 < n / 2 || !zxv_length(u_get(self, "_text")) || area_new_line(self))) {
    u_number(self, "_line", at / 2);
  }
  area_scroll(self);
}

static void area_break(zx_value self) {
  zx_value text = u_get(self, "_text"), style = u_get(self, "_style"),
           font = u_get(style, "font"), back = u_get(style, "background"),
           lines = zxv_array();
  if (zxv_equal(text, u_get(self, "_lastText"))) {
    return;
  }
  u_set(self, "_lastText", text);
  u_set(self, "_lines", lines);
  float room = (float)u_num(self, "_width") -
               (label_edge(back, "getLeftWidth") + label_edge(back, "getRightWidth"));
  zx_value layout = zxv_call0(zxv_import("./records.c", "GlyphLayout"));
  int start = 0, space = 0, n = zxv_length(text);
  for (int i = 0; i < n; i++) {
    int c = zxv_char_code(text, i);
    if (c == 10 || c == 13) {
      u_push(lines, zxv_number(start));
      u_push(lines, zxv_number(i));
      start = i + 1;
      continue;
    }
    space = field_continues(self, i, 0) ? space : i;
    zxv_method2(layout, "setText", font, field_slice(text, start, i + 1));
    if ((float)u_num(layout, "width") > room) {
      if (start >= space) {
        space = i - 1;
      }
      u_push(lines, zxv_number(start));
      u_push(lines, zxv_number(space + 1));
      start = space + 1;
      space = start;
    }
  }
  if (start < n) {
    u_push(lines, zxv_number(start));
    u_push(lines, zxv_number(n));
  }
  area_show(self);
}

static float area_line_height(zx_value self) {
  return zxv_as_number(
      zxv_method0(u_get(u_get(self, "_style"), "font"), "getLineHeight"));
}

static zx_value area_resized(zx_value self, zx_value args) {
  zx_value back = u_get(u_get(self, "_style"), "background");
  float room = (float)u_num(self, "_height") -
               (label_edge(back, "getBottomHeight") + label_edge(back, "getTopHeight"));
  u_set(self, "_lastText", zxv_null());
  u_number(self, "_linesShowing", gdx_to_int(floorf(room / area_line_height(self))));
  return zxv_undefined();
}

static void area_line(zx_value self, int line) {
  int n = area_size(self), count = area_count(self), old = u_num(self, "_line");
  zx_value text = u_get(self, "_text");
  int length = zxv_length(text);
  if (line < 0) {
    u_number(self, "_line", 0);
    u_number(self, "_cursor", 0);
    u_number(self, "_moveOffset", -1);
  } else if (line >= count) {
    u_number(self, "_cursor", length);
    if (line > count || count - 1 == old) {
      u_number(self, "_moveOffset", -1);
    }
    u_number(self, "_line", count - 1);
  } else if (line != old) {
    field_display(self);
    zx_value at = u_get(self, "_positions");
    float offset = u_num(self, "_moveOffset");
    if (offset < 0) {
      offset = n <= old * 2 ? 0
                            : (float)u_at_number(at, u_num(self, "_cursor")) -
                                  (float)u_at_number(at, area_at(self, old * 2));
      u_number(self, "_moveOffset", offset);
    }
    int cursor = length;
    if (line * 2 < n) {
      int start = area_at(self, line * 2), end = area_at(self, line * 2 + 1);
      cursor = start;
      while (cursor < length && cursor <= end - 1 &&
             (float)u_at_number(at, cursor) - (float)u_at_number(at, start) < offset) {
        cursor++;
      }
    }
    u_number(self, "_line", line);
    u_number(self, "_cursor", cursor);
    area_show(self);
  }
}

/* The offset that lines a selection or cursor up with the first glyph. */
static float area_glyph_offset(zx_value data, zx_value display, int start) {
  zx_value glyph =
      zxv_method1(data, "getGlyph", zxv_number(zxv_char_code(display, start)));
  if (u_is_null(glyph) || zxv_truth(u_get(glyph, "fixedWidth"))) {
    return 0;
  }
  return -(float)u_num(glyph, "xoffset") * (float)u_num(data, "scaleX") -
         (float)u_num(data, "padLeft");
}

static zx_value area_font_data(zx_value self) {
  return zxv_method0(u_get(u_get(self, "_style"), "font"), "getData");
}

static float area_cursor_x(zx_value self) {
  zx_value display = field_display(self), at = u_get(self, "_positions"),
           data = area_font_data(self);
  int cursor = u_num(self, "_cursor"), line = (int)u_num(self, "_line") * 2;
  float x = 0;
  if (cursor < zxv_length(at) && line < area_size(self)) {
    int start = area_at(self, line);
    x = (float)u_at_number(at, cursor) - (float)u_at_number(at, start) +
        area_glyph_offset(data, display, start);
  }
  return x + (float)u_num(data, "cursorX");
}

static float area_cursor_y(zx_value self) {
  return -(float)(u_num(self, "_line") - u_num(self, "_firstLine") + 1) *
         area_line_height(self);
}

/* The end of the visible lines, which is never past the text. */
static int area_last(zx_value self) {
  double last = u_num(self, "_firstLine") + u_num(self, "_linesShowing");
  int lines = area_size(self) / 2;
  return last < lines ? (int)last : lines;
}

static void area_draw_selection(zx_value self, zx_value batch, zx_value display,
                                float x, float y) {
  zx_value at = u_get(self, "_positions"), data = area_font_data(self),
           art = u_get(u_get(self, "_style"), "selection");
  int first = u_num(self, "_firstLine"),
      last = first + (int)u_num(self, "_linesShowing"), a = u_num(self, "_cursor"),
      b = u_num(self, "_anchor"), lo = a < b ? a : b, hi = a > b ? a : b;
  float height = area_line_height(self), offset = 0;
  for (int i = first * 2; i + 1 < area_size(self) && i < last * 2; i += 2) {
    int from = area_at(self, i), to = area_at(self, i + 1);
    if (!(hi < from && hi < to) && !(lo > from && lo > to)) {
      int start = from > lo ? from : lo, end = to < hi ? to : hi;
      float shift = area_glyph_offset(data, display, from);
      float left = (float)u_at_number(at, start) - (float)u_at_number(at, from),
            width = (float)u_at_number(at, end) - (float)u_at_number(at, start);
      list_art(batch, art, x + left + (start == from ? 0 : shift), y - height - offset,
               width + (start == from ? shift : 0), height);
    }
    offset += height;
  }
}

static void area_draw_text(zx_value self, zx_value batch, zx_value display, float x,
                           float y) {
  zx_value font = u_get(u_get(self, "_style"), "font");
  int first = u_num(self, "_firstLine"),
      last = first + (int)u_num(self, "_linesShowing");
  float height = area_line_height(self),
        offset = -(height - (float)u_num(self, "_textHeight")) / 2;
  for (int i = first * 2; i < last * 2 && i < area_size(self); i += 2) {
    zxv_call(u_get(font, "draw"),
             zxv_list(batch, display, zxv_number(x), zxv_number(y + offset),
                      zxv_number(area_at(self, i)), zxv_number(area_at(self, i + 1)),
                      zxv_number(0), zxv_number(8), zxv_boolean(0)));
    offset -= height;
  }
}

static int area_letter(zx_value self, float x) {
  field_display(self);
  zx_value at = u_get(self, "_positions");
  int line = (int)u_num(self, "_line") * 2, n = area_size(self);
  if (!n) {
    return 0;
  }
  if (line >= n) {
    return zxv_length(u_get(self, "_text"));
  }
  int i = area_at(self, line), end = area_at(self, line + 1);
  x += (float)u_at_number(at, i);
  while (i < end && (float)u_at_number(at, i) <= x) {
    i++;
  }
  if (i > 0 && (float)u_at_number(at, i) - x <= x - (float)u_at_number(at, i - 1)) {
    return i;
  }
  return i > 1 ? i - 1 : 0;
}

/* Returns the horizontal position inside the text. */
static float area_point(zx_value self, float x, float y) {
  zx_value back = u_get(u_get(self, "_style"), "background");
  float top = label_edge(back, "getTopHeight"), left = label_edge(back, "getLeftWidth"),
        height = (float)u_num(self, "_height") - top;
  int line = gdx_to_int(floorf((height - (y - top)) / area_line_height(self))) +
             (int)u_num(self, "_firstLine"),
      last = area_count(self) - 1;
  line = line > last ? last : line;
  u_number(self, "_moveOffset", -1);
  u_number(self, "_line", line > 0 ? line : 0);
  return fmaxf(0, x - left);
}

static void field_step(zx_value self, int forward, int jump) {
  int cursor = u_num(self, "_cursor"),
      limit = forward ? zxv_length(u_get(self, "_text")) : 0;
  while ((forward ? ++cursor < limit : --cursor > limit) && jump) {
    if (!field_continues(self, cursor, forward ? 0 : -1)) {
      break;
    }
  }
  u_number(self, "_cursor", cursor);
}

static void area_step(zx_value self, int forward, int jump) {
  int count = forward ? 1 : -1, line = u_num(self, "_line"), at = line * 2 + count,
      cursor = u_num(self, "_cursor");
  if (at >= 0 && at + 1 < area_size(self) && area_at(self, at) == cursor &&
      area_at(self, at + 1) == cursor) {
    u_number(self, "_line", line + count);
    if (jump) {
      field_step(self, forward, jump);
    }
  } else {
    field_step(self, forward, jump);
  }
  area_show(self);
}

/* Home and End stay on the line unless they jump. */
static int field_edge(zx_value self, int end, int jump) {
  int n = zxv_length(u_get(self, "_text")), line = u_num(self, "_line");
  if (!field_area(self) || jump || (end && line >= area_count(self))) {
    return end ? n : 0;
  }
  return line * 2 + end < area_size(self) ? area_at(self, line * 2 + end)
                                          : (int)u_num(self, "_cursor");
}

enum {
  AREA_LINE,
  AREA_FIRST,
  AREA_LINES,
  AREA_SHOWING,
  AREA_NEW_LINE,
  AREA_CURSOR_X,
  AREA_CURSOR_Y,
  AREA_MOVE,
  AREA_ROWS
};

static zx_value area_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == AREA_LINES) {
    return zxv_number(area_count(self));
  }
  if (op == AREA_NEW_LINE) {
    return zxv_boolean(area_new_line(self));
  }
  if (op == AREA_CURSOR_X || op == AREA_CURSOR_Y) {
    return zxv_number(op == AREA_CURSOR_X ? area_cursor_x(self) : area_cursor_y(self));
  }
  if (op == AREA_MOVE) {
    area_line(self, u_int(args, 0));
  } else if (op == AREA_ROWS) {
    u_number(self, "_prefRows", (float)u_at_number(args, 0));
  } else {
    return op == AREA_LINE    ? u_get(self, "_line")
           : op == AREA_FIRST ? u_get(self, "_firstLine")
                              : u_get(self, "_linesShowing");
  }
  return zxv_undefined();
}

static void area_init(zx_value self) {
  const char *numbers[] = {"_line", "_firstLine", "_linesShowing", "_prefRows"};
  for (int i = 0; i < u_count(numbers); i++) {
    u_number(self, numbers[i], 0);
  }
  u_number(self, "_moveOffset", -1);
  u_set(self, "_lastText", zxv_null());
  u_set(self, "_sizeChanged", zxv_bind(area_resized, self));
  const char *names[] = {"getCursorLine",   "getFirstLineShowing", "getLines",
                         "getLinesShowing", "newLineAtEnd",        "getCursorX",
                         "getCursorY",      "moveCursorLine",      "setPrefRows"};
  for (int i = 0; i <= AREA_ROWS; i++) {
    u_set(self, names[i], u_bind(area_method, self, i, 0));
  }
}
#endif
