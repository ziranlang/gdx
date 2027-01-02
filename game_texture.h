#ifndef GDX_GAME_TEXTURE_H
#define GDX_GAME_TEXTURE_H
#include "type_registry.h"

/* Textures of the GL driver: plain images, cubemaps, arrays and volumes. They have no
 * ZX image resource, so the UI image batch cannot draw them. */
#define TEXTURE_DATA_NAME "com.badlogic.gdx.graphics.TextureData"
#define ONLY_DATA_NAME "com.badlogic.gdx.graphics.glutils.GLOnlyTextureData"
#define GL_TEXTURE_NAME "com.badlogic.gdx.graphics.GLTexture"
#define TEXTURE_NAME "com.badlogic.gdx.graphics.Texture"

static void texture_error(const char *message) {
  zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                       zxv_string(message)));
}

static zx_value texture_driver(void) {
  zx_value gl = u_get(services, "gl");
  if (u_is_null(gl)) {
    texture_error("A GL driver is required");
  }
  return gl;
}

/* The function that pixmaps.c leaves for textures. */
static zx_value texture_upload(zx_value context, zx_value args) {
  return zxv_invoke_values(u_get(services, "uploadImageData"), args);
}

static void texture_bind(zx_value self, zx_value unit) {
  if (!u_is_undefined(unit)) {
    surface_call("glActiveTexture", zxv_list(zxv_number(33984 + zxv_as_number(unit))));
  }
  surface_call("glBindTexture",
               zxv_list(u_get(self, "glTarget"), u_get(self, "glHandle")));
}

static void texture_params(zx_value self, zx_value args, int wrap, int unsafe) {
  static const char *const keys[] = {"minFilter", "magFilter", "uWrap", "vWrap"};
  static const int parameters[] = {10241, 10240, 10242, 10243};
  int start = wrap ? 2 : 0;
  if (!unsafe) {
    u_set(self, keys[start], u_at(args, 0));
    u_set(self, keys[start + 1], u_at(args, 1));
    texture_bind(self, zxv_undefined());
  }
  for (int i = 0; i < 2; i++) {
    zx_value value = u_at(args, i);
    const char *key = keys[start + i];
    if (unsafe && (u_is_null(value) ||
                   (!zxv_truth(u_at(args, 2)) && zxv_equal(u_get(self, key), value)))) {
      continue;
    }
    if (u_is_null(value)) {
      zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
    }
    surface_call("glTexParameteri",
                 zxv_list(u_get(self, "glTarget"), zxv_number(parameters[start + i]),
                          zxv_method0(value, "getGLEnum")));
    if (unsafe) {
      u_set(self, key, value);
    }
  }
}

static zx_value graphics_extension(zx_value context, zx_value args) {
  zx_value gl = u_get(services, "gl20");
  if (u_is_null(gl)) {
    return zxv_boolean(0);
  }
  zx_value extensions = zxv_method1(gl, "glGetString", zxv_number(7939));
  if (u_is_null(extensions)) {
    return zxv_boolean(0);
  }
  zx_value words = zxv_method1(extensions, "split", zxv_string(" "));
  for (int i = 0; i < zxv_length(words); i++) {
    if (zxv_equal(u_at(words, i), u_at(args, 0))) {
      return zxv_boolean(1);
    }
  }
  return zxv_boolean(0);
}

static float texture_max_anisotropy;

static zx_value texture_max_filter(zx_value context, zx_value args) {
  if (texture_max_anisotropy <= 0) {
    zx_value graphics = u_get(services, "graphics");
    if (zxv_truth(zxv_method1(graphics, "supportsExtension",
                              zxv_string("GL_EXT_texture_filter_anisotropic")))) {
      zx_value values = zxv_array();
      gdx_extend(values, 16, zxv_number(0));
      zxv_method2(u_get(services, "gl20"), "glGetFloatv", zxv_number(34047), values);
      texture_max_anisotropy = u_at_number(values, 0);
    } else {
      texture_max_anisotropy = 1;
    }
  }
  return zxv_number(texture_max_anisotropy);
}

