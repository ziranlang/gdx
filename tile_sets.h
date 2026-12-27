#ifndef GDX_TILE_SETS_H
#define GDX_TILE_SETS_H

enum { SET_TILE_PUT, SET_TILE_REMOVE, SET_TILE_SIZE };

static zx_value tile_set_method(zx_value binding, zx_value args) {
  zx_value tiles = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == SET_TILE_SIZE) {
    return u_get(tiles, "size");
  }
  if (op == SET_TILE_PUT) {
    zxv_call2(u_get(tiles, "put"), u_at(args, 0), u_at(args, 1));
  } else {
    zxv_call1(u_get(tiles, "remove"), u_at(args, 0));
  }
  return zxv_undefined();
}

static zx_value tile_set_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object(),
           tiles = zxv_call0(zxv_import("./collections.c", "IntMap"));
  object_accessors(self, "getName", "setName", OBJ_REF, zxv_null());
  u_set(self, "getProperties",
        zxv_bind(contract_constant, properties_new(binding, args)));
  u_set(self, "getTile", u_get(tiles, "get"));
  u_set(self, "iterator", u_get(tiles, "values"));
  u_set(self, "putTile", u_bind(tile_set_method, tiles, SET_TILE_PUT, 0));
  u_set(self, "removeTile", u_bind(tile_set_method, tiles, SET_TILE_REMOVE, 0));
  u_set(self, "size", u_bind(tile_set_method, tiles, SET_TILE_SIZE, 0));
  return gdx_identify(self, TILE_SET_NAME);
}

static zx_value tile_sets_lookup(zx_value list, zx_value args) {
  int count = u_num(list, "size");
  for (int i = count - 1; i >= 0; i--) {
    zx_value set = u_at(u_get(list, "items"), i);
    if (u_is_null(set)) {
      contract_error("NullPointerException");
      return zxv_undefined();
    }
    zx_value item = zxv_call1(u_get(set, "getTile"), u_at(args, 0));
    if (!u_is_null(item)) {
      return item;
    }
  }
  return zxv_null();
}

static zx_value tile_sets_get(zx_value list, zx_value args) {
  zx_value key = u_at(args, 0);
  if (zxv_is_number(key)) {
    return zxv_call1(u_get(list, "get"), key);
  }
  /* Java's enhanced for obtains an Array iterator, which also invalidates
   * the prior iterator when pooled iterators are in use. */
  zx_value cursor = zxv_call0(u_get(list, "iterator"));
  while (zxv_truth(zxv_call0(u_get(cursor, "hasNext")))) {
    zx_value set = zxv_call0(u_get(cursor, "next"));
    if (u_is_null(key) || u_is_null(set)) {
      contract_error("NullPointerException");
      return zxv_undefined();
    }
    if (zxv_equal(key, zxv_call0(u_get(set, "getName")))) {
      return set;
    }
  }
  return zxv_null();
}

static zx_value tile_sets_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object(),
           list = zxv_call0(zxv_import("./collections.c", "Array"));
  u_set(self, "getTileSet", zxv_bind(tile_sets_get, list));
  u_set(self, "addTileSet", u_get(list, "add"));
  u_set(self, "removeTileSet", u_bind(map_list_method, list, MAP_LIST_REMOVE, 0));
  u_set(self, "getTile", zxv_bind(tile_sets_lookup, list));
  u_set(self, "iterator", u_get(list, "iterator"));
  return gdx_identify(self, TILE_SETS_NAME);
}

static zx_value map_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object();
  u_set(self, "getLayers",
        zxv_bind(contract_constant, map_list_new(zxv_boolean(1), args)));
  u_set(self, "getProperties",
        zxv_bind(contract_constant, properties_new(binding, args)));
  /* The base Map owns no disposable resources. */
  u_set(self, "dispose", zxv_bind(contract_constant, zxv_undefined()));
  return gdx_identify(self, GDX_MAP_CLASS);
}

static zx_value tiled_map_own(zx_value state, zx_value args) {
  /* Lua passes nil across the value boundary as undefined. */
  zx_value resources = u_at(args, 0);
  u_set(state, "owned", u_is_undefined(resources) ? zxv_null() : resources);
  return zxv_undefined();
}

static zx_value tiled_map_dispose(zx_value state, zx_value args) {
  zx_value resources = u_get(state, "owned");
  if (!u_is_null(resources)) {
    zx_value it = zxv_call0(u_get(resources, "iterator"));
    while (zxv_truth(zxv_call0(u_get(it, "hasNext")))) {
      zx_value resource = zxv_call0(u_get(it, "next"));
      if (u_is_null(resource)) {
        contract_error("NullPointerException");
        return zxv_undefined();
      }
      zxv_method0(resource, "dispose");
    }
  }
  return zxv_undefined();
}

static zx_value tiled_map_new(zx_value binding, zx_value args) {
  zx_value self = map_new(binding, args), state = zxv_record("owned", zxv_null());
  u_set(self, "getTileSets", zxv_bind(contract_constant, tile_sets_new(binding, args)));
  u_set(self, "setOwnedResources", zxv_bind(tiled_map_own, state));
  u_set(self, "dispose", zxv_bind(tiled_map_dispose, state));
  return gdx_identify(self, TILED_MAP_NAME);
}
#endif
