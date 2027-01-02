#ifndef GDX_SCENE_GROUP_H
#define GDX_SCENE_GROUP_H

static int scene_index(zx_value children, zx_value child) {
  return u_value_number(
      zxv_method2(children, "indexOf", scene_actor_ref(child), zxv_boolean(1)));
}

static zx_value scene_child(zx_value children, int index) {
  return zxv_method1(children, "get", zxv_number(index));
}

static void scene_attach(zx_value actor, zx_value stage);

/* A group hands the stage on to its children. */
static zx_value actor_enter(zx_value unused, zx_value args) {
  zx_value actor = hook_self(args), stage = u_at(args, 1);
  u_set(actor, "stage", stage);
  zx_value children = u_get(actor, "children");
  if (!u_is_null(children)) {
    int n = u_num(children, "size");
    for (int i = 0; i < n; i++) {
      scene_attach(scene_child(children, i), stage);
    }
  }
  return zxv_undefined();
}

static void scene_attach(zx_value actor, zx_value stage) {
  if (hook_replaced(actor, actor_hooks, HOOK_STAGE)) {
    hook_call(actor, actor_hooks, HOOK_STAGE, zxv_list(stage));
  } else {
    actor_enter(actor, zxv_list(actor, stage));
  }
}

static zx_value actor_adopt(zx_value unused, zx_value args) {
  u_set(hook_self(args), "parent", u_at(args, 1));
  return zxv_undefined();
}

static void scene_adopt(zx_value actor, zx_value parent) {
  if (hook_replaced(actor, actor_hooks, HOOK_PARENT)) {
    hook_call(actor, actor_hooks, HOOK_PARENT, zxv_list(parent));
  } else {
    u_set(actor, "parent", parent);
  }
}

static zx_value scene_detach(zx_value self, zx_value children, int index,
                             zx_value args) {
  zx_value child = zxv_method1(children, "removeIndex", zxv_number(index)),
           stage = u_get(self, "stage");
  if (!u_is_null(stage)) {
    if (zxv_length(args) < 2 || zxv_truth(u_at(args, 1))) {
      zxv_method1(stage, "unfocus", child);
    }
    gdx_invoke(stage, "actorRemoved", zxv_list(child));
  }
  scene_adopt(child, zxv_null());
  scene_attach(child, zxv_null());
  return child;
}

static zx_value scene_stage_query(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), stage = u_get(self, "stage"), v = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op >= 4) {
    if (u_is_null(stage)) {
      return zxv_boolean(0);
    }
    zx_value focuses = u_get(stage, "focuses");
    for (int i = 0; i < u_num(focuses, "size"); i++) {
      if (zxv_equal(self, u_get(scene_child(focuses, i),
                                op == 4 ? "listenerActor" : "target"))) {
        return zxv_boolean(1);
      }
    }
    return zxv_boolean(0);
  }
  if (op < 2) {
    return zxv_boolean(!u_is_null(stage) &&
                       zxv_equal(self, u_get(stage, op ? "scroll" : "keyboard")));
  }
  if (u_is_null(stage)) {
    return v;
  }
  if (op == 2) {
    zxv_method1(stage, "screenToStageCoordinates", v);
    return zxv_method1(self, "stageToLocalCoordinates", v);
  }
  zxv_method1(self, "localToStageCoordinates", v);
  return zxv_method1(stage, "stageToScreenCoordinates", v);
}

/* Search direct children first, even when an earlier subtree contains a match. */
static zx_value scene_find(zx_value children, zx_value name) {
  int n = u_num(children, "size");
  if (n && u_is_null(name)) {
    contract_error("NullPointerException");
  }
  for (int i = 0; i < n; i++) {
    zx_value child = scene_child(children, i);
    if (zxv_equal(name, u_get(child, "name"))) {
      return child;
    }
  }
  for (int i = 0; i < n; i++) {
    zx_value nested = u_get(scene_child(children, i), "children");
    if (!u_is_null(nested)) {
      zx_value match = scene_find(nested, name);
      if (!u_is_null(match)) {
        return match;
      }
    }
  }
  return zxv_null();
}

static int scroll_handle_hit(zx_value self, float x, float y);

