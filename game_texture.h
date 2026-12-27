#ifndef GDX_GAME_TEXTURE_H
#define GDX_GAME_TEXTURE_H
#include "type_registry.h"

/* A GL-only image allocates storage on the active driver with no pixel payload.
 * It has no ZX image resource and cannot be drawn by the UI image batch. */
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

static zx_value texture_data_action(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case 0:
    if (flag(self, "prepared")) {
      texture_error("Already prepared");
    }
    u_set(self, "prepared", zxv_boolean(1));
    break;
  case 1:
    surface_call("glTexImage2D",
                 zxv_list(u_at(args, 0), u_get(self, "mipLevel"),
                          u_get(self, "internalFormat"), u_get(self, "width"),
                          u_get(self, "height"), zxv_number(0), u_get(self, "format"),
                          u_get(self, "type"), zxv_null()));
    break;
  case 2:
  case 3:
    texture_error("This TextureData implementation does not return a Pixmap");
    break;
  case 4:
    return u_get(zxv_import("./contracts.c", "TextureDataType"), "Custom");
  case 5:
    return u_get(zxv_import("./contracts.c", "Format"), "RGBA8888");
  default:
    return zxv_boolean(0);
  }
  return zxv_undefined();
}

static zx_value only_texture_data(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  const char *keys[] = {"width",          "height", "mipLevel",
                        "internalFormat", "format", "type"};
  for (int i = 0; i < u_count(keys); i++) {
    u_set(self, keys[i], u_at(args, i));
  }
  u_set(self, "prepared", zxv_boolean(0));
  u_set(self, "getWidth", getter(self, "width"));
  u_set(self, "getHeight", getter(self, "height"));
  u_set(self, "isPrepared", getter(self, "prepared"));
  const char *actions[] = {"prepare",       "consumeCustomData", "consumePixmap",
                           "disposePixmap", "getType",           "getFormat",
                           "useMipMaps",    "isManaged"};
  for (int i = 0; i < u_count(actions); i++) {
    u_set(self, actions[i], u_bind(texture_data_action, self, i, 0));
  }
  gdx_identify(self, TEXTURE_DATA_NAME);
  return gdx_identify(self, ONLY_DATA_NAME);
}

static zx_value texture_upload(zx_value context, zx_value args) {
  zx_value data = u_at(args, 1);
  if (!u_is_null(data)) {
    if (!zxv_truth(zxv_method0(data, "isPrepared"))) {
      zxv_method0(data, "prepare");
    }
    if (!zxv_equal(zxv_method0(data, "getType"),
                   u_get(zxv_import("./contracts.c", "TextureDataType"), "Custom"))) {
      texture_error("Pixmap texture uploads are not supported");
    }
    zxv_method1(data, "consumeCustomData", u_at(args, 0));
  }
  return zxv_undefined();
}

static void texture_bind(zx_value self, zx_value unit) {
  if (!u_is_undefined(unit)) {
    surface_call("glActiveTexture", zxv_list(zxv_number(33984 + zxv_as_number(unit))));
  }
  surface_call("glBindTexture",
               zxv_list(u_get(self, "glTarget"), u_get(self, "glHandle")));
}

