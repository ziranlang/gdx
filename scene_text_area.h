#ifndef GDX_SCENE_TEXT_AREA_H
#define GDX_SCENE_TEXT_AREA_H

/* A text area is a field that accepts line breaks. "_lines" holds a start and
 * an end index for every line, computed with the offsets. */
enum {
  AREA_INITIALIZE,
  AREA_LISTENER_NEW,
  AREA_LETTER,
  AREA_RESIZED,
  AREA_TEXT_Y,
  AREA_DRAW_SELECTION,
  AREA_DRAW_TEXT,
  AREA_DRAW_CURSOR,
  AREA_OFFSETS,
  AREA_MOVE_CURSOR,
  AREA_CONTINUE
};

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

static zx_value area_continue(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  int index = u_int(args, 1), at = area_index(self, index + u_int(args, 2));
  return zxv_boolean(zxv_truth(field_continue(unused, args)) &&
                     (at >= area_size(self) - 2 || area_at(self, at + 1) != index ||
                      area_at(self, at + 1) == area_at(self, at + 2)));
}

static int area_continues(zx_value self, int index) {
  zx_value zero = zxv_number(0), at = zxv_number(index);
  return zxv_truth(hook_replaced(self, area_hooks, AREA_CONTINUE)
                       ? hook_call(self, area_hooks, AREA_CONTINUE, zxv_list(at, zero))
                       : area_continue(zero, zxv_list(self, at, zero)));
}

static int area_new_line(zx_value self) {
  zx_value text = u_get(self, "text");
  int n = zxv_length(text), last = n ? zxv_char_code(text, n - 1) : 0;
  return last == 10 || last == 13;
}

static int area_count(zx_value self) {
  return zxv_as_number(zxv_method0(self, "getLines"));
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
  int cursor = u_num(self, "cursor"), at = area_index(self, cursor),
      n = area_size(self);
  /* A word wider than the box ends and starts two lines at the same index. */
  if ((at % 2 == 0 || at + 1 >= n || cursor != area_at(self, at) ||
       area_at(self, at + 1) != area_at(self, at)) &&
      (at / 2 < n / 2 || !field_length(self) || area_new_line(self))) {
    u_number(self, "_line", at / 2);
  }
  area_scroll(self);
}

static zx_value field_update_offsets(zx_value unused, zx_value args);

static zx_value area_offsets(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), text = u_get(self, "text"), font = field_font(self),
           back = u_get(u_get(self, "_style"), "background"), lines = zxv_array();
  field_update_offsets(unused, args);
  if (zxv_equal(text, u_get(self, "_lastText"))) {
    return zxv_undefined();
  }
  u_set(self, "_lastText", text);
  u_set(self, "_lines", lines);
  float room = (float)zxv_as_number(zxv_method0(self, "getWidth")) -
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
    space = area_continues(self, i) ? space : i;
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
  return zxv_undefined();
}

static float area_line_height(zx_value self) {
  return zxv_as_number(zxv_method0(field_font(self), "getLineHeight"));
}

static zx_value area_resized(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), back = u_get(u_get(self, "_style"), "background");
  float room = (float)zxv_as_number(zxv_method0(self, "getHeight")) -
               (label_edge(back, "getBottomHeight") + label_edge(back, "getTopHeight"));
  u_set(self, "_lastText", zxv_null());
  u_number(self, "_linesShowing", gdx_to_int(floorf(room / area_line_height(self))));
  return zxv_undefined();
}

