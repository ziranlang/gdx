#ifndef GDX_MAP_LOADER_H
#define GDX_MAP_LOADER_H
#include "map_properties.h"
#include "animated_tile.h"

/* The Tiled loaders of libGDX 1.14.2 (Apache-2.0). Heights count from the top in Tiled
 * and from the bottom here, unless flipY is off. */
#define FLIP_ACROSS 0x80000000u
#define FLIP_DOWN 0x40000000u
#define FLIP_OVER 0x20000000u
#define FLIP_MASK 0xE0000000u

/* A class of com.badlogic.gdx.maps, by the rest of its name. */
static zx_value map_made(const char *name, zx_value args) {
  zx_value key = zxv_concat(zxv_string("com.badlogic.gdx.maps."), zxv_string(name)),
           type = u_get(zxv_get(gdx_class_table(), key), "class");
  return zxv_construct(type, args, type);
}

static int map_flips(zx_value self) {
  return zxv_truth(u_get(self, "_flipY"));
}

static zx_value map_image(zx_value resolver, zx_value path) {
  map_need(resolver);
  return u_is_function(resolver) ? zxv_call1(resolver, path)
                                 : gdx_invoke(resolver, "getImage", zxv_list(path));
}

static zx_value map_tile_at(zx_value map, uint32_t id) {
  return zxv_method1(zxv_method0(map_need(map), "getTileSets"), "getTile",
                     zxv_number((double)(id & ~FLIP_MASK)));
}

static zx_value map_cell(uint32_t id, zx_value tile) {
  zx_value cell = map_made("tiled.TiledMapTileLayer.Cell", zxv_array());
  int across = (id & FLIP_ACROSS) != 0, down = (id & FLIP_DOWN) != 0, turn = 0;
  if (id & FLIP_OVER) {
    turn = !across && down ? 1 : 3;
    int both = across == down;
    down = both && !across;
    across = both && across;
  }
  zxv_method1(cell, "setFlipHorizontally", zxv_boolean(across));
  zxv_method1(cell, "setFlipVertically", zxv_boolean(down));
  zxv_method1(cell, "setRotation", zxv_number(turn));
  zxv_method1(cell, "setTile", tile);
  return cell;
}

static void map_layer_basics(zx_value layer, zx_value element) {
  int json = node_is_json(element);
  zxv_method1(layer, "setName",
              node_text(element, "name", json ? zxv_undefined() : zxv_null()));
  zxv_method1(layer, "setOpacity", zxv_number(node_float(element, "opacity", 1)));
  zxv_method1(layer, "setVisible", zxv_boolean(node_flag(element, "visible", 1)));
  zxv_method1(layer, "setOffsetX", zxv_number(node_float(element, "offsetx", 0)));
  zxv_method1(layer, "setOffsetY", zxv_number(node_float(element, "offsety", 0)));
  zxv_method1(layer, "setParallaxX", zxv_number(node_float(element, "parallaxx", 1)));
  zxv_method1(layer, "setParallaxY", zxv_number(node_float(element, "parallaxy", 1)));
  zxv_method1(
      layer, "setTintColor",
      map_color_value(node_text(element, "tintcolor", zxv_string("#ffffffff"))));
}

static void map_add_properties(zx_value self, zx_value to, zx_value element) {
  map_read_properties(self, zxv_method0(to, "getProperties"),
                      node_child(element, "properties"));
}

static zx_value map_points(zx_value child, float sx, float sy) {
  zx_value corners = zxv_array();
  if (node_is_json(child)) {
    zx_value points = node_items(child, NULL);
    for (int i = 0; i < zxv_length(points); i++) {
      zx_value point = u_at(points, i);
      zxv_append(corners, zxv_number(node_float(point, "x", 0) * sx));
      zxv_append(corners, zxv_number(node_float(point, "y", 0) * sy));
    }
    return corners;
  }
  zx_value points = map_split(node_text(child, "points", zxv_undefined()), " ");
  for (int i = 0; i < zxv_length(points); i++) {
    zx_value pair = map_split(u_at(points, i), ",");
    float x = map_real(u_at(pair, 0));
    if (zxv_length(pair) < 2) {
      file_fail("ArrayIndexOutOfBoundsException", zxv_null(), zxv_null());
    }
    zxv_append(corners, zxv_number(x * sx));
    zxv_append(corners, zxv_number(map_real(u_at(pair, 1)) * sy));
  }
  return corners;
}

