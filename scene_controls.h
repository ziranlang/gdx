#ifndef GDX_SCENE_CONTROLS_H
#define GDX_SCENE_CONTROLS_H
#include "float_text.h"

/* Child layout may resize actors, so stack dimensions must be measured
 * before placing children and retained until the next invalidation. */
static const char *stack_dimensions[] = {"getMinWidth",  "getMinHeight",
                                         "getPrefWidth", "getPrefHeight",
                                         "getMaxWidth",  "getMaxHeight"};

static void stack_measure(zx_value self) {
  if (!zxv_truth(u_get(self, "_measure"))) {
    return;
  }
  u_set(self, "_measure", zxv_boolean(0));
  float sizes[6] = {0};
  zx_value children = u_get(self, "children");
  int n = u_num(children, "size");
  for (int j = 0; j < n; j++) {
    zx_value child = scene_child(children, j);
    int layout = u_is_function(u_get(child, "getPrefWidth"));
    for (int i = 0; i < 6; i++) {
      float size =
          layout   ? zxv_as_number(gdx_invoke(child, stack_dimensions[i], zxv_array()))
          : i >= 4 ? 0
                   : u_num(child, i % 2 ? "_height" : "_width");
      if (i < 4 ? size > sizes[i] : size > 0 && (!sizes[i] || sizes[i] > size)) {
        sizes[i] = size;
      }
    }
  }
  zx_value cache = zxv_array();
  for (int i = 0; i < 6; i++) {
    u_push(cache, zxv_number(sizes[i]));
  }
  u_set(self, "_dimensions", cache);
}

static zx_value stack_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == 6) {
    u_set(self, "dirtyLayout", zxv_boolean(1));
    u_set(self, "_measure", zxv_boolean(1));
    return zxv_undefined();
  }
  stack_measure(self);
  if (op < 6) {
    return u_at(u_get(self, "_dimensions"), op);
  }
  zx_value children = u_get(self, "children");
  int n = u_num(children, "size");
  float w = u_num(self, "_width"), h = u_num(self, "_height");
  for (int i = 0; i < n; i++) {
    scene_place_child(scene_child(children, i), 0, 0, w, h, 0);
  }
  return zxv_undefined();
}

static zx_value stack_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(binding, args);
  zx_value methods;
  if (gdx_class(self, "stack", 0, &methods)) {
    for (int i = 0; i < 6; i++) {
      gdx_share(methods, stack_dimensions[i], stack_method, i, 0);
    }
    gdx_share_again(methods, "add", "addActor");
    gdx_share(methods, "invalidate", stack_method, 6, 0);
    gdx_share(methods, "layout", stack_method, 7, 0);
    gdx_identify(methods, SCENE_BASE "ui.Stack");
  }

  zxv_method1(self, "setTransform", zxv_boolean(0));
  zxv_method2(self, "setSize", zxv_number(150), zxv_number(150));
  zxv_method1(self, "setTouchable", u_get(u_at(binding, 0), "childrenOnly"));

  return self;
}

static void bar_invalid(zx_value message) {
  zxv_throw(
      zxv_record("name", zxv_string("IllegalArgumentException"), "message", message));
}

static float bar_visual(zx_value self) {
  float remaining = u_num(self, "_remaining"), value = u_num(self, "_value");
  if (remaining <= 0) {
    return value;
  }
  float from = u_num(self, "_from"), duration = u_num(self, "_duration");
  float t = zxv_as_number(zxv_method1(u_get(self, "_animation"), "apply",
                                      zxv_number(1 - remaining / duration)));
  return from + (value - from) * t;
}

/* Arguments of both are the bar and a value. */
static zx_value bar_rounded(zx_value unused, zx_value args) {
  float step = u_num(hook_self(args), "_step"), value = u_at_number(args, 1);
  return zxv_number((float)(floor((double)(value / step) + .5) * step));
}

static zx_value bar_clamped(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  float min = u_num(self, "_min"), max = u_num(self, "_max"),
        value = u_at_number(args, 1);
  return zxv_number(value < min ? min : value > max ? max : value);
}

static zx_value bar_value(zx_value self, float value) {
  value = u_value_number(
      zxv_method1(self, "clamp", zxv_method1(self, "round", zxv_number(value))));
  float old = u_num(self, "_value");
  if (old == value) {
    return zxv_boolean(0);
  }
  float visual = bar_visual(self);
  u_number(self, "_value", value);
  if (zxv_truth(u_get(self, "_events"))) {
    if (zxv_truth(scene_change(self))) {
      u_number(self, "_value", old);
      return zxv_boolean(0);
    }
  }
  if (u_num(self, "_duration") > 0) {
    u_number(self, "_from", visual);
    u_set(self, "_remaining", u_get(self, "_duration"));
  }
  return zxv_boolean(1);
}

