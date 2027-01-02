#ifndef GDX_GL_PROFILER_H
#define GDX_GL_PROFILER_H

#include "gl_slots.h"

enum { GL_ENABLE, GL_DISABLE, GL_ENABLED, GL_SET_LISTENER, GL_GET_LISTENER };

static zx_value gl_listener_error(zx_value throwing, zx_value args) {
  zx_value error = gl_error_name(zxv_null(), args);
  if (zxv_truth(throwing)) {
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                         zxv_concat(zxv_string("GLProfiler: Got GL error "), error)));
    return zxv_undefined();
  }
  zx_value app = u_get(zxv_import("./game.c", "Gdx"), "app");
  if (u_is_null(app) || u_is_undefined(app)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
    return zxv_undefined();
  }
  zx_value message = zxv_concat(zxv_string("Error "), error);
  if (zxv_length(args) > 1) {
    return zxv_method2(
        app, "error", zxv_string("GLProfiler"),
        zxv_concat(message, zxv_concat(zxv_string(" from "), u_at(args, 1))));
  }
  return zxv_method3(app, "error", zxv_string("GLProfiler"),
                     zxv_concat(message, zxv_string(" at: ")),
                     zxv_record("name", zxv_string("Exception")));
}

static zx_value gl_profiler_action(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == GL_GET_LISTENER) {
    return u_get(self, "listener");
  }
  if (op == GL_SET_LISTENER) {
    u_set(self, "listener", u_at(args, 0));
    return zxv_undefined();
  }
  if (op == GL_ENABLED) {
    return u_get(self, "enabled");
  }
  int enable = op == GL_ENABLE;
  if (enable == zxv_truth(u_get(self, "enabled"))) {
    return zxv_undefined();
  }
  zx_value graphics = u_get(self, "graphics");
  zx_value interceptor = u_get(self, "interceptor");
  int selected = u_num(self, "slot");
  /* GL30Interceptor extends GLInterceptor directly. Its disable path never
   * invokes setGL20. Providers that alias slots handle this in setGL30. */
  for (int i = selected; i >= 0; i--) {
    if (!enable && i == 0 && selected != 0) {
      break;
    }
    zx_value value = interceptor;
    if (!enable) {
      zx_value source = i ? interceptor : zxv_method0(graphics, "getGL20");
      value = u_get(source, "driver");
    }
    zxv_call_receiver(u_get(graphics, gl_writers[i]), graphics, zxv_list(value));
  }
  zx_value gdx = zxv_import("./game.c", "Gdx");
  for (int i = 3; i >= 0; i--) {
    u_set(gdx, gl_slots[i],
          zxv_call_receiver(u_get(graphics, gl_readers[i]), graphics, zxv_array()));
  }
  u_set(gdx, "gl", zxv_method0(graphics, "getGL20"));
  u_set(self, "enabled", zxv_boolean(enable));
  return zxv_undefined();
}

static zx_value gl_profiler_new(zx_value logging, zx_value args) {
  zx_value graphics = u_at(args, 0);
  zx_value driver = zxv_null();
  int selected = 0;
  for (int i = 3; i > 0; i--) {
    zx_value candidate =
        zxv_call_receiver(u_get(graphics, gl_readers[i]), graphics, zxv_array());
    if (!selected && !u_is_null(candidate)) {
      selected = i;
      driver = candidate;
    }
  }
  if (!selected) {
    driver = zxv_method0(graphics, "getGL20");
  }
  zx_value self = zxv_record("graphics", graphics, "slot", zxv_number(selected),
                             "listener", logging, "enabled", zxv_boolean(0));
  zx_value interceptor =
      gl_profile_new(zxv_number(selected ? 29 + selected : 20), zxv_list(self, driver));
  u_set(self, "interceptor", interceptor);
  u_set(self, "defaultListener", logging);

  zx_value shared;
  if (gdx_class(self, "gl_profiler", 0, &shared)) {
    static const char *const methods[] = {"enable", "disable", "isEnabled",
                                          "setListener", "getListener"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], gl_profiler_action, i, 0);
    }
    gdx_identify(shared, "com.badlogic.gdx.graphics.profiling.GLProfiler");
  }

  for (int i = 0; i < u_count(gl_getters); i++) {
    u_set(self, gl_getters[i], u_get(interceptor, gl_getters[i]));
  }
  return self;
}
#endif
