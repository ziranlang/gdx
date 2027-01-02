#ifndef GDX_TEXTURE_SOURCES_H
#define GDX_TEXTURE_SOURCES_H
#include "pixmap_files.h"

/* What a texture can load its image from, and how that reaches the driver, from
 * libGDX 1.14.2 (Apache-2.0). */
#define SOURCES "com.badlogic.gdx.graphics.glutils."
#define TEXTURE_SOURCE "com.badlogic.gdx.graphics.TextureData"

static int hardware_mipmaps = 1;

static zx_value source_gl(const char *level, const char *name, zx_value args) {
  zx_value driver = u_get(services, level);
  if (u_is_null(driver) || u_is_undefined(driver)) {
    pixmap_error("A GL driver is required");
  }
  return gdx_invoke(driver, name, args);
}

static int source_extension(const char *name) {
  return zxv_truth(gdx_invoke(u_get(services, "graphics"), "supportsExtension",
                              zxv_list(zxv_string(name))));
}

/* Whether the app runs on one of the platforms in a space separated list. */
static int source_platform(const char *names) {
  zx_value app = u_get(services, "app");
  if (u_is_null(app) || u_is_undefined(app)) {
    return 0;
  }
  zx_value type = gdx_invoke(app, "getType", zxv_array());
  zx_value name = zxv_concat(zxv_method0(type, "name"), zxv_string(" "));
  return zxv_find(zxv_string(names), name, 0) >= 0;
}

static void source_upload(zx_value target, int level, zx_value pixmap) {
  source_gl(
      "gl", "glTexImage2D",
      zxv_list(target, zxv_number(level), zxv_method0(pixmap, "getGLInternalFormat"),
               zxv_method0(pixmap, "getWidth"), zxv_method0(pixmap, "getHeight"),
               zxv_number(0), zxv_method0(pixmap, "getGLFormat"),
               zxv_method0(pixmap, "getGLType"), zxv_method0(pixmap, "getPixels")));
}

/* Halve the image until one pixel is left, and upload every size. */
static void source_shrink(zx_value target, zx_value pixmap, int width, int height) {
  source_upload(target, 0, pixmap);
  if (u_is_null(u_get(services, "gl20")) && width != height) {
    pixmap_error("texture width and height must be square when using mipmapping.");
  }
  for (int level = 1;; level++) {
    zx_value from = u_get(pixmap, "_raw"), format = zxv_method0(pixmap, "getFormat");
    int wide = u_num(from, "_width") / 2, high = u_num(from, "_height") / 2;
    if (level > 1 && !wide && !high) {
      break;
    }
    if (level > 1) {
      wide = wide ? wide : 1;
      high = high ? high : 1;
    }
    zx_value next = pixmap_blank(zxv_number(wide), zxv_number(high), format);
    zx_value raw = u_get(next, "_raw");
    RasterArea area = {0, 0, u_num(from, "_width"), u_num(from, "_height")};
    RasterArea place = {0, 0, wide, high};
    u_number(raw, "_blend", 0);
    raw_blit(raw, from, area, place);
    source_upload(target, level, next);
    pixmap = next;
  }
}

static zx_value source_mipmap(zx_value context, zx_value args) {
  int start = zxv_is_number(u_at(args, 0));
  zx_value target = start ? u_at(args, 0) : zxv_number(3553);
  zx_value pixmap = u_at(args, start);
  int hardware = hardware_mipmaps && (source_platform("Android WebGL iOS ") ||
                                      source_extension("GL_ARB_framebuffer_object") ||
                                      source_extension("GL_EXT_framebuffer_object") ||
                                      !u_is_null(u_get(services, "gl30")));
  if (hardware) {
    source_upload(target, 0, pixmap);
    source_gl("gl20", "glGenerateMipmap", zxv_list(target));
  } else {
    source_shrink(target, pixmap, u_int(args, start + 1), u_int(args, start + 2));
  }
  return zxv_undefined();
}

static zx_value source_mipmap_mode(zx_value context, zx_value args) {
  hardware_mipmaps = zxv_truth(u_at(args, 0));
  return zxv_undefined();
}

static zx_value source_type(const char *name) {
  return u_get(zxv_import("./contracts.c", "TextureDataType"), name);
}

