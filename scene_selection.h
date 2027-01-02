#ifndef GDX_SCENE_SELECTION_H
#define GDX_SCENE_SELECTION_H

static zx_value selection_fire(zx_value self, zx_value args) {
  zx_value actor = u_get(self, "actor");
  if (u_is_null(actor)) {
    return zxv_boolean(0);
  }
  return scene_change(actor);
}

enum {
  SEL_SIZE,
  SEL_EMPTY,
  SEL_PRESENT,
  SEL_FIRST,
  SEL_LAST,
  SEL_CONTAINS,
  SEL_ARRAY,
  SEL_ACTOR,
  SEL_ADD,
  SEL_REMOVE,
  SEL_SET,
  SEL_CLEAR,
  SEL_CHOOSE,
  SEL_ADD_ALL,
  SEL_REMOVE_ALL,
  SEL_SET_ALL
};

static void selection_item(zx_value item) {
  if (u_is_null(item)) {
    bar_invalid(zxv_string("item cannot be null."));
  }
}

static int ui_is_mac, ui_is_mobile;

static int selection_modifier(int left, int right) {
  zx_value input = u_get(zxv_import("./game.c", "Gdx"), "input");
  if (u_is_null(input) || !u_is_function(u_get(input, "isKeyPressed"))) {
    contract_error("NullPointerException");
  }
  if (ui_is_mac && left == 129) {
    return zxv_truth(zxv_method1(input, "isKeyPressed", zxv_number(63)));
  }
  return zxv_truth(zxv_method1(input, "isKeyPressed", zxv_number(left))) ||
         zxv_truth(zxv_method1(input, "isKeyPressed", zxv_number(right)));
}

static zx_value ui_input_query(zx_value binding, zx_value args) {
  int code = u_int(binding, 1);
  if (zxv_length(args)) {
    int actual = u_int(args, 0);
    if (ui_is_mac && code == 129) {
      return zxv_boolean(actual == 63);
    }
    return zxv_boolean(actual == code || (code >= 57 && actual == code + 1));
  }
  if (code >= 57) {
    return zxv_boolean(selection_modifier(code, code + 1));
  }
  zx_value input = u_get(zxv_import("./game.c", "Gdx"), "input");
  if (u_is_null(input)) {
    contract_error("NullPointerException");
  }
  return zxv_method1(input, "isButtonPressed", zxv_number(code));
}

static zx_value ui_utils(void) {
  zx_value utils = zxv_object();
  zx_value platform = zxv_call0(zxv_native("process.platform"));
  ui_is_mac = u_is(platform, "darwin");
  ui_is_mobile = u_is(platform, "android") || u_is(platform, "ios");
  u_set(utils, "isMac", zxv_boolean(ui_is_mac));
  u_set(utils, "isLinux", zxv_boolean(u_is(platform, "linux")));
  u_set(utils, "isWindows", zxv_boolean(u_is(platform, "win32")));
  u_set(utils, "isAndroid", zxv_boolean(u_is(platform, "android")));
  u_set(utils, "isIos", zxv_boolean(u_is(platform, "ios")));
  static const char *const names[] = {"left", "right", "middle",
                                      "alt",  "shift", "ctrl"};
  static const int codes[] = {0, 1, 2, 57, 59, 129};
  for (int i = 0; i < 6; i++) {
    u_set(utils, names[i], u_bind(ui_input_query, zxv_null(), codes[i], 0));
  }
  return utils;
}

/* An array range starts again after any change. A tree keeps its range anchor
 * until the selection is empty or a single node remains. */
static zx_value selection_changed(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  int n = u_num(u_get(self, "selected"), "size");
  if (n == 0 || !zxv_truth(u_get(self, "keepsRange"))) {
    u_set(self, "rangeStart", zxv_null());
  } else if (n == 1) {
    u_set(self, "rangeStart", zxv_method0(u_get(self, "selected"), "first"));
  }
  return zxv_undefined();
}

