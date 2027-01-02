#ifndef GDX_PERFORMANCE_GROUP_H
#define GDX_PERFORMANCE_GROUP_H

/* libGDX 1.14.2 PerformanceCounters (Apache-2.0). */
#define COUNTERS_NAME "com.badlogic.gdx.utils.PerformanceCounters"

static zx_value counters_add(zx_value self, zx_value args) {
  zx_value counter = zxv_call_receiver(zxv_import("./math.c", "PerformanceCounter"),
                                       zxv_undefined(), args);
  zxv_method1(u_get(self, "counters"), "add", counter);
  return counter;
}

static zx_value counters_tick(zx_value self, zx_value args) {
  zx_value delta = u_at(args, 0), counters = u_get(self, "counters");
  if (u_is_undefined(delta)) {
    double now =
        zxv_as_number(zxv_method0(zxv_import("./math.c", "TimeUtils"), "nanoTime"));
    double last = u_num(self, "__tick");
    u_number(self, "__tick", now);
    if (last <= 0) {
      return zxv_undefined();
    }
    delta = zxv_number((float)(now - last) * (1.0f / 1000000000.0f));
  }
  for (int i = 0; i < u_num(counters, "size"); i++) {
    zxv_method1(zxv_method1(counters, "get", zxv_number(i)), "tick", delta);
  }
  return zxv_undefined();
}

static zx_value counters_text(zx_value self, zx_value args) {
  zx_value out = u_at(args, 0), counters = u_get(self, "counters");
  zxv_method1(out, "setLength", zxv_number(0));
  for (int i = 0; i < u_num(counters, "size"); i++) {
    if (i) {
      zxv_method1(out, "append", zxv_string("; "));
    }
    zxv_method1(zxv_method1(counters, "get", zxv_number(i)), "toString", out);
  }
  return out;
}

static zx_value counters_new(zx_value context, zx_value args) {
  zx_value self =
      zxv_record("counters", zxv_call0(zxv_import("./collections.c", "Array")),
                 "__tick", zxv_number(0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "add", counters_add);
    gdx_share_self(methods, "tick", counters_tick);
    gdx_share_self(methods, "toString", counters_text);
    gdx_identify(methods, COUNTERS_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
