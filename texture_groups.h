#ifndef GDX_TEXTURE_GROUPS_H
#define GDX_TEXTURE_GROUPS_H
#include "texture_compressed.h"

/* Several images for one texture: the faces of a cube, the layers of an array and the
 * slices of a volume, from libGDX 1.14.2 (Apache-2.0). */
#define CUBE_SOURCE "com.badlogic.gdx.graphics.CubemapData"
#define ARRAY_SOURCE "com.badlogic.gdx.graphics.TextureArrayData"
#define VOLUME_SOURCE "com.badlogic.gdx.graphics.Texture3DData"

/* TextureData.Factory: the name of the file tells how to read it. */
static zx_value source_from_file(zx_value context, zx_value args) {
  zx_value file = u_at(args, 0);
  int n = gdx_count(args);
  zx_value format = n > 2 ? u_at(args, 1) : zxv_null(),
           mips = u_at(args, n > 2 ? 2 : 1);
  if (u_is_null(file)) {
    return zxv_null();
  }
  zx_value name = gdx_invoke(file, "name", zxv_array());
  if (zxv_truth(zxv_method1(name, "endsWith", zxv_string(".etc1")))) {
    return etc_source_new(zxv_null(), zxv_list(file, mips));
  }
  if (zxv_truth(zxv_method1(name, "endsWith", zxv_string(".ktx"))) ||
      zxv_truth(zxv_method1(name, "endsWith", zxv_string(".zktx")))) {
    return ktx_new(zxv_null(), zxv_list(file, mips));
  }
  zx_value pixmap = zxv_truth(zxv_method1(name, "endsWith", zxv_string(".cim")))
                        ? cim_load(zxv_null(), zxv_list(file))
                        : pixmap_new(zxv_null(), zxv_list(file));
  return source_new(zxv_number(SOURCE_FILE), zxv_list(file, pixmap, format, mips));
}

static zx_value source_of_pixmap(zx_value pixmap, zx_value mips, int dispose) {
  if (u_is_null(pixmap)) {
    return pixmap;
  }
  return source_new(zxv_number(SOURCE_PIXMAP),
                    zxv_list(pixmap, zxv_null(), mips, zxv_boolean(dispose)));
}

enum {
  CUBE_MANAGED,
  CUBE_LOAD,
  CUBE_COMPLETE,
  CUBE_FACE,
  CUBE_WIDTH,
  CUBE_HEIGHT,
  CUBE_PREPARED,
  CUBE_PREPARE,
  CUBE_UPLOAD
};

static int cube_complete(zx_value faces) {
  for (int i = 0; i < 6; i++) {
    if (u_is_null(u_at(faces, i))) {
      return 0;
    }
  }
  return 1;
}

/* The widest of the faces that count for one side. */
static zx_value cube_size(zx_value faces, int first, const char *getter) {
  double size = 0;
  for (int i = first; i < 6; i++) {
    zx_value face = u_at(faces, i);
    if ((first || i < 2 || i > 3) && !u_is_null(face)) {
      double next = zxv_as_number(gdx_invoke(face, getter, zxv_array()));
      size = next > size ? next : size;
    }
  }
  return zxv_number(size);
}

static void cube_upload(zx_value faces) {
  for (int i = 0; i < 6; i++) {
    zx_value face = u_at(faces, i), target = zxv_number(KTX_FACE + i);
    if (zxv_equal(zxv_method0(face, "getType"), source_type("Custom"))) {
      zxv_method1(face, "consumeCustomData", target);
      continue;
    }
    int owned = 0;
    zx_value pixmap = source_picture(face, &owned);
    source_gl("gl", "glPixelStorei", zxv_list(zxv_number(3317), zxv_number(1)));
    source_upload(target, 0, pixmap);
    if (owned) {
      zxv_method0(pixmap, "dispose");
    }
  }
}

