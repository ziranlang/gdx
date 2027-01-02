#ifndef GDX_SCENE_SELECT_BOX_H
#define GDX_SCENE_SELECT_BOX_H
#define SELECT_STYLE SCENE_BASE "ui.SelectBox.SelectBoxStyle"
#define SELECT_PANE SCENE_BASE "ui.SelectBox.SelectBoxScrollPane"

static float select_width(zx_value bg, float width) {
  return u_is_null(bg) ? width
                       : fmaxf(width + label_edge(bg, "getLeftWidth") +
                                   label_edge(bg, "getRightWidth"),
                               label_edge(bg, "getMinWidth"));
}

static float select_height(zx_value bg) {
  return label_edge(bg, "getTopHeight") + label_edge(bg, "getBottomHeight");
}

static float select_measure(zx_value self, int selected) {
  zx_value font = u_get(u_get(self, "_style"), "font"), items = u_get(self, "_items"),
           layout = zxv_call0(zxv_import("./records.c", "GlyphLayout"));
  float width = 0;
  int n = selected ? 1 : u_num(items, "size");
  for (int i = 0; i < n; i++) {
    zx_value item = selected ? zxv_method0(self, "getSelected")
                             : zxv_method1(items, "get", zxv_number(i));
    if (selected && u_is_null(item)) {
      continue;
    }
    zxv_method2(layout, "setText", font, zxv_method1(self, "toString", item));
    width = fmaxf(width, u_num(layout, "width"));
  }
  return width;
}

static zx_value select_max(zx_value self, zx_value args) {
  return zxv_number(select_width(u_get(u_get(self, "_style"), "background"),
                                 select_measure(self, 0)));
}

static zx_value select_layout(zx_value self, zx_value args) {
  zx_value st = u_get(self, "_style"), font = u_get(st, "font"),
           bg = u_get(st, "background"), pane = u_get(self, "_pane");
  float h = select_height(bg) + zxv_as_number(zxv_method0(font, "getCapHeight")) -
            2 * zxv_as_number(zxv_method0(font, "getDescent"));
  u_number(self, "_prefH",
           u_is_null(bg) ? h : fmaxf(h, label_edge(bg, "getMinHeight")));
  int selected = zxv_truth(u_get(self, "_selectedWidth"));
  float w = select_measure(self, selected);
  if (selected) {
    w += label_edge(bg, "getLeftWidth") + label_edge(bg, "getRightWidth");
  } else {
    zx_value sel = u_get(u_get(st, "listStyle"), "selection"),
             scroll = u_get(st, "scrollStyle");
    float sw =
        select_width(u_get(scroll, "background"), w + label_edge(sel, "getLeftWidth") +
                                                      label_edge(sel, "getRightWidth"));
    if (u_is_null(pane) || !zxv_truth(zxv_method0(pane, "isScrollingDisabledY"))) {
      sw += fmaxf(label_edge(u_get(scroll, "vScroll"), "getMinWidth"),
                  label_edge(u_get(scroll, "vScrollKnob"), "getMinWidth"));
    }
    w = fmaxf(select_width(bg, w), sw);
  }
  u_number(self, "_prefW", w);
  return zxv_undefined();
}

static zx_value select_style(zx_value self, zx_value args) {
  zx_value st = u_at(args, 0), pane = u_get(self, "_pane");
  if (u_is_null(st)) {
    bar_invalid(zxv_string("style cannot be null."));
  }
  u_set(self, "_style", st);
  if (!u_is_null(pane)) {
    zxv_method1(pane, "setStyle", u_get(st, "scrollStyle"));
    zxv_method1(zxv_method0(self, "getList"), "setStyle", u_get(st, "listStyle"));
  }
  return zxv_method0(self, "invalidateHierarchy");
}

static zx_value select_change(zx_value self, zx_value args) {
  if (zxv_truth(u_get(self, "_selectedWidth"))) {
    zxv_method0(self, "invalidateHierarchy");
  }
  return selection_fire(u_get(self, "_selection"), args);
}

