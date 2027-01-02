#ifndef GDX_SCENE_GESTURE_H
#define GDX_SCENE_GESTURE_H

static zx_value gesture_point(zx_value x, zx_value y) {
  return zxv_call2(zxv_import("./gdx.c", "Vector2"), x, y);
}

static zx_value gesture_local(zx_value self, zx_value x, zx_value y) {
  return zxv_method1(u_get(self, "_actor"), "stageToLocalCoordinates",
                     gesture_point(x, y));
}

/* Distances and speeds scale and rotate with the actor but do not move. */
static zx_value gesture_amount(zx_value self, zx_value x, zx_value y) {
  zx_value zero = zxv_number(0);
  return zxv_method1(gesture_local(self, x, y), "sub", gesture_local(self, zero, zero));
}

enum { GA_TAP, GA_PRESS, GA_FLING, GA_PAN, GA_PAN_STOP, GA_ZOOM, GA_PINCH };

static zx_value gesture_relay(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), event = u_get(self, "_event"), a = u_at(args, 0),
           b = u_at(args, 1), c = u_at(args, 2), d = u_at(args, 3);
  int op = u_int(binding, 1);
  if (op == GA_ZOOM) {
    zxv_method3(self, "zoom", event, a, b);
  } else if (op == GA_PINCH) {
    zx_value call = zxv_list(event);
    for (int i = 0; i < 4; i++) {
      zx_value point = u_at(args, i);
      u_push(call, gesture_local(self, u_get(point, "x"), u_get(point, "y")));
    }
    gdx_invoke(self, "pinch", call);
  } else if (op == GA_FLING) {
    zx_value speed = gesture_amount(self, a, b);
    gdx_invoke(self, "fling", zxv_list(event, u_get(speed, "x"), u_get(speed, "y"), c));
  } else {
    zx_value at = gesture_local(self, a, b), x = u_get(at, "x"), y = u_get(at, "y");
    if (op == GA_PRESS) {
      return zxv_method3(self, "longPress", u_get(self, "_actor"), x, y);
    }
    if (op == GA_PAN) {
      zx_value moved = gesture_amount(self, c, d);
      c = u_get(moved, "x");
      d = u_get(moved, "y");
      gdx_invoke(self, "pan", zxv_list(event, x, y, c, d));
    } else if (op == GA_TAP) {
      gdx_invoke(self, "tap", zxv_list(event, x, y, c, d));
    } else {
      gdx_invoke(self, "panStop", zxv_list(event, x, y, c, d));
    }
  }
  return zxv_boolean(1);
}

static zx_value gesture_handle(zx_value self, zx_value args) {
  zx_value event = u_at(args, 0), detector = u_get(self, "_detector");
  if (u_is_null(event) || u_is_undefined(u_get(event, "toCoordinates"))) {
    return zxv_boolean(0);
  }
  zx_value type = zxv_method0(event, "getType");
  tip_required(type);
  int op = zxv_as_number(zxv_method0(type, "ordinal"));
  if (op > INPUT_MOVE) {
    return zxv_boolean(0);
  }
  zx_value x = zxv_method0(event, "getStageX"), y = zxv_method0(event, "getStageY"),
           pointer = zxv_method0(event, "getPointer"),
           button = zxv_method0(event, "getButton"),
           actor = zxv_method0(event, "getListenerActor");
  if (op == INPUT_UP && zxv_truth(zxv_method0(event, "isTouchFocusCancel"))) {
    zxv_method0(detector, "reset");
    u_set(self, "_event", zxv_null());
    u_set(self, "_actor", zxv_null());
    u_set(self, "_target", zxv_null());
    return zxv_boolean(0);
  }
  u_set(self, "_actor", actor);
  if (op == INPUT_DOWN) {
    u_set(self, "_target", zxv_method0(event, "getTarget"));
  } else {
    u_set(self, "_event", event);
  }
  zx_value call = zxv_list(x, y, pointer, button);
  if (op == INPUT_MOVE) {
    zxv_method3(detector, "touchDragged", x, y, pointer);
    return zxv_boolean(1);
  }
  zxv_call(op == INPUT_DOWN ? u_get(detector, "touchDown") : u_get(detector, "touchUp"),
           call);
  tip_required(actor);
  zx_value at = gesture_local(self, x, y);
  gdx_invoke(self, op == INPUT_DOWN ? "touchDown" : "touchUp",
             zxv_list(event, u_get(at, "x"), u_get(at, "y"), pointer, button));
  if (op == INPUT_DOWN) {
    if (zxv_truth(zxv_method0(event, "getTouchFocus"))) {
      gdx_invoke(
          zxv_method0(event, "getStage"), "addTouchFocus",
          zxv_list(self, actor, zxv_method0(event, "getTarget"), pointer, button));
    }
  } else {
    u_set(self, "_event", zxv_null());
    u_set(self, "_actor", zxv_null());
    u_set(self, "_target", zxv_null());
  }
  return zxv_boolean(1);
}

static zx_value gesture_listener_new(zx_value unused, zx_value args) {
  zx_value self = zxv_object(),
           relay = zxv_call0(zxv_import("./game.c", "GestureAdapter"));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_identify(methods, SCENE_BASE "EventListener");
    gdx_share_self(methods, "__sceneListener", scene_identity);
    gdx_share_self(methods, "handle", gesture_handle);
    scene_share_read(methods, "_detector", "getGestureDetector");
    scene_share_read(methods, "_target", "getTouchDownTarget");
    gdx_identify(methods, SCENE_BASE "utils.ActorGestureListener");
  }
  zxv_set_prototype(self, methods);

  static const char *const names[] = {"tap",     "longPress", "fling", "pan",
                                      "panStop", "zoom",      "pinch"};
  zx_value noop = zxv_bind(input_default, zxv_number(INPUT_UP));
  for (int i = 0; i <= GA_PINCH; i++) {
    u_set(relay, names[i], u_bind(gesture_relay, self, i, 0));
    u_set(self, names[i], noop);
  }
  u_set(self, "longPress", zxv_bind(input_default, zxv_number(INPUT_DOWN)));
  u_set(self, "touchDown", noop);
  u_set(self, "touchUp", noop);

  zx_value full = zxv_array();
  for (int i = 0; i < zxv_length(args) && !u_is_undefined(u_at(args, i)); i++) {
    u_push(full, u_at(args, i));
  }
  u_push(full, relay);
  u_set(self, "_detector", zxv_call(zxv_import("./game.c", "GestureDetector"), full));
  u_set(self, "_event", zxv_null());
  u_set(self, "_actor", zxv_null());
  u_set(self, "_target", zxv_null());

  return self;
}
#endif
