#ifndef GDX_SCENE_DRAG_DROP_H
#define GDX_SCENE_DRAG_DROP_H
#define DROP_NAME SCENE_BASE "utils.DragAndDrop"

static zx_value drop_part_new(zx_value target, zx_value args) {
  zx_value self = zxv_object(), actor = scene_actor_ref(u_at(args, 0));
  node_required(actor, "actor cannot be null.");
  u_set(self, "_actor", actor);
  zx_value methods;
  if (gdx_class(self, "drop_part", 0, &methods)) {
    scene_share_read(methods, "_actor", "getActor");
    gdx_identify(methods, DROP_NAME ".Target");
  }

  zx_value noop = zxv_bind(input_default, zxv_number(INPUT_UP));
  if (!zxv_truth(target)) {
    u_set(self, "drag", noop);
    u_set(self, "dragStop", noop);
    return gdx_identify(self, DROP_NAME ".Source");
  }
  zx_value stage = u_get(actor, "stage");
  if (!u_is_null(stage) && zxv_equal(actor, zxv_method0(stage, "getRoot"))) {
    node_required(zxv_null(), "The stage root cannot be a drag and drop target.");
  }
  u_set(self, "reset", noop);
  return self;
}

static zx_value drop_local(zx_value target, float x, float y) {
  return zxv_method1(
      zxv_method0(target, "getActor"), "stageToLocalCoordinates",
      zxv_call2(zxv_import("./gdx.c", "Vector2"), zxv_number(x), zxv_number(y)));
}

static zx_value drop_offer(zx_value self, zx_value source, zx_value at, int pointer,
                           int drop) {
  zx_value target = u_get(self, "_target"),
           call = zxv_list(source, u_get(self, "_payload"), u_get(at, "x"),
                           u_get(at, "y"), zxv_number(pointer));
  return gdx_invoke(target, drop ? "drop" : "drag", call);
}

static void drop_start(zx_value self, zx_value source, zx_value listener,
                       zx_value args) {
  zx_value event = u_at(args, 0);
  if (u_num(self, "_pointer") != -1) {
    zxv_method0(event, "stop");
    return;
  }
  u_number(self, "_pointer", u_int(args, 3));
  u_number(self, "_validTime", floor(zxv_now()) + u_num(self, "_dragTime"));
  u_set(self, "_source", source);
  zx_value payload =
      gdx_invoke(source, "dragStart",
                 zxv_list(event, zxv_method0(listener, "getTouchDownX"),
                          zxv_method0(listener, "getTouchDownY"), u_at(args, 3)));
  u_set(self, "_payload", u_is_undefined(payload) ? zxv_null() : payload);
  zxv_method0(event, "stop");
  if (zxv_truth(u_get(self, "_cancelFocus")) && !u_is_null(u_get(self, "_payload"))) {
    zx_value actor = zxv_method0(source, "getActor"), stage = u_get(actor, "stage");
    if (!u_is_null(stage)) {
      zxv_method2(stage, "cancelTouchFocusExcept", listener, actor);
    }
  }
}

/* The dragged actor would hide what lies below, so move it away for the hit. */
static zx_value drop_hit(zx_value self, zx_value stage, float x, float y) {
  zx_value actor = u_get(self, "_dragActor"), at_x = zxv_null(), at_y = zxv_null(),
           far = zxv_number(2147483647.0);
  if (!u_is_null(actor)) {
    at_x = u_get(actor, "x");
    at_y = u_get(actor, "y");
    zxv_method2(actor, "setPosition", far, far);
  }
  zx_value hit =
      zxv_method3(stage, "hit", zxv_number(x), zxv_number(y), zxv_boolean(1));
  if (u_is_null(hit)) {
    hit = zxv_method3(stage, "hit", zxv_number(x), zxv_number(y), zxv_boolean(0));
  }
  if (!u_is_null(actor)) {
    zxv_method2(actor, "setPosition", at_x, at_y);
  }
  return hit;
}

