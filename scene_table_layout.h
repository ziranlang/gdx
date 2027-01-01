#ifndef GDX_SCENE_TABLE_LAYOUT_H
#define GDX_SCENE_TABLE_LAYOUT_H

/* Table measures both axes before placing actors. Sizes remain cached until
 * invalidation because placing an ordinary Actor changes its preferred size. Every step
 * is rounded to a float as in Java. */
static float table_value(zx_value cell, int index, zx_value actor) {
  return zxv_as_number(
      zxv_method1(u_at(u_get(cell, "constraints"), index), "get", actor));
}

static float table_padding(zx_value cell, int axis) {
  return u_num(cell, cell_edges[1 - axis]) + u_num(cell, cell_edges[3 - axis]);
}

static float table_clamp(zx_value cell, int axis, float size) {
  float min = container_value(cell, axis), max = container_value(cell, axis + 4);
  size = fmax(min, size);
  return max > 0 ? fmin(size, max) : size;
}

static float table_preferred(zx_value cell, int axis) {
  return table_clamp(cell, axis, container_value(cell, axis + 2));
}

static void table_spacing(zx_value self) {
  zx_value cells = u_get(self, "cells");
  float last = 0;
  for (int i = 0; i < u_num(cells, "size"); i++) {
    zx_value c = scene_child(cells, i), above = u_get(c, "above"),
             actor = u_get(c, "actor");
    int col = u_num(c, "column"), end = col + u_num(c, "_colspan");
    float top = table_value(c, 10, actor), left = table_value(c, 11, actor);
    if (!u_is_null(above)) {
      top += fmaxf(0, table_value(c, 6, actor) - table_value(above, 8, actor));
    }
    if (col) {
      left += fmaxf(0, table_value(c, 7, actor) - last);
    }
    last = table_value(c, 9, actor);
    u_number(c, "computedTop", top);
    u_number(c, "computedLeft", left);
    u_number(c, "computedBottom",
             table_value(c, 12, actor) + (u_num(c, "_row") + 1 == u_num(self, "rows")
                                              ? 0
                                              : table_value(c, 8, actor)));
    u_number(c, "computedRight",
             table_value(c, 13, actor) + (end == u_num(self, "columns") ? 0 : last));
  }
}

static void table_span(zx_value tracks, zx_value cell, int round) {
  int start = u_num(cell, "column"), count = u_num(cell, "_colspan");
  float min = container_value(cell, 0), pref = table_preferred(cell, 0);
  float availableMin = -table_padding(cell, 0), availablePref = availableMin,
        expand = 0;
  for (int j = start; j < start + count; j++) {
    zx_value t = u_at(tracks, j);
    availableMin += u_num(t, "min");
    availablePref += u_num(t, "pref");
    expand += u_num(t, "expand");
  }
  float extraMin = fmax(0, (round ? ceil(min) : min) - availableMin);
  float extraPref = fmax(0, (round ? ceil(pref) : pref) - availablePref);
  for (int j = start; j < start + count; j++) {
    zx_value t = u_at(tracks, j);
    float ratio = expand == 0 ? 1.0f / count : u_num(t, "expand") / expand;
    u_number(t, "min", (float)u_num(t, "min") + extraMin * ratio);
    u_number(t, "pref", (float)u_num(t, "pref") + extraPref * ratio);
  }
}

