#ifndef GDX_SCENE_INTERFACES_H
#define GDX_SCENE_INTERFACES_H
#define CHANGE_LISTENER SCENE_BASE "utils.ChangeListener"
#define CHANGE_EVENT CHANGE_LISTENER ".ChangeEvent"
#define FOCUS_LISTENER SCENE_BASE "utils.FocusListener"

static zx_value change_event_new(zx_value unused, zx_value args) {
  return gdx_identify(scene_event_new(zxv_boolean(0), zxv_array()), CHANGE_EVENT);
}

static zx_value change_handle(zx_value self, zx_value args) {
  zx_value event = u_at(args, 0);
  if (!u_is_null(event) && zxv_truth(u_get(event, "[[java:" CHANGE_EVENT "]]"))) {
    gdx_invoke(self, "changed", zxv_list(event, zxv_method0(event, "getTarget")));
  }
  return zxv_boolean(0);
}

static zx_value focus_handle(zx_value self, zx_value args) {
  zx_value event = u_at(args, 0);
  if (!u_is_null(event) && zxv_truth(u_get(event, "[[java:" FOCUS_EVENT "]]"))) {
    zx_value type = zxv_method0(event, "getType");
    if (u_is_null(type)) {
      contract_error("NullPointerException");
    }
    int scroll = zxv_as_number(zxv_method0(type, "ordinal"));
    gdx_invoke(self, scroll ? "scrollFocusChanged" : "keyboardFocusChanged",
               zxv_list(event, zxv_method0(event, "getTarget"),
                        zxv_method0(event, "isFocused")));
  }
  return zxv_boolean(0);
}

static zx_value plain_listener_new(zx_value focus, zx_value args) {
  zx_value self = zxv_object(), noop = zxv_bind(input_default, zxv_number(INPUT_UP));
  u_set(self, "__sceneListener", zxv_bind(scene_identity, self));
  gdx_identify(self, SCENE_BASE "EventListener");
  if (zxv_truth(focus)) {
    u_set(self, "handle", zxv_bind(focus_handle, self));
    u_set(self, "keyboardFocusChanged", noop);
    u_set(self, "scrollFocusChanged", noop);
    return gdx_identify(self, FOCUS_LISTENER);
  }
  u_set(self, "handle", zxv_bind(change_handle, self));
  u_set(self, "changed", noop);
  return gdx_identify(self, CHANGE_LISTENER);
}

static zx_value touch_focus_reset(zx_value self, zx_value args) {
  u_set(self, "listener", zxv_null());
  u_set(self, "listenerActor", zxv_null());
  u_set(self, "target", zxv_null());
  return zxv_undefined();
}

static zx_value touch_focus_new(zx_value unused, zx_value args) {
  zx_value self = zxv_record("pointer", zxv_number(0), "button", zxv_number(0));
  touch_focus_reset(self, args);
  u_set(self, "reset", zxv_bind(touch_focus_reset, self));
  gdx_identify(self, GDX_POOLABLE);
  return gdx_identify(self, SCENE_BASE "Stage.TouchFocus");
}

static zx_value debug_rect_new(zx_value unused, zx_value args) {
  zx_value self = zxv_call0(zxv_import("./gdx.c", "Rectangle"));
  u_set(self, "color", zxv_null());
  return gdx_identify(self, SCENE_BASE "ui.Table.DebugRect");
}

static zx_value tinted_new(zx_value unused, zx_value args) {
  return gdx_identify(zxv_record("name", zxv_null(), "color", zxv_null()),
                      SCENE_BASE "ui.Skin.TintedDrawable");
}

static zx_value value_new(zx_value unused, zx_value args) {
  zx_value self = zxv_object();
  u_set(self, "get", zxv_bind(input_default, zxv_number(INPUT_UP)));
  return gdx_identify(self, SCENE_BASE "ui.Value");
}

static zx_value actor_first_ascendant(zx_value self, zx_value args) {
  zx_value type = u_at(args, 0);
  if (u_is_null(type) || u_is_undefined(type)) {
    bar_invalid(zxv_string("actor cannot be null."));
  }
  zx_value info = gdx_class_info(type);
  while (!u_is_null(self) &&
         (u_is_undefined(info) || !zxv_truth(zxv_get(self, u_get(info, "marker"))))) {
    self = u_get(self, "parent");
  }
  return self;
}

static zx_value scene_interface(const char *name) {
  return gdx_register(zxv_object(), name, 0, 0);
}

static void pool_add(zx_value pools, zx_value type) {
  zxv_method2(pools, "addPool", type, type);
}
#endif
