#ifndef GDX_PARTICLE_TEXT_H
#define GDX_PARTICLE_TEXT_H
#include "float_text.h"
#include "number_parse.h"

/* The particle editor's line format. Readers supply readLine(), and mark() and
 * reset() where they support them; writers supply write(). */
static void particle_error(const char *name, zx_value message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message));
}

static void particle_write(zx_value out, zx_value text) {
  if (u_is_null(out)) {
    particle_null();
  }
  zxv_method1(out, "write", zxv_concat(text, zxv_string("\n")));
}

static zx_value particle_read_line(zx_value in) {
  if (u_is_null(in)) {
    particle_null();
  }
  zx_value line = zxv_method0(in, "readLine");
  return u_is_undefined(line) ? zxv_null() : line;
}

static zx_value particle_trim(zx_value text) {
  int start = 0, end = zxv_length(text);
  while (start < end && zxv_char_code(text, start) <= 32) {
    start++;
  }
  while (start < end && zxv_char_code(text, end - 1) <= 32) {
    end--;
  }
  return zxv_units(text, start, end - start);
}

/* The text after a line's first colon, or the whole line without one. */
static zx_value particle_tail(zx_value line) {
  return particle_trim(zxv_units_after(line, zxv_find(line, zxv_string(":"), 0) + 1));
}

static zx_value particle_read(zx_value in, zx_value name) {
  zx_value line = particle_read_line(in);
  if (u_is_null(line)) {
    particle_error("IOException", zxv_concat(zxv_string("Missing value: "), name));
  }
  return particle_tail(line);
}

static int particle_true(zx_value text) {
  const char *yes = "true";
  if (zxv_length(text) != 4) {
    return 0;
  }
  for (int i = 0; i < 4; i++) {
    int c = zxv_char_code(text, i);
    if (c != yes[i] && c != yes[i] - 32) {
      return 0;
    }
  }
  return 1;
}

static void particle_number_error(zx_value text) {
  zx_value quoted = zxv_concat(zxv_string("For input string: \""), text);
  particle_error("NumberFormatException", zxv_concat(quoted, zxv_string("\"")));
}

static int particle_integer(zx_value text) {
  int n = zxv_length(text), sign = n ? (int)zxv_char_code(text, 0) : 0,
      first = sign == '-' || sign == '+';
  double value = 0;
  for (int i = first; i < n; i++) {
    int digit = (int)zxv_char_code(text, i) - '0';
    if (digit < 0 || digit > 9 || value > 2147483648.0) {
      particle_number_error(text);
    }
    value = value * 10 + digit;
  }
  if (sign == '-') {
    value = -value;
  }
  if (first == n || value > 2147483647.0 || value < -2147483648.0) {
    particle_number_error(text);
  }
  return (int)value;
}

static zx_value particle_float(zx_value text) {
  double value = 0;
  if (!zxv_length(text)) {
    particle_error("NumberFormatException", zxv_string("empty String"));
  }
  if (!gdx_parse_real(text, 0, zxv_length(text), 1, &value)) {
    particle_number_error(text);
  }
  return zxv_number((float)value);
}

/* Fields in file order. Each value class owns the subset it was created with. */
static const int particle_lines[] = {PV_VALUE,    PV_MIN,      PV_MAX,     PV_HIGH_MIN,
                                     PV_HIGH_MAX, PV_RELATIVE, PV_SCALING, PV_COLORS,
                                     PV_TIMELINE, PV_FORM,     PV_EDGES,   PV_SIDE};

static zx_value particle_flag_text(zx_value value) {
  return zxv_string(zxv_truth(value) ? "true" : "false");
}

static void particle_put(zx_value out, zx_value name, zx_value text) {
  particle_write(out, zxv_concat(zxv_concat(name, zxv_string(": ")), text));
}

static int particle_skips(zx_value data, int field) {
  if (u_is_undefined(u_get(data, particle_keys[field]))) {
    return 1;
  }
  if (field != PV_EDGES && field != PV_SIDE) {
    return 0;
  }
  zx_value shape = u_get(data, "shape");
  return u_is_null(shape) || !zxv_equal(u_get(shape, "__name"), zxv_string("ellipse"));
}

