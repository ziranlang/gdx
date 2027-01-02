#ifndef GDX_CAMERA_CONTROLLER_H
#define GDX_CAMERA_CONTROLLER_H

/* CameraInputController and FirstPersonCameraController of libGDX 1.14.2
 * (Apache-2.0). */
static float ctl_service(const char *service, const char *method) {
  zx_value host = u_get(zxv_import("./services.c", "services"), service);
  return zxv_as_number(gdx_invoke(host, method, zxv_array()));
}

static int ctl_flag(zx_value self, const char *name) {
  return zxv_truth(u_get(self, name));
}

/* Moves the camera, and its target too when FOLLOWS is on. */
static void camera_shift(zx_value self, zx_value offset, const char *follows) {
  zxv_method1(u_get(self, "camera"), "translate", offset);
  if (ctl_flag(self, follows)) {
    zxv_method1(u_get(self, "target"), "add", offset);
  }
}

static zx_value vector_copy(zx_value vector) {
  return zxv_call1(zxv_import("./vector3.c", "Vector3"), vector);
}

static zx_value vector_scaled(zx_value vector, float scale) {
  return zxv_method1(vector_copy(vector), "scl", zxv_number(scale));
}

/* The direction to the right of a camera, before it is made a unit vector. */
static zx_value camera_side(zx_value camera) {
  return zxv_method1(vector_copy(u_get(camera, "direction")), "crs",
                     u_get(camera, "up"));
}

static void camera_refresh(zx_value self) {
  if (ctl_flag(self, "autoUpdate")) {
    zxv_method0(u_get(self, "camera"), "update");
  }
}

enum {
  CI_UPDATE,
  CI_DOWN,
  CI_UP,
  CI_DRAG,
  CI_SCROLL,
  CI_KEY_DOWN,
  CI_KEY_UP,
  CI_INVERT,
  CI_PROCESS,
  CI_ZOOM,
  CI_PINCH
};

static const char *const ci_pressed[] = {"forwardPressed", "backwardPressed",
                                         "rotateRightPressed", "rotateLeftPressed"};

static void ci_update(zx_value self) {
  int held[4], any = 0;
  for (int i = 0; i < 4; i++) {
    held[i] = ctl_flag(self, ci_pressed[i]);
    any |= held[i];
  }
  if (!any) {
    return;
  }
  zx_value camera = u_get(self, "camera");
  float delta = ctl_service("graphics", "getDeltaTime");
  for (int side = 0; side < 2; side++) {
    if (held[2 + side]) {
      float turn = (side ? delta : -delta) * (float)u_num(self, "rotateAngle");
      zxv_method2(camera, "rotate", u_get(camera, "up"), zxv_number(turn));
    }
  }
  for (int back = 0; back < 2; back++) {
    if (held[back]) {
      float way = (back ? -delta : delta) * (float)u_num(self, "translateUnits");
      camera_shift(self, vector_scaled(u_get(camera, "direction"), way),
                   "forwardTarget");
    }
  }
  camera_refresh(self);
}

static int ci_active(zx_value self) {
  return !u_num(self, "activateKey") || ctl_flag(self, "activatePressed");
}

static zx_value ci_touch(zx_value self, zx_value super, zx_value args, int down) {
  uint32_t touched = (uint32_t)gdx_i32(u_num(self, "__touched")),
           bit = (uint32_t)1 << (u_int(args, 2) & 31);
  int32_t button = u_int(args, 3);
  touched = down ? touched | bit : touched & ~bit;
  u_number(self, "__touched", (int32_t)touched);
  if (down && (touched & (touched - 1))) {
    u_number(self, "button", -1);
  } else if (down && u_num(self, "button") < 0 && ci_active(self)) {
    u_set(self, "__startX", u_at(args, 0));
    u_set(self, "__startY", u_at(args, 1));
    u_number(self, "button", button);
  } else if (!down && button == (int)u_num(self, "button")) {
    u_number(self, "button", -1);
  }
  int handled = zxv_truth(zxv_call(super, args));
  return zxv_boolean(handled ||
                     (down ? ci_active(self) : ctl_flag(self, "activatePressed")));
}

