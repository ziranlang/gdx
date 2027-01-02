#ifndef GDX_SCENE_BUTTON_H
#define GDX_SCENE_BUTTON_H
#include "scene_button_group.h"

static zx_value button_check(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), old = zxv_truth(u_get(self, "_checked"));
  int next = op ? !old : zxv_truth(u_at(args, 0));
  if (old == next || (op == 2 && zxv_truth(u_get(self, "_disabled")))) {
    return zxv_undefined();
  }
  if (!button_allowed(u_get(self, "_buttonGroup"), self, next)) {
    return zxv_undefined();
  }
  u_set(self, "_checked", zxv_boolean(next));
  if ((op == 2 || zxv_truth(u_get(self, "_events"))) && zxv_truth(scene_change(self))) {
    u_set(self, "_checked", zxv_boolean(old));
  }
  return zxv_undefined();
}

static zx_value button_drawable(zx_value self, zx_value style, int image) {
  int checked = zxv_truth(u_get(self, "_checked")),
      over = zxv_truth(zxv_method0(self, "isOver"));
  zx_value result = zxv_null();
  if (zxv_truth(u_get(self, "_disabled"))) {
    result = u_get(style, image ? "imageDisabled" : "disabled");
  }
  if (u_is_null(result) && zxv_truth(zxv_method0(self, "isPressed"))) {
    if (checked) {
      result = u_get(style, image ? "imageCheckedDown" : "checkedDown");
    }
    if (u_is_null(result)) {
      result = u_get(style, image ? "imageDown" : "down");
    }
  }
  if (u_is_null(result) && over) {
    result = checked ? u_get(style, image ? "imageCheckedOver" : "checkedOver")
                     : u_get(style, image ? "imageOver" : "over");
  }
  int focused = !image && zxv_truth(zxv_method0(self, "hasKeyboardFocus"));
  if (u_is_null(result) && checked) {
    if (focused) {
      result = u_get(style, "checkedFocused");
    }
    if (u_is_null(result)) {
      result = u_get(style, image ? "imageChecked" : "checked");
    }
    if (u_is_null(result) && over) {
      result = u_get(style, image ? "imageOver" : "over");
    }
  }
  if (u_is_null(result) && focused) {
    result = u_get(style, "focused");
  }
  return u_is_null(result) ? u_get(style, image ? "imageUp" : "up") : result;
}

static zx_value button_style(zx_value self, zx_value args) {
  zx_value style = u_at(args, 0);
  if (u_is_null(style)) {
    bar_invalid(zxv_string("style cannot be null."));
  }
  u_set(self, "_style", style);
  zxv_method1(self, "setBackground", zxv_method0(self, "getBackgroundDrawable"));
  return zxv_undefined();
}

static zx_value button_background(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  return button_drawable(self, u_get(self, "_style"), 0);
}

static zx_value button_dimension(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), style = u_get(self, "_style");
  if (u_is_null(style)) {
    contract_error("NullPointerException");
  }
  int vertical = u_int(binding, 1);
  float result =
      u_value_number(table_dimension(zxv_list(self, zxv_number(2 + vertical)), args));
  static const char *const states[] = {"up", "down", "checked"};
  for (int i = 0; i < 3; i++) {
    zx_value d = u_get(style, states[i]);
    if (!u_is_null(d)) {
      result = fmax(result, u_value_number(vertical ? zxv_method0(d, "getMinHeight")
                                                    : zxv_method0(d, "getMinWidth")));
    }
  }
  return zxv_number(result);
}

/* The style comes from a skin, or the arguments are its drawables. */
static zx_value button_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  int n = zxv_length(args);
  zx_value first = u_at(args, 0), style = first;
  if (is_skin(first)) {
    zxv_method1(self, "setSkin", first);
    style = skin_style(args, 0, SCENE_BASE "ui.Button.ButtonStyle", "default");
  } else if (n >= 2 && u_is_function(u_get(first, "__sceneActor"))) {
    zxv_method1(self, "add", first);
    if (is_skin(u_at(args, 1)) && !u_is_undefined(u_at(args, 2))) {
      zxv_method1(self, "setSkin", u_at(args, 1));
    }
    style = skin_style(args, 1, SCENE_BASE "ui.Button.ButtonStyle", "default");
  } else if (n > 1 || u_is_null(first) || u_is_function(u_get(first, "getMinWidth"))) {
    style = zxv_call0(zxv_import("./records.c", "ButtonStyle"));
    u_set(style, "up", first);
    if (n > 1) {
      u_set(style, "down", u_at(args, 1));
    }
    if (n > 2) {
      u_set(style, "checked", u_at(args, 2));
    }
  }
  zxv_method1(self, "setStyle", style);
  scene_fit(self);
  return zxv_undefined();
}

static zx_value button_new(zx_value binding, zx_value args) {
  zx_value self = zxv_call0(u_at(binding, 0)), click = zxv_call0(u_at(binding, 1));
  zx_value methods;
  if (gdx_class(self, "button", 0, &methods)) {
    static const char *const sizes[] = {"getPrefWidth", "getPrefHeight", "getMinWidth",
                                        "getMinHeight"};
    gdx_share(methods, "setChecked", button_check, 0, 0);
    gdx_share(methods, "toggle", button_check, 1, 0);
    gdx_share_self(methods, "setStyle", button_style);
    gdx_share_self(methods, "draw", button_draw);
    for (int i = 0; i < 4; i++) {
      gdx_share(methods, sizes[i], button_dimension, i % 2, 0);
    }
    gdx_implement(methods, SCENE_BASE "ui.Styleable");
    gdx_implement(methods, SCENE_BASE "utils.Disableable");
    scene_share_read(methods, "_click", "getClickListener");
    scene_share_read(methods, "_buttonGroup", "getButtonGroup");
    scene_share_read(methods, "_style", "getStyle");
    scene_share_read(methods, "_checked", "isChecked");
    scene_share_property(methods, "_disabled", "isDisabled", "setDisabled", 4);
    scene_share_property(methods, "_events", "getProgrammaticChangeEvents",
                         "setProgrammaticChangeEvents", 4);
    hook_share(methods, button_hooks);
    gdx_identify(methods, SCENE_BASE "ui.Button");
  }
  u_set(self, "touchable", u_get(self, "enabled"));
  u_set(self, "_checked", zxv_boolean(0));
  u_set(self, "_disabled", zxv_boolean(0));
  u_set(self, "_events", zxv_boolean(1));
  u_set(self, "_style", zxv_null());
  u_set(self, "_buttonGroup", zxv_null());
  u_set(self, "_click", click);

  u_set(click, "clicked", u_bind(button_check, self, 2, 0));
  u_set(self, "isPressed", u_get(click, "isVisualPressed"));
  u_set(self, "isOver", u_get(click, "isOver"));
  zxv_method1(self, "addListener", click);

  if (zxv_length(args)) {
    u_set(self, "_given", args);
    scene_start(self, zxv_bind(button_begin, self));
  }

  return self;
}
#endif
