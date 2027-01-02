#ifndef GDX_SCENE_TEXT_BUTTON_H
#define GDX_SCENE_TEXT_BUTTON_H
#define TEXT_STYLE SCENE_BASE "ui.TextButton.TextButtonStyle"
#define IMAGE_TEXT_STYLE SCENE_BASE "ui.ImageTextButton.ImageTextButtonStyle"
#define CHECK_STYLE SCENE_BASE "ui.CheckBox.CheckBoxStyle"

static zx_value text_button_style(zx_value self, zx_value args) {
  int kind = u_num(self, "_textKind");
  zx_value st = u_at(args, 0);
  if (kind == TEXT_ONLY && u_is_null(st)) {
    gdx_raise("NullPointerException", "style cannot be null", 0, 0, 0);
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
  zx_value label = u_get(self, "_label");
  if (kind == IMAGE_TEXT && !u_is_undefined(u_get(self, "_image"))) {
    zxv_method0(self, "updateImage");
  }
  if (!u_is_null(label) && !u_is_undefined(label)) {
    zx_value style = zxv_method0(label, "getStyle");
    u_set(style, "font", u_get(st, "font"));
    u_set(style, "fontColor",
          kind == IMAGE_TEXT ? zxv_method0(self, "getFontColor")
                             : u_get(st, "fontColor"));
    zxv_method1(label, "setStyle", style);
  }
  return zxv_undefined();
}

static zx_value button_color(zx_value self, zx_value style);

static zx_value text_button_color(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  return button_color(self, u_get(self, "_style"));
}

static zx_value text_button_label_new(zx_value unused, zx_value args) {
  return zxv_call2(scene_label_type, u_at(args, 1), u_at(args, 2));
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
  zx_value prefix =
      scene_title(self, kind == IMAGE_TEXT ? "ImageTextButton " : "TextButton ");
  if (kind == IMAGE_TEXT) {
    zx_value art = zxv_method0(u_get(self, "_image"), "getDrawable");
    prefix =
        zxv_concat(zxv_concat(prefix, u_is_null(art) ? zxv_string("null")
                                                     : zxv_method0(art, "toString")),
                   zxv_string(" "));
  }
  return zxv_concat(prefix, zxv_method0(zxv_method0(self, "getText"), "toString"));
}

static zx_value text_button_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  int kind = u_num(self, "_textKind");
  zx_value source = u_at(args, 1), st = source;
  if (is_skin(source)) {
    st = skin_style(args, 1,
                    kind == CHECK_BOX    ? CHECK_STYLE
                    : kind == IMAGE_TEXT ? IMAGE_TEXT_STYLE
                                         : TEXT_STYLE,
                    "default");
  }
  zxv_method1(self, "setStyle", st);
  if (kind == IMAGE_TEXT) {
    scene_fit(self);
    zxv_method1(zxv_method0(self, "defaults"), "space", zxv_number(3));
    u_set(self, "_image", zxv_method0(self, "newImage"));
  }
  zx_value style = zxv_call2(zxv_import("./records.c", "LabelStyle"), u_get(st, "font"),
                             u_get(st, "fontColor")),
           label = zxv_method2(self, "newLabel", u_at(args, 0), style);
  u_set(self, "_label", label);
  zxv_method1(label, "setAlignment", zxv_number(1));
  if (kind == IMAGE_TEXT) {
    zxv_method1(self, "add", u_get(self, "_image"));
    zxv_method1(self, "add", label);
    zxv_method1(self, "setStyle", st);
  } else {
    zxv_method0(zxv_method1(self, "add", label), "grow");
  }
  scene_fit(self);
  if (kind == CHECK_BOX) {
    zxv_method1(label, "setAlignment", zxv_number(8));
    zx_value image = zxv_method0(self, "newImage");
    u_set(self, "_image", image);
    zxv_method1(image, "setDrawable", u_get(st, "checkboxOff"));
    zxv_method0(self, "clearChildren");
    u_set(self, "_imageCell", zxv_method1(self, "add", image));
    zxv_method1(self, "add", label);
    scene_fit(self);
  } else if (is_skin(source)) {
    zxv_method1(self, "setSkin", source);
  }
  return zxv_undefined();
}

static zx_value text_button_new(zx_value binding, zx_value args) {
  int kind = u_int(binding, 3);
  zx_value self = button_new(binding, zxv_array());
  u_number(self, "_textKind", kind);
  u_set(self, "_label", zxv_null());

  zx_value methods;
  if (gdx_class(self, "text_button", 0, &methods)) {
    gdx_share_self(methods, "getLabelCell", text_button_cell);
    gdx_share_self(methods, "setLabel", text_button_label);
    gdx_share_self(methods, "getText", text_button_get);
    gdx_share_self(methods, "setText", text_button_set);
    gdx_share_self(methods, "toString", text_button_string);
    gdx_share_self(methods, "setStyle", text_button_style);
    hook_share(methods, text_button_hooks);
    scene_share_read(methods, "_label", "getLabel");
  }

  if (kind != TEXT_ONLY) {
    hook_share(self, image_button_hooks);
    scene_read(self, "_image", "getImage");
    if (kind == CHECK_BOX) {
      scene_read(self, "_imageCell", "getImageCell");
    } else {
      u_set(self, "getImageCell", zxv_bind(image_button_cell, self));
    }
  }
  u_set(self, "_given", args);
  scene_start(self, zxv_bind(text_button_begin, self));
  if (kind == IMAGE_TEXT) {
    return gdx_identify(self, SCENE_BASE "ui.ImageTextButton");
  }
  self = gdx_identify(self, SCENE_BASE "ui.TextButton");
  return kind == CHECK_BOX ? gdx_identify(self, SCENE_BASE "ui.CheckBox") : self;
}
#endif