static zx_value selection_mutate(zx_value self, int op, zx_value item) {
  zx_value set = u_get(self, "selected"), last = item;
  int n = u_num(set, "size"),
      notify = op == SEL_CHOOSE || zxv_truth(u_get(self, "events"));
  if (op < SEL_ADD_ALL && op != SEL_CLEAR) {
    selection_item(item);
  }
  if (op == SEL_ADD || op == SEL_REMOVE) {
    if (!zxv_truth(gdx_invoke(set, op == SEL_ADD ? "add" : "remove", zxv_list(item)))) {
      return zxv_undefined();
    }
    /* A cancelled single removal appends the item again. Bulk changes restore
     * the previous iteration order from the snapshot below. */
    if (notify && zxv_truth(zxv_method0(self, "fireChangeEvent"))) {
      gdx_invoke(set, op == SEL_ADD ? "remove" : "add", zxv_list(item));
    } else {
      u_set(self, "last", op == SEL_ADD ? item : zxv_null());
      zxv_method0(self, "changed");
    }
    return zxv_undefined();
  }
  if (op == SEL_CLEAR && n == 0) {
    u_set(self, "last", zxv_null());
    return zxv_undefined();
  }
  if (op == SEL_SET && n == 1 && zxv_equal(zxv_method0(set, "first"), item)) {
    return zxv_undefined();
  }
  if (op == SEL_CHOOSE && zxv_truth(u_get(self, "disabled"))) {
    return zxv_undefined();
  }
  zx_value old = zxv_null();
  if (notify && !u_is_null(u_get(self, "actor"))) {
    old = zxv_call1(zxv_import("./collections.c", "OrderedSet"), set);
  }
  if (op == SEL_CHOOSE) {
    int toggle = zxv_truth(u_get(self, "toggle")) || selection_modifier(129, 130);
    int has = zxv_truth(zxv_method1(set, "contains", item));
    if (toggle && has) {
      if (n == 1 && zxv_truth(u_get(self, "required"))) {
        return zxv_undefined();
      }
      zxv_method1(set, "remove", item);
      last = zxv_null();
    } else {
      if (!toggle || !zxv_truth(u_get(self, "multiple"))) {
        if (n == 1 && has) {
          return zxv_undefined();
        }
        zxv_method0(set, "clear");
      }
      zxv_method1(set, "add", item);
    }
    u_set(self, "last", last);
  } else if (op == SEL_SET || op == SEL_CLEAR) {
    zxv_method0(set, "clear");
    if (op == SEL_SET) {
      zxv_method1(set, "add", item);
    } else {
      last = zxv_null();
    }
  } else {
    if (op == SEL_SET_ALL) {
      u_set(self, "last", zxv_null());
      zxv_method0(set, "clear");
    }
    int changed = 0, count = u_num(item, "size");
    for (int i = 0; i < count; i++) {
      zx_value value = zxv_method1(item, "get", zxv_number(i));
      selection_item(value);
      if (zxv_truth(gdx_invoke(set, op == SEL_REMOVE_ALL ? "remove" : "add",
                               zxv_list(value)))) {
        changed = 1;
      }
    }
    if (!changed) {
      return zxv_undefined();
    }
    last = op == SEL_REMOVE_ALL ? zxv_null() : zxv_method0(item, "peek");
  }
  if (notify && zxv_truth(zxv_method0(self, "fireChangeEvent"))) {
    zxv_method0(set, "clear");
    zxv_method1(set, "addAll", old);
  } else {
    u_set(self, "last", last);
    zxv_method0(self, "changed");
  }
  return zxv_undefined();
}

static zx_value selection_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), set = u_get(self, "selected"), item = u_at(args, 0);
  int op = u_int(binding, 1), n = u_num(set, "size");
  if (op == SEL_SIZE) {
    return zxv_number(n);
  }
  if (op == SEL_EMPTY || op == SEL_PRESENT) {
    return zxv_boolean(op == SEL_EMPTY ? n == 0 : n > 0);
  }
  if (op == SEL_FIRST || op == SEL_LAST) {
    if (op == SEL_LAST && !u_is_null(u_get(self, "last"))) {
      return u_get(self, "last");
    }
    if (n == 0) {
      return zxv_null();
    }
    return zxv_method0(set, "first");
  }
  if (op == SEL_CONTAINS) {
    return zxv_boolean(!u_is_null(item) &&
                       zxv_truth(zxv_method1(set, "contains", item)));
  }
  if (op == SEL_ARRAY) {
    return gdx_invoke(zxv_method0(set, "iterator"), "toArray", args);
  }
  if (op == SEL_ACTOR) {
    u_set(self, "actor", scene_actor_ref(item));
    return zxv_undefined();
  }
  return selection_mutate(self, op, item);
}

static zx_value selection_new(zx_value binding, zx_value args) {
  zx_value set = zxv_call0(zxv_import("./collections.c", "OrderedSet"));
  zx_value self =
      zxv_record("selected", set, "actor", zxv_null(), "last", zxv_null(), "disabled",
                 zxv_boolean(0), "toggle", zxv_boolean(0), "multiple", zxv_boolean(0),
                 "required", zxv_boolean(0), "events", zxv_boolean(1));
  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {
        "size",     "isEmpty", "notEmpty", "first",  "getLastSelected",
        "contains", "toArray", "setActor", "add",    "remove",
        "set",      "clear",   "choose",   "addAll", "removeAll",
        "setAll"};
    gdx_implement(shared, SCENE_BASE "utils.Disableable");
    gdx_share_self(shared, "fireChangeEvent", selection_fire);
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], selection_method, i, 0);
    }
    scene_share_property(shared, "disabled", "isDisabled", "setDisabled", 4);
    scene_share_property(shared, "toggle", "getToggle", "setToggle", 4);
    scene_share_property(shared, "multiple", "getMultiple", "setMultiple", 4);
    scene_share_property(shared, "required", "getRequired", "setRequired", 4);
    scene_share_property(shared, "events", "getProgrammaticChangeEvents",
                         "setProgrammaticChangeEvents", 4);
    scene_share_read(shared, "selected", "items");
    gdx_share_again(shared, "hasItems", "notEmpty");
    hook_share(shared, selection_hooks);
    gdx_identify(shared, SCENE_BASE "utils.Selection");
  }
  zxv_set_prototype(self, shared);

  u_set(self, "iterator", u_get(set, "iterator"));
  u_set(self, "toString", u_get(set, "toString"));

  return self;
}
#endif
