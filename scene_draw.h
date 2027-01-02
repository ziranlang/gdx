#ifndef GDX_SCENE_DRAW_H
#define GDX_SCENE_DRAW_H

/* Rendering for containers. Leaf widgets own their draw method. Every group
 * keeps its world transform, so a child composes with the last drawn parent. */
static zx_value draw_send(zx_value target, const char *method, zx_value args) {
  return zxv_call_receiver(u_get(target, method), target, args);
}

static zx_value actor_draw(zx_value self, zx_value args) {
  return zxv_undefined();
}

static zx_value draw_world(zx_value self) {
  zx_value world = u_get(self, "_world");
  if (u_is_undefined(world)) {
    world = zxv_call0(zxv_import("./math.c", "Affine2"));
    u_set(self, "_world", world);
    u_set(self, "_computed", zxv_call0(zxv_import("./math.c", "Matrix4")));
  }
  return world;
}

static zx_value draw_matrix(zx_value self) {
  zx_value world = draw_world(self), ox = u_get(self, "originX"),
           oy = u_get(self, "originY"), matrix = u_get(self, "_computed");
  float dx = u_value_number(ox), dy = u_value_number(oy);
  gdx_invoke(world, "setToTrnRotScl",
             zxv_list(zxv_number((float)u_num(self, "x") + dx),
                      zxv_number((float)u_num(self, "y") + dy), u_get(self, "rotation"),
                      u_get(self, "scaleX"), u_get(self, "scaleY")));
  if (dx != 0 || dy != 0) {
    zxv_method2(world, "translate", zxv_number(-dx), zxv_number(-dy));
  }
  zx_value parent = u_get(self, "parent");
  while (!u_is_null(parent) && !zxv_truth(u_get(parent, "transform"))) {
    parent = u_get(parent, "parent");
  }
  if (!u_is_null(parent)) {
    zxv_method1(world, "preMul", draw_world(parent));
  }
  zxv_method1(matrix, "set", world);
  return matrix;
}

static void draw_apply(zx_value self, zx_value batch, zx_value matrix) {
  zx_value saved =
      zxv_method0(draw_send(batch, "getTransformMatrix", zxv_array()), "cpy");
  u_set(self, "_savedMatrix", saved);
  draw_send(batch, "setTransformMatrix", zxv_list(matrix));
}

static zx_value group_compute(zx_value unused, zx_value args) {
  return draw_matrix(hook_self(args));
}

/* The shapes drawn so far keep the old matrix. */
static zx_value group_apply(zx_value unused, zx_value args) {
  zx_value target = u_at(args, 1);
  draw_apply(hook_self(args), target, u_at(args, 2));
  if (u_is_function(u_get(target, "rect"))) {
    draw_send(target, "flush", zxv_array());
  }
  return zxv_undefined();
}

static zx_value group_reset(zx_value unused, zx_value args) {
  return draw_send(u_at(args, 1), "setTransformMatrix",
                   zxv_list(u_get(hook_self(args), "_savedMatrix")));
}

static void draw_enter(zx_value self, zx_value batch) {
  zx_value matrix = hook_replaced(self, group_hooks, HOOK_COMPUTE)
                        ? hook_call(self, group_hooks, HOOK_COMPUTE, zxv_array())
                        : draw_matrix(self);
  if (hook_replaced(self, group_hooks, HOOK_APPLY)) {
    hook_call(self, group_hooks, HOOK_APPLY, zxv_list(batch, matrix));
  } else {
    draw_apply(self, batch, matrix);
  }
}

static void draw_leave(zx_value self, zx_value batch) {
  if (hook_replaced(self, group_hooks, HOOK_RESET)) {
    hook_call(self, group_hooks, HOOK_RESET, zxv_list(batch));
  } else {
    draw_send(batch, "setTransformMatrix", zxv_list(u_get(self, "_savedMatrix")));
  }
}

static void draw_all(zx_value self, zx_value batch, float alpha);

static zx_value group_draw_children(zx_value unused, zx_value args) {
  draw_all(hook_self(args), u_at(args, 1), u_at_number(args, 2));
  return zxv_undefined();
}

