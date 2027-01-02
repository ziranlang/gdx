#ifndef GDX_SCENE_DEBUG_DRAW_H
#define GDX_SCENE_DEBUG_DRAW_H

/* Debug outlines. A stage draws them once any actor enabled debugging. */
static int debug_is(zx_value self, const char *marker) {
  return zxv_truth(u_get(self, marker));
}

static void debug_color(zx_value self, zx_value shapes) {
  zx_value stage = u_get(self, "stage");
  draw_send(shapes, "set",
            zxv_list(u_get(zxv_import("./contracts.c", "ShapeType"), "Line")));
  if (!u_is_null(stage)) {
    draw_send(shapes, "setColor", zxv_list(u_get(stage, "debugColor")));
  }
}

static void debug_rect(zx_value self, zx_value shapes, const float *edge) {
  static const char *const keys[] = {"originX", "originY", "scaleX", "scaleY",
                                     "rotation"};
  zx_value args =
      zxv_list(zxv_number(edge[0]), zxv_number(edge[1]), u_get(self, keys[0]),
               u_get(self, keys[1]), zxv_number(edge[2]), zxv_number(edge[3]));
  for (int i = 2; i < 5; i++) {
    u_push(args, u_get(self, keys[i]));
  }
  debug_color(self, shapes);
  draw_send(shapes, "rect", args);
}

/* A table outlines its cells instead. */
static zx_value actor_debug_bounds(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), shapes = u_at(args, 1);
  if (!zxv_truth(u_get(self, "debugEnabled")) ||
      debug_is(self, "[[java:com.badlogic.gdx.scenes.scene2d.ui.Table]]")) {
    return zxv_undefined();
  }
  float edge[4] = {u_num(self, "x"), u_num(self, "y"), u_num(self, "_width"),
                   u_num(self, "_height")};
  debug_rect(self, shapes, edge);
  if (debug_is(self, "[[java:com.badlogic.gdx.scenes.scene2d.ui.HorizontalGroup]]") ||
      debug_is(self, "[[java:com.badlogic.gdx.scenes.scene2d.ui.VerticalGroup]]")) {
    float left = u_num(self, "_padLeft"), bottom = u_num(self, "_padBottom");
    edge[0] += left;
    edge[1] += bottom;
    edge[2] = edge[2] - left - (float)u_num(self, "_padRight");
    edge[3] = edge[3] - bottom - (float)u_num(self, "_padTop");
    debug_rect(self, shapes, edge);
  }
  return zxv_undefined();
}

static void debug_bounds(zx_value self, zx_value shapes) {
  hook_call(self, actor_hooks, HOOK_BOUNDS, zxv_list(shapes));
}

static void debug_children(zx_value self, zx_value shapes) {
  hook_call(self, group_hooks, HOOK_DEBUG_CHILDREN, zxv_list(shapes));
}

static zx_value group_debug_children(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), shapes = u_at(args, 1),
           children = u_get(self, "children"), actors = zxv_method0(children, "begin");
  int n = u_num(children, "size"), moved = !zxv_truth(u_get(self, "transform"));
  float ox = u_num(self, "x"), oy = u_num(self, "y");
  if (moved) {
    u_number(self, "x", 0);
    u_number(self, "y", 0);
  }
  for (int i = 0; i < n; i++) {
    zx_value child = u_at(actors, i);
    if (!zxv_truth(u_get(child, "visible")) ||
        (!zxv_truth(u_get(child, "debugEnabled")) &&
         u_is_null(u_get(child, "children")))) {
      continue;
    }
    float x = u_num(child, "x"), y = u_num(child, "y");
    if (moved) {
      u_number(child, "x", x + ox);
      u_number(child, "y", y + oy);
    }
    gdx_invoke(child, "drawDebug", zxv_list(shapes));
    if (moved) {
      u_number(child, "x", x);
      u_number(child, "y", y);
    }
  }
  if (moved) {
    u_number(self, "x", ox);
    u_number(self, "y", oy);
  } else {
    draw_send(shapes, "flush", zxv_array());
  }
  zxv_method0(children, "end");
  return zxv_undefined();
}

/* Stores the outlines a table lays out: itself, its cells and their actors. */
static void debug_table_add(zx_value self, float x, float y, float w, float h,
                            const char *color) {
  zx_value area = zxv_list(zxv_number(x), zxv_number(y), zxv_number(w), zxv_number(h));
  u_push(area, u_get(u_get(self, "tableClass"), color));
  u_push(u_get(self, "debugRects"), area);
}

