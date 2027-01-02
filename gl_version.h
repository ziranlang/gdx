#ifndef GDX_GL_VERSION_H
#define GDX_GL_VERSION_H
#include "contract_enum.h"

/* GLVersion from libGDX 1.14.2 (Apache-2.0): what the driver says about itself. */
#define GL_VERSION_NAME "com.badlogic.gdx.graphics.glutils.GLVersion"

enum {
  VERSION_TYPE,
  VERSION_MAJOR,
  VERSION_MINOR,
  VERSION_RELEASE,
  VERSION_TEXT,
  VERSION_VENDOR,
  VERSION_RENDERER,
  VERSION_AT_LEAST,
  VERSION_DEBUG
};

static const char *version_keys[] = {"_type", "_major",  "_minor",   "_release",
                                     "_text", "_vendor", "_renderer"};

static zx_value version_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op <= VERSION_RENDERER) {
    return u_get(self, version_keys[op]);
  }
  if (op == VERSION_AT_LEAST) {
    double major = u_num(self, "_major"), wanted = u_at_number(args, 0);
    return zxv_boolean(major > wanted || (major == wanted && u_num(self, "_minor") >=
                                                                 u_at_number(args, 1)));
  }
  static const char *const labels[] = {"Type: ", "\nVersion: ", ":",           ":",
                                       "",       "\nVendor: ",  "\nRenderer: "};
  zx_value text = zxv_string("");
  for (int i = 0; i <= VERSION_RENDERER; i++) {
    if (i != VERSION_TEXT) {
      zx_value part = u_get(self, version_keys[i]);
      part = i ? zxv_to_string(part) : zxv_method0(part, "name");
      text = zxv_concat(zxv_concat(text, zxv_string(labels[i])), part);
    }
  }
  return text;
}

/* A digit with up to two more after dots, right after PREFIX somewhere in TEXT. */
static int version_find(zx_value text, const char *prefix, int *numbers) {
  zx_value start = zxv_string(prefix);
  int size = zxv_length(start), length = zxv_length(text), count = 0;
  int at = zxv_find(text, start, 0);
  while (at >= 0 && at + size < length) {
    int place = at + size;
    int digit = zxv_char_code(text, place) - '0';
    if (digit >= 0 && digit <= 9) {
      numbers[count++] = digit;
      while (count < 3 && place + 2 < length && zxv_char_code(text, place + 1) == '.' &&
             zxv_char_code(text, place + 2) >= '0' &&
             zxv_char_code(text, place + 2) <= '9') {
        place += 2;
        numbers[count++] = zxv_char_code(text, place) - '0';
      }
      return 1;
    }
    at = zxv_find(text, start, at + 1);
  }
  return 0;
}

static zx_value version_new(zx_value types, zx_value args) {
  zx_value app = u_at(args, 0), text = u_at(args, 1), self = zxv_object();
  zx_value name = u_is_null(app) ? app : zxv_method0(app, "name");
  int kind = u_is(name, "Android") || u_is(name, "iOS")      ? 1
             : u_is(name, "Desktop") || u_is(name, "Applet") ? 0
             : u_is(name, "WebGL")                           ? 2
                                                             : 3;
  static const char *const prefixes[] = {"", "OpenGL ES ", "WebGL "};
  int numbers[3] = {0, 0, 0};
  if (kind == 3) {
    numbers[0] = numbers[1] = numbers[2] = -1;
  } else if (!version_find(text, prefixes[kind], numbers)) {
    gdx_invoke(u_get(services, "app"), "log",
               zxv_list(zxv_string("GLVersion"),
                        zxv_concat(zxv_string("Invalid version string: "), text)));
    numbers[0] = 2;
  }
  u_set(self, "_type", u_at(u_get(types, "__values"), kind));
  u_number(self, "_major", numbers[0]);
  u_number(self, "_minor", numbers[1]);
  u_number(self, "_release", numbers[2]);
  u_set(self, "_text", text);
  u_set(self, "_vendor", kind == 3 ? zxv_string("") : u_at(args, 2));
  u_set(self, "_renderer", kind == 3 ? zxv_string("") : u_at(args, 3));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "getType",           "getMajorVersion",          "getMinorVersion",
        "getReleaseVersion", "getVersionString",         "getVendorString",
        "getRendererString", "isVersionEqualToOrHigher", "getDebugVersionString"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], version_call, i, 0);
    }
    gdx_identify(methods, GL_VERSION_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value version_types(void) {
  zx_value names = zxv_list(zxv_string("OpenGL"), zxv_string("GLES"),
                            zxv_string("WebGL"), zxv_string("NONE"));
  return gdx_register(contract_enum(names), GL_VERSION_NAME ".Type",
                      GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL);
}
#endif
