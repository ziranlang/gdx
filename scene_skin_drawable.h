#ifndef GDX_SCENE_SKIN_DRAWABLE_H
#define GDX_SCENE_SKIN_DRAWABLE_H
#define SKIN_PATCH "com.badlogic.gdx.graphics.g2d.NinePatch"
#define SKIN_SPRITE "com.badlogic.gdx.graphics.g2d.Sprite"

static zx_value skin_failure(const char *message, zx_value name) {
  zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                       zxv_concat(zxv_string(message), name)));
  return zxv_null();
}

static int skin_trimmed(zx_value region) {
  return u_is_function(u_get(region, "findValue")) &&
         (zxv_truth(u_get(region, "rotate")) ||
          u_num(region, "packedWidth") != u_num(region, "originalWidth") ||
          u_num(region, "packedHeight") != u_num(region, "originalHeight"));
}

static zx_value skin_splits(zx_value region) {
  return u_is_function(u_get(region, "findValue"))
             ? zxv_method1(region, "findValue", zxv_string("split"))
             : zxv_null();
}

static zx_value skin_patch(zx_value region, zx_value scale) {
  zx_value splits = skin_splits(region),
           ctor = zxv_import("./contracts.c", "NinePatch"), patch;
  if (u_is_null(splits)) {
    patch = zxv_call1(ctor, region);
  } else {
    patch = zxv_call(ctor, zxv_list(region, u_at(splits, 0), u_at(splits, 1),
                                    u_at(splits, 2), u_at(splits, 3)));
    zx_value pads = zxv_method1(region, "findValue", zxv_string("pad"));
    if (!u_is_null(pads)) {
      zxv_call_receiver(
          u_get(patch, "setPadding"), patch,
          zxv_list(u_at(pads, 0), u_at(pads, 1), u_at(pads, 2), u_at(pads, 3)));
    }
  }
  if (zxv_as_number(scale) != 1) {
    zxv_method2(patch, "scale", scale, scale);
  }
  return patch;
}

static zx_value skin_sprite(zx_value region, float scale) {
  zx_value ctor = skin_trimmed(region) ? zxv_import("./contracts.c", "AtlasSprite")
                                       : zxv_import("./contracts.c", "Sprite");
  zx_value sprite = zxv_call1(ctor, region);
  if (scale != 1) {
    zxv_method2(
        sprite, "setSize",
        zxv_number((float)zxv_as_number(zxv_method0(sprite, "getWidth")) * scale),
        zxv_number((float)zxv_as_number(zxv_method0(sprite, "getHeight")) * scale));
  }
  return sprite;
}

static zx_value skin_drawable(zx_value self, zx_value name, zx_value region) {
  zx_value drawable = zxv_null();
  if (!u_is_null(region)) {
    if (!u_is_null(skin_splits(region))) {
      drawable = zxv_call1(zxv_import("./records.c", "NinePatchDrawable"),
                           zxv_method1(self, "getPatch", name));
    } else if (skin_trimmed(region)) {
      drawable = zxv_call1(zxv_import("./records.c", "SpriteDrawable"),
                           zxv_method1(self, "getSprite", name));
    } else {
      drawable = zxv_call1(zxv_import("./records.c", "TextureRegionDrawable"), region);
      if (u_num(self, "factor") != 1) {
        zxv_method1(self, "scale", drawable);
      }
    }
  } else {
    zx_value patch = skin_lookup(self, name, zxv_string(SKIN_PATCH), 0),
             sprite = skin_lookup(self, name, zxv_string(SKIN_SPRITE), 0);
    if (!u_is_null(patch)) {
      drawable = zxv_call1(zxv_import("./records.c", "NinePatchDrawable"), patch);
    } else if (!u_is_null(sprite)) {
      drawable = zxv_call1(zxv_import("./records.c", "SpriteDrawable"), sprite);
    } else {
      return skin_failure("No Drawable, NinePatch, TextureRegion, Texture, or Sprite "
                          "registered with name: ",
                          name);
    }
  }
  zxv_method1(drawable, "setName", name);
  return drawable;
}

static zx_value skin_graphic(zx_value self, zx_value name, zx_value key) {
  zx_value item = skin_lookup(self, name, key, 0);
  if (!u_is_null(item)) {
    return item;
  }
  zx_value region = skin_region(self, name, 0);
  if (zxv_equal(key, zxv_string(SKIN_DRAWABLE))) {
    item = skin_drawable(self, name, region);
  } else if (u_is_null(region)) {
    return skin_failure(
        "No NinePatch, TextureRegion, or Texture registered with name: ", name);
  } else if (zxv_equal(key, zxv_string(SKIN_PATCH))) {
    item = skin_patch(region, u_get(self, "factor"));
  } else {
    item = skin_sprite(region, u_num(self, "factor"));
  }
  zxv_method2(skin_map(self, key, 1), "put", name, item);
  return item;
}

static zx_value skin_copy(zx_value self, zx_value args) {
  zx_value d = u_at(args, 0);
  if (zxv_value_type(d) == ZXV_STRING) {
    d = zxv_method1(self, "getDrawable", d);
  }
  zx_value ctor = zxv_null();
  if (u_is_function(u_get(d, "getRegion"))) {
    ctor = zxv_import("./records.c", "TextureRegionDrawable");
  } else if (u_is_function(u_get(d, "getPatch"))) {
    ctor = zxv_import("./records.c", "NinePatchDrawable");
  } else if (u_is_function(u_get(d, "getSprite"))) {
    ctor = zxv_import("./records.c", "SpriteDrawable");
  } else {
    return skin_failure("Unable to copy, unknown drawable type: class ",
                        u_get(d, "__gdxConcreteClass"));
  }
  if (zxv_length(args) == 1) {
    return zxv_call1(ctor, d);
  }
  zx_value color = zxv_length(args) == 2
                       ? u_at(args, 1)
                       : zxv_call(zxv_import("./color.c", "Color"),
                                  zxv_method1(args, "slice", zxv_number(1)));
  zx_value result = zxv_method1(d, "tint", color);
  zx_value prefix =
      zxv_concat(zxv_to_string(zxv_method0(d, "getName")), zxv_string(" ("));
  zxv_method1(
      result, "setName",
      zxv_concat(zxv_concat(prefix, zxv_method0(color, "toString")), zxv_string(")")));
  return result;
}
#endif
