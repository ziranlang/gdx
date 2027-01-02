#ifndef GDX_SPRITE_H
#define GDX_SPRITE_H
#include "angles.h"

/* Each corner stores x, y, packed ABGR, u, v. Keep the same array alive
 * across edits, including the deferred updates for transformed geometry. */
static void sprite_put(zx_value v, int index, float value) {
  zxv_set(v, zxv_number(index), zxv_number(value));
}

static zx_value sprite_vertices(zx_value self) {
  zx_value v = u_get(self, "_vertices");
  if (!zxv_truth(u_get(self, "_dirty"))) {
    return v;
  }
  u_set(self, "_dirty", zxv_boolean(0));
  float ox = u_num(self, "originX"), oy = u_num(self, "originY"),
        sx = u_num(self, "scaleX"), sy = u_num(self, "scaleY");
  float x = u_num(self, "x"), y = u_num(self, "y"), w = u_num(self, "width"),
        h = u_num(self, "height"), angle = u_num(self, "rotation");
  float left = -ox * sx, right = (w - ox) * sx, bottom = -oy * sy, top = (h - oy) * sy;
  float cx = x + ox, cy = y + oy, c = gdx_sin(angle, 1, 1), s = gdx_sin(angle, 1, 0);
  float px[4], py[4];
  for (int i = 0; i < 4; i++) {
    float dx = i < 2 ? left : right, dy = i == 0 || i == 3 ? bottom : top;
    if (angle == 0) {
      px[i] = dx + cx;
      py[i] = dy + cy;
    } else if (i == 3) {
      px[i] = px[0] + (px[2] - px[1]);
      py[i] = py[2] - (py[1] - py[0]);
    } else {
      px[i] = dx * c - dy * s + cx;
      py[i] = dy * c + dx * s + cy;
    }
    sprite_put(v, 5 * i, px[i]);
    sprite_put(v, 5 * i + 1, py[i]);
  }
  return v;
}

static zx_value sprite_bounds(zx_value self, zx_value v) {
  if (!zxv_length(v)) {
    contract_error("ArrayIndexOutOfBoundsException");
  }
  zx_value bounds = u_get(self, "_bounds");
  if (u_is_null(bounds)) {
    bounds = zxv_call0(zxv_import("./gdx.c", "Rectangle"));
    u_set(self, "_bounds", bounds);
  }
  float left = u_at_number(v, 0), right = left, bottom = u_at_number(v, 1),
        top = bottom;
  for (int i = 5; i < zxv_length(v); i += 5) {
    float x = u_at_number(v, i), y = u_at_number(v, i + 1);
    if (x < left) {
      left = x;
    }
    if (x > right) {
      right = x;
    }
    if (y < bottom) {
      bottom = y;
    }
    if (y > top) {
      top = y;
    }
  }
  u_number(bounds, "x", left);
  u_number(bounds, "y", bottom);
  u_number(bounds, "width", right - left);
  u_number(bounds, "height", top - bottom);
  return bounds;
}

enum {
  SPR_BOUNDS,
  SPR_SIZE,
  SPR_POSITION,
  SPR_ANCHOR,
  SPR_CENTER,
  SPR_CENTER_X,
  SPR_CENTER_Y,
  SPR_X,
  SPR_Y,
  SPR_MOVE,
  SPR_MOVE_X,
  SPR_MOVE_Y,
  SPR_ORIGIN,
  SPR_MIDDLE,
  SPR_ROTATION,
  SPR_ROTATE,
  SPR_SCALE,
  SPR_GROW
};

