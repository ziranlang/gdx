#ifndef GDX_MAP_METADATA_H
#define GDX_MAP_METADATA_H

#define MAP_PROPERTIES_NAME "com.badlogic.gdx.maps.MapProperties"
#define MAP_OBJECTS_NAME "com.badlogic.gdx.maps.MapObjects"
#define MAP_LAYERS_NAME "com.badlogic.gdx.maps.MapLayers"
#define GDX_MAP_CLASS "com.badlogic.gdx.maps.Map"
#define TILED_MAP_NAME "com.badlogic.gdx.maps.tiled.TiledMap"
#define TILE_SET_NAME "com.badlogic.gdx.maps.tiled.TiledMapTileSet"
#define TILE_SETS_NAME "com.badlogic.gdx.maps.tiled.TiledMapTileSets"
#define CELL_NAME "com.badlogic.gdx.maps.tiled.TiledMapTileLayer.Cell"

enum { PROP_GET, PROP_PUT, PROP_PUT_ALL, PROP_REMOVE, PROP_EQUALS, PROP_TEXT };

static zx_value property_method(zx_value binding, zx_value args) {
  zx_value map = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == PROP_TEXT) {
    zx_value text = zxv_concat(zxv_string("MapProperties{properties="),
                               zxv_method0(map, "toString"));
    return zxv_concat(text, zxv_string("}"));
  }
  if (op == PROP_GET) {
    zx_value value = zxv_method1(map, "get", first);
    value = u_is_null(value) && zxv_length(args) == 3 ? u_at(args, 1) : value;
    return value;
  }
  if (op == PROP_EQUALS) {
    if (!u_is_object(first) || !u_is_function(u_get(first, "__propertyMap"))) {
      return zxv_boolean(0);
    }
    return zxv_method1(map, "equals", zxv_method0(first, "__propertyMap"));
  }
  if (op == PROP_PUT_ALL) {
    if (u_is_null(first)) {
      contract_error("NullPointerException");
      return zxv_undefined();
    }
    zxv_method1(map, "putAll", zxv_method0(first, "__propertyMap"));
  } else if (op == PROP_PUT) {
    zxv_method2(map, "put", first, u_at(args, 1));
  } else {
    zxv_method1(map, "remove", first);
  }
  return zxv_undefined();
}

static zx_value properties_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object(),
           map = zxv_call0(zxv_import("./collections.c", "ObjectMap"));
  u_set(self, "__propertyMap", zxv_bind(contract_constant, map));
  u_set(self, "clear", u_get(map, "clear"));
  u_set(self, "hashCode", u_get(map, "hashCode"));
  u_set(self, "containsKey", u_get(map, "containsKey"));
  u_set(self, "getKeys", u_get(map, "keys"));
  u_set(self, "getValues", u_get(map, "values"));
  static const char *const methods[] = {"get",    "put",    "putAll",
                                        "remove", "equals", "toString"};
  for (int i = 0; i < 6; i++) {
    u_set(self, methods[i], u_bind(property_method, map, i, 0));
  }
  return gdx_identify(self, MAP_PROPERTIES_NAME);
}

static zx_value map_object_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  static const char *const fields[] = {"name", "color", "opacity", "visible"};
  if (!u_int(binding, 2)) {
    return u_get(self, fields[op]);
  }
  zx_value value = u_at(args, 0);
  u_set(self, fields[op], op == 2 ? gdx_field_number(value, 0) : value);
  return zxv_undefined();
}

#define IMAGE_LAYER_NAME "com.badlogic.gdx.maps.tiled.TiledMapImageLayer"
#define TILE_OBJECT_NAME "com.badlogic.gdx.maps.tiled.objects.TiledMapTileMapObject"
#define TILE_NAME "com.badlogic.gdx.maps.tiled.TiledMapTile"
#define STATIC_TILE_NAME "com.badlogic.gdx.maps.tiled.tiles.StaticTiledMapTile"

/* Class literals carry their Java binary name. Other frontends pass the
 * exported constructor, which shares a type name with its instances. */
static zx_value map_type(zx_value value, const char *name) {
  u_set(value, "__mapType", zxv_string(name));
  if (!u_is_function(value)) {
    return gdx_identify(value, name);
  }
  const char *base = "com.badlogic.gdx.maps.MapObject";
  const char *layer = "com.badlogic.gdx.maps.MapLayer";
  if (!strcmp(name, TILE_OBJECT_NAME)) {
    return gdx_register(value, name, 0,
                        "com.badlogic.gdx.maps.objects.TextureMapObject");
  }
  int tiled = !strcmp(name, "com.badlogic.gdx.maps.tiled.TiledMapTileLayer") ||
              !strcmp(name, IMAGE_LAYER_NAME);
  const char *parent = !strcmp(name, base) || !strcmp(name, layer) ? NULL
                       : tiled || !strcmp(name, "com.badlogic.gdx.maps.MapGroupLayer")
                           ? layer
                           : base;
  return gdx_register(value, name, tiled ? 0 : GDX_DEFAULT_CTOR, parent);
}

