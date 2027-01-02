#ifndef GDX_MAP_LAYERS_H
#define GDX_MAP_LAYERS_H

enum { CELL_TILE, CELL_HORIZONTAL, CELL_VERTICAL, CELL_ROTATION };

static zx_value cell_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int field = u_int(binding, 1);
  static const char *const keys[] = {"tile", "horizontal", "vertical", "rotation"};
  if (!u_int(binding, 2)) {
    return u_get(self, keys[field]);
  }
  zx_value value = u_at(args, 0);
  if (field == CELL_ROTATION) {
    value = gdx_field_number(value, 1);
  }
  u_set(self, keys[field], value);
  return self;
}

static zx_value cell_new(zx_value binding, zx_value args) {
  zx_value self = zxv_record("tile", zxv_null(), "horizontal", zxv_boolean(0),
                             "vertical", zxv_boolean(0), "rotation", zxv_number(0));

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {"getTile",
                                          "setTile",
                                          "getFlipHorizontally",
                                          "setFlipHorizontally",
                                          "getFlipVertically",
                                          "setFlipVertically",
                                          "getRotation",
                                          "setRotation"};
    for (int i = 0; i < 8; i++) {
      gdx_share(shared, methods[i], cell_method, i / 2, i % 2);
    }
    gdx_identify(shared, CELL_NAME);
  }
  zxv_set_prototype(self, shared);

  return self;
}

/* A child refresh forces a new calculation all the way up the parent chain.
 * An ancestor edit alone leaves an already cached child untouched. */
static zx_value map_render_offsets(zx_value self, zx_value args) {
  zx_value parent = u_get(self, "parent");
  float x = u_num(self, "offsetX"), y = u_num(self, "offsetY");
  if (!u_is_null(parent)) {
    /* Use the parent's bound methods. A frontend may marshal a snapshot of
     * public fields, but the methods retain the original layer state. */
    zxv_method0(parent, "__calculateRenderOffsets");
    x += (float)zxv_as_number(zxv_method0(parent, "getRenderOffsetX"));
    y += (float)zxv_as_number(zxv_method0(parent, "getRenderOffsetY"));
  }
  u_number(self, "renderX", x);
  u_number(self, "renderY", y);
  u_set(self, "dirty", zxv_boolean(0));
  return zxv_undefined();
}

enum {
  MAP_NAME,
  MAP_VISIBLE,
  MAP_PARENT,
  MAP_OPACITY,
  MAP_TINT,
  MAP_OFFSET_X,
  MAP_OFFSET_Y,
  MAP_PARALLAX_X,
  MAP_PARALLAX_Y,
  MAP_COMBINED,
  MAP_RENDER_X,
  MAP_RENDER_Y,
  MAP_INVALIDATE
};

static zx_value map_layer_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), value = u_at(args, 0);
  int op = u_int(binding, 1);
  static const char *const keys[] = {"name",    "visible",   "parent",
                                     "opacity", "tint",      "offsetX",
                                     "offsetY", "parallaxX", "parallaxY"};
  if (op == MAP_INVALIDATE) {
    u_set(self, "dirty", zxv_boolean(1));
    zx_value layers = u_get(self, "children");
    if (!u_is_undefined(layers)) {
      int count = zxv_as_number(zxv_method0(layers, "getCount"));
      for (int i = 0; i < count; i++) {
        zx_value child = zxv_method1(layers, "get", zxv_number(i));
        zxv_method0(child, "invalidateRenderOffset");
      }
    }
    return zxv_undefined();
  }
  if (op == MAP_RENDER_X || op == MAP_RENDER_Y) {
    if (zxv_truth(u_get(self, "dirty"))) {
      map_render_offsets(self, args);
    }
    return op == MAP_RENDER_X ? u_get(self, "renderX") : u_get(self, "renderY");
  }
  zx_value parent = u_get(self, "parent");
  if (op == MAP_COMBINED) {
    zx_value color = u_get(self, "combined");
    zxv_method1(color, "set", u_get(self, "tint"));
    if (!u_is_null(parent)) {
      zxv_method1(color, "mul", zxv_method0(parent, "getCombinedTintColor"));
    }
    return color;
  }
  if (!u_int(binding, 2)) {
    if (op == MAP_OPACITY && !u_is_null(parent)) {
      float inherited = zxv_as_number(zxv_method0(parent, "getOpacity"));
      return zxv_number((float)u_num(self, "opacity") * inherited);
    }
    return u_get(self, keys[op]);
  }
  if (op == MAP_PARENT && !u_is_null(value) &&
      zxv_equal(u_get(value, "getParent"), u_get(self, "getParent"))) {
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                         zxv_string("Can't set self as the parent")));
    return zxv_undefined();
  }
  if (op == MAP_TINT) {
    if (u_is_null(value)) {
      contract_error("NullPointerException");
      return zxv_undefined();
    }
    zxv_method1(u_get(self, "tint"), "set", value);
    return zxv_undefined();
  }
  if (op >= MAP_OPACITY) {
    value = gdx_field_number(value, 0);
  }
  if (op == MAP_OFFSET_X || op == MAP_OFFSET_Y) {
    zxv_method0(self, "invalidateRenderOffset");
  }
  u_set(self, keys[op], value);
  return zxv_undefined();
}