static void area_line(zx_value self, int line) {
  int n = area_size(self), count = area_count(self), old = u_num(self, "_line");
  int length = field_length(self);
  if (line < 0) {
    u_number(self, "_line", 0);
    u_number(self, "cursor", 0);
    u_number(self, "_moveOffset", -1);
  } else if (line >= count) {
    u_number(self, "cursor", length);
    if (line > count || count - 1 == old) {
      u_number(self, "_moveOffset", -1);
    }
    u_number(self, "_line", count - 1);
  } else if (line != old) {
    float offset = u_num(self, "_moveOffset");
    if (offset < 0) {
      offset = n <= old * 2 ? 0
                            : field_x(self, u_num(self, "cursor")) -
                                  field_x(self, area_at(self, old * 2));
      u_number(self, "_moveOffset", offset);
    }
    int cursor = length;
    if (line * 2 < n) {
      int start = area_at(self, line * 2), end = area_at(self, line * 2 + 1);
      cursor = start;
      while (cursor < length && cursor <= end - 1 &&
             field_x(self, cursor) - field_x(self, start) < offset) {
        cursor++;
      }
    }
    u_number(self, "_line", line);
    u_number(self, "cursor", cursor);
    area_show(self);
  }
}

/* ---- Drawing ---- */

static zx_value area_text_y(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), font = u_at(args, 1), back = u_at(args, 2);
  float y = (float)zxv_as_number(zxv_method0(self, "getHeight")) -
            label_edge(back, "getTopHeight");
  return zxv_number(zxv_truth(zxv_method0(font, "usesIntegerPositions")) ? gdx_to_int(y)
                                                                         : y);
}

/* The offset that lines a selection or cursor up with the first glyph. */
static float area_glyph_offset(zx_value data, zx_value display, int start) {
  zx_value glyph =
      zxv_method1(data, "getGlyph", zxv_number(zxv_char_code(display, start)));
  if (u_is_null(glyph) || zxv_truth(u_get(glyph, "fixedWidth"))) {
    return 0;
  }
  return (0 - (float)u_num(glyph, "xoffset")) * (float)u_num(data, "scaleX") -
         (float)u_num(data, "padLeft");
}

static float area_cursor_x(zx_value self) {
  zx_value data = field_font_data(self);
  int cursor = u_num(self, "cursor"), line = (int)u_num(self, "_line") * 2;
  float x = 0;
  if (cursor < u_num(u_get(self, "glyphPositions"), "size") && line < area_size(self)) {
    int start = area_at(self, line);
    x = field_x(self, cursor) - field_x(self, start) +
        area_glyph_offset(data, u_get(self, "displayText"), start);
  }
  return x + (float)u_num(data, "cursorX");
}

static float area_cursor_y(zx_value self) {
  return -(float)(u_num(self, "_line") - u_num(self, "_firstLine") + 1) *
         area_line_height(self);
}

static zx_value area_draw_cursor(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), art = u_at(args, 1), font = u_at(args, 3);
  float x = u_at_number(args, 4), y = u_at_number(args, 5);
  x += (float)zxv_as_number(zxv_method0(self, "getCursorX"));
  y += (float)zxv_as_number(zxv_method0(self, "getCursorY"));
  list_art(u_at(args, 2), art, x, y, label_edge(art, "getMinWidth"),
           zxv_as_number(zxv_method0(font, "getLineHeight")));
  return zxv_undefined();
}

static zx_value area_draw_selection(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), art = u_at(args, 1), batch = u_at(args, 2),
           font = u_at(args, 3), data = zxv_method0(font, "getData"),
           display = u_get(self, "displayText");
  int first = u_num(self, "_firstLine"),
      last = first + (int)u_num(self, "_linesShowing"), a = u_num(self, "cursor"),
      b = u_num(self, "selectionStart"), low = a < b ? a : b, high = a > b ? a : b;
  float x = u_at_number(args, 4), y = u_at_number(args, 5),
        height = zxv_as_number(zxv_method0(font, "getLineHeight")),
        line = area_line_height(self), offset = 0;
  for (int i = first * 2; i + 1 < area_size(self) && i < last * 2; i += 2) {
    int from = area_at(self, i), to = area_at(self, i + 1);
    if (!(high < from && high < to) && !(low > from && low > to)) {
      int start = from > low ? from : low, end = to < high ? to : high;
      float shift = area_glyph_offset(data, display, from),
            left = field_x(self, start) - field_x(self, from),
            width = field_x(self, end) - field_x(self, start);
      list_art(batch, art, x + left + (start == from ? 0 : shift), y - line - offset,
               width + (start == from ? shift : 0), height);
    }
    offset += height;
  }
  return zxv_undefined();
}

