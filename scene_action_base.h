#ifndef GDX_SCENE_ACTION_BASE_H
#define GDX_SCENE_ACTION_BASE_H

/* The abstract action classes. A program supplies "act", "update",
 * "updateRelative", "handle" or "delegate" on the new object. */
enum { BASE_ACTION, BASE_TEMPORAL, BASE_RELATIVE, BASE_EVENT, BASE_DELEGATE };

enum {
  BA_ACT,
  BA_ACTOR,
  BA_TARGET,
  BA_RESTART,
  BA_RESET,
  BA_TEXT,
  BA_FINISH,
  BA_LISTEN
};

/* An action must not return to its pool while it runs. */
static zx_value action_hold(zx_value self) {
  zx_value pool = u_get(self, "pool");
  if (!u_is_null(pool)) {
    u_set(self, "pool", zxv_null());
  }
  return pool;
}

static void action_let_go(zx_value self, zx_value pool) {
  if (!u_is_null(pool)) {
    u_set(self, "pool", pool);
  }
}

/* What the actions of libGDX do in one step. Most actions replace none of it. */
static void action_start(zx_value self, int kind);
static void action_move(zx_value self, int kind, float percent);
static void action_shift_by(zx_value self, int kind, float change);

static void relative_move(zx_value self, zx_value list, int kind, float percent) {
  float change = percent - (float)u_num(self, "previous");
  if (kind < 0 || hook_replaced(self, list, HOOK_SHIFT)) {
    hook_call(self, list, HOOK_SHIFT, zxv_list(zxv_number(change)));
  } else {
    action_shift_by(self, kind, change);
  }
  u_number(self, "previous", percent);
}

/* One step of an action that lasts for a time. LIST holds its own methods, and KIND is
 * negative for the abstract classes. */
static zx_value action_advance(zx_value self, zx_value list, int kind, float delta) {
  int relative = zxv_length(list) > 2 * HOOK_SHIFT;
  if (zxv_truth(u_get(self, "complete"))) {
    return zxv_boolean(1);
  }
  zx_value pool = action_hold(self);
  if (!zxv_truth(u_get(self, "began"))) {
    if (hook_replaced(self, list, HOOK_BEGIN)) {
      hook_call(self, list, HOOK_BEGIN, zxv_array());
    } else if (relative) {
      u_number(self, "previous", 0);
    } else if (kind >= 0) {
      action_start(self, kind);
    }
    u_set(self, "began", zxv_boolean(1));
  }
  float time = (float)u_num(self, "time") + delta, length = u_num(self, "duration"),
        percent = time >= length ? 1 : time / length;
  zx_value curve = u_get(self, "interpolation");
  u_number(self, "time", time);
  u_set(self, "complete", zxv_boolean(time >= length));
  if (!u_is_null(curve)) {
    percent = zxv_as_number(zxv_method1(curve, "apply", zxv_number(percent)));
  }
  percent = zxv_truth(u_get(self, "reverse")) ? 1 - percent : percent;
  if (hook_replaced(self, list, HOOK_UPDATE)) {
    hook_call(self, list, HOOK_UPDATE, zxv_list(zxv_number(percent)));
  } else if (relative) {
    relative_move(self, list, kind, percent);
  } else if (kind >= 0) {
    action_move(self, kind, percent);
  }
  if (zxv_truth(u_get(self, "complete")) && hook_replaced(self, list, HOOK_END)) {
    hook_call(self, list, HOOK_END, zxv_array());
  }
  action_let_go(self, pool);
  return u_get(self, "complete");
}

/* A relative action gives each step the change since the last one. */
static zx_value relative_begin(zx_value unused, zx_value args) {
  u_number(hook_self(args), "previous", 0);
  return zxv_undefined();
}

static zx_value relative_update(zx_value unused, zx_value args) {
  relative_move(hook_self(args), relative_hooks, -1, u_at_number(args, 1));
  return zxv_undefined();
}

static zx_value base_act(zx_value self, int kind, zx_value args) {
  if (kind == BASE_ACTION) {
    return zxv_boolean(0);
  }
  if (kind == BASE_EVENT) {
    u_set(self, "active", zxv_boolean(1));
    return u_get(self, "result");
  }
  if (kind != BASE_DELEGATE) {
    return action_advance(self, kind == BASE_RELATIVE ? relative_hooks : temporal_hooks,
                          -1, u_at_number(args, 0));
  }
  zx_value pool = action_hold(self),
           done = gdx_invoke(self, "delegate", zxv_list(u_at(args, 0)));
  action_let_go(self, pool);
  return zxv_boolean(zxv_truth(done));
}

static void base_restart(zx_value self, int kind) {
  if (kind == BASE_TEMPORAL || kind == BASE_RELATIVE) {
    u_number(self, "time", 0);
    u_set(self, "began", zxv_boolean(0));
    u_set(self, "complete", zxv_boolean(0));
  } else if (kind == BASE_EVENT) {
    u_set(self, "result", zxv_boolean(0));
    u_set(self, "active", zxv_boolean(0));
  } else if (kind == BASE_DELEGATE && !u_is_null(u_get(self, "child"))) {
    zxv_method0(u_get(self, "child"), "restart");
  }
}

