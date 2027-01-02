#ifndef GDX_TILE_REGION_H
#define GDX_TILE_REGION_H

#include "region_geometry.h"

/* TextureRegion stores both normalized UVs and the last calculated pixel
 * extents. Merely replacing the texture does not recalculate the extents. */
enum {
  REGION_U,
  REGION_V,
  REGION_U2,
  REGION_V2,
  REGION_TEXTURE,
  REGION_WIDTH,
  REGION_HEIGHT,
  REGION_FLIP_X,
  REGION_FLIP_Y,
  REGION_FLIP
};

static zx_value region_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  static const char *const keys[] = {"u",       "v",           "u2",          "v2",
                                     "texture", "regionWidth", "regionHeight"};
  if (op == REGION_FLIP) {
    for (int i = 0; i < 2; i++) {
      if (zxv_truth(u_at(args, i))) {
        zx_value saved = u_get(self, keys[i]);
        u_set(self, keys[i], u_get(self, keys[i + 2]));
        u_set(self, keys[i + 2], saved);
      }
    }
    return zxv_undefined();
  }
  if (op == REGION_FLIP_X || op == REGION_FLIP_Y) {
    int axis = op - REGION_FLIP_X;
    return zxv_boolean(u_num(self, keys[axis]) > u_num(self, keys[axis + 2]));
  }
  if (!u_int(binding, 2)) {
    return u_get(self, keys[op]);
  }
  if (op == REGION_TEXTURE) {
    u_set(self, "texture", u_at(args, 0));
    return zxv_undefined();
  }
  u_set(self, keys[op], gdx_field_number(u_at(args, 0), 0));
  zx_value texture = u_get(self, "texture");
  if (u_is_null(texture)) {
    contract_error("NullPointerException");
    return zxv_undefined();
  }
  int axis = op % 2;
  float size = zxv_as_number(
      zxv_call0(axis ? u_get(texture, "getHeight") : u_get(texture, "getWidth")));
  float delta = (float)u_num(self, keys[axis + 2]) - (float)u_num(self, keys[axis]);
  float span = fabsf(delta) * size;
  u_number(self, keys[REGION_WIDTH + axis], region_round(span));
  return zxv_undefined();
}

static zx_value region_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object();
  u_set(self, "texture", zxv_null());
  u_number(self, "u", 0);
  u_number(self, "v", 0);
  u_number(self, "u2", 0);
  u_number(self, "v2", 0);
  u_number(self, "regionWidth", 0);
  u_number(self, "regionHeight", 0);

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {"getU",       "setU",      "getV",  "setV",
                                          "getU2",      "setU2",     "getV2", "setV2",
                                          "getTexture", "setTexture"};
    for (int i = 0; i < 10; i++) {
      gdx_share(shared, methods[i], region_method, i / 2, i % 2);
    }
    gdx_share(shared, "getRegionWidth", region_method, REGION_WIDTH, 0);
    gdx_share(shared, "getRegionHeight", region_method, REGION_HEIGHT, 0);
    gdx_share(shared, "isFlipX", region_method, REGION_FLIP_X, 0);
    gdx_share(shared, "isFlipY", region_method, REGION_FLIP_Y, 0);
    gdx_share(shared, "flip", region_method, REGION_FLIP, 0);
    gdx_identify(shared, REGION_CLASS);
  }
  zxv_set_prototype(self, shared);

  region_geometry(self, args);
  return self;
}

enum { TILE_ID, TILE_OFFSET_X, TILE_OFFSET_Y, TILE_BLEND, TILE_REGION };

static zx_value tile_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  static const char *const fields[] = {"id", "offsetX", "offsetY", "blend", "region"};
  if (!u_int(binding, 2)) {
    return u_get(self, fields[op]);
  }
  zx_value value = u_at(args, 0);
  if (op <= TILE_OFFSET_Y) {
    value = gdx_field_number(value, op == TILE_ID ? 1 : 0);
  }
  u_set(self, fields[op], value);
  return zxv_undefined();
}

static zx_value tile_metadata(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int objects = u_int(binding, 1);
  const char *key = objects ? "objects" : "properties";
  zx_value value = u_get(self, key);
  if (u_is_null(value) && !u_int(binding, 2)) {
    value = objects ? map_list_new(zxv_boolean(0), args) : properties_new(self, args);
    u_set(self, key, value);
  }
  return value;
}

static zx_value tile_new(zx_value alpha, zx_value args) {
  zx_value self = zxv_object(), source = u_at(args, 0);
  int copy = !u_is_null(source) && u_is_function(u_get(source, "getTextureRegion"));
  u_set(self, "id", copy ? zxv_method0(source, "getId") : zxv_number(0));
  u_set(self, "region", copy ? zxv_method0(source, "getTextureRegion") : source);
  u_set(self, "blend", alpha);
  u_set(self, "properties", zxv_null());
  u_set(self, "objects", zxv_null());
  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {
        "getId",           "setId",        "getOffsetX",
        "setOffsetX",      "getOffsetY",   "setOffsetY",
        "getBlendMode",    "setBlendMode", "getTextureRegion",
        "setTextureRegion"};
    gdx_share(shared, "getProperties", tile_metadata, 0, 0);
    gdx_share(shared, "getObjects", tile_metadata, 1, 0);
    gdx_share(shared, "__peekProperties", tile_metadata, 0, 1);
    gdx_share(shared, "__peekObjects", tile_metadata, 1, 1);
    for (int i = 0; i < 10; i++) {
      gdx_share(shared, methods[i], tile_method, i / 2, i % 2);
    }
    gdx_identify(shared, TILE_NAME);
    gdx_identify(shared, STATIC_TILE_NAME);
  }
  zxv_set_prototype(self, shared);

  if (copy) {
    zx_value properties = zxv_method0(source, "__peekProperties");
    if (!u_is_null(properties)) {
      zx_value target = zxv_method0(self, "getProperties");
      zxv_method1(target, "putAll", properties);
    }
    u_set(self, "objects", zxv_method0(source, "__peekObjects"));
  }
  u_number(self, "offsetX", 0);
  u_number(self, "offsetY", 0);

  return self;
}
#endif
