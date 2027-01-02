#ifndef GDX_GLYPH_RUNS_H
#define GDX_GLYPH_RUNS_H
#include "float_text.h"

#define FONT_DATA_NAME "com.badlogic.gdx.graphics.g2d.BitmapFont.BitmapFontData"
#define GLYPH_LAYOUT_NAME "com.badlogic.gdx.graphics.g2d.GlyphLayout"
#define GLYPH_RUN_NAME GLYPH_LAYOUT_NAME ".GlyphRun"

static void font_error(const char *name, const char *message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", zxv_string(message)));
}

static zx_value font_chars(const char *text) {
  zx_value codes = zxv_array();
  for (int i = 0; text[i]; i++) {
    u_push(codes, zxv_number(text[i]));
  }
  return codes;
}

/* A font and its glyphs use the same sparse, two-level UTF-16 indexing
 * as kerning. Callers can replace individual pages through the public array. */
static zx_value font_glyph(zx_value font, int code, int write, zx_value glyph) {
  zx_value pages = u_get(font, "glyphs");
  int pageIndex = code / GLYPH_PAGE_SIZE, slot = code & (GLYPH_PAGE_SIZE - 1);
  if (pageIndex < 0 || pageIndex >= GLYPH_PAGES) {
    font_error("ArrayIndexOutOfBoundsException", "Invalid glyph page");
  }
  zx_value page = u_at(pages, pageIndex);
  if (u_is_null(page)) {
    if (!write) {
      return zxv_null();
    }
    page = glyph_array(GLYPH_PAGE_SIZE, zxv_null());
    zxv_set(pages, zxv_number(pageIndex), page);
  }
  if (slot >= zxv_length(page)) {
    font_error("ArrayIndexOutOfBoundsException", "Invalid glyph slot");
  }
  if (write) {
    zxv_set(page, zxv_number(slot), glyph);
  }
  return u_at(page, slot);
}

static zx_value font_first(zx_value font) {
  zx_value pages = u_get(font, "glyphs");
  for (int i = 0; i < GLYPH_PAGES; i++) {
    zx_value page = u_at(pages, i);
    if (u_is_null(page)) {
      continue;
    }
    for (int j = 0; j < zxv_length(page); j++) {
      zx_value glyph = u_at(page, j);
      if (!u_is_null(glyph) && u_num(glyph, "width") && u_num(glyph, "height")) {
        return glyph;
      }
    }
  }
  font_error("GdxRuntimeException", "No glyphs found.");
  return zxv_null();
}

static int font_whitespace(int ch) {
  return ch == 10 || ch == 13 || ch == 9 || ch == 32;
}

static int font_break(zx_value font, int ch) {
  zx_value chars = u_get(font, "breakChars");
  if (!u_is_null(chars)) {
    for (int i = 0; i < zxv_length(chars); i++) {
      if (u_int(chars, i) == ch) {
        return 1;
      }
    }
  }
  return 0;
}

static int font_wrap(zx_value font, zx_value glyphs, int start) {
  zx_value list = u_get(glyphs, "items");
  if (start < 1 || start > zxv_length(list)) {
    font_error("ArrayIndexOutOfBoundsException", "Invalid wrap position");
  }
  int i = start - 1;
  for (; i >= 0; i--) {
    zx_value glyph = u_at(list, i);
    if (u_is_null(glyph)) {
      record_null();
    }
    int ch = (uint16_t)u_num(glyph, "id"), space = font_whitespace(ch);
    if (i == start - 1) {
      if (space) {
        return i;
      }
    } else if (i && (space || font_break(font, ch))) {
      return i + 1;
    }
  }
  return 0;
}

