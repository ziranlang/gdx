#ifndef GDX_PIXMAP_FORMATS_H
#define GDX_PIXMAP_FORMATS_H
#include "value.h"

/* The pixel codes that Pixmap.Format and Gdx2DPixmap share. */
enum { PIXMAP_ENCODE, PIXMAP_DECODE, PIXMAP_LAYOUT, PIXMAP_TYPE };

/* Pixmap.Format declaration order. Both Alpha and Intensity encode as 1. */
static const int pixmap_codes[] = {1, 1, 2, 5, 6, 3, 4};

static zx_value pixmap_convert(zx_value binding, zx_value args) {
  zx_value type = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), raw = u_int(binding, 2);
  static const int layouts[] = {6406, 6410, 6407, 6408, 6407, 6408};
  static const int elements[] = {5121, 5121, 5121, 5121, 33635, 32819};
  int code = 0;
  if (raw || op == PIXMAP_DECODE) {
    code = gdx_i32(u_at_number(args, 0));
  } else if (u_is_object(first) && !u_is_undefined(u_get(first, "__gdxPixmapCode"))) {
    code = u_num(first, "__gdxPixmapCode");
  }
  if (code < 1 || code > u_count(layouts)) {
    const char *prefix = raw                   ? "unknown format: "
                         : op == PIXMAP_DECODE ? "Unknown Gdx2DPixmap Format: "
                                               : "Unknown Format: ";
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                         zxv_concat(zxv_string(prefix), zxv_to_string(first))));
  }
  if (op == PIXMAP_DECODE) {
    for (int i = 0; i < u_count(pixmap_codes); ++i) {
      if (code == pixmap_codes[i]) {
        return u_at(u_get(type, "__values"), i);
      }
    }
  }
  if (op == PIXMAP_ENCODE) {
    return zxv_number(code);
  }
  return zxv_number(op == PIXMAP_LAYOUT ? layouts[code - 1] : elements[code - 1]);
}

static zx_value pixmap_methods(zx_value type, int raw) {
  if (!raw) {
    /* Frontends may marshal an enum value across an object boundary. */
    zx_value values = u_get(type, "__values");
    for (int i = 0; i < u_count(pixmap_codes); ++i) {
      u_number(u_at(values, i), "__gdxPixmapCode", pixmap_codes[i]);
    }
  }
  static const char *const names[] = {"toGdx2DPixmapFormat", "fromGdx2DPixmapFormat",
                                      "toGlFormat", "toGlType"};
  for (int i = raw ? PIXMAP_LAYOUT : PIXMAP_ENCODE; i <= PIXMAP_TYPE; ++i) {
    u_set(type, names[i], u_bind(pixmap_convert, type, i, raw));
  }
  return type;
}
#endif