/* The image in the format that DATA asks for. OWNED tells who must dispose it. */
static zx_value source_picture(zx_value data, int *owned) {
  zx_value pixmap = zxv_method0(data, "consumePixmap");
  *owned = zxv_truth(zxv_method0(data, "disposePixmap"));
  zx_value format = zxv_method0(data, "getFormat");
  if (zxv_equal(format, zxv_method0(pixmap, "getFormat"))) {
    return pixmap;
  }
  zx_value from = u_get(pixmap, "_raw");
  zx_value next = pixmap_blank(u_get(from, "_width"), u_get(from, "_height"), format);
  RasterArea area = {0, 0, u_num(from, "_width"), u_num(from, "_height")};
  u_number(u_get(next, "_raw"), "_blend", 0);
  raw_blit(u_get(next, "_raw"), from, area, area);
  if (zxv_truth(zxv_method0(data, "disposePixmap"))) {
    zxv_method0(pixmap, "dispose");
  }
  *owned = 1;
  return next;
}

/* GLTexture.uploadImageData */
static zx_value source_send(zx_value context, zx_value args) {
  zx_value target = u_at(args, 0), data = u_at(args, 1), level = u_at(args, 2);
  if (u_is_null(data)) {
    return zxv_undefined();
  }
  if (!zxv_truth(zxv_method0(data, "isPrepared"))) {
    zxv_method0(data, "prepare");
  }
  if (zxv_equal(zxv_method0(data, "getType"), source_type("Custom"))) {
    zxv_method1(data, "consumeCustomData", target);
    return zxv_undefined();
  }
  int owned = 0;
  zx_value pixmap = source_picture(data, &owned);
  source_gl("gl", "glPixelStorei", zxv_list(zxv_number(3317), zxv_number(1)));
  if (zxv_truth(zxv_method0(data, "useMipMaps"))) {
    source_mipmap(zxv_null(), zxv_list(target, pixmap, zxv_method0(pixmap, "getWidth"),
                                       zxv_method0(pixmap, "getHeight")));
  } else {
    source_upload(target, u_is_undefined(level) ? 0 : (int)zxv_as_number(level),
                  pixmap);
  }
  if (owned) {
    zxv_method0(pixmap, "dispose");
  }
  return zxv_undefined();
}

enum { SOURCE_PIXMAP, SOURCE_FILE, SOURCE_FLOATS, SOURCE_MIPS, SOURCE_KINDS };

enum {
  FROM_PREPARED,
  FROM_PREPARE,
  FROM_PIXMAP,
  FROM_DISPOSE,
  FROM_CUSTOM,
  FROM_WIDTH,
  FROM_HEIGHT,
  FROM_FORMAT,
  FROM_MIPMAPS,
  FROM_MANAGED,
  FROM_TYPE
};

static const char *source_names[] = {
    "isPrepared",        "prepare",   "consumePixmap", "disposePixmap",
    "consumeCustomData", "getWidth",  "getHeight",     "getFormat",
    "useMipMaps",        "isManaged", "getType"};

static void source_no_upload(void) {
  pixmap_error("This TextureData implementation does not upload data itself");
}

static void source_no_pixmap(void) {
  pixmap_error("This TextureData implementation does not return a Pixmap");
}

static zx_value source_pixmap_call(zx_value self, int op) {
  zx_value pixmap = u_get(self, "_pixmap");
  switch (op) {
  case FROM_PREPARED:
    return zxv_boolean(1);
  case FROM_PREPARE:
    pixmap_error(
        "prepare() must not be called on a PixmapTextureData instance as it is "
        "already prepared.");
  case FROM_PIXMAP:
    return pixmap;
  case FROM_DISPOSE:
    return u_get(self, "_dispose");
  case FROM_CUSTOM:
    source_no_upload();
  case FROM_WIDTH:
    return zxv_method0(pixmap, "getWidth");
  case FROM_HEIGHT:
    return zxv_method0(pixmap, "getHeight");
  case FROM_FORMAT:
    return u_get(self, "_format");
  case FROM_MIPMAPS:
    return u_get(self, "_mips");
  case FROM_MANAGED:
    return u_get(self, "_managed");
  }
  return source_type("Pixmap");
}

static void source_measure(zx_value self) {
  zx_value pixmap = u_get(self, "_pixmap");
  u_set(self, "_width", zxv_method0(pixmap, "getWidth"));
  u_set(self, "_height", zxv_method0(pixmap, "getHeight"));
  if (u_is_null(u_get(self, "_format"))) {
    u_set(self, "_format", zxv_method0(pixmap, "getFormat"));
  }
}