static zx_value map_text_object(zx_value child, zx_value bounds) {
  int json = node_is_json(child);
  zxv_append(bounds, json ? node_text(child, "text", zxv_string(""))
                          : zxv_method0(child, "getText"));
  zx_value object = map_made("objects.TextMapObject", bounds);
  zxv_method1(object, "setFontFamily", node_text(child, "fontfamily", zxv_string("")));
  zxv_method1(object, "setPixelSize", zxv_number(node_int(child, "pixelSize", 16)));
  zxv_method1(object, "setHorizontalAlign",
              node_text(child, "halign", zxv_string("left")));
  zxv_method1(object, "setVerticalAlign",
              node_text(child, "valign", zxv_string("top")));
  zxv_method1(object, "setBold", zxv_boolean(node_flag(child, "bold", 0)));
  zxv_method1(object, "setItalic", zxv_boolean(node_flag(child, "italic", 0)));
  zxv_method1(object, "setUnderline", zxv_boolean(node_flag(child, "underline", 0)));
  zxv_method1(object, "setStrikeout", zxv_boolean(node_flag(child, "strikeout", 0)));
  zxv_method1(object, "setWrap", zxv_boolean(node_flag(child, "wrap", 0)));
  zxv_method1(object, "setKerning", zxv_boolean(node_flag(child, "kerning", 1)));
  zxv_method1(object, "setColor",
              map_color_value(node_text(child, "color", zxv_string("#000000"))));
  return object;
}

static zx_value map_tile_object(zx_value self, zx_value element, zx_value gid, float x,
                                float y, float sx, float sy) {
  uint32_t id = (uint32_t)map_long(gid);
  zx_value object = map_made("tiled.objects.TiledMapTileMapObject",
                             zxv_list(map_need(map_tile_at(u_get(self, "_map"), id)),
                                      zxv_boolean((id & FLIP_ACROSS) != 0),
                                      zxv_boolean((id & FLIP_DOWN) != 0)));
  zx_value region = zxv_method0(object, "getTextureRegion");
  float width = zxv_as_number(zxv_method0(region, "getRegionWidth")),
        height = zxv_as_number(zxv_method0(region, "getRegionHeight"));
  map_put_named(zxv_method0(object, "getProperties"), "gid", zxv_number((int32_t)id));
  zxv_method1(object, "setX", zxv_number(x));
  zxv_method1(object, "setY", zxv_number(y));
  zxv_method1(object, "setScaleX",
              zxv_number(sx * (node_float(element, "width", width) / width)));
  zxv_method1(object, "setScaleY",
              zxv_number(sy * (node_float(element, "height", height) / height)));
  zxv_method1(object, "setRotation", zxv_number(node_float(element, "rotation", 0)));
  return object;
}

