/* Ported from libGDX 1.14.2 Interpolation.java (Apache-2.0, see LIBGDX-LICENSE).
 * Curves retain the upstream parameterization and float rounding, including
 * MathUtils' table indexing. The portable math core supplies transcendentals. */
enum {
  I_LINEAR,
  I_SMOOTH,
  I_SMOOTH2,
  I_SMOOTHER,
  I_ROOT2_IN,
  I_ROOT2_OUT,
  I_ROOT3_IN,
  I_ROOT3_OUT,
  I_SINE,
  I_CIRCLE,
  I_POW,
  I_EXP,
  I_ELASTIC,
  I_SWING,
  I_BOUNCE
};

enum { I_BOTH, I_IN, I_OUT };

static void bounce_error(const char *message) {
  zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                       zxv_string(message)));
}

static zx_value bounce_parameters(zx_value args) {
  zx_value first = u_at(args, 0);
  if (zxv_is_array(first)) {
    if (zxv_length(first) != zxv_length(u_at(args, 1))) {
      bounce_error("Must be the same number of widths and heights.");
    }
    return args;
  }
  int n = u_int(args, 0);
  if (n < 2 || n > 5) {
    gdx_raise("IllegalArgumentException", "bounces cannot be < 2 or > 5: #", n, 0, 0);
  }
  /* The first segment starts halfway through the first parabola. */
  float widths[] = {1.2f, .4f,  0,   0,    0, .8f, .4f, .2f, 0,   0,
                    .68f, .34f, .2f, .15f, 0, .6f, .3f, .2f, .1f, .1f};
  float heights[] = {1, .33f, 0,    0,    0, 1, .33f, .1f, 0,    0,
                     1, .26f, .11f, .03f, 0, 1, .45f, .3f, .15f, .06f};
  zx_value w = zxv_array(), h = zxv_array();
  for (int i = 0; i < n; i++) {
    int index = (n - 2) * 5 + i;
    zxv_method1(w, "push", zxv_number(widths[index]));
    zxv_method1(h, "push", zxv_number(heights[index]));
  }
  return zxv_list(w, h);
}

static float bounce_out(zx_value params, float a, int symmetric) {
  if (!symmetric && a == 1) {
    return 1;
  }
  zx_value widths = u_at(params, 0), heights = u_at(params, 1);
  if (zxv_length(widths) == 0) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
  }
  float first = u_at_number(widths, 0);
  float test = a + first / 2;
  if (symmetric && test < first) {
    return test / (first / 2) - 1;
  }
  if (a == 1) {
    return 1;
  }
  a = test;
  float width = 0, height = 0;
  for (int i = 0; i < zxv_length(widths); i++) {
    width = u_at_number(widths, i);
    if (a <= width) {
      height = u_at_number(heights, i);
      break;
    }
    a -= width;
  }
  a /= width;
  float z = 4 / width * height * a;
  return 1 - (z - z * a) * width;
}

