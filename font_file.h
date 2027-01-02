#ifndef GDX_FONT_FILE_H
#define GDX_FONT_FILE_H
#include "text_lines.h"

/* BitmapFontData.load from libGDX 1.14.2 (Apache-2.0): AngelCode text files. Every
 * problem in a file ends as the same error, which has the one thrown here as its cause.
 */
static void font_bad(const char *text) {
  gdx_raise(text ? "GdxRuntimeException" : "ArrayIndexOutOfBoundsException", text, 0, 0,
            0);
}

static zx_value font_need(zx_value line) {
  if (u_is_null(line)) {
    font_bad("File is empty.");
  }
  return line;
}

static int font_int(zx_value text) {
  return (int)json_integer(text, J_INT);
}

/* Reads a whole number, or gives the other one when the text is something else. */
static int font_try(zx_value text, int from, int other) {
  int n = zxv_length(text), at = from;
  if (at < n) {
    int sign = zxv_char_code(text, at);
    at += sign == '+' || sign == '-';
  }
  double value = 0;
  for (int i = at; i < n; i++) {
    int digit = zxv_char_code(text, i) - '0';
    if (digit < 0 || digit > 9) {
      return other;
    }
    value = value * 10 + digit;
  }
  if (at >= n || value > INT32_MAX) {
    return other;
  }
  return zxv_char_code(text, from) == '-' ? -(int)value : (int)value;
}

/* The words between spaces and equals signs. */
static zx_value font_words(zx_value line) {
  zx_value words = zxv_array();
  int n = zxv_length(line), start = 0;
  for (int i = 0; i <= n; i++) {
    int c = i < n ? zxv_char_code(line, i) : ' ';
    if (c == ' ' || c == '=') {
      if (i > start) {
        u_push(words, text_part(line, start, i));
      }
      start = i + 1;
    }
  }
  return words;
}

static zx_value font_word(zx_value words, int i) {
  if (i >= zxv_length(words)) {
    font_bad(NULL);
  }
  return u_at(words, i);
}

static int font_number(zx_value words, int i) {
  return font_int(font_word(words, i));
}

static float font_real(zx_value words, int i) {
  zx_value text = font_word(words, i);
  double value = 0;
  if (!gdx_parse_real(text, 0, zxv_length(text), 1, &value)) {
    font_bad(NULL);
  }
  return (float)value;
}

static void font_padding(zx_value self, zx_value line) {
  line = text_part(line, text_find(line, "padding=") + 8, zxv_length(line));
  int end = text_find(line, " ");
  if (end < 0) {
    font_bad("Invalid padding.");
  }
  zx_value parts = zxv_method1(text_part(line, 0, end), "split", zxv_string(","));
  static const char *const names[] = {"padTop", "padRight", "padBottom", "padLeft"};
  if (zxv_length(parts) != 4) {
    font_bad("Invalid padding.");
  }
  for (int i = 0; i < 4; i++) {
    u_number(self, names[i], font_int(u_at(parts, i)));
  }
}

/* Line height and base are required. A missing or bad number of pages means one. */
static int font_common(zx_value self, zx_value line, int *pages) {
  zx_value parts = zxv_method1(line, "split", zxv_string(" "));
  int n = zxv_length(parts);
  if (n < 3 || !text_starts(u_at(parts, 1), "lineHeight=") ||
      !text_starts(u_at(parts, 2), "base=")) {
    font_bad("Invalid common header.");
  }
  zx_value height = u_at(parts, 1), base = u_at(parts, 2);
  u_number(self, "lineHeight", font_int(text_part(height, 11, zxv_length(height))));
  *pages = 1;
  if (n >= 6 && text_starts(u_at(parts, 5), "pages=")) {
    int count = font_try(u_at(parts, 5), 6, 1);
    *pages = count > 1 ? count : 1;
  }
  return font_int(text_part(base, 5, zxv_length(base)));
}

static int font_digit(zx_value line, int i) {
  int c = i < zxv_length(line) ? zxv_char_code(line, i) : 0;
  return c >= '0' && c <= '9';
}

static zx_value font_page(zx_value file, zx_value line, int page) {
  int n = zxv_length(line), at = n;
  while (--at >= 0) {
    if (font_digit(line, at + 3) && text_starts(text_part(line, at, n), "id=")) {
      int end = at + 3;
      while (font_digit(line, end)) {
        end++;
      }
      if (font_int(text_part(line, at + 3, end)) != page) {
        font_bad("Page IDs must be indices starting at 0");
      }
      break;
    }
  }
  for (at = n - 1; at >= 0; at--) {
    if (!text_starts(text_part(line, at, n), "file=")) {
      continue;
    }
    int from = at + 5, end;
    from += from < n && zxv_char_code(line, from) == '"';
    for (end = from; end < n && zxv_char_code(line, end) != '"'; end++) {
    }
    if (end > from) {
      zx_value image = zxv_method1(gdx_invoke(file, "parent", zxv_array()), "child",
                                   text_part(line, from, end));
      return zxv_method1(zxv_method1(gdx_invoke(image, "path", zxv_array()), "split",
                                     zxv_string("\\")),
                         "join", zxv_string("/"));
    }
  }
  font_bad("Missing: file");
  return zxv_null();
}

