#ifndef GDX_RANDOM_XS128_H
#define GDX_RANDOM_XS128_H
#include "random_next.h"
#include "long_value.h"

/* RandomXS128.java (libGDX 1.14.2, Apache-2.0). Keep the stream's four
 * 32-bit words separate across calls. A ZX number cannot store a full seed. */
static uint64_t xs_mix(uint64_t x) {
  x ^= x >> 33;
  x *= UINT64_C(0xff51afd7ed558ccd);
  x ^= x >> 33;
  x *= UINT64_C(0xc4ceb9fe1a85ec53);
  return x ^ (x >> 33);
}

static void xs_store(zx_value state, uint64_t a, uint64_t b) {
  u_number(state, "ah", (uint32_t)(a >> 32));
  u_number(state, "al", (uint32_t)a);
  u_number(state, "bh", (uint32_t)(b >> 32));
  u_number(state, "bl", (uint32_t)b);
}

static void xs_seed(zx_value state, uint64_t seed) {
  uint64_t a = xs_mix(seed ? seed : UINT64_C(1) << 63);
  xs_store(state, a, xs_mix(a));
}

static void xs_initialize(zx_value state) {
  if (u_is_undefined(u_get(state, "ah"))) {
    zx_value id = zxv_random_id();
    uint64_t seed = 0;
    for (int i = 0; i < 16; ++i) {
      int ch = zxv_char_code(id, i);
      seed = (seed << 4) | (unsigned)(ch <= '9' ? ch - '0' : (ch | 32) - 'a' + 10);
    }
    xs_seed(state, seed);
  }
}

static uint64_t xs_word(zx_value state, int second) {
  return ((uint64_t)u_num(state, second ? "bh" : "ah") << 32) |
         (uint32_t)u_num(state, second ? "bl" : "al");
}

static uint64_t xs_next(zx_value state) {
  xs_initialize(state);
  uint64_t a = xs_word(state, 0), b = xs_word(state, 1);
  a ^= a << 23;
  a ^= b ^ (a >> 17) ^ (b >> 26);
  xs_store(state, b, a);
  return a + b;
}

static void xs_error(const char *name, const char *message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", zxv_string(message)));
}

static int64_t xs_integer(zx_value args, int index) {
  zx_value value = u_at(args, index);
  if (zxv_is_number(value)) {
    double x = zxv_as_number(value);
    if (!(fabs(x) <= 9007199254740991.0) || trunc(x) != x) {
      xs_error("IllegalArgumentException", "Expected an exact Java integer");
    }
  }
  return (int64_t)gdx_long_bits(value);
}

static zx_value xs_bounded(zx_value state, int64_t bound) {
  if (bound <= 0) {
    xs_error("IllegalArgumentException", "n must be positive");
  }
  for (;;) {
    uint64_t bits = xs_next(state) >> 1;
    uint64_t result = bits % (uint64_t)bound;
    if (bits - result + (uint64_t)(bound - 1) <= INT64_MAX) {
      return gdx_long_value(result);
    }
  }
}

/* The long from A through B that the 64 bits of WORD choose. */
static zx_value xs_long(uint64_t word, int64_t a, int64_t b) {
  if (a > b) {
    int64_t swap = a;
    a = b;
    b = swap;
  }
  /* Upstream truncates the two cross products independently. */
  uint64_t width = (uint64_t)b - (uint64_t)a + 1;
  uint64_t x = word >> 32, y = width >> 32;
  uint64_t offset =
      x * y + ((x * (uint32_t)width) >> 32) + ((y * (uint32_t)word) >> 32);
  return gdx_long_value((uint64_t)a + offset);
}

/* MathUtils.java, libGDX 1.14.2. Numeric calls carry no primitive tags.
 * Fractional bounds select float, wide integers select long. */
