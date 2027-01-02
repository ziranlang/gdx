#ifndef GDX_SCENE_LABEL_H
#define GDX_SCENE_LABEL_H
#define LABEL_STYLE SCENE_BASE "ui.Label.LabelStyle"

static zx_value label_style(zx_value self, zx_value args) {
  zx_value style = u_at(args, 0);
  if (u_is_null(style)) {
    bar_invalid(zxv_string("style cannot be null."));
  }
  zx_value font = u_get(style, "font");
  if (u_is_null(font)) {
    bar_invalid(zxv_string("Missing LabelStyle font."));
  }
  u_set(self, "_style", style);
  u_set(self, "_cache", zxv_method0(font, "newFontCache"));
  zxv_method0(self, "invalidateHierarchy");
  return zxv_undefined();
}

static zx_value label_text(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), text = u_get(self, "_text"), a = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == 2) {
    zx_value name = zxv_method0(self, "getName");
    return u_is_null(name)
               ? zxv_concat(scene_title(self, "Label "), zxv_method0(text, "toString"))
               : name;
  }
  if (op == 1 && u_is_null(a)) {
    contract_error("NullPointerException");
  }
  int integer = zxv_value_type(a) == ZXV_NUMBER;
  if (integer && zxv_equal(a, u_get(self, "_intValue"))) {
    return zxv_boolean(0);
  }
  zx_value value = u_is_null(a)                      ? zxv_string("")
                   : zxv_value_type(a) == ZXV_STRING ? a
                   : integer                         ? zxv_to_string(a)
                                                     : zxv_method0(a, "toString");
  if (!integer) {
    int same = zxv_equal(value, zxv_method0(text, "toString"));
    if (op == 1) {
      return zxv_boolean(same);
    }
    if (same) {
      return zxv_undefined();
    }
  }
  zxv_method0(text, "clear");
  zxv_method1(text, "append", value);
  u_set(self, "_intValue", integer ? a : zxv_number(-2147483648.0));
  zxv_method0(self, "invalidateHierarchy");
  return integer ? zxv_boolean(1) : zxv_undefined();
}

enum {
  LAB_INVALID,
  LAB_ALIGN,
  LAB_WRAP,
  LAB_JUSTIFY,
  LAB_ELLIPSIS,
  LAB_SCALE,
  LAB_SCALE_X,
  LAB_SCALE_Y
};

static zx_value label_config(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0), b = u_at(args, 1);
  int op = u_int(binding, 1);
  if (op == LAB_INVALID) {
    u_set(self, "dirtyLayout", zxv_boolean(1));
    u_set(self, "_prefDirty", zxv_boolean(1));
  } else if (op == LAB_ALIGN) {
    int line = u_is_undefined(b) ? u_int(args, 0) : u_int(args, 1);
    u_set(self, "_labelAlign", a);
    u_number(self, "_lineAlign", line & 8 ? 8 : line & 16 ? 16 : 1);
    zxv_method0(self, "invalidate");
  } else if (op == LAB_WRAP) {
    u_set(self, "_wrap", a);
    zxv_method0(self, "invalidateHierarchy");
  } else if (op == LAB_JUSTIFY) {
    if (u_is_null(a)) {
      bar_invalid(zxv_string("Justify cannot be null"));
    }
    u_set(self, "_justify", a);
    zxv_method0(self, "invalidate");
  } else if (op == LAB_ELLIPSIS) {
    u_set(self, "_ellipsis",
          zxv_value_type(a) == ZXV_BOOLEAN
              ? (zxv_truth(a) ? zxv_string("...") : zxv_null())
              : a);
  } else {
    if (op != LAB_SCALE_Y) {
      u_set(self, "_fontX", a);
    }
    if (op != LAB_SCALE_X) {
      u_set(self, "_fontY", u_is_undefined(b) ? a : b);
    }
    u_set(self, "_scaled", zxv_boolean(1));
    zxv_method0(self, "invalidateHierarchy");
  }
  return zxv_undefined();
}

static float label_edge(zx_value bg, const char *method) {
  return u_is_null(bg) ? 0 : zxv_as_number(gdx_invoke(bg, method, zxv_array()));
}

static void label_set_layout(zx_value self, zx_value font, zx_value text, float width,
                             int wrap) {
  zx_value layout = u_get(self, "_glyphs"),
           white = u_get(zxv_import("./color.c", "Color"), "WHITE");
  zxv_call_receiver(u_get(layout, "setText"), layout,
                    zxv_list(font, text, zxv_number(0), zxv_number(zxv_length(text)),
                             white, zxv_number(width), u_get(self, "_lineAlign"),
                             zxv_boolean(wrap), u_get(self, "_justify"),
                             u_get(self, "_ellipsis")));
}

