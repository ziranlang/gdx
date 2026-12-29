#ifndef GDX_SCENE_FIELD_DRAW_H
#define GDX_SCENE_FIELD_DRAW_H

static zx_value field_background(zx_value self) {
  zx_value st = u_get(self, "_style");
  if (zxv_truth(u_get(self, "_disabled")) &&
      !u_is_null(u_get(st, "disabledBackground"))) {
    return u_get(st, "disabledBackground");
  }
  if (zxv_truth(zxv_method0(self, "hasKeyboardFocus")) &&
      !u_is_null(u_get(st, "focusedBackground"))) {
    return u_get(st, "focusedBackground");
  }
  return u_get(st, "background");
}

static zx_value field_display(zx_value self) {
  zx_value text = u_get(self, "_text"), font = u_get(u_get(self, "_style"), "font"),
           data = zxv_method0(font, "getData"), mask = u_get(self, "_mask"),
           display = zxv_string("");
  int password = zxv_truth(u_get(self, "_password")) &&
                 zxv_truth(zxv_method1(data, "hasGlyph", mask));
  for (int i = 0; i < zxv_length(text); i++) {
    int c = zxv_char_code(text, i);
    if (password) {
      c = zxv_as_number(mask);
    } else if (c == 10 || c == 13 ||
               !zxv_truth(zxv_method1(data, "hasGlyph", zxv_number(c)))) {
      c = 32;
    }
    display = zxv_concat(display, zxv_char(c));
  }
  zx_value layout = zxv_call0(zxv_import("./records.c", "GlyphLayout")),
           markup = u_get(data, "markupEnabled"), positions = zxv_array();
  u_set(data, "markupEnabled", zxv_boolean(0));
  zxv_method2(layout, "setText", font, display);
  u_set(data, "markupEnabled", markup);
  zx_value runs = u_get(layout, "runs");
  float offset = 0, x = 0;
  if (u_num(runs, "size")) {
    zx_value advances = u_get(zxv_method0(runs, "first"), "xAdvances");
    offset = zxv_as_number(zxv_method0(advances, "first"));
    for (int i = 1; i < u_num(advances, "size"); i++) {
      u_push(positions, zxv_number(x));
      x += zxv_as_number(zxv_method1(advances, "get", zxv_number(i)));
    }
  }
  u_push(positions, zxv_number(x));
  u_set(self, "_positions", positions);
  u_number(self, "_fontOffset", offset);
  return display;
}

static void field_offsets(zx_value self, float width) {
  zx_value pos = u_get(self, "_positions");
  int last = zxv_length(pos) - 1, cursor = u_num(self, "_cursor"),
      align = u_num(self, "_alignment");
  if (cursor > last) {
    cursor = last;
    u_number(self, "_cursor", cursor);
  }
  float render = u_num(self, "_renderOffset"),
        distance = u_at_number(pos, cursor > 0 ? cursor - 1 : 0) + render;
  if (distance <= 0) {
    render -= distance;
  } else {
    float min = u_at_number(pos, cursor < last ? cursor + 1 : last) - width;
    if (-render < min) {
      render = -min;
    }
  }
  float max = 0;
  for (int i = last - 1; i >= 0; i--) {
    float x = u_at_number(pos, i);
    if (u_at_number(pos, last) - x > width) {
      break;
    }
    max = x;
  }
  if (-render > max) {
    render = -max;
  }
  int start = 0, end;
  while (start < last && u_at_number(pos, start) < -render) {
    start++;
  }
  for (end = start; end < last && u_at_number(pos, end + 1) <= width - render; end++) {
  }
  float x = u_at_number(pos, start), offset = x + render;
  if (!(align & 8)) {
    offset = width - u_at_number(pos, end) - u_num(self, "_fontOffset") + x;
    if (align & 1) {
      offset = floorf(offset * 0.5f + 0.5f);
    }
  }
  u_number(self, "_renderOffset", render);
  u_number(self, "_textOffset", offset);
  u_number(self, "_start", start);
  u_number(self, "_end", end);
}

static void field_repeat_stop(zx_value self) {
  zx_value task = u_get(self, "_repeat");
  if (!u_is_null(task)) {
    zxv_method0(task, "cancel");
  }
}