static zx_value cube_call(zx_value binding, zx_value args) {
  zx_value faces = u_get(u_at(binding, 0), "_faces"), first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case CUBE_MANAGED:
    for (int i = 0; i < 6; i++) {
      if (!zxv_truth(gdx_invoke(u_at(faces, i), "isManaged", zxv_array()))) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  case CUBE_LOAD: {
    zx_value image = u_at(args, 1), no = zxv_boolean(0);
    int pixmap = u_is_null(image) || !u_is_undefined(u_get(image, "_raw"));
    zxv_set(faces, u_get(first, "index"),
            pixmap ? source_of_pixmap(image, no, 0)
                   : source_from_file(zxv_null(), zxv_list(image, no)));
    break;
  }
  case CUBE_COMPLETE:
    return zxv_boolean(cube_complete(faces));
  case CUBE_FACE:
    return zxv_get(faces, u_get(first, "index"));
  case CUBE_WIDTH:
    return cube_size(faces, 2, "getWidth");
  case CUBE_HEIGHT:
    return cube_size(faces, 0, "getHeight");
  case CUBE_PREPARED:
    return zxv_boolean(0);
  case CUBE_PREPARE:
    if (!cube_complete(faces)) {
      pixmap_error("You need to complete your cubemap data before using it");
    }
    for (int i = 0; i < 6; i++) {
      if (!zxv_truth(gdx_invoke(u_at(faces, i), "isPrepared", zxv_array()))) {
        gdx_invoke(u_at(faces, i), "prepare", zxv_array());
      }
    }
    break;
  case CUBE_UPLOAD:
    cube_upload(faces);
    break;
  }
  return zxv_undefined();
}

/* Six files, pixmaps or texture data, or a size for six blank images. */
static zx_value cube_new(zx_value context, zx_value args) {
  zx_value self = zxv_object(), faces = zxv_array(), mips = u_at(args, 6);
  mips = zxv_boolean(zxv_truth(mips));
  for (int i = 0; i < 6; i++) {
    zx_value face = u_is_undefined(u_at(args, i)) ? zxv_null() : u_at(args, i);
    if (zxv_is_number(u_at(args, 0))) {
      zx_value wide = u_at(args, i < 2 ? 2 : 0), high = u_at(args, i / 2 == 1 ? 2 : 1);
      face = source_of_pixmap(pixmap_blank(wide, high, u_at(args, 3)), mips, 1);
    } else if (!u_is_null(face) && !u_is_undefined(u_get(face, "_raw"))) {
      face = source_of_pixmap(face, mips, 0);
    } else if (!u_is_null(face) && u_is_function(u_get(face, "readBytes"))) {
      face = source_from_file(zxv_null(), zxv_list(face, mips));
    }
    u_push(faces, face);
  }
  u_set(self, "_faces", faces);

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "isManaged", "load",       "isComplete", "getTextureData",    "getWidth",
        "getHeight", "isPrepared", "prepare",    "consumeCubemapData"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], cube_call, i, 0);
    }
    gdx_implement(methods, CUBE_SOURCE);
    gdx_identify(methods, SOURCES "FacedCubemapData");
  }
  zxv_set_prototype(self, methods);

  return self;
}

enum {
  LAYERS_PREPARED,
  LAYERS_PREPARE,
  LAYERS_UPLOAD,
  LAYERS_WIDTH,
  LAYERS_HEIGHT,
  LAYERS_DEPTH,
  LAYERS_INTERNAL,
  LAYERS_TYPE,
  LAYERS_MANAGED
};

static void layers_prepare(zx_value self) {
  zx_value images = u_get(self, "_images"), width = zxv_number(-1), height = width;
  for (int i = 0; i < zxv_length(images); i++) {
    zx_value image = u_at(images, i);
    if (!zxv_truth(gdx_invoke(image, "isPrepared", zxv_array()))) {
      gdx_invoke(image, "prepare", zxv_array());
    }
    zx_value wide = gdx_invoke(image, "getWidth", zxv_array()),
             high = gdx_invoke(image, "getHeight", zxv_array());
    if (zxv_as_number(width) == -1) {
      width = wide;
      height = high;
    } else if (!zxv_equal(width, wide) || !zxv_equal(height, high)) {
      pixmap_error(
          "Error whilst preparing TextureArray: TextureArray Textures must have "
          "equal dimensions.");
    }
  }
  u_set(self, "_ready", zxv_boolean(1));
}

