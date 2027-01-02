#ifndef GDX_SCENE_LIST_H
#define GDX_SCENE_LIST_H
#define LIST_STYLE SCENE_BASE "ui.List.ListStyle"

static zx_value list_caption(zx_value self, zx_value args) {
  if (!zxv_length(args)) {
    return zxv_method0(self, "_actorString");
  }
  zx_value item = u_at(args, 0);
  if (u_is_null(item)) {
    contract_error("NullPointerException");
  }
  return zxv_value_type(item) == ZXV_STRING ? item : zxv_method0(item, "toString");
}

static zx_value list_layout(zx_value self, zx_value args) {
  zx_value st = u_get(self, "_style"), font = u_get(st, "font"),
           sel = u_get(st, "selection"), bg = u_get(st, "background"),
           items = u_get(self, "_items");
  if (u_is_null(font) || u_is_null(sel)) {
    contract_error("NullPointerException");
  }
  float row = zxv_as_number(zxv_method0(font, "getCapHeight")) -
              2 * zxv_as_number(zxv_method0(font, "getDescent"));
  row += label_edge(sel, "getTopHeight") + label_edge(sel, "getBottomHeight");
  u_number(self, "_row", row);
  float width = 0, height = row * u_num(items, "size");
  zx_value layout = zxv_call0(zxv_import("./records.c", "GlyphLayout"));
  for (int i = 0; i < u_num(items, "size"); i++) {
    zx_value text =
        zxv_method1(self, "toString", zxv_method1(items, "get", zxv_number(i)));
    zxv_method2(layout, "setText", font, text);
    width = fmaxf(width, u_num(layout, "width"));
  }
  width += label_edge(sel, "getLeftWidth") + label_edge(sel, "getRightWidth");
  if (!u_is_null(bg)) {
    width =
        fmaxf(width + label_edge(bg, "getLeftWidth") + label_edge(bg, "getRightWidth"),
              label_edge(bg, "getMinWidth"));
    height = fmaxf(height + label_edge(bg, "getTopHeight") +
                       label_edge(bg, "getBottomHeight"),
                   label_edge(bg, "getMinHeight"));
  }
  u_number(self, "_prefW", width);
  u_number(self, "_prefH", height);
  return zxv_undefined();
}

static zx_value list_pref(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  zxv_method0(self, "validate");
  return u_get(self, u_int(binding, 1) ? "_prefH" : "_prefW");
}

static zx_value list_style(zx_value self, zx_value args) {
  if (u_is_null(u_at(args, 0))) {
    bar_invalid(zxv_string("style cannot be null."));
  }
  u_set(self, "_style", u_at(args, 0));
  return zxv_method0(self, "invalidateHierarchy");
}

static zx_value list_items(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), items = u_get(self, "_items"),
           sel = u_get(self, "_selection"), first = u_at(args, 0);
  int clear = u_int(binding, 1), box = u_int(binding, 2);
  if (clear && !u_num(items, "size")) {
    return zxv_undefined();
  }
  if (!clear && zxv_length(args) == 1 && u_is_null(first)) {
    bar_invalid(zxv_string("newItems cannot be null."));
  }
  double w = 0, h = 0;
  if (!clear) {
    w = zxv_as_number(zxv_method0(self, "getPrefWidth"));
    if (!box) {
      h = zxv_as_number(zxv_method0(self, "getPrefHeight"));
    }
  }
  if (clear || !zxv_equal(first, items)) {
    zxv_method0(items, "clear");
    if (!clear) {
      if (zxv_length(args) == 1 &&
          zxv_truth(u_get(first, "[[java:com.badlogic.gdx.utils.Array]]"))) {
        zxv_method1(items, "addAll", first);
      } else {
        zx_value src = zxv_length(args) == 1 && zxv_is_array(first) ? first : args;
        for (int i = 0; i < zxv_length(src); i++) {
          zxv_method1(items, "add", u_at(src, i));
        }
      }
    }
  }
  if (!box) {
    u_number(self, "_overIndex", -1);
    u_number(self, "_pressedIndex", -1);
  }
  if (clear) {
    zxv_method0(sel, "clear");
    if (box) {
      zxv_method0(zxv_method0(self, "getList"), "clearItems");
    }
  } else {
    zxv_method0(sel, "validate");
    if (box) {
      zxv_method1(zxv_method0(self, "getList"), "setItems", items);
    }
    zxv_method0(self, "invalidate");
  }
  if (clear || w != zxv_as_number(zxv_method0(self, "getPrefWidth")) ||
      (!box && h != zxv_as_number(zxv_method0(self, "getPrefHeight")))) {
    zxv_method0(self, "invalidateHierarchy");
  }
  return zxv_undefined();
}

