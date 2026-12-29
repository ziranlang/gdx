#ifndef GDX_SCENE_IMAGE_BUTTON_H
#define GDX_SCENE_IMAGE_BUTTON_H
#define IMAGE_BUTTON_STYLE SCENE_BASE "ui.ImageButton.ImageButtonStyle"

static zx_value image_button_style(zx_value self, zx_value args) {
  zx_value style = u_at(args, 0);
  if (u_is_null(style) || !zxv_truth(u_get(style, "[[java:" IMAGE_BUTTON_STYLE "]]"))) {
    bar_invalid(zxv_string("style must be an ImageButtonStyle."));
  }
  button_style(self, args);
  zxv_method1(u_get(self, "_image"), "setDrawable", button_drawable(self, style, 1));
  return zxv_undefined();
}

static zx_value image_button_cell(zx_value self, zx_value args) {
  return zxv_method1(self, "getCell", u_get(self, "_image"));
}

static zx_value image_button_text(zx_value self, zx_value args) {
  zx_value name = zxv_method0(self, "getName");
  if (!u_is_null(name)) {
    return name;
  }
  zx_value drawable = zxv_method0(u_get(self, "_image"), "getDrawable");
  return zxv_concat(zxv_string("ImageButton: "),
                    u_is_null(drawable) ? zxv_string("null")
                                        : zxv_method0(drawable, "toString"));
}

static zx_value image_button_new(zx_value binding, zx_value args) {
  zx_value first = u_at(args, 0), style = first;
  if (is_skin(first)) {
    style = skin_style(args, 0, IMAGE_BUTTON_STYLE, "default");
  } else if (u_is_null(first) || u_is_function(u_get(first, "getMinWidth"))) {
    style = zxv_call0(zxv_import("./records.c", "ImageButtonStyle"));
    u_set(style, "imageUp", first);
    if (!u_is_undefined(u_at(args, 1))) {
      u_set(style, "imageDown", u_at(args, 1));
    }
    if (!u_is_undefined(u_at(args, 2))) {
      u_set(style, "imageChecked", u_at(args, 2));
    }
  }
  zx_value self = button_new(binding, zxv_list(style));
  zx_value fit = u_get(zxv_import("./gdx.c", "Scaling"), "fit");
  zx_value image = image_new(zxv_list(u_at(binding, 2), zxv_number(0), zxv_number(0)),
                             zxv_list(zxv_null(), fit));
  u_set(self, "_image", image);
  scene_read(self, "_image", "getImage");
  u_set(self, "getImageCell", zxv_bind(image_button_cell, self));
  u_set(self, "setStyle", zxv_bind(image_button_style, self));
  u_set(self, "toString", zxv_bind(image_button_text, self));
  zxv_method1(self, "add", image);
  zxv_method1(self, "setStyle", style);
  zxv_method2(self, "setSize", zxv_method0(self, "getPrefWidth"),
              zxv_method0(self, "getPrefHeight"));
  if (is_skin(first)) {
    zxv_method1(self, "setSkin", first);
  }
  return gdx_identify(self, SCENE_BASE "ui.ImageButton");
}
#endif
