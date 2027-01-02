#ifndef GDX_GAME_GESTURE_H
#define GDX_GAME_GESTURE_H
#define GESTURE_NAME "com.badlogic.gdx.input.GestureDetector"

/* Nanoseconds since the module loaded stay inside the exact range of a long.
 * Zero is reserved, because the detector reads it as no touch. */
static double nano_time(void) {
  double start = zxv_as_number(zxv_import("./services.c", "epoch"));
  return floor((zxv_now() - start) * 1000000.0) + 1;
}

static zx_value event_time(zx_value unused, zx_value args) {
  return u_get(state, "eventTime");
}

static zx_value input_touched(zx_value unused, zx_value args) {
  if (zxv_length(args) && u_int(args, 0)) {
    return zxv_boolean(0);
  }
  return u_get(state, "down");
}

enum { SAMPLES = 10 };

static void track_start(zx_value self, float x, float y, double time) {
  u_number(self, "_lastX", x);
  u_number(self, "_lastY", y);
  u_number(self, "_deltaX", 0);
  u_number(self, "_deltaY", 0);
  u_number(self, "_lastTime", time);
  u_set(self, "_samples", zxv_array());
  u_number(self, "_sampled", 0);
}

static void track_update(zx_value self, float x, float y, double time) {
  float dx = x - (float)u_num(self, "_lastX"), dy = y - (float)u_num(self, "_lastY");
  int count = u_num(self, "_sampled");
  zxv_set(u_get(self, "_samples"), zxv_number(count % SAMPLES),
          zxv_list(zxv_number(dx), zxv_number(dy),
                   zxv_number(time - u_num(self, "_lastTime"))));
  u_number(self, "_deltaX", dx);
  u_number(self, "_deltaY", dy);
  u_number(self, "_lastX", x);
  u_number(self, "_lastY", y);
  u_number(self, "_lastTime", time);
  u_number(self, "_sampled", count + 1);
}

static float track_velocity(zx_value self, int axis) {
  zx_value samples = u_get(self, "_samples");
  int n = zxv_length(samples);
  float sum = 0;
  double time = 0;
  for (int i = 0; i < n; i++) {
    sum += (float)u_at_number(u_at(samples, i), axis);
    time += u_at_number(u_at(samples, i), 2);
  }
  float mean = n ? (float)trunc(time / n) / 1000000000.0f : 0;
  return mean ? sum / n / mean : 0;
}

static int gesture_near(zx_value self, float x, float y, const char *at_x,
                        const char *at_y) {
  return fabsf(x - (float)u_num(self, at_x)) < (float)u_num(self, "_tapWidth") &&
         fabsf(y - (float)u_num(self, at_y)) < (float)u_num(self, "_tapHeight");
}

static double input_time(void) {
  return zxv_as_number(zxv_method0(u_get(services, "input"), "getCurrentEventTime"));
}

static void gesture_pinch(zx_value self) {
  u_set(self, "_inTap", zxv_boolean(0));
  u_set(self, "_pinching", zxv_boolean(1));
  zxv_method1(u_get(self, "_first1"), "set", u_get(self, "_pointer1"));
  zxv_method1(u_get(self, "_first2"), "set", u_get(self, "_pointer2"));
  zxv_method0(u_get(self, "_task"), "cancel");
}

