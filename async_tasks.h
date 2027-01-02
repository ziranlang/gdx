#ifndef GDX_ASYNC_TASKS_H
#define GDX_ASYNC_TASKS_H

/* The tasks of com.badlogic.gdx.utils.async from libGDX 1.14.2 (Apache-2.0). A task
 * runs on the calling thread as soon as it is submitted, one after another. */
#define ASYNC_NAME "com.badlogic.gdx.utils.async."

static zx_value asset_error_text(zx_value error) {
  zx_value name = u_is_object(error) ? u_get(error, "name") : zxv_undefined(),
           message = u_is_object(error) ? u_get(error, "message") : error;
  if (!zxv_is_string(name)) {
    return zxv_to_string(message);
  }
  static const char *const java[] = {
      "IllegalArgumentException", "NullPointerException", "NumberFormatException",
      "IllegalStateException",    "ArithmeticException",  "ClassCastException",
      "RuntimeException"};
  zx_value home = zxv_string("");
  if (u_is(name, "GdxRuntimeException") || u_is(name, "SerializationException")) {
    home = zxv_string("com.badlogic.gdx.utils.");
  }
  for (int i = 0; i < u_count(java); i++) {
    home = u_is(name, java[i]) ? zxv_string("java.lang.") : home;
  }
  name = zxv_concat(home, name);
  return file_absent(message) || (u_is(message, "") && !zxv_length(message))
             ? name
             : zxv_concat(name, zxv_concat(zxv_string(": "), message));
}

static zx_value async_get(zx_value state, zx_value args) {
  if (!zxv_truth(u_at(state, 0))) {
    file_fail("GdxRuntimeException", asset_error_text(u_at(state, 1)), u_at(state, 1));
  }
  return u_at(state, 1);
}

static zx_value async_done(zx_value state, zx_value args) {
  return zxv_boolean(1);
}

static zx_value async_run(zx_value task, zx_value args) {
  return u_is_function(task) ? zxv_call0(task) : gdx_invoke(task, "call", zxv_array());
}

static zx_value async_submit(zx_value self, zx_value args) {
  if (zxv_truth(u_get(self, "_closed"))) {
    file_fail("GdxRuntimeException",
              zxv_string("Cannot run tasks on an executor that has been shutdown "
                         "(disposed)"),
              zxv_null());
  }
  zx_value state = zxv_protect(zxv_bind(async_run, u_at(args, 0)));
  zx_value result = zxv_record("isDone", zxv_bind(async_done, state), "get",
                               zxv_bind(async_get, state));
  return gdx_identify(result, ASYNC_NAME "AsyncResult");
}

static zx_value async_close(zx_value self, zx_value args) {
  u_set(self, "_closed", zxv_boolean(1));
  return zxv_undefined();
}

static zx_value async_new(zx_value context, zx_value args) {
  if (u_at_number(args, 0) <= 0) {
    file_fail("IllegalArgumentException", zxv_null(), zxv_null());
  }
  zx_value self = zxv_record("_closed", zxv_boolean(0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "submit", async_submit);
    gdx_share_self(methods, "dispose", async_close);
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, ASYNC_NAME "AsyncExecutor");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value async_yield(zx_value context, zx_value args) {
  return zxv_undefined();
}

static zx_value async_nothing(zx_value context, zx_value args) {
  return zxv_object();
}

static zx_value async_threads(void) {
  zx_value threads = gdx_register(zxv_bind(async_nothing, zxv_null()),
                                  ASYNC_NAME "ThreadUtils", GDX_DEFAULT_CTOR, NULL);
  u_set(threads, "yield", zxv_bind(async_yield, zxv_null()));
  return threads;
}
#endif
