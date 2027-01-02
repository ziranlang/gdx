#ifndef GDX_SCENE_BUTTON_GROUP_H
#define GDX_SCENE_BUTTON_GROUP_H

static int button_settle(zx_value group, zx_value button, int next) {
  zx_value checked = u_get(group, "checked");
  if (!next) {
    if (u_num(checked, "size") <= u_num(group, "min")) {
      return 0;
    }
    zxv_method2(checked, "removeValue", button, zxv_boolean(1));
    return 1;
  }
  if (u_num(group, "max") != -1 && u_num(checked, "size") >= u_num(group, "max")) {
    if (!zxv_truth(u_get(group, "uncheckLast"))) {
      return 0;
    }
    /* A change listener can check another button during eviction. The upstream
       implementation bounds retries while the group's state settles. */
    for (int tries = 0;; tries++) {
      zx_value min = u_get(group, "min");
      u_number(group, "min", 0);
      zxv_method1(u_get(group, "last"), "setChecked", zxv_boolean(0));
      u_set(group, "min", min);
      if (zxv_truth(u_get(button, "_checked"))) {
        return 0;
      }
      if (u_num(checked, "size") < u_num(group, "max")) {
        break;
      }
      if (tries > 10) {
        return 0;
      }
    }
  }
  zxv_method1(checked, "add", button);
  u_set(group, "last", button);
  return 1;
}

static zx_value button_may_check(zx_value unused, zx_value args) {
  zx_value button = u_at(args, 1);
  int next = zxv_truth(u_at(args, 2));
  return zxv_boolean(zxv_truth(u_get(button, "_checked")) != next &&
                     button_settle(hook_self(args), button, next));
}

static int button_allowed(zx_value group, zx_value button, int next) {
  return u_is_null(group) || zxv_truth(hook_call(group, button_group_hooks, 0,
                                                 zxv_list(button, zxv_boolean(next))));
}

static zx_value button_members(zx_value binding, zx_value args) {
  zx_value group = u_at(binding, 0), buttons = u_get(group, "buttons"),
           checked = u_get(group, "checked");
  zx_value items = zxv_is_array(u_at(args, 0)) ? u_at(args, 0) : args;
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value b = scene_actor_ref(u_at(items, i));
    if (u_is_null(b)) {
      bar_invalid(zxv_string("button cannot be null."));
    }
    u_set(b, "_buttonGroup", zxv_null());
    if (u_int(binding, 1)) {
      zxv_method2(buttons, "removeValue", b, zxv_boolean(1));
      zxv_method2(checked, "removeValue", b, zxv_boolean(1));
    } else {
      int select = zxv_truth(u_get(b, "_checked")) ||
                   u_num(buttons, "size") < u_num(group, "min");
      zxv_method1(b, "setChecked", zxv_boolean(0));
      u_set(b, "_buttonGroup", group);
      zxv_method1(buttons, "add", b);
      zxv_method1(b, "setChecked", zxv_boolean(select));
    }
  }
  return zxv_undefined();
}

enum { BG_CLEAR, BG_UNCHECK, BG_FIRST, BG_INDEX, BG_MIN, BG_MAX, BG_LAST };

static zx_value button_group_op(zx_value binding, zx_value args) {
  zx_value group = u_at(binding, 0), buttons = u_get(group, "buttons"),
           checked = u_get(group, "checked");
  int op = u_int(binding, 1);
  if (op == BG_CLEAR) {
    zxv_method0(buttons, "clear");
    zxv_method0(checked, "clear");
  } else if (op == BG_UNCHECK) {
    zx_value min = u_get(group, "min");
    u_number(group, "min", 0);
    int count = u_num(buttons, "size");
    for (int i = 0; i < count; i++) {
      zxv_method1(zxv_method1(buttons, "get", zxv_number(i)), "setChecked",
                  zxv_boolean(0));
    }
    u_set(group, "min", min);
  } else if (op == BG_FIRST || op == BG_INDEX) {
    if (!u_num(checked, "size")) {
      return op == BG_FIRST ? zxv_null() : zxv_number(-1);
    }
    zx_value first = zxv_method0(checked, "first");
    return op == BG_FIRST ? first
                          : zxv_method2(buttons, "indexOf", first, zxv_boolean(1));
  } else if (op == BG_MIN) {
    u_number(group, "min", u_int(args, 0));
  } else if (op == BG_MAX) {
    int value = u_int(args, 0);
    u_number(group, "max", value ? value : -1);
  } else {
    u_set(group, "uncheckLast", u_at(args, 0));
  }
  return zxv_undefined();
}

static zx_value button_group_named(zx_value group, zx_value args) {
  zx_value text = u_at(args, 0), buttons = u_get(group, "buttons");
  if (u_is_null(text)) {
    bar_invalid(zxv_string("text cannot be null."));
  }
  for (int i = 0; i < u_num(buttons, "size"); i++) {
    zx_value b = zxv_method1(buttons, "get", zxv_number(i));
    if (zxv_truth(u_get(b, "[[java:" SCENE_BASE "ui.TextButton]]")) &&
        zxv_truth(zxv_method1(zxv_method0(b, "getLabel"), "textEquals", text))) {
      zxv_method1(b, "setChecked", zxv_boolean(1));
      break;
    }
  }
  return zxv_undefined();
}

static zx_value button_group_start(zx_value given, zx_value args) {
  zx_value group = u_at(given, 0), buttons = u_at(given, 1);
  if (zxv_length(buttons)) {
    button_members(zxv_list(group, zxv_number(0)), buttons);
  }
  u_number(group, "min", 1);
  return zxv_undefined();
}

static zx_value button_group_new(zx_value data, zx_value args) {
  zx_value array = zxv_import("./collections.c", "Array");
  zx_value group = zxv_record("buttons", zxv_call0(array), "checked",
                              zxv_call1(array, zxv_number(1)));
  u_number(group, "min", 0);
  u_number(group, "max", 1);
  u_set(group, "uncheckLast", zxv_boolean(1));
  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {
        "clear",           "uncheckAll",       "getChecked",
        "getCheckedIndex", "setMinCheckCount", "setMaxCheckCount",
        "setUncheckLast"};
    gdx_share_self(shared, "setChecked", button_group_named);
    gdx_share(shared, "add", button_members, 0, 0);
    gdx_share(shared, "remove", button_members, 1, 0);
    for (int i = 0; i <= BG_LAST; i++) {
      gdx_share(shared, methods[i], button_group_op, i, 0);
    }
    gdx_identify(shared, SCENE_BASE "ui.ButtonGroup");
    scene_share_read(shared, "buttons", "getButtons");
    scene_share_read(shared, "checked", "getAllChecked");
    hook_share(shared, button_group_hooks);
  }
  zxv_set_prototype(group, shared);

  scene_open(group);
  scene_start(group, zxv_bind(button_group_start, zxv_list(group, args)));
  return group;
}
#endif