static zx_value table_axis(zx_value self, int axis) {
  zx_value tracks = zxv_array(), cells = u_get(self, "cells");
  int n = u_num(self, axis ? "rows" : "columns"),
      round = zxv_truth(u_get(self, "_round"));
  const char *index = axis ? "_row" : "column",
             *uniform = axis ? "_uniformY" : "_uniformX";
  for (int i = 0; i < n; i++) {
    u_push(tracks, zxv_record("min", zxv_number(0), "pref", zxv_number(0), "expand",
                              zxv_number(0), "size", zxv_number(0)));
  }
  for (int i = 0; i < u_num(cells, "size"); i++) {
    zx_value c = scene_child(cells, i);
    if (!axis && u_num(c, "_colspan") != 1) {
      continue;
    }
    zx_value t = u_at(tracks, u_num(c, index));
    float pad = table_padding(c, axis), min = container_value(c, axis),
          pref = table_preferred(c, axis);
    if (!u_num(t, "expand")) {
      u_set(t, "expand", u_get(c, axis ? "_expandY" : "_expandX"));
    }
    min = round ? ceil(min) : min;
    pref = round ? ceil(pref) : pref;
    u_number(t, "min", fmaxf(u_num(t, "min"), min + pad));
    u_number(t, "pref", fmaxf(u_num(t, "pref"), pref + pad));
  }
  float uniformMin = 0, uniformPref = 0;
  for (int i = 0; i < u_num(cells, "size"); i++) {
    zx_value c = scene_child(cells, i);
    int first = u_num(c, index), span = axis ? 1 : u_num(c, "_colspan");
    if (span != 1) {
      int expand = u_num(c, "_expandX");
      for (int j = first; expand && j < first + span; j++) {
        if (u_num(u_at(tracks, j), "expand")) {
          expand = 0;
        }
      }
      if (expand) {
        for (int j = first; j < first + span; j++) {
          u_number(u_at(tracks, j), "expand", expand);
        }
      }
    } else if (zxv_truth(u_get(c, uniform))) {
      zx_value t = u_at(tracks, first);
      float pad = table_padding(c, axis);
      uniformMin = fmax(uniformMin, u_num(t, "min") - pad);
      uniformPref = fmax(uniformPref, u_num(t, "pref") - pad);
    }
  }
  for (int i = 0; uniformPref > 0 && i < u_num(cells, "size"); i++) {
    zx_value c = scene_child(cells, i);
    if (!zxv_truth(u_get(c, uniform)) || (!axis && u_num(c, "_colspan") != 1)) {
      continue;
    }
    zx_value t = u_at(tracks, u_num(c, index));
    float pad = table_padding(c, axis);
    u_number(t, "min", uniformMin + pad);
    u_number(t, "pref", uniformPref + pad);
  }
  for (int i = 0; !axis && i < u_num(cells, "size"); i++) {
    zx_value cell = scene_child(cells, i);
    if (u_num(cell, "_colspan") != 1) {
      table_span(tracks, cell, round);
    }
  }
  float min = container_value(self, 11 - axis) + container_value(self, 13 - axis),
        pref = min;
  for (int j = 0; j < n; j++) {
    zx_value t = u_at(tracks, j);
    min += u_num(t, "min");
    pref += axis ? fmax(u_num(t, "pref"), u_num(t, "min")) : u_num(t, "pref");
  }
  return zxv_record("tracks", tracks, "min", zxv_number(min), "pref",
                    zxv_number(fmax(min, pref)));
}

static void table_measure(zx_value self) {
  if (!zxv_truth(u_get(self, "sizeInvalid"))) {
    return;
  }
  u_set(self, "sizeInvalid", zxv_boolean(0));
  zx_value cells = u_get(self, "cells");
  int n = u_num(cells, "size");
  if (n && !zxv_truth(u_get(scene_child(cells, n - 1), "endRow"))) {
    table_end(self, scene_child(cells, n - 1), 1);
  }
  table_spacing(self);
  u_set(self, "horizontal", table_axis(self, 0));
  u_set(self, "vertical", table_axis(self, 1));
}

static zx_value table_dimension(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), axis = op % 2;
  if (op < 8) {
    table_measure(self);
  }
  zx_value data = u_get(self, axis ? "vertical" : "horizontal");
  if (u_is_undefined(data)) {
    return zxv_number(0);
  }
  if (op >= 4) {
    zx_value track = u_at(u_get(data, "tracks"), u_int(args, 0));
    if (u_is_undefined(track)) {
      contract_error("ArrayIndexOutOfBoundsException");
    }
    return u_get(track, op >= 8 ? "size" : op >= 6 ? "pref" : "min");
  }
  zx_value bg = u_get(self, "_background");
  float result = u_num(data, op < 2 ? "min" : "pref");
  if (op >= 2 && !u_is_null(bg)) {
    result = fmax(result, zxv_as_number(axis ? zxv_method0(bg, "getMinHeight")
                                             : zxv_method0(bg, "getMinWidth")));
  }
  return zxv_number(result);
}

/* Interpolate between minimum and preferred sizes first. Only cells with
 * expand weights share the space left after that interpolation. */
