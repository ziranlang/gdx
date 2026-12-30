#ifndef GDX_PIXMAP_OBJECT_H
#define GDX_PIXMAP_OBJECT_H
#include "pixmap_formats.h"
#include "pixmap_draw.h"
#include "pixmap_image.h"

/* Pixmap and the Gdx2DPixmap that it wraps, from libGDX 1.14.2 (Apache-2.0). */
#define PIXMAP_NAME "com.badlogic.gdx.graphics.Pixmap"
#define RAW_PIXMAP_NAME "com.badlogic.gdx.graphics.g2d.Gdx2DPixmap"

static zx_value picture_error;

static void pixmap_fail(const char *name, zx_value message, zx_value cause) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message, "cause", cause));
}

static void pixmap_error(const char *message) {
  pixmap_fail("GdxRuntimeException", zxv_string(message), zxv_null());
}

static zx_value pixmap_buffer(int bytes) {
  zx_value utils = zxv_import("./buffers.c", "BufferUtils");
  return zxv_method1(utils, "newByteBuffer", zxv_number(bytes));
}

static zx_value pixmap_buffer_from(const uint8_t *data, size_t size) {
  zx_value buffer = pixmap_buffer((int)size);
  Raster raster = {(uint8_t *)data, (int)size, 1, PIXELS_ALPHA, 1, 0, 0, 0, 0,
                   (int)size,       1};
  raster_move(buffer, &raster, 1);
  return buffer;
}

static const char *raw_format_name(int format) {
  const char *names[] = {"unknown",  "alpha",  "luminance alpha", "rgb888",
                         "rgba8888", "rgb565", "rgba4444"};
  return names[format >= PIXELS_ALPHA && format <= PIXELS_RGBA4444 ? format : 0];
}

enum {
  RAW_DISPOSE,
  RAW_CLEAR,
  RAW_SET_PIXEL,
  RAW_GET_PIXEL,
  RAW_LINE,
  RAW_RECT,
  RAW_CIRCLE,
  RAW_FILL_RECT,
  RAW_FILL_CIRCLE,
  RAW_FILL_TRIANGLE,
  RAW_PIXMAP,
  RAW_BLEND,
  RAW_SCALE,
  RAW_PIXELS,
  RAW_HEIGHT,
  RAW_WIDTH,
  RAW_FORMAT,
  RAW_GL_INTERNAL,
  RAW_GL_FORMAT,
  RAW_GL_TYPE,
  RAW_FORMAT_NAME
};

static uint32_t raw_color(zx_value args, int index) {
  return (uint32_t)gdx_i32(u_at_number(args, index));
}

/* Open the part of the image that a shape between these places can touch. */
static void raw_open_box(zx_value self, Raster *raster, double x, double y, double x2,
                         double y2) {
  raster_open(self, raster, u_min(x, x2), u_min(y, y2), (x > x2 ? x : x2) + 1,
              (y > y2 ? y : y2) + 1);
}

