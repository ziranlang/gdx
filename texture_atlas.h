#ifndef GDX_TEXTURE_ATLAS_H
#define GDX_TEXTURE_ATLAS_H

#include "atlas_values.h"

#define ATLAS_CLASS "com.badlogic.gdx.graphics.g2d.TextureAtlas"
#define ATLAS_REGION_CLASS ATLAS_CLASS ".AtlasRegion"
#define ATLAS_SPRITE_CLASS ATLAS_CLASS ".AtlasSprite"
#define ATLAS_DATA_CLASS ATLAS_CLASS ".TextureAtlasData"

static float atlas_extent(zx_value region, int vertical) {
  int rotate = zxv_truth(u_get(region, "rotate"));
  return u_num(region, rotate != vertical ? "packedHeight" : "packedWidth");
}

static zx_value atlas_region_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op < 2) {
    return zxv_number(atlas_extent(self, op));
  }
  if (op == 2) {
    return u_get(self, "name");
  }
  region_method(zxv_list(self, zxv_number(REGION_FLIP), zxv_number(0)), args);
  for (int i = 0; i < 2; i++) {
    if (!zxv_truth(u_at(args, i))) {
      continue;
    }
    const char *offset = i ? "offsetY" : "offsetX";
    u_number(self, offset,
             (float)u_num(self, i ? "originalHeight" : "originalWidth") -
                 (float)u_num(self, offset) - atlas_extent(self, i));
  }
  return zxv_undefined();
}

static void atlas_properties(zx_value self, zx_value src) {
  static const char *const fields[] = {
      "name",    "index",  "originalWidth", "originalHeight", "offsetX",
      "offsetY", "rotate", "degrees",       "names",          "values"};
  for (int i = 0; i < u_count(fields); i++) {
    u_set(self, fields[i], u_get(src, fields[i]));
  }
}

static zx_value atlas_region(zx_value args, int copy) {
  zx_value self = region_new(zxv_null(), args), src = u_at(args, 0);
  static const char *const names[] = {"getRotatedPackedWidth", "getRotatedPackedHeight",
                                      "toString", "flip"};
  zx_value methods;
  if (gdx_class(self, "atlas_region", 0, &methods)) {
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], atlas_region_method, i, 0);
    }
    gdx_share_self(methods, "findValue", asset_find);
    gdx_identify(methods, ATLAS_REGION_CLASS);
  }

  static const char *const keys[] = {"offsetX",      "offsetY",       "packedWidth",
                                     "packedHeight", "originalWidth", "originalHeight",
                                     "degrees",      "index",         "rotate"};
  for (int i = 0; i < u_count(keys); i++) {
    int value = i == 7 ? -1 : 0;
    if (i >= 2 && i < 6) {
      value = zxv_length(args) == 5
                  ? u_int(args, 3 + (i & 1))
                  : (int)u_num(src, i & 1 ? "regionHeight" : "regionWidth");
    }
    gdx_number_field(self, keys[i], i < 2 ? 0 : i == 8 ? 4 : 1, zxv_number(value));
  }
  u_set(self, "name", zxv_null());
  u_set(self, "names", zxv_null());
  u_set(self, "values", zxv_null());
  if (copy) {
    atlas_properties(self, src);
    u_set(self, "packedWidth", u_get(src, "packedWidth"));
    u_set(self, "packedHeight", u_get(src, "packedHeight"));
  }

  return self;
}

static zx_value atlas_region_new(zx_value context, zx_value args) {
  return atlas_region(args, zxv_length(args) == 1 &&
                                !u_is_undefined(u_get(u_at(args, 0), "packedWidth")));
}

/* Sprite keeps the packed quad. Its atlas-facing position and origin refer
 * to the untrimmed image; only these overrides convert coordinate spaces. */
static void atlas_edit(zx_value self, int op, zx_value args) {
  sprite_edit(zxv_list(self, zxv_number(op)), args);
}

