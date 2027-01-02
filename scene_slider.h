#ifndef GDX_SCENE_SLIDER_H
#define GDX_SCENE_SLIDER_H

static float slider_interpolate(zx_value self, float percent) {
  float min = u_num(self, "_min"), max = u_num(self, "_max");
  zx_value curve = u_get(self, "_inverse");
  if (u_is_null(curve)) {
    contract_error("NullPointerException");
  }
  float factor = zxv_as_number(zxv_method1(curve, "apply", zxv_number(percent)));
  return min + (max - min) * factor;
}

static zx_value slider_config(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == 0) {
    int reversed = zxv_is_array(first) || u_is_null(first);
    zx_value values = reversed ? first : u_at(args, 1);
    if (!reversed && !u_is_null(values) && !zxv_is_array(values)) {
      values = zxv_method1(args, "slice", zxv_number(1));
    }
    if (!u_is_null(values) && !zxv_length(values)) {
      bar_invalid(zxv_string("values cannot be empty."));
    }
    u_set(self, "_snaps", values);
    u_set(self, "_threshold", reversed ? u_at(args, 1) : first);
  } else if (op == 1) {
    u_set(self, "_inverse", first);
  } else if (op == 2) {
    zxv_method1(self, "setValue",
                zxv_number(slider_interpolate(self, u_at_number(args, 0))));
  } else if (op == 3) {
    u_set(self, "_button", first);
  } else {
    return zxv_boolean(u_num(self, "_draggingPointer") != -1);
  }
  return zxv_undefined();
}

/* Arguments are the slider and a value. */
static zx_value slider_snap(zx_value unused, zx_value args) {
  zx_value snaps = u_get(hook_self(args), "_snaps");
  float value = u_at_number(args, 1), best = -1, closest = value,
        limit = u_num(hook_self(args), "_threshold");
  for (int i = 0; !u_is_null(snaps) && i < zxv_length(snaps); i++) {
    float next = u_at_number(snaps, i), diff = fabsf(value - next);
    if (diff <= limit && (best < 0 || diff < best)) {
      best = diff;
      closest = next;
    }
  }
  return zxv_number(closest);
}

static int slider_change(zx_value self, zx_value args) {
  zx_value style = u_get(self, "_style"),
           bg = zxv_method0(self, "getBackgroundDrawable"), knob = u_get(style, "knob");
  if (u_is_null(bg)) {
    contract_error("NullPointerException");
  }
  int vertical = zxv_truth(u_get(self, "_vertical"));
  float lo = zxv_as_number(vertical ? zxv_method0(bg, "getBottomHeight")
                                    : zxv_method0(bg, "getLeftWidth"));
  float hi = zxv_as_number(vertical ? zxv_method0(bg, "getTopHeight")
                                    : zxv_method0(bg, "getRightWidth"));
  float size = zxv_as_number(vertical ? zxv_method0(self, "getHeight")
                                      : zxv_method0(self, "getWidth"));
  float handle = panel_min(knob, vertical),
        position = (float)u_at_number(args, vertical ? 2 : 1) - lo - handle * 0.5f;
  float room = size - lo - hi - handle,
        value = slider_interpolate(self, position / room), wanted = value;
  position = fminf(room, fmaxf(fminf(0, lo), position));
  if (!selection_modifier(59, 60)) {
    value = u_value_number(zxv_method1(self, "snap", zxv_number(value)));
  }
  zx_value old = u_get(self, "_position");
  u_number(self, "_position", position);
  int changed = zxv_truth(zxv_method1(self, "setValue", zxv_number(value)));
  if (value == wanted) {
    u_set(self, "_position", old);
  }
  return changed;
}

static zx_value slider_input(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), pointer = u_int(args, 3),
      active = u_num(self, "_draggingPointer");
  if (op == INPUT_ENTER || op == INPUT_EXIT) {
    if (pointer == -1) {
      u_set(self, "_mouseOver", zxv_boolean(op == INPUT_ENTER));
    }
  } else if (op == INPUT_DOWN) {
    int button = u_num(self, "_button");
    if (zxv_truth(u_get(self, "_disabled")) || active != -1 ||
        (button != -1 && button != u_int(args, 4))) {
      return zxv_boolean(0);
    }
    u_number(self, "_draggingPointer", pointer);
    slider_change(self, args);
    return zxv_boolean(1);
  } else if (op == INPUT_UP) {
    if (active == pointer) {
      u_number(self, "_draggingPointer", -1);
      if (zxv_truth(zxv_method0(u_at(args, 0), "isTouchFocusCancel")) ||
          !slider_change(self, args)) {
        scene_change(self);
      }
    }
  } else if (op == INPUT_MOVE) {
    slider_change(self, args);
  }
  return zxv_undefined();
}

static zx_value slider_new(zx_value binding, zx_value args) {
  zx_value self = bar_make(binding, args, 1);
  zx_value methods;
  if (gdx_class(self, "slider", 0, &methods)) {
    static const char *const names[] = {"setSnapToValues",
                                        "setVisualInterpolationInverse",
                                        "setVisualPercent", "setButton", "isDragging"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], slider_config, i, 0);
    }
    hook_share(methods, slider_hooks);
    scene_share_read(methods, "_snaps", "getSnapToValues");
    scene_share_read(methods, "_threshold", "getSnapToValuesThreshold");
    scene_share_read(methods, "_mouseOver", "isOver");
    gdx_identify(methods, SCENE_BASE "ui.Slider");
  }

  u_set(self, "_inverse", u_get(self, "_curve"));
  u_set(self, "_snaps", zxv_null());
  u_number(self, "_threshold", 0);

  u_number(self, "_button", -1);

  zx_value listener =
      listener_new(zxv_list(zxv_null(), zxv_number(INPUT_BASE)), zxv_array());
  int events[] = {INPUT_DOWN, INPUT_UP, INPUT_MOVE, INPUT_ENTER, INPUT_EXIT};
  for (int i = 0; i < u_count(events); i++) {
    u_set(listener, input_methods[events[i]], u_bind(slider_input, self, events[i], 0));
  }
  zxv_method1(self, "addListener", listener);
  return self;
}
#endif
