#ifndef GDX_SCENE_COMPOSITION_H
#define GDX_SCENE_COMPOSITION_H

/* Parallel children receive the same delta. A sequence advances at most one
 * action per call, even when the current child finishes immediately. */
static zx_value composition_steps(zx_value self, int kind, float delta) {
  zx_value list = u_get(self, "steps");
  int count = u_num(list, "size");
  if (kind == ACT_SEQUENCE) {
    int index = u_num(self, "index");
    if (index >= count) {
      return zxv_boolean(1);
    }
    zx_value current = zxv_method1(list, "get", zxv_number(index));
    if (!zxv_truth(zxv_method1(current, "act", zxv_number(delta)))) {
      return zxv_boolean(0);
    }
    if (u_is_null(u_get(self, "actor"))) {
      return zxv_boolean(1);
    }
    u_number(self, "index", index + 1);
    return zxv_boolean(index + 1 >= u_num(list, "size"));
  }
  if (zxv_truth(u_get(self, "complete"))) {
    return zxv_boolean(1);
  }
  u_set(self, "complete", zxv_boolean(1));
  for (int i = 0; i < count && !u_is_null(u_get(self, "actor")); i++) {
    zx_value current = zxv_method1(list, "get", zxv_number(i));
    if (!u_is_null(zxv_method0(current, "getActor")) &&
        !zxv_truth(zxv_method1(current, "act", zxv_number(delta)))) {
      u_set(self, "complete", zxv_boolean(0));
    }
    if (u_is_null(u_get(self, "actor"))) {
      return zxv_boolean(1);
    }
  }
  return u_get(self, "complete");
}

static zx_value composition_tick(zx_value self, zx_value args) {
  int kind = u_num(self, "kind");
  if (kind == ACT_ADD || kind == ACT_REMOVE_ACTION) {
    zx_value child = u_get(self, "child"), target = u_get(self, "target");
    if (kind == ACT_ADD) {
      zxv_method1(target, "addAction", child);
    } else {
      zxv_method1(target, "removeAction", child);
    }
    return zxv_boolean(1);
  }
  zx_value pool = action_hold(self),
           done = kind >= ACT_DELAY
                      ? hook_call(self, delegate_hooks, 0, zxv_list(u_at(args, 0)))
                      : composition_steps(self, kind, u_at_number(args, 0));
  action_let_go(self, pool);
  return done;
}

/* What an action around another one does with its time. */
static zx_value composition_delegate(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), child = u_get(self, "child");
  int kind = u_num(self, "kind");
  float delta = u_at_number(args, 1);
  if (kind == ACT_REPEAT) {
    int executed = u_num(self, "index"), count = u_num(self, "repeatCount");
    if (executed == count) {
      return zxv_boolean(1);
    }
    if (u_is_null(child)) {
      contract_error("NullPointerException");
    }
    if (!zxv_truth(zxv_method1(child, "act", zxv_number(delta)))) {
      return zxv_boolean(0);
    }
    if (zxv_truth(u_get(self, "finished"))) {
      return zxv_boolean(1);
    }
    if (count > 0) {
      u_number(self, "index", ++executed);
    }
    if (executed == count) {
      return zxv_boolean(1);
    }
    zxv_method0(child, "restart");
    return zxv_boolean(0);
  }
  if (kind == ACT_DELAY) {
    float time = u_num(self, "time"), duration = u_num(self, "duration");
    if (time < duration) {
      time += delta;
      u_number(self, "time", time);
      if (time < duration) {
        return zxv_boolean(0);
      }
      delta = time - duration;
    }
  } else if (kind == ACT_TIME_SCALE) {
    delta *= (float)u_num(self, "factor");
  } else if (kind == ACT_AFTER) {
    zx_value waiting = u_get(self, "waiting"),
             current = zxv_method0(u_get(self, "target"), "getActions");
    if (u_num(current, "size") == 1) {
      zxv_method0(waiting, "clear");
    }
    for (int i = (int)u_num(waiting, "size") - 1; i >= 0; i--) {
      zx_value item = zxv_method1(waiting, "get", zxv_number(i));
      if (u_value_number(zxv_method2(current, "indexOf", item, zxv_boolean(1))) < 0) {
        zxv_method1(waiting, "removeIndex", zxv_number(i));
      }
    }
    if (u_num(waiting, "size") > 0) {
      return zxv_boolean(0);
    }
    if (u_is_null(child)) {
      contract_error("NullPointerException");
    }
  }
  return u_is_null(child) ? zxv_boolean(1)
                          : zxv_method1(child, "act", zxv_number(delta));
}

static void composition_target(zx_value self, zx_value target) {
  int kind = u_num(self, "kind");
  if (kind == ACT_AFTER && !u_is_null(target)) {
    zxv_method1(u_get(self, "waiting"), "addAll", zxv_method0(target, "getActions"));
  }
  zx_value child = u_get(self, "child");
  if (kind >= ACT_DELAY && !u_is_null(child)) {
    zxv_method1(child, "setTarget", target);
  }
  u_set(self, "target", target);
}

enum {
  COMP_ACTOR,
  COMP_TARGET,
  COMP_RESTART,
  COMP_RESET,
  COMP_TEXT,
  COMP_APPEND,
  COMP_CHILD,
  COMP_FINISH
};