static void atlas_transform(zx_value self, zx_value region, zx_value args, int rotate,
                            float rx, float ry) {
  float ox = u_num(region, "offsetX"), oy = u_num(region, "offsetY");
  float x = (float)u_num(self, "originX") + ox, y = (float)u_num(self, "originY") + oy;
  if (rotate) {
    sprite_uv(zxv_list(self, zxv_number(6)), args);
    if (zxv_truth(u_at(args, 0))) {
      u_number(region, "offsetX", oy);
      u_number(region, "offsetY",
               (float)u_num(region, "originalHeight") * ry - ox -
                   (float)u_num(region, "packedWidth") * rx);
    } else {
      u_number(region, "offsetX",
               (float)u_num(region, "originalWidth") * rx - oy -
                   (float)u_num(region, "packedHeight") * ry);
      u_number(region, "offsetY", ox);
    }
  } else {
    zx_value flips = zxv_truth(u_get(region, "rotate"))
                         ? zxv_list(u_at(args, 1), u_at(args, 0))
                         : args;
    sprite_uv(zxv_list(self, zxv_number(4)), flips);
    u_set(region, "offsetX", u_get(self, "_baseX"));
    u_set(region, "offsetY", u_get(self, "_baseY"));
    gdx_invoke(region, "flip", args);
    u_set(self, "_baseX", u_get(region, "offsetX"));
    u_set(self, "_baseY", u_get(region, "offsetY"));
    u_number(region, "offsetX", (float)u_num(region, "offsetX") * rx);
    u_number(region, "offsetY", (float)u_num(region, "offsetY") * ry);
  }
  float nx = u_num(region, "offsetX"), ny = u_num(region, "offsetY");
  atlas_edit(self, SPR_MOVE, zxv_list(zxv_number(nx - ox), zxv_number(ny - oy)));
  atlas_edit(self, SPR_ORIGIN, zxv_list(zxv_number(x - nx), zxv_number(y - ny)));
}

enum {
  AS_REGION,
  AS_TEXT,
  AS_X,
  AS_Y,
  AS_OX,
  AS_OY,
  AS_W,
  AS_H,
  AS_RX,
  AS_RY,
  AS_LEFT,
  AS_BOTTOM,
  AS_POS,
  AS_SIZE,
  AS_BOUNDS,
  AS_ORIGIN,
  AS_CENTER,
  AS_FLIP,
  AS_ROTATE
};

static zx_value atlas_sprite_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), region = u_get(self, "_atlasRegion");
  int op = u_int(binding, 1);
  if (op == AS_REGION) {
    return region;
  }
  if (op == AS_TEXT) {
    return u_get(region, "name");
  }
  float ox = u_num(region, "offsetX"), oy = u_num(region, "offsetY"),
        x = (float)u_num(self, "x") - ox, y = (float)u_num(self, "y") - oy;
  float w = u_num(self, "width"), h = u_num(self, "height"),
        ow = u_num(region, "originalWidth"), oh = u_num(region, "originalHeight");
  float pw = atlas_extent(region, 0), ph = atlas_extent(region, 1);
  float rx = w / pw, ry = h / ph;
  float a = u_at_number(args, 0), b = u_at_number(args, 1);
  switch (op) {
  case AS_X:
    return zxv_number(x);
  case AS_Y:
    return zxv_number(y);
  case AS_OX:
    return zxv_number((float)u_num(self, "originX") + ox);
  case AS_OY:
    return zxv_number((float)u_num(self, "originY") + oy);
  case AS_W:
    return zxv_number(rx * ow);
  case AS_H:
    return zxv_number(ry * oh);
  case AS_RX:
    return zxv_number(rx);
  case AS_RY:
    return zxv_number(ry);
  case AS_LEFT:
    atlas_edit(self, SPR_X, zxv_list(zxv_number(a + ox)));
    break;
  case AS_BOTTOM:
    atlas_edit(self, SPR_Y, zxv_list(zxv_number(a + oy)));
    break;
  case AS_POS:
    atlas_edit(self, SPR_POSITION, zxv_list(zxv_number(a + ox), zxv_number(b + oy)));
    break;
  case AS_SIZE:
  case AS_BOUNDS:
    if (op == AS_BOUNDS) {
      x = a;
      y = b;
      a = u_at_number(args, 2);
      b = u_at_number(args, 3);
    }
    rx = a / ow;
    ry = b / oh;
    ox = (float)u_num(self, "_baseX") * rx;
    oy = (float)u_num(self, "_baseY") * ry;
    u_number(region, "offsetX", ox);
    u_number(region, "offsetY", oy);
    atlas_edit(self, SPR_BOUNDS,
               zxv_list(zxv_number(x + ox), zxv_number(y + oy), zxv_number(pw * rx),
                        zxv_number(ph * ry)));
    break;
  case AS_ORIGIN:
  case AS_CENTER:
    if (op == AS_CENTER) {
      a = w / 2;
      b = h / 2;
    }
    atlas_edit(self, SPR_ORIGIN, zxv_list(zxv_number(a - ox), zxv_number(b - oy)));
    break;
  case AS_FLIP:
  case AS_ROTATE:
    atlas_transform(self, region, args, op == AS_ROTATE, rx, ry);
    break;
  }
  return zxv_undefined();
}

