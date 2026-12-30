#ifndef GDX_ATLAS_FILE_H
#define GDX_ATLAS_FILE_H
#include "integer_parse.h"
#include "text_lines.h"

/* TextureAtlasData.load from libGDX 1.14.2 (Apache-2.0). Lines keep their earlier
 * values when a later line has fewer of them, as in Java. */
static int atlas_entry(zx_value entry, zx_value line) {
  if (u_is_null(line)) {
    return 0;
  }
  line = text_trim(line);
  int n = zxv_length(line), colon = text_find(line, ":");
  if (colon < 0) {
    return 0;
  }
  zxv_set(entry, zxv_number(0), text_trim(text_part(line, 0, colon)));
  for (int count = 1, from = colon + 1, i = from;; i++) {
    int comma = i < n && zxv_char_code(line, i) == ',';
    if (i >= n || comma) {
      zxv_set(entry, zxv_number(count), text_trim(text_part(line, from, i)));
      if (!comma || count == 4) {
        return count;
      }
      from = i + 1;
      count++;
    }
  }
}

static int atlas_int(zx_value entry, int i) {
  if (!zxv_is_string(u_at(entry, i))) {
    json_error("NumberFormatException");
  }
  return (int)json_integer(u_at(entry, i), J_INT);
}

static void atlas_ints(zx_value object, zx_value entry, const char *const *names,
                       int count) {
  for (int i = 0; i < count; i++) {
    u_number(object, names[i], atlas_int(entry, i + 1));
  }
}

static int atlas_has(zx_value text, int letter) {
  for (int i = 0; i < zxv_length(text); i++) {
    if (zxv_char_code(text, i) == letter) {
      return 1;
    }
  }
  return 0;
}

static void atlas_page_field(zx_value page, zx_value entry) {
  zx_value key = u_at(entry, 0), value = u_at(entry, 1);
  const char *size[] = {"width", "height"};
  zx_value filters = zxv_import("./contracts.c", "TextureFilter"),
           repeat = u_get(zxv_import("./contracts.c", "TextureWrap"), "Repeat");
  if (u_is(key, "size")) {
    atlas_ints(page, entry, size, 2);
  } else if (u_is(key, "format")) {
    u_set(page, "format",
          zxv_method1(zxv_import("./contracts.c", "Format"), "valueOf", value));
  } else if (u_is(key, "filter")) {
    u_set(page, "minFilter", zxv_method1(filters, "valueOf", value));
    u_set(page, "magFilter", zxv_method1(filters, "valueOf", u_at(entry, 2)));
    u_set(page, "useMipMaps", zxv_method0(u_get(page, "minFilter"), "isMipMap"));
  } else if (u_is(key, "repeat")) {
    if (atlas_has(value, 'x')) {
      u_set(page, "uWrap", repeat);
    }
    if (atlas_has(value, 'y')) {
      u_set(page, "vWrap", repeat);
    }
  } else if (u_is(key, "pma")) {
    u_set(page, "pma", zxv_boolean(u_is(value, "true")));
  }
}

static int atlas_region_field(zx_value region, zx_value entry) {
  static const char *const names[] = {"xy",     "size", "bounds",
                                      "offset", "orig", "offsets"};
  static const char *const fields[] = {"left",          "top",           "width",
                                       "height",        "offsetX",       "offsetY",
                                       "originalWidth", "originalHeight"};
  static const int from[] = {0, 2, 0, 4, 6, 4}, count[] = {2, 2, 4, 2, 2, 4};
  zx_value key = u_at(entry, 0), value = u_at(entry, 1);
  for (int i = 0; i < u_count(names); i++) {
    if (u_is(key, names[i])) {
      atlas_ints(region, entry, fields + from[i], count[i]);
      return 1;
    }
  }
  if (u_is(key, "rotate")) {
    if (u_is(value, "true")) {
      u_number(region, "degrees", 90);
    } else if (!u_is(value, "false")) {
      u_number(region, "degrees", atlas_int(entry, 1));
    }
    u_set(region, "rotate", zxv_boolean(u_num(region, "degrees") == 90));
    return 1;
  }
  if (u_is(key, "index")) {
    u_number(region, "index", atlas_int(entry, 1));
    return 1;
  }
  return 0;
}