static zx_value ci_drag(zx_value self, zx_value super, zx_value args) {
  if (zxv_truth(zxv_call(super, args))) {
    return zxv_boolean(1);
  }
  if (u_num(self, "button") < 0) {
    return zxv_boolean(0);
  }
  float x = u_int(args, 0), y = u_int(args, 1);
  float moved_x =
      (float)(x - (float)u_num(self, "__startX")) / ctl_service("graphics", "getWidth");
  float moved_y = (float)((float)u_num(self, "__startY") - y) /
                  ctl_service("graphics", "getHeight");
  u_number(self, "__startX", x);
  u_number(self, "__startY", y);
  return gdx_invoke(
      self, "process",
      zxv_list(zxv_number(moved_x), zxv_number(moved_y), u_get(self, "button")));
}

static zx_value ci_process(zx_value self, zx_value args) {
  zx_value camera = u_get(self, "camera"), direction = u_get(camera, "direction");
  float x = u_at_number(args, 0), y = u_at_number(args, 1),
        units = u_num(self, "translateUnits"), angle = u_num(self, "rotateAngle");
  int button = u_int(args, 2);
  if (button == (int)u_num(self, "rotateButton")) {
    zx_value axis = camera_side(camera), target = u_get(self, "target");
    u_number(axis, "y", 0);
    zxv_method3(camera, "rotateAround", target, zxv_method0(axis, "nor"),
                zxv_number((float)(y * angle)));
    zxv_method3(camera, "rotateAround", target, ctl_vector(0, 1, 0),
                zxv_number((float)(x * -angle)));
  } else if (button == (int)u_num(self, "translateButton")) {
    zx_value side = zxv_method0(camera_side(camera), "nor");
    camera_shift(self, zxv_method1(side, "scl", zxv_number((float)(-x * units))),
                 "translateTarget");
    camera_shift(self, vector_scaled(u_get(camera, "up"), -y * units),
                 "translateTarget");
  } else if (button == (int)u_num(self, "forwardButton")) {
    camera_shift(self, vector_scaled(direction, y * units), "forwardTarget");
  }
  camera_refresh(self);
  return zxv_boolean(1);
}

static zx_value ci_zoom(zx_value self, float amount) {
  if (!ctl_flag(self, "alwaysScroll") && !ci_active(self)) {
    return zxv_boolean(0);
  }
  zx_value direction = u_get(u_get(self, "camera"), "direction");
  camera_shift(self, vector_scaled(direction, amount), "scrollTarget");
  camera_refresh(self);
  return zxv_boolean(1);
}

static void ci_key(zx_value self, int key, int down) {
  if (key == (int)u_num(self, "activateKey")) {
    u_set(self, "activatePressed", zxv_boolean(down));
    if (!down) {
      u_number(self, "button", -1);
    }
  }
  static const char *const keys[] = {"forwardKey", "backwardKey", "rotateRightKey",
                                     "rotateLeftKey"};
  for (int i = 0; i < 4; i++) {
    if (key == (int)u_num(self, keys[i])) {
      u_set(self, ci_pressed[i], zxv_boolean(down));
      return;
    }
  }
}

static zx_value ci_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), super = u_at(binding, 2);
  int op = u_int(binding, 1);
  switch (op) {
  case CI_UPDATE:
    ci_update(self);
    break;
  case CI_DOWN:
  case CI_UP:
    return ci_touch(self, super, args, op == CI_DOWN);
  case CI_DRAG:
    return ci_drag(self, super, args);
  case CI_SCROLL: {
    float amount =
        (float)((float)u_at_number(args, 1) * (float)u_num(self, "scrollFactor")) *
        (float)u_num(self, "translateUnits");
    return gdx_invoke(self, "zoom", zxv_list(zxv_number(amount)));
  }
  case CI_KEY_DOWN:
  case CI_KEY_UP:
    ci_key(self, u_int(args, 0), op == CI_KEY_DOWN);
    return zxv_boolean(0);
  case CI_INVERT: {
    int inverted = zxv_truth(u_at(args, 0));
    if (inverted != ctl_flag(self, "controlsInverted")) {
      u_number(self, "rotateAngle", -u_num(self, "rotateAngle"));
    }
    u_set(self, "controlsInverted", zxv_boolean(inverted));
    break;
  }
  case CI_PROCESS:
    return ci_process(self, args);
  case CI_ZOOM:
    return ci_zoom(self, u_at_number(args, 0));
  case CI_PINCH: {
    float amount = (float)u_num(self, "pinchZoomFactor") * (float)u_at_number(args, 0);
    return gdx_invoke(self, "zoom", zxv_list(zxv_number(amount)));
  }
  }
  return zxv_undefined();
}

