#ifndef GDX_SCENE_TOUCHPAD_H
#define GDX_SCENE_TOUCHPAD_H

static void pad_position(zx_value self, float x, float y, float px, float py) {
  u_number(self, "knobX", x);
  u_number(self, "knobY", y);
  u_number(self, "percentX", px);
  u_number(self, "percentY", py);
}

static zx_value pad_event(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == INPUT_DOWN && zxv_truth(u_get(self, "touched"))) {
    return zxv_boolean(0);
  }
  if (op != INPUT_MOVE) {
    u_set(self, "touched", zxv_boolean(op == INPUT_DOWN));
  }
  float cx = u_num(self, "cx"), cy = u_num(self, "cy"), r = u_num(self, "radius"),
        dead = u_num(self, "dead");
  float x = u_at_number(args, 1), y = u_at_number(args, 2), dx = x - cx, dy = y - cy,
        d2 = dx * dx + dy * dy;
  float px = 0, py = 0;
  if ((op == INPUT_UP && zxv_truth(u_get(self, "resetOnUp"))) || d2 <= dead * dead) {
    x = cx;
    y = cy;
  } else {
    px = dx / r;
    py = dy / r;
    float length = sqrt(px * px + py * py);
    if (length > 1) {
      float scale = 1.0f / length;
      px *= scale;
      py *= scale;
    }
    if (d2 > r * r) {
      float norm = sqrt(px * px + py * py);
      x = cx + (px / norm) * r;
      y = cy + (py / norm) * r;
    }
  }
  float ox = u_num(self, "knobX"), oy = u_num(self, "knobY"),
        opx = u_num(self, "percentX"), opy = u_num(self, "percentY");
  pad_position(self, x, y, px, py);
  if ((opx != px || opy != py) && zxv_truth(scene_change(self))) {
    pad_position(self, ox, oy, opx, opy);
  }
  return op == INPUT_DOWN ? zxv_boolean(1) : zxv_undefined();
}

static zx_value pad_layout(zx_value self, zx_value args) {
  float x = u_num(self, "_width") / 2, y = u_num(self, "_height") / 2, r = fmin(x, y);
  u_number(self, "cx", x);
  u_number(self, "cy", y);
  u_number(self, "touchRadius", r);
  zx_value knob = u_get(u_get(self, "_style"), "knob");
  if (!u_is_null(knob)) {
    r -= fmax(zxv_as_number(zxv_method0(knob, "getMinWidth")),
              zxv_as_number(zxv_method0(knob, "getMinHeight"))) /
         2;
  }
  u_number(self, "radius", r);
  u_set(self, "dead", u_get(self, "deadzone"));
  pad_position(self, x, y, 0, 0);
  return zxv_undefined();
}

static zx_value pad_hit(zx_value self, zx_value args) {
  if (!zxv_truth(zxv_method0(self, "isVisible")) ||
      (zxv_truth(u_at(args, 2)) && !zxv_truth(zxv_method0(self, "isTouchable")))) {
    return zxv_null();
  }
  float dx = u_at_number(args, 0) - u_num(self, "cx"),
        dy = u_at_number(args, 1) - u_num(self, "cy"), r = u_num(self, "touchRadius");
  return dx * dx + dy * dy <= r * r ? self : zxv_null();
}

static zx_value pad_config(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), arg = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == 0) {
    if (u_at_number(args, 0) < 0) {
      bar_invalid(zxv_string("deadzoneRadius must be > 0"));
    }
    u_set(self, "deadzone", arg);
    zxv_method0(self, "invalidate");
  } else if (op == 1) {
    if (u_is_null(arg)) {
      bar_invalid(zxv_string("style cannot be null"));
    }
    u_set(self, "_style", arg);
    zxv_method0(self, "invalidateHierarchy");
  } else {
    zx_value bg = u_get(u_get(self, "_style"), "background");
    if (u_is_null(bg)) {
      return zxv_number(0);
    }
    return op == 2 ? zxv_method0(bg, "getMinWidth") : zxv_method0(bg, "getMinHeight");
  }
  return zxv_undefined();
}

static zx_value pad_draw(zx_value self, zx_value args) {
  zxv_method0(self, "validate");
  zx_value batch = u_at(args, 0), color = zxv_method0(self, "getColor"),
           style = u_get(self, "_style");
  zxv_call_receiver(
      u_get(batch, "setColor"), batch,
      zxv_list(u_get(color, "r"), u_get(color, "g"), u_get(color, "b"),
               zxv_number((float)u_num(color, "a") * (float)u_at_number(args, 1))));
  for (int i = 0; i < 2; i++) {
    zx_value d = u_get(style, i ? "knob" : "background");
    if (u_is_null(d)) {
      continue;
    }
    float x = zxv_as_number(zxv_method0(self, "getX")),
          y = zxv_as_number(zxv_method0(self, "getY")), w = u_num(self, "_width"),
          h = u_num(self, "_height");
    if (i) {
      w = zxv_as_number(zxv_method0(d, "getMinWidth"));
      h = zxv_as_number(zxv_method0(d, "getMinHeight"));
      x += u_num(self, "knobX") - w / 2;
      y += u_num(self, "knobY") - h / 2;
    }
    zxv_call_receiver(
        u_get(d, "draw"), d,
        zxv_list(batch, zxv_number(x), zxv_number(y), zxv_number(w), zxv_number(h)));
  }
  return zxv_undefined();
}

static zx_value pad_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(binding, zxv_array());

  zx_value shared;
  if (gdx_class(self, "pad", 0, &shared)) {
    static const char *const methods[] = {"setDeadzone", "setStyle", "getPrefWidth",
                                          "getPrefHeight"};
    for (int i = 0; i < 4; i++) {
      gdx_share(shared, methods[i], pad_config, i, 0);
    }
    gdx_share_self(shared, "layout", pad_layout);
    gdx_share_self(shared, "hit", pad_hit);
    gdx_share_self(shared, "draw", pad_draw);
    gdx_implement(shared, SCENE_BASE "ui.Styleable");
    scene_share_property(shared, "resetOnUp", "getResetOnTouchUp", "setResetOnTouchUp",
                         4);
    scene_share_read(shared, "_style", "getStyle");
    scene_share_read(shared, "touched", "isTouched");
    scene_share_read(shared, "knobX", "getKnobX");
    scene_share_read(shared, "knobY", "getKnobY");
    scene_share_read(shared, "percentX", "getKnobPercentX");
    scene_share_read(shared, "percentY", "getKnobPercentY");
    gdx_identify(shared, SCENE_BASE "ui.Touchpad");
  }

  u_set(self, "touched", zxv_boolean(0));
  u_set(self, "resetOnUp", zxv_boolean(1));

  pad_position(self, 0, 0, 0, 0);
  zxv_method1(self, "setDeadzone", u_at(args, 0));
  zxv_method1(self, "setStyle",
              skin_style(args, 1, SCENE_BASE "ui.Touchpad.TouchpadStyle", "default"));
  zxv_method2(self, "setSize", zxv_method0(self, "getPrefWidth"),
              zxv_method0(self, "getPrefHeight"));
  zx_value listener =
      listener_new(zxv_list(zxv_null(), zxv_number(INPUT_BASE)), zxv_array());
  for (int i = INPUT_DOWN; i <= INPUT_MOVE; i++) {
    u_set(listener, input_methods[i], u_bind(pad_event, self, i, 0));
  }
  zxv_method1(self, "addListener", listener);

  return self;
}
#endif