static void draw_children(zx_value self, zx_value batch, float alpha) {
  if (hook_replaced(self, group_hooks, HOOK_DRAW_CHILDREN)) {
    hook_call(self, group_hooks, HOOK_DRAW_CHILDREN,
              zxv_list(batch, zxv_number(alpha)));
  } else {
    draw_all(self, batch, alpha);
  }
}

static void draw_all(zx_value self, zx_value batch, float alpha) {
  zx_value children = u_get(self, "children"), area = u_get(self, "cullingArea"),
           actors = zxv_method0(children, "begin");
  int n = u_num(children, "size"), moved = !zxv_truth(u_get(self, "transform"));
  float ox = u_num(self, "x"), oy = u_num(self, "y");
  alpha *= (float)u_num(u_get(self, "color"), "a");
  if (moved) {
    u_number(self, "x", 0);
    u_number(self, "y", 0);
  }
  for (int i = 0; i < n; i++) {
    zx_value child = u_at(actors, i);
    if (!zxv_truth(u_get(child, "visible"))) {
      continue;
    }
    float x = u_num(child, "x"), y = u_num(child, "y");
    if (!u_is_null(area)) {
      float left = u_num(area, "x"), bottom = u_num(area, "y");
      if (x > left + (float)u_num(area, "width") ||
          y > bottom + (float)u_num(area, "height") ||
          x + (float)u_num(child, "_width") < left ||
          y + (float)u_num(child, "_height") < bottom) {
        continue;
      }
    }
    if (moved) {
      u_number(child, "x", x + ox);
      u_number(child, "y", y + oy);
    }
    zxv_method2(child, "draw", batch, zxv_number(alpha));
    if (moved) {
      u_number(child, "x", x);
      u_number(child, "y", y);
    }
  }
  if (moved) {
    u_number(self, "x", ox);
    u_number(self, "y", oy);
  }
  zxv_method0(children, "end");
}

static zx_value group_draw(zx_value self, zx_value args) {
  zx_value batch = u_at(args, 0);
  int transform = zxv_truth(u_get(self, "transform"));
  if (u_is_function(u_get(self, "validate"))) {
    zxv_method0(self, "validate");
  }
  if (transform) {
    draw_enter(self, batch);
  }
  draw_children(self, batch, u_at_number(args, 1));
  if (transform) {
    draw_leave(self, batch);
  }
  return zxv_undefined();
}

static zx_value widget_draw(zx_value self, zx_value args) {
  zxv_method0(self, "validate");
  return zxv_undefined();
}

static zx_value scene_clip(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), stage = u_get(self, "stage");
  zx_value stack = zxv_import("./game.c", "ScissorStack");
  if (u_int(binding, 1)) {
    zxv_method0(stack, "popScissors");
    return zxv_undefined();
  }
  int own = !zxv_length(args);
  static const char *const keys[] = {"x", "y", "_width", "_height"};
  float edge[4];
  for (int i = 0; i < 4; i++) {
    edge[i] = own ? u_num(self, keys[i]) : u_at_number(args, i);
  }
  if (edge[2] <= 0 || edge[3] <= 0 || u_is_null(stage)) {
    return zxv_boolean(0);
  }
  zx_value rectangle = zxv_import("./gdx.c", "Rectangle"),
           area =
               zxv_call(rectangle, zxv_list(zxv_number(edge[0]), zxv_number(edge[1]),
                                            zxv_number(edge[2]), zxv_number(edge[3]))),
           bounds = zxv_call0(rectangle);
  zxv_method2(stage, "calculateScissors", area, bounds);
  return zxv_method1(stack, "pushScissors", bounds);
}

static void draw_clipped(zx_value self, zx_value batch, zx_value area, float alpha) {
  draw_send(batch, "flush", zxv_array());
  if (zxv_truth(gdx_invoke(self, "clipBegin", area))) {
    draw_children(self, batch, alpha);
    draw_send(batch, "flush", zxv_array());
    zxv_method0(self, "clipEnd");
  }
}

/* Arguments are the table, the batch, the alpha of the parent, x and y. */
static zx_value table_art_background(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), bg = u_get(self, "_background"),
           batch = u_at(args, 1);
  if (!u_is_null(bg)) {
    list_tint(batch, u_get(self, "color"), u_at_number(args, 2));
    list_art(batch, bg, u_at_number(args, 3), u_at_number(args, 4),
             u_num(self, "_width"), u_num(self, "_height"));
  }
  return zxv_undefined();
}

