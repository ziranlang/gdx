#ifndef GDX_PARTICLE_VALUES_H
#define GDX_PARTICLE_VALUES_H

/* The particle editor uses the same ranges and curves as the emitter. A setter
 * keeps the supplied array, load copies it and set reuses same-sized storage. */
enum {
  PV_BASE,
  PV_NUMERIC,
  PV_RANGE,
  PV_SCALED,
  PV_INDEPENDENT,
  PV_GRADIENT,
  PV_SHAPE
};

enum {
  PV_GET,
  PV_PUT,
  PV_LOAD,
  PV_SET,
  PV_LOW,
  PV_HIGH,
  PV_SCALE,
  PV_SAMPLE,
  PV_CURVE
};

enum {
  PV_ACTIVE,
  PV_ALWAYS,
  PV_VALUE,
  PV_MIN,
  PV_MAX,
  PV_HIGH_MIN,
  PV_HIGH_MAX,
  PV_RELATIVE,
  PV_SCALING,
  PV_TIMELINE,
  PV_INDEPENDENCE,
  PV_COLORS,
  PV_EDGES,
  PV_FORM,
  PV_SIDE
};

static const char *particle_keys[] = {
    "active",      "alwaysActive", "value",    "lowMin",  "lowMax",
    "highMin",     "highMax",      "relative", "scaling", "timeline",
    "independent", "colors",       "edges",    "shape",   "side"};
static const char *particle_getters[] = {
    "isActive",      "isAlwaysActive", "getValue",   "getLowMin",  "getLowMax",
    "getHighMin",    "getHighMax",     "isRelative", "getScaling", "getTimeline",
    "isIndependent", "getColors",      "isEdges",    "getShape",   "getSide"};
static const char *particle_setters[] = {
    "setActive",      "setAlwaysActive", "setValue",    "setLowMin",  "setLowMax",
    "setHighMin",     "setHighMax",      "setRelative", "setScaling", "setTimeline",
    "setIndependent", "setColors",       "setEdges",    "setShape",   "setSide"};

static void particle_null(void) {
  zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
}

static void particle_copy(zx_value dest, zx_value src, int load) {
  if (u_is_null(src)) {
    particle_null();
  }
  for (int i = load ? PV_ACTIVE : PV_MIN; i < u_count(particle_keys); i++) {
    const char *key = particle_keys[i];
    zx_value value = u_get(src, key), old = u_get(dest, key);
    if (u_is_undefined(value) || u_is_undefined(old)) {
      continue;
    }
    if (i == PV_SCALING || i == PV_TIMELINE || i == PV_COLORS) {
      if (u_is_null(value) || (!load && u_is_null(old))) {
        particle_null();
      }
      int n = zxv_length(value);
      if (load || zxv_length(old) != n) {
        old = zxv_array();
        for (int j = 0; j < n; j++) {
          u_push(old, u_at(value, j));
        }
      } else {
        for (int j = 0; j < n; j++) {
          zxv_set(old, zxv_number(j), u_at(value, j));
        }
      }
      value = old;
    }
    u_set(dest, key, value);
  }
}

static float particle_at(zx_value values, int i) {
  if (u_is_null(values)) {
    particle_null();
  }
  if (i < 0 || i >= zxv_length(values)) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  return (float)u_at_number(values, i);
}

static zx_value particle_curve(zx_value data, float percent, int color, zx_value out,
                               int offset) {
  zx_value times = u_get(data, "timeline"),
           values = u_get(data, color ? "colors" : "scaling");
  if (u_is_null(times)) {
    particle_null();
  }
  int n = zxv_length(times), end = 1;
  while (end < n && !(particle_at(times, end) > percent)) {
    end++;
  }
  int start = end - 1;
  if (!color && end >= n) {
    return zxv_number(particle_at(values, n - 1));
  }
  float t = particle_at(times, start);
  float factor = end < n ? (percent - t) / (particle_at(times, end) - t) : 0;

  int stride = color ? 3 : 1;
  for (int i = 0; i < stride; i++) {
    float a = particle_at(values, stride * start + i);
    if (end < n) {
      a += (particle_at(values, stride * end + i) - a) * factor;
    }
    if (!color) {
      return zxv_number(a);
    }
    if (u_is_null(out)) {
      particle_null();
    }
    if (offset + i < 0 || offset + i >= zxv_length(out)) {
      zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
    }
    zxv_set(out, zxv_number(offset + i), zxv_number(a));
  }
  return out;
}

static void particle_scale(zx_value data, float factor, int high) {
  for (int i = PV_MIN; i <= (high ? PV_HIGH_MAX : PV_MAX); i++) {
    const char *key = particle_keys[i];
    u_number(data, key, (float)u_num(data, key) * factor);
  }
}

