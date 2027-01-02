#ifndef GDX_SCENE_CELLS_H
#define GDX_SCENE_CELLS_H

/* Constraint order is min/pref/max width and height, then top/left/bottom/right
 * for spacing and padding. Store the Value objects to preserve identity. */
static zx_value layout_read(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), constraints = u_get(self, "constraints");
  int index = u_int(binding, 1);
  if (index < 14) {
    zx_value value = u_at(constraints, index);
    return u_int(binding, 2) ? value : zxv_method1(value, "get", u_get(self, "actor"));
  }
  int side = index == 14 ? 11 : 10;
  zx_value actor = u_get(self, "actor");
  float a = zxv_as_number(zxv_method1(u_at(constraints, side), "get", actor));
  float b = zxv_as_number(zxv_method1(u_at(constraints, side + 2), "get", actor));
  return zxv_number(a + b);
}

/* The name libGDX gives to value I of a call that sets the SPAN constraints from OFFSET
 * on. */
static const char *layout_word(int offset, int span, int single, int i) {
  static const char *const words[] = {
      "minWidth",  "minHeight", "prefWidth", "prefHeight",  "maxWidth",
      "maxHeight", "spaceTop",  "spaceLeft", "spaceBottom", "spaceRight",
      "padTop",    "padLeft",   "padBottom", "padRight"};
  static const char *const sides[] = {"top", "left", "bottom", "right"};
  if (span == 1) {
    return words[offset];
  }
  if (span == 4) {
    return !single ? sides[i] : offset == 6 ? "space" : "pad";
  }
  if (span == 3) {
    i = offset;
  } else if (single) {
    return "size";
  }
  return i ? "height" : "width";
}

static zx_value layout_constrain(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), constraints = u_get(self, "constraints");
  int offset = u_int(binding, 1), span = u_int(binding, 2), n = zxv_length(args);
  if (n != 1 && !(n == 2 && (span == 2 || span == 6)) && !(n == 4 && span == 4)) {
    contract_error("IllegalArgumentException");
  }
  /* Validate the whole call before replacing any of the previous values. */
  zx_value values = zxv_array();
  for (int i = 0; i < n; i++) {
    zx_value value = u_at(args, i);
    if (u_is_null(value) || u_is_undefined(value)) {
      zx_value word = zxv_string(layout_word(offset, span, n == 1, i));
      gdx_raise_with("IllegalArgumentException", "",
                     zxv_concat(word, zxv_string(" cannot be null.")));
    }
    if (zxv_value_type(value) == ZXV_NUMBER) {
      float number = zxv_as_number(value);
      if (offset >= 6 && offset < 10 && number < 0) {
        zx_value word = zxv_string(layout_word(offset, span, n == 1, i));
        gdx_raise_with("IllegalArgumentException", "",
                       zxv_concat(zxv_concat(word, zxv_string(" cannot be < 0: ")),
                                  gdx_float_text(number)));
      }
      value = layout_cached(u_get(self, "cache"), number);
    }
    u_push(values, value);
  }
  int stride = span == 3 ? 2 : 1;
  for (int i = 0; i < span; i++) {
    zxv_set(constraints, zxv_number(offset + i * stride), u_at(values, i % n));
  }
  if (zxv_truth(u_get(self, "_tablePadding"))) {
    u_set(self, "sizeInvalid", zxv_boolean(1));
  }
  return self;
}

enum {
  LC_FILL,
  LC_GROW,
  LC_EXPAND,
  LC_UNIFORM,
  LC_ALIGN,
  LC_CENTER,
  LC_TOP,
  LC_BOTTOM,
  LC_LEFT,
  LC_RIGHT,
  LC_COLSPAN,
  LC_BOUNDS
};

static zx_value layout_flags(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), axis = u_int(binding, 2), n = zxv_length(args);
  if (op <= LC_UNIFORM) {
    for (int i = 0; i < 2; i++) {
      if (axis && i + 1 != axis) {
        continue;
      }
      double value = n ? u_at_number(args, n == 1 ? 0 : i) : 1;
      if (op == LC_FILL || op == LC_GROW) {
        if (i) {
          u_number(self, "_fillY", (float)value);
        } else {
          u_number(self, "_fillX", (float)value);
        }
      }
      if (op == LC_EXPAND || op == LC_GROW) {
        if (i) {
          u_number(self, "_expandY", gdx_i32(value));
        } else {
          u_number(self, "_expandX", gdx_i32(value));
        }
      }
      if (op == LC_UNIFORM) {
        if (i) {
          u_set(self, "_uniformY", zxv_boolean(value != 0));
        } else {
          u_set(self, "_uniformX", zxv_boolean(value != 0));
        }
      }
    }
  } else if (op == LC_COLSPAN) {
    u_number(self, "_colspan", u_int(args, 0));
  } else if (op == LC_BOUNDS) {
    static const char *const keys[] = {"actorX", "actorY", "actorWidth", "actorHeight"};
    for (int i = 0; i < 4; i++) {
      u_number(self, keys[i], (float)u_at_number(args, i));
    }
    return zxv_undefined();
  } else {
    const char *key = axis ? "lineAlign" : "_align";
    int align = u_num(self, key);
    if (op == LC_ALIGN) {
      align = u_int(args, 0);
    }
    if (op == LC_CENTER) {
      align = 1;
    }
    if (op == LC_TOP) {
      align = (align | 2) & ~4;
    }
    if (op == LC_BOTTOM) {
      align = (align | 4) & ~2;
    }
    if (op == LC_LEFT) {
      align = (align | 8) & ~16;
    }
    if (op == LC_RIGHT) {
      align = (align | 16) & ~8;
    }
    u_number(self, key, align);
  }
  return self;
}