static zx_value select_set(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), items = u_get(self, "_items"),
           sel = u_get(self, "_selection"), item = u_at(args, 0);
  if (u_int(binding, 1)) {
    item = zxv_method1(items, "get", item);
  } else if (!zxv_truth(zxv_method2(items, "contains", item, zxv_boolean(0)))) {
    if (!u_num(items, "size")) {
      return zxv_method0(sel, "clear");
    }
    item = zxv_method0(items, "first");
  }
  return zxv_method1(sel, "set", item);
}

enum {
  SELECT_BACKGROUND,
  SELECT_COLOR,
  SELECT_ITEM,
  SELECT_PANE_NEW,
  SELECT_SHOW,
  SELECT_HIDE
};

static int select_is(zx_value self, zx_value actor, const char *question) {
  return zxv_truth(gdx_invoke(actor, question, zxv_array()));
}

/* Arguments of each are the select box and what the name says. */
static zx_value select_background(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), st = u_get(self, "_style");
  if (select_is(self, self, "isDisabled") &&
      !u_is_null(u_get(st, "backgroundDisabled"))) {
    return u_get(st, "backgroundDisabled");
  }
  if (select_is(self, u_get(self, "_pane"), "hasParent") &&
      !u_is_null(u_get(st, "backgroundOpen"))) {
    return u_get(st, "backgroundOpen");
  }
  if (select_is(self, self, "isOver") && !u_is_null(u_get(st, "backgroundOver"))) {
    return u_get(st, "backgroundOver");
  }
  return u_get(st, "background");
}

static zx_value select_color(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), st = u_get(self, "_style");
  if (select_is(self, self, "isDisabled") &&
      !u_is_null(u_get(st, "disabledFontColor"))) {
    return u_get(st, "disabledFontColor");
  }
  if (!u_is_null(u_get(st, "overFontColor")) &&
      (select_is(self, self, "isOver") ||
       select_is(self, u_get(self, "_pane"), "hasParent"))) {
    return u_get(st, "overFontColor");
  }
  return u_get(st, "fontColor");
}

static zx_value select_item(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  return list_text(self, u_at(args, 1), u_at(args, 2),
                   zxv_method1(self, "toString", u_at(args, 3)), u_at(args, 4),
                   u_at(args, 5), u_at(args, 6));
}

static zx_value select_draw(zx_value self, zx_value args) {
  zxv_method0(self, "validate");
  zx_value batch = u_at(args, 0), font = u_get(u_get(self, "_style"), "font"),
           bg = zxv_method0(self, "getBackgroundDrawable"),
           color = zxv_method0(self, "getFontColor"),
           item = zxv_method0(self, "getSelected");
  float alpha = u_at_number(args, 1), x = u_num(self, "x"), y = u_num(self, "y"),
        w = u_num(self, "_width"), h = u_num(self, "_height");
  list_tint(batch, zxv_method0(self, "getColor"), alpha);
  list_art(batch, bg, x, y, w, h);
  if (!u_is_null(item)) {
    float left = label_edge(bg, "getLeftWidth");
    w -= left + label_edge(bg, "getRightWidth");
    h -= select_height(bg);
    x += left;
    y += (int)(h / 2 + label_edge(bg, "getBottomHeight") +
               u_num(zxv_method0(font, "getData"), "capHeight") / 2);
    list_tint(font, color, alpha);
    hook_call(self, select_hooks, SELECT_ITEM,
              zxv_list(batch, font, item, zxv_number(x), zxv_number(y), zxv_number(w)));
  }
  return zxv_undefined();
}

static void select_detach(zx_value pane) {
  zx_value stage = u_get(pane, "stage");
  if (!u_is_null(stage)) {
    zxv_method1(stage, "removeCaptureListener", u_get(pane, "_hideListener"));
    zxv_method1(stage, "removeListener",
                zxv_method0(u_get(pane, "_list"), "getKeyListener"));
  }
}

/* setStage of the scroll pane and of the select box. */
static zx_value select_pane_enter(zx_value unused, zx_value args) {
  select_detach(hook_self(args));
  return actor_enter(unused, args);
}

static zx_value select_enter(zx_value unused, zx_value args) {
  if (u_is_null(u_at(args, 1))) {
    zxv_method0(u_get(hook_self(args), "_pane"), "hide");
  }
  return actor_enter(unused, args);
}

