#ifndef GDX_DISTRIBUTION_H
#define GDX_DISTRIBUTION_H
#include "../math/ziran_distribution.h"

/* CumulativeDistribution.java, libGDX 1.14.2 (Apache-2.0). Weights and
 * frequencies have independent lifetimes. Editing weights never regenerates. */
enum {
  DIST_ADD,
  DIST_GENERATE,
  DIST_NORMALIZED,
  DIST_UNIFORM,
  DIST_SAMPLE,
  DIST_SIZE,
  DIST_INTERVAL,
  DIST_VALUE,
  DIST_SET,
  DIST_CLEAR
};

static zx_value dist_entry(zx_value state, int index) {
  zx_value items = u_get(state, "items");
  /* The Java implementation accesses the backing array directly. */
  if (index < 0 || index >= u_num(state, "capacity")) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  if (index >= zxv_length(items)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  return u_at(items, index);
}

static void dist_generate(zx_value items, int op, int size) {
  if (op == DIST_UNIFORM) {
    float interval = 1.0f / size;
    for (int i = 0; i < size; ++i) {
      zx_value entry = u_at(items, i);
      u_number(entry, "interval", interval);
      u_number(entry, "frequency", (i + 1) * interval);
    }
    return;
  }
  ZxDistributionf d = {0};
  if (op == DIST_NORMALIZED) {
    for (int i = 0; i < size; ++i) {
      zx_distribution_add(&d, u_num(u_at(items, i), "interval"));
    }
  } else {
    d.total = 1;
  }
  for (int i = 0; i < size; ++i) {
    zx_value entry = u_at(items, i);
    u_number(entry, "frequency", zx_distribution_next(&d, u_num(entry, "interval")));
  }
}

static zx_value dist_method(zx_value binding, zx_value args) {
  zx_value state = u_at(binding, 0), items = u_get(state, "items"),
           first = u_at(args, 0);
  int op = u_int(binding, 1), size = zxv_length(items);
  switch (op) {
  case DIST_ADD: {
    if (size == u_num(state, "capacity")) {
      u_number(state, "capacity", (int)(size * 1.75f));
    }
    u_push(items, zxv_record("value", first, "interval",
                             zxv_number((float)u_at_number(args, 1)), "frequency",
                             zxv_number(0)));
    break;
  }
  case DIST_GENERATE:
  case DIST_NORMALIZED:
  case DIST_UNIFORM:
    if (size) {
      dist_generate(items, op, size);
    }
    break;
  case DIST_SAMPLE: {
    float p = u_is_undefined(first)
                  ? u_value_number(
                        zxv_method0(u_get(u_get(state, "math"), "random"), "nextFloat"))
                  : u_at_number(args, 0);
    ZxFrequencyRange range = {0, size};
    while (range.begin < range.end) {
      zx_value entry = u_at(items, zx_frequency_mid(range));
      if (!zx_frequency_step(&range, p, u_num(entry, "frequency"))) {
        break;
      }
    }
    /* Exact ties return the lower bound of the current search bracket. */
    return u_get(dist_entry(state, range.begin), "value");
  }
  case DIST_SIZE:
    return zxv_number(size);
  case DIST_INTERVAL:
  case DIST_VALUE:
    return u_get(dist_entry(state, u_int(args, 0)),
                 op == DIST_VALUE ? "value" : "interval");
  case DIST_SET: {
    float interval = u_at_number(args, 1);
    if (zxv_is_number(first)) {
      u_number(dist_entry(state, u_int(args, 0)), "interval", interval);
    } else {
      for (int i = 0; i < size; ++i) {
        zx_value entry = u_at(items, i);
        if (zxv_equal(u_get(entry, "value"), first)) {
          u_number(entry, "interval", interval);
          break;
        }
      }
    }
    break;
  }
  case DIST_CLEAR:
    u_set(state, "items", zxv_array());
    break;
  }
  return zxv_undefined();
}

static zx_value dist_new(zx_value math, zx_value args) {
  (void)args;
  zx_value state =
      zxv_record("items", zxv_array(), "math", math, "capacity", zxv_number(10));
  zx_value self = zxv_object();
  static const char *const names[] = {
      "add",  "generate",    "generateNormalized", "generateUniform", "value",
      "size", "getInterval", "getValue",           "setInterval",     "clear"};
  for (int i = 0; i <= DIST_CLEAR; ++i) {
    u_set(self, names[i], u_bind(dist_method, state, i, 0));
  }
  return gdx_identify(self, "com.badlogic.gdx.math.CumulativeDistribution");
}
#endif