static zx_value scene_hit(zx_value self, float x, float y, int touch) {
  if (zxv_truth(u_get(self, "_clip")) &&
      ((touch && zxv_equal(u_get(self, "touchable"), u_get(self, "disabled"))) ||
       x < 0 || x >= u_num(self, "_width") || y < 0 || y >= u_num(self, "_height"))) {
    return zxv_null();
  }
  if (touch && !u_is_undefined(u_get(self, "dragAxis")) &&
      zxv_truth(u_get(self, "visible")) &&
      zxv_equal(u_get(self, "touchable"), u_get(self, "enabled")) &&
      scroll_handle_hit(self, x, y)) {
    return self;
  }
  if (!u_is_null(u_get(self, "children")) && u_is_function(u_get(self, "validate"))) {
    zxv_method0(self, "validate");
  }
  if (!zxv_truth(u_get(self, "visible"))) {
    return zxv_null();
  }
  zx_value mode = u_get(self, "touchable"), children = u_get(self, "children");
  if (touch && zxv_equal(mode, u_get(self, "disabled"))) {
    return zxv_null();
  }
  if (!u_is_null(children)) {
    for (int i = (int)u_num(children, "size") - 1; i >= 0; i--) {
      zx_value child = scene_child(children, i);
      zx_value point = zxv_record("x", zxv_number(x), "y", zxv_number(y));
      scene_transform(child, point, 1);
      zx_value match = zxv_method3(child, "hit", u_get(point, "x"), u_get(point, "y"),
                                   zxv_boolean(touch));
      if (!u_is_null(match)) {
        return match;
      }
    }
  }
  if (touch && !zxv_equal(mode, u_get(self, "enabled"))) {
    return zxv_null();
  }
  return x >= 0 && x < u_num(self, "_width") && y >= 0 && y < u_num(self, "_height")
             ? self
             : zxv_null();
}

/* Stage.debug is shared by all stages, even when no actors are on stage. */
static zx_value scene_stage_type;

static void scene_enable_debug(int enabled) {
  if (enabled) {
    u_set(scene_stage_type, "debug", zxv_boolean(1));
  }
}

static void scene_debug(zx_value self, zx_value enabled, int recursive) {
  u_set(self, "debugEnabled", enabled);
  scene_enable_debug(zxv_truth(enabled));
  zx_value children = u_get(self, "children");
  if (recursive && !u_is_null(children)) {
    int n = u_num(children, "size");
    for (int i = 0; i < n; i++) {
      zxv_method2(scene_child(children, i), "setDebug", enabled, zxv_boolean(1));
    }
  }
}

static zx_value scene_text(zx_value self, zx_value indent) {
  zx_value name = u_get(self, "name"), children = u_get(self, "children");
  if (u_is_null(name)) {
    name = scene_class(self, NULL);
  }
  if (!u_is_null(children)) {
    int n = u_num(children, "size");
    zx_value next = zxv_concat(indent, zxv_string("|  "));
    for (int i = 0; i < n; i++) {
      name = zxv_concat(name, next);
      zx_value child = scene_child(children, i);
      name = zxv_concat(name, u_is_null(u_get(child, "children"))
                                  ? zxv_method0(child, "toString")
                                  : scene_text(child, next));
    }
  }
  return name;
}

enum {
  SG_ADD,
  SG_AT,
  SG_BEFORE,
  SG_AFTER,
  SG_REMOVE,
  SG_REMOVE_AT,
  SG_CLEAR,
  SG_FIND,
  SG_SWAP,
  SG_CHILD,
  SG_HAS
};

static void scene_children_changed(zx_value self) {
  if (hook_replaced(self, group_hooks, HOOK_CHILDREN)) {
    hook_call(self, group_hooks, HOOK_CHILDREN, zxv_array());
  }
}

