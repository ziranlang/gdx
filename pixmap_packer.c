#include <stdio.h>
#include <string.h>
#include "long_value.h"
#include "type_registry.h"
#include "value.h"

static zx_value services;

static void packer_fail(const char *name, zx_value message) {
  zxv_throw(
      zxv_record("name", zxv_string(name), "message", message, "cause", zxv_null()));
}

static void contract_error(const char *name) {
  packer_fail(name, zxv_string(name));
}

#include "pack_strategies.h"
#include "pack_splits.h"

static zx_value packer_enum(const char *type, const char *value) {
  zx_value kinds = zxv_import("./contracts.c", "Blending");
  if (strcmp(type, "Blending")) {
    kinds = zxv_import("./contracts.c", "Format");
  }
  return u_get(kinds, value);
}

/* Pages */

static zx_value page_dispose(zx_value binding, zx_value args) {
  zxv_call(u_at(binding, 1), zxv_array());
  gdx_invoke(u_at(binding, 0), "dispose", zxv_array());
  return zxv_undefined();
}

static zx_value page_update(zx_value self, zx_value args) {
  zx_value texture = u_get(self, "_texture"), image = u_get(self, "_image");
  if (!u_is_null(texture)) {
    if (!zxv_truth(u_get(self, "_dirty"))) {
      return zxv_boolean(0);
    }
    zxv_method1(texture, "load", zxv_method0(texture, "getTextureData"));
  } else {
    zx_value no = zxv_boolean(0);
    zx_value data = zxv_invoke_values(zxv_import("./pixmaps.c", "PixmapTextureData"),
                                      zxv_list(image, zxv_method0(image, "getFormat"),
                                               u_at(args, 2), no, zxv_boolean(1)));
    texture = zxv_call1(zxv_import("./game.c", "Texture"), data);
    u_set(texture, "dispose",
          zxv_bind(page_dispose, zxv_list(image, u_get(texture, "dispose"))));
    u_set(self, "_texture", texture);
    zxv_method2(texture, "setFilter", u_at(args, 0), u_at(args, 1));
  }
  u_set(self, "_dirty", zxv_boolean(0));
  return zxv_boolean(1);
}

enum { PAGE_PIXMAP, PAGE_RECTS, PAGE_TEXTURE };

static zx_value page_get(zx_value binding, zx_value args) {
  static const char *const fields[] = {"_image", "_rects", "_texture"};
  return u_get(u_at(binding, 0), fields[u_int(binding, 1)]);
}

static zx_value page_new(zx_value context, zx_value args) {
  zx_value packer = u_at(args, 0), self = zxv_object();
  zx_value image =
      zxv_call3(zxv_import("./pixmaps.c", "Pixmap"), u_get(packer, "_width"),
                u_get(packer, "_height"), u_get(packer, "_format"));
  zxv_method1(image, "setBlending", packer_enum("Blending", "None"));
  zxv_method1(image, "setColor", zxv_method0(packer, "getTransparentColor"));
  zxv_method0(image, "fill");
  u_set(self, "_image", image);
  u_set(self, "_texture", zxv_null());
  u_set(self, "_dirty", zxv_boolean(0));
  u_set(self, "_rects", zxv_call0(zxv_import("./collections.c", "OrderedMap")));
  u_set(self, "_added", zxv_call0(zxv_import("./collections.c", "Array")));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"getPixmap", "getRects", "getTexture"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], page_get, i, 0);
    }
    gdx_share_self(methods, "updateTexture", page_update);
    gdx_identify(methods, PACKER_NAME ".Page");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value packer_page(zx_value packer) {
  return page_new(zxv_null(), zxv_list(packer));
}

/* The place of one image */

static zx_value rect_get(zx_value binding, zx_value args) {
  static const char *const fields[] = {"x", "y", "width", "height"};
  return u_get(u_get(u_at(binding, 0), "bounds"), fields[u_int(binding, 1)]);
}

