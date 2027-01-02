#ifndef GDX_SCENE_EVENT_H
#define GDX_SCENE_EVENT_H

/* The pooled input event retains its coordinates and key data across reset. */
static void scene_reset(zx_value event) {
  static const char *const references[] = {"stage", "target", "listenerActor"};
  static const char *const flags[] = {"capture", "handled", "stopped", "cancelled"};
  for (int i = 0; i < 3; i++) {
    u_set(event, references[i], zxv_null());
  }
  for (int i = 0; i < 4; i++) {
    u_set(event, flags[i], zxv_boolean(0));
  }
  u_set(event, "bubbles", zxv_boolean(1));
}

enum { EV_HANDLE, EV_STOP, EV_CANCEL, EV_RESET, EV_COORDS, EV_FOCUS_CANCEL, EV_TEXT };

static zx_value scene_event_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == EV_CANCEL || op == EV_HANDLE) {
    u_set(self, "handled", zxv_boolean(1));
  }
  if (op == EV_CANCEL || op == EV_STOP) {
    u_set(self, "stopped", zxv_boolean(1));
  }
  if (op == EV_CANCEL) {
    u_set(self, "cancelled", zxv_boolean(1));
  }
  if (op == EV_RESET) {
    scene_reset(self);
    if (!u_is_undefined(u_get(self, "relatedActor"))) {
      u_set(self, "relatedActor", zxv_null());
    }
    if (u_int(binding, 2)) {
      u_number(self, "button", -1);
    }
  }
  if (op == EV_COORDS) {
    zx_value vector = u_at(args, 1);
    zxv_method2(vector, "set", u_get(self, "stageX"), u_get(self, "stageY"));
    return zxv_method1(u_at(args, 0), "stageToLocalCoordinates", vector);
  }
  if (op == EV_FOCUS_CANCEL) {
    return zxv_boolean(u_num(self, "stageX") == -2147483648.0 ||
                       u_num(self, "stageY") == -2147483648.0);
  }
  if (op == EV_TEXT) {
    zx_value type = u_get(self, "type");
    if (u_is_null(type)) {
      contract_error("NullPointerException");
    }
    return zxv_method0(type, "toString");
  }
  return zxv_undefined();
}

static zx_value scene_event_new(zx_value binding, zx_value args) {
  int input = zxv_truth(binding);
  zx_value self = zxv_object();
  zx_value shared;
  if (gdx_class(self, "scene_event", input, &shared)) {
    static const char *const methods[] = {
        "handle",  "stop", "cancel", "reset", "toCoordinates", "isTouchFocusCancel",
        "toString"};
    gdx_identify(shared, GDX_POOLABLE);
    gdx_identify(shared, SCENE_BASE "Event");
    if (input) {
      gdx_identify(shared, SCENE_BASE "InputEvent");
    }
    for (int i = 0; i < (input ? 7 : 4); i++) {
      gdx_share(shared, methods[i], scene_event_method, i, input);
    }
    scene_share_property(shared, "stage", "getStage", "setStage", 5);
    scene_share_property(shared, "target", "getTarget", "setTarget", 7);
    scene_share_property(shared, "listenerActor", "getListenerActor",
                         "setListenerActor", 7);
    scene_share_property(shared, "capture", "isCapture", "setCapture", 4);
    scene_share_property(shared, "bubbles", "getBubbles", "setBubbles", 4);
    scene_share_read(shared, "handled", "isHandled");
    scene_share_read(shared, "stopped", "isStopped");
    scene_share_read(shared, "cancelled", "isCancelled");
    if (input) {
      scene_share_property(shared, "type", "getType", "setType", 5);
      scene_share_property(shared, "relatedActor", "getRelatedActor", "setRelatedActor",
                           7);
      scene_share_property(shared, "touchFocus", "getTouchFocus", "setTouchFocus", 4);
    }
  }

  scene_reset(self);

  if (input) {
    u_set(self, "type", zxv_null());
    u_set(self, "relatedActor", zxv_null());
    u_set(self, "touchFocus", zxv_boolean(1));

    static const char *const keys[] = {"stageX",        "stageY",   "scrollAmountX",
                                       "scrollAmountY", "pointer",  "keyCode",
                                       "button",        "character"};
    static const char *const getters[] = {
        "getStageX",  "getStageY",  "getScrollAmountX", "getScrollAmountY",
        "getPointer", "getKeyCode", "getButton",        "getCharacter"};
    static const char *const setters[] = {
        "setStageX",  "setStageY",  "setScrollAmountX", "setScrollAmountY",
        "setPointer", "setKeyCode", "setButton",        "setCharacter"};
    for (int i = 0; i < 8; i++) {
      u_number(self, keys[i], 0);
      scene_property(self, keys[i], getters[i], setters[i], i < 4 ? 0 : i == 7 ? 6 : 1);
    }
  }
  return self;
}

#define FOCUS_EVENT SCENE_BASE "utils.FocusListener.FocusEvent"

static zx_value focus_event_new(zx_value binding, zx_value args) {
  zx_value self = scene_event_new(zxv_boolean(0), args);
  zx_value methods;
  if (gdx_class(self, "focus_event", 0, &methods)) {
    gdx_identify(methods, FOCUS_EVENT);
    scene_share_property(methods, "focused", "isFocused", "setFocused", 4);
    scene_share_property(methods, "type", "getType", "setType", 5);
    scene_share_property(methods, "relatedActor", "getRelatedActor", "setRelatedActor",
                         7);
  }

  u_set(self, "focused", zxv_boolean(0));
  u_set(self, "type", zxv_null());
  u_set(self, "relatedActor", zxv_null());

  return self;
}

static zx_value focus_event_class(void) {
  zx_value ctor =
      gdx_register(zxv_bind(focus_event_new, zxv_null()), FOCUS_EVENT,
                   GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, SCENE_BASE "Event");
  zx_value types =
      contract_enum(zxv_list(zxv_string("keyboard"), zxv_string("scroll")));
  u_set(
      ctor, "Type",
      gdx_register(types, FOCUS_EVENT ".Type", GDX_ENUM | GDX_STATIC | GDX_MEMBER, 0));
  return ctor;
}

static zx_value scene_input_types(void) {
  return contract_enum(zxv_list(zxv_string("touchDown"), zxv_string("touchUp"),
                                zxv_string("touchDragged"), zxv_string("mouseMoved"),
                                zxv_string("enter"), zxv_string("exit"),
                                zxv_string("scrolled"), zxv_string("keyDown"),
                                zxv_string("keyUp"), zxv_string("keyTyped")));
}
#endif