static zx_value area_draw_text(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), font = u_at(args, 2);
  int first = u_num(self, "_firstLine"),
      last = first + (int)u_num(self, "_linesShowing");
  float y = u_at_number(args, 4),
        height = zxv_as_number(zxv_method0(font, "getLineHeight")),
        offset = -(area_line_height(self) - (float)u_num(self, "textHeight")) / 2;
  for (int i = first * 2; i < last * 2 && i < area_size(self); i += 2) {
    gdx_invoke(font, "draw",
               zxv_list(u_at(args, 1), u_get(self, "displayText"), u_at(args, 3),
                        zxv_number(y + offset), zxv_number(area_at(self, i)),
                        zxv_number(area_at(self, i + 1)), zxv_number(0), zxv_number(8),
                        zxv_boolean(0)));
    offset -= height;
  }
  return zxv_undefined();
}

/* ---- The cursor ---- */

static zx_value area_letter(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  float x = u_at_number(args, 1);
  int line = (int)u_num(self, "_line") * 2, n = area_size(self);
  if (!n || line >= n) {
    return zxv_number(n ? field_length(self) : 0);
  }
  int i = area_at(self, line), end = area_at(self, line + 1);
  x += field_x(self, i);
  while (i < end && field_x(self, i) <= x) {
    i++;
  }
  if (i > 0 && field_x(self, i) - x <= x - field_x(self, i - 1)) {
    return zxv_number(i);
  }
  return zxv_number(i > 1 ? i - 1 : 0);
}

static zx_value area_move(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  int count = zxv_truth(u_at(args, 1)) ? 1 : -1, line = u_num(self, "_line"),
      at = line * 2 + count, cursor = u_num(self, "cursor"),
      wrapped = at >= 0 && at + 1 < area_size(self) && area_at(self, at) == cursor &&
                area_at(self, at + 1) == cursor;
  if (wrapped) {
    u_number(self, "_line", line + count);
  }
  if (!wrapped || zxv_truth(u_at(args, 2))) {
    field_move(unused, args);
  }
  area_show(self);
  return zxv_undefined();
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
  AREA_ROWS,
  AREA_SELECT
};

static zx_value area_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == AREA_LINES) {
    return zxv_number(area_size(self) / 2 + area_new_line(self));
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
  } else if (op == AREA_SELECT) {
    field_select(self, u_int(args, 0), u_int(args, 1));
    area_show(self);
  } else {
    return op == AREA_LINE    ? u_get(self, "_line")
           : op == AREA_FIRST ? u_get(self, "_firstLine")
                              : u_get(self, "_linesShowing");
  }
  return zxv_undefined();
}

static zx_value field_initialize(zx_value unused, zx_value args);

static zx_value area_initialize(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  field_initialize(unused, args);
  u_set(self, "writeEnters", zxv_boolean(1));
  u_set(self, "_lines", zxv_array());
  u_number(self, "_line", 0);
  u_number(self, "_firstLine", 0);
  u_number(self, "_moveOffset", -1);
  u_number(self, "_linesShowing", 0);
  return zxv_undefined();
}

static void area_init(zx_value self) {
  static const char *const numbers[] = {"_line", "_firstLine", "_linesShowing",
                                        "_prefRows", "_moveOffset"};
  for (int i = 0; i < u_count(numbers); i++) {
    u_number(self, numbers[i], 0);
  }
  u_set(self, "_lines", zxv_array());
  u_set(self, "_lastText", zxv_null());

  zx_value methods;
  if (gdx_class(self, "area_init", 0, &methods)) {
    static const char *const names[] = {
        "getCursorLine", "getFirstLineShowing", "getLines",   "getLinesShowing",
        "newLineAtEnd",  "getCursorX",          "getCursorY", "moveCursorLine",
        "setPrefRows",   "setSelection"};
    for (int i = 0; i <= AREA_SELECT; i++) {
      gdx_share(methods, names[i], area_method, i, 0);
    }
    hook_share(methods, area_hooks);
  }
}
#endif