static zx_value rect_new(int width, int height, int left, int top, int full_width,
                         int full_height) {
  zx_value none = zxv_null(), zero = zxv_number(0);
  zx_value self = zxv_record("page", none, "splits", none, "pads", none);
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"getX", "getY", "getWidth", "getHeight"};
    gdx_share_number(methods, "offsetX", 1);
    gdx_share_number(methods, "offsetY", 1);
    gdx_share_number(methods, "originalWidth", 1);
    gdx_share_number(methods, "originalHeight", 1);
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], rect_get, i, 0);
    }
    gdx_identify(methods, PACKER_NAME ".PixmapPackerRectangle");
  }
  zxv_set_prototype(self, methods);
  zxv_set(self, zxv_string("offsetX"), gdx_field_number(zxv_number(left), 1));
  zxv_set(self, zxv_string("offsetY"), gdx_field_number(zxv_number(top), 1));
  zxv_set(self, zxv_string("originalWidth"),
          gdx_field_number(zxv_number(full_width), 1));
  zxv_set(self, zxv_string("originalHeight"),
          gdx_field_number(zxv_number(full_height), 1));
  u_set(self, "bounds",
        zxv_invoke_values(zxv_import("./records.c", "Bounds"),
                          zxv_list(zero, zero, zxv_number(width), zxv_number(height))));

  return self;
}

static zx_value rect_find(zx_value self, zx_value name, int *index) {
  zx_value pages = u_get(self, "_pages");
  for (int i = 0; i < packer_size(pages); i++) {
    zx_value rects = u_get(packer_item(pages, i), "_rects");
    zx_value rect = zxv_method1(rects, "get", name);
    if (!u_is_null(rect) && !u_is_undefined(rect)) {
      *index = i;
      return rect;
    }
  }
  *index = -1;
  return zxv_null();
}

/* Packing */

static zx_value pack_part(zx_value image, int x, int y, int width, int height) {
  zx_value part = zxv_call3(zxv_import("./pixmaps.c", "Pixmap"), zxv_number(width),
                            zxv_number(height), zxv_method0(image, "getFormat"));
  zx_value zero = zxv_number(0);
  zxv_method1(part, "setBlending", packer_enum("Blending", "None"));
  gdx_invoke(part, "drawPixmap",
             zxv_list(image, zero, zero, zxv_number(x), zxv_number(y),
                      zxv_number(width), zxv_number(height)));
  return part;
}

/* Is there a visible pixel on this line, between the two ends? */
static int pack_visible(zx_value image, int line, int across, int from, int to,
                        int threshold) {
  for (int i = from; i < to; i++) {
    int32_t pixel = (int32_t)zxv_as_number(zxv_method2(image, "getPixel",
                                                       zxv_number(across ? i : line),
                                                       zxv_number(across ? line : i)));
    if ((pixel & 255) > threshold) {
      return 1;
    }
  }
  return 0;
}

/* The image without the empty space around it. */
static zx_value pack_strip(zx_value self, zx_value image, zx_value *part) {
  int width = packer_measure(image, 0), height = packer_measure(image, 1);
  int top = 0, bottom = height, left = 0, right = width, threshold = 0;
  if (zxv_truth(u_get(self, "_stripY"))) {
    while (top < height && !pack_visible(image, top, 1, 0, width, threshold)) {
      top++;
    }
    while (bottom > top && !pack_visible(image, bottom - 1, 1, 0, width, threshold)) {
      bottom--;
    }
  }
  if (zxv_truth(u_get(self, "_stripX"))) {
    while (left < width && !pack_visible(image, left, 0, top, bottom, threshold)) {
      left++;
    }
    while (right > left && !pack_visible(image, right - 1, 0, top, bottom, threshold)) {
      right--;
    }
  }
  *part = pack_part(image, left, top, right - left, bottom - top);
  return rect_new(right - left, bottom - top, left, top, width, height);
}

/* The name of a .9 image without everything after its first dot. */
static zx_value pack_first_word(zx_value name) {
  int dot = 0;
  while (zxv_char_code(name, dot) != '.') {
    dot++;
  }
  return zxv_units(name, 0, dot);
}

static int pack_is_patch(zx_value name) {
  int n = u_is_null(name) ? 0 : (int)zxv_length(name);
  return n >= 2 && u_is(zxv_units(name, n - 2, n), ".9");
}

