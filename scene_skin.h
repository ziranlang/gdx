#ifndef GDX_SCENE_SKIN_H
#define GDX_SCENE_SKIN_H

#define SKIN_CLASS SCENE_BASE "ui.Skin"
#define SKIN_REGION "com.badlogic.gdx.graphics.g2d.TextureRegion"
#define SKIN_COLOR "com.badlogic.gdx.graphics.Color"
#define SKIN_DRAWABLE SCENE_BASE "utils.Drawable"

static void skin_invalid(const char *message) {
  zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                       zxv_string(message)));
}

static zx_value skin_type(zx_value token) {
  if (u_is_null(token)) {
    skin_invalid("type cannot be null.");
  }
  zx_value info = gdx_known_class(token);
  if (!u_is_undefined(info)) {
    return u_get(info, "name");
  }
  if (u_is_function(u_get(token, "getName"))) {
    return zxv_method0(token, "getName");
  }
  contract_error("IllegalArgumentException");
  return zxv_null();
}

static zx_value skin_map(zx_value self, zx_value key, int create) {
  zx_value groups = u_get(self, "groups"), map = zxv_method1(groups, "get", key);
  if (create && u_is_null(map)) {
    map = zxv_call0(zxv_import("./collections.c", "ObjectMap"));
    zxv_method2(groups, "put", key, map);
  }
  return map;
}

/* The name Java gives to a class whose key has a dot before a nested one. */
static zx_value skin_class_name(zx_value key) {
  zx_value text = zxv_string("");
  for (int i = 0, n = zxv_length(key), nested = 0; i < n; i++) {
    int c = zxv_char_code(key, i);
    nested |= c >= 'A' && c <= 'Z';
    text = zxv_concat(text, c == '.' && nested ? zxv_string("$") : zxv_char(c));
  }
  return text;
}

static zx_value skin_lookup(zx_value self, zx_value name, zx_value key, int required) {
  zx_value map = skin_map(self, key, 0);
  zx_value item = u_is_null(map) ? zxv_null() : zxv_method1(map, "get", name);
  if (required && u_is_null(item)) {
    zx_value message =
        zxv_concat(zxv_concat(zxv_string("No "), skin_class_name(key)),
                   zxv_concat(zxv_string(" registered with name: "), name));
    zxv_throw(
        zxv_record("name", zxv_string("GdxRuntimeException"), "message", message));
  }
  return item;
}

static int is_skin(zx_value value) {
  return !u_is_null(value) && !u_is_undefined(value) &&
         zxv_truth(u_get(value, "[[java:" SKIN_CLASS "]]"));
}

static zx_value skin_style(zx_value args, int index, const char *type,
                           const char *standard) {
  zx_value source = u_at(args, index);
  if (!is_skin(source)) {
    return source;
  }
  zx_value name = u_at(args, index + 1);
  if (u_is_undefined(name)) {
    name = zxv_string(standard);
  }
  return skin_lookup(source, name, zxv_string(type), 1);
}

enum {
  SK_ADD,
  SK_REMOVE,
  SK_GET,
  SK_OPTIONAL,
  SK_HAS,
  SK_ALL,
  SK_FIND,
  SK_COLOR,
  SK_DRAWABLE,
  SK_FONT,
  SK_SCALE,
  SK_SET_SCALE,
  SK_ENABLE,
  SK_REFLECT,
  SK_ATLAS,
  SK_ADD_REGIONS,
  SK_REGION,
  SK_REGIONS,
  SK_PATCH,
  SK_SPRITE,
  SK_COPY,
  SK_TILE
};

static zx_value skin_find(zx_value self, zx_value item) {
  if (u_is_null(item)) {
    skin_invalid("style cannot be null.");
  }
  zx_value map = skin_map(self, gdx_class_name(item), 0);
  return u_is_null(map) ? zxv_null()
                        : zxv_method2(map, "findKey", item, zxv_boolean(1));
}

static zx_value skin_enabled_name(zx_value name, int enabled) {
  zx_value suffix = zxv_string("-disabled"), result = zxv_string("");
  int start = 0, n = zxv_length(name);
  for (int i = 0; i + 9 <= n; i++) {
    if (zxv_char_code(name, i) == '-' &&
        zxv_equal(zxv_method2(name, "slice", zxv_number(i), zxv_number(i + 9)),
                  suffix)) {
      result = zxv_concat(result,
                          zxv_method2(name, "slice", zxv_number(start), zxv_number(i)));
      start = i + 9;
      i += 8;
    }
  }
  result = zxv_concat(result, zxv_method1(name, "slice", zxv_number(start)));
  return enabled ? result : zxv_concat(result, suffix);
}

