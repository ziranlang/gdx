#ifndef GDX_GAME_DEVICE_H
#define GDX_GAME_DEVICE_H

/* What Gdx.input and Gdx.graphics answer beyond the frame and the pointer. The host
 * reports one pointer and no sensors, displays or window controls, so those answers are
 * the ones of libGDX's headless backend. */
static zx_value device_nothing(zx_value unused, zx_value args) {
  return zxv_undefined();
}

enum {
  IN_DELTA_X,
  IN_DELTA_Y,
  IN_PRESSURE,
  IN_KEY_JUST,
  IN_BUTTON_JUST,
  IN_CATCH,
  IN_CAUGHT,
  IN_LISTEN,
  IN_LISTENER,
  IN_POINTERS,
  IN_ASK,
  IN_X,
  IN_Y
};

static int device_listed(zx_value list, zx_value value) {
  for (int i = 0; i < zxv_length(list); i++) {
    if (zxv_equal(u_at(list, i), value)) {
      return 1;
    }
  }
  return 0;
}

static zx_value input_device(zx_value binding, zx_value args) {
  zx_value first = u_at(args, 0);
  int other = !u_is_undefined(first) && (int)u_value_number(first) != 0;
  switch (u_int(binding, 1)) {
  case IN_DELTA_X:
    return zxv_number(other ? 0 : u_num(state, "deltaX"));
  case IN_DELTA_Y:
    return zxv_number(other ? 0 : u_num(state, "deltaY"));
  case IN_X:
    return zxv_number(other ? 0 : u_num(state, "x"));
  case IN_Y:
    return zxv_number(other ? 0 : u_num(state, "y"));
  case IN_PRESSURE:
    return zxv_number(!other && flag(state, "down"));
  case IN_KEY_JUST:
    return zxv_boolean((int)u_value_number(first) == -1
                           ? zxv_length(u_get(state, "justKeys")) > 0
                           : device_listed(u_get(state, "justKeys"), first));
  case IN_BUTTON_JUST:
    return zxv_boolean(device_listed(u_get(state, "justButtons"), first));
  case IN_CATCH: {
    zx_value caught = u_get(state, "caught");
    if (!zxv_truth(u_at(args, 1))) {
      list_drop(caught, first);
    } else if (!device_listed(caught, first)) {
      u_push(caught, first);
    }
    break;
  }
  case IN_CAUGHT:
    return zxv_boolean(device_listed(u_get(state, "caught"), first));
  case IN_LISTEN:
    u_set(state, "processor", first);
    break;
  case IN_LISTENER:
    return u_get(state, "processor");
  case IN_POINTERS:
    return zxv_number(1);
  case IN_ASK:
    /* No host opens a text dialog, so the question ends as a dismissed one. */
    zxv_method0(first, "canceled");
    break;
  }
  return zxv_undefined();
}

/* The key or button went down in this frame. */
static void device_just(const char *list, int code) {
  zx_value just = u_get(state, list);
  if (!device_listed(just, zxv_number(code))) {
    u_push(just, zxv_number(code));
  }
}

static void device_frame_done(void) {
  u_set(state, "just", zxv_boolean(0));
  u_set(state, "justKeys", zxv_array());
  u_set(state, "justButtons", zxv_array());
  u_number(state, "deltaX", 0);
  u_number(state, "deltaY", 0);
}

static void device_key(int code, int down) {
  zx_value processor = u_get(state, "processor");
  if (down) {
    device_just("justKeys", code);
  }
  if (!u_is_null(processor)) {
    gdx_invoke(processor, down ? "keyDown" : "keyUp", zxv_list(zxv_number(code)));
  }
}

/* CHANGE is 1 for a button that went down, -1 for one that went up and 0 for a move. */
static void device_pointer(int x, int y, int button, int change) {
  zx_value processor = u_get(state, "processor");
  int dx = x - (int)u_num(state, "x"), dy = y - (int)u_num(state, "y");
  u_number(state, "deltaX", change > 0 ? 0 : u_num(state, "deltaX") + dx);
  u_number(state, "deltaY", change > 0 ? 0 : u_num(state, "deltaY") + dy);
  u_number(state, "x", x);
  u_number(state, "y", y);
  if (change > 0) {
    device_just("justButtons", button);
  }
  if (u_is_null(processor) || (!change && !dx && !dy)) {
    return;
  }
  zx_value at_x = zxv_number(x), at_y = zxv_number(y), pointer = zxv_number(0);
  if (change) {
    gdx_invoke(processor, change > 0 ? "touchDown" : "touchUp",
               zxv_list(at_x, at_y, pointer, zxv_number(button)));
  } else if (flag(state, "down")) {
    gdx_invoke(processor, "touchDragged", zxv_list(at_x, at_y, pointer));
  } else {
    gdx_invoke(processor, "mouseMoved", zxv_list(at_x, at_y));
  }
}

static void device_first_frame(void) {
  u_number(state, "frameId", -1);
  u_number(state, "fps", 0);
  u_number(state, "frames", 0);
  u_number(state, "second", -1);
}

static void device_count_frame(double millis) {
  double start = u_num(state, "second");
  u_number(state, "frameId", u_num(state, "frameId") + 1);
  if (start < 0 || millis - start >= 1000) {
    u_number(state, "fps", start < 0 ? 0 : u_num(state, "frames"));
    u_number(state, "frames", 0);
    u_number(state, "second", millis);
  }
  u_number(state, "frames", u_num(state, "frames") + 1);
}

enum { GR_TYPE, GR_VERSION, GR_CONTINUOUS, GR_SET_CONTINUOUS, GR_MODES };