static void font_advances(zx_value font, zx_value args) {
  zx_value run = u_at(args, 0), text = u_at(args, 1), previous = u_at(args, 4);
  int start = u_int(args, 2), end = u_int(args, 3);
  if (start == end) {
    return;
  }
  if (u_is_null(run) || u_is_null(text)) {
    record_null();
  }
  if (start < 0 || end > zxv_length(text) || end < start) {
    font_error("IndexOutOfBoundsException", "Invalid text range");
  }
  float scale = u_num(font, "scaleX");
  zx_value glyphs = u_get(run, "glyphs"), advances = u_get(run, "xAdvances");
  zxv_method1(glyphs, "ensureCapacity", zxv_number(end - start));
  zxv_method1(advances, "ensureCapacity", zxv_number(end - start + 1));
  for (int i = start; i < end; i++) {
    int ch = zxv_char_code(text, i);
    if (ch == 13) {
      continue;
    }
    zx_value current = font_glyph(font, ch, 0, zxv_null());
    if (u_is_null(current)) {
      current = u_get(font, "missingGlyph");
    }
    if (u_is_null(current)) {
      continue;
    }
    float delta;
    if (u_is_null(previous)) {
      delta = zxv_truth(u_get(current, "fixedWidth"))
                  ? 0
                  : (0 - (float)u_num(current, "xoffset")) * scale -
                        (float)u_num(font, "padLeft");
    } else {
      int kern = u_value_number(zxv_method1(previous, "getKerning", zxv_number(ch)));
      delta = (float)gdx_i32(u_num(previous, "xadvance") + kern) * scale;
    }
    zxv_method1(glyphs, "add", current);
    zxv_method1(advances, "add", zxv_number(delta));
    previous = current;
    if (ch == '[' && zxv_truth(u_get(font, "markupEnabled")) && i + 1 < end &&
        zxv_char_code(text, i + 1) == '[') {
      i++;
    }
  }
  if (!u_is_null(previous)) {
    float last =
        zxv_truth(u_get(previous, "fixedWidth"))
            ? (float)u_num(previous, "xadvance") * scale
            : (float)gdx_i32(u_num(previous, "width") + u_num(previous, "xoffset")) *
                      scale -
                  (float)u_num(font, "padRight");
    zxv_method1(advances, "add", zxv_number(last));
  }
}

static const char *font_metrics[] = {
    "padLeft",   "padRight", "spaceXadvance", "padTop",  "padBottom", "lineHeight",
    "capHeight", "xHeight",  "ascent",        "descent", "down"};

static void font_scale(zx_value self, zx_value args, int relative) {
  float sx = u_at_number(args, 0),
        sy = zxv_length(args) > 1 ? u_at_number(args, 1) : sx;
  float oldX = u_num(self, "scaleX"), oldY = u_num(self, "scaleY");
  if (relative) {
    sx += oldX;
    sy += oldY;
  }
  if (!sx || !sy) {
    font_error("IllegalArgumentException",
               !sx ? "scaleX cannot be 0." : "scaleY cannot be 0.");
  }
  float dx = sx / oldX, dy = sy / oldY;
  for (int i = 0; i < u_count(font_metrics); i++) {
    const char *key = font_metrics[i];
    u_number(self, key, (float)u_num(self, key) * (i < 3 ? dx : dy));
  }
  u_number(self, "scaleX", sx);
  u_number(self, "scaleY", sy);
}

enum {
  FONT_GET,
  FONT_SET,
  FONT_FIRST,
  FONT_HAS,
  FONT_SPACE,
  FONT_BREAK,
  FONT_WRAP,
  FONT_ADVANCES,
  FONT_SCALE,
  FONT_ADD_SCALE,
  FONT_HEIGHT,
  FONT_PATH,
  FONT_PATHS,
  FONT_FILE
};

static zx_value font_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  switch (op) {
  case FONT_GET:
    return font_glyph(self, (uint16_t)u_int(args, 0), 0, zxv_null());
  case FONT_SET:
    font_glyph(self, u_int(args, 0), 1, u_at(args, 1));
    break;
  case FONT_FIRST:
    return font_first(self);
  case FONT_HAS:
    return zxv_boolean(
        !u_is_null(u_get(self, "missingGlyph")) ||
        !u_is_null(font_glyph(self, (uint16_t)u_int(args, 0), 0, zxv_null())));
  case FONT_SPACE:
    return zxv_boolean(font_whitespace((uint16_t)u_int(args, 0)));
  case FONT_BREAK:
    return zxv_boolean(font_break(self, (uint16_t)u_int(args, 0)));
  case FONT_WRAP:
    return zxv_number(font_wrap(self, first, u_int(args, 1)));
  case FONT_ADVANCES:
    font_advances(self, args);
    break;
  case FONT_SCALE:
  case FONT_ADD_SCALE:
    font_scale(self, args, op == FONT_ADD_SCALE);
    break;
  case FONT_HEIGHT: {
    float height = (float)u_value_number(first) * (float)u_num(self, "scaleY");
    u_number(self, "lineHeight", height);
    u_number(self, "down", zxv_truth(u_get(self, "flipped")) ? height : -height);
    break;
  }
  case FONT_PATH: {
    zx_value paths = u_get(self, "imagePaths");
    if (u_is_null(paths)) {
      record_null();
    }
    int i = u_int(args, 0);
    if (i < 0 || i >= zxv_length(paths)) {
      font_error("ArrayIndexOutOfBoundsException", "Invalid image index");
    }
    return u_at(paths, i);
  }
  case FONT_PATHS:
    return u_get(self, "imagePaths");
  case FONT_FILE:
    return u_get(self, "fontFile");
  }
  return zxv_undefined();
}

