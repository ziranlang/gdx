#ifndef GDX_SCENE_CONTAINER_H
#define GDX_SCENE_CONTAINER_H

/* Container sizes use the child as the Value context. Padding is relative to
 * the container itself, even when no child is attached. */
static float container_value(zx_value self, int index) {
  zx_value value = u_at(u_get(self, "constraints"), index);
  zx_value actor = index < 6 ? u_get(self, "actor") : self;
  return zxv_as_number(zxv_method1(value, "get", actor));
}

static zx_value container_measure(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int i = u_int(binding, 1);
  if (i >= 10 && i < 14) {
    return zxv_number(container_value(self, i));
  }
  int vertical = i % 2;
  int side = vertical ? 10 : 11;
  if (i >= 14) {
    return zxv_number(container_value(self, side) + container_value(self, side + 2));
  }
  float value = container_value(self, i);
  if (i >= 4 && value <= 0) {
    return zxv_number(value);
  }
  float a = container_value(self, side), b = container_value(self, side + 2);
  if (i == 2 || i == 3) {
    zx_value bg = u_get(self, "_background");
    if (!u_is_null(bg)) {
      float min = zxv_as_number(vertical ? zxv_method0(bg, "getMinHeight")
                                         : zxv_method0(bg, "getMinWidth"));
      if (min > value) {
        value = min;
      }
    }
    float min = container_value(self, vertical) + a + b;
    value = value + a + b;
    return zxv_number(value < min ? min : value);
  }
  return zxv_number(i >= 4 ? value + (a + b) : value + a + b);
}

static float container_extent(zx_value self, float available, int axis) {
  float fill = axis ? u_num(self, "_fillY") : u_num(self, "_fillX");
  float minimum = container_value(self, axis),
        preferred = container_value(self, axis + 2);
  float maximum = container_value(self, axis + 4);
  float result = fill > 0 ? available * fill : fmin(preferred, available);
  if (result < minimum) {
    result = minimum;
  }
  if (maximum > 0 && result > maximum) {
    result = maximum;
  }
  return result;
}

static zx_value container_layout(zx_value self, zx_value args) {
  zx_value actor = u_get(self, "actor");
  if (u_is_null(actor)) {
    return zxv_undefined();
  }
  float x = container_value(self, 11), y = container_value(self, 12);
  float available_x = (float)u_num(self, "_width") - x - container_value(self, 13);
  float available_y = (float)u_num(self, "_height") - y - container_value(self, 10);
  float width = container_extent(self, available_x, 0),
        height = container_extent(self, available_y, 1);
  int align = u_num(self, "_align");
  if (align & 16) {
    x += available_x - width;
  } else if (!(align & 8)) {
    x += (available_x - width) / 2;
  }
  if (align & 2) {
    y += available_y - height;
  } else if (!(align & 4)) {
    y += (available_y - height) / 2;
  }
  scene_place_child(actor, x, y, width, height, zxv_truth(u_get(self, "_round")));
  return zxv_undefined();
}

static zx_value container_background(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), bg = u_at(args, 0);
  if (!zxv_equal(bg, u_get(self, "_background"))) {
    u_set(self, "_background", bg);
    if (zxv_length(args) == 1 || zxv_truth(u_at(args, 1))) {
      if (u_is_null(bg)) {
        zxv_method1(self, "pad", zxv_number(0));
      } else {
        gdx_invoke(self, "pad",
                   zxv_list(zxv_method0(bg, "getTopHeight"),
                            zxv_method0(bg, "getLeftWidth"),
                            zxv_method0(bg, "getBottomHeight"),
                            zxv_method0(bg, "getRightWidth")));
      }
      zxv_method0(self, "invalidate");
    }
  }
  return u_int(binding, 1) ? self : zxv_undefined();
}

static zx_value container_clip(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  zx_value enabled = zxv_length(args) ? u_at(args, 0) : zxv_boolean(1);
  u_set(self, "_clip", enabled);
  u_set(self, "transform", enabled);
  zxv_method0(self, "invalidate");
  return u_int(binding, 1) ? self : zxv_undefined();
}

static zx_value container_culling(zx_value self, zx_value args) {
  zx_value area = u_at(args, 0), actor = u_get(self, "actor");
  u_set(self, "cullingArea", area);
  if (!u_is_null(actor) && u_is_function(u_get(actor, "setCullingArea"))) {
    if (!u_is_null(area)) {
      zx_value local = u_get(self, "actorCulling");
      if (u_is_null(local)) {
        local = zxv_call0(zxv_import("./gdx.c", "Rectangle"));
        u_set(self, "actorCulling", local);
      }
      u_number(local, "x", (float)u_num(area, "x") - (float)u_num(actor, "x"));
      u_number(local, "y", (float)u_num(area, "y") - (float)u_num(actor, "y"));
      u_set(local, "width", u_get(area, "width"));
      u_set(local, "height", u_get(area, "height"));
      area = local;
    }
    zxv_method1(actor, "setCullingArea", area);
  }
  return zxv_undefined();
}

