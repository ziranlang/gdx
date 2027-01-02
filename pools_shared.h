#ifndef GDX_POOLS_SHARED_H
#define GDX_POOLS_SHARED_H

/* Pools.java, libGDX 1.14.2 (Apache-2.0). One pool per class for the whole
 * program. These classes have a pool from the start. Each is created on first
 * use, so a program loads only the modules it needs. */
#define POOLS_NAME "com.badlogic.gdx.utils.Pools"

static const char *const pools_ready[] = {
    "utils.Array",
    "scenes.scene2d.utils.ChangeListener.ChangeEvent",
    "scenes.scene2d.utils.FocusListener.FocusEvent",
    "graphics.g2d.GlyphLayout.GlyphRun",
    "graphics.g2d.GlyphLayout",
    "Net.HttpRequest",
    "scenes.scene2d.InputEvent",
    "math.Rectangle",
    "scenes.scene2d.Stage.TouchFocus",
    "scenes.scene2d.actions.AddAction",
    "scenes.scene2d.actions.AddListenerAction",
    "scenes.scene2d.actions.AfterAction",
    "scenes.scene2d.actions.AlphaAction",
    "scenes.scene2d.actions.ColorAction",
    "scenes.scene2d.actions.DelayAction",
    "scenes.scene2d.actions.FloatAction",
    "scenes.scene2d.actions.IntAction",
    "scenes.scene2d.actions.LayoutAction",
    "scenes.scene2d.actions.MoveByAction",
    "scenes.scene2d.actions.MoveToAction",
    "scenes.scene2d.actions.ParallelAction",
    "scenes.scene2d.actions.RemoveAction",
    "scenes.scene2d.actions.RemoveActorAction",
    "scenes.scene2d.actions.RemoveListenerAction",
    "scenes.scene2d.actions.RepeatAction",
    "scenes.scene2d.actions.RotateByAction",
    "scenes.scene2d.actions.RotateToAction",
    "scenes.scene2d.actions.RunnableAction",
    "scenes.scene2d.actions.ScaleByAction",
    "scenes.scene2d.actions.ScaleToAction",
    "scenes.scene2d.actions.SequenceAction",
    "scenes.scene2d.actions.SizeByAction",
    "scenes.scene2d.actions.SizeToAction",
    "scenes.scene2d.actions.TimeScaleAction",
    "scenes.scene2d.actions.TouchableAction",
    "scenes.scene2d.actions.VisibleAction"};

enum { POOLS_GET, POOLS_SET, POOLS_OBTAIN, POOLS_FREE, POOLS_FREE_ALL };

static zx_value pools_key(zx_value type) {
  if (u_is_null(type)) {
    gdx_raise("IllegalArgumentException", "type cannot be null.", 0, 0, 0);
  }
  zx_value info = gdx_known_class(type);
  return u_is_undefined(info) ? type : u_get(info, "name");
}

static zx_value pools_find(zx_value self, zx_value key) {
  zx_value pools = u_get(self, "__pools"), pool = zxv_method1(pools, "get", key);
  zx_value info = zxv_get(gdx_class_table(), key);
  if (!u_is_undefined(pool) || u_is_undefined(info)) {
    return pool;
  }
  for (int i = 0; i < u_count(pools_ready); i++) {
    if (zxv_equal(key, zxv_concat(zxv_string("com.badlogic.gdx."),
                                  zxv_string(pools_ready[i])))) {
      pool = pool_new(zxv_boolean(0),
                      zxv_list(u_get(info, "class"), zxv_number(4), zxv_number(100)));
      zxv_method2(pools, "set", key, pool);
      break;
    }
  }
  return pool;
}

static zx_value pools_get(zx_value self, zx_value type, zx_value max) {
  zx_value key = pools_key(type), pool = pools_find(self, key);
  if (!u_is_undefined(pool)) {
    return pool;
  }
  zx_value name = zxv_is_string(key) ? key : u_get(type, "name");
  zx_value text = zxv_concat(
      zxv_concat(zxv_string("Please manually define a Pool for class "), name),
      zxv_string(" by calling Pools#set before calling Pools#get"));
  if (zxv_truth(u_get(self, "THROW_ON_REFLECTION_POOL_CREATION"))) {
    zxv_throw(zxv_record("name", zxv_string("RuntimeException"), "message", text));
  }
  zx_value app = u_get(zxv_import("./services.c", "services"), "app");
  if (zxv_truth(u_get(self, "WARN_ON_REFLECTION_POOL_CREATION")) && u_is_object(app)) {
    gdx_invoke(app, "error", zxv_list(zxv_string("Pools"), text));
  }
  pool =
      pool_new(zxv_boolean(1), zxv_list(type, zxv_number(4),
                                        u_is_undefined(max) ? zxv_number(100) : max));
  zxv_method2(u_get(self, "__pools"), "set", key, pool);
  return pool;
}

static zx_value pools_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  switch (u_int(binding, 1)) {
  case POOLS_GET:
    return pools_get(self, first, second);
  case POOLS_OBTAIN:
    return zxv_method0(pools_get(self, first, zxv_undefined()), "obtain");
  case POOLS_SET: {
    zx_value key, pool = second;
    if (u_is_object(second)) {
      key = pools_key(first);
    } else {
      zx_value item = u_is_function(first) ? zxv_call0(first)
                                           : gdx_invoke(first, "get", zxv_array());
      key = gdx_class_name(item);
      pool = pool_new(zxv_boolean(0),
                      zxv_list(first, zxv_number(4),
                               u_is_undefined(second) ? zxv_number(100) : second));
    }
    zxv_method2(u_get(self, "__pools"), "set", key, pool);
    return zxv_undefined();
  }
  case POOLS_FREE_ALL: {
    if (u_is_null(first)) {
      gdx_raise("IllegalArgumentException", "objects cannot be null.", 0, 0, 0);
    }
    zx_value pool = zxv_undefined();
    for (int i = 0; i < u_num(first, "size"); i++) {
      zx_value item = zxv_method1(first, "get", zxv_number(i));
      if (u_is_null(item)) {
        continue;
      }
      if (u_is_undefined(pool)) {
        pool = pools_find(self, gdx_class_name(item));
        if (u_is_undefined(pool)) {
          continue;
        }
      }
      gdx_invoke(pool, "free", zxv_list(item));
      if (!zxv_truth(second)) {
        pool = zxv_undefined();
      }
    }
    return zxv_undefined();
  }
  default: {
    if (u_is_null(first)) {
      gdx_raise("IllegalArgumentException", "object cannot be null.", 0, 0, 0);
    }
    zx_value pool = pools_find(self, gdx_class_name(first));
    if (!u_is_undefined(pool)) {
      gdx_invoke(pool, "free", zxv_list(first));
    }
    return zxv_undefined();
  }
  }
}

static zx_value pools_class(void) {
  zx_value self = zxv_record("__pools", zxv_new_map(zxv_array()),
                             "WARN_ON_REFLECTION_POOL_CREATION", zxv_boolean(1),
                             "THROW_ON_REFLECTION_POOL_CREATION", zxv_boolean(0));
  static const char *const names[] = {"get", "set", "obtain", "free", "freeAll"};
  for (int i = 0; i <= POOLS_FREE_ALL; i++) {
    u_set(self, names[i], u_bind(pools_call, self, i, 0));
  }
  return gdx_register(self, POOLS_NAME, 0, NULL);
}
#endif
