#ifndef GDX_TILE_REGION_H
#define GDX_TILE_REGION_H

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
  const char *keys[] = {"u", "v", "u2", "v2", "texture", "regionWidth", "regionHeight"};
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
  double pixels = isnan(span)            ? 0
                  : span >= 2147483647.0 ? 2147483647.0
                                         : floor((double)span + 0.5);
  u_number(self, keys[REGION_WIDTH + axis], pixels);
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
  const char *methods[] = {"getU",  "setU",  "getV",  "setV",       "getU2",
                           "setU2", "getV2", "setV2", "getTexture", "setTexture"};
  for (int i = 0; i < 10; i++) {
    u_set(self, methods[i], u_bind(region_method, self, i / 2, i % 2));
  }
  u_set(self, "getRegionWidth", u_bind(region_method, self, REGION_WIDTH, 0));
  u_set(self, "getRegionHeight", u_bind(region_method, self, REGION_HEIGHT, 0));
  u_set(self, "isFlipX", u_bind(region_method, self, REGION_FLIP_X, 0));
  u_set(self, "isFlipY", u_bind(region_method, self, REGION_FLIP_Y, 0));
  u_set(self, "flip", u_bind(region_method, self, REGION_FLIP, 0));
  return self;
}

enum { TILE_ID, TILE_OFFSET_X, TILE_OFFSET_Y, TILE_BLEND, TILE_REGION };

static zx_value tile_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  const char *fields[] = {"id", "offsetX", "offsetY", "blend", "region"};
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
  u_set(self, "id", copy ? zxv_call0(u_get(source, "getId")) : zxv_number(0));
  u_set(self, "region", copy ? zxv_call0(u_get(source, "getTextureRegion")) : source);
  u_set(self, "blend", alpha);
  u_set(self, "properties", zxv_null());
  u_set(self, "objects", zxv_null());
  u_set(self, "getProperties", u_bind(tile_metadata, self, 0, 0));
  u_set(self, "getObjects", u_bind(tile_metadata, self, 1, 0));
  u_set(self, "__peekProperties", u_bind(tile_metadata, self, 0, 1));
  u_set(self, "__peekObjects", u_bind(tile_metadata, self, 1, 1));
  if (copy) {
    zx_value properties = zxv_call0(u_get(source, "__peekProperties"));
    if (!u_is_null(properties)) {
      zx_value target = zxv_call0(u_get(self, "getProperties"));
      zxv_call1(u_get(target, "putAll"), properties);
    }
    u_set(self, "objects", zxv_call0(u_get(source, "__peekObjects")));
  }
  u_number(self, "offsetX", 0);
  u_number(self, "offsetY", 0);
  const char *methods[] = {"getId",           "setId",        "getOffsetX",
                           "setOffsetX",      "getOffsetY",   "setOffsetY",
                           "getBlendMode",    "setBlendMode", "getTextureRegion",
                           "setTextureRegion"};
  for (int i = 0; i < 10; i++) {
    u_set(self, methods[i], u_bind(tile_method, self, i / 2, i % 2));
  }
  return self;
}
#endif
