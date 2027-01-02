#ifndef GDX_MAP_TILESETS_H
#define GDX_MAP_TILESETS_H
#include "map_loader.h"

/* Tile sets: cut from one picture, from a picture for each tile, or from an atlas. */
static void tileset_tile(zx_value self, zx_value set, zx_value region, int id, int x,
                         int y) {
  zx_value tile = map_made("tiled.tiles.StaticTiledMapTile", zxv_list(region));
  zxv_method1(tile, "setId", zxv_number(id));
  zxv_method1(tile, "setOffsetX", zxv_number(x));
  zxv_method1(tile, "setOffsetY", zxv_number(map_flips(self) ? -y : y));
  zxv_method2(set, "putTile", zxv_number(id), tile);
}

typedef struct {
  zx_value set, tiles, name, source, image, file, resolver;
  int first, width, height, spacing, margin, x, y, image_width, image_height;
} TileSheet;

static void tileset_facts(const TileSheet *t) {
  zx_value properties = zxv_method0(t->set, "getProperties");
  map_put_named(properties, "imagesource", t->source);
  map_put_named(properties, "imagewidth", zxv_number(t->image_width));
  map_put_named(properties, "imageheight", zxv_number(t->image_height));
  map_put_named(properties, "tilewidth", zxv_number(t->width));
  map_put_named(properties, "tileheight", zxv_number(t->height));
  map_put_named(properties, "margin", zxv_number(t->margin));
  map_put_named(properties, "spacing", zxv_number(t->spacing));
}

static zx_value tileset_tile_source(zx_value tile, int require) {
  if (node_is_json(tile)) {
    return node_text(tile, "image", zxv_null());
  }
  zx_value image = node_child(tile, "image");
  if (u_is_null(image) && !require) {
    return image;
  }
  return node_text(image, "source", zxv_undefined());
}

static void tileset_pictures(zx_value self, const TileSheet *t) {
  if (u_is_null(t->image)) {
    for (int i = 0; i < zxv_length(t->tiles); i++) {
      zx_value tile = u_at(t->tiles, i), source = tileset_tile_source(tile, 0);
      if (!u_is_null(source)) {
        zx_value region =
            map_image(t->resolver, zxv_method0(map_relative(t->file, source), "path"));
        tileset_tile(self, t->set, region, t->first + node_need_int(tile, "id"), t->x,
                     t->y);
      }
    }
    return;
  }
  zx_value sheet = map_need(map_image(t->resolver, zxv_method0(t->image, "path"))),
           type = zxv_import("./contracts.c", "TextureRegion");
  tileset_facts(t);
  int right = (int)zxv_as_number(zxv_method0(sheet, "getRegionWidth")) - t->width,
      last = (int)zxv_as_number(zxv_method0(sheet, "getRegionHeight")) - t->height;
  int id = t->first;
  for (int y = t->margin; y <= last; y += t->height + t->spacing) {
    for (int x = t->margin; x <= right; x += t->width + t->spacing) {
      zx_value region =
          zxv_call(type, zxv_list(sheet, zxv_number(x), zxv_number(y),
                                  zxv_number(t->width), zxv_number(t->height)));
      tileset_tile(self, t->set, region, id++, t->x, t->y);
    }
  }
}

static void tileset_atlas(zx_value self, const TileSheet *t) {
  zx_value atlas = zxv_method0(u_get(self, "_atlas"), "getAtlas");
  zx_value cursor = zxv_method0(zxv_method0(atlas, "getTextures"), "iterator");
  while (zxv_truth(zxv_method0(cursor, "hasNext"))) {
    zxv_append(u_get(self, "_textures"), zxv_method0(cursor, "next"));
  }
  tileset_facts(t);
  if (!u_is_null(t->source) && zxv_length(t->source)) {
    if (!t->width || !t->height) {
      file_fail("ArithmeticException", zxv_string("/ by zero"), zxv_null());
    }
    int last = t->first + t->image_width / t->width * (t->image_height / t->height) - 1;
    zx_value regions = zxv_method1(atlas, "findRegions", t->name);
    for (int i = 0; i < u_num(regions, "size"); i++) {
      zx_value region = zxv_method1(regions, "get", zxv_number(i));
      int id = t->first + (int)u_num(region, "index");
      if (id >= t->first && id <= last) {
        tileset_tile(self, t->set, region, id, t->x, t->y);
      }
    }
  }
  for (int i = 0; i < zxv_length(t->tiles); i++) {
    zx_value tile = u_at(t->tiles, i);
    int id = t->first + node_int(tile, "id", 0);
    if (!u_is_null(zxv_method1(t->set, "getTile", zxv_number(id)))) {
      continue;
    }
    zx_value source = tileset_tile_source(tile, 0);
    if (u_is_null(source)) {
      continue;
    }
    int dot = file_last(source, '.');
    if (dot < 0) {
      file_fail("StringIndexOutOfBoundsException", zxv_null(), zxv_null());
    }
    source = zxv_method2(source, "slice", zxv_number(0), zxv_number(dot));
    zx_value region = zxv_method1(atlas, "findRegion", source);
    if (u_is_null(region)) {
      map_fail("Tileset atlasRegion not found: ", source, "");
    }
    tileset_tile(self, t->set, region, id, t->x, t->y);
  }
}