static zx_value select_fade(zx_value args, int show) {
  zx_value pane = u_at(args, 1), actions = u_get(hook_self(args), "_actionsFactory"),
           fade = u_get(zxv_import("./math.c", "Interpolation"), "fade");
  u_number(zxv_method0(pane, "getColor"), "a", show ? 0 : 1);
  zx_value action =
      show ? zxv_method2(actions, "fadeIn", zxv_number(0.3f), fade)
           : zxv_method2(actions, "sequence",
                         zxv_method2(actions, "fadeOut", zxv_number(0.15f), fade),
                         zxv_method0(actions, "removeActor"));
  zxv_method1(pane, "addAction", action);
  return zxv_undefined();
}

static zx_value select_on_show(zx_value unused, zx_value args) {
  return select_fade(args, 1);
}

static zx_value select_on_hide(zx_value unused, zx_value args) {
  return select_fade(args, 0);
}

static zx_value select_hide(zx_value pane, zx_value args) {
  zx_value list = u_get(pane, "_list"), stage = u_get(pane, "stage");
  if (!zxv_truth(zxv_method0(list, "isTouchable")) ||
      !zxv_truth(zxv_method0(pane, "hasParent"))) {
    return zxv_undefined();
  }
  zxv_method1(list, "setTouchable", u_get(list, "disabled"));
  if (!u_is_null(stage)) {
    select_detach(pane);
    zx_value previous = u_get(pane, "_previous"),
             focus = zxv_method0(stage, "getScrollFocus");
    if (!u_is_null(previous) && u_is_null(zxv_method0(previous, "getStage"))) {
      previous = zxv_null();
    }
    if (u_is_null(focus) || zxv_truth(zxv_method1(pane, "isAscendantOf", focus))) {
      zxv_method1(stage, "setScrollFocus", previous);
    }
  }
  zxv_method0(pane, "clearActions");
  hook_call(u_get(pane, "_box"), select_hooks, SELECT_HIDE, zxv_list(pane));
  return zxv_undefined();
}

static zx_value select_show(zx_value pane, zx_value args) {
  zx_value list = u_get(pane, "_list"), box = u_get(pane, "_box"),
           stage = u_at(args, 0);
  if (zxv_truth(zxv_method0(list, "isTouchable"))) {
    return zxv_undefined();
  }
  zxv_method1(stage, "addActor", pane);
  zxv_method1(stage, "addCaptureListener", u_get(pane, "_hideListener"));
  zxv_method1(stage, "addListener", zxv_method0(list, "getKeyListener"));
  zx_value point = zxv_method1(box, "localToStageCoordinates",
                               zxv_call0(zxv_import("./gdx.c", "Vector2")));
  u_set(pane, "_stagePosition", point);
  float row = u_value_number(zxv_method0(list, "getItemHeight")),
        n = u_num(u_get(box, "_items"), "size"), limit = u_num(pane, "_maxRows"),
        h = row * (limit <= 0 ? n : fminf(n, limit)) +
            select_height(u_get(zxv_method0(pane, "getStyle"), "background")) +
            select_height(u_get(zxv_method0(list, "getStyle"), "background"));
  float below = u_num(point, "y"),
        above = zxv_as_number(zxv_method0(stage, "getHeight")) - below -
                u_num(box, "_height");
  int up = h > below && above > below;
  h = up ? fminf(h, above) : fminf(h, below);
  zxv_method1(pane, "setY", zxv_number(up ? below + u_num(box, "_height") : below - h));
  zxv_method1(pane, "setHeight", zxv_number(h));
  zxv_method0(pane, "validate");
  float w = fmaxf(zxv_as_number(zxv_method0(pane, "getPrefWidth")),
                  u_num(box, "_width")),
        x = u_num(point, "x");
  zxv_method1(pane, "setWidth", zxv_number(w));
  if (x + w > zxv_as_number(zxv_method0(stage, "getWidth"))) {
    x = fmaxf(0, x - w + u_num(box, "_width") + 1);
  }
  zxv_method1(pane, "setX", zxv_number(x));
  zxv_method0(pane, "validate");
  zx_value zero = zxv_number(0);
  float y = u_num(list, "_height") -
            zxv_as_number(zxv_method0(box, "getSelectedIndex")) * row - row / 2;
  gdx_invoke(pane, "scrollTo",
             zxv_list(zero, zxv_number(y), zero, zero, zxv_boolean(1), zxv_boolean(1)));
  zxv_method0(pane, "updateVisualScroll");
  zx_value focus = zxv_method0(stage, "getScrollFocus");
  u_set(pane, "_previous",
        !u_is_null(focus) && !zxv_truth(zxv_method1(focus, "isDescendantOf", pane))
            ? focus
            : zxv_null());
  zxv_method1(stage, "setScrollFocus", pane);
  zxv_method1(u_get(list, "_selection"), "set", zxv_method0(box, "getSelected"));
  zxv_method1(list, "setTouchable", u_get(list, "enabled"));
  zxv_method0(pane, "clearActions");
  hook_call(box, select_hooks, SELECT_SHOW, zxv_list(pane, zxv_boolean(!up)));
  return zxv_undefined();
}