static zx_value gesture_down(zx_value self, zx_value args) {
  int pointer = u_int(args, 2);
  if (pointer > 1) {
    return zxv_boolean(0);
  }
  float x = u_at_number(args, 0), y = u_at_number(args, 1);
  zx_value task = u_get(self, "_task"), at_x = zxv_number(x), at_y = zxv_number(y);
  if (pointer == 0) {
    zxv_method2(u_get(self, "_pointer1"), "set", at_x, at_y);
    double time = input_time();
    u_number(self, "_downTime", time);
    track_start(self, x, y, time);
    if (zxv_truth(zxv_method1(u_get(services, "input"), "isTouched", zxv_number(1)))) {
      gesture_pinch(self);
    } else {
      u_set(self, "_inTap", zxv_boolean(1));
      u_set(self, "_pinching", zxv_boolean(0));
      u_set(self, "_fired", zxv_boolean(0));
      u_number(self, "_centerX", x);
      u_number(self, "_centerY", y);
      if (!zxv_truth(zxv_method0(task, "isScheduled"))) {
        timer_schedule(timer_shared(zxv_null(), args),
                       zxv_list(task, u_get(self, "_pressSeconds")), 0);
      }
    }
  } else {
    zxv_method2(u_get(self, "_pointer2"), "set", at_x, at_y);
    gesture_pinch(self);
  }
  return gdx_invoke(u_get(self, "_listener"), "touchDown",
                    zxv_list(at_x, at_y, zxv_number(pointer), u_at(args, 3)));
}

static zx_value gesture_drag(zx_value self, zx_value args) {
  int pointer = u_int(args, 2);
  if (pointer > 1 || zxv_truth(u_get(self, "_fired"))) {
    return zxv_boolean(0);
  }
  float x = u_at_number(args, 0), y = u_at_number(args, 1);
  zx_value at_x = zxv_number(x), at_y = zxv_number(y),
           listener = u_get(self, "_listener"), first1 = u_get(self, "_first1"),
           first2 = u_get(self, "_first2"), one = u_get(self, "_pointer1"),
           two = u_get(self, "_pointer2");
  zxv_method2(pointer ? two : one, "set", at_x, at_y);
  if (zxv_truth(u_get(self, "_pinching"))) {
    int pinched =
        zxv_truth(gdx_invoke(listener, "pinch", zxv_list(first1, first2, one, two)));
    int zoomed =
        zxv_truth(zxv_method2(listener, "zoom", zxv_method1(first1, "dst", first2),
                              zxv_method1(one, "dst", two)));
    return zxv_boolean(zoomed || pinched);
  }
  track_update(self, x, y, input_time());
  if (zxv_truth(u_get(self, "_inTap")) &&
      !gesture_near(self, x, y, "_centerX", "_centerY")) {
    zxv_method0(u_get(self, "_task"), "cancel");
    u_set(self, "_inTap", zxv_boolean(0));
  }
  if (zxv_truth(u_get(self, "_inTap"))) {
    return zxv_boolean(0);
  }
  u_set(self, "_panning", zxv_boolean(1));
  return gdx_invoke(
      listener, "pan",
      zxv_list(at_x, at_y, u_get(self, "_deltaX"), u_get(self, "_deltaY")));
}

static zx_value gesture_tap(zx_value self, float x, float y, int pointer, int button) {
  double now = nano_time();
  if (u_num(self, "_tapButton") != button || u_num(self, "_tapPointer") != pointer ||
      now - u_num(self, "_tapTime") > u_num(self, "_tapInterval") ||
      !gesture_near(self, x, y, "_tapX", "_tapY")) {
    u_number(self, "_taps", 0);
  }
  int count = u_num(self, "_taps") + 1;
  u_number(self, "_taps", count);
  u_number(self, "_tapTime", now);
  u_number(self, "_tapX", x);
  u_number(self, "_tapY", y);
  u_number(self, "_tapButton", button);
  u_number(self, "_tapPointer", pointer);
  u_number(self, "_downTime", 0);
  return gdx_invoke(
      u_get(self, "_listener"), "tap",
      zxv_list(zxv_number(x), zxv_number(y), zxv_number(count), zxv_number(button)));
}

