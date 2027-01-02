#ifndef GDX_SCENE_TOOLTIP_H
#define GDX_SCENE_TOOLTIP_H
#define TOOLTIP_NAME SCENE_BASE "ui.Tooltip"
#define TIP_STYLE SCENE_BASE "ui.TextTooltip.TextTooltipStyle"

static zx_value tip_timer(const char *name) {
  return u_get(zxv_import("./game.c", "Timer"), name);
}

static zx_value tip_unset(zx_value value) {
  return u_is_undefined(value) ? zxv_null() : value;
}

static void tip_required(zx_value value) {
  if (u_is_null(value) || u_is_undefined(value)) {
    contract_error("NullPointerException");
  }
}

enum { TIP_TOUCH, TIP_ENTER, TIP_HIDE, TIP_HIDE_ALL, TIP_INSTANT, TIP_SHOWN, TIP_GONE };

static zx_value tip_tween(zx_value self, zx_value tip, int show) {
  zx_value actions = u_get(self, "_actions"), box = u_get(tip, "_container"),
           fade = u_get(zxv_import("./math.c", "Interpolation"), "fade"),
           seconds = zxv_number(0.2f), size = zxv_number(0.05f);
  if (show) {
    int slow = u_num(self, "_time") > 0;
    seconds =
        zxv_number(zxv_truth(u_get(self, "animations")) ? (slow ? 0.5f : 0.15f) : 0.1f);
    zxv_method1(box, "setTransform", zxv_boolean(1));
    u_number(u_get(box, "color"), "a", 0.2f);
    zxv_method1(box, "setScale", size);
    size = zxv_number(1);
  }
  zx_value alpha = show ? zxv_method2(actions, "fadeIn", seconds, fade)
                        : zxv_method3(actions, "alpha", seconds, seconds, fade),
           scale = gdx_invoke(actions, "scaleTo", zxv_list(size, size, seconds, fade)),
           both = zxv_method2(actions, "parallel", alpha, scale);
  zxv_method1(box, "addAction",
              show ? both
                   : zxv_method2(actions, "sequence", both,
                                 zxv_method0(actions, "removeActor")));
  return zxv_undefined();
}

/* The current tooltip appears after the delay. Later ones can follow sooner
 * until the pointer has rested outside for the reset time. */
static zx_value tip_show(zx_value self, zx_value args) {
  zx_value tip = u_get(self, "_tip");
  if (u_is_null(tip) || u_is_null(u_get(tip, "_target"))) {
    return zxv_undefined();
  }
  zx_value stage = u_get(u_get(tip, "_target"), "stage"),
           box = u_get(tip, "_container");
  if (u_is_null(stage)) {
    return zxv_undefined();
  }
  zxv_method1(stage, "addActor", box);
  zxv_method0(box, "toFront");
  u_push(u_get(self, "_shown"), tip);
  zxv_method0(box, "clearActions");
  zxv_method1(self, "showAction", tip);
  if (!zxv_truth(u_get(tip, "_instant"))) {
    u_set(self, "_time", u_get(self, "subsequentTime"));
    zxv_method0(u_get(self, "_reset"), "cancel");
  }
  return zxv_undefined();
}

static zx_value tip_reset(zx_value self, zx_value args) {
  u_set(self, "_time", u_get(self, "initialTime"));
  return zxv_undefined();
}

static zx_value tip_forget(zx_value list, zx_value tip) {
  zx_value kept = zxv_array();
  int found = 0;
  for (int i = 0; i < zxv_length(list); i++) {
    if (!found && zxv_equal(u_at(list, i), tip)) {
      found = 1;
    } else {
      u_push(kept, u_at(list, i));
    }
  }
  return kept;
}

