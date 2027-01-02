#ifndef GDX_POLYGON_SPRITE_H
#define GDX_POLYGON_SPRITE_H
#define POLYGON_REGION_NAME "com.badlogic.gdx.graphics.g2d.PolygonRegion"
#define POLYGON_SPRITE_NAME "com.badlogic.gdx.graphics.g2d.PolygonSprite"

/* PolygonRegion retains both source arrays. Only the interpolated UVs are
 * snapshotted, with the texture Y axis reversed relative to local points. */
static zx_value polygon_region_new(zx_value context, zx_value args) {
  zx_value r = u_at(args, 0), points = u_at(args, 1), triangles = u_at(args, 2),
           uv = zxv_array();
  if (u_is_null(r) || u_is_null(points)) {
    contract_error("NullPointerException");
  }
  if ((int)zxv_length(points) % 2) {
    contract_error("ArrayIndexOutOfBoundsException");
  }
  float u = u_num(r, "u"), v = u_num(r, "v"), du = (float)u_num(r, "u2") - u,
        dv = (float)u_num(r, "v2") - v;
  float w = u_num(r, "regionWidth"), h = u_num(r, "regionHeight");
  for (int i = 0; i < zxv_length(points); i += 2) {
    float x = u_at_number(points, i), y = u_at_number(points, i + 1);
    u_push(uv, zxv_number((float)(u + du * (x / w))));
    u_push(uv, zxv_number((float)(v + dv * (1 - y / h))));
  }
  zx_value self = zxv_record("getRegion", zxv_bind(contract_constant, r), "getVertices",
                             zxv_bind(contract_constant, points), "getTriangles",
                             zxv_bind(contract_constant, triangles), "getTextureCoords",
                             zxv_bind(contract_constant, uv));
  return gdx_identify(self, POLYGON_REGION_NAME);
}

static void polygon_assign_region(zx_value self, zx_value region) {
  if (u_is_null(region)) {
    contract_error("NullPointerException");
  }
  u_set(self, "_region", region);
  zx_value v = u_get(self, "_vertices"), uv = zxv_method0(region, "getTextureCoords");
  int count = zxv_length(uv) / 2;
  if (u_is_null(v) || zxv_length(v) != count * 5) {
    v = zxv_array();
    gdx_extend(v, count * 5, zxv_number(0));
    u_set(self, "_vertices", v);
  }
  zx_value packed = zxv_method0(u_get(self, "_color"), "toFloatBits");
  for (int i = 0; i < count; i++) {
    zxv_set(v, zxv_number(5 * i + 2), packed);
    zxv_set(v, zxv_number(5 * i + 3), u_at(uv, i * 2));
    zxv_set(v, zxv_number(5 * i + 4), u_at(uv, i * 2 + 1));
  }
  u_set(self, "_dirty", zxv_boolean(1));
}

static void polygon_assign_sprite(zx_value self, zx_value src) {
  if (u_is_null(src)) {
    zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                         zxv_string("sprite cannot be null.")));
  }
  /* As in 1.14.2 the destination color is packed before copying the tint. */
  polygon_assign_region(self, u_get(src, "_region"));
  for (int i = 0; i < 9; i++) {
    u_set(self, sprite_fields[i], u_get(src, sprite_fields[i]));
  }
  zxv_method1(u_get(self, "_color"), "set", u_get(src, "_color"));
}

static zx_value polygon_sprite_vertices(zx_value self) {
  zx_value v = u_get(self, "_vertices");
  if (!zxv_truth(u_get(self, "_dirty"))) {
    return v;
  }
  zx_value shape = u_get(self, "_region"), region = zxv_method0(shape, "getRegion"),
           points = zxv_method0(shape, "getVertices");
  float ox = u_num(self, "originX"), oy = u_num(self, "originY"),
        sx = u_num(self, "scaleX"), sy = u_num(self, "scaleY");
  float x = (float)u_num(self, "x") + ox, y = (float)u_num(self, "y") + oy;
  float rx = (float)u_num(self, "width") / (float)u_num(region, "regionWidth"),
        ry = (float)u_num(self, "height") / (float)u_num(region, "regionHeight");
  float angle = u_num(self, "rotation"), cs = gdx_sin(angle, 1, 1),
        sn = gdx_sin(angle, 1, 0);
  for (int i = 0, j = 0; i < zxv_length(points); i += 2, j += 5) {
    float fx = ((float)u_at_number(points, i) * rx - ox) * sx;
    float fy = ((float)u_at_number(points, i + 1) * ry - oy) * sy;
    sprite_put(v, j, cs * fx - sn * fy + x);
    sprite_put(v, j + 1, sn * fx + cs * fy + y);
  }
  u_set(self, "_dirty", zxv_boolean(0));
  return v;
}

static zx_value polygon_sprite_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case 0:
    return u_get(self, "_region");
  case 1:
    polygon_assign_region(self, first);
    break;
  case 2:
    polygon_assign_sprite(self, first);
    break;
  case 3:
    return polygon_sprite_vertices(self);
  case 4:
    return sprite_bounds(self, polygon_sprite_vertices(self));
  default: {
    zx_value v = u_get(self, "_vertices");
    if (!zxv_length(v)) {
      contract_error("ArrayIndexOutOfBoundsException");
    }
    zx_value color = u_get(self, "_color");
    sprite_unpack(color, u_at_number(v, 2));
    return color;
  }
  }
  return zxv_undefined();
}