static zx_value skin_indexed_name(zx_value name, int index) {
  return zxv_concat(zxv_concat(name, zxv_string("_")),
                    zxv_to_string(zxv_number(index)));
}

static void skin_add_regions(zx_value self, zx_value atlas) {
  zx_value regions = zxv_method0(atlas, "getRegions");
  for (int i = 0; i < u_num(regions, "size"); i++) {
    zx_value region = zxv_method1(regions, "get", zxv_number(i)),
             name = u_get(region, "name");
    int index = u_num(region, "index");
    if (index != -1) {
      name = skin_indexed_name(name, index);
    }
    zxv_method2(skin_map(self, zxv_string(SKIN_REGION), 1), "put", name, region);
  }
}

static zx_value skin_region(zx_value self, zx_value name, int required) {
  zx_value key = zxv_string(SKIN_REGION), region = skin_lookup(self, name, key, 0);
  if (!u_is_null(region)) {
    return region;
  }
  zx_value texture =
      skin_lookup(self, name, zxv_string("com.badlogic.gdx.graphics.Texture"), 0);
  if (u_is_null(texture)) {
    if (!required) {
      return zxv_null();
    }
    zxv_throw(zxv_record(
        "name", zxv_string("GdxRuntimeException"), "message",
        zxv_concat(zxv_string("No TextureRegion or Texture registered with name: "),
                   name)));
  }
  region = zxv_call1(zxv_import("./contracts.c", "TextureRegion"), texture);
  zxv_method2(skin_map(self, key, 1), "put", name, region);
  return region;
}

#include "scene_skin_drawable.h"

