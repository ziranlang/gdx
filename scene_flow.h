#ifndef GDX_SCENE_FLOW_H
#define GDX_SCENE_FLOW_H

/* HorizontalGroup measures rows, VerticalGroup measures columns. Record each
 * line as (length, thickness) along the group's main and cross axes. */
static float flow_dimension(zx_value child, int height, int layout) {
  if (layout) {
    return zxv_as_number(height ? zxv_method0(child, "getPrefHeight")
                                : zxv_method0(child, "getPrefWidth"));
  }
  return height ? u_num(child, "_height") : u_num(child, "_width");
}

static float flow_minimum(zx_value child, int height) {
  return zxv_as_number(height ? zxv_method0(child, "getMinHeight")
                              : zxv_method0(child, "getMinWidth"));
}

static float flow_main(zx_value child, int vertical, int layout, int wrap,
                       float limit) {
  float size = flow_dimension(child, vertical, layout);
  if (layout && wrap && size > limit) {
    size = fmax(limit, flow_minimum(child, vertical));
  }
  return size;
}

static void flow_measure(zx_value self, int vertical) {
  u_set(self, "sizeInvalid", zxv_boolean(0));
  zx_value children = u_get(self, "children"), lines = zxv_array();
  int n = u_num(children, "size"), wrap = zxv_truth(u_get(self, "_wrap"));
  int reverse = wrap && zxv_truth(u_get(self, "_reverse"));
  float padX = (float)u_num(self, "_padLeft") + (float)u_num(self, "_padRight");
  float padY = (float)u_num(self, "_padTop") + (float)u_num(self, "_padBottom");
  float padding = vertical ? padY : padX;
  float limit = (float)u_num(self, vertical ? "_height" : "_width") - padding;
  float space = u_num(self, "_space"), gap = u_num(self, "_wrapSpace");
  float length = wrap ? 0 : padding + space * (n - 1), thickness = 0;
  float longest = 0, total = 0;
  for (int i = 0; i < n; i++) {
    zx_value child = scene_child(children, reverse ? n - 1 - i : i);
    int layout = u_is_function(u_get(child, "validate"));
    float main = flow_main(child, vertical, layout, wrap, limit);
    float cross = flow_dimension(child, !vertical, layout);
    float delta = main + (wrap && length > 0 ? space : 0);
    if (wrap && length > 0 && length + delta > limit) {
      u_push(lines, zxv_number(length));
      u_push(lines, zxv_number(thickness));
      longest = fmax(longest, length + padding);
      if (total > 0) {
        total += gap;
      }
      total += thickness;
      length = thickness = 0;
      delta = main;
    }
    length += delta;
    thickness = fmax(thickness, cross);
  }
  if (wrap) {
    u_push(lines, zxv_number(length));
    u_push(lines, zxv_number(thickness));
    u_set(self, "lines", lines);
    length = fmax(longest, length + padding);
    if (total > 0) {
      total += gap;
    }
    thickness = fmax(0, total + thickness);
  }
  thickness += vertical ? padX : padY;
  if (zxv_truth(u_get(self, "_round"))) {
    length = ceil(length);
    thickness = ceil(thickness);
  }
  u_number(self, "mainSize", length);
  u_number(self, "crossSize", thickness);
}

static zx_value flow_preferred(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int vertical = u_int(binding, 1), main = vertical == u_int(binding, 2);
  if (main && zxv_truth(u_get(self, "_wrap"))) {
    return zxv_number(0);
  }
  if (zxv_truth(u_get(self, "sizeInvalid"))) {
    flow_measure(self, vertical);
  }
  return u_get(self, main ? "mainSize" : "crossSize");
}

static zx_value flow_count(zx_value self, zx_value args) {
  if (!zxv_truth(u_get(self, "_wrap"))) {
    return zxv_number(1);
  }
  zx_value lines = u_get(self, "lines");
  if (u_is_null(lines)) {
    contract_error("NullPointerException");
  }
  return zxv_number(zxv_length(lines) / 2);
}

static zx_value flow_invalidate(zx_value self, zx_value args) {
  u_set(self, "dirtyLayout", zxv_boolean(1));
  u_set(self, "sizeInvalid", zxv_boolean(1));
  return zxv_undefined();
}