static zx_value table_allocate(zx_value self, int axis, float available) {
  zx_value data = u_get(self, axis ? "vertical" : "horizontal"),
           tracks = u_get(data, "tracks"), cells = u_get(self, "cells");
  float min = u_num(data, "min"), grow = u_num(data, "pref") - min;
  float extra = fmin(grow, fmax(0, available - min)), expand = 0;
  for (int j = 0; j < zxv_length(tracks); j++) {
    zx_value t = u_at(tracks, j);
    float base = u_num(t, "min"),
          ratio = grow ? ((float)u_num(t, "pref") - base) / grow : 0;
    u_number(t, "weight", base + extra * ratio);
    expand += u_num(t, "expand");
  }
  for (int i = 0; i < u_num(cells, "size"); i++) {
    zx_value c = scene_child(cells, i);
    int first = u_num(c, axis ? "_row" : "column"),
        span = axis ? 1 : u_num(c, "_colspan");
    float weight = 0;
    for (int j = first; j < first + span; j++) {
      weight += u_num(u_at(tracks, j), "weight");
    }
    float inner = weight - (float)u_num(c, cell_edges[1 - axis]) -
                  (float)u_num(c, cell_edges[3 - axis]);
    u_number(c, axis ? "actorHeight" : "actorWidth",
             fmin(inner, table_preferred(c, axis)));
    if (span == 1) {
      zx_value t = u_at(tracks, first);
      u_number(t, "size", fmax(u_num(t, "size"), weight));
    }
  }
  extra =
      available - (container_value(self, 11 - axis) + container_value(self, 13 - axis));
  for (int j = 0; j < zxv_length(tracks); j++) {
    extra -= u_num(u_at(tracks, j), "size");
  }
  if (expand > 0 && extra > 0) {
    float used = 0;
    zx_value last = zxv_null();
    for (int j = 0; j < zxv_length(tracks); j++) {
      zx_value t = u_at(tracks, j);
      if (!u_num(t, "expand")) {
        continue;
      }
      float amount = extra * (float)u_num(t, "expand") / expand;
      used += amount;
      u_number(t, "size", (float)u_num(t, "size") + amount);
      last = t;
    }
    u_number(last, "size", (float)u_num(last, "size") + (extra - used));
  }
  for (int i = 0; !axis && i < u_num(cells, "size"); i++) {
    zx_value c = scene_child(cells, i);
    int first = u_num(c, "column"), span = u_num(c, "_colspan");
    if (span <= 1) {
      continue;
    }
    float gap = 0;
    for (int j = first; j < first + span; j++) {
      zx_value t = u_at(tracks, j);
      gap += (float)u_num(t, "weight") - (float)u_num(t, "size");
    }
    gap = (gap - fmaxf(0, table_padding(c, 0))) / span;
    for (int j = first; gap > 0 && j < first + span; j++) {
      zx_value t = u_at(tracks, j);
      u_number(t, "size", (float)u_num(t, "size") + gap);
    }
  }
  return tracks;
}

static float table_origin(zx_value self, zx_value tracks, int axis, float extent) {
  float start = container_value(self, 11 - axis),
        total = start + container_value(self, 13 - axis);
  for (int i = 0; i < zxv_length(tracks); i++) {
    total += u_num(u_at(tracks, i), "size");
  }
  int align = u_num(self, "_align");
  if (align & (axis ? 4 : 16)) {
    return start + (extent - total);
  }
  if (align & (axis ? 2 : 8)) {
    return start;
  }
  return start + (extent - total) / 2;
}

static zx_value table_layout(zx_value self, zx_value args) {
  table_measure(self);
  float width = u_num(self, "_width"), height = u_num(self, "_height");
  zx_value cols = table_allocate(self, 0, width),
           rows = table_allocate(self, 1, height), cells = u_get(self, "cells");
  float start = table_origin(self, cols, 0, width), x = start,
        y = table_origin(self, rows, 1, height), top_edge = y;
  for (int i = 0; i < u_num(cells, "size"); i++) {
    zx_value c = scene_child(cells, i);
    int col = u_num(c, "column"), span = u_num(c, "_colspan"),
        align = u_num(c, "_align");
    float inner = 0, rh = u_num(u_at(rows, u_num(c, "_row")), "size");
    for (int j = col; j < col + span; j++) {
      inner += u_num(u_at(cols, j), "size");
    }
    inner -= table_padding(c, 0);
    x += u_num(c, "computedLeft");
    float top = u_num(c, "computedTop"), bottom = u_num(c, "computedBottom");
    float fx = u_num(c, "_fillX"), fy = u_num(c, "_fillY");
    float w = fx > 0 ? table_clamp(c, 0, inner * fx) : u_num(c, "actorWidth");
    float h =
        fy > 0 ? table_clamp(c, 1, rh * fy - top - bottom) : u_num(c, "actorHeight");
    float ax = align & 8 ? x : align & 16 ? x + inner - w : x + (inner - w) / 2;
    float ay = align & 2   ? top
               : align & 4 ? rh - h - bottom
                           : (rh - h + top - bottom) / 2;
    ay = height - y - ay - h;
    if (zxv_truth(u_get(self, "_round"))) {
      ax = floor(ax);
      ay = floor(ay);
      w = ceil(w);
      h = ceil(h);
    }
    zx_value bounds =
        zxv_list(zxv_number(ax), zxv_number(ay), zxv_number(w), zxv_number(h));
    zxv_call(u_get(c, "setActorBounds"), bounds);
    zx_value actor = u_get(c, "actor");
    if (!u_is_null(actor)) {
      zxv_call(u_get(actor, "setBounds"), bounds);
    }
    if (zxv_truth(u_get(c, "endRow"))) {
      x = start;
      y += rh;
    } else {
      x += inner + (float)u_num(c, "computedRight");
    }
  }
  zx_value children = u_get(self, "children");
  for (int i = 0; i < u_num(children, "size"); i++) {
    zx_value child = scene_child(children, i);
    if (u_is_function(u_get(child, "validate"))) {
      zxv_method0(child, "validate");
    }
  }
  debug_table_rects(self, cols, rows, start, top_edge);
  return zxv_undefined();
}
#endif