/* The listener for gestures zooms by the part of the screen that a pinch covers. */
static zx_value ci_gesture(zx_value binding, zx_value args) {
  zx_value held = u_at(binding, 0);
  if (!u_int(binding, 1)) {
    u_number(held, "previousZoom", 0);
    return zxv_boolean(0);
  }
  float zoom = (float)u_at_number(args, 1) - (float)u_at_number(args, 0);
  float amount = zoom - (float)u_num(held, "previousZoom");
  u_number(held, "previousZoom", zoom);
  float width = ctl_service("graphics", "getWidth"),
        height = ctl_service("graphics", "getHeight");
  return gdx_invoke(u_get(held, "controller"), "pinchZoom",
                    zxv_list(zxv_number(amount / (width > height ? height : width))));
}

static void ctl_fields(zx_value self, const char *const *names, const double *values,
                       int count, int kind) {
  for (int i = 0; i < count; i++) {
    gdx_number_field(self, names[i], kind, zxv_number(values[i]));
  }
}

static zx_value camera_input_new(zx_value unused, zx_value args) {
  zx_value held = zxv_call0(zxv_import("./game.c", "GestureAdapter")),
           camera = u_at(args, 0);
  zx_value methods;
  if (gdx_class(held, "camera_input", 0, &methods)) {
    gdx_share(methods, "touchDown", ci_gesture, 0, 0);
    gdx_share(methods, "zoom", ci_gesture, 1, 0);
  }

  u_number(held, "previousZoom", 0);
  zx_value self = zxv_call1(zxv_import("./game.c", "GestureDetector"), held);
  u_set(held, "controller", self);
  zx_value shared;
  if (gdx_class(self, "camera_controller", 0, &shared)) {
    static const char *const names[] = {
        "update",   "touchDown", "touchUp",  "touchDragged",
        "scrolled", "keyDown",   "keyUp",    "setInvertedControls",
        "process",  "zoom",      "pinchZoom"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share_over(shared, names[i], ci_method, i);
    }
    gdx_identify(shared, CONTROLLER_PACKAGE "CameraInputController");
  }
  static const char *const whole[] = {
      "rotateButton", "translateButton", "forwardButton",  "activateKey",
      "forwardKey",   "backwardKey",     "rotateRightKey", "rotateLeftKey"};
  static const double codes[] = {0, 1, 2, 0, 51, 47, 29, 32};
  ctl_fields(self, whole, codes, u_count(whole), 1);
  static const char *const parts[] = {"rotateAngle", "translateUnits", "scrollFactor",
                                      "pinchZoomFactor"};
  static const double sizes[] = {360, 10, -0.1f, 10};
  ctl_fields(self, parts, sizes, u_count(parts), 0);
  static const char *const on[] = {"alwaysScroll", "autoUpdate", "translateTarget",
                                   "forwardTarget"};
  static const char *const off[] = {"scrollTarget", "activatePressed",
                                    "controlsInverted"};
  for (int i = 0; i < u_count(on); i++) {
    u_set(self, on[i], zxv_boolean(1));
    u_set(self, ci_pressed[i], zxv_boolean(0));
  }
  for (int i = 0; i < u_count(off); i++) {
    u_set(self, off[i], zxv_boolean(0));
  }
  u_set(self, "target", ctl_vector(0, 0, 0));
  u_set(self, "camera", u_is_undefined(camera) ? zxv_null() : camera);
  u_number(self, "button", -1);
  u_number(self, "__touched", 0);
  return self;
}

