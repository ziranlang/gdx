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
    zxv_method2(layout, "setText", font, list_caption(self, zxv_list(item)));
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
    zxv_method1(u_get(self, "_list"), "setStyle", u_get(st, "listStyle"));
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

static zx_value select_draw(zx_value self, zx_value args) {
  zxv_method0(self, "validate");
  zx_value batch = u_at(args, 0), st = u_get(self, "_style"), font = u_get(st, "font"),
           bg = u_get(st, "background"), color = u_get(st, "fontColor"),
           item = zxv_method0(self, "getSelected");
  int disabled = zxv_truth(u_get(self, "_disabled")),
      open = zxv_truth(zxv_method0(u_get(self, "_pane"), "hasParent")),
      over = zxv_truth(zxv_method0(self, "isOver"));
  if (disabled && !u_is_null(u_get(st, "backgroundDisabled"))) {
    bg = u_get(st, "backgroundDisabled");
  } else if (open && !u_is_null(u_get(st, "backgroundOpen"))) {
    bg = u_get(st, "backgroundOpen");
  } else if (over && !u_is_null(u_get(st, "backgroundOver"))) {
    bg = u_get(st, "backgroundOver");
  }
  if (disabled && !u_is_null(u_get(st, "disabledFontColor"))) {
    color = u_get(st, "disabledFontColor");
  } else if ((open || over) && !u_is_null(u_get(st, "overFontColor"))) {
    color = u_get(st, "overFontColor");
  }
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
    zx_value text = list_caption(self, zxv_list(item));
    zxv_call_receiver(u_get(font, "draw"), font,
                      zxv_list(batch, text, zxv_number(x), zxv_number(y), zxv_number(0),
                               zxv_number(zxv_length(text)), zxv_number(w),
                               u_get(self, "_alignment"), zxv_boolean(0),
                               zxv_string("...")));
  }
  return zxv_undefined();
}

static zx_value select_detach(zx_value pane, zx_value args) {
  zx_value stage = u_get(pane, "stage");
  if (!u_is_null(stage)) {
    zxv_method1(stage, "removeCaptureListener", u_get(pane, "_hideListener"));
    zxv_method1(stage, "removeListener",
                zxv_method0(u_get(pane, "_list"), "getKeyListener"));
  }
  return zxv_undefined();
}

static void select_transition(zx_value pane, int show) {
  zx_value actions = u_get(pane, "_actionsFactory"),
           fade = u_get(zxv_import("./math.c", "Interpolation"), "fade");
  zxv_method0(pane, "clearActions");
  u_number(zxv_method0(pane, "getColor"), "a", show ? 0 : 1);
  zx_value action =
      show ? zxv_method2(actions, "fadeIn", zxv_number(0.3f), fade)
           : zxv_method2(actions, "sequence",
                         zxv_method2(actions, "fadeOut", zxv_number(0.15f), fade),
                         zxv_method0(actions, "removeActor"));
  zxv_method1(pane, "addAction", action);
}

static zx_value select_hide(zx_value pane, zx_value args) {
  zx_value list = u_get(pane, "_list"), stage = u_get(pane, "stage");
  if (!zxv_truth(zxv_method0(list, "isTouchable")) ||
      !zxv_truth(zxv_method0(pane, "hasParent"))) {
    return zxv_undefined();
  }
  zxv_method1(list, "setTouchable", u_get(list, "disabled"));
  if (!u_is_null(stage)) {
    select_detach(pane, args);
    zx_value previous = u_get(pane, "_previous"),
             focus = zxv_method0(stage, "getScrollFocus");
    if (!u_is_null(previous) && u_is_null(zxv_method0(previous, "getStage"))) {
      previous = zxv_null();
    }
    if (u_is_null(focus) || zxv_truth(zxv_method1(pane, "isAscendantOf", focus))) {
      zxv_method1(stage, "setScrollFocus", previous);
    }
  }
  select_transition(pane, 0);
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
  float row = u_num(list, "_row"), n = u_num(u_get(box, "_items"), "size"),
        limit = u_num(pane, "_maxRows"),
        h = row * (limit <= 0 ? n : fminf(n, limit)) +
            select_height(u_get(zxv_method0(pane, "getStyle"), "background")) +
            select_height(u_get(zxv_method0(list, "getStyle"), "background"));
  float below = u_num(point, "y"),
        above = zxv_as_number(zxv_method0(stage, "getHeight")) - below -
                u_num(box, "_height");
  int up = h > below && above > below;
  h = fminf(h, up ? above : below);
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
  zxv_call(u_get(pane, "scrollTo"),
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
  select_transition(pane, 1);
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
    select_hide(pane, args);
  } else {
    select_popup(self, args);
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
    select_hide(pane, args);
    zxv_method0(event, "stop");
    return zxv_boolean(1);
  }
  if (op == INPUT_MOUSE) {
    int i = list_index(list, u_at_number(args, 2));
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
        select_hide(pane, args);
      }
    }
    return op == INPUT_DOWN ? zxv_boolean(0) : zxv_undefined();
  }
  zx_value selected = zxv_method0(list, "getSelected");
  if (!u_is_null(selected)) {
    zxv_method1(zxv_method0(selection, "items"), "clear", zxv_number(51));
  }
  zxv_method1(selection, "choose", selected);
  return select_hide(pane, args);
}

static zx_value select_act(zx_value pane, zx_value args) {
  scroll_tick(pane, args);
  zxv_method0(pane, "toFront");
  return zxv_undefined();
}

