#ifndef GDX_TEXTURE_COMPRESSED_H
#define GDX_TEXTURE_COMPRESSED_H
#include "etc1_blocks.h"
#include "texture_sources.h"

/* ETC1 images and KTX files from libGDX 1.14.2 (Apache-2.0). */
#define ETC1_NAME SOURCES "ETC1"

static zx_value compressed_unsafe(const char *name, zx_value value) {
  return gdx_invoke(zxv_import("./buffers.c", "BufferUtils"), name, zxv_list(value));
}

/* COUNT bytes of a buffer from OFFSET, in C memory. The position does not count. */
static uint8_t *compressed_bytes(zx_value buffer, int offset, int count) {
  if (offset < 0 || count < 0 || count > (int)u_num(buffer, "_capacity") - offset) {
    pixmap_fail("IndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  uint8_t *data = raw_memory(count);
  Raster raster = {data, offset + count, 1, PIXELS_ALPHA,   1, 0,
                   0,    offset,         0, offset + count, 1};
  raster_move(buffer, &raster, 0);
  return data;
}

static void compressed_store(zx_value buffer, int offset, uint8_t *data, int count) {
  Raster raster = {data, offset + count, 1, PIXELS_ALPHA,   1, 0,
                   0,    offset,         0, offset + count, 1};
  raster_move(buffer, &raster, 1);
}

/* A gzip file that starts with the size of its contents. */
static zx_value compressed_load(zx_value file, zx_value none) {
  int size = 0;
  size_t length = 0;
  ZcStatus status = ZC_OK;
  uint8_t *data = picture_file(file, &size);
  uint8_t *plain = zc_gunzip(data, size, 1 << 30, &length, &status);
  free(data);
  if (!plain || length < 4) {
    free(plain);
    pixmap_fail(status == ZC_INVALID ? "ZipException" : "EOFException",
                zxv_string("Not in GZIP format"), zxv_null());
  }
  int wanted = (int)picture_load(plain);
  if (wanted < 0 || length - 4 > (size_t)wanted) {
    free(plain);
    pixmap_fail("BufferOverflowException", zxv_null(), zxv_null());
  }
  zx_value buffer = compressed_unsafe("newUnsafeByteBuffer", zxv_number(wanted));
  compressed_store(buffer, 0, plain + 4, (int)length - 4);
  free(plain);
  return buffer;
}

static zx_value etc_save(zx_value context, zx_value none) {
  zx_value buffer = u_at(context, 0);
  int size = u_num(buffer, "_capacity");
  uint8_t *data = compressed_bytes(buffer, 0, size);
  uint8_t *plain = raw_memory(size + 4);
  picture_store(plain, size);
  memcpy(plain + 4, data, size);
  free(data);
  size_t length = 0;
  uint8_t *packed = zc_compress(ZC_GZIP, plain, (size_t)size + 4, 6, &length);
  free(plain);
  if (!packed) {
    pixmap_error("The image does not compress");
  }
  picture_write(u_at(context, 1), packed, length);
  free(packed);
  return zxv_undefined();
}

enum { ETC_SIZE, ETC_HEADER, ETC_ENCODE, ETC_ENCODE_PKM, ETC_DECODE };

enum { ETC_HAS_HEADER, ETC_WRITE, ETC_DISPOSE, ETC_TEXT };

static zx_value etc_text(zx_value self) {
  zx_value buffer = u_get(self, "compressedData");
  int size = (int)u_num(buffer, "_capacity") - 16, width = u_num(self, "width"),
      height = u_num(self, "height");
  const char *kind = "raw [";
  if (u_num(self, "dataOffset") == 16) {
    uint8_t *header = compressed_bytes(buffer, 0, 16);
    kind = pkm_valid(header) ? "valid pkm [" : "invalid pkm [";
    width = pkm_number(header, 12);
    height = pkm_number(header, 14);
    free(header);
  }
  char text[96];
  snprintf(text, sizeof text, "%s%dx%d], compressed: %d", kind, width, height, size);
  return zxv_string(text);
}

static zx_value etc_data_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), buffer = u_get(self, "compressedData");
  switch (u_int(binding, 1)) {
  case ETC_HAS_HEADER:
    return zxv_boolean(u_num(self, "dataOffset") == 16);
  case ETC_WRITE:
    picture_guard(zxv_bind(etc_save, zxv_list(buffer, u_at(args, 0))), u_at(args, 0),
                  "Couldn't write PKM file to '", "'");
    zxv_method0(buffer, "clear");
    zxv_method1(buffer, "position", u_get(self, "dataOffset"));
    break;
  case ETC_DISPOSE:
    compressed_unsafe("disposeUnsafeByteBuffer", buffer);
    break;
  case ETC_TEXT:
    return etc_text(self);
  }
  return zxv_undefined();
}

