#ifndef GDX_TIDE_LOADER_H
#define GDX_TIDE_LOADER_H
#include "map_loaders.h"

/* TideMapLoader from libGDX 1.14.2 (Apache-2.0). */
#define TIDE MAP_TILED "TideMapLoader"

static void tide_pair(zx_value element, const char *name, int *pair) {
  zx_value parts = map_split(node_text(element, name, zxv_undefined()), " x ");
  pair[0] = map_int(u_at(parts, 0));
  if (zxv_length(parts) < 2) {
    file_fail("ArrayIndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  pair[1] = map_int(u_at(parts, 1));
}

static zx_value tide_text(zx_value element, const char *name) {
  return zxv_method0(map_need(node_child(element, name)), "getText");
}

static zx_value tide_files(zx_value root, zx_value file) {
  zx_value files = zxv_array(),
           sheets = node_items(node_child(root, "TileSheets"), "TileSheet");
  for (int i = 0; i < zxv_length(sheets); i++) {
    zxv_append(files, map_relative(file, tide_text(u_at(sheets, i), "ImageSource")));
  }
  return files;
}

static void tide_properties(zx_value to, zx_value element) {
  zx_value holder = node_child(element, "Properties");
  if (u_is_null(holder)) {
    return;
  }
  zx_value items = node_items(holder, "Property"),
           properties = zxv_method0(to, "getProperties");
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value item = u_at(items, i), value = zxv_method0(item, "getText"),
             type = map_need(node_text(item, "Type", zxv_null()));
    if (u_is(type, "Int32")) {
      value = zxv_number(map_int(value));
    } else if (u_is(type, "Boolean")) {
      value = zxv_boolean(json_same_case(map_need(value), zxv_string("true")));
    }
    map_put(properties, node_text(item, "Key", zxv_null()), value);
  }
}

static void tide_sheet(zx_value map, zx_value element, zx_value file,
                       zx_value resolver) {
  zx_value id = node_text(element, "Id", zxv_undefined()), region;
  tide_text(element, "Description");
  zx_value source = tide_text(element, "ImageSource"),
           alignment = node_child(element, "Alignment"),
           sets = zxv_method0(map, "getTileSets");
  int sheet[2], tile[2], margin[2], first = 1;
  tide_pair(alignment, "SheetSize", sheet);
  tide_pair(alignment, "TileSize", tile);
  tide_pair(alignment, "Margin", margin);
  node_text(alignment, "Spacing", zxv_undefined());
  region =
      map_need(map_image(resolver, zxv_method0(map_relative(file, source), "path")));
  zx_value cursor = zxv_method0(sets, "iterator");
  while (zxv_truth(zxv_method0(cursor, "hasNext"))) {
    first += (int)zxv_as_number(zxv_method0(zxv_method0(cursor, "next"), "size"));
  }
  zx_value set = zxv_call0(zxv_import("./contracts.c", "TiledMapTileSet"));
  zxv_method1(set, "setName", id);
  map_put_named(zxv_method0(set, "getProperties"), "firstgid", zxv_number(first));
  int right = (int)zxv_as_number(zxv_method0(region, "getRegionWidth")) - tile[0],
      last = (int)zxv_as_number(zxv_method0(region, "getRegionHeight")) - tile[1];
  /* libGDX takes the spacing from the margin. */
  for (int y = margin[1], gid = first; y <= last; y += tile[1] + margin[1]) {
    for (int x = margin[0]; x <= right; x += tile[0] + margin[0], gid++) {
      zx_value part = zxv_call(zxv_import("./contracts.c", "TextureRegion"),
                               zxv_list(region, zxv_number(x), zxv_number(y),
                                        zxv_number(tile[0]), zxv_number(tile[1])));
      zx_value made = map_made("tiled.tiles.StaticTiledMapTile", zxv_list(part));
      zxv_method1(made, "setId", zxv_number(gid));
      zxv_method2(set, "putTile", zxv_number(gid), made);
    }
  }
  tide_properties(set, element);
  zxv_method1(sets, "addTileSet", set);
}

typedef struct {
  zx_value set;
  int first;
} TideSet;

static void tide_choose(zx_value map, zx_value element, TideSet *at) {
  at->set = map_need(zxv_method1(zxv_method0(map, "getTileSets"), "getTileSet",
                                 node_text(element, "Ref", zxv_undefined())));
  at->first = zxv_as_number(zxv_method1(zxv_method0(at->set, "getProperties"), "get",
                                        zxv_string("firstgid")));
}

static zx_value tide_tile(zx_value element, const TideSet *at) {
  return zxv_method1(map_need(at->set), "getTile",
                     zxv_number(at->first + node_need_int(element, "Index")));
}

static zx_value tide_moving(zx_value map, zx_value element, TideSet *at) {
  int interval = zxv_as_number(zxv_method1(element, "getInt", zxv_string("Interval")));
  zx_value frames = node_items(node_child(element, "Frames"), NULL), tiles = map_list();
  for (int i = 0; i < zxv_length(frames); i++) {
    zx_value frame = u_at(frames, i), name = zxv_method0(frame, "getName");
    if (u_is(name, "TileSheet")) {
      tide_choose(map, frame, at);
    } else if (u_is(name, "Static")) {
      zxv_method1(tiles, "add", tide_tile(frame, at));
    }
  }
  return map_made("tiled.tiles.AnimatedTiledMapTile",
                  zxv_list(zxv_number((float)interval / 1000.0f), tiles));
}

static void tide_layer(zx_value map, zx_value element) {
  zx_value id = node_text(element, "Id", zxv_undefined()),
           visible = node_text(element, "Visible", zxv_undefined()),
           sizes = node_child(element, "Dimensions");
  int size[2], tile[2];
  tide_pair(sizes, "LayerSize", size);
  tide_pair(sizes, "TileSize", tile);
  zx_value layer = map_made("tiled.TiledMapTileLayer",
                            zxv_list(zxv_number(size[0]), zxv_number(size[1]),
                                     zxv_number(tile[0]), zxv_number(tile[1])));
  zxv_method1(layer, "setName", id);
  zxv_method1(layer, "setVisible",
              zxv_boolean(json_same_case(visible, zxv_string("true"))));
  zx_value rows = node_items(node_child(element, "TileArray"), "Row");
  int count = zxv_length(rows);
  TideSet at = {.set = zxv_null()};
  for (int row = 0; row < count; row++) {
    zx_value items = node_items(u_at(rows, row), NULL);
    for (int i = 0, x = 0; i < zxv_length(items); i++) {
      zx_value item = u_at(items, i), name = zxv_method0(item, "getName");
      int moving = u_is(name, "Animated");
      if (u_is(name, "TileSheet")) {
        tide_choose(map, item, &at);
      } else if (u_is(name, "Null")) {
        x += node_need_int(item, "Count");
      } else if (moving || u_is(name, "Static")) {
        zx_value cell = map_made("tiled.TiledMapTileLayer.Cell", zxv_array());
        zxv_method1(cell, "setTile",
                    moving ? tide_moving(map, item, &at) : tide_tile(item, &at));
        zxv_method3(layer, "setCell", zxv_number(x++), zxv_number(count - 1 - row),
                    cell);
      }
    }
  }
  tide_properties(layer, element);
  zxv_method1(zxv_method0(map, "getLayers"), "add", layer);
}

static zx_value tide_map(zx_value binding, zx_value args) {
  zx_value root = u_at(binding, 0), file = u_at(binding, 1),
           resolver = u_at(binding, 2),
           map = zxv_call0(zxv_import("./contracts.c", "TiledMap"));
  tide_properties(map, root);
  zx_value sheets = node_items(node_child(root, "TileSheets"), "TileSheet");
  for (int i = 0; i < zxv_length(sheets); i++) {
    tide_sheet(map, u_at(sheets, i), file, resolver);
  }
  zx_value layers = node_items(node_child(root, "Layers"), "Layer");
  for (int i = 0; i < zxv_length(layers); i++) {
    tide_layer(map, u_at(layers, i));
  }
  return map;
}

static zx_value tide_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  if (!u_int(binding, 1)) {
    zx_value needs = map_list(), file = u_at(args, 1);
    u_set(self, "_root", map_parse(self, file));
    zx_value files = tide_files(u_get(self, "_root"), file);
    for (int i = 0; i < zxv_length(files); i++) {
      zxv_method1(needs, "add",
                  zxv_call2(zxv_import("./assets.c", "AssetDescriptor"),
                            zxv_method0(u_at(files, i), "path"),
                            zxv_import("./game.c", "Texture")));
    }
    return needs;
  }
  if (gdx_count(args) > 1) {
    zx_value source = resolver_new(zxv_number(RESOLVE_MANAGER), zxv_list(first));
    zx_value tried = zxv_protect(
        zxv_bind(tide_map, zxv_list(u_get(self, "_root"), u_at(args, 2), source)));
    if (!zxv_truth(u_at(tried, 0))) {
      zx_value text =
          zxv_concat(zxv_string("Couldn't load tilemap '"),
                     zxv_concat(zxv_to_string(u_at(args, 1)), zxv_string("'")));
      file_fail("GdxRuntimeException", text, u_at(tried, 1));
    }
    return u_at(tried, 1);
  }
  zx_value file = map_open(self, first), root = u_get(self, "_root"),
           files = tide_files(root, file),
           textures = zxv_call0(zxv_import("./collections.c", "ObjectMap"));
  for (int i = 0; i < zxv_length(files); i++) {
    zxv_method2(textures, "put", zxv_method0(u_at(files, i), "path"),
                zxv_call1(zxv_import("./game.c", "Texture"), u_at(files, i)));
  }
  zx_value source = resolver_new(zxv_number(RESOLVE_TEXTURES), zxv_list(textures)),
           map = tide_map(zxv_list(root, file, source), zxv_array());
  zxv_method1(map, "setOwnedResources",
              zxv_method0(zxv_method0(textures, "values"), "toArray"));
  return map;
}

static zx_value tide_new(zx_value context, zx_value args) {
  zx_value self = zxv_call1(zxv_import("./assets.c", "SynchronousAssetLoader"),
                            map_resolver_given(u_at(args, 0)));
  u_set(self, "_root", zxv_null());
  u_set(self, "_reader", zxv_call0(zxv_import("./records.c", "XmlReader")));
  zx_value methods;
  if (gdx_class(self, "tide", 0, &methods)) {
    gdx_share(methods, "getDependencies", tide_call, 0, 0);
    gdx_share(methods, "load", tide_call, 1, 0);
    gdx_identify(methods, TIDE);
  }

  return self;
}

static zx_value tide_parameters(zx_value context, zx_value args) {
  zx_value self = zxv_call0(zxv_import("./assets.c", "AssetLoaderParameters"));
  return gdx_identify(self, TIDE ".Parameters");
}
#endif
