#ifndef GDX_LOGGER_H
#define GDX_LOGGER_H

/* libGDX 1.14.2 Logger (Apache-2.0). */
#define LOGGER_NAME "com.badlogic.gdx.utils.Logger"

enum { LOGGER_NONE, LOGGER_ERROR, LOGGER_INFO, LOGGER_DEBUG, LOGGER_SET, LOGGER_GET };

static zx_value logger_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), exception = u_at(args, 1);
  int op = u_int(binding, 1);
  if (op == LOGGER_SET) {
    u_number(self, "__level", u_int(args, 0));
  } else if (op == LOGGER_GET) {
    return u_get(self, "__level");
  } else if (u_num(self, "__level") >= op) {
    static const char *const names[] = {"", "error", "log", "debug"};
    zx_value app = u_get(zxv_import("./services.c", "services"), "app"),
             line = zxv_list(u_get(self, "__tag"), u_at(args, 0));
    if (!u_is_undefined(exception)) {
      u_push(line, exception);
    }
    gdx_invoke(app, names[op], line);
  }
  return zxv_undefined();
}

static zx_value logger_new(zx_value context, zx_value args) {
  zx_value level = u_at(args, 1);
  zx_value self = zxv_record("__tag", u_at(args, 0), "__level",
                             u_is_undefined(level) ? zxv_number(LOGGER_ERROR) : level);

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"",      "error",    "info",
                                        "debug", "setLevel", "getLevel"};
    for (int i = LOGGER_ERROR; i <= LOGGER_GET; i++) {
      gdx_share(methods, names[i], logger_method, i, 0);
    }
    gdx_identify(methods, LOGGER_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value logger_type(void) {
  zx_value type = zxv_bind(logger_new, zxv_null());
  u_number(type, "NONE", LOGGER_NONE);
  u_number(type, "ERROR", LOGGER_ERROR);
  u_number(type, "INFO", LOGGER_INFO);
  u_number(type, "DEBUG", LOGGER_DEBUG);
  return gdx_register(type, LOGGER_NAME, 0, NULL);
}

#endif
