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

static int scroll_panning(zx_value self) {
  zx_value detector = zxv_method0(u_get(self, "flickListener"), "getGestureDetector");
  return zxv_truth(zxv_method0(detector, "isPanning"));
}

static void scroll_settle(zx_value self) {
  if (zxv_truth(u_get(self, "clamp"))) {
    for (int i = 0; i < 2; i++) {
      zx_value a = scroll_axis(self, i);
      scroll_put(self, i, PANE_X, scroll_clamp(self, a, u_num(a, "amount")));
    }
  }
}

/* Arguments are the pane, the rest of the way and the time. */
static zx_value scroll_smooth(zx_value unused, zx_value args) {
  float delta = u_at_number(args, 2);
  return zxv_number(fmaxf(200 * delta, (float)u_at_number(args, 1) * 7 * delta));
}

/* Moves the picture of an axis after its amount. */
static int scroll_follow(zx_value self, int y, float dt, int smooth) {
  zx_value axis = scroll_axis(self, y);
  float value = u_num(axis, "amount"), visual = u_num(axis, "visual");
  if (visual == value) {
    return 0;
  }
  if (smooth) {
    float way = fabsf(value - visual),
          step =
              hook_replaced(self, scroll_hooks, PANE_SMOOTH)
                  ? u_value_number(hook_call(self, scroll_hooks, PANE_SMOOTH,
                                             zxv_list(zxv_number(way), zxv_number(dt))))
                  : fmaxf(200 * dt, way * 7 * dt);
    value = visual < value ? fminf(value, visual + step) : fmaxf(value, visual - step);
  }
  scroll_put(self, y, PANE_SEEN_X, value);
  return smooth;
}

/* Brings an axis back that was pulled over its end. */
static int scroll_spring(zx_value self, int y, float dt) {
  zx_value axis = scroll_axis(self, y);
  float value = u_num(axis, "amount"), max = u_num(axis, "max"),
        slow = u_num(self, "speedMin"), fast = u_num(self, "speedMax"),
        offset = value < 0 ? -value : value - max;
  if (!zxv_truth(u_get(axis, "over")) || !zxv_truth(u_get(axis, "active")) ||
      (value >= 0 && value <= max)) {
    return 0;
  }
  scroll_visible(self, 1);
  float step = (slow + (fast - slow) * offset / (float)u_num(self, "distance")) * dt,
        end = value < 0 ? 0 : max, next = value < 0 ? value + step : value - step;
  u_number(axis, "amount", next);
  if (value < 0 ? next > 0 : next < max) {
    scroll_put(self, y, PANE_X, end);
  }
  return 1;
}

static void scroll_coast(zx_value self, float dt) {
  float timer = u_num(self, "timer"), alpha = timer / (float)u_num(self, "flingTime"),
        distance = u_num(self, "distance");
  scroll_visible(self, 1);
  for (int i = 0; i < 2; i++) {
    zx_value a = scroll_axis(self, i);
    u_number(a, "amount",
             (float)u_num(a, "amount") - (float)u_num(a, "velocity") * alpha * dt);
  }
  scroll_settle(self);
  timer -= dt;
  for (int i = 0; i < 2; i++) {
    zx_value a = scroll_axis(self, i);
    float value = u_num(a, "amount");
    if (value == -distance || value >= (float)u_num(a, "max") + distance ||
        timer <= 0) {
      u_number(a, "velocity", 0);
    }
  }
  u_number(self, "timer", timer);
}

static zx_value scroll_tick(zx_value self, zx_value args) {
  zxv_call(u_get(self, "_actorAct"), args);
  float dt = u_at_number(args, 0), alpha = u_num(self, "fadeAlpha");
  int drag = u_num(self, "dragAxis"), pan = scroll_panning(self), moving = 0;
  if (alpha > 0 && zxv_truth(u_get(self, "fade")) && !pan && drag < 0) {
    float delay = (float)u_num(self, "fadeDelay") - dt;
    u_number(self, "fadeDelay", delay);
    if (delay <= 0) {
      u_number(self, "fadeAlpha", fmaxf(0, alpha - dt));
    }
    moving = 1;
  }
  if (u_num(self, "timer") > 0) {
    scroll_coast(self, dt);
    moving = 1;
  }
  int smooth = zxv_truth(u_get(self, "smooth")) && !pan && u_num(self, "timer") <= 0;
  if (drag >= 0) {
    zx_value a = scroll_axis(self, drag);
    smooth = smooth && zxv_truth(u_get(a, "active")) &&
             u_num(a, "max") / (u_num(a, "trackLength") - u_num(a, "knobSize")) >
                 u_num(a, "extent") * .1f;
  }
  for (int i = 0; i < 2; i++) {
    moving |= scroll_follow(self, i, dt, smooth);
  }
  for (int i = 0; i < 2 && !pan; i++) {
    moving |= scroll_spring(self, i, dt);
  }
  if (moving) {
    scene_animate(self);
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
  zxv_method0(zxv_method0(u_get(self, "flickListener"), "getGestureDetector"),
              "cancel");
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
        scroll_move(self, i,
                    (float)u_num(a, "amount") +
                        (float)u_num(a, "extent") * (i ? -direction : direction));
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
      scroll_move(self, i, (float)u_num(a, "max") * (i ? 1 - percent : percent));
    }
  }
  return zxv_undefined();
}

