#ifndef GDX_SCENE_COUNTDOWN_H
#define GDX_SCENE_COUNTDOWN_H

/* EventAction.restart clears activation and result. The subclass retains its
 * count, including events handled directly before it was attached. */
static zx_value countdown_handle(zx_value self, zx_value args) {
  int current = gdx_i32(u_num(self, "current") + 1);
  u_number(self, "current", current);
  return zxv_boolean(current >= u_num(self, "threshold"));
}

static zx_value countdown_listen(zx_value self, zx_value args) {
  if (!zxv_truth(u_get(self, "active"))) {
    return zxv_boolean(0);
  }
  zx_value reflect = zxv_import("./contracts.c", "ClassReflection");
  zx_value event = u_at(args, 0);
  if (!zxv_truth(
          zxv_method2(reflect, "isInstance", u_get(self, "eventClass"), event))) {
    return zxv_boolean(0);
  }
  zx_value result = zxv_method1(self, "handle", event);
  u_set(self, "result", result);
  return result;
}

static zx_value countdown_target(zx_value self, zx_value args) {
  zx_value previous = u_get(self, "target"), listener = u_get(self, "listener");
  if (!u_is_null(previous)) {
    zxv_method1(previous, "removeListener", listener);
  }
  zx_value target = scene_actor_ref(u_at(args, 0));
  u_set(self, "target", target);
  if (!u_is_null(target)) {
    zxv_method1(target, "addListener", listener);
  }
  return zxv_undefined();
}

static void countdown_init(zx_value self, zx_value args) {
  u_set(self, "eventClass", u_at(args, 0));
  u_number(self, "threshold", u_int(args, 1));
  u_number(self, "current", 0);
  u_set(self, "listener", zxv_record("handle", zxv_bind(countdown_listen, self)));
  zx_value methods;
  if (gdx_class(self, "countdown_init", 0, &methods)) {
    gdx_share_self(methods, "handle", countdown_handle);
    gdx_share_self(methods, "setTarget", countdown_target);
    scene_share_property(methods, "active", "isActive", "setActive", 4);
  }
}
#endif