static const char *cell_flags[] = {"_fillX",    "_fillY",    "_expandX", "_expandY",
                                   "_uniformX", "_uniformY", "_colspan", "_align"};
static const char *cell_edges[] = {"computedTop", "computedLeft", "computedBottom",
                                   "computedRight"};

static const char *const cell_bounds[] = {"actorX", "actorY", "actorWidth",
                                          "actorHeight"};

static zx_value layout_actor(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), table = u_get(self, "table"),
           old = u_get(self, "actor");
  int op = u_int(binding, 1);
  if (op == 1) {
    return zxv_boolean(!u_is_null(old));
  }
  if (op == 2) {
    if (u_is_null(table)) {
      contract_error("NullPointerException");
    }
    zxv_method0(table, "row");
    return zxv_undefined();
  }
  if (op == 3) {
    return u_is_null(old) ? zxv_string("com.badlogic.gdx.scenes.scene2d.ui.Cell")
                          : zxv_method0(old, "toString");
  }
  zx_value actor = scene_actor_ref(u_at(args, 0));
  if (!zxv_equal(old, actor)) {
    if (!u_is_null(old) && zxv_equal(u_get(old, "parent"), table)) {
      zxv_method0(old, "remove");
    }
    u_set(self, "actor", actor);
    if (!u_is_null(actor)) {
      if (u_is_null(table)) {
        contract_error("NullPointerException");
      }
      zxv_method1(table, "addActor", actor);
    }
  }
  return self;
}

static zx_value layout_reset(zx_value self, zx_value args) {
  zx_value defaults = u_get(self, "defaults");
  u_set(self, "actor", zxv_null());
  u_set(self, "table", zxv_null());
  u_set(self, "endRow", zxv_boolean(0));
  u_set(self, "constraints", zxv_method0(u_get(defaults, "constraints"), "slice"));
  for (int i = 0; i < 8; i++) {
    u_set(self, cell_flags[i], u_get(defaults, cell_flags[i]));
  }
  return zxv_undefined();
}

static zx_value container_measure(zx_value binding, zx_value args);

static const char *const layout_value_getters[] = {
    "getMinWidthValue",   "getMinHeightValue", "getPrefWidthValue",
    "getPrefHeightValue", "getMaxWidthValue",  "getMaxHeightValue",
    "getSpaceTopValue",   "getSpaceLeftValue", "getSpaceBottomValue",
    "getSpaceRightValue", "getPadTopValue",    "getPadLeftValue",
    "getPadBottomValue",  "getPadRightValue"};