static void raw_shape(zx_value self, int op, zx_value args) {
  Raster raster;
  int v[6];
  for (int i = 0; i < 6; i++) {
    v[i] = u_is_undefined(u_at(args, i)) ? 0 : gdx_i32(u_at_number(args, i));
  }
  int x = v[0], y = v[1], w = v[2], h = v[3];
  switch (op) {
  case RAW_CLEAR:
    raster_open_all(self, &raster);
    raster_clear(&raster, raw_color(args, 0));
    break;
  case RAW_SET_PIXEL:
    raw_open_box(self, &raster, x, y, x, y);
    raster_draw(&raster, x, y, raw_color(args, 2));
    break;
  case RAW_LINE:
    raw_open_box(self, &raster, x, y, w, h);
    raster_line(&raster, x, y, w, h, raw_color(args, 4));
    break;
  case RAW_RECT:
    raw_open_box(self, &raster, w > 0 ? x : x + (double)w - 1,
                 h > 0 ? y : y + (double)h - 1, w > 0 ? x + (double)w : x,
                 h > 0 ? y + (double)h : y);
    raster_box(&raster, x, y, w, h, raw_color(args, 4));
    break;
  case RAW_FILL_RECT:
    raw_open_box(self, &raster, w > 0 ? x : x + (double)w - 1, y,
                 w > 0 ? x + (double)w : x, y + (double)h);
    raster_rectangle(&raster, x, y, w, h, raw_color(args, 4));
    break;
  case RAW_CIRCLE:
  case RAW_FILL_CIRCLE:
    raw_open_box(self, &raster, x - fabs((double)w), y - fabs((double)w),
                 x + fabs((double)w), y + fabs((double)w));
    if (op == RAW_CIRCLE) {
      raster_ring(&raster, x, y, w, raw_color(args, 3));
    } else {
      raster_disc(&raster, x, y, w, raw_color(args, 3));
    }
    break;
  case RAW_FILL_TRIANGLE: {
    double low[2] = {x, y}, high[2] = {x, y};
    for (int i = 2; i < 6; i++) {
      low[i % 2] = v[i] < low[i % 2] ? v[i] : low[i % 2];
      high[i % 2] = v[i] > high[i % 2] ? v[i] : high[i % 2];
    }
    if (low[1] < 0) {
      raster_open_all(self, &raster);
    } else {
      raster_open(self, &raster, low[0] - 1, low[1], high[0] + 2, high[1] + 1);
    }
    raster_triangle(&raster, v, raw_color(args, 6));
    break;
  }
  }
  raster_close(self, &raster, 1);
}

static zx_value raw_area(zx_value args, int at, RasterArea *area) {
  area->x = gdx_i32(u_at_number(args, at));
  area->y = gdx_i32(u_at_number(args, at + 1));
  area->width = raw_color(args, at + 2);
  area->height = raw_color(args, at + 3);
  return zxv_undefined();
}

/* An image can be drawn onto itself, and then it reads what it just wrote. */
static void raw_blit(zx_value self, zx_value from, RasterArea area, RasterArea place) {
  Raster target, source;
  int same = zxv_equal(u_get(self, "_pixels"), u_get(from, "_pixels"));
  if (same) {
    raster_open_all(self, &target);
    raster_describe(from, &source);
    source = target;
  } else {
    raster_open(self, &target, place.x, place.y, place.x + (double)place.width,
                place.y + (double)place.height);
    raster_open(from, &source, area.x, area.y, area.x + (double)area.width + 1,
                area.y + (double)area.height + 1);
  }
  if (area.width == place.width && area.height == place.height) {
    raster_copy(&source, &target, area, place.x, place.y);
  } else {
    raster_stretch(&source, &target, area, place);
  }
  if (!same) {
    raster_close(from, &source, 0);
  }
  raster_close(self, &target, 1);
}

static zx_value raw_gl(zx_value self, int op) {
  return pixmap_convert(
      zxv_list(zxv_null(), zxv_number(op == RAW_GL_TYPE ? PIXMAP_TYPE : PIXMAP_LAYOUT),
               zxv_number(1)),
      zxv_list(u_get(self, "_format")));
}

static zx_value raw_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  switch (op) {
  case RAW_DISPOSE:
    break;
  case RAW_GET_PIXEL: {
    Raster raster;
    int x = u_int(args, 0), y = u_int(args, 1);
    raw_open_box(self, &raster, x, y, x, y);
    uint32_t color = raster_get(&raster, x, y);
    raster_close(self, &raster, 0);
    return zxv_number((int32_t)color);
  }
  case RAW_PIXMAP: {
    RasterArea area, place;
    if (gdx_count(args) > 7) {
      raw_area(args, 1, &area);
      raw_area(args, 5, &place);
    } else {
      raw_area(args, 3, &place);
      area = place;
      area.x = u_int(args, 1);
      area.y = u_int(args, 2);
    }
    raw_blit(self, u_at(args, 0), area, place);
    break;
  }
  case RAW_BLEND:
    u_set(self, "_blend", u_at(args, 0));
    break;
  case RAW_SCALE:
    u_set(self, "_scale", u_at(args, 0));
    break;
  case RAW_PIXELS:
    return u_get(self, "_pixels");
  case RAW_HEIGHT:
    return u_get(self, "_height");
  case RAW_WIDTH:
    return u_get(self, "_width");
  case RAW_FORMAT:
    return u_get(self, "_format");
  case RAW_GL_INTERNAL:
  case RAW_GL_FORMAT:
  case RAW_GL_TYPE:
    return raw_gl(self, op);
  case RAW_FORMAT_NAME:
    return zxv_string(raw_format_name(u_num(self, "_format")));
  default:
    raw_shape(self, op, args);
  }
  return zxv_undefined();
}