static zx_value base_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), child = u_get(self, "child");
  int op = u_int(binding, 1), kind = u_int(binding, 2);
  if (op == BA_ACT) {
    return base_act(self, kind, args);
  }
  if (op == BA_ACTOR) {
    zx_value actor = scene_actor_ref(first);
    if (!u_is_null(child)) {
      zxv_method1(child, "setActor", actor);
    }
    u_set(self, "actor", actor);
    if (u_is_null(u_get(self, "target"))) {
      gdx_invoke(self, "setTarget", zxv_list(actor));
    }
    if (u_is_null(actor)) {
      action_release(self);
    }
  } else if (op == BA_TARGET) {
    zx_value actor = scene_actor_ref(first), old = u_get(self, "target");
    if (!u_is_null(child)) {
      zxv_method1(child, "setTarget", actor);
    }
    if (kind == BASE_EVENT && !u_is_null(old)) {
      zxv_method1(old, "removeListener", u_get(self, "listener"));
    }
    u_set(self, "target", actor);
    if (kind == BASE_EVENT && !u_is_null(actor)) {
      zxv_method1(actor, "addListener", u_get(self, "listener"));
    }
  } else if (op == BA_RESTART) {
    base_restart(self, kind);
  } else if (op == BA_RESET) {
    u_set(self, "actor", zxv_null());
    u_set(self, "target", zxv_null());
    u_set(self, "pool", zxv_null());
    gdx_invoke(self, "restart", zxv_array());
    u_set(self, "reverse", zxv_boolean(0));
    u_set(self, "interpolation", zxv_null());
    u_set(self, "child", zxv_null());
  } else if (op == BA_TEXT) {
    zx_value text = scene_action_name(self);
    if (u_is_null(child)) {
      return text;
    }
    return zxv_concat(zxv_concat(text, zxv_string("(")),
                      zxv_concat(zxv_method0(child, "toString"), zxv_string(")")));
  } else if (op == BA_FINISH) {
    u_set(self, "time", u_get(self, "duration"));
  } else if (op == BA_LISTEN) {
    zx_value info = gdx_known_class(u_get(self, "eventClass"));
    if (!zxv_truth(u_get(self, "active")) || u_is_undefined(info) ||
        !zxv_truth(zxv_get(first, gdx_info_marker(info)))) {
      return zxv_boolean(0);
    }
    u_set(self, "result",
          zxv_boolean(zxv_truth(gdx_invoke(self, "handle", zxv_list(first)))));
    return u_get(self, "result");
  }
  return zxv_undefined();
}

static zx_value base_action_new(zx_value binding, zx_value args) {
  int kind = zxv_as_number(binding), n = zxv_length(args);
  while (n > 0 && u_is_undefined(u_at(args, n - 1))) {
    n--;
  }
  zx_value self = zxv_record("actor", zxv_null(), "target", zxv_null(), "pool",
                             zxv_null(), "child", zxv_null());

  static const char *const methods[] = {"act",   "setActor", "setTarget", "restart",
                                        "reset", "toString", "finish"};
  int temporal = kind == BASE_TEMPORAL || kind == BASE_RELATIVE;
  for (int i = 0; i < u_count(methods); i++) {
    if (i < BA_FINISH || temporal) {
      u_set(self, methods[i], u_bind(base_method, self, i, kind));
    }
  }
  zx_value shared;
  if (gdx_class(self, "base_action", temporal, &shared)) {
    gdx_share_self(shared, "__sceneAction", scene_identity);
    gdx_identify(shared, GDX_POOLABLE);
    gdx_identify(shared, SCENE_BASE "Action");
    scene_share_read(shared, "actor", "getActor");
    scene_share_read(shared, "target", "getTarget");
    scene_share_property(shared, "pool", "getPool", "setPool", 5);
    if (temporal) {
      scene_share_property(shared, "time", "getTime", "setTime", 0);
      scene_share_property(shared, "duration", "getDuration", "setDuration", 0);
      scene_share_property(shared, "reverse", "isReverse", "setReverse", 4);
      scene_share_property(shared, "interpolation", "getInterpolation",
                           "setInterpolation", 5);
      scene_share_read(shared, "complete", "isComplete");
      gdx_identify(shared, SCENE_ACTIONS "FinishableAction");
      gdx_identify(shared, SCENE_ACTIONS "TemporalAction");
    }
  }
  if (temporal) {
    hook_share(self, kind == BASE_RELATIVE ? relative_hooks : temporal_hooks);
    u_number(self, "duration", n ? (float)u_at_number(args, 0) : 0);
    u_number(self, "time", 0);
    u_number(self, "previous", 0);
    u_set(self, "interpolation", n > 1 ? u_at(args, 1) : zxv_null());
    u_set(self, "reverse", zxv_boolean(0));

    base_restart(self, kind);

    if (kind == BASE_RELATIVE) {
      gdx_identify(self, SCENE_ACTIONS "RelativeTemporalAction");
    }
  } else if (kind == BASE_EVENT) {
    zx_value listener =
        zxv_record("handle", u_bind(base_method, self, BA_LISTEN, kind));
    u_set(listener, "__sceneListener", zxv_bind(scene_identity, listener));
    u_set(self, "listener", listener);
    u_set(self, "eventClass", u_at(args, 0));
    scene_property(self, "active", "isActive", "setActive", 4);
    base_restart(self, kind);
    gdx_identify(self, SCENE_ACTIONS "EventAction");
  } else if (kind == BASE_DELEGATE) {
    scene_property(self, "child", "getAction", "setAction", 5);
    gdx_identify(self, SCENE_ACTIONS "DelegateAction");
  }
  return self;
}

static zx_value base_action_class(const char *name, int kind, const char *parent) {
  return gdx_register(zxv_bind(base_action_new, zxv_number(kind)), name, 0, parent);
}
#endif
