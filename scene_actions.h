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
  const char *names[] = {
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

static void action_begin(zx_value self, int kind, zx_value target) {
  if (kind == ACT_FLOAT || kind == ACT_INT) {
    u_set(self, "value", u_get(self, "start"));
  } else if (kind >= ACT_MOVE_BY) {
    u_number(self, "previous", 0);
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

static void action_update(zx_value self, int kind, zx_value target, float percent) {
  if (kind == ACT_INT) {
    double start = u_num(self, "start"), end = u_num(self, "end");
    int32_t delta = gdx_i32(end - start);
    u_number(self, "value",
             percent == 0   ? start
             : percent == 1 ? end
                            : gdx_to_int((float)start + (float)delta * percent));
  } else if (kind == ACT_FLOAT || kind == ACT_ALPHA || kind == ACT_ROTATE) {
    float start = u_num(self, "start"), end = u_num(self, "end");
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
      const char *keys[] = {"r", "g", "b", "a"};
      zx_value channels = zxv_array();
      for (int i = 0; i < 4; i++) {
        u_push(channels, zxv_number(scene_mix(u_num(from, keys[i]), u_num(end, keys[i]),
                                              percent)));
      }
      zxv_call(u_get(color, "set"), channels);
    }
  } else if (kind >= ACT_MOVE_BY) {
    float delta = percent - (float)u_num(self, "previous");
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
    u_number(self, "previous", percent);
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
      zxv_call1(u_get(target, method), u_get(self, "listener"));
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
  } else {
    if (zxv_truth(u_get(self, "complete"))) {
      return zxv_boolean(1);
    }
    if (!zxv_truth(u_get(self, "began"))) {
      action_begin(self, kind, target);
      u_set(self, "began", zxv_boolean(1));
    }
    float time = (float)u_num(self, "time") + (float)u_at_number(args, 0),
          duration = u_num(self, "duration");
    u_number(self, "time", time);
    u_set(self, "complete", zxv_boolean(time >= duration));
    float percent = time >= duration ? 1 : time / duration;
    zx_value interpolation = u_get(self, "interpolation");
    if (!u_is_null(interpolation)) {
      percent = zxv_as_number(zxv_method1(interpolation, "apply", zxv_number(percent)));
    }
    action_update(self, kind, target,
                  zxv_truth(u_get(self, "reverse")) ? 1 - percent : percent);
    return u_get(self, "complete");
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
    return u_get(self, "actionName");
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

static zx_value scene_action_new(zx_value binding, zx_value args) {
  int kind = u_int(binding, 1), n = zxv_length(args);
  zx_value self = zxv_record("actor", zxv_null(), "target", zxv_null(), "kind",
                             zxv_number(kind), "actionName", u_at(binding, 0));
  gdx_identify(self, GDX_POOLABLE);
  gdx_identify(self, SCENE_BASE "Action");
  if (kind < ACT_VISIBLE || kind == ACT_DELAY || kind == ACT_REPEAT) {
    gdx_implement(self, SCENE_ACTIONS "FinishableAction");
  }
  if (kind < ACT_VISIBLE) {
    gdx_identify(self, SCENE_ACTIONS "TemporalAction");
  }
  gdx_identify(self, action_parent(kind));
  gdx_identify(self, action_class(kind));
  u_set(self, "__sceneAction", zxv_bind(scene_identity, self));
  scene_property(self, "pool", "getPool", "setPool", 5);
  scene_read(self, "actor", "getActor");
  scene_property(self, "target", "getTarget", "setTarget", 7);
  u_set(self, "act", zxv_bind(action_tick, self));
  const char *ops[] = {"setActor", "restart", "reset", "finish", "toString"};
  for (int i = 0; i < 5; i++) {
    if (i != ACTION_FINISH || kind < ACT_VISIBLE || kind == ACT_DELAY) {
      u_set(self, ops[i], u_bind(action_method, self, i, 0));
    }
  }
  zxv_method0(self, "reset");
  if (kind == ACT_RUN) {
    scene_property(self, "runnable", "getRunnable", "setRunnable", 5);
    u_set(self, "run", zxv_bind(action_run, self));
    return self;
  }
  if (kind == ACT_COUNTDOWN) {
    countdown_init(self, args);
    return self;
  }
  if (kind >= ACT_PARALLEL) {
    composition_init(self, kind, args);
    return self;
  }
  if (kind == ACT_ADD_LISTENER || kind == ACT_REMOVE_LISTENER) {
    u_set(self, "capture", zxv_boolean(0));
    scene_property(self, "capture", "getCapture", "setCapture", 4);
    scene_property(self, "listener", "getListener", "setListener", 5);
  } else if (kind == ACT_LAYOUT) {
    u_set(self, "layoutEnabled", zxv_boolean(0));
    scene_property(self, "layoutEnabled", "isEnabled", "setLayoutEnabled", 4);
    u_set(self, "setTarget", zxv_bind(action_layout_target, self));
  } else if (kind == ACT_VISIBLE) {
    u_set(self, "visible", zxv_boolean(0));
    scene_property(self, "visible", "isVisible", "setVisible", 4);
  } else if (kind == ACT_TOUCH) {
    u_set(self, "touchable", zxv_null());
    scene_property(self, "touchable", "getTouchable", "setTouchable", 5);
  }
  if (kind >= ACT_VISIBLE) {
    return self;
  }
  scene_property(self, "time", "getTime", "setTime", 0);
  scene_property(self, "duration", "getDuration", "setDuration", 0);
  scene_property(self, "reverse", "isReverse", "setReverse", 4);
  scene_property(self, "interpolation", "getInterpolation", "setInterpolation", 5);
  scene_read(self, "complete", "isComplete");
  u_number(self, "duration", n >= 3 ? (float)u_at_number(args, 2) : 0);
  if (n == 4) {
    u_set(self, "interpolation", u_at(args, 3));
  }
  u_number(self, "start", 0);
  u_number(self, "end", 0);
  u_number(self, "x", 0);
  u_number(self, "y", 0);
  if (kind == ACT_FLOAT || kind == ACT_INT) {
    u_number(self, "value", 0);
    u_set(self, "start", n ? gdx_field_number(u_at(args, 0), kind) : zxv_number(0));
    u_set(self, "end", n ? gdx_field_number(u_at(args, 1), kind) : zxv_number(1));
    scene_property(self, "start", "getStart", "setStart", kind);
    scene_property(self, "end", "getEnd", "setEnd", kind);
    scene_property(self, "value", "getValue", "setValue", kind);
  } else if (kind == ACT_ROTATE) {
    u_set(self, "shortest", zxv_boolean(zxv_truth(u_at(args, 0))));
    scene_property(self, "shortest", "isUseShortestDirection",
                   "setUseShortestDirection", 4);
    scene_property(self, "end", "getRotation", "setRotation", 0);
  } else if (kind == ACT_ROTATE_BY) {
    scene_property(self, "x", "getAmount", "setAmount", 0);
  } else if (kind == ACT_COLOR || kind == ACT_ALPHA) {
    scene_property(self, "color", "getColor", "setColor", 5);
    if (kind == ACT_ALPHA) {
      scene_property(self, "end", "getAlpha", "setAlpha", 0);
    } else {
      u_set(self, "endColor", zxv_call0(zxv_import("./color.c", "Color")));
      scene_read(self, "endColor", "getEndColor");
      u_set(self, "setEndColor", u_bind(action_method, self, ACTION_COLOR, 0));
    }
  } else {
    if (kind == ACT_MOVE) {
      u_number(self, "startX", 0);
      u_number(self, "startY", 0);
      scene_read(self, "startX", "getStartX");
      scene_read(self, "startY", "getStartY");
      scene_property(self, "alignment", "getAlignment", "setAlignment", 1);
      u_set(self, "setStartPosition", u_bind(action_method, self, ACTION_START, 0));
    }
    if (kind == ACT_SIZE) {
      scene_property(self, "x", "getWidth", "setWidth", 0);
      scene_property(self, "y", "getHeight", "setHeight", 0);
    } else if (kind == ACT_SIZE_BY) {
      scene_property(self, "x", "getAmountWidth", "setAmountWidth", 0);
      scene_property(self, "y", "getAmountHeight", "setAmountHeight", 0);
    } else if (kind >= ACT_MOVE_BY) {
      scene_property(self, "x", "getAmountX", "setAmountX", 0);
      scene_property(self, "y", "getAmountY", "setAmountY", 0);
    } else {
      scene_property(self, "x", "getX", "setX", 0);
      scene_property(self, "y", "getY", "setY", 0);
    }
    zx_value pair = u_bind(action_method, self, ACTION_PAIR, 0);
    if (kind >= ACT_MOVE_BY) {
      u_set(self, "setAmount", pair);
    } else if (kind == ACT_MOVE) {
      u_set(self, "setPosition", pair);
    } else if (kind == ACT_SIZE) {
      u_set(self, "setSize", pair);
    } else {
      u_set(self, "setScale", pair);
    }
  }
  return self;
}

static zx_value action_constructor(const char *name, int kind) {
  return gdx_register(u_bind(scene_action_new, zxv_string(name), kind, 0),
                      action_class(kind), GDX_DEFAULT_CTOR, action_parent(kind));
}

#endif