/* Gives the lowest point below the base line that is known so far. */
static float font_char(zx_value self, zx_value line, int flip, float base, float low) {
  zx_value words = font_words(line);
  int code = font_number(words, 2);
  if (code > 0xffff) {
    return low;
  }
  zx_value glyph = record_value(0, zxv_array());
  if (code <= 0) {
    u_set(self, "missingGlyph", glyph);
  } else {
    font_glyph(self, code, 1, glyph);
  }
  u_number(glyph, "id", code);
  static const char *const names[] = {"srcX", "srcY", "width", "height", "xoffset"};
  for (int i = 0; i < u_count(names); i++) {
    u_number(glyph, names[i], font_number(words, 4 + i * 2));
  }
  int offset = font_number(words, 14), height = u_num(glyph, "height");
  u_number(glyph, "yoffset", flip ? offset : -(height + offset));
  u_number(glyph, "xadvance", font_number(words, 16));
  if (zxv_length(words) > 18) {
    u_number(glyph, "page", font_try(u_at(words, 18), 0, 0));
  }
  if (u_num(glyph, "width") > 0 && height > 0) {
    low = fminf(base + (float)u_num(glyph, "yoffset"), low);
  }
  return low;
}

static void font_kerning(zx_value self, zx_value line) {
  zx_value words = font_words(line);
  int first = font_number(words, 2), second = font_number(words, 4);
  if (first < 0 || first > 0xffff || second < 0 || second > 0xffff) {
    return;
  }
  zx_value glyph = font_glyph(self, first, 0, zxv_null());
  int amount = font_number(words, 6);
  if (!u_is_null(glyph)) {
    zxv_method2(glyph, "setKerning", zxv_number(second), zxv_number(amount));
  }
}

static zx_value font_any(zx_value self, const char *chars) {
  zx_value list = u_get(self, chars), glyph = zxv_null();
  for (int i = 0; i < zxv_length(list) && u_is_null(glyph); i++) {
    glyph = font_glyph(self, u_int(list, i), 0, glyph);
  }
  return glyph;
}

static void font_space(zx_value self) {
  zx_value space = font_glyph(self, ' ', 0, zxv_null());
  if (u_is_null(space)) {
    zx_value like = font_glyph(self, 'l', 0, space);
    if (u_is_null(like)) {
      like = font_first(self);
    }
    space = record_value(0, zxv_array());
    u_number(space, "id", ' ');
    u_set(space, "xadvance", u_get(like, "xadvance"));
    font_glyph(self, ' ', 1, space);
  }
  if (!u_num(space, "width")) {
    u_number(space, "width",
             gdx_i32((float)u_num(self, "padLeft") + (float)u_num(space, "xadvance") +
                     (float)u_num(self, "padRight")));
    u_number(space, "xoffset", gdx_i32(-u_num(self, "padLeft")));
  }
  u_set(self, "spaceXadvance", u_get(space, "xadvance"));
}

/* The height of a capital letter, or of the tallest glyph without one. */
static float font_caps(zx_value self) {
  zx_value glyph = font_any(self, "capChars"), pages = u_get(self, "glyphs");
  if (!u_is_null(glyph)) {
    return u_num(glyph, "height");
  }
  float height = u_num(self, "capHeight");
  for (int i = 0; i < zxv_length(pages); i++) {
    zx_value page = u_at(pages, i);
    for (int j = 0; !u_is_null(page) && j < zxv_length(page); j++) {
      glyph = u_at(page, j);
      if (!u_is_null(glyph) && u_num(glyph, "width")) {
        height = fmaxf(height, u_num(glyph, "height"));
      }
    }
  }
  return height;
}

static void font_metrics_line(zx_value self, zx_value line) {
  static const char *const names[] = {"ascent",    "descent",    "down",
                                      "capHeight", "lineHeight", "spaceXadvance",
                                      "xHeight"};
  zx_value words = font_words(line);
  float values[7];
  for (int i = 0; i < 7; i++) {
    values[i] = font_real(words, 2 + i * 2);
  }
  for (int i = 0; i < 7; i++) {
    u_number(self, names[i], values[i]);
  }
}

