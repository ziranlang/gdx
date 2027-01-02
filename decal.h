#ifndef GDX_DECAL_H
#define GDX_DECAL_H

/* libGDX 1.14.2 Decal and DecalMaterial (Apache-2.0). Texture identity,
 * rather than the selected region, determines whether decals can batch. */
#define DECAL_CLASS "com.badlogic.gdx.graphics.g3d.decals.Decal"
#define DECAL_MATERIAL_CLASS "com.badlogic.gdx.graphics.g3d.decals.DecalMaterial"

static zx_value decal_require(zx_value value) {
  if (u_is_null(value)) {
    contract_error("NullPointerException");
  }
  return value;
}

static zx_value decal_texture(zx_value mat) {
  return zxv_method0(decal_require(u_get(mat, "textureRegion")), "getTexture");
}

enum { DM_OPAQUE, DM_SRC, DM_DST, DM_EQUALS, DM_HASH, DM_SET };

static zx_value decal_material_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int src = u_num(self, "srcBlendFactor"), dst = u_num(self, "dstBlendFactor");
  switch (u_int(binding, 1)) {
  case DM_OPAQUE:
    return zxv_boolean(src == -1);
  case DM_SRC:
    return zxv_number(src);
  case DM_DST:
    return zxv_number(dst);
  case DM_EQUALS: {
    zx_value other = u_at(args, 0);
    if (u_is_null(other)) {
      return zxv_boolean(0);
    }
    if (!zxv_truth(zxv_get(other, gdx_marker(zxv_string(DECAL_MATERIAL_CLASS))))) {
      contract_error("ClassCastException");
    }
    return zxv_boolean(dst == u_num(other, "dstBlendFactor") &&
                       src == u_num(other, "srcBlendFactor") &&
                       zxv_equal(decal_texture(self), decal_texture(other)));
  }
  case DM_HASH: {
    zx_value texture = decal_texture(self);
    uint32_t hash =
        u_is_null(texture)
            ? 0
            : (uint32_t)gdx_i32(zxv_as_number(zxv_method0(texture, "hashCode")));
    return zxv_number(gdx_i32((hash * 31u + (uint32_t)src) * 31u + (uint32_t)dst));
  }
  default:
    zxv_method1(decal_require(decal_texture(self)), "bind", zxv_number(0));
    if (src != -1) {
      zx_value gl = u_get(zxv_import("./services.c", "services"), "gl");
      zxv_method2(decal_require(gl), "glBlendFunc", zxv_number(src), zxv_number(dst));
    }
    return zxv_undefined();
  }
}

static zx_value decal_material_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("textureRegion", zxv_null(), "srcBlendFactor",
                             zxv_number(0), "dstBlendFactor", zxv_number(0));

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {"isOpaque",          "getSrcBlendFactor",
                                          "getDstBlendFactor", "equals",
                                          "hashCode",          "set"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], decal_material_method, i, 0);
    }
    gdx_identify(shared, DECAL_MATERIAL_CLASS);
  }
  zxv_set_prototype(self, shared);

  return self;
}

/* Keep the same 4 x (x,y,z,ABGR,u,v) buffer. Direct edits survive until
 * a geometry setter invalidates the positions, independently of tint/UVs. */
static zx_value decal_vertices(zx_value self) {
  zx_value v = u_get(self, "_vertices");
  if (!zxv_truth(u_get(self, "_dirty"))) {
    return v;
  }
  zx_value offset = u_get(self, "transformationOffset"),
           rotation = u_get(self, "_rotation");
  float ox = u_is_null(offset) ? 0 : u_num(offset, "x"),
        oy = u_is_null(offset) ? 0 : u_num(offset, "y");
  float sx = u_num(self, "scaleX"), sy = u_num(self, "scaleY"),
        width = u_num(self, "width"), height = u_num(self, "height");
  ZxMathVec3 p = v3_coords(u_get(self, "_position"));
  ZxQuatf q = {u_num(rotation, "x"), u_num(rotation, "y"), u_num(rotation, "z"),
               u_num(rotation, "w")};
  for (int i = 0; i < 4; i++) {
    float x = (i % 2 ? -width / 2 + width : -width / 2) - ox;
    float y = (i < 2 ? height / 2 : height / 2 - height) - oy;
    ZxQuatf point = {x * sx, y * sy, 0, 0};
    ZxQuatf result =
        zx_quatf_product(zx_quatf_product(q, point), zx_quatf_conjugate(q));
    sprite_put(v, i * 6, result.x + ((float)p.x + ox));
    sprite_put(v, i * 6 + 1, result.y + ((float)p.y + oy));
    sprite_put(v, i * 6 + 2, result.z + (float)p.z);
  }
  u_set(self, "_dirty", zxv_boolean(0));
  return v;
}