static float curve_value(int kind, int direction, zx_value params, float a) {
  switch (kind) {
  case I_LINEAR:
    return a;
  case I_SMOOTH:
  case I_SMOOTH2:
    if (kind == I_SMOOTH2) {
      a = a * a * (3 - 2 * a);
    }
    return a * a * (3 - 2 * a);
  case I_SMOOTHER:
    return a * a * a * (a * (a * 6 - 15) + 10);
  case I_ROOT2_IN:
    return a < 1e-6f ? 0 : (float)sqrt(a);
  case I_ROOT2_OUT:
    return a < 1e-6f ? 0 : a > 1 ? 1 : 1 - (float)sqrt(1 - a);
  case I_ROOT3_IN:
    return (float)cbrt(a);
  case I_ROOT3_OUT:
    return 1 - (float)cbrt(1 - a);
  case I_SINE:
    if (direction == I_BOTH) {
      return (1 - gdx_sin(a * GDX_PI, 0, 1)) / 2;
    }
    return direction == I_IN ? 1 - gdx_sin(a * (GDX_PI / 2), 0, 1)
                             : gdx_sin(a * (GDX_PI / 2), 0, 0);
  case I_BOUNCE:
    if (direction == I_IN) {
      return 1 - bounce_out(params, 1 - a, 0);
    }
    if (direction == I_OUT) {
      return bounce_out(params, a, 0);
    }
    return a <= .5f ? (1 - bounce_out(params, 1 - 2 * a, 1)) / 2
                    : bounce_out(params, 2 * a - 1, 1) / 2 + .5f;
  }

  int both = direction == I_BOTH;
  int out = direction == I_OUT || (both && a > .5f);
  float x = (out ? a - 1 : a) * (both ? 2 : 1);
  float divisor = both ? 2 : 1;
  if (kind == I_CIRCLE) {
    float root = (float)sqrt(1 - x * x);
    return out ? (both ? (root + 1) / 2 : root) : (1 - root) / divisor;
  }
  if (kind == I_POW) {
    int power = u_int(params, 0);
    float magnitude = (float)pow(x, power) / divisor;
    return out ? 1 + (power % 2 == 0 ? -magnitude : magnitude) : magnitude;
  }
  float value = u_at_number(params, 0);
  if (kind == I_SWING) {
    float scale = value * divisor;
    return x * x * ((scale + 1) * x + (out ? scale : -scale)) / divisor + (out ? 1 : 0);
  }
  float power = u_at_number(params, 1);
  if (kind == I_EXP) {
    float min = (float)pow(value, -power);
    float scale = 1 / (1 - min);
    float exponent = both  ? (out ? -power : power) * (2 * a - 1)
                     : out ? -power * a
                           : power * (a - 1);
    float amount = ((float)pow(value, exponent) - min) * scale / divisor;
    return out ? 1 - amount : amount;
  }
  if (direction == I_IN && a >= .99) {
    return 1;
  }
  if (direction == I_OUT && a == 0) {
    return 0;
  }
  int count = u_int(params, 2);
  float phase = count * GDX_PI * (count % 2 == 0 ? 1 : -1);
  float scale = u_at_number(params, 3);
  float t = out ? -x : x;
  float amount =
      (float)pow(value, power * (t - 1)) * gdx_sin(t * phase, 0, 0) * scale / divisor;
  return out ? 1 - amount : amount;
}

static zx_value curve_apply(zx_value binding, zx_value args) {
  int range = !u_is_undefined(u_at(args, 2));
  float a = u_at_number(args, range ? 2 : 0);
  float t = curve_value(u_int(binding, 1), u_int(binding, 2), u_at(binding, 0), a);
  if (range) {
    float start = u_at_number(args, 0), end = u_at_number(args, 1);
    t = start + (end - start) * t;
  }
  return zxv_number(t);
}

static zx_value curve(int kind, int direction, zx_value params) {
  if (kind == I_BOUNCE) {
    params = bounce_parameters(params);
  }
  zx_value value = zxv_record("apply", u_bind(curve_apply, params, kind, direction));
  gdx_identify(value, "com.badlogic.gdx.math.Interpolation");
  if (kind >= I_POW && kind <= I_BOUNCE) {
    const char *classes[] = {"com.badlogic.gdx.math.Interpolation.Pow",
                             "com.badlogic.gdx.math.Interpolation.PowIn",
                             "com.badlogic.gdx.math.Interpolation.PowOut",
                             "com.badlogic.gdx.math.Interpolation.Exp",
                             "com.badlogic.gdx.math.Interpolation.ExpIn",
                             "com.badlogic.gdx.math.Interpolation.ExpOut",
                             "com.badlogic.gdx.math.Interpolation.Elastic",
                             "com.badlogic.gdx.math.Interpolation.ElasticIn",
                             "com.badlogic.gdx.math.Interpolation.ElasticOut",
                             "com.badlogic.gdx.math.Interpolation.Swing",
                             "com.badlogic.gdx.math.Interpolation.SwingIn",
                             "com.badlogic.gdx.math.Interpolation.SwingOut",
                             "com.badlogic.gdx.math.Interpolation.Bounce",
                             "com.badlogic.gdx.math.Interpolation.BounceIn",
                             "com.badlogic.gdx.math.Interpolation.BounceOut"};
    int index = 3 * (kind - I_POW);
    if (kind <= I_ELASTIC && direction != I_BOTH) {
      gdx_identify(value, classes[index]);
    }
    if (kind == I_BOUNCE && direction != I_OUT) {
      gdx_identify(value, classes[index + I_OUT]);
    }
    gdx_identify(value, classes[index + direction]);
  }
  return value;
}

