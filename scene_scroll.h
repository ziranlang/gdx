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
    static const char *const keys[] = {"disabled", "force", "over", "lowSide"};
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

/* What an axis holds, by the name of its getter. */
static zx_value scroll_read(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  return zxv_get(u_get(self, u_int(binding, 2) ? "_yScroll" : "_xScroll"),
                 u_at(binding, 1));
}

static zx_value scroll_velocity(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  u_set(u_get(self, u_int(binding, 1) ? "_yScroll" : "_xScroll"), "velocity",
        gdx_field_number(u_at(args, 0), 0));
  return zxv_undefined();
}

static void scroll_share_axis(zx_value methods, int y) {
  static const char *const reads[] = {"amount", "extent",   "max",     "force",
                                      "active", "disabled", "velocity"};
  static const char *const horizontal[] = {
      "getScrollX",       "getScrollWidth",    "getMaxX",
      "isForceScrollX",   "isScrollX",         "isScrollingDisabledX",
      "getVelocityX",     "setScrollX",        "setScrollPercentX",
      "getVisualScrollX", "getScrollPercentX", "getVisualScrollPercentX",
      "isLeftEdge",       "isRightEdge",       "getScrollBarHeight"};
  static const char *const vertical[] = {
      "getScrollY",       "getScrollHeight",   "getMaxY",
      "isForceScrollY",   "isScrollY",         "isScrollingDisabledY",
      "getVelocityY",     "setScrollY",        "setScrollPercentY",
      "getVisualScrollY", "getScrollPercentY", "getVisualScrollPercentY",
      "isTopEdge",        "isBottomEdge",      "getScrollBarWidth"};
  for (int i = 0; i < u_count(horizontal); i++) {
    const char *name = y ? vertical[i] : horizontal[i];
    if (i < u_count(reads)) {
      gdx_share_with(methods, name, scroll_read,
                     zxv_list(zxv_string(reads[i]), zxv_number(y)));
    } else {
      gdx_share(methods, name, scroll_property, i - u_count(reads), y);
    }
  }
  gdx_share(methods, y ? "setVelocityY" : "setVelocityX", scroll_velocity, y, 0);
}

static void scroll_init_axis(zx_value self, int y) {
  zx_value no = zxv_boolean(0), zero = zxv_number(0);
  u_set(self, y ? "_yScroll" : "_xScroll",
        zxv_record("active", no, "disabled", no, "force", no, "over", zxv_boolean(1),
                   "lowSide", zxv_boolean(!y), "max", zero, "extent", zero, "visual",
                   zero, "amount", zero, "velocity", zero));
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
  zx_value shared;
  if (gdx_class(self, "scroll", 0, &shared)) {
    static const char *const methods[] = {"setStyle",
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
    static const char *const add[] = {"addActor", "addActorBefore", "addActorAfter",
                                      "addActorAt"};
    gdx_identify(shared, SCENE_BASE "ui.ScrollPane");
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], scroll_method, i, 0);
    }
    gdx_share_self(shared, "isPanning", scroll_is_panning);
    gdx_share_self(shared, "setFlickScrollTapSquareSize", scroll_tap_square);
    gdx_share(shared, "getPrefWidth", scroll_pref, 0, 0);
    gdx_share(shared, "getPrefHeight", scroll_pref, 1, 0);
    gdx_share(shared, "setActor", container_child, -1, 1);
    gdx_share_again(shared, "setWidget", "setActor");
    for (int i = 0; i < 4; i++) {
      gdx_share(shared, add[i], container_child, SG_ADD, 1);
    }
    gdx_share(shared, "removeActor", container_child, SG_REMOVE, 1);
    gdx_share(shared, "removeActorAt", container_child, SG_REMOVE_AT, 1);
    gdx_share_again(shared, "_actorAct", "act");
    gdx_share_again(shared, "_addCapture", "addCaptureListener");
    gdx_share_again(shared, "getMinWidth", "getMaxWidth");
    gdx_share_again(shared, "getMinHeight", "getMaxHeight");
    gdx_share_self(shared, "act", scroll_tick);
    gdx_share_self(shared, "layout", scroll_layout);
    gdx_share_self(shared, "draw", scroll_draw);
    gdx_share_self(shared, "scrollTo", scroll_to);
    gdx_share_self(shared, "cancel", scroll_cancel);
    gdx_implement(shared, SCENE_BASE "ui.Styleable");
    gdx_share_self(shared, "cancelTouchFocus", scroll_release_focus);
    scene_share_read(shared, "style", "getStyle");
    scene_share_read(shared, "actor", "getActor");
    scene_share_read(shared, "actor", "getWidget");
    scene_share_read(shared, "variable", "getVariableSizeKnobs");
    scene_share_read(shared, "distance", "getOverscrollDistance");
    scene_share_read(shared, "fade", "getFadeScrollBars");
    scene_share_set(shared, "cancelFocus", "setCancelTouchFocus", 4);
    scroll_share_axis(shared, 0);
    scroll_share_axis(shared, 1);
    hook_share(shared, scroll_hooks);
    scene_share_set(shared, "barTouch", "setScrollBarTouch", 4);
    scene_share_set(shared, "smooth", "setSmoothScrolling", 4);
    scene_share_set(shared, "variable", "setVariableSizeKnobs", 4);
    scene_share_set(shared, "clamp", "setClamp", 4);
    scene_share_set(shared, "flingTime", "setFlingTime", 0);
  }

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
  static const char *const keys[] = {"barTouch", "smooth", "variable", "clamp"};
  for (int i = 0; i < u_count(keys); i++) {
    u_set(self, keys[i], zxv_boolean(1));
  }
  u_number(self, "flingTime", 1);
  u_set(self, "cancelFocus", zxv_boolean(1));

  u_set(self, "_given", args);
  scene_start(self, zxv_bind(scroll_begin, self));
  return self;
}
#endif