static zx_value source_file_call(zx_value self, int op) {
  switch (op) {
  case FROM_PREPARED:
    return u_get(self, "_ready");
  case FROM_PREPARE: {
    if (zxv_truth(u_get(self, "_ready"))) {
      pixmap_error("Already prepared");
    }
    if (u_is_null(u_get(self, "_pixmap"))) {
      zx_value file = u_get(self, "_file"),
               end = gdx_invoke(file, "extension", zxv_array());
      u_set(self, "_pixmap",
            u_is(end, "cim") ? cim_load(zxv_null(), zxv_list(file))
                             : pixmap_new(zxv_null(), zxv_list(file)));
      source_measure(self);
    }
    u_set(self, "_ready", zxv_boolean(1));
    return zxv_undefined();
  }
  case FROM_PIXMAP: {
    if (!zxv_truth(u_get(self, "_ready"))) {
      pixmap_error("Call prepare() before calling getPixmap()");
    }
    zx_value pixmap = u_get(self, "_pixmap");
    u_set(self, "_ready", zxv_boolean(0));
    u_set(self, "_pixmap", zxv_null());
    return pixmap;
  }
  case FROM_CUSTOM:
    source_no_upload();
  case FROM_WIDTH:
    return u_get(self, "_width");
  case FROM_HEIGHT:
    return u_get(self, "_height");
  case FROM_FORMAT:
    return u_get(self, "_format");
  case FROM_MIPMAPS:
    return u_get(self, "_mips");
  case FROM_TYPE:
    return source_type("Pixmap");
  }
  return zxv_boolean(1);
}

/* Desktop drivers take the exact number of channels; the others always take four. */
static int source_float_channels(zx_value self) {
  zx_value version =
      gdx_invoke(u_get(services, "graphics"), "getGLVersion", zxv_array());
  if (!u_is(zxv_method0(zxv_method0(version, "getType"), "name"), "OpenGL")) {
    return 4;
  }
  switch ((int)u_num(self, "_internal")) {
  case 34843:
  case 34837:
    return 3;
  case 33327:
  case 33328:
    return 2;
  case 33325:
  case 33326:
    return 1;
  }
  return 4;
}

static void source_float_upload(zx_value self, zx_value target) {
  int modern = zxv_truth(
      gdx_invoke(u_get(services, "graphics"), "isGL30Available", zxv_array()));
  int mobile =
      source_platform("Android iOS ") || (source_platform("WebGL ") && !modern);
  if (mobile && !source_extension("OES_texture_float")) {
    pixmap_error("Extension OES_texture_float not supported!");
  }
  if (!mobile && !modern && !source_extension("GL_ARB_texture_float")) {
    pixmap_error("Extension GL_ARB_texture_float not supported!");
  }
  zx_value rgba = zxv_number(6408);
  source_gl("gl", "glTexImage2D",
            zxv_list(target, zxv_number(0), mobile ? rgba : u_get(self, "_internal"),
                     u_get(self, "_width"), u_get(self, "_height"), zxv_number(0),
                     mobile ? rgba : u_get(self, "_format"), zxv_number(5126),
                     u_get(self, "_buffer")));
}

static zx_value source_float_call(zx_value self, int op, zx_value args) {
  switch (op) {
  case FROM_PREPARED:
    return u_get(self, "_ready");
  case FROM_PREPARE:
    if (zxv_truth(u_get(self, "_ready"))) {
      pixmap_error("Already prepared");
    }
    if (!zxv_truth(u_get(self, "_gpu"))) {
      double count = u_num(self, "_width") * u_num(self, "_height");
      u_set(self, "_buffer",
            zxv_method1(zxv_import("./buffers.c", "BufferUtils"), "newFloatBuffer",
                        zxv_number(count * source_float_channels(self))));
    }
    u_set(self, "_ready", zxv_boolean(1));
    break;
  case FROM_CUSTOM:
    source_float_upload(self, u_at(args, 0));
    break;
  case FROM_PIXMAP:
  case FROM_DISPOSE:
    source_no_pixmap();
  case FROM_WIDTH:
    return u_get(self, "_width");
  case FROM_HEIGHT:
    return u_get(self, "_height");
  case FROM_FORMAT:
    return pixmap_enum("Format", "RGBA8888");
  case FROM_TYPE:
    return source_type("Custom");
  default:
    return zxv_boolean(op == FROM_MANAGED);
  }
  return zxv_undefined();
}

