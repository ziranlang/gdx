/* libGDX 1.14.2 WindowedMean and FloatCounter (Apache-2.0).
 * Keep samples in physical insertion slots. Java sums in storage order but
 * exposes a fresh, chronologically ordered array to callers. */
enum {
  WINDOW_READY,
  WINDOW_CLEAR,
  WINDOW_ADD,
  WINDOW_MEAN,
  WINDOW_OLDEST,
  WINDOW_LATEST,
  WINDOW_DEVIATION,
  WINDOW_LOW,
  WINDOW_HIGH,
  WINDOW_COUNT,
  WINDOW_SIZE,
  WINDOW_VALUES
};

static float window_average(zx_value state, zx_value samples, int size) {
  if (u_num(state, "count") < size) {
    return 0;
  }
  if (zxv_truth(u_get(state, "dirty"))) {
    float sum = 0;
    for (int i = 0; i < size; i++) {
      sum += (float)u_at_number(samples, i);
    }
    u_number(state, "average", sum / size);
    u_set(state, "dirty", zxv_boolean(0));
  }
  return u_num(state, "average");
}

static zx_value window_method(zx_value binding, zx_value args) {
  zx_value state = u_at(binding, 0), samples = u_get(state, "samples");
  int op = u_int(binding, 1), size = zxv_length(samples);
  int count = u_num(state, "count"), next = u_num(state, "next");
  if (size == 0 && (op == WINDOW_OLDEST || op == WINDOW_LATEST || op == WINDOW_ADD)) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  switch (op) {
  case WINDOW_READY:
    return zxv_boolean(count >= size);
  case WINDOW_CLEAR:
    zxv_method3(samples, "fill", zxv_number(0), zxv_number(0), zxv_number(size));
    u_number(state, "count", 0);
    u_number(state, "next", 0);
    u_set(state, "dirty", zxv_boolean(1));
    return zxv_undefined();
  case WINDOW_ADD:
    zxv_set(samples, zxv_number(next), zxv_number((float)u_at_number(args, 0)));
    u_number(state, "next", (next + 1) % size);
    if (count < size) {
      u_number(state, "count", count + 1);
    }
    u_set(state, "dirty", zxv_boolean(1));
    return zxv_undefined();
  case WINDOW_MEAN:
    return zxv_number(window_average(state, samples, size));
  case WINDOW_OLDEST:
    return u_at(samples, count < size ? 0 : next);
  case WINDOW_LATEST:
    return u_at(samples, next == 0 ? size - 1 : next - 1);
  case WINDOW_DEVIATION: {
    if (count < size) {
      return zxv_number(0);
    }
    float average = window_average(state, samples, size), sum = 0;
    for (int i = 0; i < size; i++) {
      float delta = (float)u_at_number(samples, i) - average;
      sum += delta * delta;
    }
    return zxv_number((float)sqrt(sum / size));
  }
  case WINDOW_LOW:
  case WINDOW_HIGH: {
    /* Upstream starts the upper bound at Float.MIN_NORMAL, even for negatives. */
    float result = op == WINDOW_LOW ? FLT_MAX : FLT_MIN;
    for (int i = 0; i < size; i++) {
      float value = u_at_number(samples, i);
      result = op == WINDOW_LOW ? u_min(result, value) : u_max(result, value);
    }
    return zxv_number(result);
  }
  case WINDOW_COUNT:
    return zxv_number(count);
  case WINDOW_SIZE:
    return zxv_number(size);
  case WINDOW_VALUES: {
    zx_value values = zxv_array();
    int start = count < size ? 0 : next;
    for (int i = 0; i < count; i++) {
      u_push(values, u_at(samples, (start + i) % size));
    }
    return values;
  }
  }
  return zxv_undefined();
}

