#ifndef GDX_SCENE_STAGE_UPDATE_H
#define GDX_SCENE_STAGE_UPDATE_H

static void stage_crossing(zx_value stage, zx_value actor, zx_value other,
                           zx_value point, int pointer, int op) {
  zx_value event = stage_input_event(stage, op);
  u_set(event, "stageX", u_get(point, "x"));
  u_set(event, "stageY", u_get(point, "y"));
  u_number(event, "pointer", pointer);
  u_set(event, "relatedActor", other);
  zxv_method1(actor, "fire", event);
  stage_event_done(stage, event);
}

static void stage_hover(zx_value stage, zx_value track, int pointer) {
  zx_value old = u_get(track, "over");
  int active = pointer < 0 || zxv_truth(u_get(track, "active"));
  if (!active && u_is_null(old)) {
    return;
  }
  zx_value point = zxv_call2(zxv_import("./gdx.c", "Vector2"), u_get(track, "mouseX"),
                             u_get(track, "mouseY"));
  zxv_method1(stage, "screenToStageCoordinates", point);
  zx_value over = active ? zxv_method3(stage, "hit", u_get(point, "x"),
                                       u_get(point, "y"), zxv_boolean(1))
                         : zxv_null();
  if (zxv_equal(old, over)) {
    return;
  }
  if (!u_is_null(old)) {
    stage_crossing(stage, old, active ? over : old, point, pointer, INPUT_EXIT);
  }
  if (!u_is_null(over)) {
    stage_crossing(stage, over, old, point, pointer, INPUT_ENTER);
  }
  u_set(track, "over", over);
}

/* An actor that leaves the stage is no longer under a pointer. */
static void stage_forget(zx_value stage, zx_value track, zx_value actor, int pointer) {
  if (zxv_equal(u_get(track, "over"), actor)) {
    u_set(track, "over", zxv_null());
    zx_value point = zxv_call2(zxv_import("./gdx.c", "Vector2"), u_get(track, "mouseX"),
                               u_get(track, "mouseY"));
    zxv_method1(stage, "screenToStageCoordinates", point);
    stage_crossing(stage, actor, actor, point, pointer, INPUT_EXIT);
  }
}

static zx_value stage_removed(zx_value unused, zx_value args) {
  zx_value stage = hook_self(args), actor = u_at(args, 1),
           tracks = u_get(stage, "pointers");
  for (int i = 0; i < zxv_length(tracks); i++) {
    zx_value track = u_at(tracks, i);
    if (!u_is_null(track) && !u_is_undefined(track)) {
      stage_forget(stage, track, actor, i);
    }
  }
  stage_forget(stage, stage, actor, -1);
  return zxv_undefined();
}

static zx_value stage_act(zx_value stage, zx_value args) {
  zx_value services = zxv_import("./game.c", "Gdx"), tracks = u_get(stage, "pointers");
  float delta = zxv_length(args)
                    ? u_at_number(args, 0)
                    : fmin(zxv_as_number(zxv_method0(u_get(services, "graphics"),
                                                     "getDeltaTime")),
                           1.0f / 30);
  for (int i = 0; i < zxv_length(tracks); i++) {
    zx_value track = u_at(tracks, i);
    if (!u_is_null(track) && !u_is_undefined(track)) {
      stage_hover(stage, track, i);
    }
  }
  zx_value app = u_get(services, "app");
  if (u_is_null(app)) {
    contract_error("NullPointerException");
  }
  zx_value type = zxv_method0(app, "getType"),
           types = zxv_import("./contracts.c", "ApplicationType");
  if (zxv_equal(type, u_get(types, "Desktop")) ||
      zxv_equal(type, u_get(types, "Applet")) ||
      zxv_equal(type, u_get(types, "WebGL"))) {
    stage_hover(stage, stage, -1);
  }
  zxv_method1(u_get(stage, "root"), "act", zxv_number(delta));
  return zxv_undefined();
}

static zx_value stage_debug_mode(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), value = u_at(args, 0);
  int op = u_int(binding, 1), enabled = zxv_truth(value);
  static const char *const keys[] = {"debugAll", "debugMouse", "debugParent",
                                     "debugTable", "debugInvisible"};
  if (op == 4) {
    /* libGDX stores this setting but no drawing code reads it. */
    u_set(self, keys[op], zxv_boolean(enabled));
    return zxv_undefined();
  }
  if (op == 3) {
    zx_value types = zxv_import("./contracts.c", "Debug");
    if (u_is_null(value) || zxv_value_type(value) == ZXV_BOOLEAN) {
      value = u_get(types, enabled ? "all" : "none");
    }
    enabled = !zxv_equal(value, u_get(types, "none"));
  }
  if (!zxv_equal(value, u_get(self, keys[op]))) {
    u_set(self, keys[op], value);
    scene_enable_debug(enabled);
    if (!enabled) {
      zxv_method2(u_get(self, "root"), "setDebug", zxv_boolean(0), zxv_boolean(1));
    }
  }
  return zxv_undefined();
}

static zx_value stage_scissors(zx_value stage, zx_value args) {
  zx_value batch = u_get(stage, "batch");
  zx_value matrix =
      zxv_call_receiver(u_get(batch, "getTransformMatrix"), batch, zxv_array());
  return zxv_method3(u_get(stage, "viewport"), "calculateScissors", matrix,
                     u_at(args, 0), u_at(args, 1));
}

static void stage_update_init(zx_value stage) {
  u_set(stage, "over", zxv_null());
  u_set(stage, "pointers", zxv_array());
  zx_value methods;
  if (gdx_class(stage, "stage_update_init", 0, &methods)) {
    static const char *const modes[] = {"setDebugAll", "setDebugUnderMouse",
                                        "setDebugParentUnderMouse",
                                        "setDebugTableUnderMouse"};
    gdx_share_self(methods, "act", stage_act);
    gdx_share_self(methods, "draw", stage_draw);
    gdx_share_self(methods, "calculateScissors", stage_scissors);
    gdx_share_self(methods, "dispose", stage_dispose);
    gdx_share(methods, "setDebugInvisible", stage_debug_mode, 4, 0);
    for (int i = 0; i < 4; i++) {
      gdx_share(methods, modes[i], stage_debug_mode, i, 0);
    }
    scene_share_property(methods, "renderActions", "getActionsRequestRendering",
                         "setActionsRequestRendering", 4);
    scene_share_read(methods, "debugColor", "getDebugColor");
    scene_share_read(methods, "debugAll", "isDebugAll");
  }

  u_set(stage, "renderActions", zxv_boolean(1));

  u_set(stage, "debugColor",
        zxv_call(
            zxv_import("./color.c", "Color"),
            zxv_list(zxv_number(0), zxv_number(1), zxv_number(0), zxv_number(0.85f))));

  u_set(stage, "debugAll", zxv_boolean(0));
  u_set(stage, "debugMouse", zxv_boolean(0));
  u_set(stage, "debugParent", zxv_boolean(0));
  u_set(stage, "debugTable", u_get(zxv_import("./contracts.c", "Debug"), "none"));
}
#endif