static zx_value map_object_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object(), color = zxv_import("./color.c", "Color");
  map_type(self, "com.badlogic.gdx.maps.MapObject");
  u_set(self, "name", zxv_string(""));
  u_set(self, "color", zxv_call1(color, u_get(color, "WHITE")));
  u_set(self, "visible", zxv_boolean(1));
  u_number(self, "opacity", 1);
  u_set(self, "getProperties",
        zxv_bind(contract_constant, properties_new(binding, args)));

  zx_value shared;
  if (gdx_class(self, "map_object", 0, &shared)) {
    static const char *const methods[] = {"getName",   "setName",    "getColor",
                                          "setColor",  "getOpacity", "setOpacity",
                                          "isVisible", "setVisible"};
    for (int i = 0; i < 8; i++) {
      gdx_share(shared, methods[i], map_object_method, i / 2, i % 2);
    }
  }

  return self;
}

enum { MAP_LIST_GET, MAP_LIST_INDEX, MAP_LIST_COUNT, MAP_LIST_REMOVE };

static zx_value map_list_method(zx_value binding, zx_value args) {
  zx_value list = u_at(binding, 0), item = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == MAP_LIST_COUNT) {
    return u_get(list, "size");
  }
  if (op == MAP_LIST_REMOVE) {
    if (zxv_is_number(item)) {
      zxv_method1(list, "removeIndex", item);
    } else {
      zxv_method2(list, "removeValue", item, zxv_boolean(1));
    }
    return zxv_undefined();
  }
  if (op == MAP_LIST_GET && zxv_is_number(item)) {
    return zxv_method1(list, "get", item);
  }
  if (op == MAP_LIST_GET || zxv_is_string(item)) {
    zx_value name = item;
    item = zxv_null();
    int count = u_num(list, "size");
    for (int i = 0; i < count; i++) {
      zx_value entry = u_at(u_get(list, "items"), i);
      if (u_is_null(name) || u_is_null(entry)) {
        contract_error("NullPointerException");
        return zxv_undefined();
      }
      if (zxv_equal(name, zxv_method0(entry, "getName"))) {
        item = entry;
        break;
      }
    }
    if (op == MAP_LIST_GET) {
      return item;
    }
  }
  return zxv_method2(list, "indexOf", item, zxv_boolean(1));
}

static zx_value map_list_filter(zx_value binding, zx_value args) {
  zx_value list = u_at(binding, 0), type = u_at(args, 0);
  zx_value fill = zxv_length(args) == 1
                      ? zxv_call0(zxv_import("./collections.c", "Array"))
                      : u_at(args, 1);
  if (u_is_null(fill)) {
    contract_error("NullPointerException");
    return zxv_undefined();
  }
  zxv_method0(fill, "clear");
  int count = u_num(list, "size");
  if (!count) {
    return fill;
  }
  if (u_is_null(type)) {
    contract_error("NullPointerException");
    return zxv_undefined();
  }
  zx_value name =
      u_is_function(type) ? u_get(type, "__mapType") : zxv_method0(type, "getName");
  int base = zxv_equal(name, zxv_string(u_int(binding, 1)
                                            ? "com.badlogic.gdx.maps.MapLayer"
                                            : "com.badlogic.gdx.maps.MapObject"));
  for (int i = 0; i < count; i++) {
    zx_value value = u_at(u_get(list, "items"), i);
    if (!u_is_null(value) && (base || zxv_truth(zxv_get(value, gdx_marker(name))))) {
      zxv_method1(fill, "add", value);
    }
  }
  return fill;
}

static zx_value map_list_new(zx_value layers, zx_value args) {
  zx_value self = zxv_object(),
           list = zxv_call0(zxv_import("./collections.c", "Array"));
  u_set(self, "get", u_bind(map_list_method, list, MAP_LIST_GET, 0));
  u_set(self, "getByType", u_bind(map_list_filter, list, zxv_truth(layers), 0));
  u_set(self, "getIndex", u_bind(map_list_method, list, MAP_LIST_INDEX, 0));
  u_set(self, "getCount", u_bind(map_list_method, list, MAP_LIST_COUNT, 0));
  if (zxv_truth(layers)) {
    u_set(self, "size", u_get(self, "getCount"));
  }
  u_set(self, "add", u_get(list, "add"));
  u_set(self, "remove", u_bind(map_list_method, list, MAP_LIST_REMOVE, 0));
  u_set(self, "iterator", u_get(list, "iterator"));
  return gdx_identify(self, zxv_truth(layers) ? MAP_LAYERS_NAME : MAP_OBJECTS_NAME);
}
#endif