static void drop_place(zx_value self, zx_value stage, zx_value event) {
  zx_value payload = u_get(self, "_payload"), old = u_get(self, "_dragActor"),
           actor = zxv_null();
  if (!u_is_null(u_get(self, "_target"))) {
    actor = zxv_truth(u_get(self, "_valid"))
                ? zxv_method0(payload, "getValidDragActor")
                : zxv_method0(payload, "getInvalidDragActor");
  }
  if (u_is_null(actor)) {
    actor = zxv_method0(payload, "getDragActor");
  }
  if (!zxv_equal(actor, old)) {
    if (!u_is_null(old) && zxv_truth(u_get(self, "_removeActor"))) {
      zxv_method0(old, "remove");
    }
    u_set(self, "_dragActor", actor);
    tip_required(actor);
    int added = u_is_null(u_get(actor, "stage"));
    u_set(self, "_removeActor", zxv_boolean(added));
    if (added) {
      zxv_method1(stage, "addActor", actor);
    }
  }
  if (u_is_null(actor)) {
    return;
  }
  float width = u_num(actor, "_width"), height = u_num(actor, "_height"),
        x = (float)u_num(event, "stageX") - width + (float)u_num(self, "_actorX"),
        y = (float)u_num(event, "stageY") + (float)u_num(self, "_actorY");
  if (zxv_truth(u_get(self, "_keepWithin"))) {
    float room_x = zxv_as_number(zxv_method0(stage, "getWidth")),
          room_y = zxv_as_number(zxv_method0(stage, "getHeight"));
    x = x < 0 ? 0 : x;
    y = y < 0 ? 0 : y;
    x = x + width > room_x ? room_x - width : x;
    y = y + height > room_y ? room_y - height : y;
  }
  zxv_method2(actor, "setPosition", zxv_number(x), zxv_number(y));
}

static void drop_move(zx_value self, zx_value source, zx_value args) {
  zx_value event = u_at(args, 0), payload = u_get(self, "_payload");
  int pointer = u_int(args, 3);
  if (u_is_null(payload) || pointer != u_num(self, "_pointer")) {
    return;
  }
  gdx_invoke(source, "drag", args);
  zx_value stage = zxv_method0(event, "getStage"), targets = u_get(self, "_targets"),
           next = zxv_null(), old = u_get(self, "_target");
  float x = (float)u_num(event, "stageX") + (float)u_num(self, "_offsetX"),
        y = (float)u_num(event, "stageY") + (float)u_num(self, "_offsetY");
  zx_value hit = drop_hit(self, stage, x, y);
  u_set(self, "_valid", zxv_boolean(0));
  for (int i = 0; !u_is_null(hit) && u_is_null(next) && i < zxv_length(targets); i++) {
    zx_value target = u_at(targets, i);
    if (zxv_truth(zxv_method1(zxv_method0(target, "getActor"), "isAscendantOf", hit))) {
      next = target;
    }
  }
  if (!zxv_equal(next, old)) {
    if (!u_is_null(old)) {
      zxv_method2(old, "reset", source, payload);
    }
    u_set(self, "_target", next);
  }
  if (!u_is_null(next)) {
    u_set(self, "_valid",
          zxv_boolean(
              zxv_truth(drop_offer(self, source, drop_local(next, x, y), pointer, 0))));
  }
  drop_place(self, stage, event);
}