static zx_value select_pane_new(zx_value binding, zx_value args) {
  zx_value modes = u_at(binding, 0), box = scene_actor_ref(u_at(args, 0)),
           st = u_get(box, "_style"),
           pane = scroll_new(zxv_list(modes, zxv_number(1)),
                             zxv_list(zxv_null(), u_get(st, "scrollStyle"))),
           list = list_new(zxv_list(modes, zxv_number(0)),
                           zxv_list(u_get(st, "listStyle")));
  u_set(pane, "_box", box);
  u_set(pane, "_list", list);
  u_number(pane, "_maxRows", 0);
  u_set(pane, "_actionsFactory", u_at(binding, 2));
  scene_read(pane, "_box", "getSelectBox");
  scene_read(pane, "_list", "getList");
  zxv_method2(pane, "setOverscroll", zxv_boolean(0), zxv_boolean(0));
  zxv_method1(pane, "setFadeScrollBars", zxv_boolean(0));
  zxv_method2(pane, "setScrollingDisabled", zxv_boolean(1), zxv_boolean(0));
  zxv_method1(list, "setTouchable", u_get(list, "disabled"));
  zxv_method1(list, "setTypeToSelect", zxv_boolean(1));
  zxv_method1(pane, "setActor", list);
  zx_value click = zxv_call0(u_at(binding, 1)),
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
  u_set(pane, "_stageLeaving", zxv_bind(select_detach, pane));
  u_set(pane, "act", zxv_bind(select_act, pane));
  u_set(pane, "draw", zxv_bind(select_pane_draw, pane));
  u_set(pane, "show", zxv_bind(select_show, pane));
  u_set(pane, "hide", zxv_bind(select_hide, pane));
  return gdx_identify(pane, SELECT_PANE);
}

static zx_value select_config(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), pane = u_get(self, "_pane"), value = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == 0) {
    if (zxv_truth(value) && !zxv_truth(u_get(self, "_disabled"))) {
      select_hide(pane, args);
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

static zx_value select_box_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(zxv_list(u_at(binding, 0), zxv_number(0)), zxv_array()),
           style = skin_style(args, 0, SELECT_STYLE, "default"),
           items = zxv_call0(zxv_import("./collections.c", "Array")),
           selection = array_selection_new(zxv_null(), zxv_list(items));
  u_set(self, "_items", items);
  u_set(self, "_selection", selection);
  u_set(self, "_pane", zxv_null());
  u_number(self, "_alignment", 8);
  u_set(self, "_disabled", zxv_boolean(0));
  u_set(self, "_selectedWidth", zxv_boolean(0));
  scene_property(self, "_selectedWidth", "getSelectedPrefWidth", "setSelectedPrefWidth",
                 4);
  scene_read(self, "_disabled", "isDisabled");
  scene_read(self, "_items", "getItems");
  scene_read(self, "_selection", "getSelection");
  scene_read(self, "_style", "getStyle");
  scene_read(self, "_pane", "getScrollPane");
  scene_read(self, "_list", "getList");
  u_set(self, "setAlignment",
        zxv_bind(scene_set, zxv_list(self, zxv_string("_alignment"), zxv_number(1))));
  u_set(self, "getSelected", u_bind(list_select, self, LIST_SELECTED, 0));
  u_set(self, "getSelectedIndex", u_bind(list_select, self, LIST_INDEX, 0));
  u_set(self, "setSelected", u_bind(select_set, self, 0, 0));
  u_set(self, "setSelectedIndex", u_bind(select_set, self, 1, 0));
  u_set(self, "setItems", u_bind(list_items, self, 0, 1));
  u_set(self, "clearItems", u_bind(list_items, self, 1, 1));
  u_set(self, "layout", zxv_bind(select_layout, self));
  u_set(self, "getPrefWidth", u_bind(list_pref, self, 0, 0));
  u_set(self, "getPrefHeight", u_bind(list_pref, self, 1, 0));
  u_set(self, "getMaxSelectedPrefWidth", zxv_bind(select_max, self));
  u_set(self, "setStyle", zxv_bind(select_style, self));
  u_set(self, "draw", zxv_bind(select_draw, self));
  zxv_method1(self, "setStyle", style);
  zxv_method2(self, "setSize", zxv_method0(self, "getPrefWidth"),
              zxv_method0(self, "getPrefHeight"));
  zxv_method1(selection, "setActor", self);
  zxv_method1(selection, "setRequired", zxv_boolean(1));
  u_set(selection, "fireChangeEvent", zxv_bind(select_change, self));
  zx_value pane = select_pane_new(binding, zxv_list(self)),
           click = zxv_call0(u_at(binding, 1));
  u_set(self, "_pane", pane);
  u_set(self, "_list", u_get(pane, "_list"));
  u_set(self, "_click", click);
  scene_read(self, "_click", "getClickListener");
  u_set(click, "touchDown", zxv_bind(select_down, self));
  zxv_method1(self, "addListener", click);
  u_set(self, "isOver", u_get(click, "isOver"));
  u_set(self, "showScrollPane", zxv_bind(select_popup, self));
  u_set(self, "showList", u_get(self, "showScrollPane"));
  u_set(self, "hideScrollPane", u_get(pane, "hide"));
  u_set(self, "hideList", u_get(pane, "hide"));
  u_set(self, "_stageLeaving", u_get(pane, "hide"));
  const char *methods[] = {"setDisabled", "setScrollingDisabled", "setMaxListCount",
                           "getMaxListCount"};
  for (int i = 0; i < u_count(methods); i++) {
    u_set(self, methods[i], u_bind(select_config, self, i, 0));
  }
  gdx_implement(self, SCENE_BASE "ui.Styleable");
  gdx_implement(self, SCENE_BASE "utils.Disableable");
  return gdx_identify(self, SCENE_BASE "ui.SelectBox");
}
#endif
