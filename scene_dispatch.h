#ifndef GDX_SCENE_DISPATCH_H
#define GDX_SCENE_DISPATCH_H

enum {
  LISTEN_ADD,
  LISTEN_REMOVE,
  LISTEN_GET,
  LISTEN_CLEAR,
  ACTOR_CLEAR,
  ACTOR_NOTIFY,
  ACTOR_FIRE
};

/* Allocate on first access so actors without listeners need no extra arrays. */
static zx_value scene_listeners(zx_value actor, int capture, int create) {
  const char *key = capture ? "captureListeners" : "listeners";
  zx_value list = u_get(actor, key);
  if (u_is_undefined(list) && create) {
    list = zxv_call2(zxv_import("./collections.c", "DelayedRemovalArray"),
                     zxv_boolean(1), zxv_number(0));
    u_set(actor, key, list);
  }
  return list;
}

static void scene_notify(zx_value actor, zx_value event, int capture) {
  if (u_is_null(zxv_method0(event, "getTarget"))) {
    gdx_raise("IllegalArgumentException", "The event target cannot be null.", 0, 0, 0);
  }
  zx_value list = scene_listeners(actor, capture, 0);
  if (u_is_undefined(list) || !u_num(list, "size")) {
    return;
  }
  if (u_is_null(u_get(event, "stage"))) {
    u_set(event, "stage", u_get(actor, "stage"));
  }
  zxv_method1(event, "setListenerActor", actor);
  zxv_method1(event, "setCapture", zxv_boolean(capture));
  zxv_method0(list, "begin");
  int count = u_num(list, "size");
  for (int i = 0; i < count; i++) {
    zx_value listener = zxv_method1(list, "get", zxv_number(i));
    if (zxv_truth(zxv_method1(listener, "handle", event))) {
      zxv_method0(event, "handle");
    }
  }
  zxv_method0(list, "end");
}

static void scene_fire(zx_value self, zx_value event) {
  if (u_is_null(u_get(event, "stage"))) {
    u_set(event, "stage", u_get(self, "stage"));
  }
  zxv_method1(event, "setTarget", self);
  /* A callback can reparent the actor during propagation. Keep the original
   * route for the capture phase and for bubbling back up the tree. */
  zx_value route = zxv_list(self);
  for (zx_value p = u_get(self, "parent"); !u_is_null(p); p = u_get(p, "parent")) {
    u_push(route, p);
  }
  int n = zxv_length(route);
  for (int i = n - 1; i >= 0; i--) {
    scene_notify(u_at(route, i), event, 1);
    if (zxv_truth(zxv_method0(event, "isStopped"))) {
      return;
    }
  }
  for (int i = 0; i < n; i++) {
    scene_notify(u_at(route, i), event, 0);
    if (zxv_truth(zxv_method0(event, "isStopped")) ||
        (!i && !zxv_truth(zxv_method0(event, "getBubbles")))) {
      return;
    }
  }
}

static zx_value scene_dispatch(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), capture = u_int(binding, 2);
  if (op == ACTOR_FIRE || op == ACTOR_NOTIFY) {
    if (u_is_null(first)) {
      contract_error("NullPointerException");
    }
    if (op == ACTOR_FIRE) {
      scene_fire(self, first);
    } else {
      scene_notify(self, first, zxv_truth(u_at(args, 1)));
    }
    return zxv_method0(first, "isCancelled");
  }
  if (op == LISTEN_CLEAR || op == ACTOR_CLEAR) {
    if (op == ACTOR_CLEAR) {
      zxv_method0(self, "clearActions");
    }
    for (int i = 0; i < 2; i++) {
      zx_value list = scene_listeners(self, i, 0);
      if (!u_is_undefined(list)) {
        zxv_method0(list, "clear");
      }
    }
    if (op == ACTOR_CLEAR && !u_is_null(u_get(self, "children"))) {
      gdx_invoke(self, "clearChildren", args);
    }
    return zxv_undefined();
  }
  zx_value list = scene_listeners(self, capture, 1);
  if (op == LISTEN_GET) {
    return list;
  }
  if (u_is_null(first)) {
    gdx_raise("IllegalArgumentException", "listener cannot be null.", 0, 0, 0);
  }
  if (!u_is_undefined(u_get(first, "__sceneListener"))) {
    first = zxv_method0(first, "__sceneListener");
  }
  if (op == LISTEN_REMOVE) {
    return zxv_method2(list, "removeValue", first, zxv_boolean(1));
  }
  int exists = zxv_truth(zxv_method2(list, "contains", first, zxv_boolean(1)));
  if (!exists) {
    zxv_method1(list, "add", first);
  }
  return zxv_boolean(capture || !exists);
}

static void scene_dispatch_share(zx_value methods) {
  static const char *const names[] = {
      "addListener", "removeListener", "getListeners", "clearListeners",
      "clear",       "notify",         "fire"};
  static const char *const capture[] = {"addCaptureListener", "removeCaptureListener",
                                        "getCaptureListeners"};
  for (int i = 0; i < u_count(names); i++) {
    gdx_share(methods, names[i], scene_dispatch, i, 0);
  }
  for (int i = 0; i < u_count(capture); i++) {
    gdx_share(methods, capture[i], scene_dispatch, i, 1);
  }
}
#endif