static int list_index(zx_value self, float y) {
  zx_value bg = u_get(u_get(self, "_style"), "background");
  float h = zxv_as_number(zxv_method0(self, "getHeight"));
  h -= label_edge(bg, "getTopHeight") + label_edge(bg, "getBottomHeight");
  y -= label_edge(bg, "getBottomHeight");
  int i = gdx_i32((h - y) / (float)u_num(self, "_row"));
  return i < 0 || i >= u_num(u_get(self, "_items"), "size") ? -1 : i;
}

enum {
  LIST_SELECTED,
  LIST_INDEX,
  LIST_SET,
  LIST_SET_INDEX,
  LIST_AT,
  LIST_INDEX_AT,
  LIST_OVER,
  LIST_PRESSED
};

static zx_value list_select(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), items = u_get(self, "_items"),
           sel = u_get(self, "_selection"), v = u_at(args, 0);
  int op = u_int(binding, 1), count = u_num(items, "size");
  if (op == LIST_SELECTED) {
    return zxv_method0(sel, "first");
  }
  if (op == LIST_INDEX) {
    return zxv_truth(zxv_method0(sel, "isEmpty"))
               ? zxv_number(-1)
               : zxv_method2(items, "indexOf", zxv_method0(sel, "first"),
                             zxv_boolean(0));
  }
  if (op == LIST_SET) {
    if (zxv_truth(zxv_method2(items, "contains", v, zxv_boolean(0)))) {
      zxv_method1(sel, "set", v);
    } else if (count && zxv_truth(zxv_method0(sel, "getRequired"))) {
      zxv_method1(sel, "set", zxv_method0(items, "first"));
    } else {
      zxv_method0(sel, "clear");
    }
    return zxv_undefined();
  }
  if (op == LIST_SET_INDEX) {
    int i = u_int(args, 0);
    if (i < -1 || i >= count) {
      bar_invalid(
          zxv_concat(zxv_concat(zxv_concat(zxv_string("index must be >= -1 and < "),
                                           zxv_to_string(zxv_number(count))),
                                zxv_string(": ")),
                     zxv_to_string(v)));
    }
    if (i < 0) {
      zxv_method0(sel, "clear");
    } else {
      zxv_method1(sel, "set", zxv_method1(items, "get", v));
    }
    return zxv_undefined();
  }
  int i = op == LIST_OVER      ? u_num(self, "_overIndex")
          : op == LIST_PRESSED ? u_num(self, "_pressedIndex")
                               : list_index(self, u_at_number(args, 0));
  if (op == LIST_INDEX_AT) {
    return zxv_number(i);
  }
  return i == -1 ? zxv_null() : zxv_method1(items, "get", zxv_number(i));
}