static void debug_table_rects(zx_value self, zx_value cols, zx_value rows, float x,
                              float y) {
  zx_value modes = zxv_import("./contracts.c", "Debug"),
           mode = u_get(self, "tableDebug"), cells = u_get(self, "cells");
  u_set(self, "debugRects", zxv_array());
  if (zxv_equal(mode, u_get(modes, "none"))) {
    return;
  }
  int all = zxv_equal(mode, u_get(modes, "all")),
      actor = all || zxv_equal(mode, u_get(modes, "actor")),
      cell = all || zxv_equal(mode, u_get(modes, "cell"));
  float height = u_num(self, "_height"), wide = 0, tall = 0, start = x;
  if (all || zxv_equal(mode, u_get(modes, "table"))) {
    for (int i = 0; i < zxv_length(cols); i++) {
      wide += u_num(u_at(cols, i), "size");
    }
    for (int i = 0; i < zxv_length(rows); i++) {
      tall += u_num(u_at(rows, i), "size");
    }
    debug_table_add(self, 0, 0, u_num(self, "_width"), height, "debugTableColor");
    debug_table_add(self, x, height - y, wide, -tall, "debugTableColor");
  }
  for (int i = 0; i < u_num(cells, "size"); i++) {
    zx_value c = scene_child(cells, i);
    int col = u_num(c, "column"), span = u_num(c, "_colspan");
    float inner = 0, left = u_num(c, "computedLeft"), right = u_num(c, "computedRight"),
          top = u_num(c, "computedTop"),
          row = u_num(u_at(rows, u_num(c, "_row")), "size");
    if (actor) {
      debug_table_add(self, u_num(c, "actorX"), u_num(c, "actorY"),
                      u_num(c, "actorWidth"), u_num(c, "actorHeight"),
                      "debugActorColor");
    }
    for (int j = col; j < col + span; j++) {
      inner += u_num(u_at(cols, j), "size");
    }
    inner -= left + right;
    x += left;
    if (cell) {
      float h = row - top - (float)u_num(c, "computedBottom");
      debug_table_add(self, x, height - (y + top), inner, -h, "debugCellColor");
    }
    if (zxv_truth(u_get(c, "endRow"))) {
      x = start;
      y += row;
    } else {
      x += inner + right;
    }
  }
}

static void debug_table(zx_value self, zx_value shapes) {
  zx_value rects = u_get(self, "debugRects");
  if (u_is_undefined(rects) || !zxv_truth(u_get(self, "debugEnabled"))) {
    return;
  }
  debug_color(self, shapes);
  int moved = !zxv_truth(u_get(self, "transform"));
  float x = moved ? u_num(self, "x") : 0, y = moved ? u_num(self, "y") : 0;
  for (int i = 0; i < zxv_length(rects); i++) {
    zx_value area = u_at(rects, i);
    draw_send(shapes, "setColor", zxv_list(u_at(area, 4)));
    draw_send(shapes, "rect",
              zxv_list(zxv_number(x + (float)u_at_number(area, 0)),
                       zxv_number(y + (float)u_at_number(area, 1)), u_at(area, 2),
                       u_at(area, 3)));
  }
}

/* Draws children inside "area", or everywhere when it is null. */
static void debug_inside(zx_value self, zx_value shapes, zx_value area, int flush) {
  if (u_is_null(area)) {
    debug_children(self, shapes);
  } else if (zxv_truth(gdx_invoke(self, "clipBegin", area))) {
    debug_children(self, shapes);
    if (flush) {
      draw_send(shapes, "flush", zxv_array());
    }
    zxv_method0(self, "clipEnd");
  }
}

static zx_value actor_draw_debug(zx_value self, zx_value args) {
  zx_value shapes = u_at(args, 0);
  int transform = zxv_truth(u_get(self, "transform")),
      table = debug_is(self, "[[java:com.badlogic.gdx.scenes.scene2d.ui.Table]]"),
      container =
          debug_is(self, "[[java:com.badlogic.gdx.scenes.scene2d.ui.Container]]"),
      scroll = debug_is(self, "[[java:com.badlogic.gdx.scenes.scene2d.ui.ScrollPane]]");
  if (u_is_null(u_get(self, "children"))) {
    debug_bounds(self, shapes);
    return zxv_undefined();
  }
  if (container) {
    zxv_method0(self, "validate");
  }
  if (!transform && !scroll) {
    if (table) {
      debug_table(self, shapes);
    }
    debug_bounds(self, shapes);
    debug_children(self, shapes);
    return zxv_undefined();
  }
  if (!table && !container) {
    debug_bounds(self, shapes);
  }
  draw_enter(self, shapes);
  draw_send(shapes, "flush", zxv_array());
  zx_value area = zxv_null();
  if (scroll) {
    zx_value a = scroll_axis(self, 0), b = scroll_axis(self, 1);
    area = zxv_list(u_get(a, "origin"), u_get(b, "origin"), u_get(a, "extent"),
                    u_get(b, "extent"));
  } else if (table || container) {
    if (table) {
      debug_table(self, shapes);
    }
    if (zxv_truth(u_get(self, "_clip"))) {
      int padded = !u_is_null(u_get(self, "_background"));
      float left = padded ? container_value(self, 11) : 0,
            bottom = padded ? container_value(self, 12) : 0,
            right = padded ? container_value(self, 13) : 0,
            top = padded ? container_value(self, 10) : 0;
      draw_send(shapes, "flush", zxv_array());
      area = zxv_list(zxv_number(left), zxv_number(bottom),
                      zxv_number((float)u_num(self, "_width") - left - right),
                      zxv_number((float)u_num(self, "_height") - bottom - top));
    }
  }
  debug_inside(self, shapes, area, scroll);
  draw_leave(self, shapes);
  return zxv_undefined();
}

