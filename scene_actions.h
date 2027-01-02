#ifndef GDX_SCENE_ACTIONS_H
#define GDX_SCENE_ACTIONS_H

#include "angles.h"

/* Each temporal action samples its starting state only on the first tick.
 * Relative actions keep the previous interpolated percentage across ticks. */
enum {
  ACT_FLOAT,
  ACT_INT,
  ACT_MOVE,
  ACT_SIZE,
  ACT_SCALE,
  ACT_ROTATE,
  ACT_ALPHA,
  ACT_COLOR,
  ACT_MOVE_BY,
  ACT_SIZE_BY,
  ACT_SCALE_BY,
  ACT_ROTATE_BY,
  ACT_VISIBLE,
  ACT_TOUCH,
  ACT_REMOVE,
  ACT_ADD_LISTENER,
  ACT_REMOVE_LISTENER,
  ACT_LAYOUT,
  ACT_RUN,
  ACT_PARALLEL,
  ACT_SEQUENCE,
  ACT_ADD,
  ACT_REMOVE_ACTION,
  ACT_DELAY,
  ACT_TIME_SCALE,
  ACT_AFTER,
  ACT_REPEAT,
  ACT_COUNTDOWN
};

#define SCENE_ACTIONS SCENE_BASE "actions."

static const char *action_class(int kind) {
  static const char *const names[] = {
      SCENE_ACTIONS "FloatAction",          SCENE_ACTIONS "IntAction",
      SCENE_ACTIONS "MoveToAction",         SCENE_ACTIONS "SizeToAction",
      SCENE_ACTIONS "ScaleToAction",        SCENE_ACTIONS "RotateToAction",
      SCENE_ACTIONS "AlphaAction",          SCENE_ACTIONS "ColorAction",
      SCENE_ACTIONS "MoveByAction",         SCENE_ACTIONS "SizeByAction",
      SCENE_ACTIONS "ScaleByAction",        SCENE_ACTIONS "RotateByAction",
      SCENE_ACTIONS "VisibleAction",        SCENE_ACTIONS "TouchableAction",
      SCENE_ACTIONS "RemoveActorAction",    SCENE_ACTIONS "AddListenerAction",
      SCENE_ACTIONS "RemoveListenerAction", SCENE_ACTIONS "LayoutAction",
      SCENE_ACTIONS "RunnableAction",       SCENE_ACTIONS "ParallelAction",
      SCENE_ACTIONS "SequenceAction",       SCENE_ACTIONS "AddAction",
      SCENE_ACTIONS "RemoveAction",         SCENE_ACTIONS "DelayAction",
      SCENE_ACTIONS "TimeScaleAction",      SCENE_ACTIONS "AfterAction",
      SCENE_ACTIONS "RepeatAction",         SCENE_ACTIONS "CountdownEventAction",
  };
  return names[kind];
}

static const char *action_parent(int kind) {
  if (kind < ACT_MOVE_BY) {
    return SCENE_ACTIONS "TemporalAction";
  }
  if (kind < ACT_VISIBLE) {
    return SCENE_ACTIONS "RelativeTemporalAction";
  }
  if (kind == ACT_SEQUENCE) {
    return SCENE_ACTIONS "ParallelAction";
  }
  if (kind == ACT_COUNTDOWN) {
    return SCENE_ACTIONS "EventAction";
  }
  if (kind >= ACT_DELAY) {
    return SCENE_ACTIONS "DelegateAction";
  }
  return SCENE_BASE "Action";
}

static void action_release(zx_value self) {
  zx_value pool = u_get(self, "pool");
  if (u_is_null(pool)) {
    return;
  }
  zxv_method1(pool, "free", self);
  u_set(self, "pool", zxv_null());
}

#include "scene_action_base.h"
#include "scene_composition.h"
#include "scene_countdown.h"

static float scene_mix(float start, float end, float percent) {
  if (percent == 0) {
    return start;
  }
  if (percent == 1) {
    return end;
  }
  return start + (end - start) * percent;
}

