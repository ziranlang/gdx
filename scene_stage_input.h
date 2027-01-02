#ifndef GDX_SCENE_STAGE_INPUT_H
#define GDX_SCENE_STAGE_INPUT_H

static zx_value stage_listener(zx_value value) {
  if (!u_is_null(value) && u_is_function(u_get(value, "__sceneListener"))) {
    return zxv_method0(value, "__sceneListener");
  }
  return value;
}

/* The pools hand out the same events again, as libGDX does. */
static zx_value stage_pools(void) {
  zx_value pools = zxv_call0(zxv_import("./collections.c", "PoolManager"));
  pool_add(pools, scene_input_type);
  pool_add(pools, scene_focus_type);
  pool_add(pools, scene_touch_type);
  return pools;
}

static zx_value stage_event(zx_value stage, zx_value type) {
  zx_value event = zxv_method1(u_get(stage, "pools"), "obtain", type);
  u_set(event, "stage", stage);
  return event;
}

static void stage_event_done(zx_value stage, zx_value event) {
  zxv_method1(u_get(stage, "pools"), "free", event);
}

static zx_value stage_input_event(zx_value stage, int op) {
  zx_value event = stage_event(stage, scene_input_type);
  u_set(event, "type", u_get(u_get(stage, "inputTypes"), input_methods[op]));
  return event;
}

static zx_value stage_touch_edit(zx_value binding, zx_value args) {
  zx_value focuses = u_get(u_at(binding, 0), "focuses"),
           listener = stage_listener(u_at(args, 0)),
           actor = scene_actor_ref(u_at(args, 1)),
           target = scene_actor_ref(u_at(args, 2));
  if (!u_int(binding, 1)) {
    zx_value focus =
        zxv_record("listener", listener, "listenerActor", actor, "target", target,
                   "pointer", u_at(args, 3), "button", u_at(args, 4));
    zxv_method1(focuses, "add", focus);
  } else {
    for (int i = u_num(focuses, "size") - 1; i >= 0; i--) {
      zx_value f = scene_child(focuses, i);
      if (zxv_equal(listener, u_get(f, "listener")) &&
          zxv_equal(actor, u_get(f, "listenerActor")) &&
          zxv_equal(target, u_get(f, "target")) &&
          u_int(args, 3) == u_num(f, "pointer") &&
          u_int(args, 4) == u_num(f, "button")) {
        zxv_method1(focuses, "removeIndex", zxv_number(i));
      }
    }
  }
  return zxv_undefined();
}

/* Handlers may release focus while another listener is receiving the event. */
static void stage_deliver(zx_value stage, zx_value event, int op, int cancel,
                          zx_value listener, zx_value actor) {
  zx_value focuses = u_get(stage, "focuses"), snapshot = zxv_method0(focuses, "begin");
  int n = u_num(focuses, "size");
  for (int i = 0; i < n; i++) {
    zx_value f = u_at(snapshot, i), who = u_get(f, "listenerActor"),
             l = u_get(f, "listener");
    if (cancel) {
      if (cancel == 1 && !zxv_equal(who, actor)) {
        continue;
      }
      if (cancel == 2 && zxv_equal(who, actor) && zxv_equal(l, listener)) {
        continue;
      }
      u_set(event, "pointer", u_get(f, "pointer"));
      u_set(event, "button", u_get(f, "button"));
    } else if (u_num(f, "pointer") != u_num(event, "pointer") ||
               (op == INPUT_UP && u_num(f, "button") != u_num(event, "button"))) {
      continue;
    }
    zx_value live = op == INPUT_UP
                        ? zxv_method2(focuses, "removeValue", f, zxv_boolean(1))
                        : zxv_method2(focuses, "contains", f, zxv_boolean(1));
    if (!zxv_truth(live)) {
      continue;
    }
    u_set(event, "target", u_get(f, "target"));
    u_set(event, "listenerActor", who);
    if (zxv_truth(zxv_method1(l, "handle", event)) && !cancel) {
      zxv_method0(event, "handle");
    }
  }
  zxv_method0(focuses, "end");
}

static zx_value stage_cancel(zx_value binding, zx_value args) {
  zx_value stage = u_at(binding, 0), event = stage_input_event(stage, INPUT_UP);
  int op = u_int(binding, 1);
  u_number(event, "stageX", -2147483648.0);
  u_number(event, "stageY", -2147483648.0);
  int mode = op == 1 ? 2 : (!op && zxv_length(args) ? 1 : 3);
  zx_value actor = mode == 3 ? zxv_null() : scene_actor_ref(u_at(args, mode - 1));
  stage_deliver(stage, event, INPUT_UP, mode,
                mode == 2 ? stage_listener(u_at(args, 0)) : zxv_null(), actor);
  stage_event_done(stage, event);
  return op == 2 ? zxv_boolean(0) : zxv_undefined();
}