static zx_value tileset_element(zx_value self, zx_value raw, zx_value file) {
  zx_value source = node_text(raw, "source", zxv_null());
  if (u_is_null(source)) {
    return raw;
  }
  zx_value path = map_relative(file, source), sheets = u_get(self, "_sheets");
  if (!u_is_null(sheets)) {
    zxv_set(sheets, zxv_method0(path, "path"),
            zxv_number(node_int(raw, "firstgid", 1)));
  }
  zx_value element =
      map_parse_part(self, path, source, "Error parsing external tileset: ");
  if (node_is_json(element)) {
    zxv_method2(element, "addChild", zxv_string("source"), json_node(source));
  } else {
    zxv_method2(element, "setAttribute", zxv_string("source"), source);
  }
  return element;
}

static zx_value tileset_animation(zx_value set, zx_value tile, zx_value element,
                                  int first) {
  zx_value animation = node_child(element, "animation");
  if (u_is_null(animation)) {
    return animation;
  }
  zx_value frames = node_items(animation, "frame"),
           tiles = zxv_call0(zxv_import("./collections.c", "Array")),
           times = zxv_call0(zxv_import("./arrays.c", "IntArray"));
  for (int i = 0; i < zxv_length(frames); i++) {
    zx_value frame = u_at(frames, i);
    zxv_method1(tiles, "add",
                zxv_method1(set, "getTile",
                            zxv_number(first + node_need_int(frame, "tileid"))));
    zxv_method1(times, "add", zxv_number(node_need_int(frame, "duration")));
  }
  zx_value moving =
      map_made("tiled.tiles.AnimatedTiledMapTile", zxv_list(times, tiles));
  zxv_method1(moving, "setId", zxv_method0(tile, "getId"));
  return moving;
}

static void tileset_details(zx_value self, zx_value tile, zx_value element) {
  zx_value properties = zxv_method0(tile, "getProperties"), type = zxv_null();
  static const char *const words[] = {"terrain", "probability", "type"};
  for (int i = 0; i < 3; i++) {
    type = node_text(element, words[i], zxv_null());
    if (!u_is_null(type)) {
      map_put_named(properties, words[i], type);
    }
  }
  map_read_properties(self, properties, node_child(element, "properties"));
  map_class_defaults(self, type, properties);
  zx_value group = node_child(element, "objectgroup");
  if (u_is_null(group)) {
    return;
  }
  zx_value items = node_list(group, "objects", "object");
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value region = zxv_method0(tile, "getTextureRegion");
    map_object(self, zxv_method0(tile, "getObjects"), u_at(items, i),
               zxv_as_number(zxv_method0(region, "getRegionHeight")));
  }
}

static zx_value map_tileset(zx_value self, zx_value raw, zx_value file,
                            zx_value resolver) {
  TileSheet t = {.file = file, .resolver = resolver};
  t.first = node_int(raw, "firstgid", 1);
  zx_value element = tileset_element(self, raw, file);
  int json = node_is_json(element);
  t.name = json ? node_text(element, "name", zxv_null())
                : zxv_method2(element, "get", zxv_string("name"), zxv_null());
  t.width = node_int(element, "tilewidth", 0);
  t.height = node_int(element, "tileheight", 0);
  t.spacing = node_int(element, "spacing", 0);
  t.margin = node_int(element, "margin", 0);
  zx_value offset = node_child(element, "tileoffset");
  if (!u_is_null(offset)) {
    t.x = node_int(offset, "x", 0);
    t.y = node_int(offset, "y", 0);
  }
  zx_value image = json ? element : node_child(element, "image");
  t.source = t.image = zxv_null();
  if (!u_is_null(image)) {
    t.source = json ? node_text(element, "image", zxv_null())
                    : node_text(image, "source", zxv_undefined());
    t.image_width = node_int(image, json ? "imagewidth" : "width", 0);
    t.image_height = node_int(image, json ? "imageheight" : "height", 0);
  }
  if (!u_is_null(t.source)) {
    zx_value source = node_text(element, "source", zxv_null());
    t.image =
        map_relative(u_is_null(source) ? file : map_relative(file, source), t.source);
  }
  t.set = zxv_call0(zxv_import("./contracts.c", "TiledMapTileSet"));
  zxv_method1(t.set, "setName", t.name);
  map_put_named(zxv_method0(t.set, "getProperties"), "firstgid", zxv_number(t.first));
  map_read_properties(self, zxv_method0(t.set, "getProperties"),
                      node_child(element, "properties"));
  t.tiles = json && u_is_null(node_child(element, "tiles"))
                ? zxv_array()
                : node_list(element, "tiles", "tile");
  if (zxv_truth(u_get(self, "_packed"))) {
    tileset_atlas(self, &t);
  } else {
    tileset_pictures(self, &t);
  }
  zx_value moving = zxv_array();
  for (int i = 0; i < zxv_length(t.tiles); i++) {
    zx_value item = u_at(t.tiles, i),
             tile = zxv_method1(t.set, "getTile",
                                zxv_number(t.first + node_int(item, "id", 0)));
    if (u_is_null(tile)) {
      continue;
    }
    zx_value animated = tileset_animation(t.set, tile, item, t.first);
    if (!u_is_null(animated)) {
      zxv_append(moving, animated);
      tile = animated;
    }
    tileset_details(self, tile, item);
  }
  for (int i = 0; i < zxv_length(moving); i++) {
    zx_value tile = u_at(moving, i);
    zxv_method2(t.set, "putTile", zxv_method0(tile, "getId"), tile);
  }
  return t.set;
}
#endif