static void action_start(zx_value self, int kind) {
  zx_value target = u_get(self, "target");
  if (kind == ACT_FLOAT || kind == ACT_INT) {
    u_set(self, "value", u_get(self, "start"));
  } else if (kind == ACT_ALPHA || kind == ACT_COLOR) {
    zx_value color = u_get(self, "color");
    if (u_is_null(color)) {
      color = zxv_method0(target, "getColor");
      u_set(self, "color", color);
    }
    if (kind == ACT_ALPHA) {
      u_set(self, "start", u_get(color, "a"));
    } else {
      u_set(self, "from", zxv_call1(zxv_import("./color.c", "Color"), color));
    }
  } else if (kind == ACT_ROTATE) {
    u_set(self, "start", zxv_method0(target, "getRotation"));
  } else if (kind == ACT_MOVE) {
    zx_value align = u_get(self, "alignment");
    u_set(self, "startX", zxv_method1(target, "getX", align));
    u_set(self, "startY", zxv_method1(target, "getY", align));
  } else {
    u_set(self, "startX",
          kind == ACT_SIZE ? zxv_method0(target, "getWidth")
                           : zxv_method0(target, "getScaleX"));
    u_set(self, "startY",
          kind == ACT_SIZE ? zxv_method0(target, "getHeight")
                           : zxv_method0(target, "getScaleY"));
  }
}

/* A relative action moves the actor by a share of its amounts. */
static void action_shift_by(zx_value self, int kind, float delta) {
  zx_value target = u_get(self, "target");
  zx_value x = zxv_number((float)u_num(self, "x") * delta),
           y = zxv_number((float)u_num(self, "y") * delta);
  if (kind == ACT_ROTATE_BY) {
    zxv_method1(target, "rotateBy", x);
  } else if (kind == ACT_MOVE_BY) {
    zxv_method2(target, "moveBy", x, y);
  } else if (kind == ACT_SCALE_BY) {
    zxv_method2(target, "scaleBy", x, y);
  } else {
    zxv_method2(target, "sizeBy", x, y);
  }
}

static void action_move(zx_value self, int kind, float percent) {
  zx_value target = u_get(self, "target");
  if (kind == ACT_INT) {
    double start = u_num(self, "start"), end = u_num(self, "goal");
    int32_t delta = gdx_i32(end - start);
    u_number(self, "value",
             percent == 0   ? start
             : percent == 1 ? end
                            : gdx_to_int((float)start + (float)delta * percent));
  } else if (kind == ACT_FLOAT || kind == ACT_ALPHA || kind == ACT_ROTATE) {
    float start = u_num(self, "start"), end = u_num(self, "goal");
    float result = scene_mix(start, end, percent);
    if (kind == ACT_FLOAT) {
      u_number(self, "value", result);
    } else if (kind == ACT_ALPHA) {
      u_number(u_get(self, "color"), "a", result);
    } else {
      if (percent != 0 && percent != 1 && zxv_truth(u_get(self, "shortest"))) {
        zx_value math = zxv_import("./math.c", "MathUtils");
        result = zxv_as_number(zxv_method3(math, "lerpAngleDeg", zxv_number(start),
                                           zxv_number(end), zxv_number(percent)));
      }
      zxv_method1(target, "setRotation", zxv_number(result));
    }
  } else if (kind == ACT_COLOR) {
    zx_value color = u_get(self, "color"), from = u_get(self, "from"),
             end = u_get(self, "endColor");
    if (percent == 1) {
      zxv_method1(color, "set", end);
    } else {
      static const char *const keys[] = {"r", "g", "b", "a"};
      zx_value channels = zxv_array();
      for (int i = 0; i < 4; i++) {
        u_push(channels, zxv_number(scene_mix(u_num(from, keys[i]), u_num(end, keys[i]),
                                              percent)));
      }
      gdx_invoke(color, "set", channels);
    }
  } else {
    zx_value x =
        zxv_number(scene_mix(u_num(self, "startX"), u_num(self, "x"), percent));
    zx_value y =
        zxv_number(scene_mix(u_num(self, "startY"), u_num(self, "y"), percent));
    if (kind == ACT_MOVE) {
      zxv_method3(target, "setPosition", x, y, u_get(self, "alignment"));
    } else if (kind == ACT_SCALE) {
      zxv_method2(target, "setScale", x, y);
    } else {
      zxv_method2(target, "setSize", x, y);
    }
  }
}

static zx_value action_begin(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  action_start(self, u_num(self, "kind"));
  return zxv_undefined();
}

static zx_value action_update(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  action_move(self, u_num(self, "kind"), u_at_number(args, 1));
  return zxv_undefined();
}

static zx_value action_shift(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  action_shift_by(self, u_num(self, "kind"), u_at_number(args, 1));
  return zxv_undefined();
}

static zx_value action_run(zx_value self, zx_value args) {
  zx_value task = u_get(self, "runnable"), pool = u_get(self, "pool");
  if (u_is_null(task)) {
    contract_error("NullPointerException");
  }
  u_set(self, "pool", zxv_null());
  if (u_is_function(task)) {
    zxv_call0(task);
  } else {
    zxv_method0(task, "run");
  }
  u_set(self, "pool", pool);
  return zxv_undefined();
}