static zx_value raw_make(zx_value buffer, int width, int height, int format) {
  zx_value self = zxv_record("_pixels", buffer, "_width", zxv_number(width), "_height",
                             zxv_number(height), "_format", zxv_number(format));
  u_number(self, "_blend", 1);
  u_number(self, "_scale", 1);
  const char *names[] = {"dispose",      "clear",      "setPixel",
                         "getPixel",     "drawLine",   "drawRect",
                         "drawCircle",   "fillRect",   "fillCircle",
                         "fillTriangle", "drawPixmap", "setBlend",
                         "setScale",     "getPixels",  "getHeight",
                         "getWidth",     "getFormat",  "getGLInternalFormat",
                         "getGLFormat",  "getGLType",  "getFormatString"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(raw_call, self, i, 0));
  }
  gdx_implement(self, "com.badlogic.gdx.utils.Disposable");
  return gdx_identify(self, RAW_PIXMAP_NAME);
}

/* The pixels are zero, where the original leaves what the memory held. */
static zx_value raw_blank(int width, int height, int format) {
  double bytes = (double)width * height * pixels_size(format);
  if (width < 0 || height < 0 || bytes > 1 << 30) {
    zx_value text = zxv_string("Unable to allocate memory for pixmap: ");
    text = zxv_concat(text, zxv_to_string(zxv_number(width)));
    text = zxv_concat(zxv_concat(text, zxv_string("x")),
                      zxv_to_string(zxv_number(height)));
    text = zxv_concat(zxv_concat(text, zxv_string(", ")),
                      zxv_string(raw_format_name(format)));
    pixmap_fail("GdxRuntimeException", text, zxv_null());
  }
  zx_value buffer = pixmap_buffer((int)bytes);
  zxv_method1(buffer, "order", zxv_string("BIG_ENDIAN"));
  return raw_make(buffer, width, height, format);
}

static zx_value raw_decode(uint8_t *data, int size, int wanted) {
  Picture picture = {0};
  const char *error = "Out of memory";
  int done = picture_read(data, size, &picture, &error);
  free(data);
  if (!done) {
    free(picture.pixels);
    picture_error = zxv_string(error);
    pixmap_fail("IOException",
                zxv_concat(zxv_string("Error loading pixmap: "), picture_error),
                zxv_null());
  }
  zx_value self = raw_blank(picture.width, picture.height, picture.channels);
  Raster raster;
  raster_describe(self, &raster);
  raster.data = picture.pixels;
  raster.left = raster.top = 0;
  raster.right = raster.width;
  raster.bottom = raster.height;
  raster_close(self, &raster, 1);
  if (wanted && wanted != picture.channels) {
    zx_value other = raw_blank(picture.width, picture.height, wanted);
    RasterArea area = {0, 0, picture.width, picture.height};
    u_number(other, "_blend", 0);
    raw_blit(other, self, area, area);
    return other;
  }
  return self;
}