static void map_object(zx_value self, zx_value objects, zx_value element, float tall) {
  int flip = map_flips(self), scaled = zxv_truth(u_get(self, "_scaled"));
  float sx = scaled ? 1.0f / (float)u_num(self, "_tileWidth") : 1,
        sy = scaled ? 1.0f / (float)u_num(self, "_tileHeight") : 1;
  float x = node_float(element, "x", 0) * sx, y = node_float(element, "y", 0);
  y = (flip ? tall - y : y) * sy;
  float width = node_float(element, "width", 0) * sx,
        height = node_float(element, "height", 0) * sy;
  float low = flip ? y - height : y;
  zx_value bounds =
      zxv_list(zxv_number(x), zxv_number(low), zxv_number(width), zxv_number(height));
  zx_value object = zxv_null(), child;
  int tile = 0;
  if (!u_is_null(child = node_child(element, "polygon"))) {
    zx_value shape = map_made("objects.PolygonMapObject",
                              zxv_list(map_points(child, sx, flip ? -sy : sy)));
    zxv_method2(zxv_method0(shape, "getPolygon"), "setPosition", zxv_number(x),
                zxv_number(y));
    object = shape;
  } else if (!u_is_null(child = node_child(element, "polyline"))) {
    zx_value shape = map_made("objects.PolylineMapObject",
                              zxv_list(map_points(child, sx, flip ? -sy : sy)));
    zxv_method2(zxv_method0(shape, "getPolyline"), "setPosition", zxv_number(x),
                zxv_number(y));
    object = shape;
  } else if (!u_is_null(node_child(element, "ellipse"))) {
    object = map_made("objects.EllipseMapObject", bounds);
  } else if (!u_is_null(node_child(element, "point"))) {
    object =
        map_made("objects.PointMapObject", zxv_list(zxv_number(x), zxv_number(low)));
  } else if (!u_is_null(child = node_child(element, "text"))) {
    object = map_text_object(child, bounds);
  } else {
    zx_value gid = node_text(element, "gid", zxv_null());
    tile = !u_is_null(gid);
    object = tile
                 ? map_tile_object(self, element, gid, x, flip ? y : y - height, sx, sy)
                 : map_made("objects.RectangleMapObject", bounds);
  }
  zx_value properties = zxv_method0(object, "getProperties"),
           rotation = node_text(element, "rotation", zxv_null()),
           type = node_text(element, "type", zxv_null());
  zxv_method1(object, "setName", node_text(element, "name", zxv_null()));
  if (!u_is_null(rotation)) {
    map_put_named(properties, "rotation", zxv_number(map_real(rotation)));
  }
  if (!u_is_null(type)) {
    map_put_named(properties, "type", type);
  }
  int id = node_int(element, "id", 0);
  if (id) {
    map_put_named(properties, "id", zxv_number(id));
  }
  map_put_named(properties, "x", zxv_number(x));
  map_put_named(properties, "y", zxv_number(tile ? y : low));
  map_put_named(properties, "width", zxv_number(width));
  map_put_named(properties, "height", zxv_number(height));
  zxv_method1(object, "setVisible", zxv_boolean(node_flag(element, "visible", 1)));
  map_read_properties(self, properties, node_child(element, "properties"));
  map_class_defaults(self, type, properties);
  zxv_method2(map_need(u_get(self, "_ids")), "put", zxv_number(id), object);
  zxv_method1(objects, "add", object);
}

static void map_add_layer(zx_value self, zx_value layers, zx_value element,
                          zx_value file, zx_value resolver);

static zx_value map_group(zx_value self, zx_value element, zx_value file,
                          zx_value resolver) {
  zx_value group = map_made("MapGroupLayer", zxv_array()),
           layers = zxv_method0(group, "getLayers"), items = zxv_array();
  map_layer_basics(group, element);
  map_add_properties(self, group, element);
  if (!node_is_json(element)) {
    items = node_items(element, NULL);
  } else if (!u_is_null(node_child(element, "layers"))) {
    items = node_items(node_child(element, "layers"), NULL);
  }
  for (int i = 0; i < zxv_length(items); i++) {
    map_add_layer(self, layers, u_at(items, i), file, resolver);
  }
  for (int i = 0; i < zxv_as_number(zxv_method0(layers, "getCount")); i++) {
    zxv_method1(zxv_method1(layers, "get", zxv_number(i)), "setParent", group);
  }
  return group;
}

