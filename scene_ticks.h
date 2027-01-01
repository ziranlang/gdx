#ifndef GDX_SCENE_TICKS_H
#define GDX_SCENE_TICKS_H

enum { TICK_ADD, TICK_REMOVE, TICK_HAS, TICK_CLEAR, TICK_ACT };

static zx_value scene_tick(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), actions = u_get(self, "actions"),
           first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == TICK_HAS) {
    return zxv_boolean(u_num(actions, "size") > 0);
  }
  if (op == TICK_ADD || op == TICK_REMOVE) {
    if (u_is_null(first)) {
      if (op == TICK_ADD) {
        contract_error("NullPointerException");
      }
      return zxv_undefined();
    }
    zx_value action = zxv_call0(u_get(first, "__sceneAction"));
    if (op == TICK_ADD) {
      zxv_method1(action, "setActor", self);
      zxv_method1(actions, "add", action);
      scene_animate(self);
    } else if (zxv_truth(zxv_method2(actions, "removeValue", action, zxv_boolean(1)))) {
      zxv_method1(action, "setActor", zxv_null());
    }
  } else if (op == TICK_CLEAR) {
    for (int i = (int)u_num(actions, "size") - 1; i >= 0; i--) {
      zxv_method1(zxv_method1(actions, "get", zxv_number(i)), "setActor", zxv_null());
    }
    zxv_method0(actions, "clear");
  } else {
    if (u_num(actions, "size") > 0) {
      scene_animate(self);
    }
    for (int i = 0; i < u_num(actions, "size"); i++) {
      zx_value action = zxv_method1(actions, "get", zxv_number(i));
      if (zxv_truth(zxv_method1(action, "act", first)) && i < u_num(actions, "size")) {
        int index =
            u_value_number(zxv_method2(actions, "indexOf", action, zxv_boolean(1)));
        if (index >= 0) {
          zxv_method1(actions, "removeIndex", zxv_number(index));
          zxv_method1(action, "setActor", zxv_null());
          i--;
        }
      }
    }
    /* A child may remove itself or a sibling during its update. */
    zx_value children = u_get(self, "children");
    if (!u_is_null(children)) {
      zx_value snapshot = zxv_method0(children, "begin");
      int count = u_num(children, "size");
      for (int i = 0; i < count; i++) {
        zxv_method1(u_at(snapshot, i), "act", first);
      }
      zxv_method0(children, "end");
    }
  }
  return zxv_undefined();
}

static void scene_ticks_init(zx_value self) {
  u_set(
      self, "actions",
      zxv_call2(zxv_import("./collections.c", "Array"), zxv_boolean(1), zxv_number(4)));
  scene_read(self, "actions", "getActions");
  const char *methods[] = {"addAction", "removeAction", "hasActions", "clearActions",
                           "act"};
  for (int i = 0; i < 5; i++) {
    u_set(self, methods[i], u_bind(scene_tick, self, i, 0));
  }
}
#endif