static zx_value etc_data_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  if (gdx_count(args) == 1) {
    zx_value file = u_at(args, 0);
    zx_value buffer = picture_guard(zxv_bind(compressed_load, file), file,
                                    "Couldn't load pkm file '", "'");
    uint8_t *header = compressed_bytes(buffer, 0, 16);
    u_number(self, "width", pkm_number(header, 12));
    u_number(self, "height", pkm_number(header, 14));
    free(header);
    u_set(self, "compressedData", buffer);
    u_number(self, "dataOffset", 16);
    zxv_method1(buffer, "position", zxv_number(16));
  } else {
    static const char *const keys[] = {"width", "height", "compressedData",
                                       "dataOffset"};
    for (int i = 0; i < u_count(keys); i++) {
      u_set(self, keys[i], u_at(args, i));
    }
  }
  int width = u_num(self, "width"), height = u_num(self, "height");
  if (width <= 0 || height <= 0 || width & (width - 1) || height & (height - 1)) {
    zxv_print(zxv_string("ETC1Data warning: non-power-of-two ETC1 textures may crash "
                         "the driver of PowerVR GPUs"));
  }

  zx_value methods;
  if (gdx_class(self, "etc_data", 0, &methods)) {
    static const char *const names[] = {"hasPKMHeader", "write", "dispose", "toString"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], etc_data_call, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, ETC1_NAME ".ETC1Data");
  }

  return self;
}

static int etc_pixel(int format) {
  if (format != PIXELS_RGB565 && format != PIXELS_RGB888) {
    pixmap_error("Can only handle RGB565 or RGB888 images");
  }
  return pixels_size(format);
}

static zx_value etc_encode_pixmap(zx_value pixmap, int start) {
  zx_value raw = u_get(pixmap, "_raw");
  int pixel = etc_pixel(u_num(raw, "_format"));
  zxv_method0(pixmap, "getPixels");
  Raster raster;
  raster_open_all(raw, &raster);
  int size = etc_side(raster.width) * etc_side(raster.height) / 2 + start;
  uint8_t *data = raw_memory(size);
  if (start) {
    pkm_write(data, raster.width, raster.height);
  }
  etc_encode_image(raster.data, raster.width, raster.height, pixel, data + start);
  raster_close(raw, &raster, 0);
  zx_value buffer = pixmap_buffer(size);
  zxv_method1(buffer, "order", zxv_string("BIG_ENDIAN"));
  compressed_store(buffer, 0, data, size);
  free(data);
  compressed_unsafe("newUnsafeByteBuffer", buffer);
  return etc_data_new(zxv_null(), zxv_list(u_get(raw, "_width"), u_get(raw, "_height"),
                                           buffer, zxv_number(start)));
}

static zx_value etc_decode_pixmap(zx_value data, int format) {
  zx_value buffer = u_get(data, "compressedData");
  int width = u_num(data, "width"), height = u_num(data, "height"), start = 0;
  if (zxv_truth(gdx_invoke(data, "hasPKMHeader", zxv_array()))) {
    uint8_t *header = compressed_bytes(buffer, 0, 16);
    width = pkm_number(header, 12);
    height = pkm_number(header, 14);
    free(header);
    start = 16;
  }
  int pixel = etc_pixel(format);
  uint8_t *in = compressed_bytes(buffer, start, etc_side(width) * etc_side(height) / 2);
  zx_value raw = raw_blank(width, height, format);
  Raster raster;
  raster_open_all(raw, &raster);
  etc_decode_image(in, raster.data, width, height, pixel);
  raster_close(raw, &raster, 1);
  free(in);
  return pixmap_wrap(raw);
}

static int etc_format(zx_value format) {
  zx_value types = pixmap_kinds("Format");
  return (int)zxv_as_number(zxv_method1(types, "toGdx2DPixmapFormat", format));
}

