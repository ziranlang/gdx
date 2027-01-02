#ifndef GDX_MAP_LOADERS_H
#define GDX_MAP_LOADERS_H
#include "map_tilesets.h"

/* ImageResolver: where the pictures of a map come from. */
#define RESOLVER "com.badlogic.gdx.maps.ImageResolver"

enum { RESOLVE_TEXTURES, RESOLVE_MANAGER, RESOLVE_ATLAS };

static const char *resolver_names[] = {RESOLVER ".DirectImageResolver",
                                       RESOLVER ".AssetManagerImageResolver",
                                       RESOLVER ".TextureAtlasImageResolver"};

static zx_value resolver_image(zx_value binding, zx_value args) {
  zx_value held = u_at(binding, 0), name = u_at(args, 0);
  int kind = u_int(binding, 1);
  map_need(held);
  if (kind == RESOLVE_ATLAS) {
    return zxv_method1(held, "findRegion", name);
  }
  zx_value texture =
      kind == RESOLVE_TEXTURES
          ? zxv_method1(held, "get", name)
          : zxv_method2(held, "get", name, zxv_import("./game.c", "Texture"));
  return zxv_call1(zxv_import("./contracts.c", "TextureRegion"),
                   u_is_undefined(texture) ? zxv_null() : texture);
}

static zx_value resolver_new(zx_value context, zx_value args) {
  int kind = zxv_as_number(context);
  zx_value self = zxv_object();
  u_set(self, "getImage", u_bind(resolver_image, u_at(args, 0), kind, 0));
  gdx_implement(self, RESOLVER);
  return gdx_identify(self, resolver_names[kind]);
}

static zx_value resolver_class(int kind) {
  return gdx_register(zxv_bind(resolver_new, zxv_number(kind)), resolver_names[kind],
                      GDX_MEMBER | GDX_STATIC, NULL);
}

/* AtlasResolver: a map whose tiles are regions of one atlas. The name of a picture
 * layer is a path, of which the last part names the region. */
static zx_value atlas_resolver_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), held = u_get(self, "_held"),
           from = u_get(self, "_name");
  zx_value atlas = u_is_undefined(from)
                       ? held
                       : zxv_method2(map_need(held), "get", from,
                                     zxv_import("./contracts.c", "TextureAtlas"));
  if (!u_int(binding, 1)) {
    return atlas;
  }
  zx_value name = map_need(u_at(args, 0));
  if (zxv_truth(zxv_method1(name, "includes", zxv_string("atlas_imagelayer")))) {
    name = zxv_method1(name, "slice", zxv_number(file_last(name, '/') + 1));
  }
  return zxv_method1(map_need(atlas), "findRegion", name);
}

/* The context says whether the maps are JSON. */
static zx_value atlas_resolver_new(zx_value context, zx_value args) {
  int json = u_int(context, 0), manager = u_int(context, 1);
  zx_value self = zxv_record("_held", u_at(args, 0));
  if (manager) {
    u_set(self, "_name", u_at(args, 1));
  }
  zx_value methods;
  if (gdx_class(self, "atlas_resolver", json, &methods)) {
    gdx_share(methods, "getAtlas", atlas_resolver_call, 0, 0);
    gdx_share(methods, "getImage", atlas_resolver_call, 1, 0);
    gdx_implement(methods, RESOLVER);
    gdx_implement(methods, json ? MAP_TILED "AtlasTmjMapLoader.AtlasResolver"
                                : MAP_TILED "AtlasTmxMapLoader.AtlasResolver");
  }

  char name[128];
  snprintf(name, sizeof name, "%sAtlasTm%sMapLoader.AtlasResolver.%sAtlasResolver",
           MAP_TILED, json ? "j" : "x", manager ? "AssetManager" : "Direct");
  return gdx_identify(self, name);
}

typedef enum {
  MAPS_BASE,
  MAPS_BASE_XML,
  MAPS_BASE_JSON,
  MAPS_XML,
  MAPS_JSON,
  MAPS_ATLAS_XML,
  MAPS_ATLAS_JSON,
  MAPS_ANY
} MapLoaderKind;

