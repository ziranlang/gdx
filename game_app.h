#ifndef GDX_GAME_APP_H
#define GDX_GAME_APP_H

#include <stdio.h>
#include <stdlib.h>

enum { LOG_NOTHING, LOG_ERRORS, LOG_NOTES, LOG_DETAILS };

enum { APP_POST, APP_EXIT, APP_WATCH, APP_UNWATCH, APP_LEVEL, APP_LOGGER };

static const char *const log_names[] = {"", "error", "log", "debug"};

static void game_error(const char *name, const char *message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", zxv_string(message)));
}

static zx_value constant_value(zx_value value, zx_value args) {
  return value;
}

/* Remove one entry and keep the array identity seen by a running loop. */
static int list_drop(zx_value list, zx_value value) {
  int n = zxv_length(list), at = 0;
  while (at < n && !zxv_equal(u_at(list, at), value)) {
    at++;
  }
  if (at == n) {
    return 0;
  }
  for (; at < n - 1; at++) {
    zxv_set(list, zxv_number(at), u_at(list, at + 1));
  }
  u_number(list, "length", n - 1);
  return 1;
}

/* libGDX writes errors to the error output and other messages to the usual one. */
static void log_text(zx_value text, int level) {
  if (level != LOG_ERRORS) {
    zxv_print(text);
    return;
  }
  char *bytes = zxv_utf8(text);
  if (bytes) {
    fprintf(stderr, "%s\n", bytes);
    free(bytes);
  }
}

static zx_value log_line(zx_value level, zx_value args) {
  zx_value line = zxv_concat(zxv_string("["), zxv_to_string(u_at(args, 0)));
  line = zxv_concat(line, zxv_concat(zxv_string("] "), zxv_to_string(u_at(args, 1))));
  log_text(line, (int)zxv_as_number(level));
  zx_value error = u_at(args, 2);
  if (!u_is_undefined(error) && !u_is_null(error)) {
    log_text(zxv_to_string(error), (int)zxv_as_number(level));
  }
  return zxv_undefined();
}

static zx_value app_log(zx_value binding, zx_value args) {
  zx_value app = u_at(binding, 0);
  int level = u_int(binding, 1);
  if (u_num(app, "_level") >= level) {
    gdx_invoke(u_get(app, "_logger"), log_names[level], args);
  }
  return zxv_undefined();
}

static zx_value app_stop(zx_value host, zx_value args) {
  u_set(host, "exiting", zxv_boolean(1));
  return zxv_undefined();
}

static zx_value app_method(zx_value binding, zx_value args) {
  zx_value app = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == APP_POST) {
    u_push(u_get(app, "_posted"), first);
  } else if (op == APP_EXIT) {
    u_push(u_get(app, "_posted"), zxv_bind(app_stop, u_get(app, "_host")));
  } else if (op == APP_WATCH) {
    u_push(u_get(app, "_watchers"), first);
  } else if (op == APP_UNWATCH) {
    list_drop(u_get(app, "_watchers"), first);
  } else if (op == APP_LEVEL) {
    u_number(app, "_level", u_int(args, 0));
  } else {
    u_set(app, "_logger", first);
  }
  return zxv_undefined();
}

static void run_task(zx_value task) {
  if (u_is_function(task)) {
    zxv_call0(task);
  } else {
    zxv_method0(task, "run");
  }
}

/* A runnable posted while these run waits for the next frame. */
static void app_run_posted(zx_value app) {
  zx_value posted = u_get(app, "_posted");
  u_set(app, "_posted", zxv_array());
  for (int i = 0; i < zxv_length(posted); i++) {
    run_task(u_at(posted, i));
  }
}

enum { LIFE_PAUSE, LIFE_RESUME, LIFE_DISPOSE };

static void app_notify(zx_value app, int op) {
  zx_value watchers = u_get(app, "_watchers");
  for (int i = 0; i < zxv_length(watchers); i++) {
    zx_value watcher = u_at(watchers, i);
    if (op == LIFE_RESUME) {
      zxv_method0(watcher, "resume");
    } else {
      zxv_method0(watcher, "pause");
      if (op == LIFE_DISPOSE) {
        zxv_method0(watcher, "dispose");
      }
    }
  }
}