static zx_value atlas_sprite_new(zx_value context, zx_value args) {
  zx_value source = u_at(args, 0), self = sprite_new(zxv_null(), args);
  int copy = !u_is_undefined(u_get(source, "_atlasRegion"));
  zx_value region = copy ? u_get(source, "_atlasRegion") : atlas_region(args, 1);
  u_set(self, "_atlasRegion", region);
  u_set(self, "_baseX", u_get(source, copy ? "_baseX" : "offsetX"));
  u_set(self, "_baseY", u_get(source, copy ? "_baseY" : "offsetY"));

  zx_value methods;
  if (gdx_class(self, "atlas_sprite", 0, &methods)) {
    static const char *const names[] = {
        "getAtlasRegion",  "toString",       "getX",      "getY",
        "getOriginX",      "getOriginY",     "getWidth",  "getHeight",
        "getWidthRatio",   "getHeightRatio", "setX",      "setY",
        "setPosition",     "setSize",        "setBounds", "setOrigin",
        "setOriginCenter", "flip",           "rotate90"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], atlas_sprite_method, i, 0);
    }
    gdx_identify(methods, ATLAS_SPRITE_CLASS);
  }

  if (!copy) {
    zxv_method2(self, "setOrigin",
                zxv_number((float)u_num(region, "originalWidth") / 2),
                zxv_number((float)u_num(region, "originalHeight") / 2));
    int rotate = zxv_truth(u_get(region, "rotate"));
    if (rotate) {
      sprite_uv(zxv_list(self, zxv_number(6)), zxv_list(zxv_boolean(1)));
    }
    atlas_edit(self, SPR_BOUNDS,
               zxv_list(u_get(region, "offsetX"), u_get(region, "offsetY"),
                        u_get(source, rotate ? "regionHeight" : "regionWidth"),
                        u_get(source, rotate ? "regionWidth" : "regionHeight")));
  }
  return self;
}

static zx_value atlas_list(void) {
  return zxv_call0(zxv_import("./collections.c", "Array"));
}

static zx_value atlas_list_get(zx_value list, zx_value args) {
  return list;
}

/* ziran/gdx/game reads atlas files and images. */
static zx_value atlas_service(const char *name, zx_value args) {
  zx_value run = u_get(zxv_import("./services.c", "services"), name);
  if (!u_is_function(run)) {
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                         zxv_string("Import ziran/gdx/game to load atlas files.")));
  }
  return zxv_call(run, args);
}

static zx_value atlas_data_read(zx_value self, zx_value args) {
  return atlas_service("readAtlas", zxv_list(self, u_at(args, 0), u_at(args, 1),
                                             zxv_boolean(zxv_truth(u_at(args, 2)))));
}

static zx_value atlas_data_new(zx_value context, zx_value args) {
  zx_value data = zxv_object();
  u_set(data, "getPages", zxv_bind(atlas_list_get, atlas_list()));
  u_set(data, "getRegions", zxv_bind(atlas_list_get, atlas_list()));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "load", atlas_data_read);
    gdx_identify(methods, ATLAS_DATA_CLASS);
  }
  zxv_set_prototype(data, methods);

  if (zxv_length(args)) {
    atlas_data_read(data, args);
  }
  return data;
}