static void debug_clear(zx_value actor, zx_value except) {
  if (zxv_equal(actor, except)) {
    return;
  }
  zxv_method1(actor, "setDebug", zxv_boolean(0));
  zx_value children = u_get(actor, "children");
  for (int i = 0; !u_is_null(children) && i < u_num(children, "size"); i++) {
    debug_clear(scene_child(children, i), except);
  }
}

/* Picks the only actor to outline from the pointer position. */
static int debug_pointer(zx_value stage) {
  zx_value modes = zxv_import("./contracts.c", "Debug"),
           table = u_get(stage, "debugTable"),
           input = u_get(zxv_import("./services.c", "services"), "input"),
           point = zxv_call2(zxv_import("./gdx.c", "Vector2"),
                             zxv_method0(input, "getX"), zxv_method0(input, "getY"));
  zxv_method1(stage, "screenToStageCoordinates", point);
  zx_value actor =
      zxv_method3(stage, "hit", u_get(point, "x"), u_get(point, "y"), zxv_boolean(1));
  if (u_is_null(actor)) {
    return 0;
  }
  if (zxv_truth(u_get(stage, "debugParent")) && !u_is_null(u_get(actor, "parent"))) {
    actor = u_get(actor, "parent");
  }
  if (zxv_equal(table, u_get(modes, "none"))) {
    zxv_method1(actor, "setDebug", zxv_boolean(1));
  } else {
    while (!u_is_null(actor) &&
           !debug_is(actor, "[[java:com.badlogic.gdx.scenes.scene2d.ui.Table]]")) {
      actor = u_get(actor, "parent");
    }
    if (u_is_null(actor)) {
      return 0;
    }
    zxv_method1(actor, "debug", table);
  }
  if (zxv_truth(u_get(stage, "debugAll")) && !u_is_null(u_get(actor, "children"))) {
    zxv_method0(actor, "debugAll");
  }
  debug_clear(u_get(stage, "root"), actor);
  return 1;
}

/* A host without a GL20 driver has nothing to draw the lines with. */
static void stage_draw_debug(zx_value stage) {
  zx_value services = zxv_import("./services.c", "services"),
           driver = u_get(services, "gl20"), root = u_get(stage, "root");
  if (!zxv_truth(u_get(scene_stage_type, "debug")) || u_is_null(driver) ||
      u_is_undefined(driver)) {
    return;
  }
  zx_value shapes = u_get(stage, "debugShapes");
  if (u_is_undefined(shapes)) {
    shapes = zxv_call0(zxv_import("./shapes.c", "ShapeRenderer"));
    zxv_method1(shapes, "setAutoShapeType", zxv_boolean(1));
    u_set(stage, "debugShapes", shapes);
  }
  if (zxv_truth(u_get(stage, "debugMouse")) || zxv_truth(u_get(stage, "debugParent")) ||
      !zxv_equal(u_get(stage, "debugTable"),
                 u_get(zxv_import("./contracts.c", "Debug"), "none"))) {
    if (!debug_pointer(stage)) {
      return;
    }
  } else if (zxv_truth(u_get(stage, "debugAll"))) {
    zxv_method0(root, "debugAll");
  }
  zx_value blend = zxv_number(3042);
  zxv_call_receiver(u_get(driver, "glEnable"), driver, zxv_list(blend));
  zxv_method1(shapes, "setProjectionMatrix",
              u_get(zxv_method0(u_get(stage, "viewport"), "getCamera"), "combined"));
  zxv_method0(shapes, "begin");
  gdx_invoke(root, "drawDebug", zxv_list(shapes));
  zxv_method0(shapes, "end");
  zxv_call_receiver(u_get(driver, "glDisable"), driver, zxv_list(blend));
}

static zx_value stage_dispose(zx_value stage, zx_value args) {
  zxv_method0(stage, "clear");
  if (zxv_truth(u_get(stage, "ownsBatch"))) {
    zxv_method0(u_get(stage, "batch"), "dispose");
  }
  if (!u_is_undefined(u_get(stage, "debugShapes"))) {
    zxv_method0(u_get(stage, "debugShapes"), "dispose");
  }
  return zxv_undefined();
}
#endif