static zx_value field_draw(zx_value self, zx_value args) {
  zx_value st = u_get(self, "_style"), font = u_get(st, "font"),
           data = zxv_method0(font, "getData"), bg = field_background(self),
           batch = u_at(args, 0), color = zxv_method0(self, "getColor"),
           ink = u_get(st, "fontColor"), display = field_display(self);
  int focused = zxv_truth(zxv_method0(self, "hasKeyboardFocus")),
      disabled = zxv_truth(u_get(self, "_disabled"));
  float alpha = u_at_number(args, 1), x = u_num(self, "x"), y = u_num(self, "y"),
        w = u_num(self, "_width"), h = u_num(self, "_height"),
        height = u_num(self, "_textHeight"),
        descent = zxv_as_number(zxv_method0(font, "getDescent")),
        left = label_edge(bg, "getLeftWidth"),
        bottom = label_edge(bg, "getBottomHeight");
  if (disabled && !u_is_null(u_get(st, "disabledFontColor"))) {
    ink = u_get(st, "disabledFontColor");
  } else if (focused && !u_is_null(u_get(st, "focusedFontColor"))) {
    ink = u_get(st, "focusedFontColor");
  }
  list_tint(batch, color, alpha);
  list_art(batch, bg, x, y, w, h);
  x += left;
  w -= left + label_edge(bg, "getRightWidth");
  int area = field_area(self);
  float dy = area ? h - label_edge(bg, "getTopHeight")
                  : height / 2 + descent +
                        (h - label_edge(bg, "getTopHeight") - bottom) / 2 + bottom;
  if (zxv_truth(zxv_method0(font, "usesIntegerPositions"))) {
    dy = truncf(dy);
  }
  y += dy;
  field_offsets(self, w);
  if (area) {
    area_break(self);
  }
  zx_value pos = u_get(self, "_positions");
  int start = u_num(self, "_start"), end = u_num(self, "_end"),
      cursor = u_num(self, "_cursor"), anchor = u_num(self, "_anchor");
  float offset = u_num(self, "_textOffset"), base = u_at_number(pos, start),
        fx = u_num(self, "_fontOffset"), cx = u_num(data, "cursorX");
  if (focused && zxv_truth(u_get(self, "_selected")) &&
      !u_is_null(u_get(st, "selection")) && area) {
    area_draw_selection(self, batch, display, x, y);
  } else if (focused && zxv_truth(u_get(self, "_selected")) &&
             !u_is_null(u_get(st, "selection"))) {
    float lo = fmaxf(u_at_number(pos, cursor < anchor ? cursor : anchor) - base,
                     -offset),
          hi = fminf(u_at_number(pos, cursor > anchor ? cursor : anchor) - base,
                     w - offset);
    list_art(batch, u_get(st, "selection"), x + offset + lo + fx, y - height - descent,
             hi - lo - cx, height);
  }
  float ty = y - (zxv_truth(zxv_method0(font, "isFlipped")) ? height : 0);
  alpha *= u_num(color, "a");
  if (!zxv_length(display)) {
    zx_value msg = u_get(self, "_message");
    if ((!focused || disabled) && !u_is_null(msg)) {
      zx_value mf = u_get(st, "messageFont"), tint = u_get(st, "messageFontColor");
      if (u_is_null(mf)) {
        mf = font;
      }
      if (u_is_null(tint)) {
        zx_value grey = zxv_number(0.7f);
        zxv_call(u_get(mf, "setColor"), zxv_list(grey, grey, grey, zxv_number(alpha)));
      } else {
        list_tint(mf, tint, alpha);
      }
      zxv_call(u_get(mf, "draw"),
               zxv_list(batch, msg, zxv_number(x), zxv_number(ty), zxv_number(0),
                        zxv_number(zxv_length(msg)), zxv_number(w),
                        u_get(self, "_alignment"), zxv_boolean(0), zxv_string("...")));
    }
  } else {
    zx_value markup = u_get(data, "markupEnabled");
    u_set(data, "markupEnabled", zxv_boolean(0));
    list_tint(font, ink, alpha);
    if (area) {
      area_draw_text(self, batch, display, x, ty);
    } else {
      zxv_call(u_get(font, "draw"),
               zxv_list(batch, display, zxv_number(x + offset), zxv_number(ty),
                        zxv_number(start), zxv_number(end), zxv_number(0),
                        zxv_number(8), zxv_boolean(0)));
    }
    u_set(data, "markupEnabled", markup);
  }
  double now = zxv_now(), period = u_num(self, "_blink") * 1000;
  if (!focused || !zxv_truth(u_get(self, "_focused"))) {
    u_number(self, "_blinkStart", now);
    u_set(self, "_focused", zxv_boolean(focused));
    if (!focused) {
      field_repeat_stop(self);
    }
  }
  zx_value patch = u_get(st, "cursor");
  if (focused && !disabled && !u_is_null(patch) &&
      (period <= 0 ||
       fmod(floor((now - u_num(self, "_blinkStart")) / period), 2) == 0)) {
    float width = label_edge(patch, "getMinWidth");
    if (area) {
      list_art(batch, patch, x + area_cursor_x(self), y + area_cursor_y(self), width,
               area_line_height(self));
    } else {
      list_art(batch, patch, x + offset + u_at_number(pos, cursor) - base + fx + cx,
               y - height - descent, width, height);
    }
  }
  return zxv_undefined();
}

static void field_render_init(zx_value self) {
  u_number(self, "_mask", 0x2022);
  u_number(self, "_renderOffset", 0);
  u_number(self, "_textOffset", 0);
  u_number(self, "_start", 0);
  u_number(self, "_blink", 0.32f);
  u_set(self, "_focused", zxv_boolean(0));
  u_set(self, "setBlinkTime",
        zxv_bind(scene_set, zxv_list(self, zxv_string("_blink"), zxv_number(0))));
  u_set(self, "setPasswordCharacter",
        zxv_bind(scene_set, zxv_list(self, zxv_string("_mask"), zxv_number(6))));
  u_set(self, "draw", zxv_bind(field_draw, self));
}
#endif