static zx_value texture_anisotropy(zx_value self, zx_value args, int unsafe) {
  float max = zxv_as_number(texture_max_filter(self, args));
  if (max == 1) {
    return zxv_number(1);
  }
  float level = u_at_number(args, 0), previous = u_num(self, "anisotropy");
  if (level > max) {
    level = max;
  }
  if ((!unsafe || !zxv_truth(u_at(args, 1))) && fabsf(level - previous) <= 0.1f) {
    return zxv_number(unsafe ? previous : level);
  }
  if (!unsafe) {
    texture_bind(self, zxv_undefined());
  }
  zxv_method3(u_get(services, "gl20"), "glTexParameterf", zxv_number(3553),
              zxv_number(34046), zxv_number(level));
  u_number(self, "anisotropy", level);
  return zxv_number(level);
}

/* The textures of one kind that a driver without its context must load again, for each
 * app. A manager that loaded some of them then loads those. */
static zx_value texture_shelf(zx_value state, zx_value app, int make) {
  zx_value shelves = u_get(state, "shelves");
  for (int i = 0; i < zxv_length(shelves); i++) {
    if (zxv_equal(u_at(u_at(shelves, i), 0), app)) {
      return u_at(u_at(shelves, i), 1);
    }
  }
  zx_value list = make ? zxv_array() : zxv_null();
  if (make) {
    u_push(shelves, zxv_list(app, list));
  }
  return list;
}

static void texture_forget(zx_value list, zx_value item) {
  double at = u_is_null(list) ? -1 : zxv_index(list, item, 0);
  if (at >= 0) {
    zxv_splice(list, at, 1, zxv_undefined());
  }
}

enum { TEXTURE_2D, TEXTURE_CUBE, TEXTURE_ARRAY, TEXTURE_VOLUME };

static int texture_kind(zx_value self) {
  switch ((int)u_num(self, "glTarget")) {
  case 34067:
    return TEXTURE_CUBE;
  case 35866:
    return TEXTURE_ARRAY;
  case 32879:
    return TEXTURE_VOLUME;
  }
  return TEXTURE_2D;
}

static void texture_force(zx_value self) {
  zx_value yes = zxv_boolean(1);
  texture_params(
      self, zxv_list(u_get(self, "minFilter"), u_get(self, "magFilter"), yes), 0, 1);
  texture_params(self, zxv_list(u_get(self, "uWrap"), u_get(self, "vWrap"), yes), 1, 1);
  texture_anisotropy(self, zxv_list(u_get(self, "anisotropy"), yes), 1);
}

static void texture_depth_wrap(zx_value self, zx_value mode) {
  surface_call("glTexParameteri", zxv_list(u_get(self, "glTarget"), zxv_number(32882),
                                           zxv_method0(mode, "getGLEnum")));
}

static void texture_calm(zx_value self, int kind) {
  texture_params(self, zxv_list(u_get(self, "minFilter"), u_get(self, "magFilter")), 0,
                 0);
  texture_params(self, zxv_list(u_get(self, "uWrap"), u_get(self, "vWrap")), 1, 0);
  if (kind == TEXTURE_VOLUME) {
    texture_depth_wrap(self, u_get(self, "rWrap"));
  }
}

static void texture_prepare(zx_value data) {
  if (!zxv_truth(zxv_method0(data, "isPrepared"))) {
    zxv_method0(data, "prepare");
  }
}