static void pack_edge(zx_value target, zx_value image, const int *from, const int *to) {
  zx_value args = zxv_list(image);
  for (int i = 0; i < 4; i++) {
    u_push(args, zxv_number(from[i]));
  }
  for (int i = 0; i < 4; i++) {
    u_push(args, zxv_number(to[i]));
  }
  gdx_invoke(target, "drawPixmap", args);
}

/* The outer pixels once more around the image, against bleeding of its neighbors. */
static void pack_border(zx_value target, zx_value image, int x, int y, int width,
                        int height) {
  int w = packer_measure(image, 0), h = packer_measure(image, 1);
  const int from[][4] = {{0, 0, 1, 1},         {w - 1, 0, 1, 1}, {0, h - 1, 1, 1},
                         {w - 1, h - 1, 1, 1}, {0, 0, w, 1},     {0, h - 1, w, 1},
                         {0, 0, 1, h},         {w - 1, 0, 1, h}};
  const int to[][4] = {{x - 1, y - 1, 1, 1},      {x + width, y - 1, 1, 1},
                       {x - 1, y + height, 1, 1}, {x + width, y + height, 1, 1},
                       {x, y - 1, width, 1},      {x, y + height, width, 1},
                       {x - 1, y, 1, height},     {x + width, y, 1, height}};
  for (int i = 0; i < 8; i++) {
    pack_edge(target, image, from[i], to[i]);
  }
}

static void pack_draw(zx_value self, zx_value page, zx_value image, zx_value rect) {
  zx_value x = zxv_method0(rect, "getX"), y = zxv_method0(rect, "getY"),
           width = zxv_method0(rect, "getWidth"),
           height = zxv_method0(rect, "getHeight");
  zx_value texture = u_get(page, "_texture"), target = u_get(page, "_image");
  int border = zxv_truth(u_get(self, "_border"));
  if (zxv_truth(u_get(self, "_toTexture")) && !border && !u_is_null(texture) &&
      !zxv_truth(u_get(page, "_dirty"))) {
    zxv_method0(texture, "bind");
    gdx_invoke(u_get(services, "gl"), "glTexSubImage2D",
               zxv_list(u_get(texture, "glTarget"), zxv_number(0), x, y, width, height,
                        zxv_method0(image, "getGLFormat"),
                        zxv_method0(image, "getGLType"),
                        zxv_method0(image, "getPixels")));
  } else {
    u_set(page, "_dirty", zxv_boolean(1));
  }
  zxv_method3(target, "drawPixmap", image, x, y);
  if (border) {
    pack_border(target, image, zxv_as_number(x), zxv_as_number(y), zxv_as_number(width),
                zxv_as_number(height));
  }
}

static zx_value packer_pack(zx_value self, zx_value args) {
  int named = gdx_count(args) > 1, index;
  zx_value name = named ? u_at(args, 0) : zxv_null(), image = u_at(args, named);
  zx_value part = zxv_null(), rect;
  if (zxv_truth(u_get(self, "_disposed"))) {
    return zxv_null();
  }
  if (!u_is_null(name) && !u_is_null(rect_find(self, name, &index))) {
    packer_fail(
        "GdxRuntimeException",
        zxv_concat(zxv_string("Pixmap has already been packed with name: "), name));
  }
  if (pack_is_patch(name)) {
    int width = packer_measure(image, 0) - 2, height = packer_measure(image, 1) - 2;
    rect = rect_new(width, height, 0, 0, width, height);
    u_set(rect, "splits", pack_splits(image));
    u_set(rect, "pads", pack_pads(image, u_get(rect, "splits")));
    part = pack_part(image, 1, 1, width, height);
    name = pack_first_word(name);
  } else if (zxv_truth(u_get(self, "_stripX")) || zxv_truth(u_get(self, "_stripY"))) {
    rect = pack_strip(self, image, &part);
  } else {
    int width = packer_measure(image, 0), height = packer_measure(image, 1);
    rect = rect_new(width, height, 0, 0, width, height);
  }
  if (!u_is_null(part)) {
    image = part;
  }
  zx_value bounds = u_get(rect, "bounds");
  if (u_num(bounds, "width") > u_num(self, "_width") ||
      u_num(bounds, "height") > u_num(self, "_height")) {
    packer_fail("GdxRuntimeException",
                u_is_null(name)
                    ? zxv_string("Page size too small for pixmap.")
                    : zxv_concat(zxv_string("Page size too small for pixmap: "), name));
  }
  zx_value page =
      gdx_invoke(u_get(self, "_strategy"), "pack", zxv_list(self, name, bounds));
  if (!u_is_null(name)) {
    zxv_method2(u_get(page, "_rects"), "put", name, rect);
    zxv_method1(u_get(page, "_added"), "add", name);
  }
  pack_draw(self, page, image, rect);
  if (!u_is_null(part)) {
    zxv_method0(part, "dispose");
  }
  u_set(rect, "page", page);
  return rect;
}

