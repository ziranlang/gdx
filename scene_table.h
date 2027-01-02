#ifndef GDX_SCENE_TABLE_H
#define GDX_SCENE_TABLE_H

/* Row and column defaults are sparse. Explicit false and zero override inherited
 * values. */
static zx_value table_cell(zx_value self, int sparse) {
  zx_value cell = zxv_method0(self, "cellCtor");
  u_set(cell, "table", self);
  if (sparse) {
    for (int i = 0; i < 14; i++) {
      zxv_set(u_get(cell, "constraints"), zxv_number(i), zxv_null());
    }
    for (int i = 0; i < 8; i++) {
      u_set(cell, cell_flags[i], zxv_null());
    }
  }
  return cell;
}

static void table_merge(zx_value cell, zx_value source) {
  if (u_is_null(source) || u_is_undefined(source)) {
    return;
  }
  zx_value constraints = u_get(source, "constraints");
  for (int i = 0; i < 14; i++) {
    zx_value value = u_at(constraints, i);
    if (!u_is_null(value)) {
      zxv_set(u_get(cell, "constraints"), zxv_number(i), value);
    }
  }
  for (int i = 0; i < 8; i++) {
    zx_value value = u_get(source, cell_flags[i]);
    if (!u_is_null(value)) {
      u_set(cell, cell_flags[i], value);
    }
  }
}

static void table_end(zx_value self, zx_value last, int implicit) {
  int columns = u_num(last, "column") + u_num(last, "_colspan");
  u_number(self, "columns", fmax(columns, u_num(self, "columns")));
  u_number(self, "rows", u_num(self, "rows") + 1);
  u_set(last, "endRow", zxv_boolean(1));
  u_set(self, "implicit", zxv_boolean(implicit));
}

static zx_value table_row(zx_value self, zx_value args) {
  zx_value cells = u_get(self, "cells");
  int n = u_num(cells, "size");
  if (n) {
    zx_value last = scene_child(cells, n - 1);
    if (!zxv_truth(u_get(self, "implicit"))) {
      if (zxv_truth(u_get(last, "endRow"))) {
        return u_get(self, "rowDefaults");
      }
      table_end(self, last, 0);
    }
    zxv_method0(self, "invalidate");
  }
  u_set(self, "implicit", zxv_boolean(0));
  zx_value defaults = table_cell(self, 1);
  u_set(self, "rowDefaults", defaults);
  return defaults;
}

static void table_needs_skin(void) {
  gdx_raise("IllegalStateException", "Table must have a skin set to use this method.",
            0, 0, 0);
}

static zx_value table_column(zx_value self, zx_value args) {
  int i = u_int(args, 0);
  if (i < 0) {
    gdx_no_item(i, u_num(u_get(self, "columnDefaultsList"), "length"));
  }
  zx_value columns = u_get(self, "columnDefaultsList"), cell = u_at(columns, i);
  if (u_is_undefined(cell) || u_is_null(cell)) {
    cell = table_cell(self, 1);
    zxv_set(columns, zxv_number(i), cell);
  }
  return cell;
}

static zx_value table_append(zx_value self, zx_value actor) {
  zx_value cells = u_get(self, "cells"), cell = table_cell(self, 0);
  int n = u_num(cells, "size"), col = 0, row = 0;
  if (n) {
    zx_value last = scene_child(cells, n - 1);
    /* A measurement ends the open row only until the next addition. */
    if (zxv_truth(u_get(self, "implicit"))) {
      u_set(self, "implicit", zxv_boolean(0));
      u_number(self, "rows", u_num(self, "rows") - 1);
      u_set(last, "endRow", zxv_boolean(0));
    }
    row = u_num(last, "_row");
    if (zxv_truth(u_get(last, "endRow"))) {
      row++;
    } else {
      col = u_num(last, "column") + u_num(last, "_colspan");
    }
  }
  u_number(cell, "column", col);
  u_number(cell, "_row", row);
  u_set(cell, "above", zxv_null());
  for (int j = n - 1; row && j >= 0; j--) {
    zx_value other = scene_child(cells, j);
    int start = u_num(other, "column");
    if (start <= col && start + u_num(other, "_colspan") > col) {
      u_set(cell, "above", other);
      break;
    }
  }
  table_merge(cell, u_get(self, "cellDefaults"));
  table_merge(cell, u_at(u_get(self, "columnDefaultsList"), col));
  table_merge(cell, u_get(self, "rowDefaults"));
  zxv_method1(cells, "add", cell);
  u_set(cell, "actor", actor);
  if (!u_is_null(actor)) {
    zxv_method1(self, "addActor", actor);
  }
  return cell;
}

