#ifndef GDX_SCENE_HOOKS_H
#define GDX_SCENE_HOOKS_H

/* ---- Methods that a subclass may replace ----
 * libGDX calls these protected methods while it draws, lays out or moves an actor.
 * All actors share one function for each. It gets the actor before the arguments.
 * A list holds the name and the function of each. */
#define HOOK(list, name, body, length)                                                 \
  u_push(list, zxv_string(name));                                                      \
  u_push(list,                                                                         \
         zxv_bind_receiver(body, zxv_null(), zxv_string(name), zxv_number(length)))

static zx_value actor_hooks, group_hooks, widget_hooks, widget_group_hooks, table_hooks,
    button_hooks, text_button_hooks, image_button_hooks, bar_hooks, slider_hooks,
    list_hooks, label_hooks, select_hooks, select_pane_hooks, scroll_hooks, split_hooks,
    tree_hooks, node_hooks, field_hooks, area_hooks, window_hooks, dialog_hooks,
    particle_hooks, stage_hooks, selection_hooks, temporal_hooks, relative_hooks,
    timed_hooks, shifted_hooks, delegate_hooks, button_group_hooks, skin_hooks;

enum {
  HOOK_MOVED,
  HOOK_RESIZED,
  HOOK_SCALED,
  HOOK_TURNED,
  HOOK_STAGE,
  HOOK_PARENT,
  HOOK_BOUNDS
};

enum { HOOK_BEGIN, HOOK_END, HOOK_UPDATE, HOOK_SHIFT };

enum {
  HOOK_COMPUTE,
  HOOK_APPLY,
  HOOK_RESET,
  HOOK_DRAW_CHILDREN,
  HOOK_DEBUG_CHILDREN,
  HOOK_CHILDREN
};

/* The actor of a shared method. A call through super gives the methods of the base
 * class, which know the actor too. */
static zx_value hook_self(zx_value args) {
  return u_get(u_at(args, 0), "_self");
}

static void hook_share(zx_value self, zx_value list) {
  u_set(self, "_self", self);
  for (int i = 0; i < zxv_length(list); i += 2) {
    zxv_set(self, u_at(list, i), u_at(list, i + 1));
  }
}

/* Whether the actor has another method than the one of LIST. */
static int hook_replaced(zx_value self, zx_value list, int index) {
  return !zxv_equal(zxv_get(self, u_at(list, 2 * index)), u_at(list, 2 * index + 1));
}

static zx_value hook_call(zx_value self, zx_value list, int index, zx_value args) {
  return zxv_call_receiver(zxv_get(self, u_at(list, 2 * index)), self, args);
}

/* Tells the actor about a change. Most actors do nothing then. */
static void hook_tell(zx_value self, int index) {
  if (hook_replaced(self, actor_hooks, index)) {
    hook_call(self, actor_hooks, index, zxv_array());
  }
}

static zx_value hook_nothing(zx_value unused, zx_value args) {
  return zxv_undefined();
}

/* The name of the class of an object as its toString shows it: without the package, and
 * after the name KIND if the class is a nested one. */
static zx_value scene_class(zx_value self, const char *kind) {
  zx_value name = gdx_short_name(self);
  int nested = 0, count = kind ? zxv_length(name) : 0;
  for (int i = 0; i < count; i++) {
    nested |= zxv_char_code(name, i) == '$';
  }
  return nested ? zxv_concat(zxv_string(kind), name) : name;
}

static zx_value scene_title(zx_value self, const char *kind) {
  return zxv_concat(scene_class(self, kind), zxv_string(": "));
}

/* An action leaves "Action" out of its name. */
static zx_value scene_action_name(zx_value self) {
  zx_value name = scene_class(self, NULL);
  int end = zxv_length(name) - 6;
  return end >= 0 && zxv_equal(zxv_units(name, end, 6), zxv_string("Action"))
             ? zxv_units(name, 0, end)
             : name;
}

/* ---- The end of a constructor ----
 * What a constructor of libGDX calls on the new object reaches the methods of a
 * subclass. A Java class adds its methods when the constructor has returned. It calls
 * $later of the class first and $begin of the object after that. */
static int scene_later;
static zx_value scene_label_type, scene_image_type, scene_list_type, scene_pane_type,
    scene_input_type, scene_focus_type, scene_touch_type;

static void pool_add(zx_value pools, zx_value type) {
  zxv_method2(pools, "addPool", type, type);
}

static zx_value scene_wait(zx_value unused, zx_value args) {
  scene_later = 1;
  return zxv_undefined();
}

static zx_value scene_begin(zx_value self, zx_value args) {
  zx_value starts = u_get(self, "_starts");
  u_set(self, "_starts", zxv_null());
  for (int i = 0; i < zxv_length(starts); i++) {
    zxv_call0(u_at(starts, i));
  }
  return zxv_undefined();
}

/* Every constructor makes its object before anything else. */
static void scene_open(zx_value self) {
  if (scene_later) {
    scene_later = 0;
    u_set(self, "_starts", zxv_array());
    u_set(self, "$begin", zxv_bind(scene_begin, self));
  }
}

static void scene_start(zx_value self, zx_value body) {
  zx_value starts = u_get(self, "_starts");
  if (zxv_is_array(starts)) {
    u_push(starts, body);
  } else {
    zxv_call0(body);
  }
}

static zx_value scene_extensible(zx_value constructor) {
  u_set(constructor, "$later", zxv_bind(scene_wait, zxv_null()));
  return constructor;
}

static void scene_request_frame(void) {
  gdx_invoke(u_get(zxv_import("./game.c", "Gdx"), "graphics"), "requestRendering",
             zxv_array());
}

/* A program that draws only on request still sees what moves by itself. */
static void scene_animate(zx_value self) {
  zx_value stage = u_get(self, "stage");
  if (!u_is_null(stage) &&
      zxv_truth(zxv_method0(stage, "getActionsRequestRendering"))) {
    scene_request_frame();
  }
}

/* The size that the widget asks for. */
static void scene_fit(zx_value self) {
  zxv_method2(self, "setSize", zxv_method0(self, "getPrefWidth"),
              zxv_method0(self, "getPrefHeight"));
}

static zx_value widget_resized(zx_value unused, zx_value args) {
  return zxv_method0(hook_self(args), "invalidate");
}

static zx_value widget_children(zx_value unused, zx_value args) {
  return zxv_method0(hook_self(args), "invalidateHierarchy");
}
#endif