static zx_value sprite_edit(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  float a = u_at_number(args, 0), b = u_at_number(args, 1), x = u_num(self, "x"),
        y = u_num(self, "y"), w = u_num(self, "width"), h = u_num(self, "height");
  float angle = u_num(self, "rotation"), sx = u_num(self, "scaleX"),
        sy = u_num(self, "scaleY");
  if (op >= SPR_ORIGIN) {
    if (op == SPR_ORIGIN || op == SPR_MIDDLE) {
      u_number(self, "originX", op == SPR_MIDDLE ? w / 2 : a);
      u_number(self, "originY", op == SPR_MIDDLE ? h / 2 : b);
    } else if (op == SPR_ROTATION || op == SPR_ROTATE) {
      if (op == SPR_ROTATE && a == 0) {
        return zxv_undefined();
      }
      u_number(self, "rotation", op == SPR_ROTATE ? angle + a : a);
    } else {
      u_number(self, "scaleX", op == SPR_GROW ? sx + a : a);
      u_number(self, "scaleY", op == SPR_GROW ? sy + a : zxv_length(args) == 1 ? a : b);
    }
    u_set(self, "_dirty", zxv_boolean(1));
    return zxv_undefined();
  }
  int writeX = op != SPR_Y && op != SPR_CENTER_Y && op != SPR_MOVE_Y;
  int writeY = op != SPR_X && op != SPR_CENTER_X && op != SPR_MOVE_X;
  int move = op >= SPR_MOVE;
  if (op == SPR_BOUNDS || op == SPR_SIZE) {
    int start = op == SPR_SIZE ? 0 : 2;
    w = u_at_number(args, start);
    h = u_at_number(args, start + 1);
    u_number(self, "width", w);
    u_number(self, "height", h);
  }
  if (op != SPR_SIZE) {
    if (writeX) {
      x = move                                     ? x + a
          : op == SPR_ANCHOR                       ? a - (float)u_num(self, "originX")
          : op == SPR_CENTER || op == SPR_CENTER_X ? a - w / 2
                                                   : a;
      u_number(self, "x", x);
    }
    if (writeY) {
      float value = writeX ? b : a;
      y = move               ? y + value
          : op == SPR_ANCHOR ? value - (float)u_num(self, "originY")
          : op == SPR_CENTER || op == SPR_CENTER_Y ? value - h / 2
                                                   : value;
      u_number(self, "y", y);
    }
  }
  if (zxv_truth(u_get(self, "_dirty")) || angle != 0 || sx != 1 || sy != 1) {
    u_set(self, "_dirty", zxv_boolean(1));
    return zxv_undefined();
  }
  zx_value v = u_get(self, "_vertices");
  for (int i = 0; i < 4; i++) {
    int j = i * 5;
    if (writeX) {
      sprite_put(v, j, move ? (float)u_at_number(v, j) + a : i < 2 ? x : x + w);
    }
    if (writeY) {
      sprite_put(v, j + 1,
                 move               ? (float)u_at_number(v, j + 1) + (writeX ? b : a)
                 : i == 0 || i == 3 ? y
                                    : y + h);
    }
  }
  return zxv_undefined();
}

static void sprite_unpack(zx_value color, float value) {
  uint32_t bits = gdx_float_color(value);
  zxv_method2(zxv_import("./color.c", "Color"), "abgr8888ToColor", color,
              zxv_number(gdx_i32(bits)));
}

static zx_value sprite_tint(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), v = u_get(self, "_vertices"),
           color = u_get(self, "_color"), packed;
  int op = u_int(binding, 1);
  if (op == 2) {
    float value = u_at_number(args, 0), old = u_num(self, "_packed");
    uint32_t bits = gdx_float_bits(value);
    if (value == old && bits == gdx_float_bits(old)) {
      return zxv_undefined();
    }
    sprite_unpack(color, value);
    packed = zxv_number(value);
  } else {
    if (op == 1) {
      float a = u_at_number(args, 0);
      if (a == u_num(color, "a")) {
        return zxv_undefined();
      }
      u_number(color, "a", a);
    } else {
      gdx_invoke(color, "set", args);
    }
    packed = zxv_method0(op == 0 && zxv_length(args) == 1 ? u_at(args, 0) : color,
                         "toFloatBits");
  }
  u_set(self, "_packed", packed);
  for (int i = 2; i < zxv_length(v); i += 5) {
    zxv_set(v, zxv_number(i), packed);
  }
  return zxv_undefined();
}

static zx_value sprite_uv(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), v = u_get(self, "_vertices");
  int op = u_int(binding, 1);
  if (op < 4) {
    region_method(zxv_list(self, zxv_number(op), zxv_number(1)), args);
    static const int starts[] = {3, 9, 13, 19};
    int j = starts[op];
    sprite_put(v, j, u_at_number(args, 0));
    sprite_put(v, (j + 5) % 20, u_at_number(args, 0));
    return zxv_undefined();
  }
  int flipX = zxv_truth(u_at(args, 0)), flipY = zxv_truth(u_at(args, 1));
  if (op == 5) {
    flipX = flipX != zxv_truth(zxv_method0(self, "isFlipX"));
    flipY = flipY != zxv_truth(zxv_method0(self, "isFlipY"));
  }
  if (op != 6) {
    region_method(zxv_list(self, zxv_number(REGION_FLIP), zxv_number(0)),
                  zxv_list(zxv_boolean(flipX), zxv_boolean(flipY)));
  }
  for (int axis = 0; axis < 2; axis++) {
    if (op != 6 && !(axis ? flipY : flipX)) {
      continue;
    }
    int shift = op == 6 ? (flipX ? 3 : 1) : 2;
    float uv[4];
    for (int i = 0; i < 4; i++) {
      uv[i] = u_at_number(v, i * 5 + 3 + axis);
    }
    for (int i = 0; i < 4; i++) {
      sprite_put(v, i * 5 + 3 + axis, uv[(i + shift) % 4]);
    }
  }
  return zxv_undefined();
}

static const char *sprite_fields[] = {"x",       "y",       "width",    "height",
                                      "originX", "originY", "rotation", "scaleX",
                                      "scaleY",  "_color",  "_packed"};