static void texture_load(zx_value self, zx_value data) {
  int kind = texture_kind(self);
  zx_value old = u_get(self, "data"), target = u_get(self, "glTarget"),
           zero = zxv_number(0);
  if (kind != TEXTURE_CUBE) {
    if (!u_is_null(old) &&
        !zxv_equal(zxv_method0(data, "isManaged"), zxv_method0(old, "isManaged"))) {
      texture_error("New data must have the same managed status as the old data");
    }
    u_set(self, "data", data);
  }
  if (kind == TEXTURE_ARRAY) {
    texture_bind(self, zxv_undefined());
    zx_value format = zxv_method0(data, "getInternalFormat");
    zxv_call_receiver(
        u_get(u_get(services, "gl30"), "glTexImage3D"), u_get(services, "gl30"),
        zxv_list(target, zero, format, zxv_method0(data, "getWidth"),
                 zxv_method0(data, "getHeight"), zxv_method0(data, "getDepth"), zero,
                 format, zxv_method0(data, "getGLType"), zxv_null()));
    texture_prepare(data);
    zxv_method0(data, "consumeTextureArrayData");
    texture_calm(self, kind);
  } else if (kind == TEXTURE_VOLUME) {
    texture_bind(self, zxv_undefined());
    texture_prepare(data);
    zxv_method0(data, "consume3DData");
    texture_calm(self, kind);
  } else {
    texture_prepare(data);
    texture_bind(self, zxv_undefined());
    if (kind == TEXTURE_CUBE) {
      texture_force(self);
      zxv_method0(data, "consumeCubemapData");
    } else {
      texture_upload(self, zxv_list(zxv_number(3553), data));
      texture_force(self);
    }
  }
  surface_call("glBindTexture", zxv_list(target, zero));
}

static void texture_reload(zx_value self) {
  if (!zxv_truth(gdx_invoke(self, "isManaged", zxv_array()))) {
    static const char *const names[] = {"Tried to reload unmanaged Texture",
                                        "Tried to reload an unmanaged Cubemap",
                                        "Tried to reload an unmanaged TextureArray",
                                        "Tried to reload an unmanaged TextureArray"};
    texture_error(names[texture_kind(self)]);
  }
  u_set(self, "glHandle", zxv_method0(texture_driver(), "glGenTexture"));
  texture_load(self, u_get(self, "data"));
}

static zx_value texture_delete(zx_value self, zx_value args) {
  if (u_num(self, "glHandle") != 0) {
    surface_call("glDeleteTexture", zxv_list(u_get(self, "glHandle")));
    u_number(self, "glHandle", 0);
  }
  return zxv_undefined();
}

enum {
  T_BIND,
  T_FILTER,
  T_UNSAFE_FILTER,
  T_WRAP,
  T_UNSAFE_WRAP,
  T_ANISO,
  T_UNSAFE_ANISO,
  T_LOAD,
  T_DISPOSE,
  T_WIDTH,
  T_HEIGHT,
  T_DEPTH,
  T_MANAGED,
  T_DRAW,
  T_TEXT,
  T_UPLOAD
};

/* Object identity is independent of GL handles, which the driver can reuse. */
static zx_value texture_hash(zx_value self, zx_value args) {
  static unsigned next = 0;
  if (u_is_undefined(u_get(self, "__gdxIdentityHash"))) {
    u_number(self, "__gdxIdentityHash", ++next);
  }
  return u_get(self, "__gdxIdentityHash");
}

static void texture_draw(zx_value self, zx_value args) {
  zx_value pixmap = u_at(args, 0);
  if (zxv_truth(zxv_method0(u_get(self, "data"), "isManaged"))) {
    texture_error("can't draw to a managed texture");
  }
  texture_bind(self, zxv_undefined());
  surface_call(
      "glTexSubImage2D",
      zxv_list(u_get(self, "glTarget"), zxv_number(0), u_at(args, 1), u_at(args, 2),
               zxv_method0(pixmap, "getWidth"), zxv_method0(pixmap, "getHeight"),
               zxv_method0(pixmap, "getGLFormat"), zxv_method0(pixmap, "getGLType"),
               zxv_method0(pixmap, "getPixels")));
}

static zx_value texture_text(zx_value self) {
  zx_value data = u_get(self, "data");
  if (u_is_object(data) && u_is_function(u_get(data, "getFileHandle"))) {
    return gdx_invoke(data, "toString", zxv_array());
  }
  zx_value hash =
      zxv_method1(texture_hash(self, zxv_null()), "toString", zxv_number(16));
  return zxv_concat(zxv_concat(u_get(self, "__gdxConcreteClass"), zxv_string("@")),
                    hash);
}

