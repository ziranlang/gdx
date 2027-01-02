#ifndef GDX_SCENE_WIDGETS_H
#define GDX_SCENE_WIDGETS_H

/* Scene2D widgets defer layout until validation. Invalidation through a plain
 * Group stops at that parent, while enabling layout visits its descendants. */
static void widget_enable(zx_value self, int enabled) {
  zx_value children = u_get(self, "children");
  if (u_is_null(children)) {
    return;
  }
  int n = u_num(children, "size");
  for (int i = 0; i < n; i++) {
    zx_value child = scene_child(children, i);
    if (u_is_function(u_get(child, "setLayoutEnabled"))) {
      zxv_method1(child, "setLayoutEnabled", zxv_boolean(enabled));
    } else {
      widget_enable(child, enabled);
    }
  }
}

static void widget_resize(zx_value self, zx_value source, int preferred) {
  zx_value width =
      preferred ? zxv_method0(source, "getPrefWidth") : zxv_method0(source, "getWidth");
  zx_value height = preferred ? zxv_method0(source, "getPrefHeight")
                              : zxv_method0(source, "getHeight");
  zxv_method2(self, "setSize", width, height);
}

static zx_value widget_validate(zx_value self, zx_value args) {
  if (!zxv_truth(u_get(self, "layoutEnabled"))) {
    return zxv_undefined();
  }
  zx_value parent = u_get(self, "parent");
  if (zxv_truth(u_get(self, "fillParent")) && !u_is_null(parent)) {
    widget_resize(self, parent, 0);
  }
  if (!zxv_truth(u_get(self, "dirtyLayout"))) {
    return zxv_undefined();
  }
  int group = !u_is_null(u_get(self, "children"));
  int nested =
      !u_is_null(parent) && u_is_function(u_get(parent, "invalidateHierarchy"));
  int passes = group && !nested ? 6 : 1;
  for (int i = 0; i < passes && zxv_truth(u_get(self, "dirtyLayout")); i++) {
    u_set(self, "dirtyLayout", zxv_boolean(0));
    zxv_method0(self, "layout");
  }
  return zxv_undefined();
}

enum {
  WIDGET_MIN_W,
  WIDGET_MIN_H,
  WIDGET_ZERO,
  WIDGET_ENABLE,
  WIDGET_INVALIDATE,
  WIDGET_HIERARCHY,
  WIDGET_PACK,
  WIDGET_FILL,
  WIDGET_LAYOUT
};

static zx_value widget_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), group = !u_is_null(u_get(self, "children"));
  if (op == WIDGET_MIN_W) {
    return zxv_method0(self, "getPrefWidth");
  }
  if (op == WIDGET_MIN_H) {
    return zxv_method0(self, "getPrefHeight");
  }
  if (op == WIDGET_ZERO) {
    return zxv_number(0);
  }
  if (op == WIDGET_ENABLE) {
    int enabled = zxv_truth(u_at(args, 0));
    u_set(self, "layoutEnabled", zxv_boolean(enabled));
    if (group) {
      widget_enable(self, enabled);
    } else if (enabled) {
      zxv_method0(self, "invalidateHierarchy");
    }
  } else if (op == WIDGET_INVALIDATE) {
    u_set(self, "dirtyLayout", zxv_boolean(1));
  } else if (op == WIDGET_HIERARCHY) {
    if (group || zxv_truth(u_get(self, "layoutEnabled"))) {
      zxv_method0(self, "invalidate");
      zx_value parent = u_get(self, "parent");
      if (!u_is_null(parent) && u_is_function(u_get(parent, "invalidateHierarchy"))) {
        zxv_method0(parent, "invalidateHierarchy");
      }
    }
  } else if (op == WIDGET_PACK) {
    for (int i = 0; i < (group ? 2 : 1); i++) {
      widget_resize(self, self, 1);
      zxv_method0(self, "validate");
    }
  } else if (op == WIDGET_FILL) {
    u_set(self, "fillParent", u_at(args, 0));
  }
  /* The base widget has no children to place. Its layout method is empty. */
  return zxv_undefined();
}

static zx_value widget_new(zx_value binding, zx_value args) {
  zx_value self = scene_actor_new(binding, args);
  zx_value methods;
  if (gdx_class(self, "widget", u_int(binding, 1), &methods)) {
    static const char *const names[] = {
        "getMinWidth", "getMinHeight",        "getPrefWidth", "setLayoutEnabled",
        "invalidate",  "invalidateHierarchy", "pack",         "setFillParent",
        "layout"};
    gdx_implement(methods, SCENE_BASE "utils.Layout");
    if (u_int(binding, 1)) {
      gdx_identify(methods, SCENE_BASE "ui.WidgetGroup");
    } else {
      gdx_identify(methods, SCENE_BASE "ui.Widget");
      gdx_share_self(methods, "draw", widget_draw);
    }
    gdx_share_self(methods, "validate", widget_validate);
    for (int i = 0; i <= WIDGET_LAYOUT; i++) {
      gdx_share(methods, names[i], widget_method, i, 0);
    }
    /* A widget asks for no size, and has no greatest size. */
    gdx_share(methods, "getPrefHeight", widget_method, WIDGET_ZERO, 0);
    gdx_share(methods, "getMaxWidth", widget_method, WIDGET_ZERO, 0);
    gdx_share(methods, "getMaxHeight", widget_method, WIDGET_ZERO, 0);
    hook_share(methods, u_int(binding, 1) ? widget_group_hooks : widget_hooks);
    scene_share_read(methods, "dirtyLayout", "needsLayout");
  }

  u_set(self, "layoutEnabled", zxv_boolean(1));
  u_set(self, "fillParent", zxv_boolean(0));
  u_set(self, "dirtyLayout", zxv_boolean(1));

  if (u_int(binding, 1)) {
    zx_value actors = zxv_is_array(u_at(args, 0)) ? u_at(args, 0) : args;
    for (int i = 0; i < zxv_length(actors); i++) {
      zxv_method1(self, "addActor", u_at(actors, i));
    }
  }
  return self;
}

static void scene_place_child(zx_value actor, float x, float y, float width,
                              float height, int round) {
  if (round) {
    x = floor(x);
    y = floor(y);
    width = ceil(width);
    height = ceil(height);
  }
  gdx_invoke(
      actor, "setBounds",
      zxv_list(zxv_number(x), zxv_number(y), zxv_number(width), zxv_number(height)));
  if (u_is_function(u_get(actor, "validate"))) {
    zxv_method0(actor, "validate");
  }
}
#endif
