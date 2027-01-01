#ifndef GDX_SCENE_SCROLL_H
#define GDX_SCENE_SCROLL_H
#include "scene_scroll_layout.h"
#include "scene_scroll_input.h"

enum {
  SCROLL_SET,
  SCROLL_PERCENT,
  SCROLL_VISUAL,
  SCROLL_RATIO,
  SCROLL_VISUAL_RATIO,
  SCROLL_NEAR,
  SCROLL_FAR,
  SCROLL_BAR
};

static zx_value scroll_property(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), y = u_int(binding, 2);
  zx_value a = scroll_axis(self, y);
  int active = zxv_truth(u_get(a, "active"));
  if (op == SCROLL_SET || op == SCROLL_PERCENT) {
    float value = u_at_number(args, 0);
    scroll_move(self, y,
                op == SCROLL_SET ? value
                                 : (float)u_num(a, "max") * scroll_limit(value, 0, 1));
    return zxv_undefined();
  }
  if (op == SCROLL_VISUAL) {
    return active ? u_get(a, "visual") : zxv_number(0);
  }
  if (op == SCROLL_RATIO || op == SCROLL_VISUAL_RATIO) {
    return zxv_number(scroll_ratio(a, op == SCROLL_VISUAL_RATIO));
  }
  if (op == SCROLL_NEAR) {
    return zxv_boolean(!active || u_num(a, "amount") <= 0);
  }
  if (op == SCROLL_FAR) {
    return zxv_boolean(!active || u_num(a, "amount") >= u_num(a, "max"));
  }
  return zxv_number(active ? scroll_bar(self, y) : 0);
}

enum {
  SCROLL_STYLE,
  SCROLL_DISABLE,
  SCROLL_FORCE,
  SCROLL_OVER,
  SCROLL_SIDES,
  SCROLL_TOP,
  SCROLL_FADE,
  SCROLL_FLICK,
  SCROLL_OVER_SETUP,
  SCROLL_FADE_SETUP,
  SCROLL_SHOW,
  SCROLL_FLING,
  SCROLL_FLINGING,
  SCROLL_DRAG,
  SCROLL_SYNC
};

static zx_value scroll_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == SCROLL_STYLE) {
    if (u_is_null(first)) {
      bar_invalid(zxv_string("style cannot be null."));
    }
    u_set(self, "style", first);
    zxv_method0(self, "invalidateHierarchy");
  } else if (op <= SCROLL_SIDES) {
    const char *keys[] = {"disabled", "force", "over", "lowSide"};
    const char *key = keys[op - SCROLL_DISABLE];
    int changed = 0;
    for (int i = 0; i < 2; i++) {
      zx_value a = scroll_axis(self, i);
      int flag = zxv_truth(u_at(args, i));
      if (op == SCROLL_SIDES && i) {
        flag = !flag;
      }
      if (flag != zxv_truth(u_get(a, key))) {
        changed = 1;
      }
      u_set(a, key, zxv_boolean(flag));
    }
    if (op == SCROLL_DISABLE && changed) {
      zxv_method0(self, "invalidate");
    }
  } else if (op <= SCROLL_FLICK) {
    const char *key = op == SCROLL_TOP    ? "overlay"
                      : op == SCROLL_FADE ? "fade"
                                          : "flick";
    if (op != SCROLL_TOP && zxv_equal(first, u_get(self, key))) {
      return zxv_undefined();
    }
    u_set(self, key, first);
    if (op == SCROLL_FADE && !zxv_truth(first)) {
      u_set(self, "fadeAlpha", u_get(self, "alphaSeconds"));
    }
    if (op == SCROLL_FLICK) {
      if (zxv_truth(first)) {
        zxv_method1(self, "addListener", u_get(self, "flickListener"));
      } else {
        zxv_method1(self, "removeListener", u_get(self, "flickListener"));
      }
    }
    zxv_method0(self, "invalidate");
  } else if (op == SCROLL_OVER_SETUP) {
    u_number(self, "distance", (float)u_at_number(args, 0));
    u_number(self, "speedMin", (float)u_at_number(args, 1));
    u_number(self, "speedMax", (float)u_at_number(args, 2));
  } else if (op == SCROLL_FADE_SETUP) {
    u_number(self, "alphaSeconds", (float)u_at_number(args, 0));
    u_number(self, "delaySeconds", (float)u_at_number(args, 1));
  } else if (op == SCROLL_SHOW) {
    scroll_visible(self, zxv_truth(first));
  } else if (op == SCROLL_FLING) {
    u_number(self, "timer", (float)u_at_number(args, 0));
    for (int i = 0; i < 2; i++) {
      u_number(scroll_axis(self, i), "velocity", (float)u_at_number(args, i + 1));
    }
  } else if (op == SCROLL_FLINGING) {
    return zxv_boolean(u_num(self, "timer") > 0);
  } else if (op == SCROLL_DRAG) {
    return zxv_boolean(u_num(self, "pointer") != -1);
  } else if (op == SCROLL_SYNC) {
    for (int i = 0; i < 2; i++) {
      zx_value a = scroll_axis(self, i);
      u_set(a, "visual", u_get(a, "amount"));
    }
  }
  return zxv_undefined();
}