static zx_value sprite_query(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op < 11) {
    return u_get(self, sprite_fields[op]);
  }
  if (op == 11) {
    return sprite_vertices(self);
  }
  if (op == 12) {
    return sprite_bounds(self, sprite_vertices(self));
  }
  zx_value source = u_at(args, 0);
  if (u_is_null(source)) {
    zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                         zxv_string("sprite cannot be null.")));
  }
  zx_value v = u_get(self, "_vertices"), original = u_get(source, "_vertices");
  for (int i = 0; i < 20; i++) {
    zxv_set(v, zxv_number(i), u_at(original, i));
  }
  static const char *const region[] = {
      "texture", "u", "v", "u2", "v2", "regionWidth", "regionHeight", "_dirty"};
  for (int i = 0; i < u_count(region); i++) {
    u_set(self, region[i], u_get(source, region[i]));
  }
  for (int i = 0; i < 9; i++) {
    u_set(self, sprite_fields[i], u_get(source, sprite_fields[i]));
  }
  /* 1.14.2 copies the vertex colors and Color but leaves the destination's
   * cached packedColor unchanged. */
  zxv_method1(u_get(self, "_color"), "set", u_get(source, "_color"));
  return zxv_undefined();
}

static void sprite_submit(zx_value batch, zx_value texture, zx_value v) {
  zxv_call_receiver(u_get(batch, "draw"), batch,
                    zxv_list(texture, v, zxv_number(0), zxv_number(zxv_length(v))));
}

static zx_value sprite_draw(zx_value self, zx_value args) {
  int modulate = zxv_length(args) == 2;
  float a = u_num(u_get(self, "_color"), "a");
  if (modulate) {
    zxv_method1(self, "setAlpha", zxv_number((float)(a * (float)u_at_number(args, 1))));
  }
  sprite_submit(u_at(args, 0), u_get(self, "texture"), sprite_vertices(self));
  if (modulate) {
    zxv_method1(self, "setAlpha", zxv_number(a));
  }
  return zxv_undefined();
}

static zx_value sprite_new(zx_value binding, zx_value args) {
  zx_value self = region_new(binding, zxv_array()), v = zxv_array();
  gdx_extend(v, 20, zxv_number(0));
  u_set(self, "_vertices", v);
  u_set(self, "_bounds", zxv_null());
  u_set(self, "_dirty", zxv_boolean(1));
  for (int i = 0; i < 9; i++) {
    u_number(self, sprite_fields[i], i >= 7 ? 1 : 0);
  }
  zx_value white = zxv_list(zxv_number(1), zxv_number(1), zxv_number(1), zxv_number(1));
  u_set(self, "_color", zxv_call(zxv_import("./color.c", "Color"), white));

  zx_value methods;
  if (gdx_class(self, "sprite", 0, &methods)) {
    static const char *const getters[] = {"getX",
                                          "getY",
                                          "getWidth",
                                          "getHeight",
                                          "getOriginX",
                                          "getOriginY",
                                          "getRotation",
                                          "getScaleX",
                                          "getScaleY",
                                          "getColor",
                                          "getPackedColor",
                                          "getVertices",
                                          "getBoundingRectangle",
                                          "set"};
    static const char *const edits[] = {"setBounds",   "setSize",
                                        "setPosition", "setOriginBasedPosition",
                                        "setCenter",   "setCenterX",
                                        "setCenterY",  "setX",
                                        "setY",        "translate",
                                        "translateX",  "translateY",
                                        "setOrigin",   "setOriginCenter",
                                        "setRotation", "rotate",
                                        "setScale",    "scale"};
    static const char *const uv[] = {"setU", "setV",    "setU2",   "setV2",
                                     "flip", "setFlip", "rotate90"};
    for (int i = 0; i < u_count(getters); i++) {
      gdx_share(methods, getters[i], sprite_query, i, 0);
    }
    for (int i = 0; i < u_count(edits); i++) {
      gdx_share(methods, edits[i], sprite_edit, i, 0);
    }
    for (int i = 0; i < u_count(uv); i++) {
      gdx_share(methods, uv[i], sprite_uv, i, 0);
    }
    gdx_share(methods, "setColor", sprite_tint, 0, 0);
    gdx_share_self(methods, "draw", sprite_draw);
    gdx_share(methods, "setAlpha", sprite_tint, 1, 0);
    gdx_share(methods, "setPackedColor", sprite_tint, 2, 0);
    gdx_identify(methods, SPRITE_CLASS);
  }

  gdx_invoke(self, "setColor", white);
  zx_value source = u_at(args, 0);
  if (!u_is_undefined(source)) {
    if (u_is_null(source) ||
        (zxv_length(args) == 1 && u_is_function(u_get(source, "getVertices")))) {
      zxv_method1(self, "set", source);
    } else {
      region_set(self, args);
      zxv_method2(self, "setSize", u_get(self, "regionWidth"),
                  u_get(self, "regionHeight"));
      zxv_method0(self, "setOriginCenter");
    }
  }
  return self;
}
#endif