/* Arguments are the label and the layout that gets its text. */
static zx_value label_compute(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), pref = u_at(args, 1),
           bg = u_get(u_get(self, "_style"), "background"), text = u_get(self, "_text"),
           font = zxv_method0(u_get(self, "_cache"), "getFont");
  u_set(self, "_prefDirty", zxv_boolean(0));
  text = zxv_method0(text, "toString");
  if (zxv_truth(u_get(self, "_wrap")) && u_is_null(u_get(self, "_ellipsis"))) {
    float width = zxv_as_number(zxv_method0(self, "getWidth"));
    if (!u_is_null(bg)) {
      width = fmaxf(width, label_edge(bg, "getMinWidth")) -
              label_edge(bg, "getLeftWidth") - label_edge(bg, "getRightWidth");
    }
    zxv_call_receiver(u_get(pref, "setText"), pref,
                      zxv_list(font, text,
                               u_get(zxv_import("./color.c", "Color"), "WHITE"),
                               zxv_number(width), zxv_number(8), zxv_boolean(1)));
  } else {
    zxv_method2(pref, "setText", font, text);
  }
  u_set(self, "_prefW", u_get(pref, "width"));
  u_set(self, "_prefH", u_get(pref, "height"));
  return zxv_undefined();
}

static zx_value label_cache(zx_value unused, zx_value args) {
  return u_get(hook_self(args), "_cache");
}

static zx_value label_measure(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), style = u_get(self, "_style"),
           bg = u_get(style, "background"), cache = u_get(self, "_cache"),
           font = zxv_method0(cache, "getFont"), data = zxv_method0(font, "getData");
  int op = u_int(binding, 1), wrap = zxv_truth(u_get(self, "_wrap")),
      scaled = zxv_truth(u_get(self, "_scaled"));
  if (op == 0 && wrap) {
    return zxv_number(0);
  }
  wrap = wrap && u_is_null(u_get(self, "_ellipsis"));
  float oldX = u_num(data, "scaleX"), oldY = u_num(data, "scaleY");
  float x = label_edge(bg, "getLeftWidth"), y = label_edge(bg, "getBottomHeight"),
        padX = x + label_edge(bg, "getRightWidth"),
        padY = y + label_edge(bg, "getTopHeight");
  if (op == 2 || zxv_truth(u_get(self, "_prefDirty"))) {
    zx_value text = zxv_method0(u_get(self, "_text"), "toString");
    if (scaled) {
      zxv_method2(data, "setScale", u_get(self, "_fontX"), u_get(self, "_fontY"));
    }
    float width = zxv_as_number(zxv_method0(self, "getWidth"));
    if (op != 2) {
      zxv_method1(self, "computePrefSize", u_get(self, "_measure"));
    } else {
      if (wrap) {
        zx_value h = zxv_method0(self, "getPrefHeight");
        if (!zxv_equal(h, u_get(self, "_lastHeight"))) {
          u_set(self, "_lastHeight", h);
          zxv_method0(self, "invalidateHierarchy");
        }
      }
      width -= padX;
      float height = (float)zxv_as_number(zxv_method0(self, "getHeight")) - padY,
            textWidth = width, textHeight = u_num(data, "capHeight");
      int align = u_num(self, "_labelAlign"),
          flipped = zxv_truth(zxv_method0(font, "isFlipped"));
      zx_value layout = u_get(self, "_glyphs");
      if (wrap || zxv_as_number(zxv_method1(text, "indexOf", zxv_string("\n"))) != -1) {
        label_set_layout(self, font, text, width, wrap);
        textWidth = u_num(layout, "width");
        textHeight = u_num(layout, "height");
        if (!(align & 8)) {
          x += (align & 16) ? width - textWidth : (width - textWidth) / 2;
        }
      }
      float descent = zxv_as_number(zxv_method0(font, "getDescent"));
      if (align & 2) {
        y += (flipped ? 0 : height - textHeight) + descent;
      } else if (align & 4) {
        y += (flipped ? height - textHeight : 0) - descent;
      } else {
        y += (height - textHeight) / 2;
      }
      if (!flipped) {
        y += textHeight;
      }
      label_set_layout(self, font, text, textWidth, wrap);
      zxv_method3(cache, "setText", layout, zxv_number(x), zxv_number(y));
    }
    if (scaled) {
      zxv_method2(data, "setScale", zxv_number(oldX), zxv_number(oldY));
    }
  }
  if (op == 2) {
    return zxv_undefined();
  }
  float size = u_num(self, op ? "_prefH" : "_prefW");
  if (op) {
    float correction = scaled ? (float)u_num(self, "_fontY") / oldY : 1;
    size -= (float)zxv_as_number(zxv_method0(font, "getDescent")) * correction * 2;
  }
  if (!u_is_null(bg)) {
    size = fmaxf(size + (op ? padY : padX),
                 label_edge(bg, op ? "getMinHeight" : "getMinWidth"));
  }
  return zxv_number(size);
}

