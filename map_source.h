#ifndef GDX_MAP_SOURCE_H
#define GDX_MAP_SOURCE_H
#include <stdlib.h>
#include <zlib.h>
#include "integer_parse.h"
#include "number_parse.h"
#include "charset_text.h"

/* Tiled writes the same map as XML or as JSON. A node is an element of either. */
#define MAP_TILED "com.badlogic.gdx.maps.tiled."

static void map_fail(const char *before, zx_value name, const char *after) {
  file_fail("GdxRuntimeException",
            zxv_concat(zxv_string(before),
                       zxv_concat(zxv_to_string(name), zxv_string(after))),
            zxv_null());
}

/* A null that a Java program would have used. */
static zx_value map_need(zx_value value) {
  if (file_absent(value)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  return value;
}

static int node_is_json(zx_value node) {
  return !u_is_undefined(u_get(node, "valueType"));
}

static zx_value node_child(zx_value node, const char *name) {
  map_need(node);
  return gdx_invoke(node, node_is_json(node) ? "get" : "getChildByName",
                    zxv_list(zxv_string(name)));
}

static int node_has(zx_value node, const char *name) {
  return zxv_truth(gdx_invoke(node, node_is_json(node) ? "has" : "hasAttribute",
                              zxv_list(zxv_string(name))));
}

/* Without a fallback, the attribute has to be there. */
static zx_value node_ask(zx_value node, const char *xml, const char *json,
                         const char *name, zx_value fallback) {
  map_need(node);
  zx_value args = zxv_list(zxv_string(name));
  if (!u_is_undefined(fallback)) {
    zxv_append(args, fallback);
  }
  return gdx_invoke(node, node_is_json(node) ? json : xml, args);
}

static zx_value node_text(zx_value node, const char *name, zx_value fallback) {
  return node_ask(node, "getAttribute", "getString", name, fallback);
}

static int node_int(zx_value node, const char *name, int fallback) {
  return zxv_as_number(
      node_ask(node, "getIntAttribute", "getInt", name, zxv_number(fallback)));
}

static int node_need_int(zx_value node, const char *name) {
  return zxv_as_number(
      node_ask(node, "getIntAttribute", "getInt", name, zxv_undefined()));
}

static float node_float(zx_value node, const char *name, float fallback) {
  return zxv_as_number(
      node_ask(node, "getFloatAttribute", "getFloat", name, zxv_number(fallback)));
}

/* XML has 1 and 0 where JSON has true and false. */
static int node_flag(zx_value node, const char *name, int fallback) {
  if (node_is_json(node)) {
    return zxv_truth(gdx_invoke(node, "getBoolean",
                                zxv_list(zxv_string(name), zxv_boolean(fallback))));
  }
  return node_int(node, name, fallback) == 1;
}

/* The elements with this tag, or everything in a JSON list. */
static zx_value node_items(zx_value node, const char *tag) {
  zx_value items = zxv_array();
  map_need(node);
  if (node_is_json(node)) {
    for (zx_value child = u_get(node, "child"); !u_is_null(child);
         child = u_get(child, "next")) {
      zxv_append(items, child);
    }
    return items;
  }
  int all = !tag, count = zxv_as_number(zxv_method0(node, "getChildCount"));
  for (int i = 0; i < count; i++) {
    zx_value child = zxv_method1(node, "getChild", zxv_number(i));
    if (all || zxv_equal(zxv_method0(child, "getName"), zxv_string(tag))) {
      zxv_append(items, child);
    }
  }
  return items;
}

/* The list under a key in JSON is the elements with a tag in XML. */
static zx_value node_list(zx_value node, const char *key, const char *tag) {
  return node_is_json(node) ? node_items(node_child(node, key), NULL)
                            : node_items(node, tag);
}

/* String.split: the empty parts at the end are left out. */
static zx_value map_split(zx_value text, const char *by) {
  zx_value parts = zxv_method1(text, "split", zxv_string(by));
  int count = zxv_length(parts);
  if (count == 1) {
    return parts;
  }
  while (count > 0 && !zxv_length(u_at(parts, count - 1))) {
    count--;
  }
  return zxv_method2(parts, "slice", zxv_number(0), zxv_number(count));
}

static void map_bad_number(zx_value text) {
  file_fail("NumberFormatException",
            zxv_concat(zxv_string("For input string: \""),
                       zxv_concat(zxv_to_string(text), zxv_string("\""))),
            zxv_null());
}

static float map_real(zx_value text) {
  double value = 0;
  if (!gdx_parse_real(map_need(text), 0, zxv_length(text), 1, &value)) {
    if (!zxv_length(zxv_method0(text, "trim"))) {
      file_fail("NumberFormatException", zxv_string("empty String"), zxv_null());
    }
    map_bad_number(text);
  }
  return value;
}

/* (int)Long.parseLong(text), which keeps the flip bits of a tile. */
static int32_t map_long(zx_value text) {
  if (u_is_null(text)) {
    file_fail("NumberFormatException", zxv_string("Cannot parse null string: null"),
              zxv_null());
  }
  return gdx_i32(json_integer(text, J_LONG));
}

static int map_int(zx_value text) {
  if (file_absent(text)) {
    file_fail("NumberFormatException", zxv_string("Cannot parse null string: null"),
              zxv_null());
  }
  return json_integer(text, J_INT);
}

static zx_value map_relative(zx_value file, zx_value path) {
  zx_value result = zxv_method0(file, "parent");
  int count = zxv_length(map_need(path));
  for (int start = 0, i = 0; i <= count; i++) {
    int unit = i < count ? zxv_char_code(path, i) : '/';
    if (unit != '/' && unit != '\\') {
      continue;
    }
    if (i > start) {
      zx_value name = zxv_method2(path, "slice", zxv_number(start), zxv_number(i));
      result = zxv_equal(name, zxv_string("..")) ? zxv_method0(result, "parent")
                                                 : zxv_method1(result, "child", name);
    }
    start = i + 1;
  }
  return result;
}

static zx_value map_color(zx_value context, zx_value args) {
  zx_value text = map_need(u_at(args, 0));
  int alpha = zxv_length(text) == 9;
  zx_value color = zxv_method1(text, "slice", zxv_number(alpha ? 3 : 1));
  return zxv_concat(color,
                    alpha ? zxv_method2(text, "slice", zxv_number(1), zxv_number(3))
                          : zxv_string("ff"));
}

static zx_value map_color_value(zx_value text) {
  return zxv_method1(zxv_import("./color.c", "Color"), "valueOf",
                     map_color(zxv_null(), zxv_list(text)));
}

static void map_bad_data(int json, zx_value text) {
  map_fail(json ? "Error Reading TMJ Layer Data" : "Error Reading TMX Layer Data", text,
           "");
}

/* The tile numbers of a compressed layer, four bytes each. */
static uint8_t *map_inflate(zx_value bytes, int gzip, int size, int *length,
                            const char **problem) {
  int count = zxv_length(bytes);
  uint8_t *data = malloc(count + 1), *out = malloc(size + 1);
  for (int i = 0; i < count; i++) {
    data[i] = (uint8_t)(int)zxv_as_number(zxv_get(bytes, zxv_number(i)));
  }
  z_stream stream = {0};
  stream.next_in = data;
  stream.avail_in = count;
  stream.next_out = out;
  stream.avail_out = size;
  int state = inflateInit2(&stream, gzip ? 31 : 15);
  if (gzip && (count < 2 || data[0] != 31 || data[1] != 139)) {
    *problem = "Not in GZIP format";
  } else if (state == Z_OK && size) {
    state = inflate(&stream, Z_SYNC_FLUSH);
    if (stream.avail_out && state != Z_STREAM_END) {
      *problem = state == Z_DATA_ERROR && stream.msg
                     ? stream.msg
                     : "Unexpected end of ZLIB input stream";
    }
  }
  *length = size - (int)stream.avail_out;
  inflateEnd(&stream);
  free(data);
  return out;
}

static zx_value map_packed_ids(zx_value text, zx_value compression, int json,
                               int count) {
  zx_value bytes =
      zxv_method1(zxv_import("./records.c", "Base64Coder"), "decode", map_need(text));
  zx_value ids = zxv_array();
  int packed = !u_is_null(compression) && !(json && !zxv_length(compression));
  int gzip = u_is(compression, "gzip"), length = zxv_length(bytes);
  uint8_t *plain = NULL;
  if (packed && !gzip && !u_is(compression, "zlib")) {
    map_fail("Unrecognised compression (", compression,
             json ? ") for TMJ Layer Data" : ") for TMX Layer Data");
  }
  if (packed) {
    const char *problem = NULL;
    plain = map_inflate(bytes, gzip, count * 4, &length, &problem);
    if (problem) {
      zx_value message =
          zxv_concat(zxv_string(" - IOException: "), zxv_string(problem));
      free(plain);
      map_bad_data(json, message);
    }
  }
  for (int i = 0; i < count; i++) {
    uint32_t id = 0;
    if (i * 4 + 4 > length) {
      free(plain);
      if (length % 4 == 0) {
        file_fail("IndexOutOfBoundsException", zxv_null(), zxv_null());
      }
      map_bad_data(json, zxv_string(": Premature end of tile data"));
    }
    for (int k = 0; k < 4; k++) {
      int at = i * 4 + k;
      uint32_t byte = packed
                          ? plain[at]
                          : (uint8_t)(int)zxv_as_number(zxv_get(bytes, zxv_number(at)));
      id |= byte << (8 * k);
    }
    zxv_append(ids, zxv_number((int32_t)id));
  }
  free(plain);
  return ids;
}

/* getTileIds(element, width, height) */
static zx_value map_tile_ids(zx_value context, zx_value args) {
  zx_value element = map_need(u_at(args, 0));
  int json = node_is_json(element), count = u_int(args, 1) * u_int(args, 2);
  zx_value data = node_child(element, "data"), from = json ? element : data;
  zx_value encoding = node_text(from, "encoding", zxv_null());
  zx_value text = json ? zxv_null() : zxv_method0(data, "getText");
  if (json && (u_is_null(encoding) || !zxv_length(encoding) || u_is(encoding, "csv"))) {
    zx_value ids = zxv_array(), all = zxv_method0(map_need(data), "asIntArray");
    for (int i = 0; i < zxv_length(all); i++) {
      zxv_append(ids, zxv_number(gdx_i32(zxv_as_number(u_at(all, i)))));
    }
    return ids;
  }
  if (u_is_null(encoding)) {
    file_fail("GdxRuntimeException",
              zxv_string("Unsupported encoding (XML) for TMX Layer Data"), zxv_null());
  }
  if (u_is(encoding, "base64")) {
    return map_packed_ids(json ? zxv_method0(map_need(data), "asString") : text,
                          node_text(from, "compression", zxv_null()), json, count);
  }
  if (!u_is(encoding, "csv")) {
    map_fail("Unrecognised encoding (", encoding,
             json ? ") for TMJ Layer Data" : ") for TMX Layer Data");
  }
  zx_value ids = zxv_array(), parts = map_split(map_need(text), ",");
  if (zxv_length(parts) > count) {
    file_fail("ArrayIndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  for (int i = 0; i < count; i++) {
    int given = i < zxv_length(parts);
    zxv_append(ids,
               zxv_number(given ? map_long(zxv_method0(u_at(parts, i), "trim")) : 0));
  }
  return ids;
}
#endif