static void drop_stop(zx_value self, zx_value source, zx_value args) {
  zx_value event = u_at(args, 0), payload = u_get(self, "_payload"),
           target = u_get(self, "_target"), actor = u_get(self, "_dragActor");
  int pointer = u_int(args, 3), valid = zxv_truth(u_get(self, "_valid"));
  if (pointer != u_num(self, "_pointer")) {
    return;
  }
  u_number(self, "_pointer", -1);
  if (u_is_null(payload)) {
    return;
  }
  float x = (float)u_num(event, "stageX") + (float)u_num(self, "_offsetX"),
        y = (float)u_num(event, "stageY") + (float)u_num(self, "_offsetY");
  if (floor(zxv_now()) < u_num(self, "_validTime")) {
    valid = 0;
  } else if (!valid && !u_is_null(target)) {
    valid = zxv_truth(drop_offer(self, source, drop_local(target, x, y), pointer, 0));
  }
  if (!u_is_null(actor) && zxv_truth(u_get(self, "_removeActor"))) {
    zxv_method0(actor, "remove");
  }
  if (valid) {
    drop_offer(self, source, drop_local(target, x, y), pointer, 1);
  }
  gdx_invoke(source, "dragStop",
             zxv_list(event, u_at(args, 1), u_at(args, 2), u_at(args, 3), payload,
                      valid ? target : zxv_null()));
  if (!u_is_null(target)) {
    zxv_method2(target, "reset", source, payload);
  }
  u_set(self, "_source", zxv_null());
  u_set(self, "_payload", zxv_null());
  u_set(self, "_target", zxv_null());
  u_set(self, "_dragActor", zxv_null());
  u_set(self, "_valid", zxv_boolean(0));
}

enum { DROP_START, DROP_DRAG, DROP_STOP };

static zx_value drop_event(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), source = u_at(binding, 1);
  int op = u_int(binding, 2);
  if (op == DROP_START) {
    drop_start(self, source, u_at(binding, 3), args);
  } else if (op == DROP_DRAG) {
    drop_move(self, source, args);
  } else {
    drop_stop(self, source, args);
  }
  return zxv_undefined();
}

enum {
  DD_ADD_SOURCE,
  DD_REMOVE_SOURCE,
  DD_ADD_TARGET,
  DD_REMOVE_TARGET,
  DD_CLEAR,
  DD_CANCEL,
  DD_ACTOR,
  DD_OFFSET,
  DD_DRAGGING,
  DD_VALID
};

static zx_value drop_listener(zx_value self, zx_value source, int remove) {
  zx_value sources = u_get(self, "_sources"), kept = zxv_array(), found = zxv_null();
  for (int i = 0; i < zxv_length(sources); i++) {
    zx_value entry = u_at(sources, i);
    if (zxv_equal(u_at(entry, 0), source)) {
      found = u_at(entry, 1);
    } else {
      u_push(kept, entry);
    }
  }
  if (remove) {
    u_set(self, "_sources", kept);
  }
  return found;
}

static zx_value drop_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == DD_ADD_SOURCE) {
    zx_value listener =
        listener_new(zxv_list(zxv_null(), zxv_number(INPUT_DRAG)), zxv_array());
    static const char *const names[] = {"dragStart", "drag", "dragStop"};
    for (int i = 0; i <= DROP_STOP; i++) {
      u_set(listener, names[i],
            zxv_bind(drop_event, zxv_list(self, first, zxv_number(i), listener)));
    }
    zxv_method1(listener, "setTapSquareSize", u_get(self, "_tapSquare"));
    zxv_method1(listener, "setButton", u_get(self, "_button"));
    zxv_method1(zxv_method0(first, "getActor"), "addCaptureListener", listener);
    drop_listener(self, first, 1);
    u_push(u_get(self, "_sources"), zxv_list(first, listener));
  } else if (op == DD_REMOVE_SOURCE) {
    zxv_method1(zxv_method0(first, "getActor"), "removeCaptureListener",
                drop_listener(self, first, 1));
  } else if (op == DD_ADD_TARGET) {
    u_push(u_get(self, "_targets"), first);
  } else if (op == DD_REMOVE_TARGET) {
    u_set(self, "_targets", tip_forget(u_get(self, "_targets"), first));
  } else if (op == DD_CLEAR) {
    zx_value sources = u_get(self, "_sources");
    for (int i = 0; i < zxv_length(sources); i++) {
      zx_value entry = u_at(sources, i);
      zxv_method1(zxv_method0(u_at(entry, 0), "getActor"), "removeCaptureListener",
                  u_at(entry, 1));
    }
    u_set(self, "_targets", zxv_array());
    u_set(self, "_sources", zxv_array());
  } else if (op == DD_CANCEL) {
    zx_value listener = drop_listener(self, first, 0);
    if (!u_is_null(listener)) {
      zx_value actor = zxv_method0(first, "getActor"), stage = u_get(actor, "stage");
      if (!u_is_null(stage)) {
        zxv_method2(stage, "cancelTouchFocusExcept", listener, actor);
      }
    }
  } else if (op == DD_ACTOR || op == DD_OFFSET) {
    u_number(self, op == DD_ACTOR ? "_actorX" : "_offsetX",
             (float)u_at_number(args, 0));
    u_number(self, op == DD_ACTOR ? "_actorY" : "_offsetY",
             (float)u_at_number(args, 1));
  } else {
    int dragging = !u_is_null(u_get(self, "_payload"));
    return zxv_boolean(dragging && (op == DD_DRAGGING ||
                                    floor(zxv_now()) >= u_num(self, "_validTime")));
  }
  return zxv_undefined();
}