static zx_value polygon_sprite_edit(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), v = u_get(self, "_vertices");
  int op = u_int(binding, 1);
  if (op == SPR_BOUNDS || op == SPR_SIZE) {
    int start = op == SPR_SIZE ? 2 : 0;
    for (int i = start; i < 4; i++) {
      u_number(self, sprite_fields[i], (float)u_at_number(args, i - start));
    }
    u_set(self, "_dirty", zxv_boolean(1));
  } else if (op >= SPR_ORIGIN) {
    if (op == SPR_ROTATE) {
      u_set(self, "_dirty", zxv_boolean(1));
    }
    return sprite_edit(binding, args);
  } else {
    for (int axis = 0; axis < 2; axis++) {
      if ((axis && (op == SPR_X || op == SPR_MOVE_X)) ||
          (!axis && (op == SPR_Y || op == SPR_MOVE_Y))) {
        continue;
      }
      float pos = u_num(self, sprite_fields[axis]);
      float delta = u_at_number(args, op == SPR_POSITION || op == SPR_MOVE ? axis : 0);
      if (op < SPR_MOVE) {
        delta -= pos;
      }
      u_number(self, sprite_fields[axis], pos + delta);
      if (!zxv_truth(u_get(self, "_dirty"))) {
        for (int i = axis; i < zxv_length(v); i += 5) {
          sprite_put(v, i, (float)u_at_number(v, i) + delta);
        }
      }
    }
  }
  return zxv_undefined();
}

static zx_value polygon_sprite_draw(zx_value self, zx_value args) {
  zx_value batch = u_at(args, 0), shape = u_get(self, "_region"),
           order = zxv_method0(shape, "getTriangles"),
           vertices = polygon_sprite_vertices(self), color = u_get(self, "_color");
  int fade = gdx_count(args) > 1;
  float alpha = u_num(color, "a");
  if (fade) {
    u_number(color, "a", (float)(alpha * (float)u_at_number(args, 1)));
    zxv_method1(self, "setColor", color);
    vertices = polygon_sprite_vertices(self);
  }
  gdx_invoke(batch, "draw",
             zxv_list(u_get(zxv_method0(shape, "getRegion"), "texture"), vertices,
                      zxv_number(0), zxv_number(zxv_length(vertices)), order,
                      zxv_number(0), zxv_number(zxv_length(order))));
  if (fade) {
    u_number(color, "a", alpha);
    zxv_method1(self, "setColor", color);
  }
  return zxv_undefined();
}

static zx_value polygon_sprite_new(zx_value context, zx_value args) {
  zx_value source = u_at(args, 0), self = zxv_object();
  u_set(self, "_bounds", zxv_null());
  u_set(self, "_vertices", zxv_null());
  zx_value white = zxv_list(zxv_number(1), zxv_number(1), zxv_number(1), zxv_number(1));
  u_set(self, "_color", zxv_call(zxv_import("./color.c", "Color"), white));
  for (int i = 0; i < 9; i++) {
    u_number(self, sprite_fields[i], i >= 7 ? 1 : 0);
  }

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {
        "getRegion",     "setRegion", "set", "getVertices", "getBoundingRectangle",
        "getPackedColor"};
    static const char *const gets[] = {
        "getX",       "getY",        "getWidth",  "getHeight", "getOriginX",
        "getOriginY", "getRotation", "getScaleX", "getScaleY", "getColor"};
    static const char *const edits[] = {
        "setBounds", "setSize", "setPosition", NULL,        NULL,         NULL,
        NULL,        "setX",    "setY",        "translate", "translateX", "translateY",
        "setOrigin", NULL,      "setRotation", "rotate",    "setScale",   "scale"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], polygon_sprite_method, i, 0);
    }
    for (int i = 0; i < u_count(gets); i++) {
      gdx_share(shared, gets[i], sprite_query, i, 0);
    }
    for (int i = 0; i < u_count(edits); i++) {
      if (edits[i]) {
        gdx_share(shared, edits[i], polygon_sprite_edit, i, 0);
      }
    }
    gdx_share(shared, "setColor", sprite_tint, 0, 0);
    gdx_share_self(shared, "draw", polygon_sprite_draw);
    gdx_identify(shared, POLYGON_SPRITE_NAME);
  }
  zxv_set_prototype(self, shared);

  if (!u_is_null(source) && u_is_function(u_get(source, "getTextureCoords"))) {
    polygon_assign_region(self, source);
    zx_value r = zxv_method0(source, "getRegion");
    float w = u_num(r, "regionWidth"), h = u_num(r, "regionHeight");
    u_number(self, "width", w);
    u_number(self, "height", h);
    u_number(self, "originX", w / 2);
    u_number(self, "originY", h / 2);
  } else {
    polygon_assign_sprite(self, source);
  }
  return self;
}
#endif