static void decal_region(zx_value self, zx_value region) {
  zx_value mat = decal_require(u_get(self, "_material")), v = u_get(self, "_vertices");
  u_set(mat, "textureRegion", region);
  decal_require(region);
  for (int i = 0; i < 4; i++) {
    zxv_set(v, zxv_number(i * 6 + 4),
            i % 2 ? zxv_method0(region, "getU2") : zxv_method0(region, "getU"));
    zxv_set(v, zxv_number(i * 6 + 5),
            i < 2 ? zxv_method0(region, "getV") : zxv_method0(region, "getV2"));
  }
}

static void decal_tint(zx_value self, zx_value args, int packed) {
  zx_value v = u_get(self, "_vertices"), color = u_get(self, "_color"),
           first = u_at(args, 0), value;
  zx_value type = zxv_import("./color.c", "Color");
  if (packed) {
    value = zxv_number((float)u_at_number(args, 0));
    uint32_t bits = gdx_float_bits(zxv_as_number(value));
    bits |= (uint32_t)((bits >> 24) * (255.0f / 254.0f)) << 24;
    zxv_method2(type, "abgr8888ToColor", color, zxv_number(gdx_i32(bits)));
  } else {
    gdx_invoke(color, "set", args);
    value = zxv_length(args) == 1 ? zxv_method0(first, "toFloatBits")
                                  : gdx_invoke(type, "toFloatBits", args);
  }
  for (int i = 3; i < 24; i += 6) {
    zxv_set(v, zxv_number(i), value);
  }
}

static void decal_orient(zx_value self, zx_value args, int look) {
  zx_value rotation = u_get(self, "_rotation");
  if (zxv_length(args) != 2) {
    gdx_invoke(rotation, zxv_length(args) == 1 ? "set" : "setEulerAngles", args);
    return;
  }
  zx_value dir = u_at(args, 0), up = u_at(args, 1);
  if (look) {
    dir = zxv_method0(dir, "cpy");
    zxv_method1(dir, "sub", u_get(self, "_position"));
    zxv_method0(dir, "nor");
  }
  zx_value right = zxv_method0(up, "cpy"), vertical = zxv_method0(dir, "cpy");
  zxv_method0(zxv_method1(right, "crs", dir), "nor");
  zxv_method0(zxv_method1(vertical, "crs", right), "nor");
  static const char *const keys[] = {"x", "y", "z"};
  zx_value axes = zxv_array();
  for (int i = 0; i < 3; i++) {
    u_push(axes, u_get(right, keys[i]));
    u_push(axes, u_get(vertical, keys[i]));
    u_push(axes, u_get(dir, keys[i]));
  }
  gdx_invoke(rotation, "setFromAxes", axes);
}

enum {
  D_X,
  D_Y,
  D_Z,
  D_WIDTH,
  D_HEIGHT,
  D_SX,
  D_SY,
  D_COLOR,
  D_POSITION,
  D_ROTATION,
  D_MATERIAL,
  D_REGION,
  D_VERTICES,
  D_BLEND,
  D_PACKED,
  D_TRANSLATE,
  D_SCALE,
  D_SIZE,
  D_LOOK,
  D_TRANSLATE_X,
  D_TRANSLATE_Y,
  D_TRANSLATE_Z,
  D_ROTATION_X,
  D_ROTATION_Y,
  D_ROTATION_Z,
  D_ROTATE_X,
  D_ROTATE_Y,
  D_ROTATE_Z
};

static const char *decal_keys[] = {"x",         "y",         "z",        "width",
                                   "height",    "scaleX",    "scaleY",   "_color",
                                   "_position", "_rotation", "_material"};

static zx_value decal_get(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == D_VERTICES) {
    return decal_vertices(self);
  }
  if (op == D_REGION) {
    return u_get(decal_require(u_get(self, "_material")), "textureRegion");
  }
  return u_get(op <= D_Z ? u_get(self, "_position") : self, decal_keys[op]);
}

