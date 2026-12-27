#ifndef GDX_TILED_IMAGES_H
#define GDX_TILED_IMAGES_H

static zx_value tiled_image_new(zx_value binding, zx_value args) {
  zx_value region = u_at(args, 0);
  zx_value texture = u_is_null(region) ? zxv_null() : zxv_method0(region, "getTexture");
  if (u_is_null(texture)) {
    contract_error("NullPointerException");
    return zxv_undefined();
  }
  zx_value data = zxv_method0(texture, "getTextureData");
  if (u_is_null(data)) {
    contract_error("NullPointerException");
    return zxv_undefined();
  }
  /* The layer snapshots transparency once. Changing the region later does
   * not change the blend decision, even if the new texture has no alpha. */
  zx_value format = zxv_method0(data, "getFormat");
  zx_value name = u_is_null(format) ? zxv_null() : zxv_method0(format, "name");
  int alpha = zxv_equal(name, zxv_string("Alpha")) ||
              zxv_equal(name, zxv_string("LuminanceAlpha")) ||
              zxv_equal(name, zxv_string("RGBA4444")) ||
              zxv_equal(name, zxv_string("RGBA8888"));
  zx_value self = map_layer_new(binding, args);
  object_accessors(self, "getTextureRegion", "setTextureRegion", OBJ_REF, region);
  object_accessors(self, "getX", "setX", OBJ_FLOAT, gdx_field_number(u_at(args, 1), 0));
  object_accessors(self, "getY", "setY", OBJ_FLOAT, gdx_field_number(u_at(args, 2), 0));
  object_accessors(self, "isRepeatX", "setRepeatX", OBJ_REF, u_at(args, 3));
  object_accessors(self, "isRepeatY", "setRepeatY", OBJ_REF, u_at(args, 4));
  u_set(self, "supportsTransparency", zxv_bind(contract_constant, zxv_boolean(alpha)));
  return map_type(self, IMAGE_LAYER_NAME);
}

static zx_value tiled_object_new(zx_value binding, zx_value args) {
  zx_value tile = u_at(args, 0), x = u_at(args, 1), y = u_at(args, 2);
  zx_value source =
      u_is_null(tile) ? zxv_null() : zxv_method0(tile, "getTextureRegion");
  if (u_is_null(source)) {
    contract_error("NullPointerException");
    return zxv_undefined();
  }
  /* Copy before flipping. Later setters affect only the tile and flags. */
  zx_value region = region_new(binding, zxv_list(source));
  zxv_call2(u_get(region, "flip"), x, y);
  zx_value self = map_shape_new(zxv_number(OBJ_TEXTURE), zxv_list(region));
  object_accessors(self, "getTile", "setTile", OBJ_REF, tile);
  object_accessors(self, "isFlipHorizontally", "setFlipHorizontally", OBJ_REF, x);
  object_accessors(self, "isFlipVertically", "setFlipVertically", OBJ_REF, y);
  return map_type(self, TILE_OBJECT_NAME);
}
#endif