static zx_value tip_manage(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), tip = u_at(args, 0), show = u_get(self, "_show"),
           reset = u_get(self, "_reset");
  int op = u_int(binding, 1);
  if (op == TIP_SHOWN || op == TIP_GONE) {
    return tip_tween(self, tip, op == TIP_SHOWN);
  }
  if (op == TIP_INSTANT) {
    u_number(self, "_time", 0);
    zxv_method0(show, "run");
    zxv_method0(show, "cancel");
  } else if (op == TIP_HIDE_ALL) {
    zxv_method0(reset, "cancel");
    zxv_method0(show, "cancel");
    tip_reset(self, args);
    u_set(self, "_tip", zxv_null());
    /* Hiding removes entries from the same list, so libGDX skips every other one. */
    for (int i = 0; i < zxv_length(u_get(self, "_shown")); i++) {
      zxv_method0(u_at(u_get(self, "_shown"), i), "hide");
    }
    u_set(self, "_shown", zxv_array());
  } else if (op == TIP_HIDE) {
    u_set(self, "_tip", zxv_null());
    zxv_method0(show, "cancel");
    if (zxv_truth(zxv_method0(u_get(tip, "_container"), "hasParent"))) {
      u_set(self, "_shown", tip_forget(u_get(self, "_shown"), tip));
      zxv_method1(self, "hideAction", tip);
      zxv_method0(reset, "cancel");
      zxv_call2(tip_timer("schedule"), reset, u_get(self, "resetTime"));
    }
  } else {
    if (op == TIP_ENTER) {
      u_set(self, "_tip", tip);
    }
    zxv_method0(show, "cancel");
    if (op == TIP_TOUCH) {
      if (zxv_truth(zxv_method0(u_get(tip, "_container"), "remove"))) {
        zxv_method0(reset, "cancel");
      }
      zxv_method0(reset, "run");
    }
    if (zxv_truth(u_get(self, "enabled")) || zxv_truth(u_get(tip, "_always"))) {
      u_set(self, "_tip", tip);
      if (op == TIP_ENTER &&
          (!u_num(self, "_time") || zxv_truth(u_get(tip, "_instant")))) {
        zxv_method0(show, "run");
      } else {
        zxv_call2(tip_timer("schedule"), show, u_get(self, "_time"));
      }
    }
  }
  return zxv_undefined();
}

static zx_value tip_manager_new(zx_value actions, zx_value args) {
  zx_value self = zxv_object(), task = zxv_import("./game.c", "Task");
  static const char *const numbers[] = {"initialTime", "subsequentTime", "resetTime",
                                        "maxWidth",    "offsetX",        "offsetY",
                                        "edgeDistance"};
  static const float values[] = {2, 0, 1.5f, 2147483648.0f, 15, 19, 7};
  for (int i = 0; i < u_count(numbers); i++) {
    u_number(self, numbers[i], values[i]);
  }
  u_set(self, "enabled", zxv_boolean(1));
  u_set(self, "animations", zxv_boolean(1));
  u_set(self, "_actions", actions);
  u_set(self, "_shown", zxv_array());
  u_set(self, "_tip", zxv_null());
  tip_reset(self, args);

  zx_value methods;
  if (gdx_class(self, "tip_manager", 0, &methods)) {
    static const char *const names[] = {
        "touchDown", "enter", "hide", "hideAll", "instant", "showAction", "hideAction"};
    for (int i = 0; i <= TIP_GONE; i++) {
      gdx_share(methods, names[i], tip_manage, i, 0);
    }
    gdx_identify(methods, SCENE_BASE "ui.TooltipManager");
  }

  zx_value show = zxv_call0(task), reset = zxv_call0(task);
  u_set(show, "run", zxv_bind(tip_show, self));
  u_set(reset, "run", zxv_bind(tip_reset, self));
  u_set(self, "_show", show);
  u_set(self, "_reset", reset);
  return self;
}

/* One manager per running application, as its timer belongs to that host. */
static zx_value tip_manager(zx_value binding, zx_value args) {
  zx_value cache = u_at(binding, 1), app = u_get(zxv_import("./game.c", "Gdx"), "app");
  if (!zxv_equal(u_get(cache, "app"), app)) {
    u_set(cache, "manager", tip_manager_new(u_at(binding, 0), args));
    u_set(cache, "app", app);
  }
  return u_get(cache, "manager");
}