static zx_value xs_range(zx_value state, zx_value args) {
  int n = zxv_length(args);
  double low = n == 2 ? gdx_long_double(u_at(args, 0)) : 0;
  double high = n ? gdx_long_double(u_at(args, n - 1)) : 1;
  if (!n || trunc(low) != low || trunc(high) != high) {
    float draw = (float)(xs_next(state) >> 40) / 16777216.0f;
    return zxv_number((float)low + draw * ((float)high - (float)low));
  }
  if (zxv_is_number(u_at(args, n - 1)) && low >= INT32_MIN && low <= INT32_MAX &&
      high >= INT32_MIN && high <= INT32_MAX) {
    int32_t bound = gdx_i32(high - low + 1);
    return zxv_number(gdx_i32(low + zxv_as_number(xs_bounded(state, bound))));
  }
  return xs_long(xs_next(state), n == 2 ? xs_integer(args, 0) : 0,
                 xs_integer(args, n - 1));
}

enum {
  XS_SEED,
  XS_STATE,
  XS_FLOAT,
  XS_DOUBLE,
  XS_BOOLEAN,
  XS_INT,
  XS_BOUND,
  XS_BYTES,
  XS_GET,
  XS_GAUSSIAN,
  XS_RANGE
};

static double xs_double(zx_value state) {
  return (double)(xs_next(state) >> 11) / 9007199254740992.0;
}

/* java.util.Random.nextGaussian(), which makes two numbers at a time. */
static zx_value xs_gaussian(zx_value state) {
  zx_value kept = u_get(state, "kept");
  if (zxv_is_number(kept)) {
    u_set(state, "kept", zxv_null());
    return kept;
  }
  double a, b, sum;
  do {
    a = 2 * xs_double(state) - 1;
    b = 2 * xs_double(state) - 1;
    sum = a * a + b * b;
  } while (sum >= 1 || sum == 0);
  double scale = sqrt(-2 * log(sum) / sum);
  u_number(state, "kept", b * scale);
  return zxv_number(a * scale);
}

/* java.util.random.RandomGenerator.nextInt(origin, bound) */
static zx_value xs_between(zx_value state, int32_t origin, int32_t bound) {
  if (origin >= bound) {
    xs_error("IllegalArgumentException", "bound must be greater than origin");
  }
  int32_t draw = (int32_t)xs_next(state), size = gdx_i32((double)bound - origin);
  if (size > 0 && (size & (size - 1)) == 0) {
    return zxv_number((draw & (size - 1)) + origin);
  }
  if (size > 0) {
    for (;;) {
      uint32_t half = (uint32_t)draw >> 1, rest = half % (uint32_t)size;
      if (half - rest + (uint32_t)(size - 1) <= INT32_MAX) {
        return zxv_number((int32_t)rest + origin);
      }
      draw = (int32_t)xs_next(state);
    }
  }
  while (draw < origin || draw >= bound) {
    draw = (int32_t)xs_next(state);
  }
  return zxv_number(draw);
}

static zx_value xs_method(zx_value binding, zx_value args) {
  zx_value state = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case XS_SEED:
    xs_seed(state, (uint64_t)xs_integer(args, 0));
    break;
  case XS_STATE:
    xs_store(state, (uint64_t)xs_integer(args, 0), (uint64_t)xs_integer(args, 1));
    break;
  case XS_GET:
    xs_initialize(state);
    return gdx_long_value(xs_word(state, u_int(args, 0)));
  case XS_RANGE:
    return xs_range(state, args);
  case XS_FLOAT:
    return zxv_number((double)(xs_next(state) >> 40) / 16777216.0);
  case XS_DOUBLE:
    return zxv_number(xs_double(state));
  case XS_GAUSSIAN:
    return xs_gaussian(state);
  case XS_BOOLEAN:
    return zxv_boolean(xs_next(state) & 1);
  case XS_INT:
    if (!u_is_undefined(u_at(args, 1))) {
      return xs_between(state, u_int(args, 0), u_int(args, 1));
    }
    return zxv_length(args) ? xs_bounded(state, u_int(args, 0))
                            : zxv_number((int32_t)xs_next(state));
  case XS_BOUND:
    if (!zxv_length(args)) {
      return gdx_long_value(xs_next(state));
    }
    return xs_bounded(state, xs_integer(args, 0));
  case XS_BYTES: {
    zx_value bytes = u_at(args, 0);
    if (u_is_null(bytes)) {
      xs_error("NullPointerException", "bytes");
    }
    int i = zxv_length(bytes);
    while (i > 0) {
      uint64_t bits = xs_next(state);
      for (int n = 0; n < 8 && i; ++n) {
        zxv_set(bytes, zxv_number(--i), zxv_number((int8_t)bits));
        bits >>= 8;
      }
    }
  }
  }
  return zxv_undefined();
}

