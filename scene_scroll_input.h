#ifndef GDX_SCENE_SCROLL_INPUT_H
#define GDX_SCENE_SCROLL_INPUT_H

static void scroll_visible(zx_value self, int show) {
  u_number(self, "fadeAlpha", show ? u_num(self, "alphaSeconds") : 0);
  u_number(self, "fadeDelay", show ? u_num(self, "delaySeconds") : 0);
}

static float scroll_clamp(zx_value self, zx_value axis, float amount) {
  if (!zxv_truth(u_get(self, "clamp"))) {
    return amount;
  }
  float limit = zxv_truth(u_get(axis, "over")) ? u_num(self, "distance") : 0;
  return scroll_limit(amount, -limit, (float)u_num(axis, "max") + limit);
}

static void scroll_advance(zx_value self, zx_value axis, float dt, float alpha,
                           int smooth) {
  float value = u_num(axis, "amount"), max = u_num(axis, "max"),
        distance = u_num(self, "distance");
  if (u_num(self, "timer") > 0) {
    value =
        scroll_clamp(self, axis, value - (float)u_num(axis, "velocity") * alpha * dt);
    if (value == -distance || value >= max + distance || u_num(self, "timer") <= dt) {
      u_number(axis, "velocity", 0);
    }
  }
  float visual = u_num(axis, "visual");
  if (smooth) {
    float step = fmax(200 * dt, (float)fabs(value - visual) * 7 * dt);
    visual = visual < value ? fmin(value, visual + step) : fmax(value, visual - step);
  } else {
    visual = value;
  }
  u_number(axis, "visual", visual);
  if (!zxv_truth(u_get(self, "panning")) && zxv_truth(u_get(axis, "over")) &&
      zxv_truth(u_get(axis, "active")) && (value < 0 || value > max)) {
    scroll_visible(self, 1);
    float minSpeed = u_num(self, "speedMin"), maxSpeed = u_num(self, "speedMax"),
          offset = value < 0 ? -value : value - max;
    float step = (minSpeed + (maxSpeed - minSpeed) * offset / distance) * dt;
    value = value < 0 ? fmin(0, value + step) : fmax(max, value - step);
  }
  u_number(axis, "amount", value);
}

static zx_value scroll_tick(zx_value self, zx_value args) {
  zxv_call(u_get(self, "_actorAct"), args);
  float dt = u_at_number(args, 0), timer = u_num(self, "timer"),
        alpha = u_num(self, "fadeAlpha");
  int drag = u_num(self, "dragAxis"), pan = zxv_truth(u_get(self, "panning"));
  if (alpha > 0 && zxv_truth(u_get(self, "fade")) && !pan && drag < 0) {
    float delay = (float)u_num(self, "fadeDelay") - dt;
    u_number(self, "fadeDelay", delay);
    if (delay <= 0) {
      u_number(self, "fadeAlpha", fmax(0, alpha - dt));
    }
  }
  if (timer > 0) {
    scroll_visible(self, 1);
  }
  int smooth = zxv_truth(u_get(self, "smooth")) && !pan && timer <= dt;
  if (drag >= 0) {
    zx_value a = scroll_axis(self, drag);
    smooth = smooth && zxv_truth(u_get(a, "active")) &&
             u_num(a, "max") / (u_num(a, "trackLength") - u_num(a, "knobSize")) >
                 u_num(a, "extent") * .1f;
  }
  float decay = timer > 0 ? timer / (float)u_num(self, "flingTime") : 0;
  for (int i = 0; i < 2; i++) {
    scroll_advance(self, scroll_axis(self, i), dt, decay, smooth);
  }
  if (timer > 0) {
    u_number(self, "timer", timer - dt);
  }
  return zxv_undefined();
}

static int scroll_contains(zx_value axis, float along, float cross, int knob) {
  float start = u_num(axis, knob ? "knob" : "trackOrigin"),
        low = u_num(axis, knob ? "knobCross" : "cross");
  return along >= start &&
         along <= start + u_num(axis, knob ? "knobSize" : "trackLength") &&
         cross >= low &&
         cross <= low + u_num(axis, knob ? "knobThickness" : "thickness");
}

static zx_value scroll_cancel(zx_value self, zx_value args) {
  u_number(self, "dragAxis", -1);
  u_number(self, "pointer", -1);
  u_number(self, "panPointer", -1);
  u_set(self, "panning", zxv_boolean(0));
  return zxv_undefined();
}

