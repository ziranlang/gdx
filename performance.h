#ifndef GDX_PERFORMANCE_H
#define GDX_PERFORMANCE_H

/* libGDX 1.14.2 TimeUtils and PerformanceCounter (Apache-2.0). */
#define TIME_NAME "com.badlogic.gdx.utils.TimeUtils"
#define COUNTER_NAME "com.badlogic.gdx.utils.PerformanceCounter"

enum {
  TIME_NANO,
  TIME_MILLIS,
  TIME_TO_MILLIS,
  TIME_TO_NANOS,
  TIME_NANOS_SINCE,
  TIME_MILLIS_SINCE
};

/* Counted from the start of the program, so the sum stays an exact number. */
static double time_nanos(void) {
  double start = zxv_as_number(zxv_import("./services.c", "epoch"));
  return trunc((zxv_now() - start) * 1000000) + 1;
}

static zx_value time_method(zx_value binding, zx_value args) {
  double value = u_at_number(args, 0);
  switch ((int)zxv_as_number(binding)) {
  case TIME_NANO:
    return zxv_number(time_nanos());
  case TIME_MILLIS:
    return zxv_number(trunc(zxv_now()));
  case TIME_TO_MILLIS:
    return zxv_number(trunc(value / 1000000));
  case TIME_TO_NANOS:
    return zxv_number(value * 1000000);
  case TIME_NANOS_SINCE:
    return zxv_number(time_nanos() - value);
  }
  return zxv_number(trunc(zxv_now()) - value);
}

static zx_value time_new(zx_value context, zx_value args) {
  return gdx_identify(zxv_object(), TIME_NAME);
}

static zx_value time_type(void) {
  zx_value type = zxv_bind(time_new, zxv_null());
  static const char *const names[] = {"nanoTime",       "millis",
                                      "nanosToMillis",  "millisToNanos",
                                      "timeSinceNanos", "timeSinceMillis"};
  for (int i = 0; i <= TIME_MILLIS_SINCE; i++) {
    u_set(type, names[i], zxv_bind(time_method, zxv_number(i)));
  }
  return gdx_register(type, TIME_NAME, GDX_DEFAULT_CTOR, NULL);
}

static float time_seconds(double nanos) {
  return (float)nanos * (1.0f / 1000000000.0f);
}

static void performance_tick(zx_value self, float delta) {
  if (!zxv_truth(u_get(self, "valid"))) {
    zxv_method2(
        u_get(zxv_import("./services.c", "services"), "app"), "error",
        zxv_string("PerformanceCounter"),
        zxv_string("Invalid data, check if you called PerformanceCounter#stop()"));
    return;
  }
  zx_value load = u_get(self, "load");
  float current = u_num(self, "current"), share = delta == 0 ? 0 : current / delta;
  zxv_method1(u_get(self, "time"), "put", u_get(self, "current"));
  if (delta <= 1) {
    float kept = (1 - delta) * (float)u_num(load, "latest");
    share = delta * share + kept;
  }
  zxv_method1(load, "put", zxv_number(share));
  u_number(self, "current", 0);
  u_set(self, "valid", zxv_boolean(0));
}

enum { PERF_TICK, PERF_START, PERF_STOP, PERF_RESET, PERF_TEXT };

static zx_value performance_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case PERF_TICK:
    if (u_is_undefined(first)) {
      double now = time_nanos(), last = u_num(self, "__tick");
      if (last > 0) {
        performance_tick(self, time_seconds(now - last));
      }
      u_number(self, "__tick", now);
    } else {
      performance_tick(self, u_at_number(args, 0));
    }
    break;
  case PERF_START:
    u_number(self, "__start", time_nanos());
    u_set(self, "valid", zxv_boolean(0));
    break;
  case PERF_STOP: {
    double start = u_num(self, "__start");
    if (start > 0) {
      u_number(self, "current",
               (float)u_num(self, "current") + time_seconds(time_nanos() - start));
      u_number(self, "__start", 0);
      u_set(self, "valid", zxv_boolean(1));
    }
    break;
  }
  case PERF_RESET:
    zxv_method0(u_get(self, "time"), "reset");
    zxv_method0(u_get(self, "load"), "reset");
    u_number(self, "__start", 0);
    u_number(self, "__tick", 0);
    u_number(self, "current", 0);
    u_set(self, "valid", zxv_boolean(0));
    break;
  case PERF_TEXT: {
    zx_value text =
        zxv_concat(zxv_to_string(u_get(self, "name")), zxv_string(": [time: "));
    text = zxv_concat(text, gdx_float_text(u_num(u_get(self, "time"), "value")));
    text = zxv_concat(text, zxv_string(", load: "));
    text = zxv_concat(text, gdx_float_text(u_num(u_get(self, "load"), "value")));
    text = zxv_concat(text, zxv_string("]"));
    if (u_is_undefined(first)) {
      return text;
    }
    zxv_method1(first, "append", text);
    return first;
  }
  }
  return zxv_undefined();
}

static zx_value performance_new(zx_value context, zx_value args) {
  zx_value window = u_is_undefined(u_at(args, 1)) ? zxv_number(5) : u_at(args, 1);
  zx_value self =
      zxv_record("name", u_at(args, 0), "time", counter_new(context, zxv_list(window)),
                 "load", counter_new(context, zxv_list(zxv_number(1))), "valid",
                 zxv_boolean(0), "__start", zxv_number(0), "__tick", zxv_number(0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"tick", "start", "stop", "reset", "toString"};
    gdx_share_number(methods, "current", 0);
    for (int i = 0; i <= PERF_TEXT; i++) {
      gdx_share(methods, names[i], performance_method, i, 0);
    }
    gdx_identify(methods, COUNTER_NAME);
  }
  zxv_set_prototype(self, methods);
  zxv_set(self, zxv_string("current"), gdx_field_number(zxv_number(0), 0));

  return self;
}
#endif
