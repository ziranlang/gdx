#ifndef GDX_RECORDS_DRAWABLE_H
#define GDX_RECORDS_DRAWABLE_H
#define DRAWABLE_PACKAGE "com.badlogic.gdx.scenes.scene2d.utils."

enum { DRAW_PATCH, DRAW_SPRITE, DRAW_REGION };

static const char *drawable_types[] = {"NinePatchDrawable", "SpriteDrawable",
                                       "TextureRegionDrawable"};
static const char *drawable_classes[] = {DRAWABLE_PACKAGE "NinePatchDrawable",
                                         DRAWABLE_PACKAGE "SpriteDrawable",
                                         DRAWABLE_PACKAGE "TextureRegionDrawable"};

/* The drawable stores a reference and snapshots its requested layout size.
 * Changing the region or sprite afterwards does not relayout the widget. */
static void drawable_assign(zx_value self, int kind, zx_value value) {
  u_set(self, "_source", value);
  if (u_is_null(value)) {
    if (kind == DRAW_SPRITE) {
      record_null();
    }
    return;
  }
  static const char *const width[] = {"getTotalWidth", "getWidth", "getRegionWidth"};
  static const char *const height[] = {"getTotalHeight", "getHeight",
                                       "getRegionHeight"};
  u_set(self, "minWidth",
        zxv_call_receiver(u_get(value, width[kind]), value, zxv_array()));
  u_set(self, "minHeight",
        zxv_call_receiver(u_get(value, height[kind]), value, zxv_array()));
  if (kind == DRAW_PATCH) {
    static const char *const pad[] = {"getPadLeft", "getPadRight", "getPadTop",
                                      "getPadBottom"};
    for (int i = 0; i < 4; i++) {
      u_set(self, drawable_fields[i],
            zxv_call_receiver(u_get(value, pad[i]), value, zxv_array()));
    }
  }
}

static void drawable_draw_sprite(zx_value sprite, zx_value args) {
  zx_value batch = u_at(args, 0), color = zxv_method0(sprite, "getColor"),
           packed = zxv_method0(sprite, "getPackedColor");
  zxv_method1(sprite, "setColor",
              zxv_method1(color, "mul", zxv_method0(batch, "getColor")));
  int transformed = zxv_length(args) == 10;
  if (transformed) {
    zxv_method2(sprite, "setOrigin", u_at(args, 3), u_at(args, 4));
  }
  zxv_method1(sprite, "setRotation", transformed ? u_at(args, 9) : zxv_number(0));
  zxv_method2(sprite, "setScale", transformed ? u_at(args, 7) : zxv_number(1),
              transformed ? u_at(args, 8) : zxv_number(1));
  gdx_invoke(sprite, "setBounds",
             zxv_list(u_at(args, 1), u_at(args, 2), u_at(args, transformed ? 5 : 3),
                      u_at(args, transformed ? 6 : 4)));
  zxv_method1(sprite, "draw", batch);
  zxv_method1(sprite, "setPackedColor", packed);
}

static zx_value drawable_wrap(zx_value context, zx_value args);

static zx_value drawable_tint(zx_value self, int kind, zx_value source, zx_value tint) {
  if (u_is_null(source)) {
    record_null();
  }
  if (kind == DRAW_PATCH) {
    zx_value result = drawable_wrap(zxv_number(kind), zxv_list(self));
    u_set(result, "_source",
          zxv_call2(zxv_import("./contracts.c", "NinePatch"), source, tint));
    return result;
  }
  zx_value sprite = zxv_call1(zxv_import("./contracts.c", "Sprite"), source);
  zxv_method1(sprite, "setColor", tint);
  zxv_method2(sprite, "setSize", u_get(self, "minWidth"), u_get(self, "minHeight"));
  zx_value result = drawable_wrap(zxv_number(DRAW_SPRITE), zxv_list(sprite));
  for (int i = 0; i < 4; i++) {
    u_set(result, drawable_fields[i], u_get(self, drawable_fields[i]));
  }
  return result;
}

static zx_value drawable_dispatch(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), source = u_get(self, "_source");
  int kind = u_int(binding, 1), op = u_int(binding, 2);
  if (op == 0) {
    return source;
  }
  if (op == 1) {
    drawable_assign(self, kind, u_at(args, 0));
  } else if (op == 2) {
    return drawable_tint(self, kind, source, u_at(args, 0));
  } else if (kind == DRAW_REGION) {
    zx_value batch = u_at(args, 0), call = zxv_method0(args, "slice");
    zxv_set(call, zxv_number(0), source);
    zxv_call_receiver(u_get(batch, "draw"), batch, call);
  } else if (u_is_null(source)) {
    record_null();
  } else if (kind == DRAW_PATCH) {
    zxv_call_receiver(u_get(source, "draw"), source, args);
  } else {
    drawable_draw_sprite(source, args);
  }
  return zxv_undefined();
}

static zx_value drawable_wrap(zx_value context, zx_value args) {
  int kind = zxv_as_number(context);
  static const char *const getters[] = {"getPatch", "getSprite", "getRegion"};

  zx_value first = u_at(args, 0);
  int copy = !u_is_null(first) && !u_is_undefined(first) &&
             u_is_function(u_get(first, getters[kind])) &&
             u_is_function(u_get(first, "getMinWidth"));
  zx_value self = drawable_constructor(zxv_undefined(), copy ? args : zxv_array());
  u_set(self, "_source", zxv_null());
  u_set(self, "_transformDrawable", zxv_boolean(1));
  zx_value methods;
  if (gdx_class(self, "drawable_wrap", kind, &methods)) {
    static const char *const setters[] = {"setPatch", "setSprite", "setRegion"};
    gdx_share(methods, getters[kind], drawable_dispatch, kind, 0);
    gdx_share(methods, setters[kind], drawable_dispatch, kind, 1);
    gdx_share(methods, "tint", drawable_dispatch, kind, 2);
    gdx_share(methods, "draw", drawable_dispatch, kind, 3);
    gdx_identify(methods, DRAWABLE_PACKAGE "TransformDrawable");
    gdx_identify(methods, drawable_classes[kind]);
  }

  if (copy && kind == DRAW_PATCH) {
    u_set(self, "_source", u_get(first, "_source"));
  } else if (!u_is_undefined(first)) {
    zx_value value = copy ? u_get(first, "_source") : first;
    if (kind == DRAW_REGION && !u_is_null(value) &&
        !u_is_function(u_get(value, "getRegionWidth"))) {
      value = zxv_call1(zxv_import("./contracts.c", "TextureRegion"), value);
    }
    drawable_assign(self, kind, value);
  }

  return self;
}

static zx_value drawable_class(int kind) {
  zx_value type =
      gdx_register(zxv_bind(drawable_wrap, zxv_number(kind)), drawable_classes[kind],
                   GDX_DEFAULT_CTOR, DRAWABLE_PACKAGE "BaseDrawable");
  u_set(u_get(type, "__gdxClass"), "interfaceName",
        zxv_string(DRAWABLE_PACKAGE "TransformDrawable"));
  return type;
}
#endif
