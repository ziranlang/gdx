#ifndef GDX_SCENE_PANELS_H
#define GDX_SCENE_PANELS_H

static float panel_min(zx_value drawable, int vertical) {
  if (u_is_null(drawable) || u_is_undefined(drawable)) {
    return 0;
  }
  return zxv_as_number(
      gdx_invoke(drawable, vertical ? "getMinHeight" : "getMinWidth", zxv_array()));
}

static zx_value image_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), d = u_get(self, "_drawable"), a = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op < 2) {
    return zxv_number(panel_min(d, op));
  }
  if (op == 2) {
    if (zxv_length(args) > 1) {
      a = zxv_method1(a, "getDrawable", u_at(args, 1));
    }
    if (zxv_equal(a, d)) {
      return zxv_undefined();
    }
    if (u_is_null(a) || panel_min(a, 0) != panel_min(d, 0) ||
        panel_min(a, 1) != panel_min(d, 1)) {
      zxv_method0(self, "invalidateHierarchy");
    }
    u_set(self, "_drawable", a);
  } else if (op == 3 || op == 4) {
    if (op == 3 && u_is_null(a)) {
      bar_invalid(zxv_string("scaling cannot be null."));
    }
    u_set(self, op == 3 ? "_scaling" : "_align", a);
    zxv_method0(self, "invalidate");
  } else if (op == 5) {
    zx_value name = u_get(self, "name");
    if (!u_is_null(name)) {
      return name;
    }
    return zxv_concat(scene_title(self, "Image "),
                      u_is_null(d) ? zxv_string("null") : zxv_method0(d, "toString"));
  } else if (!u_is_null(d)) {
    float width = u_num(self, "_width"), height = u_num(self, "_height");
    zx_value size =
        gdx_invoke(u_get(self, "_scaling"), "apply",
                   zxv_list(zxv_number(panel_min(d, 0)), zxv_number(panel_min(d, 1)),
                            zxv_number(width), zxv_number(height)));
    float w = u_num(size, "x"), h = u_num(size, "y");
    int align = u_num(self, "_align");
    u_number(self, "_imageW", w);
    u_number(self, "_imageH", h);
    u_number(self, "_imageX",
             align & 8 ? 0 : gdx_i32(align & 16 ? width - w : (width - w) / 2));
    u_number(self, "_imageY",
             gdx_i32(align & 2   ? height - h
                     : align & 4 ? 0
                                 : (height - h) / 2));
  }
  return zxv_undefined();
}

static zx_value image_draw(zx_value self, zx_value args) {
  zxv_method0(self, "validate");
  zx_value batch = u_at(args, 0), d = u_get(self, "_drawable"),
           color = zxv_method0(self, "getColor");
  float alpha = (float)u_num(color, "a") * (float)u_at_number(args, 1);
  zxv_call_receiver(u_get(batch, "setColor"), batch,
                    zxv_list(u_get(color, "r"), u_get(color, "g"), u_get(color, "b"),
                             zxv_number(alpha)));
  if (u_is_null(d)) {
    return zxv_undefined();
  }
  float dx = u_num(self, "_imageX"), dy = u_num(self, "_imageY"),
        w = u_num(self, "_imageW"), h = u_num(self, "_imageH");
  float x = (float)zxv_as_number(zxv_method0(self, "getX")) + dx,
        y = (float)zxv_as_number(zxv_method0(self, "getY")) + dy;
  float sx = zxv_as_number(zxv_method0(self, "getScaleX")),
        sy = zxv_as_number(zxv_method0(self, "getScaleY")),
        rotation = zxv_as_number(zxv_method0(self, "getRotation"));
  if (zxv_truth(u_get(d, "_transformDrawable")) &&
      (sx != 1 || sy != 1 || rotation != 0)) {
    float ox = (float)zxv_as_number(zxv_method0(self, "getOriginX")) - dx,
          oy = (float)zxv_as_number(zxv_method0(self, "getOriginY")) - dy;
    zxv_call_receiver(u_get(d, "draw"), d,
                      zxv_list(batch, zxv_number(x), zxv_number(y), zxv_number(ox),
                               zxv_number(oy), zxv_number(w), zxv_number(h),
                               zxv_number(sx), zxv_number(sy), zxv_number(rotation)));
  } else {
    zxv_call_receiver(u_get(d, "draw"), d,
                      zxv_list(batch, zxv_number(x), zxv_number(y), zxv_number(w * sx),
                               zxv_number(h * sy)));
  }
  return zxv_undefined();
}