static void scroll_init_axis(zx_value self, int y) {
  zx_value a =
      zxv_record("active", zxv_boolean(0), "disabled", zxv_boolean(0), "force",
                 zxv_boolean(0), "over", zxv_boolean(1), "lowSide", zxv_boolean(!y),
                 "max", zxv_number(0), "extent", zxv_number(0), "visual", zxv_number(0),
                 "amount", zxv_number(0), "velocity", zxv_number(0));
  u_set(self, y ? "_yScroll" : "_xScroll", a);
  const char *reads[] = {"amount", "extent",   "max",     "force",
                         "active", "disabled", "velocity"};
  const char *horizontal[] = {
      "getScrollX",       "getScrollWidth",    "getMaxX",
      "isForceScrollX",   "isScrollX",         "isScrollingDisabledX",
      "getVelocityX",     "setScrollX",        "setScrollPercentX",
      "getVisualScrollX", "getScrollPercentX", "getVisualScrollPercentX",
      "isLeftEdge",       "isRightEdge",       "getScrollBarHeight"};
  const char *vertical[] = {
      "getScrollY",       "getScrollHeight",   "getMaxY",
      "isForceScrollY",   "isScrollY",         "isScrollingDisabledY",
      "getVelocityY",     "setScrollY",        "setScrollPercentY",
      "getVisualScrollY", "getScrollPercentY", "getVisualScrollPercentY",
      "isTopEdge",        "isBottomEdge",      "getScrollBarWidth"};
  for (int i = 0; i < u_count(horizontal); i++) {
    const char *name = y ? vertical[i] : horizontal[i];
    if (i < u_count(reads)) {
      u_set(self, name, zxv_bind(scene_get, zxv_list(a, zxv_string(reads[i]))));
    } else {
      u_set(self, name, u_bind(scroll_property, self, i - u_count(reads), y));
    }
  }
  u_set(self, y ? "setVelocityY" : "setVelocityX",
        zxv_bind(scene_set, zxv_list(a, zxv_string("velocity"), zxv_number(0))));
}

static zx_value scroll_is_panning(zx_value self, zx_value args) {
  return zxv_boolean(scroll_panning(self));
}

static zx_value scroll_tap_square(zx_value self, zx_value args) {
  return zxv_method1(zxv_method0(u_get(self, "flickListener"), "getGestureDetector"),
                     "setTapSquareSize", u_at(args, 0));
}

/* Arguments are the actor and a style or a skin. */
static zx_value scroll_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  zx_value style =
      skin_style(args, 1, SCENE_BASE "ui.ScrollPane.ScrollPaneStyle", "default");
  if (u_is_undefined(style)) {
    style = zxv_call0(zxv_import("./records.c", "ScrollPaneStyle"));
  }
  if (u_is_null(style)) {
    bar_invalid(zxv_string("style cannot be null."));
  }
  u_set(self, "style", style);
  zxv_method1(self, "setActor", u_at(args, 0));
  zxv_method2(self, "setSize", zxv_number(150), zxv_number(150));
  hook_call(self, scroll_hooks, PANE_CAPTURE, zxv_array());
  u_set(self, "flickListener", zxv_method0(self, "getFlickScrollListener"));
  zxv_method1(self, "addListener", u_get(self, "flickListener"));
  hook_call(self, scroll_hooks, PANE_WHEEL, zxv_array());
  return zxv_undefined();
}