static zx_value scene_children(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), children = u_get(self, "children");
  zx_value a = u_at(args, 0), b = u_at(args, 1);
  int op = u_int(binding, 1), n = u_num(children, "size");
  if (op <= SG_AFTER) {
    zx_value child = scene_actor_ref(op == SG_ADD ? a : b);
    if (u_is_null(child)) {
      contract_error("NullPointerException");
    }
    zx_value old = u_get(child, "parent");
    if (zxv_equal(old, self)) {
      return zxv_undefined();
    }
    if (!u_is_null(old)) {
      zxv_method2(old, "removeActor", child, zxv_boolean(0));
    }
    int index = n;
    if (op == SG_AT) {
      index = u_int(args, 0);
    }
    if (op == SG_BEFORE || op == SG_AFTER) {
      index = scene_index(children, a);
      if (op == SG_AFTER) {
        index = index < 0 ? n : index + 1;
      }
    }
    if (index < 0) {
      contract_error("ArrayIndexOutOfBoundsException");
    } else if (index >= n) {
      zxv_method1(children, "add", child);
    } else {
      zxv_method2(children, "insert", zxv_number(index), child);
    }
    scene_adopt(child, self);
    scene_attach(child, u_get(self, "stage"));
    scene_children_changed(self);
  } else if (op == SG_REMOVE) {
    int index = scene_index(children, a);
    if (index >= 0) {
      scene_detach(self, children, index, args);
      scene_children_changed(self);
    }
    return zxv_boolean(index >= 0);
  } else if (op == SG_REMOVE_AT) {
    zx_value child = scene_detach(self, children, u_int(args, 0), args);
    scene_children_changed(self);
    return child;
  } else if (op == SG_CLEAR) {
    zx_value stage = u_get(self, "stage");
    for (int i = 0; i < n; i++) {
      zx_value child = scene_child(children, i);
      if (!u_is_null(stage) && (!zxv_length(args) || zxv_truth(a))) {
        zxv_method1(stage, "unfocus", child);
      }
      scene_attach(child, zxv_null());
      scene_adopt(child, zxv_null());
    }
    zxv_method0(children, "clear");
    scene_children_changed(self);
  } else if (op == SG_FIND) {
    return scene_find(children, a);
  } else if (op == SG_SWAP) {
    int indices = zxv_value_type(a) == ZXV_NUMBER;
    int i = indices ? u_int(args, 0) : scene_index(children, a);
    int j = indices ? u_int(args, 1) : scene_index(children, b);
    if (i < 0 || j < 0 || i >= n || j >= n) {
      return zxv_boolean(0);
    }
    zxv_method2(children, "swap", zxv_number(i), zxv_number(j));
    return zxv_boolean(1);
  } else if (op == SG_CHILD) {
    return scene_child(children, u_int(args, 0));
  } else if (op == SG_HAS) {
    return zxv_boolean(n > 0);
  }
  return zxv_undefined();
}

enum {
  SA_PARENT,
  SA_DESCENDANT,
  SA_ASCENDANT,
  SA_VISIBLE,
  SA_ANCESTORS,
  SA_TOUCH,
  SA_HIT,
  SA_TEXT,
  SA_SET_DEBUG,
  SA_DEBUG,
  SA_ALL,
  SA_REMOVE,
  SA_Z,
  SA_SET_Z,
  SA_FRONT,
  SA_BACK
};

static zx_value scene_actor_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0), parent = u_get(self, "parent");
  int op = u_int(binding, 1);
  if (op == SA_PARENT) {
    return zxv_boolean(!u_is_null(parent));
  }
  if (op == SA_DESCENDANT || op == SA_ASCENDANT) {
    if (u_is_null(a)) {
      gdx_raise("IllegalArgumentException", "actor cannot be null.", 0, 0, 0);
    }
    a = scene_actor_ref(a);
    zx_value p = op == SA_DESCENDANT ? self : a, match = op == SA_DESCENDANT ? a : self;
    while (!u_is_null(p)) {
      if (zxv_equal(p, match)) {
        return zxv_boolean(1);
      }
      p = u_get(p, "parent");
    }
    return zxv_boolean(0);
  }
  if (op == SA_VISIBLE || op == SA_ANCESTORS) {
    zx_value p = self;
    while (!u_is_null(p)) {
      if (!zxv_truth(u_get(p, "visible"))) {
        return zxv_boolean(0);
      }
      p = u_get(p, "parent");
    }
    return zxv_boolean(1);
  }
  if (op == SA_TOUCH) {
    return zxv_boolean(zxv_equal(u_get(self, "touchable"), u_get(self, "enabled")));
  }
  if (op == SA_HIT) {
    return scene_hit(self, u_at_number(args, 0), u_at_number(args, 1),
                     zxv_truth(u_at(args, 2)));
  }
  if (op == SA_TEXT) {
    return scene_text(self, zxv_string("\n"));
  }
  if (op == SA_SET_DEBUG || op == SA_DEBUG || op == SA_ALL) {
    scene_debug(self, op == SA_SET_DEBUG ? a : zxv_boolean(1),
                op == SA_ALL || zxv_truth(u_at(args, 1)));
    return op == SA_SET_DEBUG ? zxv_undefined() : self;
  }
  if (op == SA_REMOVE) {
    return u_is_null(parent) ? zxv_boolean(0)
                             : zxv_method1(parent, "removeActor", self);
  }
  if (op == SA_SET_Z && u_int(args, 0) < 0) {
    gdx_raise("IllegalArgumentException", "ZIndex cannot be < 0.", 0, 0, 0);
  }
  int moved = 0;
  if (!u_is_null(parent)) {
    zx_value children = u_get(parent, "children");
    int old = scene_index(children, self), last = (int)u_num(children, "size") - 1;
    if (op == SA_Z) {
      return zxv_number(old);
    }
    int index = op == SA_FRONT ? last : op == SA_BACK ? 0 : u_int(args, 0);
    if (index > last) {
      index = last;
    }
    if (old >= 0 && old != index) {
      zxv_method1(children, "removeIndex", zxv_number(old));
      zxv_method2(children, "insert", zxv_number(index), self);
      moved = 1;
    }
  }
  if (op == SA_Z) {
    return zxv_number(-1);
  }
  return op == SA_SET_Z ? zxv_boolean(moved) : zxv_undefined();
}