static zx_value decal_edit(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           position = u_get(self, "_position");
  int op = u_int(binding, 1);
  switch (op) {
  case D_REGION:
    decal_region(self, first);
    break;
  case D_MATERIAL:
    u_set(self, "_material", first);
    break;
  case D_BLEND: {
    zx_value mat = decal_require(u_get(self, "_material"));
    u_set(mat, "srcBlendFactor", first);
    u_set(mat, "dstBlendFactor", u_at(args, 1));
    break;
  }
  case D_COLOR:
  case D_PACKED:
    decal_tint(self, args, op == D_PACKED);
    break;
  default:
    if (op <= D_SY) {
      u_number(op <= D_Z ? position : self, decal_keys[op],
               (float)u_at_number(args, 0));
    } else if (op == D_POSITION || op == D_TRANSLATE) {
      gdx_invoke(position, op == D_POSITION ? "set" : "add", args);
    } else if (op == D_SCALE || op == D_SIZE) {
      u_number(self, op == D_SCALE ? "scaleX" : "width", (float)u_at_number(args, 0));
      u_number(self, op == D_SCALE ? "scaleY" : "height",
               (float)u_at_number(args, zxv_length(args) == 1 ? 0 : 1));
    } else if (op == D_ROTATION || op == D_LOOK) {
      decal_orient(self, args, op == D_LOOK);
    } else if (op <= D_TRANSLATE_Z) {
      const char *axis = decal_keys[op - D_TRANSLATE_X];
      u_number(position, axis,
               (float)u_num(position, axis) + (float)u_at_number(args, 0));
    } else {
      int axis = (op - D_ROTATION_X) % 3;
      zx_value q = u_get(self, "_rotation"),
               r = op >= D_ROTATE_X ? zxv_call0(zxv_import("./math.c", "Quaternion"))
                                    : q;
      gdx_invoke(r, "setFromAxis",
                 zxv_list(zxv_number(axis == 0), zxv_number(axis == 1),
                          zxv_number(axis == 2), first));
      if (op >= D_ROTATE_X) {
        zxv_method1(q, "mul", r);
      }
    }
    u_set(self, "_dirty", zxv_boolean(1));
  }
  return zxv_undefined();
}

static zx_value decal_new(zx_value context, zx_value args) {
  zx_value self = zxv_object(), v = zxv_array();
  gdx_extend(v, 24, zxv_number(0));
  u_set(self, "_vertices", v);
  u_set(self, "_dirty", zxv_boolean(1));
  zx_value material = u_at(args, 0);
  if (u_is_undefined(material)) {
    material = decal_material_new(context, args);
  }
  u_set(self, "_material", material);
  u_set(self, "_rotation", zxv_call0(zxv_import("./math.c", "Quaternion")));
  u_set(self, "_position", v3_new_value(zx_vec3(0, 0, 0)));
  u_set(self, "_color", zxv_call0(zxv_import("./color.c", "Color")));
  u_number(self, "value", 0);
  u_set(self, "transformationOffset", zxv_null());
  for (int i = D_WIDTH; i <= D_SY; i++) {
    u_number(self, decal_keys[i], i >= D_SX ? 1 : 0);
  }

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const gets[] = {"getX",        "getY",        "getZ",
                                       "getWidth",    "getHeight",   "getScaleX",
                                       "getScaleY",   "getColor",    "getPosition",
                                       "getRotation", "getMaterial", "getTextureRegion",
                                       "getVertices"};
    static const char *const sets[] = {
        "setX",         "setY",          "setZ",           "setWidth",
        "setHeight",    "setScaleX",     "setScaleY",      "setColor",
        "setPosition",  "setRotation",   "setMaterial",    "setTextureRegion",
        NULL,           "setBlending",   "setPackedColor", "translate",
        "setScale",     "setDimensions", "lookAt",         "translateX",
        "translateY",   "translateZ",    "setRotationX",   "setRotationY",
        "setRotationZ", "rotateX",       "rotateY",        "rotateZ"};
    for (int i = 0; i < u_count(gets); i++) {
      gdx_share(methods, gets[i], decal_get, i, 0);
    }
    for (int i = 0; i < u_count(sets); i++) {
      if (sets[i]) {
        gdx_share(methods, sets[i], decal_edit, i, 0);
      }
    }
    gdx_identify(methods, DECAL_CLASS);
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value decal_factory(zx_value context, zx_value args) {
  int count = zxv_length(args), sized = count >= 3;
  zx_value region = decal_require(u_at(args, sized ? 2 : 0));
  zx_value self =
      decal_new(context, count == 6 ? zxv_list(u_at(args, 5)) : zxv_array());
  int alpha = (count == 2 || count == 4) && zxv_truth(u_at(args, count - 1));
  decal_region(self, region);
  zxv_method2(self, "setBlending",
              count >= 5 ? u_at(args, 3) : zxv_number(alpha ? 770 : -1),
              count >= 5 ? u_at(args, 4) : zxv_number(alpha ? 771 : -1));
  zxv_method2(self, "setDimensions",
              sized ? u_at(args, 0) : zxv_method0(region, "getRegionWidth"),
              sized ? u_at(args, 1) : zxv_method0(region, "getRegionHeight"));
  decal_tint(self, zxv_list(zxv_number(1), zxv_number(1), zxv_number(1), zxv_number(1)),
             0);
  return self;
}
#endif