static zx_value texture_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), data = u_get(self, "data"), third = u_at(args, 2);
  int op = u_int(binding, 1);
  /* A volume has a third direction to wrap in. */
  int deep =
      (op == T_WRAP || op == T_UNSAFE_WRAP) && (u_is_object(third) || u_is_null(third));
  switch (op) {
  case T_BIND:
    texture_bind(self, u_at(args, 0));
    break;
  case T_LOAD:
    texture_load(self, u_at(args, 0));
    break;
  case T_FILTER:
  case T_UNSAFE_FILTER:
  case T_WRAP:
  case T_UNSAFE_WRAP: {
    zx_value force = deep ? u_at(args, 3) : third;
    if (deep && op == T_WRAP) {
      u_set(self, "rWrap", third);
    }
    texture_params(self, zxv_list(u_at(args, 0), u_at(args, 1), force), op >= T_WRAP,
                   op == T_UNSAFE_FILTER || op == T_UNSAFE_WRAP);
    if (deep && op == T_WRAP) {
      texture_depth_wrap(self, third);
    } else if (deep && !u_is_null(third) &&
               (zxv_truth(force) || !zxv_equal(u_get(self, "rWrap"), third))) {
      /* The original sends the first direction's mode here. */
      texture_depth_wrap(self, u_at(args, 0));
      u_set(self, "rWrap", third);
    }
    break;
  }
  case T_ANISO:
  case T_UNSAFE_ANISO:
    return texture_anisotropy(self, args, op == T_UNSAFE_ANISO);
  case T_WIDTH:
    return zxv_method0(data, "getWidth");
  case T_HEIGHT:
    return zxv_method0(data, "getHeight");
  case T_DEPTH:
    return texture_kind(self) < TEXTURE_ARRAY ? zxv_number(0)
                                              : zxv_method0(data, "getDepth");
  case T_MANAGED:
    return zxv_method0(data, "isManaged");
  case T_DISPOSE:
    if (texture_kind(self) >= TEXTURE_ARRAY) {
      return texture_delete(self, args);
    }
    if (u_num(self, "glHandle") != 0) {
      texture_delete(self, args);
      if (zxv_truth(zxv_method0(data, "isManaged"))) {
        texture_forget(
            texture_shelf(u_get(self, "__shelves"), u_get(services, "app"), 0), self);
      }
    }
    break;
  case T_DRAW:
    texture_draw(self, args);
    break;
  case T_TEXT:
    return texture_text(self);
  case T_UPLOAD:
    texture_bind(self, zxv_undefined());
    zxv_method0(data, "consume3DData");
    break;
  }
  return zxv_undefined();
}

/* GLTexture: a handle and how to sample it. */
static zx_value texture_base(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  u_set(self, "glTarget", u_at(args, 0));
  u_set(self, "glHandle",
        u_is_undefined(u_at(args, 1)) ? zxv_method0(texture_driver(), "glGenTexture")
                                      : u_at(args, 1));
  u_set(self, "data", zxv_null());
  zx_value nearest = u_get(zxv_import("./contracts.c", "TextureFilter"), "Nearest");
  zx_value clamp = u_get(zxv_import("./contracts.c", "TextureWrap"), "ClampToEdge");
  u_set(self, "minFilter", nearest);
  u_set(self, "magFilter", nearest);
  u_set(self, "uWrap", clamp);
  u_set(self, "vWrap", clamp);
  u_number(self, "anisotropy", 1);

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"bind",
                                        "setFilter",
                                        "unsafeSetFilter",
                                        "setWrap",
                                        "unsafeSetWrap",
                                        "setAnisotropicFilter",
                                        "unsafeSetAnisotropicFilter"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], texture_method, i, 0);
    }
    gdx_share_self(methods, "hashCode", texture_hash);
    gdx_share_self(methods, "dispose", texture_delete);
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, GL_TEXTURE_NAME);
  }
  zxv_set_prototype(self, methods);

  static const char *const getters[] = {
      "getMinFilter", "getMagFilter",           "getUWrap",
      "getVWrap",     "getTextureObjectHandle", "getAnisotropicFilter"};
  static const char *const keys[] = {"minFilter", "magFilter", "uWrap",
                                     "vWrap",     "glHandle",  "anisotropy"};
  for (int i = 0; i < u_count(getters); i++) {
    u_set(self, getters[i], getter(self, keys[i]));
  }

  return self;
}