/* Atlases. A name such as run_12 is picture 12 of run. */

static zx_value pack_index(zx_value name, int *index) {
  int n = zxv_length(name), at = n;
  double value = 0;
  while (at > 0 && zxv_char_code(name, at - 1) >= '0' &&
         zxv_char_code(name, at - 1) <= '9') {
    at--;
  }
  *index = -1;
  if (at == n || at < 2 || zxv_char_code(name, at - 1) != '_') {
    return name;
  }
  for (int i = 0; i < at - 1; i++) {
    int unit = zxv_char_code(name, i);
    if (unit == '\n' || unit == '\r' || unit == 0x85 || unit == 0x2028 ||
        unit == 0x2029) {
      return name;
    }
  }
  for (int i = at; i < n; i++) {
    value = value * 10 + zxv_char_code(name, i) - '0';
  }
  if (value > INT32_MAX) {
    zx_value digits = zxv_concat(zxv_units(name, at, n), zxv_string("\""));
    packer_fail("NumberFormatException",
                zxv_concat(zxv_string("For input string: \""), digits));
  }
  *index = (int)value;
  return zxv_units(name, 0, at - 1);
}

static zx_value pack_region(zx_value page, zx_value name, int indexed) {
  zx_value rect = zxv_method1(u_get(page, "_rects"), "get", name);
  zx_value region = zxv_invoke_values(
      zxv_import("./contracts.c", "AtlasRegion"),
      zxv_list(u_get(page, "_texture"), zxv_method0(rect, "getX"),
               zxv_method0(rect, "getY"), zxv_method0(rect, "getWidth"),
               zxv_method0(rect, "getHeight")));
  int index = -1;
  if (!u_is_null(u_get(rect, "splits"))) {
    u_set(region, "names", zxv_list(zxv_string("split"), zxv_string("pad")));
    u_set(region, "values", zxv_list(u_get(rect, "splits"), u_get(rect, "pads")));
  }
  u_set(region, "name", indexed ? pack_index(name, &index) : name);
  u_number(region, "index", index);
  u_number(region, "offsetX", u_num(rect, "offsetX"));
  u_number(region, "offsetY",
           u_num(rect, "originalHeight") -
               zxv_as_number(zxv_method0(rect, "getHeight")) - u_num(rect, "offsetY"));
  u_set(region, "originalWidth", u_get(rect, "originalWidth"));
  u_set(region, "originalHeight", u_get(rect, "originalHeight"));
  return region;
}

static void packer_update_pages(zx_value self, zx_value args, int at) {
  zx_value pages = u_get(self, "_pages");
  for (int i = 0; i < packer_size(pages); i++) {
    gdx_invoke(packer_item(pages, i), "updateTexture",
               zxv_list(u_at(args, at), u_at(args, at + 1), u_at(args, at + 2)));
  }
}