static void bar_bounds_error(float min, float max, int init) {
  zx_value message = zxv_concat(
      zxv_string(init ? "max must be > min. min,max: " : "min must be <= max: "),
      gdx_float_text(min));
  bar_invalid(zxv_concat(zxv_concat(message, zxv_string(init ? ", " : " <= ")),
                         gdx_float_text(max)));
}

enum {
  BAR_PREF_W,
  BAR_PREF_H,
  BAR_STYLE,
  BAR_VALUE,
  BAR_RANGE,
  BAR_STEP,
  BAR_VISUAL,
  BAR_PERCENT,
  BAR_VISUAL_PERCENT,
  BAR_ACT,
  BAR_ANIM,
  BAR_FINISH,
  BAR_INTERPOLATE,
  BAR_CURVE,
  BAR_DURATION
};

static zx_value bar_background(zx_value self) {
  zx_value style = u_get(self, "_style");
  if (zxv_truth(u_get(self, "_disabled")) &&
      !u_is_null(u_get(style, "disabledBackground"))) {
    return u_get(style, "disabledBackground");
  }
  if (!u_is_undefined(u_get(self, "_draggingPointer"))) {
    if (u_num(self, "_draggingPointer") != -1 &&
        !u_is_null(u_get(style, "backgroundDown"))) {
      return u_get(style, "backgroundDown");
    }
    if (zxv_truth(u_get(self, "_mouseOver")) &&
        !u_is_null(u_get(style, "backgroundOver"))) {
      return u_get(style, "backgroundOver");
    }
  }
  return u_get(style, "background");
}

static zx_value bar_get_background(zx_value unused, zx_value args) {
  return bar_background(hook_self(args));
}

static zx_value bar_operation(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0);
  int op = u_int(binding, 1);
  switch (op) {
  case BAR_PREF_W:
  case BAR_PREF_H: {
    int vertical = zxv_truth(u_get(self, "_vertical"));
    if (vertical == op) {
      return zxv_number(140);
    }
    zx_value bg = zxv_method0(self, "getBackgroundDrawable"),
             knob = u_get(u_get(self, "_style"), "knob");
    const char *method = op == BAR_PREF_W ? "getMinWidth" : "getMinHeight";
    float size = u_is_null(bg) ? 0 : zxv_as_number(gdx_invoke(bg, method, zxv_array()));
    float other =
        u_is_null(knob) ? 0 : zxv_as_number(gdx_invoke(knob, method, zxv_array()));
    return zxv_number(fmaxf(size, other));
  }
  case BAR_STYLE:
    if (u_is_null(a)) {
      bar_invalid(zxv_string("style cannot be null."));
      break;
    }
    u_set(self, "_style", a);
    zxv_method0(self, "invalidateHierarchy");
    break;
  case BAR_VALUE:
    return bar_value(self, u_at_number(args, 0));
  case BAR_RANGE: {
    float min = u_at_number(args, 0), max = u_at_number(args, 1),
          value = u_num(self, "_value");
    if (min > max) {
      bar_bounds_error(min, max, 0);
      break;
    }
    u_number(self, "_min", min);
    u_number(self, "_max", max);
    if (value < min) {
      bar_value(self, min);
    } else if (value > max) {
      bar_value(self, max);
    }
    break;
  }
  case BAR_STEP: {
    float step = u_at_number(args, 0);
    if (step <= 0) {
      bar_invalid(zxv_concat(zxv_string("steps must be > 0: "), gdx_float_text(step)));
    } else {
      u_number(self, "_step", step);
    }
    break;
  }
  case BAR_VISUAL:
    return zxv_number(bar_visual(self));
  case BAR_PERCENT:
  case BAR_VISUAL_PERCENT: {
    float min = u_num(self, "_min"), max = u_num(self, "_max");
    if (min == max) {
      return zxv_number(0);
    }
    float value = op == BAR_PERCENT ? u_num(self, "_value") : bar_visual(self);
    zx_value t = zxv_number((value - min) / (max - min));
    return op == BAR_PERCENT ? t : zxv_method1(u_get(self, "_curve"), "apply", t);
  }
  case BAR_ACT: {
    gdx_invoke(self, "_actorAct", args);
    float remaining = u_num(self, "_remaining");
    if (remaining > 0) {
      u_number(self, "_remaining", remaining - (float)u_at_number(args, 0));
      scene_animate(self);
    }
    break;
  }
  case BAR_ANIM:
    return zxv_boolean(u_num(self, "_remaining") > 0);
  case BAR_FINISH:
    u_number(self, "_remaining", 0);
    break;
  case BAR_INTERPOLATE:
    if (u_is_null(a)) {
      bar_invalid(zxv_string("animateInterpolation cannot be null."));
    } else {
      u_set(self, "_animation", a);
    }
    break;
  case BAR_CURVE:
    u_set(self, "_curve", a);
    break;
  case BAR_DURATION:
    u_number(self, "_duration", (float)u_at_number(args, 0));
    break;
  }
  return zxv_undefined();
}