/* The driver gets DATA now, and again whenever it lost its textures. */
static zx_value texture_create(zx_value state, zx_value data, const char *name) {
  /* Texture() is for classes that replace its methods, and has no image. */
  int empty = u_is_null(data);
  zx_value self =
      texture_base(zxv_null(), zxv_list(u_get(state, "target"),
                                        empty ? zxv_number(0) : zxv_undefined()));
  int kind = texture_kind(self);
  if (kind >= TEXTURE_ARRAY && u_is_null(u_get(services, "gl30"))) {
    texture_error(kind == TEXTURE_ARRAY
                      ? "TextureArray requires a device running with GLES 3.0 "
                        "compatibilty"
                      : "Texture3D requires a device running with GLES 3.0 "
                        "compatibilty");
  }

  zx_value shared;
  if (gdx_class(self, "texture", kind, &shared)) {
    static const char *const names[] = {"dispose", "getWidth", "getHeight", "getDepth",
                                        "isManaged"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(shared, names[i], texture_method, T_DISPOSE + i, 0);
    }
    if (kind < TEXTURE_ARRAY) {
      gdx_share(shared, "load", texture_method, T_LOAD, 0);
    }
    if (kind == TEXTURE_2D) {
      gdx_share(shared, "draw", texture_method, T_DRAW, 0);
      gdx_share(shared, "toString", texture_method, T_TEXT, 0);
    } else if (kind == TEXTURE_VOLUME) {
      gdx_share(shared, "upload", texture_method, T_UPLOAD, 0);
    }
  }

  if (kind == TEXTURE_2D) {
    u_set(self, "getTextureData", getter(self, "data"));
  } else if (kind == TEXTURE_CUBE) {
    u_set(self, "getCubemapData", getter(self, "data"));
    u_set(self, "data", data);
  } else if (kind == TEXTURE_VOLUME) {
    u_set(self, "rWrap", u_get(self, "uWrap"));
    u_set(self, "getData", getter(self, "data"));
  }
  u_set(self, "__shelves", state);
  gdx_identify(self, name);
  if (empty) {
    u_number(self, "glTarget", 0);
    u_set(self, "data", data);
    return self;
  }
  texture_load(self, data);
  if (zxv_truth(zxv_method0(data, "isManaged"))) {
    u_push(texture_shelf(state, u_get(services, "app"), 1), self);
  }
  return self;
}

enum { SHELF_CLEAR, SHELF_RELOAD, SHELF_MANAGER, SHELF_STATUS, SHELF_COUNT };

static zx_value texture_counted(zx_value binding, zx_value args) {
  gdx_invoke(u_at(args, 0), "setReferenceCount",
             zxv_list(u_at(args, 1), u_at(binding, 0)));
  return zxv_undefined();
}

/* A texture that came from the asset manager loads through it again, and keeps its
 * identity and the number of its users. */