static void packer_update_atlas(zx_value self, zx_value args) {
  zx_value atlas = u_at(args, 0), pages = u_get(self, "_pages");
  int indexed = gdx_count(args) < 5 || zxv_truth(u_at(args, 4));
  packer_update_pages(self, args, 1);
  for (int i = 0; i < packer_size(pages); i++) {
    zx_value page = packer_item(pages, i), added = u_get(page, "_added");
    if (!packer_size(added)) {
      continue;
    }
    for (int j = 0; j < packer_size(added); j++) {
      zxv_method1(gdx_invoke(atlas, "getRegions", zxv_array()), "add",
                  pack_region(page, packer_item(added, j), indexed));
    }
    zxv_method0(added, "clear");
    zxv_method1(gdx_invoke(atlas, "getTextures", zxv_array()), "add",
                u_get(page, "_texture"));
  }
}

static void packer_update_regions(zx_value self, zx_value args) {
  zx_value regions = u_at(args, 0), pages = u_get(self, "_pages");
  packer_update_pages(self, args, 1);
  while (packer_size(regions) < packer_size(pages)) {
    zx_value texture = u_get(packer_item(pages, packer_size(regions)), "_texture");
    zxv_method1(regions, "add",
                zxv_call1(zxv_import("./contracts.c", "TextureRegion"), texture));
  }
}

enum {
  PACKER_SORT,
  PACKER_PACK,
  PACKER_PAGES,
  PACKER_RECT,
  PACKER_PAGE,
  PACKER_INDEX,
  PACKER_DISPOSE,
  PACKER_ATLAS,
  PACKER_UPDATE_ATLAS,
  PACKER_UPDATE_REGIONS,
  PACKER_UPDATE_PAGES,
  PACKER_COLOR,
  PACKER_SET_COLOR
};

static zx_value packer_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           pages = u_get(self, "_pages");
  int index;
  switch (u_int(binding, 1)) {
  case PACKER_SORT:
    gdx_invoke(u_get(self, "_strategy"), "sort", args);
    break;
  case PACKER_PACK:
    return packer_pack(self, args);
  case PACKER_PAGES:
    return pages;
  case PACKER_RECT:
    return rect_find(self, first, &index);
  case PACKER_PAGE:
    rect_find(self, first, &index);
    return index < 0 ? zxv_null() : packer_item(pages, index);
  case PACKER_INDEX:
    rect_find(self, first, &index);
    return zxv_number(index);
  case PACKER_DISPOSE:
    for (int i = 0; i < packer_size(pages); i++) {
      zx_value page = packer_item(pages, i);
      if (u_is_null(u_get(page, "_texture"))) {
        zxv_method0(u_get(page, "_image"), "dispose");
      }
    }
    u_set(self, "_disposed", zxv_boolean(1));
    break;
  case PACKER_ATLAS: {
    zx_value atlas = zxv_call0(zxv_import("./contracts.c", "TextureAtlas"));
    gdx_invoke(self, "updateTextureAtlas",
               zxv_list(atlas, first, u_at(args, 1), u_at(args, 2)));
    return atlas;
  }
  case PACKER_UPDATE_ATLAS:
    packer_update_atlas(self, args);
    break;
  case PACKER_UPDATE_REGIONS:
    packer_update_regions(self, args);
    break;
  case PACKER_UPDATE_PAGES:
    packer_update_pages(self, args, 0);
    break;
  case PACKER_COLOR:
    return u_get(self, "_color");
  case PACKER_SET_COLOR:
    zxv_method1(u_get(self, "_color"), "set", first);
    break;
  }
  return zxv_undefined();
}

static const char *packer_fields[] = {"_width",   "_height", "_format",
                                      "_padding", "_border", "_toTexture"};

static zx_value packer_field(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op % 2 == 0) {
    return u_get(self, packer_fields[op / 2]);
  }
  u_set(self, packer_fields[op / 2], u_at(args, 0));
  return zxv_undefined();
}