static zx_value source_mips_call(zx_value self, int op, zx_value args) {
  zx_value images = u_get(self, "_images");
  switch (op) {
  case FROM_PREPARE:
    return zxv_undefined();
  case FROM_PIXMAP:
    pixmap_error("It's compressed, use the compressed method");
  case FROM_CUSTOM:
    for (int i = 0; i < zxv_length(images); i++) {
      source_send(zxv_null(), zxv_list(u_at(args, 0), u_at(images, i), zxv_number(i)));
    }
    return zxv_undefined();
  case FROM_WIDTH:
  case FROM_HEIGHT:
  case FROM_FORMAT:
    return gdx_invoke(u_at(images, 0), source_names[op], zxv_array());
  case FROM_TYPE:
    return source_type("Custom");
  }
  return zxv_boolean(op == FROM_PREPARED || op == FROM_MANAGED);
}

static zx_value source_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  switch (u_int(binding, 2)) {
  case SOURCE_PIXMAP:
    return source_pixmap_call(self, op);
  case SOURCE_FILE:
    return source_file_call(self, op);
  case SOURCE_FLOATS:
    return source_float_call(self, op, args);
  }
  return source_mips_call(self, op, args);
}

static zx_value source_identify(zx_value self, const char *name) {
  gdx_implement(self, TEXTURE_SOURCE);
  return gdx_identify(self, name);
}

static zx_value source_field(zx_value binding, zx_value args) {
  return zxv_get(u_at(binding, 0), u_at(binding, 1));
}

static zx_value source_text(zx_value self, zx_value args) {
  return gdx_invoke(u_get(self, "_file"), "toString", zxv_array());
}

static const char *source_classes[] = {
    SOURCES "PixmapTextureData", SOURCES "FileTextureData", SOURCES "FloatTextureData",
    SOURCES "MipMapTextureData"};

static zx_value source_new(zx_value kind, zx_value args) {
  zx_value self = zxv_object();
  int type = zxv_as_number(kind);
  if (type == SOURCE_PIXMAP) {
    zx_value format = u_at(args, 1);
    u_set(self, "_pixmap", u_at(args, 0));
    u_set(self, "_format",
          u_is_null(format) ? zxv_method0(u_at(args, 0), "getFormat") : format);
    u_set(self, "_mips", u_at(args, 2));
    u_set(self, "_dispose", u_at(args, 3));
    u_set(self, "_managed", zxv_boolean(zxv_truth(u_at(args, 4))));
  } else if (type == SOURCE_FILE) {
    static const char *const keys[] = {"_file", "_pixmap", "_format", "_mips"};
    for (int i = 0; i < u_count(keys); i++) {
      u_set(self, keys[i], u_at(args, i));
    }
    u_number(self, "_width", 0);
    u_number(self, "_height", 0);
    u_set(self, "_ready", zxv_boolean(0));
    if (!u_is_null(u_at(args, 1))) {
      source_measure(self);
    }
  } else if (type == SOURCE_FLOATS) {
    static const char *const keys[] = {"_width",  "_height", "_internal",
                                       "_format", "_type",   "_gpu"};
    for (int i = 0; i < u_count(keys); i++) {
      u_set(self, keys[i], u_at(args, i));
    }
    u_set(self, "_buffer", zxv_null());
    u_set(self, "_ready", zxv_boolean(0));
  } else {
    zx_value images = args;
    if (zxv_length(args) == 1 && zxv_is_array(u_at(args, 0))) {
      images = u_at(args, 0);
    }
    u_set(self, "_images", zxv_method0(images, "slice"));
  }
  zx_value methods;
  if (gdx_class(self, "source", type, &methods)) {
    for (int i = 0; i < u_count(source_names); i++) {
      gdx_share(methods, source_names[i], source_call, i, type);
    }
    if (type == SOURCE_FILE) {
      gdx_share_with(methods, "getFileHandle", source_field,
                     zxv_list(zxv_string("_file")));
      gdx_share_self(methods, "toString", source_text);
    } else if (type == SOURCE_FLOATS) {
      gdx_share_with(methods, "getBuffer", source_field,
                     zxv_list(zxv_string("_buffer")));
    }
  }

  return source_identify(self, source_classes[type]);
}

static zx_value source_class(int kind) {
  return gdx_register(zxv_bind(source_new, zxv_number(kind)), source_classes[kind], 0,
                      TEXTURE_SOURCE);
}

static zx_value source_static_new(zx_value name, zx_value args) {
  zx_value self = zxv_object(), key = name;
  zxv_set(self, gdx_marker(key), zxv_boolean(1));
  u_set(self, "__gdxConcreteClass", key);
  return self;
}
#endif