static const char *map_loader_names[] = {
    "BaseTiledMapLoader", "BaseTmxMapLoader",  "BaseTmjMapLoader",  "TmxMapLoader",
    "TmjMapLoader",       "AtlasTmxMapLoader", "AtlasTmjMapLoader", "TiledMapLoader"};

static zx_value map_list(void) {
  return zxv_call0(zxv_import("./collections.c", "Array"));
}

static void map_picture_files(zx_value self, zx_value element, zx_value file,
                              zx_value files) {
  zx_value from = file, source = node_text(element, "source", zxv_null());
  if (!u_is_null(source)) {
    from = map_relative(file, source);
    element = map_parse(self, from);
  }
  int json = node_is_json(element);
  zx_value image =
      json ? node_text(element, "image", zxv_null()) : node_child(element, "image");
  if (!u_is_null(image)) {
    image = json ? image : node_text(image, "source", zxv_undefined());
    zxv_append(files, map_relative(from, image));
    return;
  }
  if (json && u_is_null(node_child(element, "tiles"))) {
    return;
  }
  zx_value tiles = node_list(element, "tiles", "tile");
  for (int i = 0; i < zxv_length(tiles); i++) {
    zx_value tile = u_at(tiles, i);
    image = json ? node_text(tile, "image", zxv_undefined())
                 : node_text(node_child(tile, "image"), "source", zxv_undefined());
    zxv_append(files, map_relative(from, image));
  }
}

static void map_layer_files(zx_value layers, zx_value file, zx_value files) {
  if (u_is_null(layers)) {
    return;
  }
  zx_value items = node_items(layers, NULL);
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value layer = u_at(items, i), type = node_text(layer, "type", zxv_string(""));
    if (u_is(type, "group")) {
      map_layer_files(node_child(layer, "layers"), file, files);
    } else if (u_is(type, "imagelayer")) {
      zx_value source = node_text(layer, "image", zxv_null());
      if (!u_is_null(source)) {
        zxv_append(files, map_relative(file, source));
      }
    }
  }
}

/* Every picture that a map without an atlas needs. */
static zx_value map_files(zx_value self, zx_value file) {
  zx_value files = zxv_array(), root = u_get(self, "_root");
  if (node_is_json(root)) {
    zx_value sets = node_items(node_child(root, "tilesets"), NULL);
    for (int i = 0; i < zxv_length(sets); i++) {
      map_picture_files(self, u_at(sets, i), file, files);
    }
    map_layer_files(node_child(root, "layers"), file, files);
    return files;
  }
  static const char *const tags[] = {"tileset", "imagelayer"};
  for (int k = 0; k < 2; k++) {
    zx_value all =
        zxv_method1(root, "getChildrenByNameRecursively", zxv_string(tags[k]));
    for (int i = 0; i < u_num(all, "size"); i++) {
      zx_value element = zxv_method1(all, "get", zxv_number(i));
      if (!k) {
        map_picture_files(self, element, file, files);
        continue;
      }
      zx_value source = node_text(node_child(element, "image"), "source", zxv_null());
      if (!u_is_null(source)) {
        zxv_append(files, map_relative(file, source));
      }
    }
  }
  return files;
}

static zx_value map_atlas_file(zx_value self, zx_value file) {
  zx_value root = u_get(self, "_root"), path = zxv_null(),
           properties = node_child(root, "properties");
  int json = node_is_json(root);
  zx_value items =
      u_is_null(properties) ? zxv_array() : node_items(properties, "property");
  for (int i = 0; i < zxv_length(items) && u_is_null(path); i++) {
    zx_value item = u_at(items, i), missing = json ? zxv_string("") : zxv_undefined(),
             name = node_text(item, "name", missing);
    if (zxv_truth(zxv_method1(name, "startsWith", zxv_string("atlas")))) {
      path = node_text(item, "value", missing);
      break;
    }
  }
  if (u_is_null(path) || (json && !zxv_length(path))) {
    map_fail("The map is missing the 'atlas' property", zxv_string(""), "");
  }
  zx_value atlas = map_relative(file, path);
  if (!zxv_truth(zxv_method0(atlas, "exists"))) {
    map_fail("The 'atlas' file could not be found: '", path, "'");
  }
  return atlas;
}