/* Children that were pressed get a touch up once scrolling begins. */
static zx_value scroll_release_focus(zx_value self, zx_value args) {
  zx_value stage = u_get(self, "stage");
  if (!u_is_null(stage)) {
    zxv_method2(stage, "cancelTouchFocusExcept", u_get(self, "flickListener"), self);
  }
  return zxv_undefined();
}

static zx_value scroll_pointer(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), event = u_at(args, 0);
  int op = u_int(binding, 1), pointer = u_int(args, 3);
  float x = u_at_number(args, 1), y = u_at_number(args, 2);
  if (op == INPUT_DOWN || op == INPUT_MOUSE) {
    if (op == INPUT_DOWN &&
        (u_num(self, "pointer") != -1 || (pointer == 0 && u_int(args, 4) != 0))) {
      return zxv_boolean(0);
    }
    zx_value stage = u_get(self, "stage");
    if (op == INPUT_DOWN && !u_is_null(stage)) {
      zxv_method1(stage, "setScrollFocus", self);
    }
    if (!zxv_truth(u_get(self, "flick"))) {
      scroll_visible(self, 1);
    }
    if (op == INPUT_MOUSE || !u_num(self, "fadeAlpha") ||
        !zxv_truth(u_get(self, "barTouch"))) {
      return zxv_boolean(0);
    }
    for (int i = 0; i < 2; i++) {
      zx_value a = scroll_axis(self, i);
      float along = i ? y : x, cross = i ? x : y;
      if (!zxv_truth(u_get(a, "active")) || !scroll_contains(a, along, cross, 0)) {
        continue;
      }
      zxv_method0(event, "stop");
      scroll_visible(self, 1);
      if (scroll_contains(a, along, cross, 1)) {
        u_number(self, "dragAxis", i);
        u_number(self, "pointer", pointer);
        u_number(self, "offset", u_num(a, "knob") - along);
      } else {
        float direction = along < u_num(a, "knob") ? -1 : 1;
        scroll_move(a, u_num(a, "amount") +
                           u_num(a, "extent") * (i ? -direction : direction));
      }
      return zxv_boolean(1);
    }
    return zxv_boolean(0);
  }
  if (pointer == u_num(self, "pointer")) {
    if (op == INPUT_UP) {
      return scroll_cancel(self, args);
    }
    int i = u_num(self, "dragAxis");
    zx_value a = scroll_axis(self, i);
    float travel = u_num(a, "trackLength") - u_num(a, "knobSize");
    if (travel != 0) {
      float delta = (i ? y : x) + u_num(self, "offset") - u_num(a, "trackOrigin");
      float percent = scroll_limit(delta / travel, 0, 1);
      scroll_move(a, u_num(a, "max") * (i ? 1 - percent : percent));
    }
  }
  return zxv_undefined();
}

static zx_value scroll_wheel(zx_value self, zx_value args) {
  zxv_method0(u_at(args, 0), "cancel");
  scroll_visible(self, 1);
  int active = 0;
  for (int i = 0; i < 2; i++) {
    zx_value a = scroll_axis(self, i);
    if (!zxv_truth(u_get(a, "active"))) {
      continue;
    }
    active = 1;
    float amount = u_at_number(args, 3 + i);
    if (!amount && !zxv_truth(u_get(scroll_axis(self, !i), "active"))) {
      amount = u_at_number(args, 4 - i);
    }
    float extent = u_num(a, "extent"), max = u_num(a, "max");
    float wheel = fmin(extent, fmax(extent * .9f, max * .1f) / 4);
    scroll_move(a, (float)u_num(a, "amount") + wheel * amount);
  }
  return zxv_boolean(active);
}

static int scroll_handle_hit(zx_value self, float x, float y) {
  int drag = u_num(self, "dragAxis");
  if (drag < 0) {
    return 0;
  }
  zx_value a = scroll_axis(self, drag);
  return zxv_truth(u_get(a, "active")) &&
         scroll_contains(a, drag ? y : x, drag ? x : y, 0);
}

/* As in GestureDetector, keep the last ten event deltas, including the
 * release. Equal timestamps produce no fling. */
static void scroll_sample(zx_value self, float x, float y, double now) {
  int index = u_num(self, "sampleIndex");
  zx_value samples = u_get(self, "samples");
  zxv_set(samples, zxv_number(index),
          zxv_list(zxv_number(x - u_num(self, "lastX")),
                   zxv_number(u_num(self, "lastY") - y),
                   zxv_number(now - u_num(self, "lastTime"))));
  u_number(self, "sampleIndex", (index + 1) % 10);
}

