#ifndef GDX_SCENE_FIELD_DRAW_H
#define GDX_SCENE_FIELD_DRAW_H

static zx_value field_background(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), style = u_get(self, "_style"),
           art = u_get(style, "disabledBackground");
  if (zxv_truth(u_get(self, "_disabled")) && !u_is_null(art)) {
    return art;
  }
  art = u_get(style, "focusedBackground");
  return !u_is_null(art) && zxv_truth(zxv_method0(self, "hasKeyboardFocus"))
             ? art
             : u_get(style, "background");
}

/* ---- The blinking cursor ---- */

static zx_value field_blink_turn(zx_value self, zx_value args) {
  if (u_is_null(u_get(self, "stage"))) {
    zxv_method0(u_get(self, "_blinkTask"), "cancel");
  } else {
    u_set(self, "_shown", zxv_boolean(!zxv_truth(u_get(self, "_shown"))));
    scene_request_frame();
  }
  return zxv_undefined();
}

static void field_cancel(zx_value task) {
  if (!u_is_null(task)) {
    zxv_method0(task, "cancel");
  }
}

static zx_value field_task(zx_value self, zx_value run) {
  zx_value task = zxv_call0(zxv_import("./game.c", "Task"));
  u_set(task, "run", run);
  return task;
}

static void field_schedule(zx_value task, zx_value delay, zx_value interval) {
  zxv_method3(zxv_import("./game.c", "Timer"), "schedule", task, delay, interval);
}

/* Shows the cursor of a focused field and starts its time again. */
static void field_blink(zx_value self) {
  zx_value task = u_get(self, "_blinkTask");
  field_cancel(task);
  u_set(self, "_shown", u_get(self, "_focused"));
  if (zxv_truth(u_get(self, "_focused"))) {
    if (u_is_null(task)) {
      task = field_task(self, zxv_bind(field_blink_turn, self));
      u_set(self, "_blinkTask", task);
    }
    field_schedule(task, u_get(self, "_blink"), u_get(self, "_blink"));
  }
}

/* ---- The visible part of the text ---- */

static void field_scroll(zx_value self, zx_value items, int last, float room) {
  int cursor = u_num(self, "cursor");
  float render = u_num(self, "_renderOffset"),
        distance = (float)u_at_number(items, cursor > 0 ? cursor - 1 : 0) + render;
  /* Keep the cursor inside. */
  if (distance <= 0) {
    render -= distance;
  } else {
    float least = (float)u_at_number(items, cursor < last ? cursor + 1 : last) - room;
    render = -render < least ? -least : render;
  }
  /* Show as much text as possible, for example after some was deleted. */
  float most = 0, width = u_at_number(items, last);
  for (int i = last - 1; i >= 0 && !(width - (float)u_at_number(items, i) > room);
       i--) {
    most = u_at_number(items, i);
  }
  u_number(self, "_renderOffset", -render > most ? -most : render);
}

static zx_value field_update_offsets(zx_value unused, zx_value args) {
  zx_value self = hook_self(args),
           back = field_ask(self, FIELD_BACKGROUND, zxv_array()),
           positions = u_get(self, "glyphPositions"), items = u_get(positions, "items");
  float room = zxv_as_number(zxv_method0(self, "getWidth"));
  if (!u_is_null(back)) {
    room -= label_edge(back, "getLeftWidth") + label_edge(back, "getRightWidth");
  }
  int last = (int)u_num(positions, "size") - 1, align = u_num(self, "_alignment"),
      count = zxv_length(u_get(self, "displayText")), start = 0;
  field_limit(self, "cursor", 0, last);
  field_scroll(self, items, last, room);
  float render = u_num(self, "_renderOffset");
  while (start <= last && !((float)u_at_number(items, start) >= -render)) {
    start++;
  }
  start = start <= last ? start : 0;
  float x = start <= last ? (float)u_at_number(items, start) : 0;
  int end = start + 1;
  count = count < last + 1 ? count : last + 1;
  while (end <= count &&
         !((end <= last ? (float)u_at_number(items, end) : 0) > room - render)) {
    end++;
  }
  end = end > 1 ? end - 1 : 0;
  float offset = x + render;
  if (!(align & 8)) {
    offset =
        room - (float)u_at_number(items, end) - (float)u_num(self, "fontOffset") + x;
    if (align & 1) {
      offset = floorf(offset * 0.5f + 0.5f);
    }
  }
  u_number(self, "visibleTextStart", start);
  u_number(self, "visibleTextEnd", end);
  u_number(self, "textOffset", offset);
  if (zxv_truth(u_get(self, "hasSelection"))) {
    int a = u_num(self, "cursor"), b = u_num(self, "selectionStart");
    float low = fmaxf((float)u_at_number(items, a < b ? a : b) - x, -offset),
          high = fminf((float)u_at_number(items, a > b ? a : b) - x, room - offset);
    u_number(self, "_selectionOffset", low);
    u_number(self, "_selectionWidth",
             high - low - (float)u_num(field_font_data(self), "cursorX"));
  }
  return zxv_undefined();
}