static zx_value map_needs(zx_value self, zx_value file, zx_value params) {
  zx_value needs = map_list(), type = zxv_import("./assets.c", "AssetDescriptor");
  u_set(self, "_root", map_parse(self, file));
  if (zxv_truth(u_get(self, "_packed"))) {
    zxv_method1(needs, "add",
                zxv_call2(type, map_atlas_file(self, file),
                          zxv_import("./contracts.c", "TextureAtlas")));
    return needs;
  }
  zx_value look = zxv_call0(zxv_import("./records.c", "TextureParameter"));
  if (!file_absent(params)) {
    u_set(look, "genMipMaps", u_get(params, "generateMipMaps"));
    u_set(look, "minFilter", u_get(params, "textureMinFilter"));
    u_set(look, "magFilter", u_get(params, "textureMagFilter"));
  }
  zx_value files = map_files(self, file);
  for (int i = 0; i < zxv_length(files); i++) {
    zxv_method1(
        needs, "add",
        zxv_call3(type, u_at(files, i), zxv_import("./game.c", "Texture"), look));
  }
  return needs;
}

static void map_atlas_look(zx_value self, zx_value params) {
  zx_value textures = u_get(self, "_textures");
  for (int i = 0; i < zxv_length(textures); i++) {
    zxv_method2(u_at(textures, i), "setFilter", u_get(params, "textureMinFilter"),
                u_get(params, "textureMagFilter"));
  }
  u_set(self, "_textures", zxv_array());
}

static zx_value map_open(zx_value self, zx_value name) {
  zx_value file = gdx_invoke(self, "resolve", zxv_list(name));
  u_set(self, "_root", map_parse(self, file));
  return file;
}

static zx_value map_load_file(zx_value self, zx_value name, zx_value params) {
  zx_value file = map_open(self, name);
  if (zxv_truth(u_get(self, "_packed"))) {
    zx_value atlas = zxv_call1(zxv_import("./contracts.c", "TextureAtlas"),
                               map_atlas_file(self, file));
    zx_value source = atlas_resolver_new(
        zxv_list(zxv_number(node_is_json(u_get(self, "_root"))), zxv_number(0)),
        zxv_list(atlas));
    u_set(self, "_atlas", source);
    zx_value map = map_load(self, file, params, source), owned = map_list();
    zxv_method1(owned, "add", atlas);
    zxv_method1(map, "setOwnedResources", owned);
    map_atlas_look(self, map_need(params));
    return map;
  }
  zx_value files = map_files(self, file),
           textures = zxv_call0(zxv_import("./collections.c", "ObjectMap"));
  for (int i = 0; i < zxv_length(files); i++) {
    map_need(params);
    zx_value texture = zxv_call2(zxv_import("./game.c", "Texture"), u_at(files, i),
                                 u_get(params, "generateMipMaps"));
    zxv_method2(texture, "setFilter", u_get(params, "textureMinFilter"),
                u_get(params, "textureMagFilter"));
    zxv_method2(textures, "put", zxv_method0(u_at(files, i), "path"), texture);
  }
  zx_value source = resolver_new(zxv_number(RESOLVE_TEXTURES), zxv_list(textures));
  zx_value map = map_load(self, file, params, source);
  zxv_method1(map, "setOwnedResources",
              zxv_method0(zxv_method0(textures, "values"), "toArray"));
  return map;
}

static zx_value map_load_part(zx_value self, zx_value manager, zx_value file,
                              zx_value params) {
  zx_value source;
  if (zxv_truth(u_get(self, "_packed"))) {
    zx_value atlas = zxv_method0(map_atlas_file(self, file), "path");
    source = atlas_resolver_new(
        zxv_list(zxv_number(node_is_json(u_get(self, "_root"))), zxv_number(1)),
        zxv_list(manager, atlas));
    u_set(self, "_atlas", source);
  } else {
    source = resolver_new(zxv_number(RESOLVE_MANAGER), zxv_list(manager));
  }
  return map_load(self, file, params, source);
}

enum {
  MAPS_NEEDS,
  MAPS_ASYNC,
  MAPS_SYNC,
  MAPS_LOAD,
  MAPS_TILESET_FILE,
  MAPS_TILESET,
  MAPS_IDS
};