static uint8_t *raw_memory(int size) {
  uint8_t *data = size < 0 ? NULL : malloc((size_t)size + 1);
  if (!data) {
    pixmap_fail("IndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  return data;
}

static zx_value raw_from_bytes(zx_value bytes, int offset, int size, int wanted) {
  if (offset < 0 || size < 0 || size > (int)zxv_length(bytes) - offset) {
    pixmap_fail("IndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  uint8_t *data = raw_memory(size);
  for (int i = 0; i < size; i++) {
    data[i] = (uint8_t)u_int(bytes, offset + i);
  }
  return raw_decode(data, size, wanted);
}

static zx_value raw_from_stream(zx_value input, int wanted) {
  zx_value chunk = zxv_array(), bytes = zxv_array();
  for (int i = 0; i < 1024; i++) {
    u_push(chunk, zxv_number(0));
  }
  for (;;) {
    int count = zxv_as_number(gdx_invoke(input, "read", zxv_list(chunk)));
    if (count == -1) {
      return raw_from_bytes(bytes, 0, zxv_length(bytes), wanted);
    }
    for (int i = 0; i < count; i++) {
      u_push(bytes, u_at(chunk, i));
    }
  }
}

static zx_value raw_from_buffer(zx_value buffer, int offset, int size, int wanted) {
  if (offset < 0 || size < 0 || size > (int)u_num(buffer, "_capacity") - offset) {
    pixmap_fail("IndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  uint8_t *data = raw_memory(size);
  Raster raster = {data, offset + size, 1, PIXELS_ALPHA,  1, 0,
                   0,    offset,        0, offset + size, 1};
  raster_move(buffer, &raster, 0);
  return raw_decode(data, size, wanted);
}

static zx_value raw_new(zx_value context, zx_value args) {
  zx_value first = u_at(args, 0);
  if (zxv_is_number(first)) {
    return raw_blank(u_int(args, 0), u_int(args, 1), u_int(args, 2));
  }
  if (nio_is(first)) {
    zx_value native = u_at(args, 1);
    if (!zxv_is_number(native)) {
      return raw_make(first, u_int(native, 1), u_int(native, 2), u_int(native, 3));
    }
    return raw_from_buffer(first, u_int(args, 1), u_int(args, 2), u_int(args, 3));
  }
  if (u_is_function(u_get(first, "read"))) {
    return raw_from_stream(first, u_int(args, 1));
  }
  return raw_from_bytes(first, u_int(args, 1), u_int(args, 2), u_int(args, 3));
}

static zx_value raw_run(zx_value args, zx_value none) {
  return raw_new(zxv_null(), args);
}

/* Gdx2DPixmap.newPixmap gives null for a stream that holds no image. */
static zx_value raw_create(zx_value context, zx_value args) {
  if (zxv_is_number(u_at(args, 0))) {
    return raw_new(context, args);
  }
  zx_value result = zxv_protect(zxv_bind(raw_run, args));
  if (!zxv_truth(u_at(result, 0))) {
    zx_value error = u_at(result, 1);
    if (!u_is_object(error) || !u_is(u_get(error, "name"), "IOException")) {
      zxv_throw(error);
    }
    return zxv_null();
  }
  return u_at(result, 1);
}

static zx_value raw_reason(zx_value context, zx_value args) {
  return picture_error;
}

enum {
  PIXMAP_SET_BLENDING,
  PIXMAP_SET_FILTER,
  PIXMAP_SET_COLOR,
  PIXMAP_FILL,
  PIXMAP_DRAW_PIXMAP,
  PIXMAP_DRAW_PIXEL,
  PIXMAP_DISPOSE,
  PIXMAP_DISPOSED,
  PIXMAP_GET_PIXELS,
  PIXMAP_SET_PIXELS,
  PIXMAP_GET_FORMAT,
  PIXMAP_GET_BLENDING,
  PIXMAP_GET_FILTER
};

/* The enums Format, Blending and Filter. */
static zx_value pixmap_kinds(const char *type) {
  return u_get(u_get(services, "pixmapTypes"), type);
}

static zx_value pixmap_enum(const char *type, const char *value) {
  return u_get(pixmap_kinds(type), value);
}

static int pixmap_channel(zx_value value) {
  return gdx_i32((float)((float)u_value_number(value) * 255));
}

static int32_t pixmap_color(zx_value args) {
  zx_value first = u_at(args, 0), parts = args;
  if (gdx_count(args) == 1) {
    if (zxv_is_number(first)) {
      return gdx_i32(zxv_as_number(first));
    }
    parts = zxv_list(u_get(first, "r"), u_get(first, "g"), u_get(first, "b"),
                     u_get(first, "a"));
  }
  return (int32_t)((uint32_t)pixmap_channel(u_at(parts, 0)) << 24 |
                   (uint32_t)pixmap_channel(u_at(parts, 1)) << 16 |
                   (uint32_t)pixmap_channel(u_at(parts, 2)) << 8 |
                   (uint32_t)pixmap_channel(u_at(parts, 3)));
}

static void pixmap_draw_pixmap(zx_value self, zx_value args) {
  zx_value other = u_at(args, 0), from = u_get(other, "_raw");
  zx_value raw = u_get(self, "_raw");
  int n = gdx_count(args);
  RasterArea area = {0, 0, u_num(from, "_width"), u_num(from, "_height")};
  RasterArea place = {u_int(args, 1), u_int(args, 2), area.width, area.height};
  if (n == 7) {
    raw_area(args, 3, &area);
    place.width = area.width;
    place.height = area.height;
  } else if (n > 7) {
    raw_area(args, 1, &area);
    raw_area(args, 5, &place);
  }
  raw_blit(raw, from, area, place);
}

static zx_value pixmap_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), raw = u_get(self, "_raw"), first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case PIXMAP_SET_BLENDING:
    u_set(self, "_blending", first);
    u_number(raw, "_blend", !zxv_equal(first, pixmap_enum("Blending", "None")));
    break;
  case PIXMAP_SET_FILTER:
    u_set(self, "_filter", first);
    u_number(raw, "_scale",
             !zxv_equal(first, pixmap_enum("Filter", "NearestNeighbour")));
    break;
  case PIXMAP_SET_COLOR:
    u_number(self, "_color", pixmap_color(args));
    break;
  case PIXMAP_FILL:
    raw_shape(raw, RAW_CLEAR, zxv_list(u_get(self, "_color")));
    break;
  case PIXMAP_DRAW_PIXMAP:
    pixmap_draw_pixmap(self, args);
    break;
  case PIXMAP_DRAW_PIXEL:
    raw_shape(raw, RAW_SET_PIXEL,
              zxv_list(first, u_at(args, 1),
                       gdx_count(args) > 2 ? u_at(args, 2) : u_get(self, "_color")));
    break;
  case PIXMAP_DISPOSE:
    if (zxv_truth(u_get(self, "_disposed"))) {
      gdx_invoke(
          u_get(services, "app"), "error",
          zxv_list(zxv_string("Pixmap"), zxv_string("Pixmap already disposed!")));
      break;
    }
    u_set(self, "_disposed", zxv_boolean(1));
    break;
  case PIXMAP_DISPOSED:
    return u_get(self, "_disposed");
  case PIXMAP_GET_PIXELS:
    if (zxv_truth(u_get(self, "_disposed"))) {
      pixmap_error("Pixmap already disposed");
    }
    return u_get(raw, "_pixels");
  case PIXMAP_SET_PIXELS:
    if (!zxv_truth(gdx_invoke(first, "isDirect", zxv_array()))) {
      pixmap_error("Couldn't setPixels from non-direct ByteBuffer");
    }
    zxv_method3(zxv_import("./buffers.c", "BufferUtils"), "copy", first,
                u_get(raw, "_pixels"), u_get(u_get(raw, "_pixels"), "_limit"));
    break;
  case PIXMAP_GET_FORMAT:
    return zxv_method1(pixmap_kinds("Format"), "fromGdx2DPixmapFormat",
                       u_get(raw, "_format"));
  case PIXMAP_GET_BLENDING:
    return u_get(self, "_blending");
  case PIXMAP_GET_FILTER:
    return u_get(self, "_filter");
  }
  return zxv_undefined();
}

/* A drawing call of the wrapped image with this pixmap's color after its arguments. */
static zx_value pixmap_shape(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), values = zxv_array();
  for (int i = 0; i < u_int(binding, 2); i++) {
    u_push(values, u_at(args, i));
  }
  u_push(values, u_get(self, "_color"));
  raw_shape(u_get(self, "_raw"), u_int(binding, 1), values);
  return zxv_undefined();
}

static zx_value pixmap_wrap(zx_value raw) {
  zx_value self =
      zxv_record("_raw", raw, "_color", zxv_number(0), "_disposed", zxv_boolean(0));
  u_set(self, "_blending", pixmap_enum("Blending", "SourceOver"));
  u_set(self, "_filter", pixmap_enum("Filter", "BiLinear"));
  const char *names[] = {"setBlending", "setFilter", "setColor",  "fill",
                         "drawPixmap",  "drawPixel", "dispose",   "isDisposed",
                         "getPixels",   "setPixels", "getFormat", "getBlending",
                         "getFilter"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(pixmap_call, self, i, 0));
  }
  const char *shapes[] = {"drawLine",      "drawRectangle", "drawCircle",
                          "fillRectangle", "fillCircle",    "fillTriangle"};
  const int counts[] = {4, 4, 3, 4, 3, 6};
  for (int i = 0; i < u_count(shapes); i++) {
    u_set(self, shapes[i], u_bind(pixmap_shape, self, RAW_LINE + i, counts[i]));
  }
  const char *shared[] = {
      "getPixel", "getWidth", "getHeight", "getGLFormat", "getGLInternalFormat",
      "getGLType"};
  for (int i = 0; i < u_count(shared); i++) {
    u_set(self, shared[i], u_get(raw, shared[i]));
  }
  gdx_implement(self, "com.badlogic.gdx.utils.Disposable");
  return gdx_identify(self, PIXMAP_NAME);
}

static zx_value pixmap_blank(zx_value width, zx_value height, zx_value format) {
  zx_value code = zxv_method1(pixmap_kinds("Format"), "toGdx2DPixmapFormat", format);
  return pixmap_wrap(raw_new(zxv_null(), zxv_list(width, height, code)));
}

static zx_value pixmap_read(zx_value file, zx_value none) {
  zx_value bytes = gdx_invoke(file, "readBytes", zxv_array());
  return raw_from_bytes(bytes, 0, zxv_length(bytes), 0);
}

static zx_value pixmap_new(zx_value context, zx_value args) {
  zx_value first = u_at(args, 0), values = args;
  if (zxv_is_number(first)) {
    return pixmap_blank(first, u_at(args, 1), u_at(args, 2));
  }
  if (u_is_object(first) && !u_is_undefined(u_get(first, "_blend"))) {
    return pixmap_wrap(first);
  }
  int file = 0;
  if (nio_is(first) && gdx_count(args) == 1) {
    values =
        zxv_list(first, u_get(first, "_position"),
                 zxv_number(nio_limit(first) - nio_position(first)), zxv_number(0));
  } else if (gdx_count(args) == 1) {
    file = 1;
  } else {
    values = zxv_list(first, u_at(args, 1), u_at(args, 2), zxv_number(0));
  }
  zx_value result =
      zxv_protect(file ? zxv_bind(pixmap_read, first) : zxv_bind(raw_run, values));
  if (!zxv_truth(u_at(result, 0))) {
    zx_value error = u_at(result, 1);
    if (!file && !(u_is_object(error) && u_is(u_get(error, "name"), "IOException"))) {
      zxv_throw(error);
    }
    pixmap_fail(
        "GdxRuntimeException",
        file ? zxv_concat(zxv_string("Couldn't load file: "),
                          zxv_to_string(gdx_invoke(first, "toString", zxv_array())))
             : zxv_string("Couldn't load pixmap from image data"),
        error);
  }
  return pixmap_wrap(u_at(result, 1));
}

/* Reads back what the driver drew. The rows start at the bottom. */
static zx_value pixmap_screen(zx_value context, zx_value args) {
  zx_value gl = u_get(services, "gl");
  gdx_invoke(gl, "glPixelStorei", zxv_list(zxv_number(3333), zxv_number(1)));
  zx_value self =
      pixmap_blank(u_at(args, 2), u_at(args, 3), pixmap_enum("Format", "RGBA8888"));
  gdx_invoke(gl, "glReadPixels",
             zxv_list(u_at(args, 0), u_at(args, 1), u_at(args, 2), u_at(args, 3),
                      zxv_number(6408), zxv_number(5121),
                      u_get(u_get(self, "_raw"), "_pixels")));
  return self;
}

static zx_value download_decode(zx_value state, zx_value args) {
  zx_value bytes = u_at(state, 1);
  zx_value pixmap = pixmap_new(
      zxv_null(), zxv_list(bytes, zxv_number(0), zxv_number(zxv_length(bytes))));
  gdx_invoke(u_at(state, 0), "downloadComplete", zxv_list(pixmap));
  return zxv_undefined();
}

static zx_value download_show(zx_value state, zx_value args) {
  zx_value result = zxv_protect(zxv_bind(download_decode, state));
  if (!zxv_truth(u_at(result, 0))) {
    gdx_invoke(u_at(state, 0), "downloadFailed", zxv_list(u_at(result, 1)));
  }
  return zxv_undefined();
}

enum { DOWNLOAD_DONE, DOWNLOAD_FAILED, DOWNLOAD_CANCELLED };

static zx_value download_answer(zx_value binding, zx_value args) {
  zx_value listener = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case DOWNLOAD_DONE: {
    zx_value bytes = gdx_invoke(u_at(args, 0), "getResult", zxv_array());
    zx_value task = zxv_bind(download_show, zxv_list(listener, bytes));
    gdx_invoke(u_get(services, "app"), "postRunnable",
               zxv_list(zxv_record("run", task)));
    break;
  }
  case DOWNLOAD_FAILED:
    gdx_invoke(listener, "downloadFailed", zxv_list(u_at(args, 0)));
  }
  return zxv_undefined();
}