static void layers_upload(zx_value self) {
  zx_value images = u_get(self, "_images"), target = zxv_number(35866),
           zero = zxv_number(0);
  int custom = 0;
  for (int i = 0; i < zxv_length(images); i++) {
    zx_value image = u_at(images, i);
    if (zxv_equal(zxv_method0(image, "getType"), source_type("Custom"))) {
      zxv_method1(image, "consumeCustomData", target);
      custom = 1;
      continue;
    }
    int owned = 0;
    zx_value pixmap = source_picture(image, &owned);
    source_gl(
        "gl30", "glTexSubImage3D",
        zxv_list(target, zero, zero, zero, zxv_number(i),
                 zxv_method0(pixmap, "getWidth"), zxv_method0(pixmap, "getHeight"),
                 zxv_number(1), zxv_method0(pixmap, "getGLInternalFormat"),
                 zxv_method0(pixmap, "getGLType"), zxv_method0(pixmap, "getPixels")));
    if (owned) {
      zxv_method0(pixmap, "dispose");
    }
  }
  if (zxv_truth(u_get(self, "_mips")) && !custom) {
    source_gl("gl20", "glGenerateMipmap", zxv_list(target));
  }
}

static zx_value layers_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), images = u_get(self, "_images");
  switch (u_int(binding, 1)) {
  case LAYERS_PREPARED:
    return u_get(self, "_ready");
  case LAYERS_PREPARE:
    layers_prepare(self);
    break;
  case LAYERS_UPLOAD:
    layers_upload(self);
    break;
  case LAYERS_WIDTH:
    return gdx_invoke(u_at(images, 0), "getWidth", zxv_array());
  case LAYERS_HEIGHT:
    return gdx_invoke(u_at(images, 0), "getHeight", zxv_array());
  case LAYERS_DEPTH:
    return zxv_number(zxv_length(images));
  case LAYERS_INTERNAL:
    return zxv_method1(pixmap_kinds("Format"), "toGlFormat", u_get(self, "_format"));
  case LAYERS_TYPE:
    return zxv_method1(pixmap_kinds("Format"), "toGlType", u_get(self, "_format"));
  case LAYERS_MANAGED:
    for (int i = 0; i < zxv_length(images); i++) {
      if (!zxv_truth(gdx_invoke(u_at(images, i), "isManaged", zxv_array()))) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  }
  return zxv_undefined();
}

/* The items from place AT, given one by one or as one array. */
static zx_value group_items(zx_value args, int at) {
  zx_value first = u_at(args, at);
  return zxv_is_array(first) ? first : zxv_range(args, at, zxv_length(args));
}

static zx_value layers_new(zx_value context, zx_value args) {
  zx_value self = zxv_object(), images = zxv_array(), items = group_items(args, 2);
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value item = u_at(items, i);
    int file = !u_is_null(item) && u_is_function(u_get(item, "readBytes"));
    u_push(images, file ? source_from_file(zxv_null(),
                                           zxv_list(item, u_at(args, 0), u_at(args, 1)))
                        : item);
  }
  u_set(self, "_format", u_at(args, 0));
  u_set(self, "_mips", u_at(args, 1));
  u_set(self, "_images", images);
  u_set(self, "_ready", zxv_boolean(0));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "isPrepared",        "prepare",   "consumeTextureArrayData",
        "getWidth",          "getHeight", "getDepth",
        "getInternalFormat", "getGLType", "isManaged"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], layers_call, i, 0);
    }
    gdx_implement(methods, ARRAY_SOURCE);
    gdx_identify(methods, SOURCES "FileTextureArrayData");
  }
  zxv_set_prototype(self, methods);

  return self;
}

enum {
  VOLUME_PREPARED,
  VOLUME_PREPARE,
  VOLUME_MIPS,
  VOLUME_MANAGED,
  VOLUME_PIXELS,
  VOLUME_UPLOAD
};