/* Arguments are the limits, the step, the direction and a style or a skin. */
static zx_value bar_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  float min = u_at_number(args, 0), max = u_at_number(args, 1),
        step = u_at_number(args, 2);
  int slider = !u_is_undefined(u_get(self, "_draggingPointer"));
  zx_value style =
      skin_style(args, 4,
                 slider ? SCENE_BASE "ui.Slider.SliderStyle"
                        : SCENE_BASE "ui.ProgressBar.ProgressBarStyle",
                 zxv_truth(u_at(args, 3)) ? "default-vertical" : "default-horizontal");
  if (min > max) {
    bar_bounds_error(min, max, 1);
  }
  if (step <= 0) {
    bar_invalid(zxv_concat(zxv_string("stepSize must be > 0: "), gdx_float_text(step)));
  }
  zxv_method1(self, "setStyle", style);
  scene_fit(self);
  return zxv_undefined();
}

static zx_value bar_make(zx_value binding, zx_value args, int slider) {
  float min = u_at_number(args, 0), max = u_at_number(args, 1),
        step = u_at_number(args, 2);
  zx_value self = widget_new(binding, zxv_array()),
           linear = u_get(zxv_import("./math.c", "Interpolation"), "linear");
  zx_value methods;
  if (gdx_class(self, "bar", 0, &methods)) {
    static const char *const ops[] = {"getPrefWidth",
                                      "getPrefHeight",
                                      "setStyle",
                                      "setValue",
                                      "setRange",
                                      "setStepSize",
                                      "getVisualValue",
                                      "getPercent",
                                      "getVisualPercent",
                                      "act",
                                      "isAnimating",
                                      "updateVisualValue",
                                      "setAnimateInterpolation",
                                      "setVisualInterpolation",
                                      "setAnimateDuration"};
    gdx_share_again(methods, "_actorAct", "act");
    gdx_share_self(methods, "draw", bar_draw);
    for (int i = 0; i < u_count(ops); i++) {
      gdx_share(methods, ops[i], bar_operation, i, 0);
    }
    gdx_implement(methods, SCENE_BASE "ui.Styleable");
    gdx_implement(methods, SCENE_BASE "utils.Disableable");
    gdx_identify(methods, SCENE_BASE "ui.ProgressBar");
    scene_share_set(methods, "_round", "setRound", 4);
    scene_share_read(methods, "_style", "getStyle");
    scene_share_read(methods, "_min", "getMinValue");
    scene_share_read(methods, "_max", "getMaxValue");
    scene_share_read(methods, "_step", "getStepSize");
    scene_share_read(methods, "_value", "getValue");
    scene_share_read(methods, "_vertical", "isVertical");
    scene_share_property(methods, "_events", "getProgrammaticChangeEvents",
                         "setProgrammaticChangeEvents", 4);
    scene_share_property(methods, "_disabled", "isDisabled", "setDisabled", 4);
    hook_share(methods, bar_hooks);
  }

  u_set(self, "_curve", linear);
  u_set(self, "_animation", linear);
  u_set(self, "_vertical", u_at(args, 3));
  u_set(self, "_events", zxv_boolean(1));
  u_set(self, "_disabled", zxv_boolean(0));
  u_set(self, "_round", zxv_boolean(1));

  u_number(self, "_min", min);
  u_number(self, "_max", max);
  u_number(self, "_step", step);
  u_number(self, "_value", min);
  u_number(self, "_duration", 0);
  u_number(self, "_remaining", 0);

  u_number(self, "_position", 0);

  if (slider) {
    u_number(self, "_draggingPointer", -1);
    u_set(self, "_mouseOver", zxv_boolean(0));
  }

  u_set(self, "_given", args);
  scene_start(self, zxv_bind(bar_begin, self));
  return self;
}

static zx_value bar_new(zx_value binding, zx_value args) {
  return bar_make(binding, args, 0);
}
#endif