static zx_value image_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(binding, zxv_array());
  int n = zxv_length(args);
  while (n > 0 && u_is_undefined(u_at(args, n - 1))) {
    n--;
  }
  zx_value drawable = n ? u_at(args, 0) : zxv_null();
  if (n == 2 && is_skin(drawable)) {
    drawable = zxv_method1(drawable, "getDrawable", u_at(args, 1));
    n = 1;
  }
  if (n == 1 && !u_is_null(drawable) &&
      !u_is_function(u_get(drawable, "getMinWidth"))) {
    if (u_is_function(u_get(drawable, "getTotalWidth"))) {
      drawable = zxv_call1(zxv_import("./records.c", "NinePatchDrawable"), drawable);
    } else if (u_is_function(u_get(drawable, "getRegionWidth")) ||
               u_is_function(u_get(drawable, "getTextureData"))) {
      drawable =
          zxv_call1(zxv_import("./records.c", "TextureRegionDrawable"), drawable);
    }
  }
  u_set(self, "_drawable", drawable);
  zx_value methods;
  if (gdx_class(self, "image", 0, &methods)) {
    static const char *const names[] = {"getPrefWidth", "getPrefHeight", "setDrawable",
                                        "setScaling",   "setAlign",      "toString",
                                        "layout"};
    gdx_share_self(methods, "draw", image_draw);
    gdx_share_again(methods, "getMinWidth", "getMaxWidth");
    gdx_share_again(methods, "getMinHeight", "getMaxHeight");
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], image_method, i, 0);
    }
    gdx_identify(methods, SCENE_BASE "ui.Image");
    scene_share_read(methods, "_drawable", "getDrawable");
    scene_share_read(methods, "_align", "getAlign");
  }

  u_set(self, "_scaling",
        n > 1 ? u_at(args, 1) : u_get(zxv_import("./gdx.c", "Scaling"), "stretch"));
  u_number(self, "_align", n > 2 ? u_int(args, 2) : 1);

  static const char *const keys[] = {"_imageX", "_imageY", "_imageW", "_imageH"};
  static const char *const read[] = {"getImageX", "getImageY", "getImageWidth",
                                     "getImageHeight"};
  for (int i = 0; i < 4; i++) {
    u_number(self, keys[i], 0);
    scene_read(self, keys[i], read[i]);
  }

  widget_resize(self, self, 1);

  return self;
}

static float pane_handle(zx_value self, int vertical) {
  return panel_min(u_get(u_get(self, "_style"), "handle"), vertical);
}

static float pane_size(zx_value actor, int axis, int pref) {
  if (u_is_null(actor)) {
    return 0;
  }
  if (!u_is_function(u_get(actor, "getPrefWidth"))) {
    return pref ? u_num(actor, axis ? "_height" : "_width") : 0;
  }
  return zxv_as_number(
      gdx_invoke(actor, stack_dimensions[2 * pref + axis], zxv_array()));
}

static zx_value pane_clamp(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), a = u_get(self, "_first"),
           b = u_get(self, "_second");
  int v = zxv_truth(u_get(self, "_vertical"));
  float room = (float)u_num(self, v ? "_height" : "_width") - pane_handle(self, v);
  float lo = u_num(self, "_minSplit"), hi = u_num(self, "_maxSplit"),
        amount = u_num(self, "_split");
  if (!u_is_null(a) && u_is_function(u_get(a, "getMinWidth"))) {
    lo = fmaxf(lo, fminf(pane_size(a, v, 0) / room, 1));
  }
  if (!u_is_null(b) && u_is_function(u_get(b, "getMinWidth"))) {
    hi = fminf(hi, 1 - fminf(pane_size(b, v, 0) / room, 1));
  }
  amount = lo > hi ? (lo + hi) * .5f : fmaxf(lo, fminf(hi, amount));
  u_number(self, "_split", amount);
  return zxv_undefined();
}

