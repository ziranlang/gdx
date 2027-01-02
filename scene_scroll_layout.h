#ifndef GDX_SCENE_SCROLL_LAYOUT_H
#define GDX_SCENE_SCROLL_LAYOUT_H

/* The two axes have independent ranges, knob positions and visual offsets.
 * Vertical scroll values increase from the top, opposite the actor Y axis. */
static zx_value scroll_axis(zx_value self, int y) {
  return u_get(self, y ? "_yScroll" : "_xScroll");
}

static float scroll_limit(float v, float min, float max) {
  return v < min ? min : v > max ? max : v;
}

static float scroll_ratio(zx_value axis, int visual) {
  float max = u_num(axis, "max"), amount = u_num(axis, visual ? "visual" : "amount");
  return max == 0 ? 0 : scroll_limit(amount / max, 0, 1);
}

enum {
  PANE_X,
  PANE_Y,
  PANE_SEEN_X,
  PANE_SEEN_Y,
  PANE_CAPTURE,
  PANE_FLICK,
  PANE_WHEEL,
  PANE_WHEEL_X,
  PANE_WHEEL_Y,
  PANE_SMOOTH,
  PANE_BARS
};

/* Arguments are the pane and a value in pixels. */
static zx_value scroll_put_x(zx_value unused, zx_value args) {
  u_number(scroll_axis(hook_self(args), 0), "amount", (float)u_at_number(args, 1));
  return zxv_undefined();
}

static zx_value scroll_put_y(zx_value unused, zx_value args) {
  u_number(scroll_axis(hook_self(args), 1), "amount", (float)u_at_number(args, 1));
  return zxv_undefined();
}

static zx_value scroll_see_x(zx_value unused, zx_value args) {
  u_number(scroll_axis(hook_self(args), 0), "visual", (float)u_at_number(args, 1));
  return zxv_undefined();
}

static zx_value scroll_see_y(zx_value unused, zx_value args) {
  u_number(scroll_axis(hook_self(args), 1), "visual", (float)u_at_number(args, 1));
  return zxv_undefined();
}

/* HOOK is the method of the horizontal axis. */
static void scroll_put(zx_value self, int y, int hook, float value) {
  if (hook_replaced(self, scroll_hooks, hook + y)) {
    hook_call(self, scroll_hooks, hook + y, zxv_list(zxv_number(value)));
  } else {
    u_number(scroll_axis(self, y), hook == PANE_X ? "amount" : "visual", value);
  }
}

static void scroll_move(zx_value self, int y, float amount) {
  scroll_put(self, y, PANE_X,
             scroll_limit(amount, 0, u_num(scroll_axis(self, y), "max")));
}

static float scroll_bar(zx_value self, int y) {
  zx_value style = u_get(self, "style");
  return fmax(panel_min(u_get(style, y ? "vScrollKnob" : "hScrollKnob"), !y),
              panel_min(u_get(style, y ? "vScroll" : "hScroll"), !y));
}

static float scroll_inset(zx_value bg, int edge) {
  if (u_is_null(bg)) {
    return 0;
  }
  static const char *const getters[] = {"getLeftWidth", "getBottomHeight",
                                        "getRightWidth", "getTopHeight"};
  return zxv_as_number(gdx_invoke(bg, getters[edge], zxv_array()));
}

static zx_value scroll_pref(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), bg = u_get(u_get(self, "style"), "background");
  int y = u_int(binding, 1);
  float value = pane_size(u_get(self, "actor"), y, 1);
  if (!u_is_null(bg)) {
    value =
        fmax(value + scroll_inset(bg, y) + scroll_inset(bg, y + 2), panel_min(bg, y));
  }
  if (zxv_truth(u_get(scroll_axis(self, !y), "active"))) {
    value += scroll_bar(self, !y);
  }
  return zxv_number(value);
}

static void scroll_track(zx_value self, int y, float inset, float cross, float bar,
                         float other) {
  zx_value axis = scroll_axis(self, y), peer = scroll_axis(self, !y);
  zx_value knob = u_get(u_get(self, "style"), y ? "vScrollKnob" : "hScrollKnob");
  int overlay = zxv_truth(u_get(self, "overlay"));
  if (u_is_null(knob) || !zxv_truth(u_get(axis, "active"))) {
    static const char *const empty[] = {"trackOrigin", "trackLength",  "cross",
                                        "thickness",   "knob",         "knobSize",
                                        "knobCross",   "knobThickness"};
    for (int i = 0; i < u_count(empty); i++) {
      u_number(axis, empty[i], 0);
    }
    return;
  }
  float start = overlay ? inset : u_num(axis, "origin"), length = u_num(axis, "extent"),
        body = length + u_num(axis, "max");
  if (overlay && zxv_truth(u_get(peer, "active"))) {
    length -= other;
    if (zxv_truth(u_get(peer, "lowSide"))) {
      start += other;
    }
  }
  float size = panel_min(knob, y);
  if (zxv_truth(u_get(self, "variable")) && body != 0) {
    size = fmax(size, trunc(length * (float)u_num(axis, "extent") / body));
  }
  if (size > body) {
    size = 0;
  }
  float percent = scroll_ratio(axis, 0);
  u_number(axis, "trackOrigin", start);
  u_number(axis, "trackLength", length);
  u_number(axis, "cross", cross);
  u_number(axis, "thickness", bar);
  u_number(axis, "knob", start + trunc((length - size) * (y ? 1 - percent : percent)));
  u_number(axis, "knobSize", size);
  float knobThickness = panel_min(knob, !y);
  u_number(axis, "knobCross",
           y && !zxv_truth(u_get(axis, "lowSide")) ? cross + bar - knobThickness
                                                   : cross);
  u_number(axis, "knobThickness", knobThickness);
}