/* Values of a name that libGDX does not know. Text counts as zero. */
static zx_value atlas_custom(zx_value entry, int count) {
  zx_value values = zxv_array();
  for (int i = 1; i <= count; i++) {
    zx_value text = u_at(entry, i);
    int n = zxv_length(text),
        at = n && (zxv_char_code(text, 0) == '-' || zxv_char_code(text, 0) == '+');
    int whole = n > at;
    double value = 0;
    for (int j = at; j < n; j++) {
      int digit = zxv_char_code(text, j) - '0';
      whole = whole && digit >= 0 && digit <= 9;
      value = value * 10 + digit;
    }
    value = at && zxv_char_code(text, 0) == '-' ? -value : value;
    whole = whole && value >= INT32_MIN && value <= INT32_MAX;
    u_push(values, zxv_number(whole ? value : 0));
  }
  return values;
}

static zx_value atlas_line(zx_value state) {
  zx_value line = text_next(u_get(state, "reader"));
  u_set(state, "line", line);
  return line;
}

static zx_value atlas_read_region(zx_value state, zx_value page, zx_value entry) {
  zx_value region = zxv_call0(zxv_import("./records.c", "Region")), names = zxv_array(),
           values = zxv_array();
  u_set(region, "page", page);
  u_set(region, "name", text_trim(u_get(state, "line")));
  u_set(region, "flip", u_get(state, "flip"));
  for (int count; (count = atlas_entry(entry, atlas_line(state)));) {
    if (!atlas_region_field(region, entry)) {
      u_push(names, u_at(entry, 0));
      u_push(values, atlas_custom(entry, count));
    }
  }
  if (!u_num(region, "originalWidth") && !u_num(region, "originalHeight")) {
    u_set(region, "originalWidth", u_get(region, "width"));
    u_set(region, "originalHeight", u_get(region, "height"));
  }
  if (zxv_length(names)) {
    u_set(region, "names", names);
    u_set(region, "values", values);
  }
  return region;
}

static int atlas_blank(zx_value line) {
  return !zxv_length(text_trim(line));
}

static zx_value atlas_read_all(zx_value state, zx_value none) {
  zx_value data = u_get(state, "data"), entry = zxv_array(), page = zxv_null(),
           pages = zxv_method0(data, "getPages"),
           regions = zxv_method0(data, "getRegions");
  for (int i = 0; i < 5; i++) {
    u_push(entry, zxv_null());
  }
  zx_value line = atlas_line(state);
  while (!u_is_null(line) && atlas_blank(line)) {
    line = atlas_line(state);
  }
  /* A line without a colon ends the header. */
  while (!u_is_null(line) && !atlas_blank(line) && atlas_entry(entry, line)) {
    line = atlas_line(state);
  }
  while (line = u_get(state, "line"), !u_is_null(line)) {
    if (atlas_blank(line)) {
      page = zxv_null();
      atlas_line(state);
    } else if (u_is_null(page)) {
      page = zxv_call0(zxv_import("./records.c", "Page"));
      u_set(page, "name", line);
      u_set(page, "textureFile",
            gdx_invoke(u_get(state, "images"), "child", zxv_list(line)));
      while (atlas_entry(entry, atlas_line(state))) {
        atlas_page_field(page, entry);
      }
      zxv_method1(pages, "add", page);
    } else {
      zxv_method1(regions, "add", atlas_read_region(state, page, entry));
    }
  }
  return zxv_undefined();
}

static zx_value atlas_order(zx_value context, zx_value args) {
  double a = u_num(u_at(args, 0), "index"), b = u_num(u_at(args, 1), "index");
  a = a == -1 ? INT32_MAX : a;
  b = b == -1 ? INT32_MAX : b;
  return zxv_number(gdx_i32(a - b));
}

/* data, atlas file, folder of the images, flip */
static zx_value atlas_read(zx_value context, zx_value args) {
  zx_value data = u_at(args, 0), file = u_at(args, 1), regions;
  zx_value state =
      zxv_record("data", data, "images", u_at(args, 2), "flip", u_at(args, 3), "line",
                 zxv_null(), "reader", text_reader(file));
  zx_value result = zxv_protect(zxv_bind(atlas_read_all, state));
  if (!zxv_truth(u_at(result, 0))) {
    zx_value text = zxv_concat(zxv_string("Error reading texture atlas file: "),
                               zxv_method0(file, "toString")),
             line = u_get(state, "line");
    if (!u_is_null(line)) {
      text = zxv_concat(zxv_concat(text, zxv_string("\nLine: ")), line);
    }
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message", text,
                         "cause", u_at(result, 1)));
  }
  regions = zxv_method0(data, "getRegions");
  for (int i = 0; i < u_num(regions, "size"); i++) {
    if (u_num(zxv_method1(regions, "get", zxv_number(i)), "index") != -1) {
      zxv_method1(regions, "sort",
                  zxv_record("compare", zxv_bind(atlas_order, zxv_null())));
      break;
    }
  }
  return zxv_undefined();
}
#endif