static void pane_layout(zx_value self) {
  hook_call(self, split_hooks, 0, zxv_array());
  zx_value a = u_get(self, "_first"), b = u_get(self, "_second");
  int v = zxv_truth(u_get(self, "_vertical"));
  float width = u_num(self, "_width"), height = u_num(self, "_height"),
        handle = pane_handle(self, v), room = (v ? height : width) - handle;
  float first = gdx_i32(room * (float)u_num(self, "_split")), second = room - first;
  u_number(self, "_hx", v ? 0 : first);
  u_number(self, "_hy", v ? second : 0);
  u_number(self, "_hw", v ? width : handle);
  u_number(self, "_hh", v ? handle : height);
  if (!u_is_null(a)) {
    scene_place_child(a, 0, v ? height - first : 0, v ? width : first,
                      v ? first : height, 0);
  }
  if (!u_is_null(b)) {
    scene_place_child(b, v ? 0 : first + handle, 0, v ? width : second,
                      v ? second : height, 0);
  }
}

/* Retain the unclamped pointer displacement so a drag beyond the widget
 * must traverse the overshoot before the divider moves again. */
static zx_value pane_pointer(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), v = zxv_truth(u_get(self, "_vertical"));
  float x = u_value_number(u_at(args, 1)), y = u_value_number(u_at(args, 2)),
        hx = u_num(self, "_hx"), hy = u_num(self, "_hy");
  int hit = x >= hx && y >= hy && x <= hx + u_num(self, "_hw") &&
            y <= hy + u_num(self, "_hh");
  if (op == INPUT_MOUSE) {
    u_set(self, "_over", zxv_boolean(hit));
    return zxv_boolean(0);
  }
  int id = u_int(args, 3), active = u_num(self, "_pointer");
  if (op == INPUT_DOWN) {
    if (!hit || active != -1 || (id == 0 && u_int(args, 4) != 0)) {
      return zxv_boolean(0);
    }
    u_number(self, "_pointer", id);
    u_number(self, "_dragX", hx);
    u_number(self, "_dragY", hy);
  } else if (id != active) {
    return zxv_undefined();
  } else if (op == INPUT_UP) {
    u_number(self, "_pointer", -1);
    return zxv_undefined();
  } else {
    const char *key = v ? "_dragY" : "_dragX";
    float delta = v ? y - u_num(self, "_lastY") : x - u_num(self, "_lastX"),
          pos = u_num(self, key) + delta;
    u_number(self, key, pos);
    float room = u_num(self, v ? "_height" : "_width") - pane_handle(self, v),
          ratio = fminf(room, fmaxf(0, pos)) / room;
    zxv_method1(self, "setSplitAmount", zxv_number(v ? 1 - ratio : ratio));
  }
  u_number(self, "_lastX", x);
  u_number(self, "_lastY", y);
  return zxv_boolean(1);
}

static void pane_child(zx_value self, const char *key, zx_value value) {
  zx_value old = u_get(self, key), child = scene_actor_ref(value);
  if (!u_is_null(old)) {
    zxv_method1(self, "_groupRemove", old);
  }
  u_set(self, key, child);
  if (!u_is_null(child)) {
    zxv_method1(self, "_groupAdd", child);
  }
  zxv_method0(self, "invalidate");
}

enum {
  PANE_LAYOUT = 4,
  PANE_STYLE,
  PANE_VERTICAL,
  PANE_SPLIT,
  PANE_MIN,
  PANE_MAX,
  PANE_FIRST,
  PANE_SECOND,
  PANE_REMOVE,
  PANE_AT,
  PANE_FORBID
};