static zx_value font_identity(zx_value self, const char *prefix) {
  /* The unnamed form is Object.toString, including the nested class separator. */
  static unsigned next = 0;
  if (u_is_undefined(u_get(self, "__gdxIdentityHash"))) {
    u_number(self, "__gdxIdentityHash", ++next);
  }
  unsigned value = (unsigned)u_num(self, "__gdxIdentityHash");
  zx_value digits = zxv_string("");
  do {
    unsigned digit = value & 15;
    digits = zxv_concat(zxv_char(digit < 10 ? '0' + digit : 'a' + digit - 10), digits);
    value >>= 4;
  } while (value);
  return zxv_concat(zxv_string(prefix), digits);
}

static zx_value font_text(zx_value self, zx_value args) {
  zx_value name = u_get(self, "name");
  return u_is_null(name)
             ? font_identity(self,
                             "com.badlogic.gdx.graphics.g2d.BitmapFont$BitmapFontData@")
             : name;
}

static zx_value bitmap_region(zx_value data, zx_value args);

static zx_value font_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  zx_value methods;
  if (gdx_class(self, "font", 0, &methods)) {
    static const char *const names[] = {
        "getGlyph",      "setGlyph",     "getFirstGlyph", "hasGlyph",   "isWhitespace",
        "isBreakChar",   "getWrapIndex", "getGlyphs",     "setScale",   "scale",
        "setLineHeight", "getImagePath", "getImagePaths", "getFontFile"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], font_method, i, 0);
    }
    gdx_share_self(methods, "setGlyphRegion", bitmap_region);
    gdx_share_self(methods, "toString", font_text);
    gdx_identify(methods, FONT_DATA_NAME);
  }

  for (int i = 0; i < u_count(font_metrics); i++) {
    const char *key = font_metrics[i];
    gdx_number_field(self, key, 0,
                     zxv_number(!strcmp(key, "capHeight") || !strcmp(key, "xHeight")));
  }
  static const char *const other[] = {"scaleX",  "scaleY",  "blankLineScale",
                                      "cursorX", "flipped", "markupEnabled"};
  for (int i = 0; i < u_count(other); i++) {
    gdx_number_field(self, other[i], i >= 4 ? 4 : 0, zxv_number(i < 3));
  }
  static const char *const refs[] = {"name", "imagePaths", "fontFile", "missingGlyph",
                                     "breakChars"};
  for (int i = 0; i < u_count(refs); i++) {
    u_set(self, refs[i], zxv_null());
  }
  u_set(self, "glyphs", glyph_array(GLYPH_PAGES, zxv_null()));
  u_set(self, "xChars", font_chars("xeaonsrcumvwz"));
  u_set(self, "capChars", font_chars("MNBDCEFKAGHIJLOPQRSTUVWXYZ"));

  return self;
}

static zx_value glyph_run_reset(zx_value self, zx_value args) {
  zxv_method0(u_get(self, "glyphs"), "clear");
  zxv_method0(u_get(self, "xAdvances"), "clear");
  u_set(self, "wrapState",
        u_get(zxv_import("./contracts.c", "WrapState"), "notWrapped"));
  return zxv_undefined();
}