static zx_value select_popup(zx_value self, zx_value args) {
  zx_value stage = u_get(self, "stage");
  if (!u_is_null(stage) && u_num(u_get(self, "_items"), "size")) {
    zxv_method1(u_get(self, "_pane"), "show", stage);
  }
  return zxv_undefined();
}

static zx_value select_down(zx_value self, zx_value args) {
  zx_value pane = u_get(self, "_pane");
  if ((!u_int(args, 3) && u_int(args, 4)) || zxv_truth(u_get(self, "_disabled"))) {
    return zxv_boolean(0);
  }
  if (zxv_truth(zxv_method0(pane, "hasParent"))) {
    zxv_method0(self, "hideScrollPane");
  } else {
    zxv_method0(self, "showScrollPane");
  }
  return zxv_boolean(1);
}

static zx_value select_listener(zx_value binding, zx_value args) {
  zx_value pane = u_at(binding, 0), list = u_get(pane, "_list"),
           box = u_get(pane, "_box"), event = u_at(args, 0),
           selection = u_get(box, "_selection");
  int op = u_int(binding, 1);
  if (op == INPUT_KEY_DOWN) {
    int key = u_int(args, 1);
    if (key == 66 || key == 160) {
      zxv_method1(selection, "choose", zxv_method0(list, "getSelected"));
    } else if (key != 111) {
      return zxv_boolean(0);
    }
    zxv_method0(pane, "hide");
    zxv_method0(event, "stop");
    return zxv_boolean(1);
  }
  if (op == INPUT_MOUSE) {
    int i = zxv_as_number(zxv_method1(list, "getItemIndexAt", u_at(args, 2)));
    if (i >= 0) {
      zxv_method1(list, "setSelectedIndex", zxv_number(i));
    }
    return zxv_boolean(1);
  }
  if (op == INPUT_DOWN || op == INPUT_EXIT) {
    zx_value target =
        op == INPUT_DOWN ? zxv_method0(event, "getTarget") : u_at(args, 4);
    if (u_is_null(target) || !zxv_truth(zxv_method1(pane, "isAscendantOf", target))) {
      zx_value selected = zxv_method0(box, "getSelected");
      if (!u_is_null(selected) || op == INPUT_DOWN) {
        zxv_method1(u_get(list, "_selection"), "set", selected);
      }
      if (op == INPUT_DOWN) {
        zxv_method0(pane, "hide");
      }
    }
    return op == INPUT_DOWN ? zxv_boolean(0) : zxv_undefined();
  }
  zx_value selected = zxv_method0(list, "getSelected");
  if (!u_is_null(selected)) {
    zxv_method1(zxv_method0(selection, "items"), "clear", zxv_number(51));
  }
  zxv_method1(selection, "choose", selected);
  return zxv_method0(pane, "hide");
}

static zx_value select_act(zx_value pane, zx_value args) {
  scroll_tick(pane, args);
  zxv_method0(pane, "toFront");
  return zxv_undefined();
}

/* A list shows an item as its select box does. */
static zx_value select_caption(zx_value binding, zx_value args) {
  return zxv_length(args) ? zxv_method1(u_at(binding, 0), "toString", u_at(args, 0))
                          : zxv_call0(u_at(binding, 1));
}