static float flow_offset(int align, int vertical, float distance) {
  if (align & (vertical ? 2 : 16)) {
    return distance;
  }
  if (align & (vertical ? 4 : 8)) {
    return 0;
  }
  return distance / 2;
}

static zx_value flow_layout(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), children = u_get(self, "children");
  int vertical = u_int(binding, 1), n = u_num(children, "size");
  if (zxv_truth(u_get(self, "sizeInvalid"))) {
    flow_measure(self, vertical);
  }
  int wrap = zxv_truth(u_get(self, "_wrap")),
      reverse = zxv_truth(u_get(self, "_reverse"));
  float pref = u_num(self, "mainSize"), cross = u_num(self, "crossSize");
  if (wrap && cross != u_num(self, "lastCross")) {
    u_number(self, "lastCross", cross);
    zxv_method0(self, "invalidateHierarchy");
  }
  int align = u_num(self, "_align"), lineAlign = u_num(self, "lineAlign");
  float start = u_num(self, vertical ? "_padTop" : "_padLeft");
  float end = u_num(self, vertical ? "_padBottom" : "_padRight");
  float low = u_num(self, vertical ? "_padLeft" : "_padBottom");
  float high = u_num(self, vertical ? "_padRight" : "_padTop");
  float extent = u_num(self, vertical ? "_height" : "_width");
  float span = u_num(self, vertical ? "_width" : "_height");
  float space = u_num(self, "_space"), gap = u_num(self, "_wrapSpace"),
        fill = u_num(self, "_fill");
  float origin = (vertical ? pref - start + space : start) +
                 flow_offset(align, vertical, extent - pref);
  float limit = extent - (vertical ? start : end), longest = pref - start - end;
  float line = (zxv_truth(u_get(self, "_expand")) ? span : cross) - high - low;
  float position = origin, base = low;
  int direction = -1, next = 0;
  zx_value lines = u_get(self, "lines");
  if (wrap) {
    base =
        (vertical ? low : cross - high) + flow_offset(align, !vertical, span - cross);
    if (!vertical && zxv_truth(u_get(self, "_wrapReverse"))) {
      base -= cross + (float)u_at_number(lines, 1);
      direction = 1;
    }
  } else if (!(align & (vertical ? 8 : 4))) {
    base = align & (vertical ? 16 : 2) ? span - high - line
                                       : low + (span - low - high - line) / 2;
  }
  for (int i = 0; i < n; i++) {
    zx_value child = scene_child(children, reverse ? n - 1 - i : i);
    int layout = u_is_function(u_get(child, "validate"));
    float length = flow_main(child, vertical, layout, wrap, limit);
    float breadth = flow_dimension(child, !vertical, layout);
    if (wrap && (!next || (vertical ? position - length - space < end
                                    : position + length > limit))) {
      if (next + 2 > zxv_length(lines)) {
        next = zxv_length(lines) - 2;
      }
      float extra = longest - (float)u_at_number(lines, next);
      if (vertical) {
        position = origin - ((lineAlign & 4) ? extra : (lineAlign & 2) ? 0 : extra / 2);
        if (next > 0) {
          base += gap;
          base += line;
        }
      } else {
        position = origin + flow_offset(lineAlign, 0, extra);
        if (next > 0) {
          base += gap * direction;
        }
      }
      line = u_at_number(lines, next + 1);
      if (!vertical) {
        base += line * direction;
      }
      next += 2;
    }
    if (fill > 0) {
      breadth = line * fill;
    }
    if (layout) {
      breadth = fmax(breadth, flow_minimum(child, !vertical));
      float maximum = zxv_as_number(vertical ? zxv_method0(child, "getMaxWidth")
                                             : zxv_method0(child, "getMaxHeight"));
      if (maximum > 0 && breadth > maximum) {
        breadth = maximum;
      }
    }
    float offset = base + flow_offset(lineAlign, !vertical, line - breadth);
    if (vertical) {
      position -= length + space;
    }
    scene_place_child(child, vertical ? offset : position, vertical ? position : offset,
                      vertical ? breadth : length, vertical ? length : breadth,
                      zxv_truth(u_get(self, "_round")));
    if (!vertical) {
      position += length + space;
    }
  }
  return zxv_undefined();
}