/* The data of an atlas file. The images are in its folder unless told otherwise. */
static zx_value atlas_data_from(zx_value args) {
  zx_value file = u_at(args, 0), second = u_at(args, 1), flip = u_at(args, 2), images;
  if (zxv_is_string(file)) {
    file = gdx_invoke(u_get(zxv_import("./services.c", "services"), "files"),
                      "internal", zxv_list(file));
  }
  if (is_file_handle(second)) {
    images = second;
  } else {
    images = gdx_invoke(file, "parent", zxv_array());
    flip = second;
  }
  return atlas_data_new(zxv_null(), zxv_list(file, images, flip));
}

static void atlas_load(zx_value self, zx_value data) {
  if (u_is_null(data)) {
    contract_error("NullPointerException");
  }
  if (!u_is_function(u_get(data, "getPages"))) {
    contract_error("UnsupportedOperationException");
  }
  zx_value textures = u_get(self, "_textures"), regions = u_get(self, "_regions");
  zx_value pages = zxv_method0(data, "getPages"),
           entries = zxv_method0(data, "getRegions");
  for (int i = 0; i < u_num(pages, "size"); i++) {
    zx_value page = u_at(u_get(pages, "items"), i), texture = u_get(page, "texture");
    if (u_is_null(texture)) {
      texture = atlas_service("loadTexture", zxv_list(u_get(page, "textureFile"),
                                                      u_get(page, "format"),
                                                      u_get(page, "useMipMaps")));
      u_set(page, "texture", texture);
    }
    zxv_method2(texture, "setFilter", u_get(page, "minFilter"),
                u_get(page, "magFilter"));
    zxv_method2(texture, "setWrap", u_get(page, "uWrap"), u_get(page, "vWrap"));
    zxv_method1(textures, "add", texture);
  }
  zxv_method1(regions, "ensureCapacity", u_get(entries, "size"));
  for (int i = 0; i < u_num(entries, "size"); i++) {
    zx_value entry = u_at(u_get(entries, "items"), i), page = u_get(entry, "page");
    if (u_is_null(page)) {
      contract_error("NullPointerException");
    }
    int rotate = zxv_truth(u_get(entry, "rotate"));
    zx_value region = atlas_region(zxv_list(u_get(page, "texture"),
                                            u_get(entry, "left"), u_get(entry, "top"),
                                            u_get(entry, rotate ? "height" : "width"),
                                            u_get(entry, rotate ? "width" : "height")),
                                   0);
    atlas_properties(region, entry);
    if (zxv_truth(u_get(entry, "flip"))) {
      zxv_method2(region, "flip", zxv_boolean(0), zxv_boolean(1));
    }
    zxv_method1(regions, "add", region);
  }
}

static zx_value atlas_make_sprite(zx_value region) {
  if (u_num(region, "originalWidth") != u_num(region, "packedWidth") ||
      u_num(region, "originalHeight") != u_num(region, "packedHeight")) {
    return atlas_sprite_new(zxv_null(), zxv_list(region));
  }
  zx_value sprite = sprite_new(zxv_null(), zxv_list(region));
  if (zxv_truth(u_get(region, "rotate"))) {
    atlas_edit(sprite, SPR_BOUNDS,
               zxv_list(zxv_number(0), zxv_number(0), u_get(region, "regionHeight"),
                        u_get(region, "regionWidth")));
    zxv_method1(sprite, "rotate90", zxv_boolean(1));
  }
  return sprite;
}

static zx_value atlas_patch_values(zx_value values) {
  if (zxv_length(values) < 4) {
    contract_error("ArrayIndexOutOfBoundsException");
  }
  return zxv_method2(values, "slice", zxv_number(0), zxv_number(4));
}