static zx_value list_input(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), items = u_get(self, "_items"),
           selection = u_get(self, "_selection"), stage = zxv_method0(self, "getStage");
  int op = u_int(binding, 1), n = u_num(items, "size");
  if (op == INPUT_KEY_TYPED) {
    if (zxv_truth(u_get(self, "_typeToSelect"))) {
      double now = zxv_now();
      zx_value prefix = now > u_num(self, "_timeout") ? zxv_string("")
                                                      : u_get(self, "_prefix"),
               letter = u_at(args, 1);
      if (zxv_value_type(letter) != ZXV_STRING) {
        letter = zxv_char(u_int(args, 1));
      }
      prefix = zxv_concat(prefix, zxv_method0(letter, "toLowerCase"));
      u_set(self, "_prefix", prefix);
      u_number(self, "_timeout", now + 300);
      for (int i = 0; i < n; i++) {
        zx_value caption =
            zxv_method1(self, "toString", zxv_method1(items, "get", zxv_number(i)));
        if (zxv_truth(zxv_method1(zxv_method0(caption, "toLowerCase"), "startsWith",
                                  prefix))) {
          zxv_method1(self, "setSelectedIndex", zxv_number(i));
          break;
        }
      }
    }
    return zxv_boolean(0);
  }
  if (op == INPUT_KEY_DOWN) {
    if (!n) {
      return zxv_boolean(0);
    }
    int key = u_int(args, 1), i = zxv_as_number(zxv_method0(self, "getSelectedIndex"));
    if (key == 29 && selection_modifier(129, 130) &&
        zxv_truth(zxv_method0(selection, "getMultiple"))) {
      zxv_method0(selection, "clear");
      zxv_method1(selection, "addAll", items);
    } else if (key == 111) {
      if (!u_is_null(stage)) {
        zxv_method1(stage, "setKeyboardFocus", zxv_null());
      }
    } else {
      if (key == 3) {
        i = 0;
      } else if (key == 123) {
        i = n - 1;
      } else if (key == 20) {
        i = (i + 1) % n;
      } else if (key == 19) {
        i = i <= 0 ? n - 1 : i - 1;
      } else {
        return zxv_boolean(0);
      }
      zxv_method1(self, "setSelectedIndex", zxv_number(i));
    }
    return zxv_boolean(1);
  }
  int pointer = u_int(args, 3);
  if (op == INPUT_DOWN) {
    if (!pointer && !u_int(args, 4) &&
        !zxv_truth(zxv_method0(selection, "isDisabled"))) {
      if (!u_is_null(stage)) {
        zxv_method1(stage, "setKeyboardFocus", self);
      }
      int i = list_index(self, u_at_number(args, 2));
      if (i >= 0) {
        zxv_method1(selection, "choose", zxv_method1(items, "get", zxv_number(i)));
        u_number(self, "_pressedIndex", i);
      }
    }
    return zxv_boolean(1);
  }
  if (op == INPUT_UP || op == INPUT_EXIT) {
    if (!pointer && (op == INPUT_EXIT || !u_int(args, 4))) {
      u_number(self, "_pressedIndex", -1);
    }
    if (op == INPUT_EXIT && pointer == -1) {
      u_number(self, "_overIndex", -1);
    }
  } else {
    u_number(self, "_overIndex", list_index(self, u_at_number(args, 2)));
  }
  return op == INPUT_MOUSE ? zxv_boolean(0) : zxv_undefined();
}

static void list_tint(zx_value target, zx_value color, float alpha) {
  zxv_call_receiver(u_get(target, "setColor"), target,
                    zxv_list(u_get(color, "r"), u_get(color, "g"), u_get(color, "b"),
                             zxv_number((float)u_num(color, "a") * alpha)));
}

static void list_art(zx_value batch, zx_value art, float x, float y, float w, float h) {
  if (!u_is_null(art)) {
    zxv_call_receiver(
        u_get(art, "draw"), art,
        zxv_list(batch, zxv_number(x), zxv_number(y), zxv_number(w), zxv_number(h)));
  }
}

/* Arguments of each are the list, the batch and what the name says. */
static zx_value list_background(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), batch = u_at(args, 1),
           art = u_get(u_get(self, "_style"), "background");
  if (!u_is_null(art)) {
    list_tint(batch, zxv_method0(self, "getColor"), u_at_number(args, 2));
    list_art(batch, art, zxv_as_number(zxv_method0(self, "getX")),
             zxv_as_number(zxv_method0(self, "getY")),
             zxv_as_number(zxv_method0(self, "getWidth")),
             zxv_as_number(zxv_method0(self, "getHeight")));
  }
  return zxv_undefined();
}