static zx_value table_add(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0);
  if (u_int(binding, 1)) {
    zx_value stack = stack_new(zxv_list(u_get(self, "modes"), zxv_number(1)),
                               u_is_null(a) ? zxv_array() : args);
    return table_append(self, stack);
  }
  if (zxv_value_type(a) == ZXV_STRING) {
    zx_value skin = u_get(self, "skin");
    if (u_is_null(skin)) {
      table_needs_skin();
    }
    zx_value parameters = zxv_list(a, skin, u_at(args, 1), u_at(args, 2));
    zx_value label = label_new(
        zxv_list(u_get(self, "modes"), zxv_number(0), zxv_number(0)), parameters);
    return table_append(self, label);
  }
  if (zxv_is_array(a) || zxv_length(args) > 1) {
    zx_value actors = zxv_is_array(a) ? a : args;
    for (int i = 0; i < zxv_length(actors); i++) {
      table_append(self, scene_actor_ref(u_at(actors, i)));
    }
    return self;
  }
  return table_append(self, scene_actor_ref(a));
}

static zx_value table_lookup(zx_value self, zx_value args) {
  zx_value actor = scene_actor_ref(u_at(args, 0)), cells = u_get(self, "cells");
  if (u_is_null(actor)) {
    gdx_raise("IllegalArgumentException", "actor cannot be null.", 0, 0, 0);
  }
  for (int i = 0; i < u_num(cells, "size"); i++) {
    zx_value cell = scene_child(cells, i);
    if (zxv_equal(actor, u_get(cell, "actor"))) {
      return cell;
    }
  }
  return zxv_null();
}

static zx_value table_children(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), cells = u_get(self, "cells");
  int op = u_int(binding, 1);
  zx_value result = scene_children(binding, args);
  if (op == SG_CLEAR) {
    for (int i = 0; i < u_num(cells, "size"); i++) {
      zxv_method0(scene_child(cells, i), "reset");
    }
    zxv_method0(cells, "clear");
    u_number(self, "rows", 0);
    u_number(self, "columns", 0);
    u_set(self, "implicit", zxv_boolean(0));
    u_set(self, "rowDefaults", zxv_null());
  } else if (zxv_truth(result)) {
    zx_value cell = table_lookup(self, op == SG_REMOVE ? args : zxv_list(result));
    if (!u_is_null(cell)) {
      u_set(cell, "actor", zxv_null());
    }
  }
  return result;
}

#include "scene_table_layout.h"

static zx_value table_row_at(zx_value self, zx_value args) {
  zx_value cells = u_get(self, "cells");
  float y = u_at_number(args, 0) + container_value(self, 10);
  for (int i = 0; i < u_num(cells, "size"); i++) {
    zx_value c = scene_child(cells, i);
    if (u_num(c, "actorY") + u_num(c, "computedTop") < y) {
      return u_get(c, "_row");
    }
  }
  return zxv_number(-1);
}

static zx_value table_invalidate(zx_value self, zx_value args) {
  u_set(self, "dirtyLayout", zxv_boolean(1));
  u_set(self, "sizeInvalid", zxv_boolean(1));
  return zxv_undefined();
}

static zx_value table_edge(zx_value method, zx_value args) {
  zx_value context = u_at(args, 0);
  if (u_is_null(context) || u_is_undefined(context)) {
    contract_error("NullPointerException");
  }
  zx_value bg = u_get(context, "_background");
  if (u_is_undefined(bg)) {
    contract_error("ClassCastException");
  }
  return u_is_null(bg) ? zxv_number(0)
                       : zxv_call_receiver(zxv_get(bg, method), bg, zxv_array());
}