static zx_value particle_value_method(zx_value binding, zx_value args) {
  zx_value data = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), field = u_int(binding, 2);
  if (op == PV_GET) {
    if (field == PV_ACTIVE && zxv_truth(u_get(data, "alwaysActive"))) {
      return zxv_boolean(1);
    }
    return u_get(data, particle_keys[field]);
  }
  if (op == PV_PUT) {
    if (field >= PV_VALUE && field <= PV_HIGH_MAX) {
      first = gdx_field_number(first, 0);
    }
    u_set(data, particle_keys[field], first);
  } else if (op == PV_LOAD || op == PV_SET) {
    if (u_is_null(first)) {
      particle_null();
    }
    particle_copy(data, u_get(first, "__particleValue"), op == PV_LOAD);
  } else if (op == PV_LOW || op == PV_HIGH) {
    int index = op == PV_LOW ? PV_MIN : PV_HIGH_MIN;
    u_set(data, particle_keys[index], gdx_field_number(first, 0));
    u_set(data, particle_keys[index + 1],
          gdx_field_number(zxv_length(args) > 1 ? u_at(args, 1) : first, 0));
  } else if (op == PV_SCALE) {
    particle_scale(data, u_at_number(args, 0), field);
  } else if (op == PV_SAMPLE) {
    zx_value stream = u_get(zxv_import("./math.c", "MathUtils"), "random");
    float min = u_num(data, particle_keys[field]),
          max = u_num(data, particle_keys[field + 1]);
    return zxv_number(min + (max - min) *
                                (float)zxv_as_number(zxv_method0(stream, "nextFloat")));
  } else if (op == PV_CURVE) {
    if (field && zxv_length(args) > 1) {
      particle_curve(data, u_at_number(args, 0), 1, u_at(args, 1), u_int(args, 2));
      return zxv_undefined();
    }
    return particle_curve(data, u_at_number(args, 0), field, u_get(data, "scratch"), 0);
  }
  return zxv_undefined();
}

static zx_value particle_curve_value(int kind, zx_value scratch, int spatial) {
  zx_value self = zxv_object(), data = zxv_object();
  u_set(self, "__particleValue", data);
  int range = kind >= PV_RANGE && kind <= PV_INDEPENDENT,
      scaled = range && kind != PV_RANGE;
  for (int i = 0; i < u_count(particle_keys); i++) {
    zx_value initial = zxv_boolean(0);
    if (i == PV_ACTIVE || (i == PV_ALWAYS && !spatial)) {
      initial = zxv_boolean(i == PV_ALWAYS && kind == PV_GRADIENT);
    } else if ((kind == PV_NUMERIC && i == PV_VALUE) ||
               (range && (i == PV_MIN || i == PV_MAX)) ||
               (scaled && (i == PV_HIGH_MIN || i == PV_HIGH_MAX))) {
      initial = zxv_number(0);
    } else if ((i == PV_RELATIVE && scaled) ||
               (i == PV_INDEPENDENCE && kind == PV_INDEPENDENT) ||
               (i == PV_EDGES && kind == PV_SHAPE)) {
      initial = zxv_boolean(0);
    } else if (i == PV_TIMELINE && (scaled || kind == PV_GRADIENT)) {
      initial = zxv_list(zxv_number(0));
    } else if (i == PV_SCALING && scaled) {
      initial = zxv_list(zxv_number(1));
    } else if (i == PV_COLORS && kind == PV_GRADIENT) {
      initial = zxv_list(zxv_number(1), zxv_number(1), zxv_number(1));
    } else if ((i == PV_FORM || i == PV_SIDE) && kind == PV_SHAPE) {
      initial = zxv_null();
    } else {
      continue;
    }
    if (spatial && (i == PV_ACTIVE || i == PV_TIMELINE)) {
      gdx_number_field(self, data, particle_keys[i], i == PV_ACTIVE ? 4 : 5, initial);
    } else {
      u_set(data, particle_keys[i], initial);
    }
    u_set(self, particle_getters[i], u_bind(particle_value_method, data, PV_GET, i));
    u_set(self, particle_setters[i], u_bind(particle_value_method, data, PV_PUT, i));
  }
  u_set(self, "load", u_bind(particle_value_method, data, PV_LOAD, 0));
  if (range) {
    u_set(self, "setLow", u_bind(particle_value_method, data, PV_LOW, 0));
    u_set(self, "newLowValue", u_bind(particle_value_method, data, PV_SAMPLE, PV_MIN));
    if (!spatial) {
      u_set(self, "set", u_bind(particle_value_method, data, PV_SET, 0));
      u_set(self, "scale", u_bind(particle_value_method, data, PV_SCALE, scaled));
    }
  }
  if (scaled) {
    u_set(self, "setHigh", u_bind(particle_value_method, data, PV_HIGH, 0));
    u_set(self, "newHighValue",
          u_bind(particle_value_method, data, PV_SAMPLE, PV_HIGH_MIN));
    u_set(self, "getScale", u_bind(particle_value_method, data, PV_CURVE, 0));
  }
  if (kind == PV_GRADIENT) {
    u_set(data, "scratch", scratch);
    u_set(self, "getColor", u_bind(particle_value_method, data, PV_CURVE, 1));
  }
  return self;
}

#endif