static zx_value atlas_patch(zx_value region) {
  zx_value splits = zxv_method1(region, "findValue", zxv_string("split"));
  if (u_is_null(splits)) {
    zxv_throw(
        zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                   zxv_concat(zxv_string("Region does not have ninepatch splits: "),
                              u_get(region, "name"))));
  }
  zx_value values = atlas_patch_values(splits);
  zx_value patch =
      patch_new(zxv_null(), zxv_list(region, u_at(values, 0), u_at(values, 1),
                                     u_at(values, 2), u_at(values, 3)));
  zx_value pads = zxv_method1(region, "findValue", zxv_string("pad"));
  if (!u_is_null(pads)) {
    gdx_invoke(patch, "setPadding", atlas_patch_values(pads));
  }
  return patch;
}

enum {
  ATLAS_ADD,
  ATLAS_FIND,
  ATLAS_FIND_ALL,
  ATLAS_SPRITE,
  ATLAS_SPRITES,
  ATLAS_PATCH,
  ATLAS_LOAD,
  ATLAS_DISPOSE
};

static zx_value atlas_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), textures = u_get(self, "_textures"),
           regions = u_get(self, "_regions"), name = u_at(args, 0);
  int op = u_int(binding, 1), n = zxv_length(args);
  if (op == ATLAS_LOAD) {
    atlas_load(self, name);
    return zxv_undefined();
  }
  if (op == ATLAS_DISPOSE) {
    zx_value it = zxv_method0(textures, "iterator");
    while (zxv_truth(zxv_method0(it, "hasNext"))) {
      zxv_method0(zxv_method0(it, "next"), "dispose");
    }
    zxv_method1(textures, "clear", zxv_number(0));
    return zxv_undefined();
  }
  if (op == ATLAS_ADD) {
    zx_value source = u_at(args, 1);
    if (u_is_null(source)) {
      contract_error("NullPointerException");
    }
    zxv_method1(textures, "add", n == 2 ? u_get(source, "texture") : source);
    zx_value region = atlas_region(zxv_method1(args, "slice", zxv_number(1)), 0);
    u_set(region, "name", name);
    zxv_method1(regions, "add", region);
    return region;
  }
  int all = op == ATLAS_FIND_ALL || op == ATLAS_SPRITES;
  zx_value result = all ? atlas_list() : zxv_null();
  for (int i = 0; i < u_num(regions, "size"); i++) {
    zx_value region = u_at(u_get(regions, "items"), i);
    if (n == 2 && u_num(region, "index") != u_int(args, 1)) {
      continue;
    }
    if (n && u_is_null(u_get(region, "name"))) {
      contract_error("NullPointerException");
    }
    if (n && !zxv_equal(u_get(region, "name"), name)) {
      continue;
    }
    if (op == ATLAS_PATCH) {
      return atlas_patch(region);
    }
    if (op == ATLAS_FIND) {
      return region;
    }
    zx_value value = op == ATLAS_FIND_ALL ? atlas_region(zxv_list(region), 1)
                                          : atlas_make_sprite(region);
    if (!all) {
      return value;
    }
    zxv_method1(result, "add", value);
  }
  return result;
}

static zx_value atlas_new(zx_value context, zx_value args) {
  zx_value self = zxv_object(),
           textures =
               zxv_call1(zxv_import("./collections.c", "ObjectSet"), zxv_number(4)),
           regions = atlas_list();
  u_set(self, "_textures", textures);
  u_set(self, "_regions", regions);
  u_set(self, "getTextures", zxv_bind(atlas_list_get, textures));
  u_set(self, "getRegions", zxv_bind(atlas_list_get, regions));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"addRegion",    "findRegion",    "findRegions",
                                        "createSprite", "createSprites", "createPatch",
                                        "load",         "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], atlas_method, i, 0);
    }
    gdx_identify(methods, ATLAS_CLASS);
  }
  zxv_set_prototype(self, methods);

  zx_value first = u_at(args, 0);
  if (!u_is_undefined(first)) {
    atlas_load(self, is_file_handle(first) || zxv_is_string(first)
                         ? atlas_data_from(args)
                         : first);
  }
  return self;
}
#endif