static zx_value scroll_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(binding, zxv_array());
  gdx_identify(self, SCENE_BASE "ui.ScrollPane");
  u_set(self, "_clip", zxv_boolean(1));
  u_set(self, "style", zxv_null());
  u_set(self, "actor", zxv_null());
  u_set(self, "culling", zxv_call0(zxv_import("./gdx.c", "Rectangle")));
  u_set(self, "overlay", zxv_boolean(0));
  u_set(self, "fade", zxv_boolean(1));
  u_set(self, "flick", zxv_boolean(1));
  u_number(self, "timer", 0);
  u_number(self, "alphaSeconds", 1);
  u_number(self, "delaySeconds", 1);
  u_number(self, "distance", 50);
  u_number(self, "speedMin", 30);
  u_number(self, "speedMax", 200);
  scroll_visible(self, 0);
  u_number(self, "dragAxis", -1);
  u_number(self, "pointer", -1);
  scroll_init_axis(self, 0);
  scroll_init_axis(self, 1);
  const char *keys[] = {"barTouch", "smooth", "variable", "clamp", "flingTime"};
  const char *setters[] = {"setScrollBarTouch", "setSmoothScrolling",
                           "setVariableSizeKnobs", "setClamp", "setFlingTime"};
  for (int i = 0; i < u_count(keys); i++) {
    u_set(self, keys[i], i < 4 ? zxv_boolean(1) : zxv_number(1));
    u_set(self, setters[i],
          zxv_bind(scene_set,
                   zxv_list(self, zxv_string(keys[i]), zxv_number(i < 4 ? 4 : 0))));
  }
  const char *methods[] = {"setStyle",
                           "setScrollingDisabled",
                           "setForceScroll",
                           "setOverscroll",
                           "setScrollBarPositions",
                           "setScrollbarsOnTop",
                           "setFadeScrollBars",
                           "setFlickScroll",
                           "setupOverscroll",
                           "setupFadeScrollBars",
                           "setScrollbarsVisible",
                           "fling",
                           "isFlinging",
                           "isDragging",
                           "updateVisualScroll"};
  for (int i = 0; i < u_count(methods); i++) {
    u_set(self, methods[i], u_bind(scroll_method, self, i, 0));
  }
  scene_read(self, "style", "getStyle");
  scene_read(self, "actor", "getActor");
  scene_read(self, "actor", "getWidget");
  scene_read(self, "variable", "getVariableSizeKnobs");
  scene_read(self, "distance", "getOverscrollDistance");
  scene_read(self, "fade", "getFadeScrollBars");
  u_set(self, "isPanning", zxv_bind(scroll_is_panning, self));
  u_set(self, "setFlickScrollTapSquareSize", zxv_bind(scroll_tap_square, self));
  u_set(self, "getMinWidth", u_get(self, "getMaxWidth"));
  u_set(self, "getMinHeight", u_get(self, "getMaxHeight"));
  u_set(self, "getPrefWidth", u_bind(scroll_pref, self, 0, 0));
  u_set(self, "getPrefHeight", u_bind(scroll_pref, self, 1, 0));
  u_set(self, "setActor", u_bind(container_child, self, -1, 1));
  u_set(self, "setWidget", u_get(self, "setActor"));
  const char *add[] = {"addActor", "addActorBefore", "addActorAfter", "addActorAt"};
  for (int i = 0; i < 4; i++) {
    u_set(self, add[i], u_bind(container_child, self, SG_ADD, 1));
  }
  u_set(self, "removeActor", u_bind(container_child, self, SG_REMOVE, 1));
  u_set(self, "removeActorAt", u_bind(container_child, self, SG_REMOVE_AT, 1));
  u_set(self, "_actorAct", u_get(self, "act"));
  u_set(self, "act", zxv_bind(scroll_tick, self));
  u_set(self, "layout", zxv_bind(scroll_layout, self));
  u_set(self, "draw", zxv_bind(scroll_draw, self));
  u_set(self, "scrollTo", zxv_bind(scroll_to, self));
  u_set(self, "cancel", zxv_bind(scroll_cancel, self));
  gdx_implement(self, SCENE_BASE "ui.Styleable");
  u_set(self, "cancelFocus", zxv_boolean(1));
  u_set(self, "setCancelTouchFocus",
        zxv_bind(scene_set, zxv_list(self, zxv_string("cancelFocus"), zxv_number(4))));
  u_set(self, "cancelTouchFocus", zxv_bind(scroll_release_focus, self));
  u_set(self, "_addCapture", u_get(self, "addCaptureListener"));
  hook_share(self, scroll_hooks);
  u_set(self, "_given", args);
  scene_start(self, zxv_bind(scroll_begin, self));
  return self;
}
#endif