static zx_value pixmap_download(zx_value context, zx_value args) {
  zx_value request =
      zxv_call1(zxv_import("./records.c", "HttpRequest"), zxv_string("GET"));
  gdx_invoke(request, "setUrl", zxv_list(u_at(args, 0)));
  zx_value listener = zxv_object();
  const char *names[] = {"handleHttpResponse", "failed", "cancelled"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(listener, names[i], u_bind(download_answer, u_at(args, 1), i, 0));
  }
  gdx_implement(listener, "com.badlogic.gdx.Net.HttpResponseListener");
  gdx_invoke(u_get(services, "net"), "sendHttpRequest", zxv_list(request, listener));
  return zxv_undefined();
}

static zx_value raw_constants(void) {
  zx_value result = zxv_object();
  u_set(result, "GDX2D_FORMAT_ALPHA", zxv_number(1));
  u_set(result, "GDX2D_FORMAT_LUMINANCE_ALPHA", zxv_number(2));
  u_set(result, "GDX2D_FORMAT_RGB888", zxv_number(3));
  u_set(result, "GDX2D_FORMAT_RGBA8888", zxv_number(4));
  u_set(result, "GDX2D_FORMAT_RGB565", zxv_number(5));
  u_set(result, "GDX2D_FORMAT_RGBA4444", zxv_number(6));
  u_set(result, "GDX2D_SCALE_NEAREST", zxv_number(0));
  u_set(result, "GDX2D_SCALE_LINEAR", zxv_number(1));
  u_set(result, "GDX2D_BLEND_NONE", zxv_number(0));
  u_set(result, "GDX2D_BLEND_SRC_OVER", zxv_number(1));
  return result;
}