static void table_art(zx_value self, zx_value batch, float alpha, float x, float y) {
  if (!u_is_null(u_get(self, "_background")) || hook_replaced(self, table_hooks, 0)) {
    hook_call(self, table_hooks, 0,
              zxv_list(batch, zxv_number(alpha), zxv_number(x), zxv_number(y)));
  }
}

static zx_value table_draw(zx_value self, zx_value args) {
  zx_value batch = u_at(args, 0);
  float alpha = u_at_number(args, 1);
  zxv_method0(self, "validate");
  if (!zxv_truth(u_get(self, "transform"))) {
    table_art(self, batch, alpha, u_num(self, "x"), u_num(self, "y"));
    return group_draw(self, args);
  }
  draw_enter(self, batch);
  table_art(self, batch, alpha, 0, 0);
  if (zxv_truth(u_get(self, "_clip"))) {
    float left = container_value(self, 11), bottom = container_value(self, 12);
    draw_clipped(self, batch,
                 zxv_list(zxv_number(left), zxv_number(bottom),
                          zxv_number((float)u_num(self, "_width") - left -
                                     container_value(self, 13)),
                          zxv_number((float)u_num(self, "_height") - bottom -
                                     container_value(self, 10))),
                 alpha);
  } else {
    draw_children(self, batch, alpha);
  }
  draw_leave(self, batch);
  return zxv_undefined();
}

static zx_value button_color(zx_value self, zx_value style) {
  int checked = zxv_truth(u_get(self, "_checked")),
      over = zxv_truth(zxv_method0(self, "isOver")),
      focused = zxv_truth(zxv_method0(self, "hasKeyboardFocus"));
  const char *names[8];
  int n = 0;
  if (zxv_truth(u_get(self, "_disabled"))) {
    names[n++] = "disabledFontColor";
  }
  if (zxv_truth(zxv_method0(self, "isPressed"))) {
    if (checked) {
      names[n++] = "checkedDownFontColor";
    }
    names[n++] = "downFontColor";
  }
  if (over) {
    names[n++] = checked ? "checkedOverFontColor" : "overFontColor";
  }
  if (checked) {
    if (focused) {
      names[n++] = "checkedFocusedFontColor";
    }
    names[n++] = "checkedFontColor";
    if (over) {
      names[n++] = "overFontColor";
    }
  }
  if (focused) {
    names[n++] = "focusedFontColor";
  }
  for (int i = 0; i < n; i++) {
    zx_value color = u_get(style, names[i]);
    if (!u_is_null(color) && !u_is_undefined(color)) {
      return color;
    }
  }
  return u_get(style, "fontColor");
}

static void button_shift(zx_value self, float x, float y) {
  zx_value children = u_get(self, "children");
  for (int i = 0; i < u_num(children, "size"); i++) {
    zxv_method2(scene_child(children, i), "moveBy", zxv_number(x), zxv_number(y));
  }
}

static zx_value check_image(zx_value self, zx_value style) {
  int checked = zxv_truth(u_get(self, "_checked")),
      over = zxv_truth(zxv_method0(self, "isOver"));
  zx_value art = u_get(style, "checkboxOnDisabled");
  if (zxv_truth(u_get(self, "_disabled"))) {
    return checked && !u_is_null(art) ? art : u_get(style, "checkboxOffDisabled");
  }
  if (checked && !u_is_null(u_get(style, "checkboxOn"))) {
    art = over ? u_get(style, "checkboxOnOver") : zxv_null();
    return u_is_null(art) ? u_get(style, "checkboxOn") : art;
  }
  art = over ? u_get(style, "checkboxOver") : zxv_null();
  return u_is_null(art) ? u_get(style, "checkboxOff") : art;
}