static zx_value skin_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0), b = u_at(args, 1);
  int op = u_int(binding, 1), count = zxv_length(args);
  if (op == SK_TILE) {
    zx_value key = zxv_string(SCENE_BASE "utils.TiledDrawable"),
             tile = skin_lookup(self, a, key, 0);
    if (u_is_null(tile)) {
      tile = zxv_call1(zxv_import("./records.c", "TiledDrawable"),
                       skin_region(self, a, 1));
      zxv_method1(tile, "setName", a);
      if (u_num(self, "factor") != 1) {
        zxv_method1(self, "scale", tile);
        zxv_method1(tile, "setScale", u_get(self, "factor"));
      }
      zxv_method2(skin_map(self, key, 1), "put", a, tile);
    }
    return tile;
  }
  if (op == SK_COPY) {
    return skin_copy(self, args);
  }
  if (op == SK_PATCH || op == SK_SPRITE || op == SK_DRAWABLE) {
    return skin_graphic(self, a,
                        zxv_string(op == SK_PATCH    ? SKIN_PATCH
                                   : op == SK_SPRITE ? SKIN_SPRITE
                                                     : SKIN_DRAWABLE));
  }
  if (op == SK_ATLAS) {
    return u_get(self, "atlas");
  }
  if (op == SK_ADD_REGIONS) {
    skin_add_regions(self, a);
    return zxv_undefined();
  }
  if (op == SK_REGION) {
    return skin_region(self, a, 1);
  }
  if (op == SK_REGIONS) {
    zx_value out = zxv_null();
    for (int i = 0;; i++) {
      zx_value region =
          skin_lookup(self, skin_indexed_name(a, i), zxv_string(SKIN_REGION), 0);
      if (u_is_null(region)) {
        return out;
      }
      if (i == 0) {
        out = zxv_call0(zxv_import("./collections.c", "Array"));
      }
      zxv_method1(out, "add", region);
    }
  }
  if (op == SK_ADD) {
    if (u_is_null(a)) {
      skin_invalid("name cannot be null.");
    }
    if (u_is_null(b)) {
      if (count == 2) {
        contract_error("NullPointerException");
      }
      skin_invalid("resource cannot be null.");
    }
    zx_value key = count == 2 ? gdx_class_name(b) : skin_type(u_at(args, 2));
    if (u_is_undefined(key)) {
      contract_error("IllegalArgumentException");
    }
    zxv_method2(skin_map(self, key, 1), "put", a, b);
  } else if (op == SK_ALL) {
    return skin_map(self, skin_type(a), 0);
  } else if (op == SK_FIND) {
    return skin_find(self, a);
  } else if (op == SK_SET_SCALE) {
    u_set(self, "factor", a);
  } else if (op == SK_SCALE) {
    static const char *const getters[] = {"getLeftWidth",    "getRightWidth",
                                          "getBottomHeight", "getTopHeight",
                                          "getMinWidth",     "getMinHeight"};
    static const char *const setters[] = {"setLeftWidth",    "setRightWidth",
                                          "setBottomHeight", "setTopHeight",
                                          "setMinWidth",     "setMinHeight"};
    for (int i = 0; i < 6; i++) {
      float size = zxv_as_number(gdx_invoke(a, getters[i], zxv_array()));
      gdx_invoke(a, setters[i],
                 zxv_list(zxv_number(size * (float)u_num(self, "factor"))));
    }
  } else if (op == SK_ENABLE || op == SK_REFLECT) {
    if (op == SK_REFLECT && !u_is_function(u_get(a, "getStyle"))) {
      return zxv_undefined();
    }
    zx_value style = zxv_method0(a, "getStyle"), name = skin_find(self, style);
    if (!u_is_null(name)) {
      zx_value next = skin_lookup(self, skin_enabled_name(name, zxv_truth(b)),
                                  gdx_class_name(style), 1);
      if (u_is_function(u_get(a, "setStyle"))) {
        zxv_method1(a, "setStyle", next);
      }
    }
  } else {
    zx_value name = count == 1 && op == SK_GET ? zxv_string("default") : a;
    if (op == SK_REMOVE ? u_is_null(b) : u_is_null(name) && op != SK_HAS) {
      skin_invalid(op == SK_REMOVE ? "key cannot be null." : "name cannot be null.");
    }
    if (op == SK_HAS && (u_is_null(name) || u_is_null(b))) {
      return zxv_boolean(0);
    }
    zx_value key = op == SK_COLOR ? zxv_string(SKIN_COLOR)
                   : op == SK_FONT
                       ? zxv_string("com.badlogic.gdx.graphics.g2d.BitmapFont")
                       : skin_type(count == 1 ? a : b);
    if (op == SK_GET && (zxv_equal(key, zxv_string(SKIN_DRAWABLE)) ||
                         zxv_equal(key, zxv_string(SKIN_PATCH)) ||
                         zxv_equal(key, zxv_string(SKIN_SPRITE)))) {
      return skin_graphic(self, name, key);
    }
    if (op == SK_GET && zxv_equal(key, zxv_string(SKIN_REGION))) {
      return skin_region(self, name, 1);
    }
    if (op == SK_REMOVE) {
      zx_value map = skin_map(self, key, 0);
      if (u_is_null(map)) {
        contract_error("NullPointerException");
      }
      zxv_method1(map, "remove", name);
    } else {
      zx_value item = skin_lookup(self, name, key, op != SK_OPTIONAL && op != SK_HAS);
      return op == SK_HAS ? zxv_boolean(!u_is_null(item)) : item;
    }
  }
  return zxv_undefined();
}