static zx_value window_new(zx_value context, zx_value args) {
  int size = u_int(args, 0);
  if (size < 0) {
    zxv_throw(zxv_record("name", zxv_string("NegativeArraySizeException")));
  }
  zx_value samples = zxv_array();
  gdx_extend(samples, size, zxv_number(0));
  zx_value state = zxv_record("samples", samples, "count", zxv_number(0), "next",
                              zxv_number(0), "dirty", zxv_boolean(1));
  zx_value window = zxv_object();
  static const char *const names[] = {
      "hasEnoughData", "clear",         "addValue",          "getMean",
      "getOldest",     "getLatest",     "standardDeviation", "getLowest",
      "getHighest",    "getValueCount", "getWindowSize",     "getWindowValues"};
  for (int i = 0; i <= WINDOW_VALUES; i++) {
    u_set(window, names[i], u_bind(window_method, state, i, 0));
  }
  return gdx_identify(window, "com.badlogic.gdx.math.WindowedMean");
}

static zx_value counter_reset(zx_value self, zx_value args) {
  u_number(self, "count", 0);
  u_number(self, "total", 0);
  u_number(self, "min", FLT_MAX);
  u_number(self, "max", -FLT_MAX);
  u_number(self, "average", 0);
  u_number(self, "latest", 0);
  u_number(self, "value", 0);
  zx_value mean = u_get(self, "mean");
  if (!u_is_null(mean)) {
    zxv_method0(mean, "clear");
  }
  return zxv_undefined();
}

static zx_value counter_put(zx_value self, zx_value args) {
  float sample = u_at_number(args, 0);
  float total = (float)u_num(self, "total") + sample;
  int count = gdx_i32(u_num(self, "count") + 1);
  u_number(self, "latest", sample);
  u_number(self, "total", total);
  u_number(self, "count", count);
  u_number(self, "average", total / count);
  zx_value mean = u_get(self, "mean");
  float value = sample;
  if (!u_is_null(mean)) {
    zxv_method1(mean, "addValue", zxv_number(sample));
    value = u_value_number(zxv_method0(mean, "getMean"));
  }
  u_number(self, "value", value);
  if (u_is_null(mean) || zxv_truth(zxv_method0(mean, "hasEnoughData"))) {
    if (value < u_num(self, "min")) {
      u_number(self, "min", value);
    }
    if (value > u_num(self, "max")) {
      u_number(self, "max", value);
    }
  }
  return zxv_undefined();
}

#include "float_text.h"

static const char *counter_fields[] = {"count",   "total",  "min",  "max",
                                       "average", "latest", "value"};

static zx_value counter_string(zx_value self, zx_value args) {
  zx_value text = zxv_string("FloatCounter{");
  for (int i = 0; i < u_count(counter_fields); ++i) {
    if (i) {
      text = zxv_concat(text, zxv_string(", "));
    }
    text = zxv_concat(text, zxv_string(counter_fields[i]));
    text = zxv_concat(text, zxv_string("="));
    zx_value value = u_get(self, counter_fields[i]);
    text = zxv_concat(text,
                      i ? gdx_float_text(zxv_as_number(value)) : zxv_to_string(value));
  }
  return zxv_concat(text, zxv_string("}"));
}

static zx_value counter_new(zx_value context, zx_value args) {
  zx_value counter = zxv_object();
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "toString", counter_string);
    for (int i = 0; i < u_count(counter_fields); i++) {
      gdx_share_number(methods, counter_fields[i], i == 0);
    }
    gdx_share_self(methods, "put", counter_put);
    gdx_share_self(methods, "reset", counter_reset);
    gdx_identify(methods, "com.badlogic.gdx.math.FloatCounter");
  }
  zxv_set_prototype(counter, methods);

  for (int i = 0; i < u_count(counter_fields); i++) {
    zxv_set(counter, zxv_string(counter_fields[i]),
            gdx_field_number(zxv_number(0), i == 0));
  }
  u_set(counter, "mean", u_int(args, 0) > 1 ? window_new(context, args) : zxv_null());

  counter_reset(counter, args);
  return counter;
}