static zx_value flow_option(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), n = zxv_length(args);
  static const char *const keys[] = {
      "_padTop", "_padLeft", "_padBottom", "_padRight", "_space",      "_wrapSpace",
      "_fill",   "_reverse", "_expand",    "_wrap",     "_wrapReverse"};
  if (op == 11) {
    for (int i = 0; i < 4; i++) {
      u_number(self, keys[i], (float)u_at_number(args, n == 1 ? 0 : i));
    }
  } else if (op == 12) {
    u_number(self, "_fill", 1);
    u_set(self, "_expand", zxv_boolean(1));
  } else if (op < 7) {
    u_number(self, keys[op], n ? (float)u_at_number(args, 0) : 1);
  } else {
    u_set(self, keys[op], n ? u_at(args, 0) : zxv_boolean(1));
  }
  return self;
}

static void flow_share(zx_value methods, int vertical) {
  static const char *const names[] = {"padTop", "padLeft",   "padBottom",  "padRight",
                                      "space",  "wrapSpace", "fill",       "reverse",
                                      "expand", "wrap",      "wrapReverse"};
  static const char *const keys[] = {
      "_padTop", "_padLeft", "_padBottom", "_padRight", "_space",      "_wrapSpace",
      "_fill",   "_reverse", "_expand",    "_wrap",     "_wrapReverse"};
  static const char *const getters[] = {"getPadTop",   "getPadLeft",    "getPadBottom",
                                        "getPadRight", "getSpace",      "getWrapSpace",
                                        "getFill",     "getReverse",    "getExpand",
                                        "getWrap",     "getWrapReverse"};
  static const char *const align[] = {"align",  "center", "top",
                                      "bottom", "left",   "right"};
  static const char *const row[] = {"rowAlign",  "rowCenter", "rowTop",
                                    "rowBottom", "rowLeft",   "rowRight"};
  static const char *const column[] = {"columnAlign",  "columnCenter", "columnTop",
                                       "columnBottom", "columnLeft",   "columnRight"};
  gdx_identify(methods, vertical ? SCENE_BASE "ui.VerticalGroup"
                                 : SCENE_BASE "ui.HorizontalGroup");
  scene_share_set(methods, "_round", "setRound", 4);
  gdx_share_self(methods, "invalidate", flow_invalidate);
  gdx_share(methods, "layout", flow_layout, vertical, 0);
  gdx_share(methods, "getPrefWidth", flow_preferred, vertical, 0);
  gdx_share(methods, "getPrefHeight", flow_preferred, vertical, 1);
  gdx_share_self(methods, vertical ? "getColumns" : "getRows", flow_count);
  for (int i = 0; i < 11 - vertical; i++) {
    gdx_share(methods, names[i], flow_option, i, 0);
    scene_share_read(methods, keys[i], getters[i]);
  }
  gdx_share(methods, "pad", flow_option, 11, 0);
  gdx_share(methods, "grow", flow_option, 12, 0);
  scene_share_read(methods, "_align", "getAlign");
  for (int i = 0; i < 6; i++) {
    gdx_share(methods, align[i], layout_flags, LC_ALIGN + i, 0);
    gdx_share(methods, vertical ? column[i] : row[i], layout_flags, LC_ALIGN + i, 1);
  }
}

static zx_value flow_new(zx_value binding, zx_value args) {
  zx_value modes = u_at(binding, 0), zero = zxv_number(0), no = zxv_boolean(0);
  int vertical = u_int(binding, 1);
  zx_value self = widget_new(zxv_list(modes, zxv_number(1)), zxv_array()), methods;
  if (gdx_class(self, "flow", vertical, &methods)) {
    flow_share(methods, vertical);
  }
  u_set(self, "touchable", u_get(modes, "childrenOnly"));
  u_set(self, "transform", no);
  u_set(self, "_round", zxv_boolean(1));
  u_set(self, "sizeInvalid", zxv_boolean(1));
  u_set(self, "lines", zxv_null());
  u_set(self, "lastCross", zero);
  static const char *const numbers[] = {"_padTop",   "_padLeft", "_padBottom",
                                        "_padRight", "_space",   "_wrapSpace",
                                        "_fill"};
  for (int i = 0; i < u_count(numbers); i++) {
    u_set(self, numbers[i], zero);
  }
  u_set(self, "_reverse", no);
  u_set(self, "_expand", no);
  u_set(self, "_wrap", no);
  u_set(self, "_wrapReverse", no);
  u_number(self, "_align", vertical ? 2 : 8);
  u_set(self, "lineAlign", zero);
  return self;
}
#endif