static zx_value label_draw(zx_value self, zx_value args) {
  zxv_method0(self, "validate");
  zx_value style = u_get(self, "_style"), bg = u_get(style, "background"),
           batch = u_at(args, 0), cache = u_get(self, "_cache"),
           color = zxv_method0(zxv_method0(self, "getColor"), "cpy"),
           x = zxv_method0(self, "getX"), y = zxv_method0(self, "getY");
  u_number(color, "a", (float)u_num(color, "a") * (float)u_at_number(args, 1));
  if (!u_is_null(bg)) {
    zxv_call_receiver(u_get(batch, "setColor"), batch,
                      zxv_list(u_get(color, "r"), u_get(color, "g"), u_get(color, "b"),
                               u_get(color, "a")));
    zxv_call_receiver(u_get(bg, "draw"), bg,
                      zxv_list(batch, x, y, zxv_method0(self, "getWidth"),
                               zxv_method0(self, "getHeight")));
  }
  if (!u_is_null(u_get(style, "fontColor"))) {
    zxv_method1(color, "mul", u_get(style, "fontColor"));
  }
  zxv_method1(cache, "tint", color);
  zxv_method2(cache, "setPosition", x, y);
  zxv_method1(cache, "draw", batch);
  return zxv_undefined();
}

/* Arguments are the text and a style, or a skin with names of its parts. */
static zx_value label_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  zx_value style = u_at(args, 1), color = u_at(args, 3);
  if (is_skin(style) && !u_is_undefined(color)) {
    if (zxv_value_type(color) == ZXV_STRING) {
      color = zxv_method1(style, "getColor", color);
    }
    style = zxv_call2(zxv_import("./records.c", "LabelStyle"),
                      zxv_method1(style, "getFont", u_at(args, 2)), color);
  } else {
    style = skin_style(args, 1, LABEL_STYLE, "default");
  }
  label_text(zxv_list(self, zxv_number(0)), zxv_list(u_at(args, 0)));
  zxv_method1(self, "setStyle", style);
  if (u_num(u_get(self, "_text"), "size")) {
    scene_fit(self);
  }
  return zxv_undefined();
}

static zx_value label_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(binding, zxv_array());
  zx_value glyphs = zxv_import("./records.c", "GlyphLayout");
  u_set(self, "_glyphs", zxv_call0(glyphs));
  u_set(self, "_measure", zxv_call0(glyphs));
  u_set(self, "_text", zxv_call0(zxv_import("./arrays.c", "CharArray")));
  u_number(self, "_intValue", -2147483648.0);
  u_number(self, "_labelAlign", 8);
  u_number(self, "_lineAlign", 8);
  u_number(self, "_fontX", 1);
  u_number(self, "_fontY", 1);
  u_number(self, "_lastHeight", 0);
  u_set(self, "_wrap", zxv_boolean(0));
  u_set(self, "_scaled", zxv_boolean(0));
  u_set(self, "_ellipsis", zxv_null());
  u_set(self, "_justify", u_get(zxv_import("./contracts.c", "Justify"), "None"));

  zx_value methods;
  if (gdx_class(self, "label", 0, &methods)) {
    static const char *const config[] = {
        "invalidate",  "setAlignment", "setWrap",       "setJustify",
        "setEllipsis", "setFontScale", "setFontScaleX", "setFontScaleY"};
    for (int i = 0; i < u_count(config); i++) {
      gdx_share(methods, config[i], label_config, i, 0);
    }
    gdx_share_self(methods, "setStyle", label_style);
    gdx_share_self(methods, "draw", label_draw);
    gdx_share(methods, "setText", label_text, 0, 0);
    gdx_share(methods, "textEquals", label_text, 1, 0);
    gdx_share(methods, "toString", label_text, 2, 0);
    gdx_share(methods, "getPrefWidth", label_measure, 0, 0);
    gdx_share(methods, "getPrefHeight", label_measure, 1, 0);
    gdx_share(methods, "layout", label_measure, 2, 0);
    gdx_implement(methods, SCENE_BASE "ui.Styleable");
    static const char *const fields[] = {"_text",       "_style",     "_glyphs",
                                         "_fontX",      "_fontY",     "_wrap",
                                         "_labelAlign", "_lineAlign", "_justify"};
    static const char *const getters[] = {
        "getText", "getStyle",      "getGlyphLayout", "getFontScaleX", "getFontScaleY",
        "getWrap", "getLabelAlign", "getLineAlign",   "getJustify"};
    for (int i = 0; i < u_count(fields); i++) {
      scene_share_read(methods, fields[i], getters[i]);
    }
    hook_share(methods, label_hooks);
    gdx_identify(methods, SCENE_BASE "ui.Label");
  }

  u_set(self, "_given", args);
  scene_start(self, zxv_bind(label_begin, self));

  return self;
}
#endif