static zx_value table_background(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), bg = u_at(args, 0);
  if (zxv_value_type(bg) == ZXV_STRING) {
    zx_value skin = u_get(self, "skin");
    if (u_is_null(skin)) {
      table_needs_skin();
    }
    bg = zxv_method1(skin, "getDrawable", bg);
  }
  if (!zxv_equal(bg, u_get(self, "_background"))) {
    float old[4], now[4];
    for (int i = 0; i < 4; i++) {
      old[i] = container_value(self, 10 + i);
    }
    u_set(self, "_background", bg);
    for (int i = 0; i < 4; i++) {
      now[i] = container_value(self, 10 + i);
    }
    if (old[0] + old[2] != now[0] + now[2] || old[1] + old[3] != now[1] + now[3]) {
      zxv_method0(self, "invalidateHierarchy");
    } else if (old[0] != now[0] || old[1] != now[1] || old[2] != now[2] ||
               old[3] != now[3]) {
      zxv_method0(self, "invalidate");
    }
  }
  return u_int(binding, 1) ? self : zxv_undefined();
}

static zx_value table_debug(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), modes = zxv_import("./contracts.c", "Debug");
  int op = u_int(binding, 1);
  static const char *const names[] = {"none", "all", "table", "cell", "actor", "all"};
  zx_value mode = u_get(modes, names[op]);
  if (op == 0 && zxv_truth(u_at(args, 0))) {
    mode = u_get(modes, "all");
  }
  if (op == 1 && zxv_length(args)) {
    mode = u_at(args, 0);
  }
  int enabled = !zxv_equal(mode, u_get(modes, "none"));
  scene_debug(self, zxv_boolean(enabled),
              op == 5 || (op == 0 && zxv_truth(u_at(args, 1))));
  if (!zxv_equal(mode, u_get(self, "tableDebug"))) {
    u_set(self, "tableDebug", mode);
    if (enabled) {
      zxv_method0(self, "invalidate");
    } else {
      u_set(self, "debugRects", zxv_array());
    }
  }
  return op ? self : zxv_undefined();
}

static void table_defaults(zx_value self) {
  u_set(self, "constraints", zxv_method0(u_get(self, "paddingDefaults"), "slice"));
  u_set(self, "columnDefaultsList", zxv_array());
  u_number(self, "_align", 1);
  u_set(self, "tableDebug", u_get(zxv_import("./contracts.c", "Debug"), "none"));
  u_set(self, "debugEnabled", zxv_boolean(0));
}

static zx_value table_reset(zx_value self, zx_value args) {
  zxv_method0(self, "clearChildren");
  zxv_method0(u_get(self, "cellDefaults"), "reset");
  table_defaults(self);
  return zxv_undefined();
}