enum { FP_KEY_DOWN, FP_KEY_UP, FP_VELOCITY, FP_DEGREES, FP_DRAG, FP_UPDATE };

static void fp_update(zx_value self, float delta) {
  static const char *const keys[] = {"forwardKey",     "backwardKey", "strafeLeftKey",
                                     "strafeRightKey", "upKey",       "downKey"};
  zx_value camera = u_get(self, "camera");
  float speed = u_num(self, "velocity");
  for (int i = 0; i < u_count(keys); i++) {
    zx_value held =
        zxv_method1(u_get(self, "keys"), "containsKey", u_get(self, keys[i]));
    if (zxv_truth(held)) {
      int back = i == 1 || i == 2 || i == 5;
      zx_value way = i < 2   ? vector_copy(u_get(camera, "direction"))
                     : i < 4 ? camera_side(camera)
                             : vector_copy(u_get(camera, "up"));
      zxv_method0(way, "nor");
      zxv_method1(way, "scl", zxv_number((float)((back ? -delta : delta) * speed)));
      zxv_method1(u_get(camera, "position"), "add", way);
    }
  }
  if (ctl_flag(self, "autoUpdate")) {
    zxv_method1(camera, "update", zxv_boolean(1));
  }
}

static zx_value fp_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case FP_KEY_DOWN:
    zxv_method2(u_get(self, "keys"), "put", first, first);
    return zxv_boolean(1);
  case FP_KEY_UP:
    zxv_method2(u_get(self, "keys"), "remove", first, zxv_number(0));
    return zxv_boolean(1);
  case FP_VELOCITY:
    u_number(self, "velocity", (float)u_at_number(args, 0));
    break;
  case FP_DEGREES:
    u_number(self, "degreesPerPixel", (float)u_at_number(args, 0));
    break;
  case FP_DRAG: {
    float degrees = u_num(self, "degreesPerPixel"),
          x = -ctl_service("input", "getDeltaX") * degrees,
          y = -ctl_service("input", "getDeltaY") * degrees;
    zx_value camera = u_get(self, "camera"), direction = u_get(camera, "direction");
    zxv_method2(direction, "rotate", u_get(camera, "up"), zxv_number(x));
    zxv_method2(direction, "rotate", zxv_method0(camera_side(camera), "nor"),
                zxv_number(y));
    return zxv_boolean(1);
  }
  case FP_UPDATE:
    fp_update(self, u_is_undefined(first) ? ctl_service("graphics", "getDeltaTime")
                                          : (float)u_at_number(args, 0));
    break;
  }
  return zxv_undefined();
}

static zx_value first_person_new(zx_value unused, zx_value args) {
  zx_value self = zxv_call0(zxv_import("./records.c", "InputAdapter")),
           camera = u_at(args, 0);
  zx_value methods;
  if (gdx_class(self, "first_person", 0, &methods)) {
    static const char *const names[] = {"keyDown",      "keyUp",
                                        "setVelocity",  "setDegreesPerPixel",
                                        "touchDragged", "update"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], fp_method, i, 0);
    }
    gdx_identify(methods, CONTROLLER_PACKAGE "FirstPersonCameraController");
  }

  static const char *const whole[] = {"strafeLeftKey", "strafeRightKey", "forwardKey",
                                      "backwardKey",   "upKey",          "downKey"};
  static const double codes[] = {29, 32, 51, 47, 45, 33};
  ctl_fields(self, whole, codes, u_count(whole), 1);
  u_set(self, "autoUpdate", zxv_boolean(1));
  u_set(self, "camera", u_is_undefined(camera) ? zxv_null() : camera);
  u_set(self, "keys", zxv_call0(zxv_import("./collections.c", "IntIntMap")));
  u_number(self, "velocity", 5);
  u_number(self, "degreesPerPixel", 0.5);

  return self;
}
#endif