static zx_value xs_new(zx_value context, zx_value args) {
  zx_value state = zxv_object();
  /* MathUtils.random is a generator and a method, so each generator can be called. */
  zx_value self = u_bind(xs_method, state, XS_RANGE, 0);
  const char *methods[] = {"setSeed",     "setState",    "nextFloat", "nextDouble",
                           "nextBoolean", "nextInt",     "nextLong",  "nextBytes",
                           "getState",    "nextGaussian"};
  /* The names that a Java program uses if it knows a java.util.Random. */
  static const char *const counted[] = {"nextInt$$arity0", "nextInt$$arity1",
                                        "nextInt$$arity2"};
  for (int i = 0; i < 3; i++) {
    u_set(self, counted[i], u_bind(xs_method, state, XS_INT, 0));
  }
  for (int i = 0; i <= XS_GAUSSIAN; ++i) {
    u_set(self, methods[i], u_bind(xs_method, state, i, 0));
  }
  /* Typed callers may supply undefined for omitted optional arguments. */
  if (!u_is_undefined(u_at(args, 1))) {
    xs_store(state, (uint64_t)xs_integer(args, 0), (uint64_t)xs_integer(args, 1));
  } else if (!u_is_undefined(u_at(args, 0))) {
    xs_seed(state, (uint64_t)xs_integer(args, 0));
  }
  return gdx_identify(self, "com.badlogic.gdx.math.RandomXS128");
}

/* MathUtils.randomInt(), randomLong() and randomFloat(): random() for one kind of
 * numbers, with any generator. */
enum { RANDOM_INT, RANDOM_LONG, RANDOM_FLOAT };

static zx_value gdx_random_kind(zx_value binding, zx_value args) {
  zx_value stream = u_get(u_at(binding, 0), "random");
  int kind = u_int(binding, 1), n = zxv_length(args);
  if (kind == RANDOM_INT) {
    int low = n == 2 ? u_int(args, 0) : 0, high = u_int(args, n - 1);
    zx_value draw = gdx_next_int(stream, zxv_number(gdx_i32((double)high - low + 1)));
    return zxv_number(gdx_i32((double)low + zxv_as_number(draw)));
  }
  if (kind == RANDOM_LONG) {
    return xs_long(gdx_next_long(stream), n == 2 ? xs_integer(args, 0) : 0,
                   xs_integer(args, n - 1));
  }
  float draw = u_value_number(zxv_method0(stream, "nextFloat"));
  float low = n == 2 ? u_at_number(args, 0) : 0,
        high = n ? u_at_number(args, n - 1) : 1;
  return zxv_number(low + draw * (high - low));
}

static zx_value gdx_random_method(zx_value binding, zx_value args) {
  zx_value stream = u_get(u_at(binding, 0), "random");
  int op = u_int(binding, 1), count = zxv_length(args);
  if (op == 0 && !count) {
    return zxv_method0(stream, "nextBoolean");
  }
  if (op == 1) {
    return zxv_number(u_value_number(gdx_next_int(stream, zxv_undefined())) < 0 ? -1
                                                                                : 1);
  }
  float x = u_at_number(args, 0), y = u_at_number(args, 1);
  float u = u_value_number(zxv_method0(stream, "nextFloat"));
  if (op == 0) {
    return zxv_boolean(u < x);
  }
  if (count < 2) {
    float v = u_value_number(zxv_method0(stream, "nextFloat"));
    return zxv_number((u - v) * (count ? x : 1));
  }
  float mode = count == 3 ? u_at_number(args, 2) : (x + y) * .5f;
  float d = y - x;
  return zxv_number(u <= (mode - x) / d ? x + (float)sqrt(u * d * (mode - x))
                                        : y - (float)sqrt((1 - u) * d * (y - mode)));
}
#endif