/* ---- Drawing ---- */

static zx_value field_text_y(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), font = u_at(args, 1), back = u_at(args, 2);
  float height = zxv_as_number(zxv_method0(self, "getHeight")),
        y = (float)u_num(self, "textHeight") / 2 +
            (float)zxv_as_number(zxv_method0(font, "getDescent"));
  if (u_is_null(back)) {
    y += height / 2;
  } else {
    float bottom = label_edge(back, "getBottomHeight");
    y = y + (height - label_edge(back, "getTopHeight") - bottom) / 2 + bottom;
  }
  return zxv_number(zxv_truth(zxv_method0(font, "usesIntegerPositions")) ? gdx_to_int(y)
                                                                         : y);
}

static zx_value field_draw_background(zx_value unused, zx_value args) {
  list_art(u_at(args, 2), u_at(args, 1), u_at_number(args, 3), u_at_number(args, 4),
           u_at_number(args, 5), u_at_number(args, 6));
  return zxv_undefined();
}

static zx_value field_draw_selection(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  float height = u_num(self, "textHeight"),
        x = (float)u_at_number(args, 4) + (float)u_num(self, "textOffset") +
            (float)u_num(self, "_selectionOffset") + (float)u_num(self, "fontOffset"),
        y = (float)u_at_number(args, 5) - height -
            (float)zxv_as_number(zxv_method0(u_at(args, 3), "getDescent"));
  list_art(u_at(args, 2), u_at(args, 1), x, y, u_num(self, "_selectionWidth"), height);
  return zxv_undefined();
}

static zx_value field_draw_text(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), font = u_at(args, 2);
  float x = (float)u_at_number(args, 3) + (float)u_num(self, "textOffset");
  gdx_invoke(font, "draw",
             zxv_list(u_at(args, 1), u_get(self, "displayText"), zxv_number(x),
                      u_at(args, 4), u_get(self, "visibleTextStart"),
                      u_get(self, "visibleTextEnd"), zxv_number(0), zxv_number(8),
                      zxv_boolean(0)));
  return zxv_undefined();
}

static zx_value field_draw_message(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), text = u_get(self, "_message"), font = u_at(args, 2);
  gdx_invoke(font, "draw",
             zxv_list(u_at(args, 1), text, u_at(args, 3), u_at(args, 4), zxv_number(0),
                      zxv_number(zxv_length(text)), u_at(args, 5),
                      u_get(self, "_alignment"), zxv_boolean(0), zxv_string("...")));
  return zxv_undefined();
}

static zx_value field_draw_cursor(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), art = u_at(args, 1), font = u_at(args, 3);
  float height = u_num(self, "textHeight"),
        x = (float)u_at_number(args, 4) + (float)u_num(self, "textOffset") +
            field_x(self, u_num(self, "cursor")) -
            field_x(self, u_num(self, "visibleTextStart")) +
            (float)u_num(self, "fontOffset") +
            (float)u_num(zxv_method0(font, "getData"), "cursorX"),
        y = (float)u_at_number(args, 5) - height -
            (float)zxv_as_number(zxv_method0(font, "getDescent"));
  list_art(u_at(args, 2), art, x, y, label_edge(art, "getMinWidth"), height);
  return zxv_undefined();
}

/* The alpha values are multiplied in the order of libGDX. */
static void field_tint(zx_value font, zx_value tint, zx_value color, float alpha) {
  gdx_invoke(
      font, "setColor",
      zxv_list(u_get(tint, "r"), u_get(tint, "g"), u_get(tint, "b"),
               zxv_number((float)u_num(tint, "a") * (float)u_num(color, "a") * alpha)));
}

