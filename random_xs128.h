#ifndef GDX_RANDOM_XS128_H
#define GDX_RANDOM_XS128_H
#include "value.h"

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
  double x = u_at_number(args, index);
  if (!(fabs(x) <= 9007199254740991.0) || trunc(x) != x) {
    xs_error("IllegalArgumentException", "Expected an exact Java integer");
  }
  return (int64_t)x;
}

static zx_value xs_bounded(zx_value state, int64_t bound) {
  if (bound <= 0) {
    xs_error("IllegalArgumentException", "n must be positive");
  }
  for (;;) {
    uint64_t bits = xs_next(state) >> 1;
    uint64_t result = bits % (uint64_t)bound;
    if (bits - result + (uint64_t)(bound - 1) <= INT64_MAX) {
      return zxv_number((double)result);
    }
  }
}

static zx_value xs_result(uint64_t bits) {
  int negative = bits >> 63;
  uint64_t magnitude = negative ? 0 - bits : bits;
  if (magnitude > UINT64_C(9007199254740991)) {
    xs_error("ArithmeticException", "long outside exact numeric range");
  }
  return zxv_number(negative ? -(double)magnitude : (double)magnitude);
}

/* MathUtils.java, libGDX 1.14.2. Numeric calls carry no primitive tags.
 * Fractional bounds select float, wide integers select long. */
static zx_value xs_range(zx_value state, zx_value args) {
  int n = zxv_length(args);
  double low = n == 2 ? u_at_number(args, 0) : 0;
  double high = n ? u_at_number(args, n - 1) : 1;
  if (!n || trunc(low) != low || trunc(high) != high) {
    float draw = (float)(xs_next(state) >> 40) / 16777216.0f;
    return zxv_number((float)low + draw * ((float)high - (float)low));
  }
  if (low >= INT32_MIN && low <= INT32_MAX && high >= INT32_MIN && high <= INT32_MAX) {
    int32_t bound = gdx_i32(high - low + 1);
    return zxv_number(gdx_i32(low + zxv_as_number(xs_bounded(state, bound))));
  }
  int64_t a = n == 2 ? xs_integer(args, 0) : 0, b = xs_integer(args, n - 1);
  if (a > b) {
    int64_t swap = a;
    a = b;
    b = swap;
  }
  /* Upstream truncates the two cross products independently. */
  uint64_t word = xs_next(state), width = b - a + 1;
  uint64_t x = word >> 32, y = width >> 32;
  uint64_t offset =
      x * y + ((x * (uint32_t)width) >> 32) + ((y * (uint32_t)word) >> 32);
  return zxv_number((double)(a + (int64_t)offset));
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
  XS_RANGE
};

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
    return xs_result(xs_word(state, u_int(args, 0)));
  case XS_RANGE:
    return xs_range(state, args);
  case XS_FLOAT:
    return zxv_number((double)(xs_next(state) >> 40) / 16777216.0);
  case XS_DOUBLE:
    return zxv_number((double)(xs_next(state) >> 11) / 9007199254740992.0);
  case XS_BOOLEAN:
    return zxv_boolean(xs_next(state) & 1);
  case XS_INT:
    return zxv_length(args) ? xs_bounded(state, u_int(args, 0))
                            : zxv_number((int32_t)xs_next(state));
  case XS_BOUND:
    if (!zxv_length(args)) {
      return xs_result(xs_next(state));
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
  const char *methods[] = {"setSeed",    "setState",    "nextFloat",
                           "nextDouble", "nextBoolean", "nextInt",
                           "nextLong",   "nextBytes",   "getState"};
  for (int i = 0; i <= XS_GET; ++i) {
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

static zx_value gdx_random_method(zx_value binding, zx_value args) {
  zx_value stream = u_get(u_at(binding, 0), "random");
  int op = u_int(binding, 1), count = zxv_length(args);
  if (op == 0 && !count) {
    return zxv_method0(stream, "nextBoolean");
  }
  if (op == 1) {
    return zxv_number(u_value_number(zxv_method0(stream, "nextInt")) < 0 ? -1 : 1);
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