static zx_value drop_new(zx_value unused, zx_value args) {
  zx_value self = zxv_object();
  static const char *const numbers[] = {"_tapSquare", "_button",  "_actorX",
                                        "_actorY",    "_offsetX", "_offsetY",
                                        "_dragTime",  "_pointer", "_validTime"};
  static const float starts[] = {8, 0, 0, 0, 0, 0, 250, -1, 0};
  for (int i = 0; i < u_count(numbers); i++) {
    u_number(self, numbers[i], starts[i]);
  }
  static const char *const empty[] = {"_source", "_payload", "_target", "_dragActor"};
  for (int i = 0; i < u_count(empty); i++) {
    u_set(self, empty[i], zxv_null());
  }
  u_set(self, "_valid", zxv_boolean(0));
  u_set(self, "_removeActor", zxv_boolean(0));
  u_set(self, "_cancelFocus", zxv_boolean(1));
  u_set(self, "_keepWithin", zxv_boolean(1));
  u_set(self, "_targets", zxv_array());
  u_set(self, "_sources", zxv_array());

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"addSource",
                                        "removeSource",
                                        "addTarget",
                                        "removeTarget",
                                        "clear",
                                        "cancelTouchFocusExcept",
                                        "setDragActorPosition",
                                        "setTouchOffset",
                                        "isDragging",
                                        "isDragValid"};
    for (int i = 0; i <= DD_VALID; i++) {
      gdx_share(methods, names[i], drop_method, i, 0);
    }
    static const char *const fields[] = {"_tapSquare", "_button", "_dragTime",
                                         "_cancelFocus", "_keepWithin"};
    static const int kinds[] = {0, 1, 1, 4, 4};
    static const char *const setters[] = {"setTapSquareSize", "setButton",
                                          "setDragTime", "setCancelTouchFocus",
                                          "setKeepWithinStage"};
    for (int i = 0; i < u_count(fields); i++) {
      scene_share_set(methods, fields[i], setters[i], kinds[i]);
    }
    scene_share_read(methods, "_dragTime", "getDragTime");
    scene_share_read(methods, "_dragActor", "getDragActor");
    scene_share_read(methods, "_payload", "getDragPayload");
    scene_share_read(methods, "_source", "getDragSource");
    gdx_identify(methods, DROP_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

enum { EDGE_STEP, EDGE_DRAG, EDGE_STOP, EDGE_SETUP, EDGE_PADDING };

static zx_value edge_scroll(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), pane = u_get(self, "_pane"),
           up = u_get(self, "_up"), down = u_get(self, "_down");
  int op = u_int(binding, 1);
  if (op == EDGE_STEP) {
    float alpha =
        (float)(floor(zxv_now()) - u_num(self, "_start")) / (float)u_num(self, "_ramp");
    float pixels = zxv_as_number(zxv_method3(
        u_get(zxv_import("./math.c", "Interpolation"), "exp5In"), "apply",
        u_get(self, "_slow"), u_get(self, "_fast"), zxv_number(fminf(1, alpha))));
    float at = zxv_as_number(zxv_method0(pane, "getScrollY"));
    zxv_method1(self, "scroll",
                zxv_number(u_int(binding, 2) ? at + pixels : at - pixels));
  } else if (op == EDGE_SETUP) {
    u_number(self, "_slow", (float)u_at_number(args, 0));
    u_number(self, "_fast", (float)u_at_number(args, 1));
    u_number(self, "_tick", (float)u_at_number(args, 2));
    u_number(self, "_ramp", trunc((float)u_at_number(args, 3) * 1000.0f));
  } else if (op == EDGE_PADDING) {
    u_number(self, "_padTop", (float)u_at_number(args, 0));
    u_number(self, "_padBottom", (float)u_at_number(args, 1));
  } else {
    zx_value run = zxv_null();
    if (op == EDGE_DRAG) {
      zx_value actor = zxv_method0(u_at(args, 0), "getListenerActor"),
               at = zxv_method2(actor, "localToActorCoordinates", pane,
                                zxv_call2(zxv_import("./gdx.c", "Vector2"),
                                          u_at(args, 1), u_at(args, 2)));
      zx_value y = u_get(at, "y");
      run = zxv_truth(zxv_method1(self, "isAbove", y))   ? up
            : zxv_truth(zxv_method1(self, "isBelow", y)) ? down
                                                         : run;
    }
    if (!zxv_equal(run, up)) {
      zxv_method0(up, "cancel");
    }
    if (!zxv_equal(run, down)) {
      zxv_method0(down, "cancel");
    }
    if (!u_is_null(run) && !zxv_truth(zxv_method0(run, "isScheduled"))) {
      zx_value tick = u_get(self, "_tick");
      u_number(self, "_start", floor(zxv_now()));
      zxv_call3(tip_timer("schedule"), run, tick, tick);
    }
  }
  return zxv_undefined();
}