static zx_value font_read(zx_value context, zx_value none) {
  zx_value self = u_at(context, 0), file = u_at(context, 1), reader = u_at(context, 3);
  int flip = zxv_truth(u_at(context, 2)), pages = 1;
  zx_value paths = zxv_array(), line;
  font_padding(self, font_need(text_next(reader)));
  float base = font_common(self, font_need(text_next(reader)), &pages), low = 0;
  u_set(self, "imagePaths", paths);
  for (int i = 0; i < pages; i++) {
    u_push(paths, font_page(file, font_need(text_next(reader)), i));
  }
  while (line = text_next(reader), !u_is_null(line) &&
                                       !text_starts(line, "kernings ") &&
                                       !text_starts(line, "metrics ")) {
    if (text_starts(line, "char ")) {
      low = font_char(self, line, flip, base, low);
    }
  }
  u_number(self, "descent", low + (float)u_num(self, "padBottom"));
  while (line = text_next(reader), !u_is_null(line) && text_starts(line, "kerning ")) {
    font_kerning(self, line);
  }
  font_space(self);
  zx_value letter = font_any(self, "xChars");
  if (u_is_null(letter)) {
    letter = font_first(self);
  }
  float padding = (float)u_num(self, "padTop") + (float)u_num(self, "padBottom"),
        height = u_num(self, "lineHeight"), caps = font_caps(self) - padding;
  u_number(self, "xHeight", (float)u_num(letter, "height") - padding);
  u_number(self, "capHeight", caps);
  u_number(self, "ascent", flip ? -(base - caps) : base - caps);
  u_number(self, "down", flip ? height : -height);
  if (!u_is_null(line) && text_starts(line, "metrics ")) {
    font_metrics_line(self, line);
  }
  return zxv_undefined();
}

static zx_value font_load(zx_value self, zx_value args) {
  zx_value file = u_at(args, 0);
  if (!u_is_null(u_get(self, "imagePaths"))) {
    font_error("IllegalStateException", "Already loaded.");
  }
  u_set(self, "name", gdx_invoke(file, "nameWithoutExtension", zxv_array()));
  zx_value result = zxv_protect(
      zxv_bind(font_read, zxv_list(self, file, u_at(args, 1), text_reader(file))));
  if (!zxv_truth(u_at(result, 0))) {
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                         zxv_concat(zxv_string("Error loading font file: "),
                                    zxv_method0(file, "toString")),
                         "cause", u_at(result, 1)));
  }
  return zxv_undefined();
}

static zx_value font_from_file(zx_value context, zx_value args) {
  zx_value self = font_new(context, args);
  zx_value methods;
  if (gdx_class(self, "font_from_file", 0, &methods)) {
    gdx_share_self(methods, "load", font_load);
  }

  if (gdx_count(args) > 1) {
    u_set(self, "fontFile", u_at(args, 0));
    u_set(self, "flipped", u_at(args, 1));
    font_load(self, args);
  }
  return self;
}

static zx_value font_texture(zx_value file) {
  return zxv_call1(zxv_import("./contracts.c", "TextureRegion"), load_texture(file));
}

static zx_value font_files(const char *name, zx_value args) {
  return gdx_invoke(u_get(zxv_import("./services.c", "services"), "files"), name, args);
}

static zx_value font_images(zx_value data) {
  zx_value regions = model_list(1), paths = u_get(data, "imagePaths"),
           file = u_get(data, "fontFile");
  if (u_is_null(paths)) {
    font_error("IllegalArgumentException",
               "If no regions are specified, the font data must have an images path.");
  }
  for (int i = 0; i < zxv_length(paths); i++) {
    zx_value path = u_at(paths, i);
    zx_value image =
        u_is_null(file)
            ? font_files("internal", zxv_list(path))
            : font_files("getFileHandle",
                         zxv_list(path, gdx_invoke(file, "type", zxv_array())));
    zxv_method1(regions, "add", font_texture(image));
  }
  return regions;
}

/* Turns the many ways to make a font into data, regions, whole positions and whether
 * the font owns its textures. */
static zx_value font_arguments(zx_value args) {
  int n = gdx_count(args), owned = 0;
  zx_value first = u_at(args, 0), second = u_at(args, 1), flip = zxv_boolean(0),
           regions = zxv_null(), whole = zxv_boolean(1);
  if (!n || zxv_value_type(first) == ZXV_BOOLEAN) {
    flip = n ? first : flip;
    first = font_files("classpath",
                       zxv_list(zxv_string("com/badlogic/gdx/utils/lsans-15.fnt")));
    second = font_files("classpath",
                        zxv_list(zxv_string("com/badlogic/gdx/utils/lsans-15.png")));
  } else if (!is_file_handle(first)) {
    regions = second;
    whole = u_at(args, 2);
  } else if (n > 1 && zxv_value_type(second) == ZXV_BOOLEAN) {
    flip = second;
  } else {
    flip = n > 2 ? u_at(args, 2) : flip;
    whole = n > 3 ? u_at(args, 3) : whole;
    regions = second;
  }
  if (is_file_handle(first)) {
    first = font_from_file(zxv_null(), zxv_list(first, flip));
    if (is_file_handle(second)) {
      regions = font_texture(second);
      owned = 1;
    }
  }
  if (u_is_undefined(regions)) {
    regions = zxv_null();
  }
  if (!u_is_null(regions) && u_is_undefined(u_get(regions, "items"))) {
    zx_value single = regions;
    regions = model_list(1);
    zxv_method1(regions, "add", single);
  }
  if (u_is_null(regions) || !u_num(regions, "size")) {
    regions = font_images(first);
    owned = 1;
  }
  return zxv_list(first, regions, whole, zxv_boolean(owned));
}
#endif