static zx_value action_tick(zx_value self, zx_value args) {
  int kind = u_num(self, "kind");
  if (kind < ACT_VISIBLE) {
    return action_advance(self, kind < ACT_MOVE_BY ? timed_hooks : shifted_hooks, kind,
                          u_at_number(args, 0));
  }
  zx_value target = u_get(self, "target");
  if (kind == ACT_RUN) {
    if (!zxv_truth(u_get(self, "ran"))) {
      u_set(self, "ran", zxv_boolean(1));
      zxv_method0(self, "run");
    }
    return zxv_boolean(1);
  }
  if (kind == ACT_COUNTDOWN) {
    u_set(self, "active", zxv_boolean(1));
    return u_get(self, "result");
  }
  if (kind == ACT_ADD_LISTENER || kind == ACT_REMOVE_LISTENER || kind == ACT_LAYOUT) {
    if (u_is_null(target)) {
      contract_error("NullPointerException");
    }
    if (kind == ACT_LAYOUT) {
      zxv_method1(target, "setLayoutEnabled", u_get(self, "layoutEnabled"));
    } else {
      int capture = zxv_truth(u_get(self, "capture"));
      const char *method = kind == ACT_ADD_LISTENER
                               ? (capture ? "addCaptureListener" : "addListener")
                               : (capture ? "removeCaptureListener" : "removeListener");
      gdx_invoke(target, method, zxv_list(u_get(self, "listener")));
    }
    return zxv_boolean(1);
  }
  if (kind == ACT_VISIBLE) {
    zxv_method1(target, "setVisible", u_get(self, "visible"));
  } else if (kind == ACT_TOUCH) {
    zxv_method1(target, "setTouchable", u_get(self, "touchable"));
  } else if (kind == ACT_REMOVE) {
    if (!zxv_truth(u_get(self, "removed"))) {
      u_set(self, "removed", zxv_boolean(1));
      zxv_method0(target, "remove");
    }
  }
  return zxv_boolean(1);
}

enum {
  ACTION_ACTOR,
  ACTION_RESTART,
  ACTION_RESET,
  ACTION_FINISH,
  ACTION_TEXT,
  ACTION_PAIR,
  ACTION_START,
  ACTION_COLOR
};

static zx_value action_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), kind = u_num(self, "kind");
  if (op == ACTION_ACTOR) {
    zx_value actor = scene_actor_ref(first);
    u_set(self, "actor", actor);
    if (u_is_null(u_get(self, "target"))) {
      zxv_method1(self, "setTarget", actor);
    }
    if (u_is_null(actor)) {
      action_release(self);
    }
  } else if (op == ACTION_RESET || op == ACTION_RESTART) {
    if (kind == ACT_RUN) {
      u_set(self, "ran", zxv_boolean(0));
      if (op == ACTION_RESET) {
        u_set(self, "runnable", zxv_null());
      }
    }
    if (kind == ACT_COUNTDOWN) {
      u_set(self, "active", zxv_boolean(0));
      u_set(self, "result", zxv_boolean(0));
    }
    if (op == ACTION_RESET) {
      if (kind == ACT_ADD_LISTENER || kind == ACT_REMOVE_LISTENER) {
        u_set(self, "listener", zxv_null());
      }
      u_set(self, "pool", zxv_null());
      u_set(self, "actor", zxv_null());
      u_set(self, "target", zxv_null());
      u_set(self, "reverse", zxv_boolean(0));
      u_set(self, "interpolation", zxv_null());
      if (kind == ACT_MOVE) {
        u_number(self, "alignment", 12);
      }
      if (kind == ACT_COLOR || kind == ACT_ALPHA) {
        u_set(self, "color", zxv_null());
      }
    }
    u_number(self, "time", 0);
    u_set(self, "began", zxv_boolean(0));
    u_set(self, "complete", zxv_boolean(0));
    u_set(self, "removed", zxv_boolean(0));
  } else if (op == ACTION_FINISH) {
    u_set(self, "time", u_get(self, "duration"));
  } else if (op == ACTION_TEXT) {
    return scene_action_name(self);
  } else if (op == ACTION_COLOR) {
    zxv_method1(u_get(self, "endColor"), "set", first);
  } else {
    float x = u_at_number(args, 0),
          y = zxv_length(args) == 1 ? x : u_at_number(args, 1);
    if (op == ACTION_START) {
      u_number(self, "startX", x);
      u_number(self, "startY", y);
    } else {
      u_number(self, "x", x);
      u_number(self, "y", y);
      if (zxv_length(args) == 3) {
        u_number(self, "alignment", u_int(args, 2));
      }
    }
  }
  return zxv_undefined();
}