static zx_value packer_new(zx_value context, zx_value args) {
  int n = gdx_count(args);
  zx_value self = zxv_object(), no = zxv_boolean(0);
  for (int i = 0; i < 5; i++) {
    u_set(self, packer_fields[i], u_at(args, i));
  }
  u_set(self, "_toTexture", no);
  u_set(self, "_disposed", no);
  u_set(self, "_stripX", n > 6 ? u_at(args, 5) : no);
  u_set(self, "_stripY", n > 6 ? u_at(args, 6) : no);
  u_set(self, "_strategy",
        n > 6   ? u_at(args, 7)
        : n > 5 ? u_at(args, 5)
                : pack_new(zxv_number(PACK_GUILLOTINE), zxv_array()));
  zx_value zero = zxv_number(0);
  u_set(self, "_color",
        zxv_invoke_values(zxv_import("./color.c", "Color"),
                          zxv_list(zero, zero, zero, zero)));
  u_set(self, "_pages", zxv_call0(zxv_import("./collections.c", "Array")));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"sort",
                                        "pack",
                                        "getPages",
                                        "getRect",
                                        "getPage",
                                        "getPageIndex",
                                        "dispose",
                                        "generateTextureAtlas",
                                        "updateTextureAtlas",
                                        "updateTextureRegions",
                                        "updatePageTextures",
                                        "getTransparentColor",
                                        "setTransparentColor"};
    static const char *const fields[] = {
        "getPageWidth",       "setPageWidth",     "getPageHeight",
        "setPageHeight",      "getPageFormat",    "setPageFormat",
        "getPadding",         "setPadding",       "getDuplicateBorder",
        "setDuplicateBorder", "getPackToTexture", "setPackToTexture"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], packer_call, i, 0);
    }
    for (int i = 0; i < u_count(fields); i++) {
      gdx_share(methods, fields[i], packer_field, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, PACKER_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* Saving a packer as an atlas file with one picture for every page */

static void save_text(zx_value out, const char *text) {
  zxv_method1(out, "write", zxv_string(text));
}

static void save_pair(zx_value out, const char *key, zx_value first,
                      const char *between, zx_value second) {
  save_text(out, key);
  zxv_method1(out, "write", zxv_to_string(first));
  save_text(out, between);
  zxv_method1(out, "write", zxv_to_string(second));
  save_text(out, "\n");
}

static void save_four(zx_value out, const char *key, zx_value values) {
  char text[96];
  snprintf(text, sizeof text, "  %s: %d, %d, %d, %d\n", key, u_int(values, 0),
           u_int(values, 1), u_int(values, 2), u_int(values, 3));
  save_text(out, text);
}

static void save_rect(zx_value out, zx_value name, zx_value rect, int indexed) {
  char text[64];
  int index = -1;
  zxv_method1(out, "write", indexed ? pack_index(name, &index) : name);
  save_text(out, "\n  rotate: false\n");
  save_pair(out, "  xy: ", zxv_method0(rect, "getX"), ",", zxv_method0(rect, "getY"));
  save_pair(out, "  size: ", zxv_method0(rect, "getWidth"), ",",
            zxv_method0(rect, "getHeight"));
  if (!u_is_null(u_get(rect, "splits"))) {
    save_four(out, "split", u_get(rect, "splits"));
    if (!u_is_null(u_get(rect, "pads"))) {
      save_four(out, "pad", u_get(rect, "pads"));
    }
  }
  save_pair(out, "  orig: ", u_get(rect, "originalWidth"), ", ",
            u_get(rect, "originalHeight"));
  save_pair(out, "  offset: ", u_get(rect, "offsetX"), ", ",
            zxv_number(u_num(rect, "originalHeight") -
                       zxv_as_number(zxv_method0(rect, "getHeight")) -
                       u_num(rect, "offsetY")));
  snprintf(text, sizeof text, "  index: %d\n", index);
  save_text(out, text);
}

static void save_page(zx_value out, zx_value file, zx_value page, zx_value packer,
                      zx_value settings, int number) {
  char suffix[24];
  zx_value format = u_get(settings, "format"), image = u_get(page, "_image");
  zx_value files = zxv_import("./pixmaps.c", "PixmapIO"), rects = u_get(page, "_rects");
  snprintf(suffix, sizeof suffix, "_%d", number);
  zx_value name = zxv_concat(
      zxv_concat(zxv_method0(file, "nameWithoutExtension"), zxv_string(suffix)),
      gdx_invoke(format, "getExtension", zxv_array()));
  zx_value target = zxv_method1(file, "sibling", name);
  if (u_is(gdx_invoke(format, "name", zxv_array()), "CIM")) {
    zxv_method2(files, "writeCIM", target, image);
  } else {
    zxv_method2(files, "writePNG", target, image);
  }
  save_text(out, "\n");
  zxv_method1(out, "write", zxv_method0(target, "name"));
  save_text(out, "\n");
  save_pair(out, "size: ", zxv_method0(image, "getWidth"), ",",
            zxv_method0(image, "getHeight"));
  save_text(out, "format: ");
  zxv_method1(out, "write", gdx_invoke(u_get(packer, "_format"), "name", zxv_array()));
  save_text(out, "\n");
  save_pair(out,
            "filter: ", gdx_invoke(u_get(settings, "minFilter"), "name", zxv_array()),
            ",", gdx_invoke(u_get(settings, "magFilter"), "name", zxv_array()));
  save_text(out, "repeat: none\n");
  zx_value names = zxv_method0(rects, "orderedKeys");
  for (int i = 0; i < packer_size(names); i++) {
    zx_value key = packer_item(names, i);
    save_rect(out, key, zxv_method1(rects, "get", key),
              zxv_truth(u_get(settings, "useIndexes")));
  }
}

static zx_value save_call(zx_value self, zx_value args) {
  zx_value file = u_at(args, 0), packer = u_at(args, 1),
           pages = u_get(packer, "_pages");
  if (gdx_count(args) < 3) {
    return gdx_invoke(
        self, "save",
        zxv_list(file, packer, zxv_call0(zxv_import("./records.c", "SaveParameters"))));
  }
  zx_value out = zxv_method1(file, "writer", zxv_boolean(0));
  int number = 0;
  for (int i = 0; i < packer_size(pages); i++) {
    zx_value page = packer_item(pages, i);
    if (packer_size(u_get(page, "_rects"))) {
      save_page(out, file, page, packer, u_at(args, 2), ++number);
    }
  }
  zxv_method0(out, "close");
  return zxv_undefined();
}

#define PACKER_IO "com.badlogic.gdx.graphics.g2d.PixmapPackerIO"

static zx_value save_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "save", save_call);
    gdx_identify(methods, PACKER_IO);
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* Many small images on a few large pages, while the program runs. */
static void zx_module_init(void) {
  zxv_type_source("import type { GdxArray, OrderedMap } from \"./collections.c\";\n"
                  "import type { Format, TextureFilter, TextureAtlas, TextureRegion "
                  "} from \"./contracts.c\";\n"
                  "import type { Color } from \"./color.c\";\n"
                  "import type { Bounds, SaveParameters } from \"./records.c\";\n"
                  "import type { FileHandle } from \"./files.c\";\n"
                  "import type { Texture } from \"./game.c\";\n"
                  "import type { Pixmap } from \"./pixmaps.c\";\n"
                  "/** Where an image ended up. offsetX and offsetY count the empty "
                  "pixels that were cut off. */\n"
                  "export interface PixmapPackerRectangle { page: Page; "
                  "splits: number[]; pads: number[]; offsetX: number; offsetY: "
                  "number; originalWidth: number; originalHeight: number; bounds: "
                  "Bounds; getX(): number; getY(): number; getWidth(): number; "
                  "getHeight(): number; }\n"
                  "export declare const PixmapPackerRectangle: object;\n"
                  "export interface Page { getPixmap(): Pixmap; "
                  "getRects(): OrderedMap<string, PixmapPackerRectangle>; "
                  "getTexture(): Texture; updateTexture(minFilter: TextureFilter, "
                  "magFilter: TextureFilter, useMipMaps: boolean): boolean; }\n"
                  "export declare const Page: { new(packer: "
                  "PixmapPacker): Page; };\n"
                  "export interface PackStrategy { sort(images: GdxArray<Pixmap>): "
                  "void; pack(packer: PixmapPacker, name: string | null, bounds: "
                  "Bounds): Page; }\n"
                  "export declare const PackStrategy: object;\n"
                  "export interface GuillotineStrategy extends PackStrategy {}\n"
                  "/** Fills the last page well. */\n"
                  "export declare const GuillotineStrategy: { new(): "
                  "GuillotineStrategy; };\n"
                  "export interface SkylineStrategy extends PackStrategy {}\n"
                  "/** Puts images in rows. It is fast, and good for images of about "
                  "the same height. */\n"
                  "export declare const SkylineStrategy: { new(): SkylineStrategy; };\n"
                  "export interface PixmapPacker { sort(images: GdxArray<Pixmap>): "
                  "void; pack(image: Pixmap): PixmapPackerRectangle; pack(name: "
                  "string | null, image: Pixmap): PixmapPackerRectangle; getPages(): "
                  "GdxArray<Page>; getRect(name: string): "
                  "PixmapPackerRectangle; getPage(name: string): Page; "
                  "getPageIndex(name: string): number; dispose(): void; "
                  "generateTextureAtlas(minFilter: TextureFilter, magFilter: "
                  "TextureFilter, useMipMaps: boolean): TextureAtlas; "
                  "updateTextureAtlas(atlas: TextureAtlas, minFilter: TextureFilter, "
                  "magFilter: TextureFilter, useMipMaps: boolean, useIndexes?: "
                  "boolean): void; updateTextureRegions(regions: "
                  "GdxArray<TextureRegion>, minFilter: TextureFilter, magFilter: "
                  "TextureFilter, useMipMaps: boolean): void; "
                  "updatePageTextures(minFilter: TextureFilter, magFilter: "
                  "TextureFilter, useMipMaps: boolean): void; getPageWidth(): "
                  "number; setPageWidth(pageWidth: number): void; getPageHeight(): "
                  "number; setPageHeight(pageHeight: number): void; getPageFormat(): "
                  "Format; setPageFormat(pageFormat: Format): void; getPadding(): "
                  "number; setPadding(padding: number): void; getDuplicateBorder(): "
                  "boolean; setDuplicateBorder(duplicateBorder: boolean): void; "
                  "getPackToTexture(): boolean; setPackToTexture(packToTexture: "
                  "boolean): void; getTransparentColor(): Color; "
                  "setTransparentColor(color: Color): void; }\n"
                  "/** Puts many small images on a few large pages. */\n"
                  "export declare const PixmapPacker: { new(pageWidth: number, "
                  "pageHeight: number, pageFormat: Format, padding: number, "
                  "duplicateBorder: boolean): PixmapPacker; new(pageWidth: number, "
                  "pageHeight: number, pageFormat: Format, padding: number, "
                  "duplicateBorder: boolean, packStrategy: PackStrategy): "
                  "PixmapPacker; new(pageWidth: number, pageHeight: number, "
                  "pageFormat: Format, padding: number, duplicateBorder: boolean, "
                  "stripWhitespaceX: boolean, stripWhitespaceY: boolean, "
                  "packStrategy: PackStrategy): PixmapPacker; };\n"
                  "export interface PixmapPackerIO { save(file: FileHandle, packer: "
                  "PixmapPacker, parameters?: SaveParameters): void; }\n"
                  "export declare const PixmapPackerIO: { new(): PixmapPackerIO; };\n");
  services = zxv_import("./services.c", "services");
  int nested = GDX_MEMBER | GDX_STATIC;
  zxv_export("PixmapPacker",
             gdx_register(zxv_bind(packer_new, zxv_null()), PACKER_NAME, 0, NULL));
  zxv_export("Page", gdx_register(zxv_bind(page_new, zxv_null()), PACKER_NAME ".Page",
                                  nested, NULL));
  zxv_export(
      "PixmapPackerRectangle",
      gdx_register(zxv_object(), PACKER_NAME ".PixmapPackerRectangle", nested, NULL));
  zxv_export("PackStrategy",
             gdx_register(zxv_object(), PACKER_NAME ".PackStrategy", nested, NULL));
  zxv_export("GuillotineStrategy", pack_class(PACK_GUILLOTINE));
  zxv_export("SkylineStrategy", pack_class(PACK_SKYLINE));
  zxv_export("PixmapPackerIO", gdx_register(zxv_bind(save_new, zxv_null()), PACKER_IO,
                                            GDX_DEFAULT_CTOR, NULL));
}