static zx_value glyph_run_text(zx_value self, zx_value args) {
  zx_value glyphs = u_get(self, "glyphs"), text = zxv_string("");
  for (int i = 0; i < u_num(glyphs, "size"); i++) {
    zx_value glyph = u_at(u_get(glyphs, "items"), i);
    if (u_is_null(glyph)) {
      record_null();
    }
    text = zxv_concat(text, zxv_char((uint16_t)u_num(glyph, "id")));
  }
  static const char *const names[] = {"x", "y", "width"};
  for (int i = 0; i < 3; i++) {
    text = zxv_concat(zxv_concat(text, zxv_string(", ")),
                      gdx_float_text(u_num(self, names[i])));
  }
  zx_value wrap = u_get(self, "wrapState");
  return zxv_concat(zxv_concat(text, zxv_string(", ")),
                    u_is_null(wrap) ? zxv_string("null")
                                    : zxv_method0(wrap, "toString"));
}

static zx_value glyph_run_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  static const char *const names[] = {"x", "y", "width"};
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    for (int i = 0; i < 3; i++) {
      gdx_share_number(methods, names[i], 0);
    }
    gdx_share_self(methods, "reset", glyph_run_reset);
    gdx_share_self(methods, "toString", glyph_run_text);
    gdx_identify(methods, GDX_POOLABLE);
    gdx_identify(methods, GLYPH_RUN_NAME);
  }
  zxv_set_prototype(self, methods);
  for (int i = 0; i < 3; i++) {
    zxv_set(self, zxv_string(names[i]), gdx_field_number(zxv_number(0), 0));
  }
  u_set(self, "wrapState", zxv_null());
  u_set(self, "glyphs", zxv_call0(zxv_import("./collections.c", "Array")));
  u_set(self, "xAdvances", zxv_call0(zxv_import("./arrays.c", "FloatArray")));

  return self;
}

static zx_value glyph_free_runs;

static void glyph_release(zx_value run) {
  zxv_method0(run, "reset");
  u_push(glyph_free_runs, run);
}

static zx_value glyph_layout_reset(zx_value self, zx_value args) {
  zx_value runs = u_get(self, "runs");
  for (int i = 0; i < u_num(runs, "size"); i++) {
    zx_value run = u_at(u_get(runs, "items"), i);
    if (!u_is_null(run)) {
      glyph_release(run);
    }
  }
  zxv_method0(runs, "clear");
  zxv_method0(u_get(self, "colors"), "clear");
  u_number(self, "glyphCount", 0);
  u_number(self, "width", 0);
  u_number(self, "height", 0);
  return zxv_undefined();
}

static zx_value glyph_layout_text(zx_value self, zx_value args) {
  zx_value runs = u_get(self, "runs");
  if (!u_num(runs, "size")) {
    return zxv_string("");
  }
  zx_value text =
      zxv_concat(zxv_concat(gdx_float_text(u_num(self, "width")), zxv_string("x")),
                 gdx_float_text(u_num(self, "height")));
  for (int i = 0; i < u_num(runs, "size"); i++) {
    zx_value run = u_at(u_get(runs, "items"), i);
    text = zxv_concat(zxv_concat(text, zxv_string("\n")), zxv_method0(run, "toString"));
  }
  return text;
}

#include "glyph_layout.h"

static zx_value glyph_layout_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_number(methods, "width", 0);
    gdx_share_number(methods, "height", 0);
    gdx_share_number(methods, "glyphCount", 1);
    gdx_share_self(methods, "reset", glyph_layout_reset);
    gdx_share_self(methods, "toString", glyph_layout_text);
    gdx_share_self(methods, "setText", glyph_set_text);
    gdx_identify(methods, GDX_POOLABLE);
    gdx_identify(methods, GLYPH_LAYOUT_NAME);
  }
  zxv_set_prototype(self, methods);
  zxv_set(self, zxv_string("width"), gdx_field_number(zxv_number(0), 0));
  zxv_set(self, zxv_string("height"), gdx_field_number(zxv_number(0), 0));
  zxv_set(self, zxv_string("glyphCount"), gdx_field_number(zxv_number(0), 1));
  u_set(self, "runs", model_list(1));
  u_set(self, "colors", zxv_call1(zxv_import("./arrays.c", "IntArray"), zxv_number(2)));

  if (zxv_length(args)) {
    glyph_set_text(self, args);
  }

  return self;
}

static zx_value glyph_poolable_class(zx_value type, const char *name, int flags) {
  gdx_register(type, name, flags, NULL);
  u_set(u_get(type, "__gdxClass"), "interfaceName", zxv_string(GDX_POOLABLE));
  return type;
}
#endif