static void texture_params(zx_value self, zx_value args, int wrap, int unsafe) {
  const char *keys[] = {"minFilter", "magFilter", "uWrap", "vWrap"};
  const int parameters[] = {10241, 10240, 10242, 10243};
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
      for (int i = 0; i < 16; i++) {
        u_push(values, zxv_number(0));
      }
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

static void texture_load(zx_value self, zx_value data) {
  zx_value old = u_get(self, "data"), target = u_get(self, "glTarget");
  if (!u_is_null(old) &&
      !zxv_equal(zxv_method0(old, "isManaged"), zxv_method0(data, "isManaged"))) {
    texture_error("New data must have the same managed status as the old data");
  }
  if (zxv_truth(zxv_method0(data, "isManaged"))) {
    texture_error("Managed textures are not supported");
  }
  u_set(self, "data", data);
  if (!zxv_truth(zxv_method0(data, "isPrepared"))) {
    zxv_method0(data, "prepare");
  }
  texture_bind(self, zxv_undefined());
  texture_upload(self, zxv_list(target, data));
  texture_params(
      self,
      zxv_list(u_get(self, "minFilter"), u_get(self, "magFilter"), zxv_boolean(1)), 0,
      1);
  texture_params(
      self, zxv_list(u_get(self, "uWrap"), u_get(self, "vWrap"), zxv_boolean(1)), 1, 1);
  texture_anisotropy(self, zxv_list(u_get(self, "anisotropy"), zxv_boolean(1)), 1);
  surface_call("glBindTexture", zxv_list(target, zxv_number(0)));
}

enum {
  T_BIND,
  T_LOAD,
  T_FILTER,
  T_UNSAFE_FILTER,
  T_WRAP,
  T_UNSAFE_WRAP,
  T_ANISO,
  T_UNSAFE_ANISO,
  T_WIDTH,
  T_HEIGHT,
  T_DEPTH,
  T_MANAGED,
  T_DISPOSE
};

static zx_value texture_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), data = u_get(self, "data");
  int op = u_int(binding, 1);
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
  case T_UNSAFE_WRAP:
    texture_params(self, args, op >= T_WRAP,
                   op == T_UNSAFE_FILTER || op == T_UNSAFE_WRAP);
    break;
  case T_ANISO:
  case T_UNSAFE_ANISO:
    return texture_anisotropy(self, args, op == T_UNSAFE_ANISO);
  case T_WIDTH:
    return zxv_method0(data, "getWidth");
  case T_HEIGHT:
    return zxv_method0(data, "getHeight");
  case T_DEPTH:
    return zxv_number(0);
  case T_MANAGED:
    return zxv_method0(data, "isManaged");
  case T_DISPOSE:
    if (u_num(self, "glHandle") != 0) {
      surface_call("glDeleteTexture", zxv_list(u_get(self, "glHandle")));
      u_number(self, "glHandle", 0);
    }
    break;
  }
  return zxv_undefined();
}

/* Object identity is independent of GL handles, which the driver can reuse. */
static zx_value texture_hash(zx_value self, zx_value args) {
  static unsigned next = 0;
  if (u_is_undefined(u_get(self, "__gdxIdentityHash"))) {
    u_number(self, "__gdxIdentityHash", ++next);
  }
  return u_get(self, "__gdxIdentityHash");
}

static zx_value texture_construct(zx_value context, zx_value args) {
  zx_value data = u_at(args, 0);
  if (!u_is_undefined(u_at(args, 1))) {
    return texture_new(data, u_at_number(args, 1), u_at_number(args, 2));
  }
  if (!u_is_object(data) || !u_is_function(u_get(data, "getType"))) {
    texture_error("Texture requires image dimensions or TextureData");
  }
  zx_value self = zxv_object();
  u_number(self, "glTarget", 3553);
  u_set(self, "glHandle", zxv_method0(texture_driver(), "glGenTexture"));
  u_set(self, "data", zxv_null());
  zx_value nearest = u_get(zxv_import("./contracts.c", "TextureFilter"), "Nearest");
  zx_value clamp = u_get(zxv_import("./contracts.c", "TextureWrap"), "ClampToEdge");
  u_set(self, "minFilter", nearest);
  u_set(self, "magFilter", nearest);
  u_set(self, "uWrap", clamp);
  u_set(self, "vWrap", clamp);
  u_number(self, "anisotropy", 1);
  const char *names[] = {"bind",
                         "load",
                         "setFilter",
                         "unsafeSetFilter",
                         "setWrap",
                         "unsafeSetWrap",
                         "setAnisotropicFilter",
                         "unsafeSetAnisotropicFilter",
                         "getWidth",
                         "getHeight",
                         "getDepth",
                         "isManaged",
                         "dispose"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(texture_method, self, i, 0));
  }
  const char *getters[] = {"getMinFilter",
                           "getMagFilter",
                           "getUWrap",
                           "getVWrap",
                           "getTextureObjectHandle",
                           "getTextureData",
                           "getAnisotropicFilter"};
  const char *keys[] = {"minFilter", "magFilter", "uWrap",     "vWrap",
                        "glHandle",  "data",      "anisotropy"};
  for (int i = 0; i < u_count(getters); i++) {
    u_set(self, getters[i], getter(self, keys[i]));
  }
  u_set(self, "hashCode", zxv_bind(texture_hash, self));
  texture_load(self, data);
  gdx_identify(self, GL_TEXTURE_NAME);
  return gdx_identify(self, TEXTURE_NAME);
}
#endif