static zx_value list_selection(zx_value unused, zx_value args) {
  list_art(u_at(args, 1), u_at(args, 2), u_at_number(args, 3), u_at_number(args, 4),
           u_at_number(args, 5), u_at_number(args, 6));
  return zxv_undefined();
}

/* Draws the text of an item, cut with three dots at WIDTH. */
static zx_value list_text(zx_value self, zx_value batch, zx_value font, zx_value text,
                          zx_value x, zx_value y, zx_value width) {
  return zxv_call_receiver(
      u_get(font, "draw"), font,
      zxv_list(batch, text, x, y, zxv_number(0), zxv_number(zxv_length(text)), width,
               u_get(self, "_alignment"), zxv_boolean(0), zxv_string("...")));
}

static zx_value list_item(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  return list_text(self, u_at(args, 1), u_at(args, 2),
                   zxv_method1(self, "toString", u_at(args, 4)), u_at(args, 5),
                   u_at(args, 6), u_at(args, 7));
}

enum { LIST_BACKGROUND, LIST_SELECTION, LIST_ITEM };

static zx_value list_draw(zx_value self, zx_value args) {
  zxv_method0(self, "validate");
  zx_value batch = u_at(args, 0), st = u_get(self, "_style"), font = u_get(st, "font"),
           bg = u_get(st, "background"), sel = u_get(st, "selection"),
           items = u_get(self, "_items"), area = u_get(self, "_cull"),
           normal = u_get(st, "fontColorUnselected");
  hook_call(self, list_hooks, LIST_BACKGROUND, zxv_list(batch, u_at(args, 1)));
  float alpha = u_at_number(args, 1), x = zxv_as_number(zxv_method0(self, "getX")),
        y = zxv_as_number(zxv_method0(self, "getY")),
        w = zxv_as_number(zxv_method0(self, "getWidth")),
        top = zxv_as_number(zxv_method0(self, "getHeight")), row = u_num(self, "_row");
  list_tint(batch, zxv_method0(self, "getColor"), alpha);
  if (!u_is_null(bg)) {
    x += label_edge(bg, "getLeftWidth");
    top -= label_edge(bg, "getTopHeight");
    w -= label_edge(bg, "getLeftWidth") + label_edge(bg, "getRightWidth");
  }
  float dx = label_edge(sel, "getLeftWidth"),
        dy = label_edge(sel, "getTopHeight") -
             zxv_as_number(zxv_method0(font, "getDescent")),
        width = w - dx - label_edge(sel, "getRightWidth");
  list_tint(font, normal, alpha);
  for (int i = 0; i < u_num(items, "size"); i++, top -= row) {
    if (!u_is_null(area) && (top - row > u_num(area, "y") + u_num(area, "height") ||
                             top < u_num(area, "y"))) {
      if (top < u_num(area, "y")) {
        break;
      }
      continue;
    }
    zx_value item = zxv_method1(items, "get", zxv_number(i)), art = zxv_null();
    int selected = zxv_truth(zxv_method1(u_get(self, "_selection"), "contains", item));
    if (i == u_num(self, "_pressedIndex") && !u_is_null(u_get(st, "down"))) {
      art = u_get(st, "down");
    } else if (selected) {
      art = sel;
      list_tint(font, u_get(st, "fontColorSelected"), alpha);
    } else if (i == u_num(self, "_overIndex")) {
      art = u_get(st, "over");
    }
    hook_call(self, list_hooks, LIST_SELECTION,
              zxv_list(batch, art, zxv_number(x), zxv_number(y + top - row),
                       zxv_number(w), zxv_number(row)));
    hook_call(self, list_hooks, LIST_ITEM,
              zxv_list(batch, font, zxv_number(i), item, zxv_number(x + dx),
                       zxv_number(y + top - dy), zxv_number(width)));
    if (selected) {
      list_tint(font, normal, alpha);
    }
  }
  return zxv_undefined();
}

