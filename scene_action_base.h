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
  BA_BEGIN,
  BA_END,
  BA_UPDATE,
  BA_LISTEN
};

static zx_value base_none(void) {
  return zxv_array();
}

static int base_temporal(zx_value self, float delta) {
  if (zxv_truth(u_get(self, "complete"))) {
    return 1;
  }
  if (!zxv_truth(u_get(self, "began"))) {
    gdx_invoke(self, "begin", base_none());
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
  gdx_invoke(
      self, "update",
      zxv_list(zxv_number(zxv_truth(u_get(self, "reverse")) ? 1 - percent : percent)));
  if (zxv_truth(u_get(self, "complete"))) {
    gdx_invoke(self, "end", base_none());
  }
  return zxv_truth(u_get(self, "complete"));
}

/* An action must not return to its pool while it runs. */
static zx_value base_act(zx_value self, int kind, zx_value args) {
  if (kind == BASE_ACTION) {
    return zxv_boolean(0);
  }
  if (kind == BASE_EVENT) {
    u_set(self, "active", zxv_boolean(1));
    return u_get(self, "result");
  }
  zx_value pool = u_get(self, "pool");
  u_set(self, "pool", zxv_null());
  int done = kind == BASE_DELEGATE
                 ? zxv_truth(gdx_invoke(self, "delegate", zxv_list(u_at(args, 0))))
                 : base_temporal(self, u_at_number(args, 0));
  u_set(self, "pool", pool);
  return zxv_boolean(done);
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
    gdx_invoke(self, "restart", base_none());
    u_set(self, "reverse", zxv_boolean(0));
    u_set(self, "interpolation", zxv_null());
    u_set(self, "child", zxv_null());
  } else if (op == BA_TEXT) {
    zx_value text = u_get(self, "actionName");
    if (u_is_null(child)) {
      return text;
    }
    return zxv_concat(zxv_concat(text, zxv_string("(")),
                      zxv_concat(zxv_method0(child, "toString"), zxv_string(")")));
  } else if (op == BA_FINISH) {
    u_set(self, "time", u_get(self, "duration"));
  } else if (op == BA_BEGIN) {
    u_number(self, "previous", 0);
  } else if (op == BA_UPDATE && kind == BASE_RELATIVE) {
    float percent = u_at_number(args, 0);
    gdx_invoke(self, "updateRelative",
               zxv_list(zxv_number(percent - (float)u_num(self, "previous"))));
    u_number(self, "previous", percent);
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
  const char *names[] = {"", "Temporal", "RelativeTemporal", "Event", "Delegate"};
  u_set(self, "actionName", zxv_string(names[kind]));
  u_set(self, "__sceneAction", zxv_bind(scene_identity, self));
  gdx_identify(self, GDX_POOLABLE);
  gdx_identify(self, SCENE_BASE "Action");
  scene_read(self, "actor", "getActor");
  scene_read(self, "target", "getTarget");
  scene_property(self, "pool", "getPool", "setPool", 5);
  const char *methods[] = {"act",      "setActor", "setTarget", "restart", "reset",
                           "toString", "finish",   "begin",     "end",     "update"};
  int temporal = kind == BASE_TEMPORAL || kind == BASE_RELATIVE;
  for (int i = 0; i < u_count(methods); i++) {
    if (i < BA_FINISH || temporal) {
      u_set(self, methods[i], u_bind(base_method, self, i, kind));
    }
  }
  if (temporal) {
    u_number(self, "duration", n ? (float)u_at_number(args, 0) : 0);
    u_number(self, "time", 0);
    u_number(self, "previous", 0);
    u_set(self, "interpolation", n > 1 ? u_at(args, 1) : zxv_null());
    u_set(self, "reverse", zxv_boolean(0));
    scene_property(self, "time", "getTime", "setTime", 0);
    scene_property(self, "duration", "getDuration", "setDuration", 0);
    scene_property(self, "reverse", "isReverse", "setReverse", 4);
    scene_property(self, "interpolation", "getInterpolation", "setInterpolation", 5);
    scene_read(self, "complete", "isComplete");
    base_restart(self, kind);
    gdx_identify(self, SCENE_ACTIONS "FinishableAction");
    gdx_identify(self, SCENE_ACTIONS "TemporalAction");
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
