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
  zx_value data = u_get(u_at(binding, 0), "__particleValue"), first = u_at(args, 0);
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

/* What a new value of KIND has in the field I. */
enum {
  PARTICLE_ABSENT,
  PARTICLE_OFF,
  PARTICLE_ON,
  PARTICLE_ZERO,
  PARTICLE_START,
  PARTICLE_FULL,
  PARTICLE_WHITE,
  PARTICLE_NONE
};

static int particle_initial(int kind, int spatial, int i) {
  int range = kind >= PV_RANGE && kind <= PV_INDEPENDENT,
      scaled = range && kind != PV_RANGE;
  if (i == PV_ACTIVE || (i == PV_ALWAYS && !spatial)) {
    return i == PV_ALWAYS && kind == PV_GRADIENT ? PARTICLE_ON : PARTICLE_OFF;
  }
  if ((kind == PV_NUMERIC && i == PV_VALUE) ||
      (range && (i == PV_MIN || i == PV_MAX)) ||
      (scaled && (i == PV_HIGH_MIN || i == PV_HIGH_MAX))) {
    return PARTICLE_ZERO;
  }
  if ((i == PV_RELATIVE && scaled) ||
      (i == PV_INDEPENDENCE && kind == PV_INDEPENDENT) ||
      (i == PV_EDGES && kind == PV_SHAPE)) {
    return PARTICLE_OFF;
  }
  if (i == PV_TIMELINE && (scaled || kind == PV_GRADIENT)) {
    return PARTICLE_START;
  }
  if (i == PV_SCALING && scaled) {
    return PARTICLE_FULL;
  }
  if (i == PV_COLORS && kind == PV_GRADIENT) {
    return PARTICLE_WHITE;
  }
  return (i == PV_FORM || i == PV_SIDE) && kind == PV_SHAPE ? PARTICLE_NONE
                                                            : PARTICLE_ABSENT;
}

static zx_value particle_first(int initial) {
  switch (initial) {
  case PARTICLE_OFF:
  case PARTICLE_ON:
    return zxv_boolean(initial == PARTICLE_ON);
  case PARTICLE_ZERO:
    return zxv_number(0);
  case PARTICLE_START:
    return zxv_list(zxv_number(0));
  case PARTICLE_FULL:
    return zxv_list(zxv_number(1));
  case PARTICLE_WHITE:
    return zxv_list(zxv_number(1), zxv_number(1), zxv_number(1));
  }
  return zxv_null();
}

static void particle_share(zx_value methods, int kind, int spatial) {
  int range = kind >= PV_RANGE && kind <= PV_INDEPENDENT,
      scaled = range && kind != PV_RANGE;
  for (int i = 0; i < u_count(particle_keys); i++) {
    if (particle_initial(kind, spatial, i)) {
      gdx_share(methods, particle_getters[i], particle_value_method, PV_GET, i);
      gdx_share(methods, particle_setters[i], particle_value_method, PV_PUT, i);
    }
  }
  gdx_share(methods, "load", particle_value_method, PV_LOAD, 0);
  if (range) {
    gdx_share(methods, "setLow", particle_value_method, PV_LOW, 0);
    gdx_share(methods, "newLowValue", particle_value_method, PV_SAMPLE, PV_MIN);
  }
  if (range && !spatial) {
    gdx_share(methods, "set", particle_value_method, PV_SET, 0);
    gdx_share(methods, "scale", particle_value_method, PV_SCALE, scaled);
  }
  if (scaled) {
    gdx_share(methods, "setHigh", particle_value_method, PV_HIGH, 0);
    gdx_share(methods, "newHighValue", particle_value_method, PV_SAMPLE, PV_HIGH_MIN);
    gdx_share(methods, "getScale", particle_value_method, PV_CURVE, 0);
  }
  if (kind == PV_GRADIENT) {
    gdx_share(methods, "getColor", particle_value_method, PV_CURVE, 1);
  }
}

static zx_value particle_curve_value(int kind, zx_value scratch, int spatial) {
  zx_value data = zxv_object(), self = zxv_record("__particleValue", data), methods;
  if (gdx_class(self, "particle_value", 2 * kind + spatial, &methods)) {
    particle_share(methods, kind, spatial);
  }
  /* The fields of each kind, as 1 + the number of the field. */
  static unsigned char plans[2 * PV_SHAPE + 2][u_count(particle_keys) + 1],
      firsts[2 * PV_SHAPE + 2][u_count(particle_keys)];
  unsigned char *plan = plans[2 * kind + spatial], *first = firsts[2 * kind + spatial];
  if (!plan[0]) {
    for (int i = 0, count = 0; i < u_count(particle_keys); i++) {
      int initial = particle_initial(kind, spatial, i);
      if (initial) {
        plan[count] = i + 1;
        first[count++] = initial;
      }
    }
  }
  for (int at = 0; plan[at]; at++) {
    int i = plan[at] - 1;
    zx_value initial = particle_first(first[at]);
    if (spatial && (i == PV_ACTIVE || i == PV_TIMELINE)) {
      gdx_number_accessor(self, data, particle_keys[i], i == PV_ACTIVE ? 4 : 5,
                          initial);
    } else {
      u_set(data, particle_keys[i], initial);
    }
  }
  if (kind == PV_GRADIENT) {
    u_set(data, "scratch", scratch);
  }
  return self;
}

#endif