static zx_value scroll_wheel_step(zx_value self, int y) {
  zx_value a = scroll_axis(self, y);
  float extent = u_num(a, "extent"), max = u_num(a, "max");
  return zxv_number(fminf(extent, fmaxf(extent * .9f, max * .1f) / 4));
}

static zx_value scroll_wheel_x(zx_value unused, zx_value args) {
  return scroll_wheel_step(hook_self(args), 0);
}

static zx_value scroll_wheel_y(zx_value unused, zx_value args) {
  return scroll_wheel_step(hook_self(args), 1);
}

static zx_value scroll_wheel(zx_value self, zx_value args) {
  zxv_method0(u_at(args, 0), "cancel");
  scroll_visible(self, 1);
  int x = zxv_truth(u_get(scroll_axis(self, 0), "active")),
      y = zxv_truth(u_get(scroll_axis(self, 1), "active"));
  float dx = u_at_number(args, 3), dy = u_at_number(args, 4);
  if (!x && !y) {
    return zxv_boolean(0);
  }
  if (y && !x && !dy) {
    dy = dx;
  } else if (!y && !dx) {
    dx = dy;
  }
  zxv_method1(self, "setScrollY",
              zxv_number((float)u_num(scroll_axis(self, 1), "amount") +
                         u_value_number(zxv_method0(self, "getMouseWheelY")) * dy));
  zxv_method1(self, "setScrollX",
              zxv_number((float)u_num(scroll_axis(self, 0), "amount") +
                         u_value_number(zxv_method0(self, "getMouseWheelX")) * dx));
  return zxv_boolean(1);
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

static zx_value scroll_pan(zx_value self, zx_value args) {
  float moved[] = {u_at_number(args, 3), u_at_number(args, 4)};
  scroll_visible(self, 1);
  for (int i = 0; i < 2; i++) {
    zx_value a = scroll_axis(self, i);
    if (!zxv_truth(u_get(a, "active"))) {
      moved[i] = 0;
    }
    u_number(a, "amount", (float)u_num(a, "amount") + (i ? moved[i] : -moved[i]));
  }
  scroll_settle(self);
  if (zxv_truth(u_get(self, "cancelFocus")) && (moved[0] != 0 || moved[1] != 0)) {
    zxv_method0(self, "cancelTouchFocus");
  }
  return zxv_undefined();
}

static zx_value scroll_fling(zx_value self, zx_value args) {
  float x = u_at_number(args, 1), y = u_at_number(args, 2);
  x = fabsf(x) > 150 && zxv_truth(u_get(scroll_axis(self, 0), "active")) ? x : 0;
  y = fabsf(y) > 150 && zxv_truth(u_get(scroll_axis(self, 1), "active")) ? -y : 0;
  if (x != 0 || y != 0) {
    if (zxv_truth(u_get(self, "cancelFocus"))) {
      zxv_method0(self, "cancelTouchFocus");
    }
    zxv_method3(self, "fling", u_get(self, "flingTime"), zxv_number(x), zxv_number(y));
  }
  return zxv_undefined();
}

static zx_value scroll_flick_handle(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), event = u_at(args, 0);
  if (zxv_truth(zxv_call(u_at(binding, 1), args))) {
    zx_value type = zxv_method0(event, "getType");
    if (zxv_as_number(zxv_method0(type, "ordinal")) == INPUT_DOWN) {
      u_number(self, "timer", 0);
    }
    return zxv_boolean(1);
  }
  if (!u_is_undefined(u_get(event, "toCoordinates")) &&
      zxv_truth(zxv_method0(event, "isTouchFocusCancel"))) {
    zxv_method0(self, "cancel");
  }
  return zxv_boolean(0);
}

static zx_value gesture_listener_new(zx_value unused, zx_value args);

/* The three listeners. Arguments of each are the pane. */
static zx_value scroll_flick(zx_value unused, zx_value args) {
  zx_value self = hook_self(args),
           listener = gesture_listener_new(zxv_null(), zxv_array());
  u_set(listener, "pan", zxv_bind(scroll_pan, self));
  u_set(listener, "fling", zxv_bind(scroll_fling, self));
  u_set(listener, "handle",
        zxv_bind(scroll_flick_handle, zxv_list(self, u_get(listener, "handle"))));
  return listener;
}

static zx_value scroll_add_capture(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  if (zxv_length(args) > 1) {
    return zxv_call1(u_get(self, "_addCapture"), u_at(args, 1));
  }
  zx_value listener =
      listener_new(zxv_list(zxv_null(), zxv_number(INPUT_BASE)), zxv_array());
  int events[] = {INPUT_DOWN, INPUT_UP, INPUT_MOVE, INPUT_MOUSE};
  for (int i = 0; i < u_count(events); i++) {
    u_set(listener, input_methods[events[i]],
          u_bind(scroll_pointer, self, events[i], 0));
  }
  zxv_method1(self, "addCaptureListener", listener);
  return zxv_undefined();
}

static zx_value scroll_add_wheel(zx_value unused, zx_value args) {
  zx_value self = hook_self(args),
           listener =
               listener_new(zxv_list(zxv_null(), zxv_number(INPUT_BASE)), zxv_array());
  u_set(listener, "scrolled", zxv_bind(scroll_wheel, self));
  zxv_method1(self, "addListener", listener);
  return zxv_undefined();
}
#endif