static zx_value stage_inside(zx_value unused, zx_value args) {
  zx_value stage = hook_self(args), v = u_get(stage, "viewport"),
           graphics = u_get(zxv_import("./game.c", "Gdx"), "graphics");
  int x = u_int(args, 1), y = u_int(args, 2),
      left = zxv_as_number(zxv_method0(v, "getScreenX")),
      bottom = zxv_as_number(zxv_method0(v, "getScreenY"));
  y = zxv_as_number(zxv_method0(graphics, "getHeight")) - 1 - y;
  return zxv_boolean(x >= left && y >= bottom &&
                     x < left + zxv_as_number(zxv_method0(v, "getScreenWidth")) &&
                     y < bottom + zxv_as_number(zxv_method0(v, "getScreenHeight")));
}

static zx_value stage_input_send(zx_value stage, zx_value event, int op,
                                 zx_value args) {
  zx_value root = u_get(stage, "root"), target = zxv_null();
  if (op >= INPUT_KEY_DOWN) {
    target = u_get(stage, "keyboard");
    if (op == INPUT_KEY_TYPED) {
      zxv_method1(event, "setCharacter", u_at(args, 0));
    } else {
      u_set(event, "keyCode", u_at(args, 0));
    }
  } else {
    int x = u_int(args, 0), y = u_int(args, 1);
    if (op == INPUT_MOUSE || op == INPUT_MOVE) {
      u_number(stage, "mouseX", x);
      u_number(stage, "mouseY", y);
    }
    if ((op == INPUT_DOWN || op == INPUT_MOUSE) &&
        !zxv_truth(gdx_invoke(stage, "isInsideViewport",
                              zxv_list(zxv_number(x), zxv_number(y))))) {
      return zxv_boolean(0);
    }
    if (op == INPUT_SCROLL) {
      x = u_num(stage, "mouseX");
      y = u_num(stage, "mouseY");
      target = u_get(stage, "scroll");
      u_set(event, "scrollAmountX", u_at(args, 0));
      u_set(event, "scrollAmountY", u_at(args, 1));
    }
    zx_value point =
        zxv_call2(zxv_import("./gdx.c", "Vector2"), zxv_number(x), zxv_number(y));
    zxv_method1(stage, "screenToStageCoordinates", point);
    u_set(event, "stageX", u_get(point, "x"));
    u_set(event, "stageY", u_get(point, "y"));
    if (op <= INPUT_MOVE) {
      int pointer = u_int(args, 2);
      if (pointer < 0 || pointer >= 20) {
        contract_error("ArrayIndexOutOfBoundsException");
      }
      zx_value tracks = u_get(stage, "pointers"), track = u_at(tracks, pointer);
      if (u_is_null(track) || u_is_undefined(track)) {
        track = zxv_record("over", zxv_null(), "active", zxv_boolean(0));
        zxv_set(tracks, zxv_number(pointer), track);
      }
      u_number(track, "mouseX", x);
      u_number(track, "mouseY", y);
      if (op != INPUT_MOVE) {
        u_set(track, "active", zxv_boolean(op == INPUT_DOWN));
      }
      u_set(event, "pointer", u_at(args, 2));
      if (op != INPUT_MOVE) {
        u_set(event, "button", u_at(args, 3));
      }
      if (op != INPUT_DOWN) {
        stage_deliver(stage, event, op, 0, zxv_null(), zxv_null());
        return zxv_method0(event, "isHandled");
      }
    }
    if (op != INPUT_SCROLL) {
      target = zxv_method3(stage, "hit", u_get(point, "x"), u_get(point, "y"),
                           zxv_boolean(1));
    }
    if (op == INPUT_DOWN && u_is_null(target) &&
        !zxv_truth(zxv_method0(root, "isTouchable"))) {
      return zxv_boolean(0);
    }
  }
  zxv_method1(u_is_null(target) ? root : target, "fire", event);
  return zxv_method0(event, "isHandled");
}

static zx_value stage_input(zx_value binding, zx_value args) {
  zx_value stage = u_at(binding, 0);
  int op = u_int(binding, 1);
  zx_value event = stage_input_event(stage, op),
           handled = stage_input_send(stage, event, op, args);
  stage_event_done(stage, event);
  return handled;
}

static void stage_input_init(zx_value stage, zx_value types) {
  u_set(stage, "inputTypes", types);
  u_set(stage, "pools", stage_pools());
  u_number(stage, "mouseX", 0);
  u_number(stage, "mouseY", 0);
  u_set(stage, "focuses",
        zxv_call2(zxv_import("./collections.c", "SnapshotArray"), zxv_boolean(1),
                  zxv_number(4)));
  zx_value methods;
  if (gdx_class(stage, "stage_input_init", 0, &methods)) {
    for (int i = 0; i <= INPUT_KEY_TYPED; i++) {
      if (i != INPUT_ENTER && i != INPUT_EXIT) {
        gdx_share(methods, input_methods[i], stage_input, i, 0);
      }
    }
    gdx_share(methods, "addTouchFocus", stage_touch_edit, 0, 0);
    gdx_share(methods, "removeTouchFocus", stage_touch_edit, 1, 0);
    gdx_share(methods, "cancelTouchFocus", stage_cancel, 0, 0);
    gdx_share(methods, "cancelTouchFocusExcept", stage_cancel, 1, 0);
    gdx_share(methods, "touchCancelled", stage_cancel, 2, 0);
  }
}
#endif