static zx_value action_layout_target(zx_value self, zx_value args) {
  zx_value target = scene_actor_ref(u_at(args, 0));
  if (!u_is_null(target) &&
      !zxv_truth(
          u_get(target, "[[java:com.badlogic.gdx.scenes.scene2d.utils.Layout]]"))) {
    zx_value message = zxv_concat(zxv_string("Actor must implement layout: "),
                                  zxv_method0(target, "toString"));
    zxv_throw(
        zxv_record("name", zxv_string("GdxRuntimeException"), "message", message));
  }
  u_set(self, "target", target);
  return zxv_undefined();
}

/* The properties that only one kind of action has. */
static const struct {
  int kind;
  const char *key, *getter, *setter;
  int type;
} action_properties[] = {
    {ACT_RUN, "runnable", "getRunnable", "setRunnable", 5},
    {ACT_ADD_LISTENER, "capture", "getCapture", "setCapture", 4},
    {ACT_ADD_LISTENER, "listener", "getListener", "setListener", 5},
    {ACT_REMOVE_LISTENER, "capture", "getCapture", "setCapture", 4},
    {ACT_REMOVE_LISTENER, "listener", "getListener", "setListener", 5},
    {ACT_LAYOUT, "layoutEnabled", "isEnabled", "setLayoutEnabled", 4},
    {ACT_VISIBLE, "visible", "isVisible", "setVisible", 4},
    {ACT_TOUCH, "touchable", "getTouchable", "setTouchable", 5},
    {ACT_FLOAT, "start", "getStart", "setStart", ACT_FLOAT},
    {ACT_FLOAT, "goal", "getEnd", "setEnd", ACT_FLOAT},
    {ACT_FLOAT, "value", "getValue", "setValue", ACT_FLOAT},
    {ACT_INT, "start", "getStart", "setStart", ACT_INT},
    {ACT_INT, "goal", "getEnd", "setEnd", ACT_INT},
    {ACT_INT, "value", "getValue", "setValue", ACT_INT},
    {ACT_ROTATE, "shortest", "isUseShortestDirection", "setUseShortestDirection", 4},
    {ACT_ROTATE, "goal", "getRotation", "setRotation", 0},
    {ACT_ROTATE_BY, "x", "getAmount", "setAmount", 0},
    {ACT_COLOR, "color", "getColor", "setColor", 5},
    {ACT_ALPHA, "color", "getColor", "setColor", 5},
    {ACT_ALPHA, "goal", "getAlpha", "setAlpha", 0},
    {ACT_MOVE, "alignment", "getAlignment", "setAlignment", 1},
};

/* The two numbers that an action moves, sizes or scales by, or goes to. */
static void action_share_pair(zx_value methods, int kind) {
  static const char *const x[] = {"getX", "setX", "getY", "setY", "setScale"};
  static const char *const size[] = {"getWidth", "setWidth", "getHeight", "setHeight",
                                     "setSize"};
  static const char *const wide[] = {"getAmountWidth", "setAmountWidth",
                                     "getAmountHeight", "setAmountHeight", "setAmount"};
  static const char *const by[] = {"getAmountX", "setAmountX", "getAmountY",
                                   "setAmountY", "setAmount"};
  const char *const *names = kind == ACT_SIZE      ? size
                             : kind == ACT_SIZE_BY ? wide
                             : kind >= ACT_MOVE_BY ? by
                                                   : x;
  scene_share_property(methods, "x", names[0], names[1], 0);
  scene_share_property(methods, "y", names[2], names[3], 0);
  gdx_share(methods, kind == ACT_MOVE ? "setPosition" : names[4], action_method,
            ACTION_PAIR, 0);
}