static int volume_channels(int format) {
  switch (format) {
  case 6403:
  case 36244:
  case 6409:
  case 6406:
    return 1;
  case 33319:
  case 33320:
  case 6410:
    return 2;
  case 6407:
  case 36248:
    return 3;
  case 6408:
  case 36249:
    return 4;
  }
  return 0;
}

static int volume_bytes(int type) {
  switch (type) {
  case 5121:
  case 5120:
    return 1;
  case 5123:
  case 5122:
  case 5131:
    return 2;
  case 5125:
  case 5124:
  case 5126:
    return 4;
  }
  return 0;
}

static void volume_unknown(const char *text, zx_value value) {
  pixmap_fail("GdxRuntimeException", zxv_concat(zxv_string(text), zxv_to_string(value)),
              zxv_null());
}

static zx_value volume_pixels(zx_value self) {
  if (u_is_null(u_get(self, "_pixels"))) {
    int channels = volume_channels(u_num(self, "_format")),
        bytes = volume_bytes(u_num(self, "_type"));
    if (!channels) {
      volume_unknown("unsupported glFormat: ", u_get(self, "_format"));
    }
    if (!bytes) {
      volume_unknown("unsupported glType: ", u_get(self, "_type"));
    }
    double count =
        u_num(self, "_width") * u_num(self, "_height") * u_num(self, "_depth");
    u_set(self, "_pixels", pixmap_buffer((int)(count * channels * bytes)));
  }
  return u_get(self, "_pixels");
}

static zx_value volume_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case VOLUME_PREPARED:
    return zxv_boolean(1);
  case VOLUME_MIPS:
    return zxv_boolean(0);
  case VOLUME_MANAGED:
    return zxv_boolean(!u_is_null(u_get(self, "_pixels")));
  case VOLUME_PIXELS:
    return volume_pixels(self);
  case VOLUME_UPLOAD:
    source_gl("gl30", "glTexImage3D",
              zxv_list(zxv_number(32879), u_get(self, "_level"),
                       u_get(self, "_internal"), u_get(self, "_width"),
                       u_get(self, "_height"), u_get(self, "_depth"), zxv_number(0),
                       u_get(self, "_format"), u_get(self, "_type"),
                       u_get(self, "_pixels")));
  }
  return zxv_undefined();
}

static zx_value volume_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("_pixels", zxv_null());
  static const char *const keys[] = {"_width",  "_height",   "_depth", "_level",
                                     "_format", "_internal", "_type"};
  static const char *const getters[] = {
      "getWidth",    "getHeight",         "getDepth", "getMipMapLevel",
      "getGLFormat", "getInternalFormat", "getGLType"};
  for (int i = 0; i < u_count(keys); i++) {
    u_set(self, keys[i], u_at(args, i));
    u_set(self, getters[i],
          zxv_bind(source_field, zxv_list(self, zxv_string(keys[i]))));
  }

  zx_value methods;
  if (gdx_class(self, "volume", 0, &methods)) {
    static const char *const names[] = {"isPrepared", "prepare",   "useMipMaps",
                                        "isManaged",  "getPixels", "consume3DData"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], volume_call, i, 0);
    }
    gdx_implement(methods, VOLUME_SOURCE);
    gdx_identify(methods, SOURCES "CustomTexture3DData");
  }

  return self;
}

static zx_value factory_class(const char *owner, const char *name, const char *method,
                              zx_value load) {
  zx_value type = zxv_bind(source_static_new, zxv_string(name)), result = zxv_object();
  u_set(type, method, load);
  u_set(result, "Factory",
        gdx_register(type, name, GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL));
  return gdx_register(result, owner, 0, NULL);
}

static zx_value mipmap_class(void) {
  zx_value type = zxv_object();
  u_set(type, "generateMipMap", zxv_bind(source_mipmap, zxv_null()));
  u_set(type, "setUseHardwareMipMap", zxv_bind(source_mipmap_mode, zxv_null()));
  return gdx_register(type, SOURCES "MipMapGenerator", 0, NULL);
}
#endif