static zx_value gesture_up(zx_value self, zx_value args) {
  int pointer = u_int(args, 2), button = u_int(args, 3);
  if (pointer > 1) {
    return zxv_boolean(0);
  }
  float x = u_at_number(args, 0), y = u_at_number(args, 1);
  zx_value listener = u_get(self, "_listener");
  int panned = zxv_truth(u_get(self, "_panning"));
  if (zxv_truth(u_get(self, "_inTap")) &&
      !gesture_near(self, x, y, "_centerX", "_centerY")) {
    u_set(self, "_inTap", zxv_boolean(0));
  }
  u_set(self, "_panning", zxv_boolean(0));
  zxv_method0(u_get(self, "_task"), "cancel");
  if (zxv_truth(u_get(self, "_fired"))) {
    return zxv_boolean(0);
  }
  if (zxv_truth(u_get(self, "_inTap"))) {
    return gesture_tap(self, x, y, pointer, button);
  }
  if (zxv_truth(u_get(self, "_pinching"))) {
    /* Lifting one finger continues as a pan with the other. */
    u_set(self, "_pinching", zxv_boolean(0));
    zxv_method0(listener, "pinchStop");
    u_set(self, "_panning", zxv_boolean(1));
    zx_value rest = u_get(self, pointer ? "_pointer1" : "_pointer2");
    track_start(self, u_num(rest, "x"), u_num(rest, "y"), input_time());
    return zxv_boolean(0);
  }
  int handled = panned && zxv_truth(gdx_invoke(listener, "panStop", args));
  double time = input_time();
  if (time - u_num(self, "_downTime") <= u_num(self, "_flingDelay")) {
    track_update(self, x, y, time);
    handled |=
        zxv_truth(zxv_method3(listener, "fling", zxv_number(track_velocity(self, 0)),
                              zxv_number(track_velocity(self, 1)), zxv_number(button)));
  }
  u_number(self, "_downTime", 0);
  return zxv_boolean(handled);
}

enum {
  GD_DOWN,
  GD_DRAG,
  GD_UP,
  GD_CANCELLED,
  GD_CANCEL,
  GD_PRESSED,
  GD_RESET,
  GD_INVALIDATE,
  GD_SQUARE,
  GD_RECTANGLE,
  GD_INTERVAL,
  GD_PRESS_SECONDS,
  GD_FLING_DELAY
};

static double gesture_nanos(double seconds) {
  return trunc((float)seconds * 1000000000.0f);
}

static zx_value gesture_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), task = u_get(self, "_task");
  int op = u_int(binding, 1);
  float first = zxv_length(args) ? (float)u_at_number(args, 0) : 0;
  if (op == GD_DOWN) {
    return gesture_down(self, args);
  }
  if (op == GD_DRAG) {
    return gesture_drag(self, args);
  }
  if (op == GD_UP) {
    return gesture_up(self, args);
  }
  if (op == GD_CANCELLED || op == GD_CANCEL) {
    zxv_method0(task, "cancel");
    u_set(self, "_fired", zxv_boolean(1));
    return op == GD_CANCELLED ? zxv_boolean(0) : zxv_undefined();
  }
  if (op == GD_PRESSED) {
    float seconds = zxv_length(args) ? first : (float)u_num(self, "_pressSeconds");
    double down = u_num(self, "_downTime");
    return zxv_boolean(down != 0 && nano_time() - down > gesture_nanos(seconds));
  }
  if (op == GD_RESET) {
    zxv_method0(task, "cancel");
    u_number(self, "_downTime", 0);
    u_set(self, "_panning", zxv_boolean(0));
    u_set(self, "_inTap", zxv_boolean(0));
    u_number(self, "_lastTime", 0);
  } else if (op == GD_INVALIDATE) {
    u_set(self, "_inTap", zxv_boolean(0));
  } else if (op == GD_SQUARE || op == GD_RECTANGLE) {
    u_number(self, "_tapWidth", first);
    u_number(self, "_tapHeight", op == GD_SQUARE ? first : (float)u_at_number(args, 1));
  } else if (op == GD_INTERVAL) {
    u_number(self, "_tapInterval", gesture_nanos(first));
  } else if (op == GD_PRESS_SECONDS) {
    u_number(self, "_pressSeconds", first);
  } else {
    u_number(self, "_flingDelay", u_at_number(args, 0));
  }
  return zxv_undefined();
}

