#ifndef GDX_PIXMAP_FILES_H
#define GDX_PIXMAP_FILES_H
#include <zlib.h>
#include "pixmap_object.h"

/* PixmapIO from libGDX 1.14.2 (Apache-2.0): PNG images, and CIM, which is the pixels
 * after a short header in one zlib stream. */
#define PIXMAP_IO "com.badlogic.gdx.graphics.PixmapIO"

static void picture_store(uint8_t *at, uint32_t value) {
  for (int i = 0; i < 4; i++) {
    at[i] = (uint8_t)(value >> (24 - i * 8));
  }
}

static uint32_t picture_load(const uint8_t *at) {
  return (uint32_t)at[0] << 24 | (uint32_t)at[1] << 16 | (uint32_t)at[2] << 8 | at[3];
}

static zx_value picture_signed(const uint8_t *data, size_t size) {
  zx_value bytes = zxv_array();
  for (size_t i = 0; i < size; i++) {
    u_push(bytes, zxv_number((signed char)data[i]));
  }
  return bytes;
}

/* Every byte of a file as malloc'd memory. */
static uint8_t *picture_file(zx_value file, int *size) {
  zx_value bytes = gdx_invoke(file, "readBytes", zxv_array());
  *size = zxv_length(bytes);
  uint8_t *data = raw_memory(*size);
  for (int i = 0; i < *size; i++) {
    data[i] = (uint8_t)u_int(bytes, i);
  }
  return data;
}

static void picture_write(zx_value file, const uint8_t *data, size_t size) {
  zx_value output = gdx_invoke(file, "write", zxv_list(zxv_boolean(0)));
  gdx_invoke(output, "write", zxv_list(picture_signed(data, size)));
  gdx_invoke(output, "close", zxv_array());
}

static uint8_t *picture_pack(const uint8_t *data, size_t size, int level, uLongf *out) {
  *out = compressBound(size);
  uint8_t *packed = malloc(*out + 1);
  if (!packed || compress2(packed, out, data, size, level) != Z_OK) {
    free(packed);
    pixmap_error("The image does not compress");
  }
  return packed;
}

static zx_value cim_write(zx_value context, zx_value none) {
  zx_value buffer = zxv_method0(u_at(context, 1), "getPixels");
  zx_value raw = u_get(u_at(context, 1), "_raw");
  Raster raster;
  raster_open_all(raw, &raster);
  size_t size = (size_t)raster.width * raster.height * raster.size;
  uint8_t *data = raw_memory((int)size + 12);
  picture_store(data, raster.width);
  picture_store(data + 4, raster.height);
  picture_store(data + 8, raster.format);
  memcpy(data + 12, raster.data, size);
  raster_close(raw, &raster, 0);
  uLongf length = 0;
  uint8_t *packed = picture_pack(data, size + 12, -1, &length);
  free(data);
  picture_write(u_at(context, 0), packed, length);
  free(packed);
  zxv_method0(buffer, "clear");
  return zxv_undefined();
}

static zx_value cim_read(zx_value file, zx_value none) {
  int size = 0;
  uint8_t *data = picture_file(file, &size), header[12] = {0};
  uLongf length = 12;
  uncompress(header, &length, data, size);
  int width = (int)picture_load(header), height = (int)picture_load(header + 4),
      format = (int)picture_load(header + 8);
  if (length < 12 || format < PIXELS_ALPHA || format > PIXELS_RGBA4444) {
    free(data);
    pixmap_fail("EOFException", zxv_null(), zxv_null());
  }
  zx_value raw = raw_blank(width, height, format);
  Raster raster;
  raster_open_all(raw, &raster);
  uLongf wanted = (uLongf)width * height * raster.size + 12;
  uint8_t *pixels = raw_memory((int)wanted);
  memset(pixels, 0, wanted);
  int status = uncompress(pixels, &wanted, data, size);
  free(data);
  if (status == Z_OK) {
    memcpy(raster.data, pixels + 12, wanted - 12);
  }
  free(pixels);
  raster_close(raw, &raster, status == Z_OK);
  if (status != Z_OK) {
    pixmap_fail("ZipException", zxv_string("The CIM data is damaged"), zxv_null());
  }
  return pixmap_wrap(raw);
}

/* TEXT and the file's name go before the reason of a failure. */
static zx_value picture_guard(zx_value call, zx_value file, const char *text,
                              const char *end) {
  zx_value result = zxv_protect(call);
  if (!zxv_truth(u_at(result, 0))) {
    zx_value name = zxv_to_string(gdx_invoke(file, "toString", zxv_array()));
    pixmap_fail("GdxRuntimeException",
                zxv_concat(zxv_concat(zxv_string(text), name), zxv_string(end)),
                u_at(result, 1));
  }
  return u_at(result, 1);
}

static zx_value cim_save(zx_value context, zx_value args) {
  return picture_guard(zxv_bind(cim_write, zxv_list(u_at(args, 0), u_at(args, 1))),
                       u_at(args, 0), "Couldn't write Pixmap to file '", "'");
}

static zx_value cim_load(zx_value context, zx_value args) {
  return picture_guard(zxv_bind(cim_read, u_at(args, 0)), u_at(args, 0),
                       "Couldn't read Pixmap from file '", "'");
}

static size_t png_chunk(uint8_t *at, const char *name, const uint8_t *data,
                        size_t size) {
  picture_store(at, size);
  memcpy(at + 4, name, 4);
  if (size) {
    memcpy(at + 8, data, size);
  }
  picture_store(at + 8 + size, (uint32_t)crc32(0, at + 4, (uInt)size + 4));
  return size + 12;
}