static zx_value select_list_new(zx_value unused, zx_value args) {
  zx_value box = u_get(hook_self(args), "_box"),
           list = zxv_call1(scene_list_type, u_get(u_get(box, "_style"), "listStyle"));
  u_set(list, "toString",
        zxv_bind(select_caption, zxv_list(box, u_get(list, "toString"))));
  return list;
}

static zx_value select_pane_begin(zx_value pane, zx_value args) {
  zxv_method2(pane, "setOverscroll", zxv_boolean(0), zxv_boolean(0));
  zxv_method1(pane, "setFadeScrollBars", zxv_boolean(0));
  zxv_method2(pane, "setScrollingDisabled", zxv_boolean(1), zxv_boolean(0));
  zx_value list = zxv_method0(pane, "newList");
  u_set(pane, "_list", list);
  zxv_method1(list, "setTouchable", u_get(list, "disabled"));
  zxv_method1(list, "setTypeToSelect", zxv_boolean(1));
  zxv_method1(pane, "setActor", list);
  zx_value click = zxv_method0(pane, "_clickType"),
           exit =
               listener_new(zxv_list(zxv_null(), zxv_number(INPUT_BASE)), zxv_array()),
           hide =
               listener_new(zxv_list(zxv_null(), zxv_number(INPUT_BASE)), zxv_array());
  u_set(click, "clicked", u_bind(select_listener, pane, -1, 0));
  u_set(click, "mouseMoved", u_bind(select_listener, pane, INPUT_MOUSE, 0));
  zxv_method1(list, "addListener", click);
  u_set(exit, "exit", u_bind(select_listener, pane, INPUT_EXIT, 0));
  zxv_method1(pane, "addListener", exit);
  u_set(hide, "touchDown", u_bind(select_listener, pane, INPUT_DOWN, 0));
  u_set(hide, "keyDown", u_bind(select_listener, pane, INPUT_KEY_DOWN, 0));
  u_set(pane, "_hideListener", hide);
  return zxv_undefined();
}

static zx_value select_pane_new(zx_value binding, zx_value args) {
  int later = scene_later;
  scene_later = 0;
  zx_value box = scene_actor_ref(u_at(args, 0)),
           style = u_get(u_get(box, "_style"), "scrollStyle");
  scene_later = later;
  zx_value pane = scroll_new(zxv_list(u_at(binding, 0), zxv_number(1)),
                             zxv_list(zxv_null(), style));
  u_set(pane, "_box", box);
  u_set(pane, "_list", zxv_null());
  u_set(pane, "_clickType", u_at(binding, 1));
  u_number(pane, "_maxRows", 0);

  zx_value methods;
  if (gdx_class(pane, "select_pane", 0, &methods)) {
    gdx_share_self(methods, "act", select_act);
    gdx_share_self(methods, "draw", select_pane_draw);
    gdx_share_self(methods, "show", select_show);
    gdx_share_self(methods, "hide", select_hide);
    scene_share_read(methods, "_box", "getSelectBox");
    scene_share_read(methods, "_list", "getList");
    hook_share(methods, select_pane_hooks);
    gdx_identify(methods, SELECT_PANE);
  }

  scene_start(pane, zxv_bind(select_pane_begin, pane));
  return pane;
}

static zx_value select_config(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), pane = u_get(self, "_pane"), value = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == 0) {
    if (zxv_truth(value) && !zxv_truth(u_get(self, "_disabled"))) {
      zxv_method0(self, "hideScrollPane");
    }
    u_set(self, "_disabled", value);
  } else if (op == 1) {
    zxv_method2(pane, "setScrollingDisabled", zxv_boolean(1), value);
    zxv_method0(self, "invalidateHierarchy");
  } else if (op == 2) {
    u_number(pane, "_maxRows", u_int(args, 0));
  } else {
    return u_get(pane, "_maxRows");
  }
  return zxv_undefined();
}

/* The list and hiding are those of the scroll pane. */
static zx_value select_list(zx_value self, zx_value args) {
  return u_get(u_get(self, "_pane"), "_list");
}

static zx_value select_close(zx_value self, zx_value args) {
  return zxv_method0(u_get(self, "_pane"), "hide");
}