static void action_share(zx_value methods, int kind) {
  static const char *const ops[] = {"setActor", "restart", "reset", "finish",
                                    "toString"};
  int timed = kind < ACT_VISIBLE;
  gdx_identify(methods, GDX_POOLABLE);
  gdx_identify(methods, SCENE_BASE "Action");
  if (timed || kind == ACT_DELAY || kind == ACT_REPEAT) {
    gdx_implement(methods, SCENE_ACTIONS "FinishableAction");
  }
  if (timed) {
    gdx_identify(methods, SCENE_ACTIONS "TemporalAction");
  }
  gdx_identify(methods, action_parent(kind));
  gdx_identify(methods, action_class(kind));
  gdx_share_self(methods, "__sceneAction", scene_identity);
  gdx_share_self(methods, "act", action_tick);
  for (int i = 0; i < u_count(ops); i++) {
    if (i != ACTION_FINISH || timed || kind == ACT_DELAY) {
      gdx_share(methods, ops[i], action_method, i, 0);
    }
  }
  scene_share_property(methods, "pool", "getPool", "setPool", 5);
  scene_share_read(methods, "actor", "getActor");
  scene_share_property(methods, "target", "getTarget", "setTarget", 7);
  if (timed) {
    hook_share(methods, kind < ACT_MOVE_BY ? timed_hooks : shifted_hooks);
    scene_share_property(methods, "time", "getTime", "setTime", 0);
    scene_share_property(methods, "duration", "getDuration", "setDuration", 0);
    scene_share_property(methods, "reverse", "isReverse", "setReverse", 4);
    scene_share_property(methods, "interpolation", "getInterpolation",
                         "setInterpolation", 5);
    scene_share_read(methods, "complete", "isComplete");
  }
  for (int i = 0; i < u_count(action_properties); i++) {
    if (action_properties[i].kind == kind) {
      scene_share_property(methods, action_properties[i].key,
                           action_properties[i].getter, action_properties[i].setter,
                           action_properties[i].type);
    }
  }
  if (kind == ACT_RUN) {
    gdx_share_self(methods, "run", action_run);
  } else if (kind == ACT_LAYOUT) {
    gdx_share_self(methods, "setTarget", action_layout_target);
  } else if (kind == ACT_COLOR) {
    scene_share_read(methods, "endColor", "getEndColor");
    gdx_share(methods, "setEndColor", action_method, ACTION_COLOR, 0);
  } else if (timed && kind != ACT_FLOAT && kind != ACT_INT && kind != ACT_ROTATE &&
             kind != ACT_ROTATE_BY && kind != ACT_ALPHA) {
    action_share_pair(methods, kind);
  }
  if (kind == ACT_MOVE) {
    scene_share_read(methods, "startX", "getStartX");
    scene_share_read(methods, "startY", "getStartY");
    gdx_share(methods, "setStartPosition", action_method, ACTION_START, 0);
  }
}

static zx_value scene_action_new(zx_value binding, zx_value args) {
  int kind = u_int(binding, 1), n = zxv_length(args);
  zx_value none = zxv_null(), no = zxv_boolean(0),
           self = zxv_record("actor", none, "target", none, "kind", zxv_number(kind));
  zx_value methods;
  if (gdx_class(self, "scene_action", kind, &methods)) {
    action_share(methods, kind);
  }

  zxv_method0(self, "reset");
  if (kind == ACT_COUNTDOWN) {
    countdown_init(self, args);
  } else if (kind >= ACT_PARALLEL) {
    composition_init(self, kind, args);
  } else if (kind == ACT_ADD_LISTENER || kind == ACT_REMOVE_LISTENER) {
    u_set(self, "capture", no);
  } else if (kind == ACT_LAYOUT) {
    u_set(self, "layoutEnabled", no);
  } else if (kind == ACT_VISIBLE) {
    u_set(self, "visible", no);
  } else if (kind == ACT_TOUCH) {
    u_set(self, "touchable", none);
  }
  if (kind >= ACT_VISIBLE) {
    return self;
  }

  u_number(self, "duration", n >= 3 ? (float)u_at_number(args, 2) : 0);
  if (n == 4) {
    u_set(self, "interpolation", u_at(args, 3));
  }
  u_number(self, "start", 0);
  u_number(self, "goal", 0);
  u_number(self, "x", 0);
  u_number(self, "y", 0);
  if (kind == ACT_FLOAT || kind == ACT_INT) {
    u_number(self, "value", 0);
    u_set(self, "start", n ? gdx_field_number(u_at(args, 0), kind) : zxv_number(0));
    u_set(self, "goal", n ? gdx_field_number(u_at(args, 1), kind) : zxv_number(1));
  } else if (kind == ACT_ROTATE) {
    u_set(self, "shortest", zxv_boolean(zxv_truth(u_at(args, 0))));
  } else if (kind == ACT_COLOR) {
    u_set(self, "endColor", zxv_call0(zxv_import("./color.c", "Color")));
  } else if (kind == ACT_MOVE) {
    u_number(self, "startX", 0);
    u_number(self, "startY", 0);
  }
  return self;
}

static zx_value action_constructor(const char *name, int kind) {
  return gdx_register(u_bind(scene_action_new, zxv_null(), kind, 0), action_class(kind),
                      GDX_DEFAULT_CTOR, action_parent(kind));
}

#endif