static zx_value map_parameters(zx_value given) {
  return u_is_undefined(given) ? zxv_call0(zxv_import("./records.c", "Parameters"))
                               : given;
}

static zx_value map_loader_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case MAPS_NEEDS:
    return map_needs(self, u_at(args, 1), u_at(args, 2));
  case MAPS_ASYNC:
    u_set(self, "_map", map_load_part(self, first, u_at(args, 2), u_at(args, 3)));
    return zxv_undefined();
  case MAPS_SYNC:
    if (zxv_truth(u_get(self, "_packed")) && !file_absent(u_at(args, 3))) {
      map_atlas_look(self, u_at(args, 3));
    }
    return u_get(self, "_map");
  case MAPS_LOAD:
    return map_load_file(self, first, map_parameters(u_at(args, 1)));
  case MAPS_TILESET_FILE: {
    zx_value file = map_open(self, first),
             none = zxv_call0(zxv_import("./collections.c", "ObjectMap"));
    return map_tileset(self, u_get(self, "_root"), file,
                       resolver_new(zxv_number(RESOLVE_TEXTURES), zxv_list(none)));
  }
  case MAPS_TILESET:
    return map_tileset(self, first, u_at(args, 1), u_at(args, 2));
  default:
    return u_get(self, "_ids");
  }
}

/* TiledMapLoader picks the loader that a file needs. */
static zx_value map_pick(zx_value self, zx_value file, int loading) {
  zx_value kind = zxv_method0(zxv_method0(file, "extension"), "toLowerCase");
  int json = u_is(kind, "tmj");
  if (!json && !u_is(kind, "tmx")) {
    if (loading) {
      zx_value name = zxv_concat(kind, zxv_string("' in file: "));
      map_fail("Unsupported map format: '", zxv_concat(name, u_get(self, "_asked")),
               "");
    }
    file_fail("IllegalArgumentException",
              zxv_concat(zxv_string("Unsupported map format: "), kind), zxv_null());
  }
  zx_value plain = u_get(self, json ? "_tmj" : "_tmx"), root = map_parse(plain, file),
           properties = node_child(root, "properties"),
           items =
               u_is_null(properties) ? zxv_array() : node_items(properties, "property");
  for (int i = 0; i < zxv_length(items); i++) {
    if (u_is(node_text(u_at(items, i), "name", zxv_string("")), "atlas")) {
      return u_get(self, json ? "_atlasTmj" : "_atlasTmx");
    }
  }
  return plain;
}

static zx_value map_any_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  zx_value params = u_at(args, op == MAPS_LOAD ? 1 : op == MAPS_NEEDS ? 2 : 3);
  params = map_parameters(u_is_null(params) ? zxv_undefined() : params);
  if (op == MAPS_LOAD) {
    u_set(self, "_asked", first);
    zx_value file = gdx_invoke(self, "resolve", zxv_list(first));
    return map_load_file(map_pick(self, file, 1), first, params);
  }
  zx_value file = u_at(args, op == MAPS_NEEDS ? 1 : 2),
           loader = map_pick(self, file, 0);
  if (op == MAPS_NEEDS) {
    return map_needs(loader, file, params);
  }
  if (op == MAPS_ASYNC) {
    u_set(loader, "_map", map_load_part(loader, first, file, params));
    return zxv_undefined();
  }
  if (zxv_truth(u_get(loader, "_packed"))) {
    map_atlas_look(loader, params);
  }
  return u_get(loader, "_map");
}

static zx_value map_resolver_given(zx_value resolver) {
  return u_is_undefined(resolver)
             ? zxv_call0(zxv_import("./files.c", "InternalFileHandleResolver"))
             : resolver;
}