static zx_value gesture_press(zx_value self, zx_value args) {
  if (!zxv_truth(u_get(self, "_fired"))) {
    zx_value point = u_get(self, "_pointer1");
    u_set(self, "_fired",
          zxv_boolean(zxv_truth(zxv_method2(u_get(self, "_listener"), "longPress",
                                            u_get(point, "x"), u_get(point, "y")))));
  }
  return zxv_undefined();
}

/* Constructors take a listener, optionally after a square or a rectangle. */
static zx_value gesture_new(zx_value unused, zx_value args) {
  int n = zxv_length(args), at = n == 6;
  zx_value listener = u_at(args, n - 1);
  if (u_is_null(listener)) {
    game_error("IllegalArgumentException", "listener cannot be null.");
  }
  zx_value self = zxv_call0(zxv_import("./records.c", "InputAdapter"));
  u_set(self, "_listener", listener);
  u_number(self, "_tapWidth", n > 1 ? (float)u_at_number(args, 0) : 20);
  u_number(self, "_tapHeight", n > 1 ? (float)u_at_number(args, at) : 20);
  u_number(self, "_tapInterval",
           gesture_nanos(n > 1 ? u_at_number(args, at + 1) : 0.4f));
  u_number(self, "_pressSeconds", n > 1 ? (float)u_at_number(args, at + 2) : 1.1f);
  u_number(self, "_flingDelay",
           gesture_nanos(n > 1 ? u_at_number(args, at + 3) : 2147483647.0));
  static const char *const flags[] = {"_inTap", "_fired", "_pinching", "_panning"};
  for (int i = 0; i < u_count(flags); i++) {
    u_set(self, flags[i], zxv_boolean(0));
  }
  static const char *const numbers[] = {"_taps",       "_tapTime",   "_tapX",
                                        "_tapY",       "_tapButton", "_downTime",
                                        "_tapPointer", "_centerX",   "_centerY"};
  for (int i = 0; i < u_count(numbers); i++) {
    u_number(self, numbers[i], 0);
  }
  track_start(self, 0, 0, 0);
  static const char *const points[] = {"_pointer1", "_pointer2", "_first1", "_first2"};
  for (int i = 0; i < u_count(points); i++) {
    u_set(self, points[i], zxv_call0(zxv_import("./gdx.c", "Vector2")));
  }
  zx_value task = task_new(zxv_null(), zxv_array());
  u_set(task, "run", zxv_bind(gesture_press, self));
  u_set(self, "_task", task);

  zx_value methods;
  if (gdx_class(self, "gesture", 0, &methods)) {
    static const char *const names[] = {"touchDown",
                                        "touchDragged",
                                        "touchUp",
                                        "touchCancelled",
                                        "cancel",
                                        "isLongPressed",
                                        "reset",
                                        "invalidateTapSquare",
                                        "setTapSquareSize",
                                        "setTapRectangleSize",
                                        "setTapCountInterval",
                                        "setLongPressSeconds",
                                        "setMaxFlingDelay"};
    for (int i = 0; i <= GD_FLING_DELAY; i++) {
      gdx_share(methods, names[i], gesture_method, i, 0);
    }
    gdx_identify(methods, GESTURE_NAME);
  }

  u_set(self, "isPanning", getter(self, "_panning"));
  return self;
}

static zx_value gesture_adapter_new(zx_value unused, zx_value args) {
  zx_value self = zxv_object();
  static const char *const names[] = {"touchDown", "tap",     "longPress", "fling",
                                      "pan",       "panStop", "zoom",      "pinch"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], zxv_bind(constant_value, zxv_boolean(0)));
  }
  u_set(self, "pinchStop", zxv_bind(adapter_ignore, zxv_null()));
  gdx_identify(self, GESTURE_NAME ".GestureListener");
  return gdx_identify(self, GESTURE_NAME ".GestureAdapter");
}
#endif