static zx_value button_draw(zx_value self, zx_value args) {
  zx_value style = u_get(self, "_style"), label = u_get(self, "_label"),
           image = u_get(self, "_image");
  if (!u_is_undefined(image)) {
    zxv_method0(self, "updateImage");
  }
  if (!u_is_undefined(label)) {
    u_set(zxv_method0(label, "getStyle"), "fontColor",
          zxv_method0(self, "getFontColor"));
  }
  zxv_method0(self, "validate");
  zxv_method1(self, "setBackground", zxv_method0(self, "getBackgroundDrawable"));
  int enabled = !zxv_truth(u_get(self, "_disabled")),
      down = zxv_truth(zxv_method0(self, "isPressed"));
  const char *x = "unpressedOffsetX", *y = "unpressedOffsetY";
  if (enabled && down) {
    x = "pressedOffsetX";
    y = "pressedOffsetY";
  } else if (enabled && zxv_truth(u_get(self, "_checked"))) {
    x = "checkedOffsetX";
    y = "checkedOffsetY";
  }
  float dx = u_num(style, x), dy = u_num(style, y);
  if (dx != 0 || dy != 0) {
    button_shift(self, dx, dy);
  }
  table_draw(self, args);
  if (dx != 0 || dy != 0) {
    button_shift(self, -dx, -dy);
  }
  zx_value stage = u_get(self, "stage");
  if (!u_is_null(stage) &&
      zxv_truth(zxv_method0(stage, "getActionsRequestRendering")) &&
      zxv_truth(zxv_method0(self, "isPressed")) !=
          zxv_truth(zxv_method0(u_get(self, "_click"), "isPressed"))) {
    scene_request_frame();
  }
  return zxv_undefined();
}

static zx_value bar_part(zx_value self, const char *name) {
  zx_value style = u_get(self, "_style"), key = zxv_string(name);
  if (zxv_truth(u_get(self, "_disabled"))) {
    const char *disabled = name[4] == 'B'   ? "disabledKnobBefore"
                           : name[4] == 'A' ? "disabledKnobAfter"
                                            : "disabledKnob";
    if (!u_is_null(u_get(style, disabled))) {
      return u_get(style, disabled);
    }
  }
  if (!u_is_undefined(u_get(self, "_draggingPointer"))) {
    zx_value down = zxv_get(style, zxv_concat(key, zxv_string("Down"))),
             over = zxv_get(style, zxv_concat(key, zxv_string("Over")));
    if (u_num(self, "_draggingPointer") != -1 && !u_is_null(down)) {
      return down;
    }
    if (zxv_truth(u_get(self, "_mouseOver")) && !u_is_null(over)) {
      return over;
    }
  }
  return zxv_get(style, key);
}

static void bar_art(zx_value self, zx_value batch, zx_value art, float x, float y,
                    float w, float h) {
  if (u_is_null(art)) {
    return;
  }
  if (zxv_truth(u_get(self, "_round"))) {
    x = floorf(x);
    y = floorf(y);
    w = ceilf(w);
    h = ceilf(h);
  }
  list_art(batch, art, x, y, w, h);
}

/* Along is the axis of travel. The horizontal background alone rounds its cross
 * axis before applying the widget's own rounding. */
static void bar_place(zx_value self, zx_value batch, zx_value art, float along,
                      float length, float cross, float room, int vertical) {
  if (u_is_null(art)) {
    return;
  }
  float size = label_edge(art, vertical ? "getMinWidth" : "getMinHeight");
  cross += (room - size) * 0.5f;
  bar_art(self, batch, art, vertical ? cross : along, vertical ? along : cross,
          vertical ? size : length, vertical ? length : size);
}

static zx_value bar_knob(zx_value unused, zx_value args) {
  return bar_part(hook_self(args), "knob");
}

static zx_value bar_knob_before(zx_value unused, zx_value args) {
  return bar_part(hook_self(args), "knobBefore");
}

static zx_value bar_knob_after(zx_value unused, zx_value args) {
  return bar_part(hook_self(args), "knobAfter");
}

static zx_value bar_position(zx_value unused, zx_value args) {
  return u_get(hook_self(args), "_position");
}