static void tip_place(zx_value self, zx_value actor, float x, float y) {
  zx_value stage = u_get(actor, "stage"), box = u_get(self, "_container"),
           manager = u_get(self, "_manager"), vector = zxv_import("./gdx.c", "Vector2");
  u_set(self, "_target", actor);
  if (u_is_null(stage)) {
    return;
  }
  zxv_method2(box, "setSize", u_get(manager, "maxWidth"), zxv_number(2147483647.0));
  zxv_method0(box, "validate");
  tip_required(u_get(box, "actor"));
  zxv_method1(box, "width", zxv_method0(u_get(box, "actor"), "getWidth"));
  zxv_method0(box, "pack");
  float offset_x = u_num(manager, "offsetX"), offset_y = u_num(manager, "offsetY"),
        edge = u_num(manager, "edgeDistance"), width = u_num(box, "_width"),
        height = u_num(box, "_height");
  zx_value left = zxv_number(x + offset_x),
           point =
               zxv_method1(actor, "localToStageCoordinates",
                           zxv_call2(vector, left, zxv_number(y - offset_y - height)));
  if (u_num(point, "y") < edge) {
    point = zxv_method1(actor, "localToStageCoordinates",
                        zxv_call2(vector, left, zxv_number(y + offset_y)));
  }
  float at_x = u_num(point, "x"), at_y = u_num(point, "y"),
        limit_x = (float)zxv_as_number(zxv_method0(stage, "getWidth")) - edge,
        limit_y = (float)zxv_as_number(zxv_method0(stage, "getHeight")) - edge;
  at_x = at_x < edge ? edge : at_x;
  at_x = at_x + width > limit_x ? limit_x - width : at_x;
  at_y = at_y + height > limit_y ? limit_y - height : at_y;
  zxv_method2(box, "setPosition", zxv_number(at_x), zxv_number(at_y));
  point = zxv_method1(actor, "localToStageCoordinates",
                      zxv_call2(vector, zxv_number((float)u_num(actor, "_width") / 2),
                                zxv_number((float)u_num(actor, "_height") / 2)));
  zxv_method2(box, "setOrigin", zxv_number((float)u_num(point, "x") - at_x),
              zxv_number((float)u_num(point, "y") - at_y));
}

static zx_value tip_event(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), box = u_get(self, "_container"),
           manager = u_get(self, "_manager"), event = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == INPUT_DOWN) {
    if (zxv_truth(u_get(self, "_instant"))) {
      zxv_method0(box, "toFront");
    } else {
      zxv_method1(manager, "touchDown", self);
    }
    return zxv_boolean(0);
  }
  zx_value actor = zxv_method0(event, "getListenerActor");
  float x = u_at_number(args, 1), y = u_at_number(args, 2);
  if (op == INPUT_MOUSE) {
    if (zxv_truth(zxv_method0(box, "hasParent"))) {
      return zxv_boolean(0);
    }
    tip_required(actor);
    tip_place(self, actor, x, y);
    return zxv_boolean(1);
  }
  zx_value other = u_at(args, 4);
  int inside = !u_is_null(other) && !u_is_undefined(other);
  if (op == INPUT_ENTER) {
    zx_value input = u_get(zxv_import("./game.c", "Gdx"), "input");
    if (u_int(args, 3) != -1 || (zxv_truth(u_get(self, "_touchIndependent")) &&
                                 zxv_truth(zxv_method0(input, "isTouched")))) {
      return zxv_undefined();
    }
  }
  if (inside && zxv_truth(zxv_method1(other, "isDescendantOf", actor))) {
    return zxv_undefined();
  }
  if (op == INPUT_ENTER) {
    tip_required(actor);
    tip_place(self, actor, x, y);
    zxv_method1(manager, "enter", self);
  } else {
    zxv_method0(self, "hide");
  }
  return zxv_undefined();
}

static zx_value tip_hide(zx_value self, zx_value args) {
  return zxv_method1(u_get(self, "_manager"), "hide", self);
}

static zx_value tip_act(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), target = u_get(self, "_target");
  zxv_call(u_at(binding, 1), args);
  if (!u_is_null(target) && u_is_null(u_get(target, "stage"))) {
    zxv_method0(u_get(self, "_container"), "remove");
  }
  return zxv_undefined();
}

