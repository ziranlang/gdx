#ifndef GDX_SCENE_FACTORIES_H
#define GDX_SCENE_FACTORIES_H

/* Methods returning the same action class share a LIFO pool. Detaching a
 * factory action resets it, while directly constructed actions retain state. */
enum {
  FACTORY_NORMAL,
  FACTORY_ALIGNED,
  FACTORY_FADE_IN,
  FACTORY_FADE_OUT,
  FACTORY_SHOW,
  FACTORY_HIDE,
  FACTORY_FOREVER,
  FACTORY_TARGET
};

static zx_value action_factory(zx_value binding, zx_value args) {
  zx_value pools = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  int kind = u_int(binding, 1), mode = u_int(binding, 2), n = zxv_length(args);
  if (mode == FACTORY_TARGET) {
    zxv_method1(second, "setTarget", first);
    return second;
  }
  zx_value pool = u_at(pools, kind), free = u_get(pool, "available");
  zx_value action = zxv_length(free) ? zxv_method0(free, "pop")
                                     : zxv_call0(u_get(pool, "constructorFn"));
  u_set(action, "pool", pool);
  if (kind < ACT_VISIBLE) {
    int offset = 1;
    if (kind == ACT_MOVE) {
      if (mode == FACTORY_ALIGNED) {
        zxv_method3(action, "setPosition", first, second, u_at(args, 2));
        offset = 3;
      } else {
        zxv_method2(action, "setPosition", first, second);
        offset = 2;
      }
    } else if (kind == ACT_SCALE || kind == ACT_SIZE || kind == ACT_MOVE_BY ||
               kind == ACT_SIZE_BY || kind == ACT_SCALE_BY) {
      if (kind == ACT_SCALE) {
        zxv_method2(action, "setScale", first, second);
      } else if (kind == ACT_SIZE) {
        zxv_method2(action, "setSize", first, second);
      } else {
        zxv_method2(action, "setAmount", first, second);
      }
      offset = 2;
    } else if (kind == ACT_ALPHA) {
      if (mode == FACTORY_NORMAL) {
        zxv_method1(action, "setAlpha", first);
      } else {
        zxv_method1(action, "setAlpha", zxv_number(mode == FACTORY_FADE_IN ? 1 : 0));
        offset = 0;
      }
    } else if (kind == ACT_COLOR) {
      zxv_method1(action, "setEndColor", first);
    } else if (kind == ACT_ROTATE) {
      zxv_method1(action, "setRotation", first);
    } else {
      zxv_method1(action, "setAmount", first);
    }
    zxv_method1(action, "setDuration", n > offset ? u_at(args, offset) : zxv_number(0));
    zxv_method1(action, "setInterpolation",
                n > offset + 1 ? u_at(args, offset + 1) : zxv_null());
  } else if (kind == ACT_VISIBLE) {
    zxv_method1(action, "setVisible",
                mode == FACTORY_NORMAL ? first : zxv_boolean(mode == FACTORY_SHOW));
  } else if (kind == ACT_TOUCH) {
    zxv_method1(action, "setTouchable", first);
  } else if (kind == ACT_ADD_LISTENER || kind == ACT_REMOVE_LISTENER) {
    if (n > 2) {
      zxv_method1(action, "setTarget", u_at(args, 2));
    }
    zxv_method1(action, "setListener", first);
    zxv_method1(action, "setCapture", second);
  } else if (kind == ACT_LAYOUT) {
    zxv_method1(action, "setLayoutEnabled", first);
  } else if (kind == ACT_REMOVE) {
    if (n) {
      zxv_method1(action, "setTarget", first);
    }
  } else if (kind == ACT_ADD || kind == ACT_REMOVE_ACTION) {
    if (n > 1) {
      zxv_method1(action, "setTarget", second);
    }
    zxv_method1(action, "setAction", first);
  } else if (kind == ACT_DELAY || kind == ACT_TIME_SCALE) {
    if (kind == ACT_DELAY) {
      zxv_method1(action, "setDuration", first);
    } else {
      zxv_method1(action, "setScale", first);
    }
    if (n > 1) {
      zxv_method1(action, "setAction", second);
    }
  } else if (kind == ACT_REPEAT) {
    zxv_method1(action, "setCount", mode == FACTORY_FOREVER ? zxv_number(-1) : first);
    zxv_method1(action, "setAction", mode == FACTORY_FOREVER ? first : second);
  } else if (kind == ACT_AFTER) {
    zxv_method1(action, "setAction", first);
  } else {
    zx_value actions = n == 1 && zxv_is_array(first) ? first : args;
    for (int i = 0; i < zxv_length(actions); i++) {
      zxv_method1(action, "addAction", u_at(actions, i));
    }
  }
  return action;
}

static zx_value scene_factories(void) {
  zx_value factories = zxv_object(), pools = zxv_array();
  const char *names[] = {"Float",
                         "Int",
                         "MoveTo",
                         "SizeTo",
                         "ScaleTo",
                         "RotateTo",
                         "Alpha",
                         "Color",
                         "MoveBy",
                         "SizeBy",
                         "ScaleBy",
                         "RotateBy",
                         "Visible",
                         "Touchable",
                         "RemoveActor",
                         "AddListener",
                         "RemoveListener",
                         "Layout",
                         "Parallel",
                         "Sequence",
                         "Add",
                         "Remove",
                         "Delay",
                         "TimeScale",
                         "After",
                         "Repeat"};
  const char *methods[] = {
      "moveTo",  "sizeTo",    "scaleTo",     "rotateTo",    "alpha",
      "color",   "moveBy",    "sizeBy",      "scaleBy",     "rotateBy",
      "visible", "touchable", "removeActor", "addListener", "removeListener",
      "layout",  "parallel",  "sequence",    "addAction",   "removeAction",
      "delay",   "timeScale", "after",       "repeat"};
  for (int i = 0; i <= ACT_REPEAT; i++) {
    zx_value ctor = u_bind(scene_action_new, zxv_string(names[i]), i, 0);
    u_push(pools, zxv_record("constructorFn", ctor, "available", zxv_array()));
    if (i >= ACT_MOVE) {
      u_set(factories, methods[i - ACT_MOVE],
            u_bind(action_factory, pools, i, FACTORY_NORMAL));
    }
  }
  u_set(factories, "moveToAligned",
        u_bind(action_factory, pools, ACT_MOVE, FACTORY_ALIGNED));
  u_set(factories, "fadeIn", u_bind(action_factory, pools, ACT_ALPHA, FACTORY_FADE_IN));
  u_set(factories, "fadeOut",
        u_bind(action_factory, pools, ACT_ALPHA, FACTORY_FADE_OUT));
  u_set(factories, "show", u_bind(action_factory, pools, ACT_VISIBLE, FACTORY_SHOW));
  u_set(factories, "hide", u_bind(action_factory, pools, ACT_VISIBLE, FACTORY_HIDE));
  u_set(factories, "targeting", u_bind(action_factory, pools, 0, FACTORY_TARGET));
  u_set(factories, "forever",
        u_bind(action_factory, pools, ACT_REPEAT, FACTORY_FOREVER));
  return factories;
}
#endif