static zx_value map_layer_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object(), color = zxv_import("./color.c", "Color");
  map_type(self, "com.badlogic.gdx.maps.MapLayer");
  zx_value shared;
  if (gdx_class(self, "map_layer", 0, &shared)) {
    static const char *const methods[] = {
        "getName",      "setName",      "isVisible",   "setVisible",   "getParent",
        "setParent",    "getOpacity",   "setOpacity",  "getTintColor", "setTintColor",
        "getOffsetX",   "setOffsetX",   "getOffsetY",  "setOffsetY",   "getParallaxX",
        "setParallaxX", "getParallaxY", "setParallaxY"};
    gdx_share_self(shared, "__calculateRenderOffsets", map_render_offsets);
    for (int i = 0; i < 18; i++) {
      gdx_share(shared, methods[i], map_layer_method, i / 2, i % 2);
    }
    gdx_share(shared, "getCombinedTintColor", map_layer_method, MAP_COMBINED, 0);
    gdx_share(shared, "getRenderOffsetX", map_layer_method, MAP_RENDER_X, 0);
    gdx_share(shared, "getRenderOffsetY", map_layer_method, MAP_RENDER_Y, 0);
    gdx_share(shared, "invalidateRenderOffset", map_layer_method, MAP_INVALIDATE, 0);
  }

  u_set(self, "getProperties",
        zxv_bind(contract_constant, properties_new(binding, args)));
  u_set(self, "getObjects",
        zxv_bind(contract_constant, map_list_new(zxv_boolean(0), args)));
  u_set(self, "name", zxv_string(""));
  u_set(self, "visible", zxv_boolean(1));
  u_set(self, "parent", zxv_null());
  u_number(self, "opacity", 1);
  u_set(self, "tint", zxv_call1(color, u_get(color, "WHITE")));
  u_set(self, "combined", zxv_call1(color, u_get(color, "WHITE")));
  u_number(self, "offsetX", 0);
  u_number(self, "offsetY", 0);
  u_number(self, "parallaxX", 1);
  u_number(self, "parallaxY", 1);
  u_set(self, "dirty", zxv_boolean(1));

  return self;
}

static zx_value map_group_new(zx_value binding, zx_value args) {
  zx_value self = map_layer_new(binding, args),
           layers = map_list_new(zxv_boolean(1), args);
  map_type(self, "com.badlogic.gdx.maps.MapGroupLayer");
  u_set(self, "children", layers);
  u_set(self, "getLayers", zxv_bind(contract_constant, layers));
  return self;
}

static zx_value map_cell_at(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), cells = u_get(self, "cells");
  int write = u_int(binding, 1), x = u_int(args, 0), y = u_int(args, 1);
  if (x < 0 || y < 0 || x >= u_num(self, "width") || y >= u_num(self, "height")) {
    return write ? zxv_undefined() : zxv_null();
  }
  zx_value column = u_at(cells, x);
  if (u_is_undefined(column)) {
    if (!write) {
      return zxv_null();
    }
    column = zxv_object();
    zxv_set(cells, zxv_number(x), column);
  }
  if (write) {
    zxv_set(column, zxv_number(y), u_at(args, 2));
    return zxv_undefined();
  }
  zx_value cell = u_at(column, y);
  return u_is_undefined(cell) ? zxv_null() : cell;
}

static zx_value tiled_layer_new(zx_value binding, zx_value args) {
  if (u_int(args, 0) < 0 || u_int(args, 1) < 0) {
    contract_error("NegativeArraySizeException");
    return zxv_undefined();
  }
  zx_value self = map_layer_new(binding, args);
  map_type(self, "com.badlogic.gdx.maps.tiled.TiledMapTileLayer");
  static const char *const getters[] = {"getWidth", "getHeight", "getTileWidth",
                                        "getTileHeight"};
  for (int i = 0; i < 4; i++) {
    u_set(self, getters[i],
          zxv_bind(contract_constant, gdx_field_number(u_at(args, i), 1)));
  }
  u_number(self, "width", u_int(args, 0));
  u_number(self, "height", u_int(args, 1));
  u_set(self, "cells", zxv_object());
  zx_value methods;
  if (gdx_class(self, "tiled_layer", 0, &methods)) {
    gdx_share(methods, "getCell", map_cell_at, 0, 0);
    gdx_share(methods, "setCell", map_cell_at, 1, 0);
  }

  return self;
}
#endif