static zx_value select_over(zx_value self, zx_value args) {
  return zxv_method0(u_get(self, "_click"), "isOver");
}

static zx_value select_pane_make(zx_value unused, zx_value args) {
  return zxv_call1(scene_pane_type, hook_self(args));
}

static zx_value select_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  zx_value selection = u_get(self, "_selection"),
           click = zxv_method0(self, "_clickType");
  zxv_method1(self, "setStyle", skin_style(args, 0, SELECT_STYLE, "default"));
  scene_fit(self);
  zxv_method1(selection, "setActor", self);
  zxv_method1(selection, "setRequired", zxv_boolean(1));
  u_set(self, "_pane", zxv_method0(self, "newScrollPane"));
  u_set(self, "_click", click);
  u_set(click, "touchDown", zxv_bind(select_down, self));
  zxv_method1(self, "addListener", click);
  return zxv_undefined();
}

static zx_value select_box_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(zxv_list(u_at(binding, 0), zxv_number(0)), zxv_array()),
           items = zxv_call0(zxv_import("./collections.c", "Array")),
           selection = array_selection_new(zxv_null(), zxv_list(items));
  u_set(self, "_items", items);
  u_set(self, "_selection", selection);
  u_set(self, "_pane", zxv_null());
  u_number(self, "_alignment", 8);
  u_set(self, "_disabled", zxv_boolean(0));
  u_set(self, "_selectedWidth", zxv_boolean(0));

  zx_value shared;
  if (gdx_class(self, "select_box", 0, &shared)) {
    static const char *const methods[] = {"setDisabled", "setScrollingDisabled",
                                          "setMaxListCount", "getMaxListCount"};
    gdx_share_self(shared, "getList", select_list);
    gdx_share(shared, "getSelected", list_select, LIST_SELECTED, 0);
    gdx_share(shared, "getSelectedIndex", list_select, LIST_INDEX, 0);
    gdx_share(shared, "setSelected", select_set, 0, 0);
    gdx_share(shared, "setSelectedIndex", select_set, 1, 0);
    gdx_share(shared, "setItems", list_items, 0, 1);
    gdx_share(shared, "clearItems", list_items, 1, 1);
    gdx_share_self(shared, "layout", select_layout);
    gdx_share(shared, "getPrefWidth", list_pref, 0, 0);
    gdx_share(shared, "getPrefHeight", list_pref, 1, 0);
    gdx_share_self(shared, "getMaxSelectedPrefWidth", select_max);
    gdx_share_self(shared, "setStyle", select_style);
    gdx_share_self(shared, "draw", select_draw);
    gdx_share_again(shared, "_actorString", "toString");
    gdx_share_self(shared, "toString", list_caption);
    gdx_share_self(shared, "isOver", select_over);
    gdx_share_self(shared, "showScrollPane", select_popup);
    gdx_share_again(shared, "showList", "showScrollPane");
    gdx_share_self(shared, "hideScrollPane", select_close);
    gdx_share_again(shared, "hideList", "hideScrollPane");
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], select_config, i, 0);
    }
    gdx_implement(shared, SCENE_BASE "ui.Styleable");
    gdx_implement(shared, SCENE_BASE "utils.Disableable");
    scene_share_property(shared, "_selectedWidth", "getSelectedPrefWidth",
                         "setSelectedPrefWidth", 4);
    scene_share_read(shared, "_disabled", "isDisabled");
    scene_share_read(shared, "_items", "getItems");
    scene_share_read(shared, "_selection", "getSelection");
    scene_share_read(shared, "_style", "getStyle");
    scene_share_read(shared, "_pane", "getScrollPane");
    scene_share_read(shared, "_click", "getClickListener");
    scene_share_set(shared, "_alignment", "setAlignment", 1);
    hook_share(shared, select_hooks);
    gdx_identify(shared, SCENE_BASE "ui.SelectBox");
  }

  u_set(self, "_clickType", u_at(binding, 1));
  u_set(self, "_actionsFactory", u_at(binding, 2));
  u_set(self, "_click", zxv_null());
  u_set(selection, "fireChangeEvent", zxv_bind(select_change, self));

  u_set(self, "_given", args);

  scene_start(self, zxv_bind(select_begin, self));
  return self;
}
#endif
