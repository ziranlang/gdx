#ifndef GDX_SCENE_IMAGE_BUTTON_H
#define GDX_SCENE_IMAGE_BUTTON_H
#define IMAGE_BUTTON_STYLE SCENE_BASE "ui.ImageButton.ImageButtonStyle"

enum { TEXT_ONLY, IMAGE_TEXT, CHECK_BOX };

static zx_value check_image(zx_value self, zx_value style);

static zx_value image_button_art(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), style = u_get(self, "_style");
  return u_num(self, "_textKind") == CHECK_BOX ? check_image(self, style)
                                               : button_drawable(self, style, 1);
}

static zx_value image_button_update(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  return zxv_method1(u_get(self, "_image"), "setDrawable",
                     zxv_method0(self, "getImageDrawable"));
}

/* A check box does not scale its picture. */
static zx_value image_button_image(zx_value unused, zx_value args) {
  int check = u_num(hook_self(args), "_textKind") == CHECK_BOX;
  return zxv_call2(scene_image_type, zxv_null(),
                   u_get(zxv_import("./gdx.c", "Scaling"), check ? "none" : "fit"));
}

static zx_value image_button_style(zx_value self, zx_value args) {
  zx_value style = u_at(args, 0);
  if (u_is_null(style) || !zxv_truth(u_get(style, "[[java:" IMAGE_BUTTON_STYLE "]]"))) {
    bar_invalid(zxv_string("style must be an ImageButtonStyle."));
  }
  button_style(self, args);
  if (!u_is_undefined(u_get(self, "_image"))) {
    zxv_method0(self, "updateImage");
  }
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
  return zxv_concat(scene_title(self, "ImageButton "),
                    u_is_null(drawable) ? zxv_string("null")
                                        : zxv_method0(drawable, "toString"));
}

static zx_value image_button_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  zx_value first = u_at(args, 0), style = first;
  if (is_skin(first)) {
    style = skin_style(args, 0, IMAGE_BUTTON_STYLE, "default");
  } else if (u_is_null(first) || u_is_function(u_get(first, "getMinWidth"))) {
    style = zxv_call0(zxv_import("./records.c", "ImageButtonStyle"));
    static const char *const states[] = {"imageUp", "imageDown", "imageChecked"};
    for (int i = 0; i < 3; i++) {
      if (!i || !u_is_undefined(u_at(args, i))) {
        u_set(style, states[i], u_at(args, i));
      }
    }
  }
  zxv_method1(self, "setStyle", style);
  scene_fit(self);
  zx_value image = zxv_method0(self, "newImage");
  u_set(self, "_image", image);
  zxv_method1(self, "add", image);
  zxv_method1(self, "setStyle", style);
  scene_fit(self);
  if (is_skin(first)) {
    zxv_method1(self, "setSkin", first);
  }
  return zxv_undefined();
}

static zx_value image_button_new(zx_value binding, zx_value args) {
  zx_value self = button_new(binding, zxv_array());

  zx_value methods;
  if (gdx_class(self, "image_button", 0, &methods)) {
    gdx_share_self(methods, "getImageCell", image_button_cell);
    gdx_share_self(methods, "setStyle", image_button_style);
    gdx_share_self(methods, "toString", image_button_text);
    hook_share(methods, image_button_hooks);
    scene_share_read(methods, "_image", "getImage");
    gdx_identify(methods, SCENE_BASE "ui.ImageButton");
  }

  u_set(self, "_given", args);
  scene_start(self, zxv_bind(image_button_begin, self));
  return self;
}
#endif