static zx_value table_new(zx_value state, zx_value args) {
  zx_value modes = u_at(state, 0),
           self = widget_new(zxv_list(modes, zxv_number(1)), zxv_array());
  zx_value methods;
  if (gdx_class(self, "table", 0, &methods)) {
    static const char *const dimensions[] = {"getMinWidth",        "getMinHeight",
                                             "getPrefWidth",       "getPrefHeight",
                                             "getColumnMinWidth",  "getRowMinHeight",
                                             "getColumnPrefWidth", "getRowPrefHeight",
                                             "getColumnWidth",     "getRowHeight"};
    gdx_identify(methods, SCENE_BASE "ui.Table");
    gdx_share(methods, "add", table_add, 0, 0);
    gdx_share(methods, "stack", table_add, 1, 0);
    gdx_share_self(methods, "row", table_row);
    gdx_share_self(methods, "columnDefaults", table_column);
    gdx_share_self(methods, "getCell", table_lookup);
    gdx_share_self(methods, "getRow", table_row_at);
    gdx_share(methods, "removeActor", table_children, SG_REMOVE, 0);
    gdx_share(methods, "removeActorAt", table_children, SG_REMOVE_AT, 0);
    gdx_share(methods, "clearChildren", table_children, SG_CLEAR, 0);
    gdx_share_self(methods, "reset", table_reset);
    gdx_share_self(methods, "invalidate", table_invalidate);
    gdx_share_self(methods, "layout", table_layout);
    gdx_share_self(methods, "draw", table_draw);
    gdx_share(methods, "setClip", container_clip, 0, 0);
    gdx_share(methods, "clip", container_clip, 1, 0);
    gdx_share(methods, "background", table_background, 1, 0);
    gdx_share(methods, "setBackground", table_background, 0, 0);
    gdx_share(methods, "pad", layout_constrain, 10, 4);
    for (int i = 0; i < 10; i++) {
      gdx_share(methods, dimensions[i], table_dimension, i, 0);
    }
    static const char *const debug[] = {"setDebug",  "debug",      "debugTable",
                                        "debugCell", "debugActor", "debugAll"};
    static const char *const align[] = {"align",  "center", "top",
                                        "bottom", "left",   "right"};
    static const char *const getters[] = {"getPadTop",   "getPadLeft", "getPadBottom",
                                          "getPadRight", "getPadX",    "getPadY"};
    static const char *const setters[] = {"padTop", "padLeft", "padBottom", "padRight"};

    for (int i = 0; i < 6; i++) {
      gdx_share(methods, debug[i], table_debug, i, 0);
      gdx_share(methods, align[i], layout_flags, LC_ALIGN + i, 0);
      gdx_share(methods, getters[i], container_measure, 10 + i, 0);
      if (i < 4) {
        gdx_share(methods, setters[i], layout_constrain, 10 + i, 1);
        gdx_share(methods, layout_value_getters[10 + i], layout_read, 10 + i, 1);
      }
    }

    hook_share(methods, table_hooks);
    scene_share_set(methods, "_round", "setRound", 4);
    scene_share_property(methods, "skin", "getSkin", "setSkin", 5);
    scene_share_read(methods, "_background", "getBackground");
    scene_share_read(methods, "_clip", "getClip");
    scene_share_read(methods, "_align", "getAlign");
    scene_share_read(methods, "cells", "getCells");
    scene_share_read(methods, "cellDefaults", "defaults");
    scene_share_read(methods, "rows", "getRows");
    scene_share_read(methods, "columns", "getColumns");
    scene_share_read(methods, "tableDebug", "getTableDebug");
  }

  u_set(self, "modes", modes);
  u_set(self, "cache", u_at(state, 1));
  u_set(self, "tableClass", u_at(state, 4));
  u_set(self, "cellCtor", u_at(state, 2));
  u_set(self, "paddingDefaults", u_at(state, 3));
  u_set(self, "_tablePadding", zxv_boolean(1));
  u_set(self, "_background", zxv_null());
  u_set(self, "_round", zxv_boolean(1));
  u_set(self, "_clip", zxv_boolean(0));
  u_set(self, "skin", u_is_undefined(u_at(args, 0)) ? zxv_null() : u_at(args, 0));
  u_set(self, "touchable", u_get(modes, "childrenOnly"));
  u_set(self, "transform", zxv_boolean(0));
  u_set(self, "cells", zxv_call0(zxv_import("./collections.c", "Array")));
  u_set(self, "cellDefaults", table_cell(self, 0));
  u_set(self, "rowDefaults", zxv_null());
  u_set(self, "sizeInvalid", zxv_boolean(1));
  u_number(self, "rows", 0);
  u_number(self, "columns", 0);
  table_defaults(self);

  return self;
}

static zx_value table_constructor(zx_value modes, zx_value cache, zx_value cells) {
  zx_value padding = zxv_array();
  zx_value state = zxv_list(modes, cache, cells, padding),
           ctor = zxv_bind(table_new, state);
  u_push(state, ctor);
  static const char *const edges[] = {"backgroundTop", "backgroundLeft",
                                      "backgroundBottom", "backgroundRight"};
  static const char *const getters[] = {"getTopHeight", "getLeftWidth",
                                        "getBottomHeight", "getRightWidth"};
  gdx_extend(padding, zxv_length(padding) + 10, zxv_null());
  for (int i = 0; i < 4; i++) {
    zx_value value = zxv_record("get", zxv_bind(table_edge, zxv_string(getters[i])));
    u_push(padding, value);
    u_set(ctor, edges[i], value);
  }
  static const char *const colors[] = {"debugTableColor", "debugCellColor",
                                       "debugActorColor"};
  for (int i = 0; i < 3; i++) {
    zx_value rgba = zxv_list(zxv_number(i == 1), zxv_number(i == 2), zxv_number(i == 0),
                             zxv_number(1));
    u_set(ctor, colors[i], zxv_call(zxv_import("./color.c", "Color"), rgba));
  }
  return ctor;
}
#endif