static zx_value pane_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0);
  int op = u_int(binding, 1), v = zxv_truth(u_get(self, "_vertical"));
  if (op < PANE_LAYOUT) {
    int axis = op % 2;
    float first = pane_size(u_get(self, "_first"), axis, op / 2),
          second = pane_size(u_get(self, "_second"), axis, op / 2);
    return zxv_number(axis == v ? first + pane_handle(self, v) + second
                                : fmaxf(first, second));
  }
  if (op == PANE_LAYOUT) {
    pane_layout(self);
  } else if (op == PANE_STYLE || op == PANE_VERTICAL) {
    if (op == PANE_VERTICAL && v == zxv_truth(a)) {
      return zxv_undefined();
    }
    u_set(self, op == PANE_STYLE ? "_style" : "_vertical", a);
    zxv_method0(self, "invalidateHierarchy");
  } else if (op == PANE_SPLIT) {
    u_number(self, "_split", (float)u_value_number(a));
    zxv_method0(self, "invalidate");
  } else if (op == PANE_MIN || op == PANE_MAX) {
    float amount = u_value_number(a);
    if (amount < 0 || amount > 1) {
      zxv_throw(
          zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                     zxv_string(op == PANE_MIN ? "minAmount has to be >= 0 and <= 1"
                                               : "maxAmount has to be >= 0 and <= 1")));
    }
    u_number(self, op == PANE_MIN ? "_minSplit" : "_maxSplit", amount);
  } else if (op == PANE_FIRST || op == PANE_SECOND) {
    pane_child(self, op == PANE_FIRST ? "_first" : "_second", a);
  } else if (op == PANE_REMOVE || op == PANE_AT) {
    if (u_is_null(a)) {
      bar_invalid(zxv_string("actor cannot be null."));
    }
    zx_value child =
        op == PANE_AT ? gdx_invoke(self, "_groupAt", args) : scene_actor_ref(a);
    const char *key = zxv_equal(child, u_get(self, "_first"))    ? "_first"
                      : zxv_equal(child, u_get(self, "_second")) ? "_second"
                                                                 : NULL;
    if (key) {
      pane_child(self, key, zxv_null());
    }
    return op == PANE_AT ? child : zxv_boolean(key != NULL || zxv_length(args) == 1);
  } else {
    zxv_throw(zxv_record("name", zxv_string("UnsupportedOperationException"), "message",
                         zxv_string("Use SplitPane#setWidget.")));
  }
  return zxv_undefined();
}

/* Arguments are both widgets, the direction and a style or a skin. */
static zx_value pane_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  zxv_method1(
      self, "setStyle",
      skin_style(args, 3, SCENE_BASE "ui.SplitPane.SplitPaneStyle",
                 zxv_truth(u_at(args, 2)) ? "default-vertical" : "default-horizontal"));
  zxv_method1(self, "setFirstWidget", u_at(args, 0));
  zxv_method1(self, "setSecondWidget", u_at(args, 1));
  scene_fit(self);
  return zxv_undefined();
}

static zx_value pane_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(binding, zxv_array());
  zx_value methods;
  if (gdx_class(self, "pane", 0, &methods)) {
    static const char *const names[] = {
        "getMinWidth",       "getMinHeight",   "getPrefWidth",
        "getPrefHeight",     "layout",         "setStyle",
        "setVertical",       "setSplitAmount", "setMinSplitAmount",
        "setMaxSplitAmount", "setFirstWidget", "setSecondWidget",
        "removeActor",       "removeActorAt",  "addActor",
        "addActorAt",        "addActorBefore"};
    gdx_share_self(methods, "draw", pane_draw);
    gdx_share_again(methods, "_groupAdd", "addActor");
    gdx_share_again(methods, "_groupRemove", "removeActor");
    gdx_share_again(methods, "_groupAt", "removeActorAt");
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], pane_method, i, 0);
    }
    gdx_implement(methods, SCENE_BASE "ui.Styleable");
    gdx_identify(methods, SCENE_BASE "ui.SplitPane");
    scene_share_read(methods, "_split", "getSplitAmount");
    scene_share_read(methods, "_minSplit", "getMinSplitAmount");
    scene_share_read(methods, "_maxSplit", "getMaxSplitAmount");
    scene_share_read(methods, "_vertical", "isVertical");
    scene_share_read(methods, "_over", "isCursorOverHandle");
    scene_share_read(methods, "_style", "getStyle");
    hook_share(methods, split_hooks);
  }

  u_set(self, "_first", zxv_null());
  u_set(self, "_second", zxv_null());
  u_set(self, "_vertical", u_at(args, 2));
  u_set(self, "_style", zxv_null());
  u_number(self, "_split", .5);
  u_number(self, "_minSplit", 0);
  u_number(self, "_maxSplit", 1);
  u_number(self, "_pointer", -1);
  u_set(self, "_over", zxv_boolean(0));
  u_number(self, "_hx", 0);
  u_number(self, "_hy", 0);
  u_number(self, "_hw", 0);
  u_number(self, "_hh", 0);

  u_set(self, "_given", args);
  scene_start(self, zxv_bind(pane_begin, self));
  zx_value listener = listener_new(zxv_list(self, zxv_number(INPUT_BASE)), zxv_array());
  for (int i = 0; i <= INPUT_MOUSE; i++) {
    u_set(listener, input_methods[i], u_bind(pane_pointer, self, i, 0));
  }
  zxv_method1(self, "addListener", listener);

  return self;
}
#endif