static int scroll_needed(zx_value axis, float content, float area) {
  return zxv_truth(u_get(axis, "force")) ||
         (content > area && !zxv_truth(u_get(axis, "disabled")));
}

static float scroll_fit(zx_value self, int y, float origin, float area, float content,
                        int active) {
  zx_value axis = scroll_axis(self, y);
  float size = zxv_truth(u_get(axis, "disabled")) ? area : fmax(area, content);
  u_number(axis, "origin", origin);
  u_number(axis, "extent", area);
  u_set(axis, "active", zxv_boolean(active));
  u_number(axis, "max", size - area);
  return size;
}

/* The content follows the visual offset, which trails the scroll amount. */
static void scroll_place(zx_value self) {
  zx_value actor = u_get(self, "actor"), x = scroll_axis(self, 0),
           y = scroll_axis(self, 1), rect = u_get(self, "culling");
  float dx = zxv_truth(u_get(x, "active")) ? trunc(u_num(x, "visual")) : 0,
        lift = zxv_truth(u_get(y, "active")) ? u_num(y, "visual") : 0,
        dy = trunc((float)u_num(y, "max") - lift);
  zxv_method2(actor, "setPosition", zxv_number((float)u_num(x, "origin") - dx),
              zxv_number((float)u_num(y, "origin") - dy));
  if (u_is_function(u_get(actor, "setCullingArea"))) {
    gdx_invoke(rect, "set",
               zxv_list(zxv_number(dx), zxv_number(dy), u_get(x, "extent"),
                        u_get(y, "extent")));
    zxv_method1(actor, "setCullingArea", rect);
  }
}

static zx_value scroll_layout(zx_value self, zx_value args) {
  zx_value actor = u_get(self, "actor"), bg = u_get(u_get(self, "style"), "background");
  zx_value x = scroll_axis(self, 0), y = scroll_axis(self, 1);
  float left = scroll_inset(bg, 0), bottom = scroll_inset(bg, 1),
        right = scroll_inset(bg, 2), top = scroll_inset(bg, 3);
  float width = u_num(self, "_width"), height = u_num(self, "_height");
  float w = width - left - right, h = height - top - bottom;
  if (u_is_null(actor)) {
    u_number(x, "extent", w);
    u_number(y, "extent", h);
    return zxv_undefined();
  }
  float aw = pane_size(actor, 0, 1), ah = pane_size(actor, 1, 1),
        hbar = scroll_bar(self, 0), vbar = scroll_bar(self, 1);
  int horizontal = scroll_needed(x, aw, w), vertical = scroll_needed(y, ah, h);
  int lowX = zxv_truth(u_get(y, "lowSide")), lowY = zxv_truth(u_get(x, "lowSide"));
  float ox = left, oy = bottom;
  if (!zxv_truth(u_get(self, "overlay"))) {
    /* Reserving one bar may make the second axis overflow as well. */
    if (vertical) {
      horizontal = scroll_needed(x, aw, w - vbar);
    }
    if (horizontal) {
      vertical = scroll_needed(y, ah, h - hbar);
    }
    if (vertical) {
      w -= vbar;
      if (lowX) {
        ox += vbar;
      }
    }
    if (horizontal) {
      h -= hbar;
      if (lowY) {
        oy += hbar;
      }
    }
  }
  aw = scroll_fit(self, 0, ox, w, aw, horizontal);
  ah = scroll_fit(self, 1, oy, h, ah, vertical);
  scroll_move(self, 0, u_num(x, "amount"));
  scroll_move(self, 1, u_num(y, "amount"));
  scroll_track(self, 0, left, lowY ? bottom : height - top - hbar, hbar, vbar);
  scroll_track(self, 1, bottom, lowX ? left : width - right - vbar, vbar, hbar);
  scroll_place(self);
  if (u_is_function(u_get(actor, "validate"))) {
    zxv_method2(actor, "setSize", zxv_number(aw), zxv_number(ah));
    zxv_method0(actor, "validate");
  }
  return zxv_undefined();
}

static zx_value scroll_to(zx_value self, zx_value args) {
  zxv_method0(self, "validate");
  zx_value x = scroll_axis(self, 0), y = scroll_axis(self, 1);
  float left = u_at_number(args, 0),
        top = (float)u_num(y, "max") - (float)u_at_number(args, 1);
  float w = u_at_number(args, 2), h = u_at_number(args, 3), width = u_num(x, "extent"),
        height = u_num(y, "extent");
  scroll_move(self, 0,
              zxv_truth(u_at(args, 4))
                  ? left + (w - width) / 2
                  : scroll_limit(u_num(x, "amount"), left, left + w - width));
  scroll_move(self, 1,
              zxv_truth(u_at(args, 5))
                  ? top + (height + h) / 2
                  : scroll_limit(u_num(y, "amount"), top + h, top + height));
  return zxv_undefined();
}
#endif