static int png_nearest(int left, int up, int corner) {
  int guess = left + up - corner, a = abs(guess - left), b = abs(guess - up),
      c = abs(guess - corner);
  return a <= b && a <= c ? left : b <= c ? up : corner;
}

/* An RGBA image whose lines all use the Paeth filter, as malloc'd bytes. */
static uint8_t *png_encode(zx_value pixmap, int flip, int level, size_t *size) {
  Raster raster;
  zx_value raw = u_get(pixmap, "_raw");
  zxv_method0(pixmap, "getPixels");
  raster_open_all(raw, &raster);
  int line = raster.width * 4;
  uint8_t *lines = calloc((size_t)(line + 1) * raster.height + 1, 1);
  uint8_t *rows = calloc((size_t)line * 2 + 1, 1);
  for (int y = 0; y < raster.height && lines && rows; y++) {
    uint8_t *now = rows + (y & 1) * line, *last = rows + (~y & 1) * line;
    uint8_t *out = lines + (size_t)y * (line + 1);
    for (int x = 0; x < raster.width; x++) {
      picture_store(now + x * 4,
                    raster_get(&raster, x, flip ? raster.height - y - 1 : y));
    }
    *out++ = 4;
    for (int x = 0; x < line; x++) {
      int left = x < 4 ? 0 : now[x - 4], corner = x < 4 ? 0 : last[x - 4];
      out[x] = (uint8_t)(now[x] - png_nearest(left, last[x], corner));
    }
  }
  free(rows);
  uint8_t header[13] = {0};
  picture_store(header, raster.width);
  picture_store(header + 4, raster.height);
  header[8] = 8;
  header[9] = 6;
  size_t count = (size_t)(line + 1) * raster.height;
  raster_close(raw, &raster, 0);
  uLongf length = 0;
  uint8_t *packed = picture_pack(lines, count, level, &length);
  free(lines);
  uint8_t *data = raw_memory((int)length + 8 + 12 * 3 + 13);
  memcpy(data, "\x89PNG\r\n\x1a\n", 8);
  *size = 8;
  *size += png_chunk(data + *size, "IHDR", header, 13);
  *size += png_chunk(data + *size, "IDAT", packed, length);
  *size += png_chunk(data + *size, "IEND", NULL, 0);
  free(packed);
  return data;
}

static zx_value png_save(zx_value context, zx_value none) {
  size_t size = 0;
  zx_value file = u_at(context, 0);
  uint8_t *data = png_encode(u_at(context, 1), zxv_truth(u_at(context, 3)),
                             u_int(context, 2), &size);
  picture_write(file, data, size);
  free(data);
  return zxv_undefined();
}

static int png_level(zx_value value) {
  int level = u_is_undefined(value) ? -1 : (int)zxv_as_number(value);
  if (level < -1 || level > 9) {
    pixmap_fail("IllegalArgumentException", zxv_string("invalid compression level"),
                zxv_null());
  }
  return level;
}

/* The original checks the level before it opens the file, and does not wrap that. */
static zx_value png_write(zx_value context, zx_value args) {
  zx_value call = zxv_list(u_at(args, 0), u_at(args, 1),
                           zxv_number(png_level(u_at(args, 2))), u_at(args, 3));
  return png_save(call, zxv_null());
}

enum { PNG_FLIP, PNG_COMPRESSION, PNG_WRITE, PNG_DISPOSE };

static zx_value png_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), target = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case PNG_FLIP:
    u_set(self, "_flip", target);
    break;
  case PNG_COMPRESSION:
    u_number(self, "_level", png_level(target));
    break;
  case PNG_WRITE: {
    if (zxv_truth(u_get(self, "_ended"))) {
      pixmap_fail("NullPointerException", zxv_string("Deflater has been closed"),
                  zxv_null());
    }
    if (u_is_function(u_get(target, "sibling"))) {
      return png_save(
          zxv_list(target, u_at(args, 1), u_get(self, "_level"), u_get(self, "_flip")),
          zxv_null());
    }
    size_t size = 0;
    uint8_t *data = png_encode(u_at(args, 1), zxv_truth(u_get(self, "_flip")),
                               u_num(self, "_level"), &size);
    gdx_invoke(target, "write", zxv_list(picture_signed(data, size)));
    free(data);
    gdx_invoke(target, "flush", zxv_array());
    break;
  }
  case PNG_DISPOSE:
    u_set(self, "_ended", zxv_boolean(1));
  }
  return zxv_undefined();
}

static zx_value png_new(zx_value context, zx_value args) {
  if (!u_is_undefined(u_at(args, 0)) && u_int(args, 0) < 0) {
    pixmap_fail(
        "IllegalArgumentException",
        zxv_concat(zxv_string("Negative initial size: "), zxv_to_string(u_at(args, 0))),
        zxv_null());
  }
  zx_value self = zxv_record("_flip", zxv_boolean(1), "_level", zxv_number(-1),
                             "_ended", zxv_boolean(0));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"setFlipY", "setCompression", "write",
                                        "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], png_call, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, PIXMAP_IO ".PNG");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value pixmap_io_new(zx_value context, zx_value args) {
  return gdx_identify(zxv_object(), PIXMAP_IO);
}

static zx_value pixmap_io_class(zx_value png) {
  zx_value type = zxv_bind(pixmap_io_new, zxv_null());
  u_set(type, "readCIM", zxv_bind(cim_load, zxv_null()));
  u_set(type, "writeCIM", zxv_bind(cim_save, zxv_null()));
  u_set(type, "writePNG", zxv_bind(png_write, zxv_null()));
  u_set(type, "PNG", png);
  return gdx_register(type, PIXMAP_IO, GDX_DEFAULT_CTOR, NULL);
}
#endif