/* Names a skin file may use in place of full class names. */
static zx_value skin_class_tags(void) {
  static const char *const names[] = {
      "graphics.g2d.BitmapFont",
      "graphics.Color",
      "scenes.scene2d.ui.Skin.TintedDrawable",
      "scenes.scene2d.utils.NinePatchDrawable",
      "scenes.scene2d.utils.SpriteDrawable",
      "scenes.scene2d.utils.TextureRegionDrawable",
      "scenes.scene2d.utils.TiledDrawable",
      "scenes.scene2d.ui.Button.ButtonStyle",
      "scenes.scene2d.ui.CheckBox.CheckBoxStyle",
      "scenes.scene2d.ui.ImageButton.ImageButtonStyle",
      "scenes.scene2d.ui.ImageTextButton.ImageTextButtonStyle",
      "scenes.scene2d.ui.Label.LabelStyle",
      "scenes.scene2d.ui.List.ListStyle",
      "scenes.scene2d.ui.ProgressBar.ProgressBarStyle",
      "scenes.scene2d.ui.ScrollPane.ScrollPaneStyle",
      "scenes.scene2d.ui.SelectBox.SelectBoxStyle",
      "scenes.scene2d.ui.Slider.SliderStyle",
      "scenes.scene2d.ui.SplitPane.SplitPaneStyle",
      "scenes.scene2d.ui.TextButton.TextButtonStyle",
      "scenes.scene2d.ui.TextField.TextFieldStyle",
      "scenes.scene2d.ui.TextTooltip.TextTooltipStyle",
      "scenes.scene2d.ui.Touchpad.TouchpadStyle",
      "scenes.scene2d.ui.Tree.TreeStyle",
      "scenes.scene2d.ui.Window.WindowStyle"};
  zx_value tags = zxv_call0(zxv_import("./collections.c", "ObjectMap"));
  zxv_import("./records.c", "BitmapFont");
  zxv_import("./color.c", "Color");
  for (int i = 0; i < u_count(names); i++) {
    zx_value info =
        zxv_get(gdx_class_table(),
                zxv_concat(zxv_string("com.badlogic.gdx."), zxv_string(names[i])));
    zxv_method2(tags, "put", gdx_info_simple(info), u_get(info, "class"));
  }
  return tags;
}

static zx_value skin_tags(zx_value self, zx_value args) {
  if (u_is_undefined(u_get(self, "tags"))) {
    u_set(self, "tags", skin_class_tags());
  }
  return u_get(self, "tags");
}

static void skin_dispose_item(zx_value item) {
  if (!u_is_null(item) && u_is_function(u_get(item, "dispose"))) {
    gdx_invoke(item, "dispose", zxv_array());
  }
}

static zx_value skin_dispose(zx_value self, zx_value args) {
  skin_dispose_item(u_get(self, "atlas"));
  zx_value groups =
      zxv_method0(zxv_method0(u_get(self, "groups"), "values"), "toArray");
  for (int i = 0; i < u_num(groups, "size"); i++) {
    zx_value items = zxv_method0(
        zxv_method0(zxv_method1(groups, "get", zxv_number(i)), "values"), "toArray");
    for (int j = 0; j < u_num(items, "size"); j++) {
      skin_dispose_item(zxv_method1(items, "get", zxv_number(j)));
    }
  }
  return zxv_undefined();
}

#include "skin_file.h"

static zx_value skin_start(zx_value given, zx_value args) {
  zx_value self = u_at(given, 0), atlas = u_at(given, 1), file = u_at(given, 2);
  if (!u_is_undefined(atlas)) {
    zxv_method1(self, "addRegions", atlas);
  }
  return u_is_undefined(file) ? file : zxv_method1(self, "load", file);
}

static zx_value skin_new(zx_value binding, zx_value args) {
  zx_value self =
      zxv_record("groups", zxv_call0(zxv_import("./collections.c", "ObjectMap")),
                 "factor", zxv_number(1));

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {"add",         "remove",
                                          "get",         "optional",
                                          "has",         "getAll",
                                          "find",        "getColor",
                                          "getDrawable", "getFont",
                                          "scale",       "setScale",
                                          "setEnabled",  "setEnabledReflection",
                                          "getAtlas",    "addRegions",
                                          "getRegion",   "getRegions",
                                          "getPatch",    "getSprite",
                                          "newDrawable", "getTiledDrawable"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], skin_method, i, 0);
    }
    gdx_share_self(shared, "dispose", skin_dispose);
    gdx_share_self(shared, "getJsonClassTags", skin_tags);
    gdx_share_self(shared, "load", skin_file_load);
    gdx_identify(shared, SKIN_CLASS);
    hook_share(shared, skin_hooks);
  }
  zxv_set_prototype(self, shared);

  zx_value file = u_at(args, 0), atlas = file;
  int stored = u_is_object(file) && u_is_function(u_get(file, "sibling"));
  if (stored) {
    atlas = gdx_count(args) > 1 ? u_at(args, 1) : skin_file_atlas(file);
  }
  u_set(self, "atlas", u_is_undefined(atlas) ? zxv_null() : atlas);

  scene_open(self);
  scene_start(self, zxv_bind(skin_start,
                             zxv_list(self, atlas, stored ? file : zxv_undefined())));
  return self;
}
#endif