static zx_value map_tiles(zx_value self, zx_value element) {
  int width = node_int(element, "width", 0), height = node_int(element, "height", 0);
  zx_value layer =
      map_made("tiled.TiledMapTileLayer",
               zxv_list(zxv_number(width), zxv_number(height),
                        u_get(self, "_layerWidth"), u_get(self, "_layerHeight")));
  map_layer_basics(layer, element);
  zx_value ids = map_tile_ids(zxv_null(),
                              zxv_list(element, zxv_number(width), zxv_number(height)));
  if (zxv_length(ids) < width * height) {
    file_fail("ArrayIndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      uint32_t id = (uint32_t)(int32_t)zxv_as_number(u_at(ids, y * width + x));
      zx_value tile = map_tile_at(u_get(self, "_map"), id);
      if (!u_is_null(tile)) {
        zxv_method3(layer, "setCell", zxv_number(x),
                    zxv_number(map_flips(self) ? height - 1 - y : y),
                    map_cell(id, tile));
      }
    }
  }
  map_add_properties(self, layer, element);
  return layer;
}

static zx_value map_picture(zx_value self, zx_value element, zx_value file,
                            zx_value resolver) {
  int json = node_is_json(element);
  float x = node_float(element, json || node_has(element, "offsetx") ? "offsetx" : "x",
                       0),
        y = node_float(element, json || node_has(element, "offsety") ? "offsety" : "y",
                       0);
  if (map_flips(self)) {
    y = (float)u_num(self, "_mapHeight") - y;
  }
  int across = node_int(element, "repeatx", 0) == 1,
      down = node_int(element, "repeaty", 0) == 1;
  zx_value region = zxv_null(), source = zxv_null();
  if (json) {
    source = node_text(element, "image", zxv_string(""));
    source = zxv_length(source) ? source : zxv_null();
  } else if (!u_is_null(node_child(element, "image"))) {
    source = node_text(node_child(element, "image"), "source", zxv_undefined());
  }
  if (!u_is_null(source)) {
    region =
        map_need(map_image(resolver, zxv_method0(map_relative(file, source), "path")));
    y -= (float)zxv_as_number(zxv_method0(region, "getRegionHeight"));
  }
  zx_value layer = map_made("tiled.TiledMapImageLayer",
                            zxv_list(region, zxv_number(x), zxv_number(y),
                                     zxv_boolean(across), zxv_boolean(down)));
  map_layer_basics(layer, element);
  map_add_properties(self, layer, element);
  return layer;
}

static zx_value map_objects_layer(zx_value self, zx_value element, zx_value file) {
  zx_value layer = map_made("MapLayer", zxv_array());
  map_layer_basics(layer, element);
  map_add_properties(self, layer, element);
  zx_value items = node_list(element, "objects", "object");
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value item = u_at(items, i);
    if (node_has(item, "template")) {
      item = map_template(self, item, file);
    }
    map_object(self, zxv_method0(layer, "getObjects"), item, u_num(self, "_mapHeight"));
  }
  return layer;
}

static void map_add_layer(zx_value self, zx_value layers, zx_value element,
                          zx_value file, zx_value resolver) {
  int json = node_is_json(element);
  zx_value type = json ? node_text(element, "type", zxv_string(""))
                       : zxv_method0(element, "getName"),
           layer;
  if (u_is(type, "group")) {
    layer = map_group(self, element, file, resolver);
  } else if (json ? u_is(type, "tilelayer") : u_is(type, "layer")) {
    layer = map_tiles(self, element);
  } else if (u_is(type, "objectgroup")) {
    layer = map_objects_layer(self, element, file);
  } else if (u_is(type, "imagelayer")) {
    layer = map_picture(self, element, file, resolver);
  } else {
    return;
  }
  zxv_method1(layers, "add", layer);
}

/* The parallax of a layer counts on top of that of its groups. */
static void map_parallax(zx_value layers, float x, float y, int nested) {
  for (int i = 0; i < zxv_as_number(zxv_method0(layers, "getCount")); i++) {
    zx_value layer = zxv_method1(layers, "get", zxv_number(i));
    float px = zxv_as_number(zxv_method0(layer, "getParallaxX")) * (nested ? x : 1),
          py = zxv_as_number(zxv_method0(layer, "getParallaxY")) * (nested ? y : 1);
    if (nested) {
      zxv_method1(layer, "setParallaxX", zxv_number(px));
      zxv_method1(layer, "setParallaxY", zxv_number(py));
    }
    if (u_is_function(u_get(layer, "getLayers"))) {
      map_parallax(zxv_method0(layer, "getLayers"), px, py, 1);
    }
  }
}