static zx_value etc_call(zx_value binding, zx_value args) {
  zx_value first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case ETC_SIZE:
    return zxv_number(etc_side(u_int(args, 0)) * etc_side(u_int(args, 1)) / 2);
  case ETC_HEADER: {
    uint8_t header[16];
    pkm_write(header, u_int(args, 2), u_int(args, 3));
    compressed_store(first, u_int(args, 1), header, 16);
    return zxv_undefined();
  }
  case ETC_ENCODE:
    return etc_encode_pixmap(first, 0);
  case ETC_ENCODE_PKM:
    return etc_encode_pixmap(first, 16);
  }
  return etc_decode_pixmap(first, etc_format(u_at(args, 1)));
}

static zx_value etc_class(zx_value data) {
  zx_value type = zxv_bind(source_static_new, zxv_string(ETC1_NAME));
  static const char *const names[] = {"getCompressedDataSize", "formatHeader",
                                      "encodeImage", "encodeImagePKM", "decodeImage"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(type, names[i], u_bind(etc_call, zxv_null(), i, 0));
  }
  u_number(type, "PKM_HEADER_SIZE", 16);
  u_number(type, "ETC1_RGB8_OES", 36196);
  u_set(type, "ETC1Data", data);
  return gdx_register(type, ETC1_NAME, GDX_DEFAULT_CTOR, NULL);
}

static void etc_prepare(zx_value self) {
  zx_value file = u_get(self, "_file");
  if (zxv_truth(u_get(self, "_ready"))) {
    pixmap_error("Already prepared");
  }
  if (u_is_null(file) && u_is_null(u_get(self, "_data"))) {
    pixmap_error("Can only load once from ETC1Data");
  }
  if (!u_is_null(file)) {
    u_set(self, "_data", etc_data_new(zxv_null(), zxv_list(file)));
  }
  u_set(self, "_width", u_get(u_get(self, "_data"), "width"));
  u_set(self, "_height", u_get(u_get(self, "_data"), "height"));
  u_set(self, "_ready", zxv_boolean(1));
}

static void etc_upload(zx_value self, zx_value target) {
  if (!zxv_truth(u_get(self, "_ready"))) {
    pixmap_error("Call prepare() before calling consumeCompressedData()");
  }
  zx_value data = u_get(self, "_data"), mips = u_get(self, "_mips");
  if (!source_extension("GL_OES_compressed_ETC1_RGB8_texture")) {
    zx_value pixmap = etc_decode_pixmap(data, PIXELS_RGB565);
    source_upload(target, 0, pixmap);
    if (zxv_truth(mips)) {
      source_mipmap(zxv_null(),
                    zxv_list(target, pixmap, zxv_method0(pixmap, "getWidth"),
                             zxv_method0(pixmap, "getHeight")));
    }
    zxv_method0(pixmap, "dispose");
    u_set(self, "_mips", zxv_boolean(0));
  } else {
    zx_value buffer = u_get(data, "compressedData");
    double size = u_num(buffer, "_capacity") - u_num(data, "dataOffset");
    source_gl("gl", "glCompressedTexImage2D",
              zxv_list(target, zxv_number(0), zxv_number(36196), u_get(self, "_width"),
                       u_get(self, "_height"), zxv_number(0), zxv_number(size),
                       buffer));
    if (zxv_truth(mips)) {
      source_gl("gl20", "glGenerateMipmap", zxv_list(zxv_number(3553)));
    }
  }
  gdx_invoke(data, "dispose", zxv_array());
  u_set(self, "_data", zxv_null());
  u_set(self, "_ready", zxv_boolean(0));
}

static zx_value etc_source_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case FROM_PREPARED:
    return u_get(self, "_ready");
  case FROM_PREPARE:
    etc_prepare(self);
    return zxv_undefined();
  case FROM_PIXMAP:
  case FROM_DISPOSE:
    source_no_pixmap();
  case FROM_CUSTOM:
    etc_upload(self, u_at(args, 0));
    return zxv_undefined();
  case FROM_WIDTH:
    return u_get(self, "_width");
  case FROM_HEIGHT:
    return u_get(self, "_height");
  case FROM_FORMAT:
    return pixmap_enum("Format", "RGB565");
  case FROM_MIPMAPS:
    return u_get(self, "_mips");
  case FROM_TYPE:
    return source_type("Custom");
  }
  return zxv_boolean(1);
}