static zx_value scene_actor_new(zx_value binding, zx_value args) {
  zx_value modes = u_at(binding, 0), none = zxv_null(), zero = zxv_number(0),
           one = zxv_number(1), on = zxv_boolean(1), four = zxv_number(4),
           enabled = u_get(modes, "enabled");
  zx_value color =
      zxv_call(zxv_import("./color.c", "Color"), zxv_list(one, one, one, one));
  zx_value actions = zxv_call2(zxv_import("./collections.c", "Array"), on, four);
  int group = u_int(binding, 1);
  zx_value children =
      group ? zxv_call2(zxv_import("./collections.c", "SnapshotArray"), on, four)
            : none;
  zx_value self =
      zxv_record("_width", zero, "_height", zero, "originX", zero, "originY", zero,
                 "rotation", zero, "scaleX", one, "scaleY", one, "x", zero, "y", zero,
                 "color", color, "actions", actions, "parent", none, "children",
                 children, "name", none, "userObject", none, "debugEnabled",
                 zxv_boolean(0), "visible", on, "enabled", enabled, "disabled",
                 u_get(modes, "disabled"), "touchable", enabled, "stage", none);
  scene_open(self);
  zx_value shared;
  if (gdx_class(self, "scene_actor", group, &shared)) {
    static const char *const queries[] = {
        "hasKeyboardFocus",         "hasScrollFocus",       "screenToLocalCoordinates",
        "localToScreenCoordinates", "isTouchFocusListener", "isTouchFocusTarget"};
    static const char *const methods[] = {
        "hasParent",        "isDescendantOf", "isAscendantOf", "ascendantsVisible",
        "ancestorsVisible", "isTouchable",    "hit",           "toString",
        "setDebug",         "debug",          "debugAll",      "remove",
        "getZIndex",        "setZIndex",      "toFront",       "toBack"};
    scene_geometry_share(shared);
    scene_ticks_share(shared);
    scene_dispatch_share(shared);
    gdx_identify(shared, SCENE_BASE "Actor");
    gdx_share_self(shared, "__sceneActor", scene_identity);
    gdx_share_self(shared, "drawDebug", actor_draw_debug);
    gdx_share_self(shared, "firstAscendant", actor_first_ascendant);
    for (int i = 0; i < 6; i++) {
      gdx_share(shared, queries[i], scene_stage_query, i, 0);
    }
    if (group) {
      gdx_share_self(shared, "draw", group_draw);
    } else {
      gdx_share_self(shared, "draw", actor_draw);
    }
    gdx_share(shared, "clipBegin", scene_clip, 0, 0);
    gdx_share(shared, "clipEnd", scene_clip, 1, 0);
    for (int i = 0; i < 16; i++) {
      if (i != SA_ALL || group) {
        gdx_share(shared, methods[i], scene_actor_method, i, 0);
      }
    }
    hook_share(shared, actor_hooks);
    scene_share_property(shared, "touchable", "getTouchable", "setTouchable", 5);
    scene_share_property(shared, "name", "getName", "setName", 5);
    scene_share_property(shared, "userObject", "getUserObject", "setUserObject", 5);
    scene_share_property(shared, "visible", "isVisible", "setVisible", 4);
    scene_share_read(shared, "debugEnabled", "getDebug");
    scene_share_read(shared, "parent", "getParent");
    scene_share_read(shared, "stage", "getStage");
    if (group) {
      gdx_identify(shared, SCENE_BASE "Group");
      gdx_implement(shared, SCENE_BASE "utils.Cullable");
      scene_share_property(shared, "transform", "isTransform", "setTransform", 4);
      scene_share_property(shared, "cullingArea", "getCullingArea", "setCullingArea",
                           5);
      scene_share_read(shared, "children", "getChildren");
      hook_share(shared, group_hooks);
      static const char *const edits[] = {
          "addActor",    "addActorAt",    "addActorBefore", "addActorAfter",
          "removeActor", "removeActorAt", "clearChildren",  "findActor",
          "swapActor",   "getChild",      "hasChildren"};
      for (int i = 0; i < 11; i++) {
        gdx_share(shared, edits[i], scene_children, i, 0);
      }
      gdx_share(shared, "localToDescendantCoordinates", scene_coordinates, SC_DESCEND,
                0);
    }
  }

  if (group) {
    u_set(self, "transform", on);
    u_set(self, "cullingArea", none);
  }
  return self;
}
#endif