static zx_value raw_class(void) {
  zx_value type = zxv_bind(raw_new, zxv_null()), values = raw_constants();
  zx_value keys = zxv_own_keys(values);
  for (int i = 0; i < zxv_length(keys); i++) {
    zxv_set(type, u_at(keys, i), zxv_get(values, u_at(keys, i)));
  }
  pixmap_methods(type, 1);
  u_set(type, "newPixmap", zxv_bind(raw_create, zxv_null()));
  u_set(type, "getFailureReason", zxv_bind(raw_reason, zxv_null()));
  return gdx_register(type, RAW_PIXMAP_NAME, 0, NULL);
}

static zx_value pixmap_class(void) {
  zx_value type = zxv_bind(pixmap_new, zxv_null()), kinds = zxv_object();
  u_set(kinds, "Format", zxv_import("./contracts.c", "Format"));
  u_set(kinds, "Blending", zxv_import("./contracts.c", "Blending"));
  u_set(kinds, "Filter", zxv_import("./contracts.c", "Filter"));
  u_set(services, "pixmapTypes", kinds);
  u_set(type, "createFromFrameBuffer", zxv_bind(pixmap_screen, zxv_null()));
  u_set(type, "downloadFromUrl", zxv_bind(pixmap_download, zxv_null()));
  return gdx_register(type, PIXMAP_NAME, 0, NULL);
}
#endif