static void texture_manage(zx_value state, zx_value manager, zx_value self) {
  zx_value name = gdx_invoke(manager, "getAssetFileName", zxv_list(self));
  if (u_is_null(name)) {
    texture_reload(self);
    return;
  }
  int cube = texture_kind(self) == TEXTURE_CUBE;
  zx_value count = gdx_invoke(manager, "getReferenceCount", zxv_list(name));
  gdx_invoke(manager, "setReferenceCount", zxv_list(name, zxv_number(0)));
  u_number(self, "glHandle", 0);
  zx_value kind = zxv_import("./services.c", "classes");
  kind = u_get(kind, cube ? "com.badlogic.gdx.assets.loaders.CubemapLoader."
                            "CubemapParameter"
                          : "com.badlogic.gdx.assets.loaders.TextureLoader."
                            "TextureParameter");
  zx_value settings = zxv_invoke_values(u_get(kind, "class"), zxv_array());
  u_set(settings, cube ? "cubemapData" : "textureData", u_get(self, "data"));
  u_set(settings, cube ? "cubemap" : "texture", self);
  u_set(settings, "minFilter", u_get(self, "minFilter"));
  u_set(settings, "magFilter", u_get(self, "magFilter"));
  u_set(settings, "wrapU", u_get(self, "uWrap"));
  u_set(settings, "wrapV", u_get(self, "vWrap"));
  if (!cube) {
    u_set(settings, "genMipMaps", zxv_method0(u_get(self, "data"), "useMipMaps"));
  }
  u_set(settings, "loadedCallback",
        zxv_record("finishedLoading", zxv_bind(texture_counted, zxv_list(count))));
  gdx_invoke(manager, "unload", zxv_list(name));
  u_set(self, "glHandle", zxv_method0(texture_driver(), "glGenTexture"));
  gdx_invoke(manager, "load", zxv_list(name, u_get(state, "class"), settings));
}

static zx_value texture_shelf_call(zx_value binding, zx_value args) {
  zx_value state = u_at(binding, 0), first = u_at(args, 0),
           shelves = u_get(state, "shelves");
  switch (u_int(binding, 1)) {
  case SHELF_CLEAR:
    for (int i = 0; i < zxv_length(shelves); i++) {
      if (zxv_equal(u_at(u_at(shelves, i), 0), first)) {
        zxv_splice(shelves, i, 1, zxv_undefined());
        break;
      }
    }
    break;
  case SHELF_RELOAD: {
    zx_value list = texture_shelf(state, first, 0), manager = u_get(state, "manager");
    if (u_is_null(list)) {
      break;
    }
    if (u_is_null(manager)) {
      for (int i = 0; i < zxv_length(list); i++) {
        texture_reload(u_at(list, i));
      }
      break;
    }
    gdx_invoke(manager, "finishLoading", zxv_array());
    zx_value all = zxv_method0(list, "slice");
    for (int i = 0; i < zxv_length(all); i++) {
      texture_manage(state, manager, u_at(all, i));
    }
    zxv_splice(list, 0, zxv_length(list), all);
    break;
  }
  case SHELF_MANAGER:
    u_set(state, "manager", first);
    break;
  case SHELF_STATUS: {
    zx_value text = u_get(state, "title");
    for (int i = 0; i < zxv_length(shelves); i++) {
      zx_value count = zxv_number(zxv_length(u_at(u_at(shelves, i), 1)));
      text = zxv_concat(zxv_concat(text, zxv_to_string(count)), zxv_string(" "));
    }
    return zxv_concat(text, zxv_string("}"));
  }
  case SHELF_COUNT: {
    zx_value list = texture_shelf(state, u_get(services, "app"), 0);
    if (u_is_null(list)) {
      zxv_throw(zxv_record("name", zxv_string("NullPointerException"), "message",
                           zxv_null()));
    }
    return zxv_number(zxv_length(list));
  }
  }
  return zxv_undefined();
}

/* The constructor of one kind of texture, with the functions that care for its managed
 * textures. NAMES follow the order of the SHELF numbers, and can leave out some. */
static zx_value texture_class(zx_value (*make)(zx_value, zx_value), int target,
                              const char *title, const char *const *names) {
  zx_value state = zxv_record("shelves", zxv_array(), "manager", zxv_null(), "title",
                              zxv_string(title), "target", zxv_number(target));
  zx_value type = zxv_bind(make, state);
  u_set(state, "class", type);
  for (int i = 0; i <= SHELF_COUNT; i++) {
    if (names[i]) {
      u_set(type, names[i], u_bind(texture_shelf_call, state, i, 0));
    }
  }
  return type;
}
#endif