static zx_value bar_draw(zx_value self, zx_value args) {
  zx_value batch = u_at(args, 0), knob = u_get(u_get(self, "_style"), "knob"),
           current = zxv_method0(self, "getKnobDrawable"),
           bg = zxv_method0(self, "getBackgroundDrawable"),
           below = zxv_method0(self, "getKnobBeforeDrawable"),
           above = zxv_method0(self, "getKnobAfterDrawable");
  int v = zxv_truth(u_get(self, "_vertical"));
  float x = u_num(self, "x"), y = u_num(self, "y"), width = u_num(self, "_width"),
        height = u_num(self, "_height"),
        percent = zxv_as_number(zxv_method0(self, "getVisualPercent")),
        size = label_edge(knob, v ? "getMinHeight" : "getMinWidth");
  float origin = v ? y : x, length = v ? height : width, cross = v ? x : y,
        room = v ? width : height, inset = 0;
  list_tint(batch, u_get(self, "color"), u_at_number(args, 1));
  if (!u_is_null(bg)) {
    if (v) {
      bar_place(self, batch, bg, origin, length, cross, room, 1);
    } else {
      float thick = label_edge(bg, "getMinHeight");
      bar_art(self, batch, bg, x, floor(y + (height - thick) * 0.5f + 0.5), width,
              floor(thick + 0.5));
    }
    inset = label_edge(bg, v ? "getBottomHeight" : "getLeftWidth");
    length -= label_edge(bg, v ? "getTopHeight" : "getLeftWidth") +
              label_edge(bg, v ? "getBottomHeight" : "getRightWidth");
  }
  float total = length - size, before = total * percent, half = size * 0.5f;
  before = before < 0 ? 0 : before > total ? total : before;
  float position = inset + before, rest = before - half;
  u_number(self, "_position", position);
  bar_place(self, batch, below, origin + inset, before + half, cross, room, v);
  bar_place(self, batch, above, origin + position + half,
            total - (zxv_truth(u_get(self, "_round")) ? ceilf(rest) : rest), cross,
            room, v);
  if (!u_is_null(current)) {
    float extent = label_edge(current, v ? "getMinHeight" : "getMinWidth");
    bar_place(self, batch, current, origin + position + (size - extent) * 0.5f, extent,
              cross, room, v);
  }
  return zxv_undefined();
}

static zx_value pane_draw(zx_value self, zx_value args) {
  zx_value batch = u_at(args, 0), stage = u_get(self, "stage"),
           color = u_get(self, "color");
  if (u_is_null(stage)) {
    return zxv_undefined();
  }
  zxv_method0(self, "validate");
  float parent = u_at_number(args, 1), alpha = (float)u_num(color, "a") * parent;
  draw_enter(self, batch);
  for (int i = 0; i < 2; i++) {
    zx_value child = u_get(self, i ? "_second" : "_first");
    if (u_is_null(child) || !zxv_truth(u_get(child, "visible"))) {
      continue;
    }
    draw_send(batch, "flush", zxv_array());
    zx_value area = zxv_list(u_get(child, "x"), u_get(child, "y"),
                             u_get(child, "_width"), u_get(child, "_height")),
             bounds = zxv_call0(zxv_import("./gdx.c", "Rectangle")),
             stack = zxv_import("./game.c", "ScissorStack");
    zxv_method2(stage, "calculateScissors",
                zxv_call(zxv_import("./gdx.c", "Rectangle"), area), bounds);
    if (zxv_truth(zxv_method1(stack, "pushScissors", bounds))) {
      zxv_method2(child, "draw", batch, zxv_number(alpha));
      draw_send(batch, "flush", zxv_array());
      zxv_method0(stack, "popScissors");
    }
  }
  list_tint(batch, color, parent);
  list_art(batch, u_get(u_get(self, "_style"), "handle"), u_num(self, "_hx"),
           u_num(self, "_hy"), u_num(self, "_hw"), u_num(self, "_hh"));
  draw_leave(self, batch);
  return zxv_undefined();
}

static void scroll_art(zx_value self, zx_value batch, int y) {
  zx_value axis = scroll_axis(self, y), style = u_get(self, "style");
  for (int knob = 0; knob < 2; knob++) {
    float along = u_num(axis, knob ? "knob" : "trackOrigin"),
          cross = u_num(axis, knob ? "knobCross" : "cross"),
          length = u_num(axis, knob ? "knobSize" : "trackLength"),
          thick = u_num(axis, knob ? "knobThickness" : "thickness");
    zx_value art = u_get(style, knob ? (y ? "vScrollKnob" : "hScrollKnob")
                                     : (y ? "vScroll" : "hScroll"));
    list_art(batch, art, y ? cross : along, y ? along : cross, y ? thick : length,
             y ? length : thick);
  }
}

static int scroll_shows(zx_value axis) {
  return zxv_truth(u_get(axis, "active")) && u_num(axis, "knobSize") > 0;
}