static zx_value map_tileset(zx_value self, zx_value raw, zx_value file,
                            zx_value resolver);

static zx_value map_load(zx_value self, zx_value file, zx_value params,
                         zx_value resolver) {
  zx_value map = zxv_call0(zxv_import("./contracts.c", "TiledMap")),
           root = map_need(u_get(self, "_root"));
  int given = !file_absent(params), json = node_is_json(root);
  u_set(self, "_map", map);
  u_set(self, "_ids", zxv_call0(zxv_import("./collections.c", "IntMap")));
  u_set(self, "_later", zxv_array());
  u_set(self, "_templates", zxv_object());
  u_set(self, "_sheets", zxv_object());
  u_set(self, "_scaled",
        given ? u_get(params, "convertObjectToTileSpace") : zxv_boolean(0));
  u_set(self, "_flipY", given ? u_get(params, "flipY") : zxv_boolean(1));
  if (given) {
    map_project(self, u_get(params, "projectFilePath"));
  }
  zx_value properties = zxv_method0(map, "getProperties"),
           orientation = node_text(root, "orientation", zxv_null());
  if (!u_is_null(orientation)) {
    map_put_named(properties, "orientation", orientation);
  }
  static const char *const sizes[] = {"width", "height", "tilewidth", "tileheight",
                                      "hexsidelength"};
  int size[5];
  for (int i = 0; i < 5; i++) {
    size[i] = node_int(root, sizes[i], 0);
    map_put_named(properties, sizes[i], zxv_number(size[i]));
  }
  static const char *const words[] = {"staggeraxis", "staggerindex", "backgroundcolor"};
  for (int i = 0; i < 3; i++) {
    zx_value word = node_text(root, words[i], zxv_null());
    if (!u_is_null(word)) {
      map_put_named(properties, words[i], word);
    }
  }
  int tall = size[1] * size[3];
  if (u_is(orientation, "staggered") && size[1] > 1) {
    tall = tall / 2 + size[3] / 2;
  }
  u_number(self, "_tileWidth", size[2]);
  u_number(self, "_tileHeight", size[3]);
  u_number(self, "_mapHeight", tall);
  map_read_properties(self, properties, node_child(root, "properties"));
  zx_value sets = node_list(root, "tilesets", "tileset");
  for (int i = 0; i < zxv_length(sets); i++) {
    zx_value set = map_tileset(self, u_at(sets, i), file, resolver);
    if (!json) {
      zxv_method1(root, "removeChild", u_at(sets, i));
    }
    zxv_method1(zxv_method0(map, "getTileSets"), "addTileSet", set);
  }
  u_set(self, "_layerWidth", zxv_method1(properties, "get", zxv_string("tilewidth")));
  u_set(self, "_layerHeight", zxv_method1(properties, "get", zxv_string("tileheight")));
  zx_value items = json ? node_items(node_child(root, "layers"), NULL)
                        : node_items(root, NULL),
           layers = zxv_method0(map, "getLayers");
  for (int i = 0; i < zxv_length(items); i++) {
    map_add_layer(self, layers, u_at(items, i), file, resolver);
  }
  map_parallax(layers, 1, 1, 0);
  zx_value later = u_get(self, "_later");
  for (int i = 0; i < zxv_length(later); i++) {
    zx_value entry = u_at(later, i);
    map_put(u_at(entry, 0), u_at(entry, 1),
            zxv_method1(u_get(self, "_ids"), "get", u_at(entry, 2)));
  }
  u_set(self, "_later", zxv_null());
  return map;
}
#endif