/* The binding holds the container constructor and the shared-manager reader. */
static zx_value tooltip_new(zx_value binding, zx_value args) {
  zx_value self =
      listener_new(zxv_list(zxv_null(), zxv_number(INPUT_BASE)), zxv_array());
  scene_open(self);
  zx_value box = zxv_call1(u_at(binding, 0), tip_unset(u_at(args, 0))),
           manager = u_at(args, 1);
  if (u_is_undefined(manager)) {
    manager = zxv_call0(u_at(binding, 1));
  }
  zxv_method1(box, "setTouchable", u_get(box, "disabled"));
  u_set(self, "_manager", manager);
  u_set(self, "_container", box);
  u_set(self, "_target", zxv_null());
  u_set(self, "_instant", zxv_boolean(0));
  u_set(self, "_always", zxv_boolean(0));
  u_set(self, "_touchIndependent", zxv_boolean(0));
  u_set(box, "act", zxv_bind(tip_act, zxv_list(self, u_get(box, "act"))));

  u_set(self, "getActor", u_get(box, "getActor"));
  u_set(self, "setActor", u_get(box, "setActor"));

  int events[] = {INPUT_DOWN, INPUT_MOUSE, INPUT_ENTER, INPUT_EXIT};
  zx_value methods;
  if (gdx_class(self, "tooltip", 0, &methods)) {
    for (int i = 0; i < u_count(events); i++) {
      gdx_share(methods, input_methods[events[i]], tip_event, events[i], 0);
    }
    gdx_share_self(methods, "hide", tip_hide);
    static const char *const flags[] = {"_instant", "_always", "_touchIndependent"};
    static const char *const setters[] = {"setInstant", "setAlways",
                                          "setTouchIndependent"};
    scene_share_read(methods, "_manager", "getManager");
    scene_share_read(methods, "_container", "getContainer");
    for (int i = 0; i < 3; i++) {
      scene_share_set(methods, flags[i], setters[i], 4);
    }
    gdx_identify(methods, TOOLTIP_NAME);
  }

  return self;
}

static zx_value tip_style(zx_value self, zx_value args) {
  zx_value style = u_at(args, 0), box = u_get(self, "_container"),
           label = u_get(box, "actor");
  if (u_is_null(style)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException"), "message",
                         zxv_string("style cannot be null")));
  }
  u_set(self, "_style", style);
  zx_value width = u_get(style, "wrapWidth"),
           wrap = zxv_boolean(u_num(style, "wrapWidth"));
  zxv_method1(box, "setBackground", u_get(style, "background"));
  zxv_method1(box, "maxWidth", width);
  zxv_method1(box, "fill", wrap);
  zxv_method1(label, "setStyle", u_get(style, "label"));
  zxv_method1(label, "setWrap", wrap);
  return zxv_undefined();
}

/* Text tooltips accept an optional manager before the skin or style. */
/* Arguments are the text, a manager or nothing, and a style or a skin. */
static zx_value text_tooltip_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  zx_value style = skin_style(args, u_num(self, "_styleAt"), TIP_STYLE, "default");
  tip_required(style);
  zxv_method1(u_get(self, "_container"), "setActor",
              zxv_method2(self, "newLabel", u_at(args, 0), u_get(style, "label")));
  zxv_method1(self, "setStyle", style);
  return zxv_undefined();
}

static zx_value text_tooltip_new(zx_value binding, zx_value args) {
  zx_value first = u_at(args, 1);
  int managed =
      !u_is_null(first) &&
      !u_is_undefined(u_get(first, "[[java:" SCENE_BASE "ui.TooltipManager]]"));
  zx_value self = tooltip_new(u_at(binding, 0), managed ? zxv_list(zxv_null(), first)
                                                        : zxv_list(zxv_null()));
  u_number(self, "_styleAt", managed ? 2 : 1);
  u_set(self, "_given", args);

  zx_value methods;
  if (gdx_class(self, "text_tooltip", 0, &methods)) {
    gdx_share_self(methods, "setStyle", tip_style);
    gdx_implement(methods, SCENE_BASE "ui.Styleable");
    scene_share_read(methods, "_style", "getStyle");
    gdx_identify(methods, SCENE_BASE "ui.TextTooltip");
  }

  u_set(self, "newLabel", u_at(window_hooks, 1));

  scene_start(self, zxv_bind(text_tooltip_begin, self));
  return self;
}
#endif
