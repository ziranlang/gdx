#ifndef GDX_FRAME_TOOLS_H
#define GDX_FRAME_TOOLS_H

/* FPSLogger, PauseableThread and GdxNativesLoader from libGDX 1.14.2 (Apache-2.0). */
#define FPS_LOGGER "com.badlogic.gdx.graphics.FPSLogger"
#define PAUSEABLE "com.badlogic.gdx.utils.PauseableThread"
#define NATIVES "com.badlogic.gdx.utils.GdxNativesLoader"

static double frame_nanos(void) {
  return zxv_as_number(zxv_method0(zxv_import("./math.c", "TimeUtils"), "nanoTime"));
}

static zx_value fps_bound(zx_value self, zx_value args) {
  u_number(self, "_bound", u_int(args, 0));
  u_number(self, "_start", frame_nanos());
  return zxv_undefined();
}

/* Once a second at most, and only while there are fewer frames than the bound. */
static zx_value fps_log(zx_value self, zx_value args) {
  double now = frame_nanos();
  if (now - u_num(self, "_start") > 1e9) {
    zx_value rate =
        gdx_invoke(u_get(services, "graphics"), "getFramesPerSecond", zxv_array());
    if (zxv_as_number(rate) < u_num(self, "_bound")) {
      gdx_invoke(u_get(services, "app"), "log",
                 zxv_list(zxv_string("FPSLogger"),
                          zxv_concat(zxv_string("fps: "), zxv_to_string(rate))));
      u_number(self, "_start", now);
    }
  }
  return zxv_undefined();
}

static zx_value fps_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "setBound", fps_bound);
    gdx_share_self(methods, "log", fps_log);
    gdx_identify(methods, FPS_LOGGER);
  }
  zxv_set_prototype(self, methods);

  fps_bound(self, gdx_count(args) ? args : zxv_list(zxv_number(2147483647)));
  return self;
}

enum { THREAD_RUN, THREAD_PAUSE, THREAD_RESUME, THREAD_PAUSED, THREAD_STOP };

static void thread_turn(zx_value self) {
  zx_value work = u_get(self, "_work");
  if (u_is_function(work)) {
    zxv_call0(work);
  } else {
    gdx_invoke(work, "run", zxv_array());
  }
}

static zx_value thread_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case THREAD_RUN:
    while (!zxv_truth(u_get(self, "_paused")) && !zxv_truth(u_get(self, "_exit"))) {
      thread_turn(self);
    }
    break;
  case THREAD_PAUSE:
    u_set(self, "_paused", zxv_boolean(1));
    break;
  case THREAD_RESUME:
    u_set(self, "_paused", zxv_boolean(0));
    break;
  case THREAD_PAUSED:
    return u_get(self, "_paused");
  case THREAD_STOP:
    u_set(self, "_exit", zxv_boolean(1));
    u_set(self, "_paused", zxv_boolean(0));
    break;
  }
  return zxv_undefined();
}

/* The work of a started thread runs once in each frame. */
static zx_value thread_frame(zx_value self, zx_value args) {
  if (zxv_truth(u_get(self, "_exit"))) {
    return zxv_undefined();
  }
  if (!zxv_truth(u_get(self, "_paused"))) {
    thread_turn(self);
  }
  gdx_invoke(u_get(services, "app"), "postRunnable",
             zxv_list(zxv_bind(thread_frame, self)));
  return zxv_undefined();
}

static zx_value thread_start(zx_value self, zx_value args) {
  zx_value app = u_get(services, "app");
  if (u_is_null(app) || u_is_undefined(app)) {
    zxv_throw(
        zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                   zxv_string("A PauseableThread starts in a running application")));
  }
  gdx_invoke(app, "postRunnable", zxv_list(zxv_bind(thread_frame, self)));
  return zxv_undefined();
}

static zx_value thread_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("_work", u_at(args, 0), "_paused", zxv_boolean(0), "_exit",
                             zxv_boolean(0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"run", "onPause", "onResume", "isPaused",
                                        "stopThread"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], thread_call, i, 0);
    }
    gdx_share_self(methods, "start", thread_start);
    gdx_identify(methods, PAUSEABLE);
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* The modules hold their own code, so there is nothing to load. */
static zx_value natives_load(zx_value context, zx_value args) {
  return zxv_undefined();
}

static zx_value natives_new(zx_value context, zx_value args) {
  return gdx_identify(zxv_object(), NATIVES);
}

static zx_value natives_type(void) {
  zx_value type = zxv_bind(natives_new, zxv_null());
  u_set(type, "disableNativesLoading", zxv_boolean(0));
  u_set(type, "load", zxv_bind(natives_load, zxv_null()));
  return gdx_register(type, NATIVES, GDX_DEFAULT_CTOR, NULL);
}
#endif