static zx_value list_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  zx_value first = u_at(args, 0);
  zxv_method1(self, "setStyle",
              is_skin(first) ? skin_style(args, 0, LIST_STYLE, "default") : first);
  scene_fit(self);
  return zxv_undefined();
}

static zx_value list_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(binding, zxv_array());
  zx_value items = zxv_call0(zxv_import("./collections.c", "Array")),
           sel = array_selection_new(zxv_null(), zxv_list(items));
  u_set(self, "_items", items);
  u_set(self, "_selection", sel);
  zxv_method1(sel, "setActor", self);
  zxv_method1(sel, "setRequired", zxv_boolean(1));
  u_number(self, "_overIndex", -1);
  u_number(self, "_pressedIndex", -1);
  u_number(self, "_alignment", 8);
  u_set(self, "_cull", zxv_null());
  u_set(self, "_typeToSelect", zxv_boolean(0));
  u_set(self, "_prefix", zxv_string(""));
  u_number(self, "_timeout", 0);

  zx_value shared;
  if (gdx_class(self, "list", 0, &shared)) {
    static const char *const methods[] = {
        "getSelected", "getSelectedIndex", "setSelected", "setSelectedIndex",
        "getItemAt",   "getItemIndexAt",   "getOverItem", "getPressedItem"};
    gdx_share_self(shared, "draw", list_draw);
    gdx_share_again(shared, "_actorString", "toString");
    gdx_share_self(shared, "toString", list_caption);
    gdx_share_self(shared, "setStyle", list_style);
    gdx_share_self(shared, "layout", list_layout);
    gdx_share(shared, "getPrefWidth", list_pref, 0, 0);
    gdx_share(shared, "getPrefHeight", list_pref, 1, 0);
    gdx_share(shared, "setItems", list_items, 0, 0);
    gdx_share(shared, "clearItems", list_items, 1, 0);
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], list_select, i, 0);
    }
    gdx_implement(shared, SCENE_BASE "ui.Styleable");
    gdx_implement(shared, SCENE_BASE "utils.Cullable");
    scene_share_read(shared, "_items", "getItems");
    scene_share_read(shared, "_style", "getStyle");
    scene_share_read(shared, "_row", "getItemHeight");
    scene_share_property(shared, "_alignment", "getAlignment", "setAlignment", 1);
    scene_share_property(shared, "_selection", "getSelection", "setSelection", 5);
    scene_share_property(shared, "_cull", "getCullingArea", "setCullingArea", 5);
    scene_share_set(shared, "_typeToSelect", "setTypeToSelect", 4);
    hook_share(shared, list_hooks);
    scene_share_read(shared, "_keys", "getKeyListener");
    gdx_identify(shared, SCENE_BASE "ui.List");
  }

  u_set(self, "_given", args);
  zx_value keys =
               listener_new(zxv_list(zxv_null(), zxv_number(INPUT_BASE)), zxv_array()),
           pointer =
               listener_new(zxv_list(zxv_null(), zxv_number(INPUT_BASE)), zxv_array());
  int events[] = {INPUT_KEY_DOWN, INPUT_KEY_TYPED, INPUT_DOWN, INPUT_UP,
                  INPUT_MOVE,     INPUT_MOUSE,     INPUT_EXIT};
  for (int i = 0; i < u_count(events); i++) {
    int op = events[i];
    u_set(op >= INPUT_KEY_DOWN ? keys : pointer, input_methods[op],
          u_bind(list_input, self, op, 0));
  }
  u_set(self, "_keys", keys);

  zxv_method1(self, "addListener", keys);
  zxv_method1(self, "addListener", pointer);
  scene_start(self, zxv_bind(list_begin, self));

  return self;
}
#endif