static zx_value composition_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), value = u_at(args, 0), child = u_get(self, "child");
  int op = u_int(binding, 1), kind = u_num(self, "kind");
  int many = kind == ACT_PARALLEL || kind == ACT_SEQUENCE;
  zx_value list = u_get(self, "steps"), actor = u_get(self, "actor");
  int count = many ? u_num(list, "size") : 0;
  if (op == COMP_FINISH) {
    u_set(self, "finished", zxv_boolean(1));
  } else if (op == COMP_TARGET) {
    composition_target(self, scene_actor_ref(value));
  } else if (op == COMP_ACTOR) {
    actor = scene_actor_ref(value);
    for (int i = 0; i < count; i++) {
      zxv_method1(zxv_method1(list, "get", zxv_number(i)), "setActor", actor);
    }
    if (kind >= ACT_DELAY && !u_is_null(child)) {
      zxv_method1(child, "setActor", actor);
    }
    u_set(self, "actor", actor);
    if (u_is_null(u_get(self, "target"))) {
      composition_target(self, actor);
    }
    if (u_is_null(actor)) {
      action_release(self);
    }
  } else if (op == COMP_RESTART || op == COMP_RESET) {
    if (kind == ACT_REPEAT) {
      u_set(self, "finished", zxv_boolean(0));
    }
    u_number(self, "time", 0);
    u_number(self, "index", 0);
    u_set(self, "complete", zxv_boolean(0));
    for (int i = 0; i < count; i++) {
      zxv_method0(zxv_method1(list, "get", zxv_number(i)), "restart");
    }
    if (kind != ACT_REMOVE_ACTION && !u_is_null(child)) {
      zxv_method0(child, "restart");
    }
    if (kind == ACT_AFTER) {
      zxv_method0(u_get(self, "waiting"), "clear");
    }
    if (op == COMP_RESET) {
      u_set(self, "pool", zxv_null());
      u_set(self, "actor", zxv_null());
      u_set(self, "target", zxv_null());
      u_set(self, "child", zxv_null());
      if (many) {
        zxv_method0(list, "clear");
      }
    }
  } else if (op == COMP_TEXT) {
    zx_value text = scene_action_name(self);
    if (!many && (kind < ACT_DELAY || u_is_null(child))) {
      return text;
    }
    text = zxv_concat(text, zxv_string("("));
    if (!many) {
      text = zxv_concat(text, zxv_method0(child, "toString"));
    }
    for (int i = 0; i < count; i++) {
      if (i) {
        text = zxv_concat(text, zxv_string(", "));
      }
      text = zxv_concat(
          text, zxv_method0(zxv_method1(list, "get", zxv_number(i)), "toString"));
    }
    return zxv_concat(text, zxv_string(")"));
  } else {
    zx_value action =
        u_is_null(value) ? zxv_null() : zxv_method0(value, "__sceneAction");
    if (op == COMP_CHILD) {
      u_set(self, "child", action);
    } else {
      zxv_method1(list, "add", action);
      if (!u_is_null(actor)) {
        zxv_method1(action, "setActor", actor);
      }
    }
  }
  return zxv_undefined();
}

static void composition_init(zx_value self, int kind, zx_value args) {
  int many = kind == ACT_PARALLEL || kind == ACT_SEQUENCE;
  u_set(self, "child", zxv_null());
  u_number(self, "index", 0);
  zx_value methods;
  if (gdx_class(self, "composition_init", 0, &methods)) {
    static const char *const names[] = {"setActor", "setTarget", "restart", "reset",
                                        "toString"};
    gdx_share_self(methods, "act", composition_tick);
    for (int i = 0; i < 5; i++) {
      gdx_share(methods, names[i], composition_method, i, 0);
    }
  }

  if (many) {
    u_set(self, "steps",
          zxv_call1(zxv_import("./collections.c", "Array"), zxv_number(4)));
    scene_read(self, "steps", "getActions");
    u_set(self, "addAction", u_bind(composition_method, self, COMP_APPEND, 0));
    for (int i = 0; i < zxv_length(args); i++) {
      zxv_method1(self, "addAction", u_at(args, i));
    }
  } else {
    scene_read(self, "child", "getAction");
    u_set(self, "setAction", u_bind(composition_method, self, COMP_CHILD, 0));
    if (kind >= ACT_DELAY) {
      hook_share(self, delegate_hooks);
    }
    if (kind == ACT_REPEAT) {
      u_number(self, "repeatCount", 0);
      u_set(self, "finished", zxv_boolean(0));
      scene_property(self, "repeatCount", "getCount", "setCount", 1);
      u_set(self, "finish", u_bind(composition_method, self, COMP_FINISH, 0));
    } else if (kind == ACT_DELAY) {
      u_number(self, "duration", (float)u_at_number(args, 0));
      scene_property(self, "duration", "getDuration", "setDuration", 0);
      scene_property(self, "time", "getTime", "setTime", 0);
    } else if (kind == ACT_TIME_SCALE) {
      u_number(self, "factor", 0);
      scene_property(self, "factor", "getScale", "setScale", 0);
    } else if (kind == ACT_AFTER) {
      u_set(self, "waiting",
            zxv_call2(zxv_import("./collections.c", "Array"), zxv_boolean(0),
                      zxv_number(4)));
    }
  }
}
#endif