static void layout_methods(zx_value methods, int container) {
  static const char *const names[] = {
      "minWidth",  "minHeight", "prefWidth", "prefHeight",  "maxWidth",
      "maxHeight", "spaceTop",  "spaceLeft", "spaceBottom", "spaceRight",
      "padTop",    "padLeft",   "padBottom", "padRight"};
  static const char *const getters[] = {
      "getMinWidth",    "getMinHeight",  "getPrefWidth", "getPrefHeight",
      "getMaxWidth",    "getMaxHeight",  "getSpaceTop",  "getSpaceLeft",
      "getSpaceBottom", "getSpaceRight", "getPadTop",    "getPadLeft",
      "getPadBottom",   "getPadRight",   "getPadX",      "getPadY"};
  for (int i = 0; i < 16; i++) {
    if (container && i >= 6 && i < 10) {
      continue;
    }
    if (container) {
      gdx_share(methods, getters[i], container_measure, i, 0);
    } else {
      gdx_share(methods, getters[i], layout_read, i, 0);
    }
    if (i < 14) {
      if (!container || i != 0) {
        gdx_share(methods, layout_value_getters[i], layout_read, i, 1);
      }
      gdx_share(methods, names[i], layout_constrain, i, 1);
    }
  }
  static const char *const groups[] = {"size",     "width",   "height", "minSize",
                                       "prefSize", "maxSize", "space",  "pad"};
  static const int offsets[] = {0, 0, 1, 0, 2, 4, 6, 10};
  static const int spans[] = {6, 3, 3, 2, 2, 2, 4, 4};
  for (int i = 0; i < 8; i++) {
    if (container && i == 6) {
      continue;
    }
    gdx_share(methods, groups[i], layout_constrain, offsets[i], spans[i]);
  }
  static const char *const flags[] = {"fill",  "grow",   "expand",  "uniform",
                                      "align", "center", "top",     "bottom",
                                      "left",  "right",  "colspan", "setActorBounds"};
  static const char *const across[] = {"fillX", "growX", "expandX", "uniformX"};
  static const char *const along[] = {"fillY", "growY", "expandY", "uniformY"};
  for (int i = 0; i < 12; i++) {
    if (container && i != LC_FILL && (i < LC_ALIGN || i > LC_RIGHT)) {
      continue;
    }
    gdx_share(methods, flags[i], layout_flags, i, 0);
    if (i < 4) {
      gdx_share(methods, across[i], layout_flags, i, 1);
      gdx_share(methods, along[i], layout_flags, i, 2);
    }
  }
  static const char *const reads[] = {"getFillX",   "getFillY",    "getExpandX",
                                      "getExpandY", "getUniformX", "getUniformY",
                                      "getColspan", "getAlign"};
  for (int i = 0; i < 8; i++) {
    if (container && i > 1 && i != 7) {
      continue;
    }
    scene_share_read(methods, cell_flags[i], reads[i]);
  }
}

static zx_value layout_cell_new(zx_value state, zx_value args) {
  zx_value defaults = u_get(state, "defaults"), self = zxv_object();
  u_set(self, "cache", u_get(state, "cache"));
  u_set(self, "defaults", defaults);
  layout_reset(self, args);
  zx_value methods;
  if (gdx_class(self, "layout_cell", 0, &methods)) {
    gdx_share_self(methods, "reset", layout_reset);
    gdx_share(methods, "setActor", layout_actor, 0, 0);
    gdx_share_again(methods, "clearActor", "setActor");
    gdx_share(methods, "hasActor", layout_actor, 1, 0);
    gdx_share(methods, "row", layout_actor, 2, 0);
    gdx_share(methods, "toString", layout_actor, 3, 0);
    scene_share_property(methods, "table", "getTable", "setTable", 7);
    scene_share_read(methods, "actor", "getActor");
    scene_share_read(methods, "endRow", "isEndRow");
    scene_share_read(methods, "_row", "getRow");
    scene_share_read(methods, "column", "getColumn");
    layout_methods(methods, 0);
    static const char *const padding[] = {"getComputedPadTop", "getComputedPadLeft",
                                          "getComputedPadBottom",
                                          "getComputedPadRight"};
    static const char *const setters[] = {"setActorX", "setActorY", "setActorWidth",
                                          "setActorHeight"};
    static const char *const measure[] = {"getActorX", "getActorY", "getActorWidth",
                                          "getActorHeight"};
    for (int i = 0; i < 4; i++) {
      scene_share_read(methods, cell_edges[i], padding[i]);
      scene_share_property(methods, cell_bounds[i], measure[i], setters[i], 0);
    }
    gdx_identify(methods, SCENE_BASE "ui.Cell");
  }

  u_number(self, "_row", 0);
  u_number(self, "column", 0);

  for (int i = 0; i < 4; i++) {
    u_number(self, cell_edges[i], 0);
    u_number(self, cell_bounds[i], 0);
  }
  return self;
}

static zx_value layout_cell_constructor(zx_value cache, zx_value values) {
  zx_value sizes = zxv_list(u_get(values, "minWidth"), u_get(values, "minHeight"),
                            u_get(values, "prefWidth"), u_get(values, "prefHeight"),
                            u_get(values, "maxWidth"), u_get(values, "maxHeight"));
  gdx_extend(sizes, zxv_length(sizes) + 8, u_get(values, "zero"));
  zx_value base = zxv_record(
      "constraints", sizes, "_fillX", zxv_number(0), "_fillY", zxv_number(0),
      "_expandX", zxv_number(0), "_expandY", zxv_number(0), "_uniformX", zxv_null(),
      "_uniformY", zxv_null(), "_align", zxv_number(1), "_colspan", zxv_number(1));
  zx_value state = zxv_record("cache", cache, "defaults", base);
  zx_value defaults = layout_cell_new(state, zxv_array());
  u_set(defaults, "defaults", defaults);
  u_set(state, "defaults", defaults);
  zx_value ctor = zxv_bind(layout_cell_new, state);
  u_set(ctor, "defaults", zxv_bind(scene_identity, defaults));
  return ctor;
}
#endif