static zx_value map_loader_new(zx_value context, zx_value args) {
  int kind = zxv_as_number(context);
  zx_value resolver = map_resolver_given(u_at(args, 0)),
           self =
               zxv_call1(zxv_import("./assets.c", "AsynchronousAssetLoader"), resolver);
  int json = kind == MAPS_BASE_JSON || kind == MAPS_JSON || kind == MAPS_ATLAS_JSON;
  int packed = kind == MAPS_ATLAS_XML || kind == MAPS_ATLAS_JSON,
      plain = kind == MAPS_XML || kind == MAPS_JSON;
  static const char *const empty[] = {"_root",      "_map",    "_ids",     "_later",
                                      "_templates", "_sheets", "_classes", "_atlas"};
  for (int i = 0; i < u_count(empty); i++) {
    u_set(self, empty[i], zxv_null());
  }
  u_set(self, "_flipY", zxv_boolean(1));
  u_set(self, "_scaled", zxv_boolean(0));
  u_set(self, "_packed", zxv_boolean(packed));
  u_set(self, "_textures", zxv_array());
  u_set(self, "_reader",
        json ? zxv_call0(zxv_import("./records.c", "JsonReader"))
             : zxv_call0(zxv_import("./records.c", "XmlReader")));
  if (kind == MAPS_ANY) {
    static const char *const names[] = {"_tmx", "_tmj", "_atlasTmx", "_atlasTmj"};
    for (int i = 0; i < 4; i++) {
      u_set(self, names[i],
            map_loader_new(zxv_number(MAPS_XML + i), zxv_list(resolver)));
    }
  }

  const struct {
    const char *name;
    int op, shown;
  } methods[] = {{"getDependencies", MAPS_NEEDS, kind != MAPS_BASE},
                 {"loadAsync", MAPS_ASYNC, kind >= MAPS_XML},
                 {"loadSync", MAPS_SYNC, kind >= MAPS_XML},
                 {"load", MAPS_LOAD, kind >= MAPS_XML},
                 {"loadTileset", MAPS_TILESET_FILE, plain},
                 {"loadTileSet", MAPS_TILESET, kind != MAPS_BASE && kind != MAPS_ANY},
                 {"getIdToObject", MAPS_IDS, kind != MAPS_ANY}};

  for (int i = 0; i < u_count(methods); i++) {
    if (methods[i].shown) {
      u_set(self, methods[i].name,
            u_bind(kind == MAPS_ANY ? map_any_call : map_loader_call, self,
                   methods[i].op, 0));
    }
  }
  char name[96];
  if (kind != MAPS_ANY) {
    gdx_implement(self, MAP_TILED "BaseTiledMapLoader");
    if (kind != MAPS_BASE) {
      gdx_implement(self,
                    json ? MAP_TILED "BaseTmjMapLoader" : MAP_TILED "BaseTmxMapLoader");
    }
  }
  snprintf(name, sizeof name, "%s%s", MAP_TILED, map_loader_names[kind]);
  return gdx_identify(self, name);
}

static zx_value map_loader_class(int kind) {
  int json = kind == MAPS_JSON || kind == MAPS_ATLAS_JSON;
  char name[96];
  snprintf(name, sizeof name, "%s%s", MAP_TILED, map_loader_names[kind]);
  zx_value type =
      gdx_register(zxv_bind(map_loader_new, zxv_number(kind)), name,
                   kind >= MAPS_XML ? GDX_DEFAULT_CTOR : 0,
                   kind == MAPS_BASE || kind == MAPS_ANY
                       ? "com.badlogic.gdx.assets.loaders.AsynchronousAssetLoader"
                   : kind < MAPS_XML ? MAP_TILED "BaseTiledMapLoader"
                   : json            ? MAP_TILED "BaseTmjMapLoader"
                                     : MAP_TILED "BaseTmxMapLoader");
  if (kind == MAPS_BASE) {
    u_set(type, "tiledColorToLibGDXColor", zxv_bind(map_color, zxv_null()));
  } else if (kind != MAPS_ANY) {
    u_set(type, "getTileIds", zxv_bind(map_tile_ids, zxv_null()));
  }
  if (kind == MAPS_ATLAS_XML || kind == MAPS_ATLAS_JSON) {
    for (int i = 0; i < 2; i++) {
      snprintf(name, sizeof name, "%s%s.AtlasResolver.%sAtlasResolver", MAP_TILED,
               map_loader_names[kind], i ? "AssetManager" : "Direct");
      zx_value resolver = gdx_register(
          zxv_bind(atlas_resolver_new, zxv_list(zxv_number(json), zxv_number(i))), name,
          GDX_MEMBER | GDX_STATIC, NULL);
      u_set(type, i ? "AssetManagerAtlasResolver" : "DirectAtlasResolver", resolver);
    }
  }
  return type;
}
#endif