static zx_value graphics_kind(void) {
  static const char *const names[][2] = {{"Android", "AndroidGL"},
                                         {"iOS", "iOSGL"},
                                         {"WebGL", "WebGL"},
                                         {"Desktop", "LWJGL3"}};
  zx_value app = u_get(services, "app"),
           types = zxv_import("./contracts.c", "GraphicsType");
  if (u_is_object(app)) {
    zx_value name = zxv_method0(zxv_method0(app, "getType"), "name");
    for (int i = 0; i < u_count(names); i++) {
      if (u_is(name, names[i][0])) {
        return u_get(types, names[i][1]);
      }
    }
  }
  return u_get(types, "Mock");
}

static zx_value graphics_version(void) {
  zx_value app = u_get(services, "app"), gl = u_get(services, "gl"),
           empty = zxv_string(""),
           type =
               u_get(zxv_import("./contracts.c", "ApplicationType"), "HeadlessDesktop");
  zx_value parts[] = {empty, empty, empty};
  if (u_is_object(gl)) {
    static const int asked[] = {7938, 7936, 7937};
    for (int i = 0; i < 3; i++) {
      parts[i] = zxv_method1(gl, "glGetString", zxv_number(asked[i]));
    }
    if (u_is_object(app)) {
      type = zxv_method0(app, "getType");
    }
  }
  return zxv_construct(zxv_import("./pixmaps.c", "GLVersion"),
                       zxv_list(type, parts[0], parts[1], parts[2]),
                       zxv_import("./pixmaps.c", "GLVersion"));
}

static zx_value graphics_device(zx_value binding, zx_value args) {
  switch (u_int(binding, 1)) {
  case GR_TYPE:
    return graphics_kind();
  case GR_VERSION:
    return graphics_version();
  case GR_CONTINUOUS:
    return u_get(state, "continuous");
  case GR_MODES:
    return gdx_count(args) ? zxv_null() : zxv_array();
  }
  u_set(state, "continuous", u_at(args, 0));
  return zxv_undefined();
}

static void device_constants(zx_value self, const char *const *names, int count,
                             zx_value value) {
  for (int i = 0; i < count; i++) {
    u_set(self, names[i], zxv_bind(constant_value, value));
  }
}

static void device_quiet(zx_value self, const char *const *names, int count) {
  for (int i = 0; i < count; i++) {
    u_set(self, names[i], zxv_bind(device_nothing, zxv_null()));
  }
}

static void device_services(zx_value graphics, zx_value input) {
  static const char *const still[] = {
      "getAccelerometerX", "getAccelerometerY", "getAccelerometerZ", "getGyroscopeX",
      "getGyroscopeY",     "getGyroscopeZ",     "getAzimuth",        "getPitch",
      "getRoll",           "getRotation"};
  static const char *const never[] = {"isPeripheralAvailable", "isCursorCatched"};
  static const char *const quiet[] = {"vibrate", "getRotationMatrix",
                                      "setKeyboardHeightObserver", "setCursorCatched",
                                      "setCursorPosition"};
  static const char *const live[] = {"getDeltaX",
                                     "getDeltaY",
                                     "getPressure",
                                     "isKeyJustPressed",
                                     "isButtonJustPressed",
                                     "setCatchKey",
                                     "isCatchKey",
                                     "setInputProcessor",
                                     "getInputProcessor",
                                     "getMaxPointers",
                                     "getTextInput",
                                     "getX",
                                     "getY"};
  device_constants(input, still, u_count(still), zxv_number(0));
  device_constants(input, never, u_count(never), zxv_boolean(0));
  device_quiet(input, quiet, u_count(quiet));
  for (int i = 0; i < u_count(live); i++) {
    u_set(input, live[i], u_bind(input_device, zxv_null(), i, 0));
  }
  u_set(input, "getNativeOrientation",
        zxv_bind(constant_value,
                 u_get(zxv_import("./contracts.c", "Orientation"), "Landscape")));
  u_set(state, "processor", zxv_null());
  u_set(state, "caught", zxv_array());
  device_frame_done();

  static const char *const zero[] = {
      "getSafeInsetLeft",  "getSafeInsetTop", "getSafeInsetBottom",
      "getSafeInsetRight", "getPpiX",         "getPpiY",
      "getPpcX",           "getPpcY"};
  static const char *const no[] = {"supportsDisplayModeChange", "setFullscreenMode",
                                   "setWindowedMode", "isFullscreen"};
  static const char *const none[] = {"getPrimaryMonitor", "getMonitor",
                                     "getMonitors",       "getDisplayMode",
                                     "getBufferFormat",   "newCursor"};
  static const char *const ignored[] = {
      "setTitle",         "setUndecorated",   "setResizable", "setVSync",
      "setForegroundFPS", "requestRendering", "setCursor",    "setSystemCursor"};
  static const char *const own[] = {"getType", "getGLVersion", "isContinuousRendering",
                                    "setContinuousRendering", "getDisplayModes"};
  device_constants(graphics, zero, u_count(zero), zxv_number(0));
  device_constants(graphics, no, u_count(no), zxv_boolean(0));
  device_constants(graphics, none, u_count(none), zxv_null());
  device_quiet(graphics, ignored, u_count(ignored));
  for (int i = 0; i < u_count(own); i++) {
    u_set(graphics, own[i], u_bind(graphics_device, zxv_null(), i, 0));
  }
  u_set(graphics, "getDensity", zxv_bind(constant_value, zxv_number(1)));
  u_set(graphics, "getFrameId", getter(state, "frameId"));
  u_set(graphics, "getFramesPerSecond", getter(state, "fps"));
  u_set(state, "continuous", zxv_boolean(1));
  device_first_frame();
}
#endif