static void particle_save(zx_value data, zx_value out) {
  if (zxv_truth(u_get(data, "alwaysActive"))) {
    u_set(data, "active", zxv_boolean(1));
  } else {
    particle_put(out, zxv_string("active"), particle_flag_text(u_get(data, "active")));
  }
  for (int i = 0; zxv_truth(u_get(data, "active")) && i < u_count(particle_lines);
       i++) {
    int field = particle_lines[i];
    if (particle_skips(data, field)) {
      continue;
    }
    zx_value name = zxv_string(particle_keys[field]), value = zxv_get(data, name);
    if (field == PV_SCALING || field == PV_COLORS || field == PV_TIMELINE) {
      if (u_is_null(value)) {
        particle_null();
      }
      int n = zxv_length(value);
      particle_put(out, zxv_concat(name, zxv_string("Count")),
                   zxv_to_string(zxv_number(n)));
      for (int j = 0; j < n; j++) {
        particle_put(out, zxv_concat(name, zxv_to_string(zxv_number(j))),
                     gdx_float_text(u_at_number(value, j)));
      }
    } else if (field == PV_FORM || field == PV_SIDE) {
      particle_put(out, name,
                   u_is_null(value) ? zxv_string("null") : u_get(value, "__name"));
    } else {
      particle_put(out, name,
                   field == PV_RELATIVE || field == PV_EDGES
                       ? particle_flag_text(value)
                       : gdx_float_text(zxv_as_number(value)));
    }
  }
  zx_value independent = u_get(data, "independent");
  if (!u_is_undefined(independent)) {
    particle_put(out, zxv_string("independent"), particle_flag_text(independent));
  }
}

/* Files from before 1.9 lack this line, so the next header is put back. */
static void particle_read_independent(zx_value data, zx_value in) {
  zx_value supported = u_get(in, "markSupported");
  int marks = u_is_function(supported) &&
              zxv_truth(zxv_call_receiver(supported, in, zxv_array()));
  if (marks) {
    zxv_method1(in, "mark", zxv_number(100));
  }
  zx_value line = particle_read_line(in);
  if (u_is_null(line)) {
    particle_error("IOException", zxv_string("Missing value: independent"));
  }
  if (zxv_find(line, zxv_string("independent"), 0) >= 0) {
    u_set(data, "independent", zxv_boolean(particle_true(particle_tail(line))));
  } else if (marks) {
    zxv_method0(in, "reset");
  } else {
    zx_value message = zxv_string(
        "The loaded particle effect descriptor file uses an old invalid format. Please "
        "download the latest version of the Particle Editor tool and recreate the file "
        "by loading and saving it again.");
    zxv_method2(u_get(zxv_import("./services.c", "services"), "app"), "error",
                zxv_string("ParticleEmitter"), message);
    particle_error("IOException", message);
  }
}

static void particle_load(zx_value data, zx_value in) {
  int active = zxv_truth(u_get(data, "alwaysActive")) ||
               particle_true(particle_read(in, zxv_string("active")));
  u_set(data, "active", zxv_boolean(active));
  for (int i = 0; active && i < u_count(particle_lines); i++) {
    int field = particle_lines[i];
    if (particle_skips(data, field)) {
      continue;
    }
    zx_value name = zxv_string(particle_keys[field]), value;
    if (field == PV_SCALING || field == PV_COLORS || field == PV_TIMELINE) {
      int n =
          particle_integer(particle_read(in, zxv_concat(name, zxv_string("Count"))));
      if (n < 0) {
        particle_error("NegativeArraySizeException", zxv_to_string(zxv_number(n)));
      }
      value = zxv_array();
      gdx_extend(value, n, zxv_number(0));
      zxv_set(data, name, value);
      for (int j = 0; j < n; j++) {
        zx_value key = zxv_concat(name, zxv_to_string(zxv_number(j)));
        zxv_set(value, zxv_number(j), particle_float(particle_read(in, key)));
      }
      continue;
    }
    zx_value text = particle_read(in, name);
    if (field == PV_FORM) {
      value = zxv_method1(zxv_import("./contracts.c", "SpawnShape"), "valueOf", text);
    } else if (field == PV_SIDE) {
      value =
          zxv_method1(zxv_import("./contracts.c", "SpawnEllipseSide"), "valueOf", text);
    } else if (field == PV_RELATIVE || field == PV_EDGES) {
      value = zxv_boolean(particle_true(text));
    } else {
      value = particle_float(text);
    }
    zxv_set(data, name, value);
  }
  if (!u_is_undefined(u_get(data, "independent"))) {
    particle_read_independent(data, in);
  }
}

static zx_value particle_value_save(zx_value self, zx_value args) {
  particle_save(u_get(self, "__particleValue"), u_at(args, 0));
  return zxv_undefined();
}

/* load() copies another value or reads lines. */
static zx_value particle_value_load(zx_value self, zx_value args) {
  zx_value data = u_get(self, "__particleValue"), source = u_at(args, 0);
  if (u_is_null(source)) {
    particle_null();
  }
  zx_value values = u_get(source, "__particleValue");
  if (u_is_undefined(values)) {
    particle_load(data, source);
  } else {
    particle_copy(data, values, 1);
  }
  return zxv_undefined();
}
#endif