static zx_value etc_source_new(zx_value context, zx_value args) {
  zx_value first = u_at(args, 0), self = zxv_object();
  int ready = u_is_object(first) && !u_is_undefined(u_get(first, "compressedData"));
  u_set(self, "_file", ready ? zxv_null() : first);
  u_set(self, "_data", ready ? first : zxv_null());
  u_set(self, "_mips", zxv_boolean(zxv_truth(u_at(args, 1))));
  u_number(self, "_width", 0);
  u_number(self, "_height", 0);
  u_set(self, "_ready", zxv_boolean(0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    for (int i = 0; i < u_count(source_names); i++) {
      gdx_share(methods, source_names[i], etc_source_call, i, 0);
    }
  }
  zxv_set_prototype(self, methods);

  return source_identify(self, SOURCES "ETC1TextureData");
}

/* The numbers of a KTX header in file order, after the magic and the byte order. */
static const char *ktx_fields[] = {"_type",   "_typeSize", "_format", "_internal",
                                   "_base",   "_width",    "_height", "_depth",
                                   "_layers", "_faces",    "_levels"};

static void ktx_invalid(int wrong) {
  if (wrong) {
    pixmap_error("Invalid KTX Header");
  }
}

static zx_value ktx_plain(zx_value file, zx_value none) {
  zx_value bytes = gdx_invoke(file, "readBytes", zxv_array());
  zx_value buffer = pixmap_buffer(zxv_length(bytes));
  zxv_method1(buffer, "order", zxv_string("BIG_ENDIAN"));
  zxv_method1(buffer, "put", bytes);
  return zxv_method1(buffer, "position", zxv_number(0));
}

static int ktx_int(zx_value buffer) {
  return (int)zxv_as_number(zxv_method0(buffer, "getInt"));
}

static int ktx_int_at(zx_value buffer, int at) {
  return (int)zxv_as_number(zxv_method1(buffer, "getInt", zxv_number(at)));
}

static void ktx_prepare(zx_value self) {
  const uint8_t magic[12] = {171, 75, 84, 88, 32, 49, 49, 187, 13, 10, 26, 10};
  zx_value file = u_get(self, "_file"), buffer;
  if (!u_is_null(u_get(self, "_data"))) {
    pixmap_error("Already prepared");
  }
  if (u_is_null(file)) {
    pixmap_error("Need a file to load from");
  }
  zx_value name = gdx_invoke(file, "name", zxv_array());
  int packed = zxv_truth(zxv_method1(name, "endsWith", zxv_string(".zktx")));
  if (packed) {
    buffer = picture_guard(zxv_bind(compressed_load, file), file,
                           "Couldn't load zktx file '", "'");
  } else {
    buffer = ktx_plain(file, zxv_null());
  }
  u_set(self, "_data", buffer);
  for (int i = 0; i < 12; i++) {
    ktx_invalid(((int)zxv_as_number(zxv_method0(buffer, "get")) & 255) != magic[i]);
  }
  int order = ktx_int(buffer);
  ktx_invalid(order != 0x04030201 && order != 0x01020304);
  if (order != 0x04030201) {
    int big = u_is(zxv_method0(buffer, "order"), "BIG_ENDIAN");
    zxv_method1(buffer, "order", zxv_string(big ? "LITTLE_ENDIAN" : "BIG_ENDIAN"));
  }
  for (int i = 0; i < u_count(ktx_fields); i++) {
    u_number(self, ktx_fields[i], ktx_int(buffer));
  }
  if (u_num(self, "_levels") == 0) {
    u_number(self, "_levels", 1);
    u_set(self, "_mips", zxv_boolean(1));
  }
  int start = ktx_int(buffer) + nio_position(buffer);
  u_number(self, "_start", start);
  if (!packed) {
    for (int level = 0; level < u_num(self, "_levels"); level++) {
      start += ((ktx_int_at(buffer, start) + 3) & ~3) * (int)u_num(self, "_faces") + 4;
    }
    zxv_method1(buffer, "limit", zxv_number(start));
    zxv_method1(buffer, "position", zxv_number(0));
    zx_value direct = compressed_unsafe("newUnsafeByteBuffer", zxv_number(start));
    zxv_method1(direct, "order", zxv_method0(buffer, "order"));
    zxv_method1(direct, "put", buffer);
    u_set(self, "_data", direct);
  }
}

static zx_value ktx_part(zx_value buffer, int at, int size) {
  zxv_method1(buffer, "position", zxv_number(at));
  return zxv_method1(zxv_method0(buffer, "slice"), "limit", zxv_number(size));
}

static void ktx_hex_error(int target, int wanted) {
  char text[96];
  snprintf(text, sizeof text, "Invalid target requested : 0x%x, expecting : 0x%x",
           (unsigned)target, (unsigned)wanted);
  pixmap_error(text);
}

enum { KTX_2D = 3553, KTX_CUBE = 34067, KTX_FACE = 34069, KTX_OTHER = 0x1234 };

/* Which GL target the file is for. Only plain images and cubemaps have one. */
static int ktx_target(zx_value self) {
  int layers = u_num(self, "_layers"), faces = u_num(self, "_faces");
  int target = u_num(self, "_depth") > 0    ? KTX_OTHER
               : u_num(self, "_height") > 0 ? KTX_2D
                                            : KTX_OTHER;
  if (faces == 6) {
    if (target != KTX_2D) {
      pixmap_error("cube map needs 2D faces");
    }
    target = KTX_CUBE;
  } else if (faces != 1) {
    pixmap_error("numberOfFaces must be either 1 or 6");
  }
  if (layers > 0) {
    if (target == KTX_CUBE) {
      pixmap_error("No API for 3D and cube arrays yet");
    }
    target = KTX_OTHER;
  }
  if (target == KTX_OTHER) {
    pixmap_error("Unsupported texture format (only 2D texture are supported in LibGdx "
                 "for the time being)");
  }
  return target;
}

static void ktx_face(zx_value self, int target, int level, int compressed, int size,
                     zx_value data) {
  int width = (int)u_num(self, "_width") >> level,
      height = (int)u_num(self, "_height") >> level;
  zx_value wide = zxv_number(width > 1 ? width : 1),
           high = zxv_number(height > 1 ? height : 1), goal = zxv_number(target),
           step = zxv_number(level), internal = u_get(self, "_internal");
  if (!compressed) {
    source_gl("gl", "glTexImage2D",
              zxv_list(goal, step, internal, wide, high, zxv_number(0),
                       u_get(self, "_format"), u_get(self, "_type"), data));
  } else if (zxv_as_number(internal) == 36196 &&
             !source_extension("GL_OES_compressed_ETC1_RGB8_texture")) {
    zx_value image =
        etc_data_new(zxv_null(), zxv_list(wide, high, data, zxv_number(0)));
    zx_value pixmap = etc_decode_pixmap(image, PIXELS_RGB888);
    source_upload(goal, level, pixmap);
    zxv_method0(pixmap, "dispose");
  } else {
    source_gl("gl", "glCompressedTexImage2D",
              zxv_list(goal, step, internal, wide, high, zxv_number(0),
                       zxv_number(size), data));
  }
}

static void ktx_release(zx_value self) {
  if (!u_is_null(u_get(self, "_data"))) {
    compressed_unsafe("disposeUnsafeByteBuffer", u_get(self, "_data"));
  }
  u_set(self, "_data", zxv_null());
}

static void ktx_upload(zx_value self, int target) {
  zx_value buffer = u_get(self, "_data");
  if (u_is_null(buffer)) {
    pixmap_error("Call prepare() before calling consumeCompressedData()");
  }
  int type = u_num(self, "_type"), format = u_num(self, "_format"), only = -1;
  int compressed = !type || !format, faces = u_num(self, "_faces");
  if (compressed && type + format) {
    pixmap_error("either both or none of glType, glFormat must be zero");
  }
  int wanted = ktx_target(self);
  if (faces == 6) {
    if (target != KTX_CUBE) {
      if (target < KTX_FACE || target > KTX_FACE + 5) {
        pixmap_error(
            "You must specify either GL_TEXTURE_CUBE_MAP to bind all 6 faces of "
            "the cube or the requested face GL_TEXTURE_CUBE_MAP_POSITIVE_X and "
            "followings.");
      }
      only = target - KTX_FACE;
    }
    target = KTX_FACE;
  } else if (target != wanted) {
    ktx_hex_error(target, wanted);
  }
  zx_value previous = zxv_method1(zxv_import("./buffers.c", "BufferUtils"),
                                  "newIntBuffer", zxv_number(16));
  source_gl("gl", "glGetIntegerv", zxv_list(zxv_number(3317), previous));
  zx_value align = zxv_method1(previous, "get", zxv_number(0));
  if (zxv_as_number(align) != 4) {
    source_gl("gl", "glPixelStorei", zxv_list(zxv_number(3317), zxv_number(4)));
  }
  int at = u_num(self, "_start");
  for (int level = 0; level < u_num(self, "_levels"); level++) {
    int size = ktx_int_at(buffer, at), room = (size + 3) & ~3;
    at += 4;
    for (int face = 0; face < faces; face++, at += room) {
      if (only < 0 || only == face) {
        ktx_face(self, target + face, level, compressed, size,
                 ktx_part(buffer, at, room));
      }
    }
  }
  if (zxv_as_number(align) != 4) {
    source_gl("gl", "glPixelStorei", zxv_list(zxv_number(3317), align));
  }
  if (zxv_truth(u_get(self, "_mips"))) {
    source_gl("gl", "glGenerateMipmap", zxv_list(zxv_number(target)));
  }
  ktx_release(self);
}

static zx_value ktx_data(zx_value self, int wanted, int face) {
  zx_value buffer = u_get(self, "_data");
  int at = u_num(self, "_start"), faces = u_num(self, "_faces");
  for (int level = 0; level < u_num(self, "_levels"); level++) {
    int room = (ktx_int_at(buffer, at) + 3) & ~3;
    at += 4;
    if (level == wanted) {
      return face < 0 || face >= faces ? zxv_null()
                                       : ktx_part(buffer, at + face * room, room);
    }
    at += room * faces;
  }
  return zxv_null();
}

enum {
  KTX_CUBEMAP = FROM_TYPE + 1,
  KTX_RELEASE,
  KTX_LEVELS,
  KTX_FACES,
  KTX_INTERNAL,
  KTX_DATA
};

static zx_value ktx_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case FROM_PREPARED:
    return zxv_boolean(!u_is_null(u_get(self, "_data")));
  case FROM_PREPARE:
    ktx_prepare(self);
    break;
  case FROM_PIXMAP:
  case FROM_DISPOSE:
    source_no_pixmap();
  case FROM_CUSTOM:
    ktx_upload(self, u_int(args, 0));
    break;
  case KTX_CUBEMAP:
    ktx_upload(self, KTX_CUBE);
    break;
  case FROM_WIDTH:
    return u_get(self, "_width");
  case FROM_HEIGHT:
    return u_get(self, "_height");
  case FROM_FORMAT:
    pixmap_error("This TextureData implementation directly handles texture formats.");
  case FROM_MIPMAPS:
    return u_get(self, "_mips");
  case FROM_MANAGED:
    return zxv_boolean(1);
  case FROM_TYPE:
    return source_type("Custom");
  case KTX_RELEASE:
    ktx_release(self);
    break;
  case KTX_LEVELS:
    return u_get(self, "_levels");
  case KTX_FACES:
    return u_get(self, "_faces");
  case KTX_INTERNAL:
    return u_get(self, "_internal");
  case KTX_DATA:
    return ktx_data(self, u_int(args, 0), u_int(args, 1));
  }
  return zxv_undefined();
}

static zx_value ktx_new(zx_value context, zx_value args) {
  zx_value self =
      zxv_record("_file", u_at(args, 0), "_mips", u_at(args, 1), "_data", zxv_null());
  for (int i = 0; i < u_count(ktx_fields); i++) {
    u_number(self, ktx_fields[i], i > 4 && i < 8 ? -1 : 0);
  }
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "consumeCubemapData", "disposePreparedData", "getNumberOfMipMapLevels",
        "getNumberOfFaces",   "getGlInternalFormat", "getData"};
    for (int i = 0; i < u_count(source_names); i++) {
      gdx_share(methods, source_names[i], ktx_call, i, 0);
    }
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], ktx_call, KTX_CUBEMAP + i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.graphics.CubemapData");
  }
  zxv_set_prototype(self, methods);

  return source_identify(self, SOURCES "KTXTextureData");
}
#endif