static void scroll_release(zx_value self) {
  zx_value samples = u_get(self, "samples");
  float dx = 0, dy = 0, elapsed = 0;
  for (int i = 0; i < zxv_length(samples); i++) {
    zx_value sample = u_at(samples, i);
    dx += u_at_number(sample, 0);
    dy += u_at_number(sample, 1);
    elapsed += u_at_number(sample, 2);
  }
  if (elapsed <= 0) {
    return;
  }
  float vx = dx * 1000 / elapsed, vy = dy * 1000 / elapsed;
  zx_value a = scroll_axis(self, 0), b = scroll_axis(self, 1);
  if (!zxv_truth(u_get(a, "active")) || fabs(vx) <= 150) {
    vx = 0;
  }
  if (!zxv_truth(u_get(b, "active")) || fabs(vy) <= 150) {
    vy = 0;
  }
  if (vx || vy) {
    if (zxv_truth(u_get(self, "cancelFocus"))) {
      scroll_release_focus(self, zxv_array());
    }
    u_number(a, "velocity", vx);
    u_number(b, "velocity", vy);
    u_number(self, "timer", u_num(self, "flingTime"));
  }
}

/* Milliseconds of the input event being handled. */
static double scroll_time(void) {
  zx_value input = u_get(zxv_import("./game.c", "Gdx"), "input");
  return zxv_as_number(zxv_method0(input, "getCurrentEventTime")) / 1000000;
}

static zx_value scroll_pan(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), id = u_int(args, 3);
  float x = u_at_number(args, 1), y = u_at_number(args, 2);
  if (op == INPUT_DOWN) {
    u_number(self, "timer", 0);
    u_number(self, "panPointer", id);
    u_number(self, "startX", x);
    u_number(self, "startY", y);
    u_number(self, "lastX", x);
    u_number(self, "lastY", y);
    u_set(self, "samples", zxv_array());
    u_number(self, "sampleIndex", 0);
    u_number(self, "lastTime", scroll_time());
    return zxv_boolean(1);
  }
  if (id != u_num(self, "panPointer")) {
    return zxv_undefined();
  }
  double now = scroll_time();
  scroll_sample(self, x, y, now);
  if (op == INPUT_UP) {
    if (zxv_truth(u_get(self, "panning")) &&
        !zxv_truth(zxv_method0(u_at(args, 0), "isTouchFocusCancel"))) {
      scroll_release(self);
    }
    u_number(self, "panPointer", -1);
    u_set(self, "panning", zxv_boolean(0));
    return zxv_undefined();
  }
  float threshold = u_num(self, "tapSquare");
  if (fabs(x - u_num(self, "startX")) >= threshold ||
      fabs(y - u_num(self, "startY")) >= threshold) {
    u_set(self, "panning", zxv_boolean(1));
  }
  if (zxv_truth(u_get(self, "panning"))) {
    int moved = 0;
    scroll_visible(self, 1);
    for (int i = 0; i < 2; i++) {
      zx_value a = scroll_axis(self, i);
      if (!zxv_truth(u_get(a, "active"))) {
        continue;
      }
      float delta = i ? u_num(self, "lastY") - y : x - u_num(self, "lastX");
      u_number(a, "amount", scroll_clamp(self, a, (float)u_num(a, "amount") - delta));
      moved |= delta != 0;
    }
    if (moved && zxv_truth(u_get(self, "cancelFocus"))) {
      scroll_release_focus(self, zxv_array());
    }
  }
  u_number(self, "lastTime", now);
  u_number(self, "lastX", x);
  u_number(self, "lastY", y);
  return zxv_undefined();
}

static void scroll_listeners(zx_value self) {
  zx_value state = zxv_list(self, zxv_number(INPUT_BASE));
  zx_value capture = listener_new(state, zxv_array()),
           wheel = listener_new(state, zxv_array()),
           flick = listener_new(state, zxv_array());
  for (int i = 0; i <= INPUT_MOUSE; i++) {
    u_set(capture, input_methods[i], u_bind(scroll_pointer, self, i, 0));
    if (i != INPUT_MOUSE) {
      u_set(flick, input_methods[i], u_bind(scroll_pan, self, i, 0));
    }
  }
  u_set(wheel, "scrolled", zxv_bind(scroll_wheel, self));
  u_set(self, "flickListener", flick);
  zxv_method1(self, "addCaptureListener", capture);
  zxv_method1(self, "addListener", flick);
  zxv_method1(self, "addListener", wheel);
}
#endif