enum { EDGE_ABOVE, EDGE_BELOW, EDGE_SCROLL };

static zx_value edge_test(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), pane = u_get(self, "_pane");
  int op = u_int(binding, 1);
  float y = u_at_number(args, 0);
  if (op == EDGE_SCROLL) {
    return zxv_method1(pane, "setScrollY", zxv_number(y));
  }
  return zxv_boolean(op == EDGE_ABOVE ? y >= (float)u_num(pane, "_height") -
                                                 (float)u_num(self, "_padTop")
                                      : y < (float)u_num(self, "_padBottom"));
}

static zx_value drag_scroll_new(zx_value unused, zx_value args) {
  zx_value self =
               listener_new(zxv_list(zxv_null(), zxv_number(INPUT_DRAG)), zxv_array()),
           task = zxv_import("./game.c", "Task"), up = zxv_call0(task),
           down = zxv_call0(task);
  u_set(self, "_pane", scene_actor_ref(u_at(args, 0)));
  u_set(self, "_up", up);
  u_set(self, "_down", down);
  u_set(up, "run", u_bind(edge_scroll, self, EDGE_STEP, 0));
  u_set(down, "run", u_bind(edge_scroll, self, EDGE_STEP, 1));
  static const char *const numbers[] = {"_slow",  "_fast",   "_tick",     "_ramp",
                                        "_start", "_padTop", "_padBottom"};
  static const float starts[] = {15, 75, 0.05f, 1750, 0, 0, 0};
  for (int i = 0; i < u_count(numbers); i++) {
    u_number(self, numbers[i], starts[i]);
  }

  zx_value methods;
  if (gdx_class(self, "drag_scroll", 0, &methods)) {
    static const char *const names[] = {"drag", "dragStop", "setup", "setPadding"};
    static const char *const tests[] = {"isAbove", "isBelow", "scroll"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], edge_scroll, EDGE_DRAG + i, 0);
    }
    for (int i = 0; i <= EDGE_SCROLL; i++) {
      gdx_share(methods, tests[i], edge_test, i, 0);
    }
    gdx_identify(methods, SCENE_BASE "utils.DragScrollListener");
  }

  return self;
}
#endif