static zx_value curve_new(zx_value binding, zx_value args) {
  return curve(u_int(binding, 1), u_int(binding, 2), args);
}

/* A program's own curve, in place of a subclass. */
static zx_value own_curve_apply(zx_value shape, zx_value args) {
  if (gdx_count(args) < 3) {
    return zxv_call1(shape, u_at(args, 0));
  }
  float start = u_at_number(args, 0), end = u_at_number(args, 1),
        part = zxv_as_number(zxv_call1(shape, u_at(args, 2)));
  return zxv_number(start + (end - start) * part);
}

static zx_value own_curve_new(zx_value unused, zx_value args) {
  zx_value self = zxv_record("apply", zxv_bind(own_curve_apply, u_at(args, 0)));
  return gdx_identify(self, "com.badlogic.gdx.math.Interpolation");
}

static zx_value interpolation_curves(void) {
  zx_value curves = zxv_bind(own_curve_new, zxv_null());
  const char *simple[] = {"linear",        "smooth",        "smooth2",
                          "smoother",      "pow2InInverse", "pow2OutInverse",
                          "pow3InInverse", "pow3OutInverse"};
  for (int i = 0; i <= I_ROOT3_OUT; i++) {
    u_set(curves, simple[i], curve(i, I_BOTH, zxv_undefined()));
  }
  const char *names[] = {"sine",      "sineIn",     "sineOut",  "circle",   "circleIn",
                         "circleOut", "pow2",       "pow2In",   "pow2Out",  "pow3",
                         "pow3In",    "pow3Out",    "pow4",     "pow4In",   "pow4Out",
                         "pow5",      "pow5In",     "pow5Out",  "exp5",     "exp5In",
                         "exp5Out",   "exp10",      "exp10In",  "exp10Out", "elastic",
                         "elasticIn", "elasticOut", "swing",    "swingIn",  "swingOut",
                         "bounce",    "bounceIn",   "bounceOut"};
  int kinds[] = {I_SINE, I_CIRCLE, I_POW,     I_POW,   I_POW,   I_POW,
                 I_EXP,  I_EXP,    I_ELASTIC, I_SWING, I_BOUNCE};
  for (int i = 0; i < u_count(names); i++) {
    int kind = kinds[i / 3], direction = i % 3;
    zx_value params = zxv_undefined();
    if (kind == I_POW) {
      params = zxv_list(zxv_number(i / 3));
    } else if (kind == I_EXP) {
      params = zxv_list(zxv_number(2), zxv_number(i / 3 == 6 ? 5 : 10));
    } else if (kind == I_ELASTIC) {
      params = zxv_list(zxv_number(2), zxv_number(10),
                        zxv_number(direction == I_IN ? 6 : 7), zxv_number(1));
    } else if (kind == I_SWING) {
      params = zxv_list(zxv_number(direction == I_BOTH ? 1.5 : 2));
    } else if (kind == I_BOUNCE) {
      params = zxv_list(zxv_number(4));
    }
    u_set(curves, names[i], curve(kind, direction, params));
  }
  u_set(curves, "fade", u_get(curves, "smoother"));
  u_set(curves, "slowFast", u_get(curves, "pow2In"));
  u_set(curves, "fastSlow", u_get(curves, "pow2Out"));
  return curves;
}