static void field_draw_empty(zx_value self, zx_value batch, float x, float y,
                             float width, float alpha) {
  zx_value style = u_get(self, "_style"), font = u_get(style, "messageFont"),
           tint = u_get(style, "messageFontColor"),
           color = zxv_method0(self, "getColor");
  if (u_is_null(font)) {
    font = u_get(style, "font");
  }
  if (u_is_null(tint)) {
    zx_value grey = zxv_number(0.7f);
    gdx_invoke(
        font, "setColor",
        zxv_list(grey, grey, grey, zxv_number((float)u_num(color, "a") * alpha)));
  } else {
    field_tint(font, tint, color, alpha);
  }
  field_ask(self, FIELD_DRAW_MESSAGE,
            zxv_list(batch, font, zxv_number(x), zxv_number(y), zxv_number(width)));
}

static zx_value field_ink(zx_value self, int focused) {
  zx_value style = u_get(self, "_style"), ink = u_get(style, "disabledFontColor");
  if (zxv_truth(u_get(self, "_disabled")) && !u_is_null(ink)) {
    return ink;
  }
  ink = u_get(style, "focusedFontColor");
  return focused && !u_is_null(ink) ? ink : u_get(style, "fontColor");
}

static zx_value field_draw(zx_value self, zx_value args) {
  int focused = zxv_truth(zxv_method0(self, "hasKeyboardFocus")),
      disabled = zxv_truth(u_get(self, "_disabled"));
  zx_value blink = u_get(self, "_blinkTask");
  if (focused != zxv_truth(u_get(self, "_focused")) ||
      (focused &&
       (u_is_null(blink) || !zxv_truth(zxv_method0(blink, "isScheduled"))))) {
    u_set(self, "_focused", zxv_boolean(focused));
    field_blink(self);
    if (!focused) {
      field_cancel(u_get(self, "_repeat"));
    }
  } else if (!focused) {
    u_set(self, "_shown", zxv_boolean(0));
  }
  zx_value style = u_get(self, "_style"), font = u_get(style, "font"),
           data = zxv_method0(font, "getData"), batch = u_at(args, 0),
           color = zxv_method0(self, "getColor"), art = u_get(style, "selection"),
           back = field_ask(self, FIELD_BACKGROUND, zxv_array());
  float alpha = u_at_number(args, 1), x = zxv_as_number(zxv_method0(self, "getX")),
        y = zxv_as_number(zxv_method0(self, "getY")),
        width = zxv_as_number(zxv_method0(self, "getWidth")), side = 0;
  list_tint(batch, color, alpha);
  if (!u_is_null(back)) {
    field_ask(self, FIELD_DRAW_BACKGROUND,
              zxv_list(back, batch, zxv_number(x), zxv_number(y), zxv_number(width),
                       zxv_method0(self, "getHeight")));
    side = label_edge(back, "getLeftWidth");
    width = width - side - label_edge(back, "getRightWidth");
  }
  y += (float)zxv_as_number(field_ask(self, FIELD_TEXT_Y, zxv_list(font, back)));
  x += side;
  field_ask(self, FIELD_OFFSETS, zxv_array());
  zx_value left = zxv_number(x), top = zxv_number(y);
  if (focused && zxv_truth(u_get(self, "hasSelection")) && !u_is_null(art)) {
    field_ask(self, FIELD_DRAW_SELECTION, zxv_list(art, batch, font, left, top));
  }
  float line =
      y + (zxv_truth(zxv_method0(font, "isFlipped")) ? -(float)u_num(self, "textHeight")
                                                     : 0);
  if (!zxv_length(u_get(self, "displayText"))) {
    if ((!focused || disabled) && !u_is_null(u_get(self, "_message"))) {
      field_draw_empty(self, batch, x, line, width, alpha);
    }
  } else {
    zx_value markup = u_get(data, "markupEnabled");
    u_set(data, "markupEnabled", zxv_boolean(0));
    field_tint(font, field_ink(self, focused), color, alpha);
    field_ask(self, FIELD_DRAW_TEXT, zxv_list(batch, font, left, zxv_number(line)));
    u_set(data, "markupEnabled", markup);
  }
  art = u_get(style, "cursor");
  if (!disabled && zxv_truth(u_get(self, "_shown")) && !u_is_null(art)) {
    field_ask(self, FIELD_DRAW_CURSOR, zxv_list(art, batch, font, left, top));
  }
  return zxv_undefined();
}

static void field_render_init(zx_value self) {
  u_number(self, "_blink", 0.32f);
  u_set(self, "_blinkTask", zxv_null());
  u_set(self, "_focused", zxv_boolean(0));
  u_set(self, "_shown", zxv_boolean(0));

  zx_value methods;
  if (gdx_class(self, "field_render_init", 0, &methods)) {
    gdx_share_self(methods, "draw", field_draw);
    scene_share_set(methods, "_blink", "setBlinkTime", 0);
  }
}
#endif