/* Arguments are the pane, the batch and the four parts of the color. */
static zx_value scroll_draw_bars(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), batch = u_at(args, 1), x = scroll_axis(self, 0),
           y = scroll_axis(self, 1);
  if (u_at_number(args, 5) <= 0) {
    return zxv_undefined();
  }
  draw_send(batch, "setColor",
            zxv_list(u_at(args, 2), u_at(args, 3), u_at(args, 4), u_at(args, 5)));
  if (scroll_shows(x) && scroll_shows(y)) {
    list_art(batch, u_get(u_get(self, "style"), "corner"),
             (float)u_num(x, "trackOrigin") + (float)u_num(x, "trackLength"),
             u_num(x, "cross"), u_num(y, "thickness"), u_num(y, "trackOrigin"));
  }
  for (int i = 0; i < 2; i++) {
    if (scroll_shows(i ? y : x)) {
      scroll_art(self, batch, i);
    }
  }
  return zxv_undefined();
}

static zx_value scroll_draw(zx_value self, zx_value args) {
  zx_value batch = u_at(args, 0), style = u_get(self, "style"),
           color = u_get(self, "color");
  if (u_is_null(u_get(self, "actor"))) {
    return zxv_undefined();
  }
  zxv_method0(self, "validate");
  draw_enter(self, batch);
  zx_value axes[] = {scroll_axis(self, 0), scroll_axis(self, 1)};
  for (int i = 0; i < 2; i++) {
    float percent = scroll_ratio(axes[i], 1), track = u_num(axes[i], "trackLength"),
          size = u_num(axes[i], "knobSize");
    if (zxv_truth(u_get(axes[i], "active"))) {
      u_number(axes[i], "knob",
               (float)u_num(axes[i], "trackOrigin") +
                   (int)((track - size) * (i ? 1 - percent : percent)));
    }
  }
  scroll_place(self);
  float alpha = u_at_number(args, 1);
  if (!u_is_null(u_get(style, "background"))) {
    list_tint(batch, color, alpha);
    list_art(batch, u_get(style, "background"), 0, 0, u_num(self, "_width"),
             u_num(self, "_height"));
  }
  draw_clipped(self, batch,
               zxv_list(u_get(axes[0], "origin"), u_get(axes[1], "origin"),
                        u_get(axes[0], "extent"), u_get(axes[1], "extent")),
               alpha);
  list_tint(batch, color, alpha);
  if (zxv_truth(u_get(self, "fade"))) {
    float a = (float)u_num(self, "fadeAlpha") / (float)u_num(self, "alphaSeconds");
    a = a * a * a * (a * (a * 6 - 15) + 10);
    alpha *= a < 0 ? 0 : a > 1 ? 1 : a;
  }
  hook_call(self, scroll_hooks, PANE_BARS,
            zxv_list(batch, u_get(color, "r"), u_get(color, "g"), u_get(color, "b"),
                     zxv_number(alpha * (float)u_num(color, "a"))));
  draw_leave(self, batch);
  return zxv_undefined();
}

static zx_value select_pane_draw(zx_value self, zx_value args) {
  zx_value point = zxv_method1(u_get(self, "_box"), "localToStageCoordinates",
                               zxv_call0(zxv_import("./gdx.c", "Vector2"))),
           old = u_get(self, "_stagePosition");
  if (u_num(point, "x") != u_num(old, "x") || u_num(point, "y") != u_num(old, "y")) {
    zxv_method0(self, "hide");
  }
  return scroll_draw(self, args);
}

static zx_value stage_draw(zx_value self, zx_value args) {
  zx_value camera = zxv_method0(u_get(self, "viewport"), "getCamera"),
           root = u_get(self, "root"), batch = u_get(self, "batch");
  zxv_method0(camera, "update");
  if (!zxv_truth(u_get(root, "visible"))) {
    return zxv_undefined();
  }
  draw_send(batch, "setProjectionMatrix", zxv_list(u_get(camera, "combined")));
  draw_send(batch, "begin", zxv_array());
  zxv_method2(root, "draw", batch, zxv_number(1));
  draw_send(batch, "end", zxv_array());
  stage_draw_debug(self);
  return zxv_undefined();
}
#endif