static zx_value container_child(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), old = u_get(self, "actor");
  int op = u_int(binding, 1);
  if (op == SG_ADD) {
    gdx_raise("UnsupportedOperationException",
              u_int(binding, 2) ? "Use ScrollPane#setActor."
                                : "Use Container#setActor.",
              0, 0, 0);
  }
  if (op == SG_REMOVE_AT) {
    zx_value removed = scene_children(binding, args);
    if (zxv_equal(removed, old)) {
      u_set(self, "actor", zxv_null());
    }
    return removed;
  }
  zx_value child = scene_actor_ref(u_at(args, 0));
  if (op == SG_REMOVE) {
    if (u_is_null(child)) {
      gdx_raise("IllegalArgumentException", "actor cannot be null.", 0, 0, 0);
    }
    if (!zxv_equal(child, old)) {
      return zxv_boolean(0);
    }
    u_set(self, "actor", zxv_null());
    return scene_children(binding, args);
  }
  if (zxv_equal(self, child)) {
    gdx_raise("IllegalArgumentException",
              u_int(binding, 2) ? "actor cannot be the ScrollPane."
                                : "actor cannot be the Container.",
              0, 0, 0);
  }
  if (!zxv_equal(old, child)) {
    if (!u_is_null(old)) {
      scene_children(zxv_list(self, zxv_number(SG_REMOVE)), zxv_list(old));
    }
    u_set(self, "actor", child);
    if (!u_is_null(child)) {
      scene_children(zxv_list(self, zxv_number(SG_ADD)), zxv_list(child));
    }
  }
  return zxv_undefined();
}

static zx_value container_new(zx_value state, zx_value args) {
  zx_value modes = u_at(state, 0), values = u_at(state, 1);
  zx_value self = widget_new(zxv_list(modes, zxv_number(1)), zxv_array());
  zx_value methods;
  if (gdx_class(self, "container", 0, &methods)) {
    gdx_identify(methods, SCENE_BASE "ui.Container");
    gdx_share_self(methods, "layout", container_layout);
    gdx_share_self(methods, "draw", table_draw);
    gdx_share(methods, "setClip", container_clip, 0, 0);
    gdx_share(methods, "clip", container_clip, 1, 0);
    gdx_share(methods, "setBackground", container_background, 0, 0);
    gdx_share(methods, "background", container_background, 1, 0);
    gdx_share_self(methods, "setCullingArea", container_culling);
    gdx_share(methods, "setActor", container_child, -1, 0);
    gdx_share(methods, "removeActor", container_child, SG_REMOVE, 0);
    gdx_share(methods, "removeActorAt", container_child, SG_REMOVE_AT, 0);
    gdx_share(methods, "addActor", container_child, SG_ADD, 0);
    gdx_share_again(methods, "addActorAt", "addActor");
    gdx_share_again(methods, "addActorBefore", "addActor");
    gdx_share_again(methods, "addActorAfter", "addActor");
    layout_methods(methods, 1);
    hook_share(methods, table_hooks);
    scene_share_set(methods, "_round", "setRound", 4);
    scene_share_read(methods, "_clip", "getClip");
    scene_share_read(methods, "_background", "getBackground");
    scene_share_read(methods, "actor", "getActor");
  }

  u_set(self, "actor", zxv_null());
  u_set(self, "_background", zxv_null());
  u_set(self, "_clip", zxv_boolean(0));
  u_set(self, "_round", zxv_boolean(1));
  u_set(self, "touchable", u_get(modes, "childrenOnly"));
  u_set(self, "transform", zxv_boolean(0));
  u_number(self, "_align", 0);
  u_number(self, "_fillX", 0);
  u_number(self, "_fillY", 0);
  u_set(self, "cache", u_at(state, 2));
  zx_value constraints =
      zxv_list(u_get(values, "minWidth"), u_get(values, "minHeight"),
               u_get(values, "prefWidth"), u_get(values, "prefHeight"));
  gdx_extend(constraints, zxv_length(constraints) + 10, u_get(values, "zero"));
  u_set(self, "constraints", constraints);
  u_set(self, "actorCulling", zxv_null());

  if (zxv_length(args)) {
    zxv_method1(self, "setActor", u_at(args, 0));
  }
  return self;
}
#endif