static zx_value clipboard_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), text = u_get(self, "_text");
  int op = u_int(binding, 1);
  if (op == 0) {
    return text;
  }
  if (op == 1) {
    u_set(self, "_text", u_at(args, 0));
    return zxv_undefined();
  }
  return zxv_boolean(!u_is_null(text) && zxv_length(text) > 0);
}

#define GDX_CLIPBOARD "com.badlogic.gdx.utils.Clipboard"

static zx_value clipboard_new(void) {
  zx_value self = zxv_record("_text", zxv_null());

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"getContents", "setContents", "hasContents"};
    for (int i = 0; i < 3; i++) {
      gdx_share(methods, names[i], clipboard_method, i, 0);
    }
    gdx_implement(methods, GDX_CLIPBOARD);
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* ziran/gdx/files supplies these. A program without files does not link them. */
static zx_value app_preferences(zx_value unused, zx_value args) {
  zx_value open = u_get(services, "preferences");
  if (!u_is_function(open)) {
    zxv_throw(zxv_string("Import ziran/gdx/files to use preferences"));
  }
  return zxv_call1(open, u_at(args, 0));
}

/* Like HeadlessApplication, both heap calls measure the managed runtime. */
static zx_value app_heap(zx_value unused, zx_value args) {
  return zxv_call0(zxv_native("process.heapBytes"));
}

static zx_value app_new(zx_value host, zx_value type) {
  if (u_is_undefined(type)) {
    type = u_get(zxv_import("./contracts.c", "ApplicationType"), "Desktop");
  }
  zx_value logger = zxv_object(),
           app = zxv_record("_host", host, "_type", type, "_posted", zxv_array(),
                            "_watchers", zxv_array(), "_level", zxv_number(LOG_NOTES),
                            "_logger", logger, "_listener", u_get(host, "listener"));
  for (int i = LOG_ERRORS; i <= LOG_DETAILS; i++) {
    u_set(logger, log_names[i], zxv_bind(log_line, zxv_number(i)));
    u_set(app, log_names[i], u_bind(app_log, app, i, 0));
  }

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "postRunnable",         "exit",
        "addLifecycleListener", "removeLifecycleListener",
        "setLogLevel",          "setApplicationLogger"};
    for (int i = 0; i <= APP_LOGGER; i++) {
      gdx_share(methods, names[i], app_method, i, 0);
    }
  }
  zxv_set_prototype(app, methods);

  u_set(app, "getType", getter(app, "_type"));
  u_set(app, "getLogLevel", getter(app, "_level"));
  u_set(app, "getApplicationLogger", getter(app, "_logger"));
  u_set(app, "getApplicationListener", getter(app, "_listener"));
  u_set(app, "getGraphics", getter(services, "graphics"));
  u_set(app, "getInput", getter(services, "input"));
  u_set(app, "getFiles", getter(services, "files"));
  u_set(app, "getAudio", getter(services, "audio"));
  u_set(app, "getNet", getter(services, "net"));
  u_set(app, "getPreferences", zxv_bind(app_preferences, zxv_null()));
  u_set(app, "getClipboard", zxv_bind(constant_value, clipboard_new()));
  u_set(app, "getJavaHeap", zxv_bind(app_heap, zxv_null()));
  u_set(app, "getNativeHeap", zxv_bind(app_heap, zxv_null()));
  u_set(app, "getVersion", zxv_bind(constant_value, zxv_number(0)));
  return app;
}

static zx_value adapter_ignore(zx_value unused, zx_value args) {
  return zxv_undefined();
}

static zx_value screen_adapter_new(zx_value unused, zx_value args) {
  zx_value self = zxv_object();
  static const char *const names[] = {"render", "resize", "show",   "hide",
                                      "pause",  "resume", "dispose"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], zxv_bind(adapter_ignore, zxv_null()));
  }
  gdx_implement(self, "com.badlogic.gdx.Screen");
  return gdx_identify(self, "com.badlogic.gdx.ScreenAdapter");
}

static zx_value adapter_new(zx_value unused, zx_value args) {
  zx_value self = zxv_object();
  static const char *const names[] = {"create", "resize", "render",
                                      "pause",  "resume", "dispose"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], zxv_bind(adapter_ignore, zxv_null()));
  }
  gdx_implement(self, "com.badlogic.gdx.ApplicationListener");
  return gdx_identify(self, "com.badlogic.gdx.ApplicationAdapter");
}
#endif
