#ifndef GDX_SCENE_TEXT_BUTTON_H
#define GDX_SCENE_TEXT_BUTTON_H
#define TEXT_STYLE SCENE_BASE "ui.TextButton.TextButtonStyle"
#define IMAGE_TEXT_STYLE SCENE_BASE "ui.ImageTextButton.ImageTextButtonStyle"
#define CHECK_STYLE SCENE_BASE "ui.CheckBox.CheckBoxStyle"

enum { TEXT_ONLY, IMAGE_TEXT, CHECK_BOX };

static zx_value text_button_style(zx_value self, zx_value args) {
  int kind = u_num(self, "_textKind");
  zx_value st = u_at(args, 0);
  if (kind == TEXT_ONLY && u_is_null(st)) {
    bar_invalid(zxv_string("style cannot be null"));
  }
  if (kind == IMAGE_TEXT &&
      (u_is_null(st) || !zxv_truth(u_get(st, "[[java:" IMAGE_TEXT_STYLE "]]")))) {
    bar_invalid(zxv_string("style must be a ImageTextButtonStyle."));
  }
  if (kind == CHECK_BOX &&
      (u_is_null(st) || !zxv_truth(u_get(st, "[[java:" CHECK_STYLE "]]")))) {
    bar_invalid(zxv_string("style must be a CheckBoxStyle."));
  }
  if (kind == TEXT_ONLY && !zxv_truth(u_get(st, "[[java:" TEXT_STYLE "]]")) &&
      !zxv_truth(u_get(st, "[[java:" CHECK_STYLE "]]")) &&
      !zxv_truth(u_get(st, "[[java:" IMAGE_TEXT_STYLE "]]"))) {
    bar_invalid(zxv_string("style must be a TextButtonStyle."));
  }
  button_style(self, args);
  if (kind == IMAGE_TEXT) {
    zxv_method1(u_get(self, "_image"), "setDrawable", button_drawable(self, st, 1));
  }
  zx_value label = u_get(self, "_label"), style = zxv_method0(label, "getStyle");
  u_set(style, "font", u_get(st, "font"));
  u_set(style, "fontColor", u_get(st, "fontColor"));
  zxv_method1(label, "setStyle", style);
  return zxv_undefined();
}

static zx_value text_button_cell(zx_value self, zx_value args) {
  return zxv_method1(self, "getCell", u_get(self, "_label"));
}

static zx_value text_button_label(zx_value self, zx_value args) {
  zx_value label = u_at(args, 0);
  if (u_is_null(label) && u_num(self, "_textKind") != IMAGE_TEXT) {
    bar_invalid(zxv_string("label cannot be null."));
  }
  zxv_method1(zxv_method0(self, "getLabelCell"), "setActor", label);
  u_set(self, "_label", label);
  return zxv_undefined();
}

static zx_value text_button_get(zx_value self, zx_value args) {
  return zxv_method0(u_get(self, "_label"), "getText");
}

static zx_value text_button_set(zx_value self, zx_value args) {
  zxv_method1(u_get(self, "_label"), "setText", u_at(args, 0));
  return zxv_undefined();
}

static zx_value text_button_string(zx_value self, zx_value args) {
  zx_value name = zxv_method0(self, "getName");
  if (!u_is_null(name)) {
    return name;
  }
  int kind = u_num(self, "_textKind");
  zx_value prefix = zxv_string(kind == CHECK_BOX ? "CheckBox: " : "TextButton: ");
  if (kind == IMAGE_TEXT) {
    zx_value art = zxv_method0(u_get(self, "_image"), "getDrawable");
    prefix = zxv_concat(
        zxv_concat(zxv_string("ImageTextButton: "),
                   u_is_null(art) ? zxv_string("null") : zxv_method0(art, "toString")),
        zxv_string(" "));
  }
  return zxv_concat(prefix, zxv_method0(zxv_method0(self, "getText"), "toString"));
}

static zx_value text_button_new(zx_value binding, zx_value args) {
  int kind = u_int(binding, 3);
  zx_value source = u_at(args, 1), st = source;
  if (is_skin(source)) {
    st = skin_style(args, 1,
                    kind == CHECK_BOX    ? CHECK_STYLE
                    : kind == IMAGE_TEXT ? IMAGE_TEXT_STYLE
                                         : TEXT_STYLE,
                    "default");
  }
  zx_value self = button_new(binding, zxv_list(st));
  u_number(self, "_textKind", kind);
  zx_value child = zxv_list(u_at(binding, 2), zxv_number(0), zxv_number(0));
  zx_value ls = zxv_call2(zxv_import("./records.c", "LabelStyle"), u_get(st, "font"),
                          u_get(st, "fontColor"));
  zx_value label = label_new(child, zxv_list(u_at(args, 0), ls));
  zxv_method1(label, "setAlignment", zxv_number(kind == CHECK_BOX ? 8 : 1));
  u_set(self, "_label", label);
  scene_read(self, "_label", "getLabel");
  u_set(self, "getLabelCell", zxv_bind(text_button_cell, self));
  u_set(self, "setLabel", zxv_bind(text_button_label, self));
  u_set(self, "getText", zxv_bind(text_button_get, self));
  u_set(self, "setText", zxv_bind(text_button_set, self));
  u_set(self, "toString", zxv_bind(text_button_string, self));
  u_set(self, "setStyle", zxv_bind(text_button_style, self));
  if (kind != TEXT_ONLY) {
    if (kind == IMAGE_TEXT) {
      zxv_method1(zxv_method0(self, "defaults"), "space", zxv_number(3));
    }
    zx_value scaling =
        u_get(zxv_import("./gdx.c", "Scaling"), kind == CHECK_BOX ? "none" : "fit");
    zx_value image =
        image_new(child, zxv_list(kind == CHECK_BOX ? u_get(st, "checkboxOff")
                                                    : button_drawable(self, st, 1),
                                  scaling));
    u_set(self, "_image", image);
    scene_read(self, "_image", "getImage");
    zx_value cell = zxv_method1(self, "add", image);
    if (kind == CHECK_BOX) {
      u_set(self, "_imageCell", cell);
      scene_read(self, "_imageCell", "getImageCell");
    } else {
      u_set(self, "getImageCell", zxv_bind(image_button_cell, self));
    }
  }
  zx_value cell = zxv_method1(self, "add", label);
  if (kind == TEXT_ONLY) {
    zxv_method0(cell, "grow");
  }
  zxv_method2(self, "setSize", zxv_method0(self, "getPrefWidth"),
              zxv_method0(self, "getPrefHeight"));
  if (is_skin(source) && kind != CHECK_BOX) {
    zxv_method1(self, "setSkin", source);
  }
  if (kind == IMAGE_TEXT) {
    return gdx_identify(self, SCENE_BASE "ui.ImageTextButton");
  }
  self = gdx_identify(self, SCENE_BASE "ui.TextButton");
  return kind == CHECK_BOX ? gdx_identify(self, SCENE_BASE "ui.CheckBox") : self;
}
#endif
