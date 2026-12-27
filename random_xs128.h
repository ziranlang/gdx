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

static uint64_t xs_next(zx_value state) {
  if (u_is_undefined(u_get(state, "ah"))) {
    zx_value id = zxv_random_id();
    uint64_t seed = 0;
    for (int i = 0; i < 16; ++i) {
      int ch = zxv_char_code(id, i);
      seed = (seed << 4) | (unsigned)(ch <= '9' ? ch - '0' : (ch | 32) - 'a' + 10);
    }
    xs_seed(state, seed);
  }
  uint64_t a = ((uint64_t)u_num(state, "ah") << 32) | (uint32_t)u_num(state, "al");
  uint64_t b = ((uint64_t)u_num(state, "bh") << 32) | (uint32_t)u_num(state, "bl");
  a ^= a << 23;
  a ^= b ^ (a >> 17) ^ (b >> 26);
  xs_store(state, b, a);
  return a + b;
}

/* Java typed catches use the exception class in message. Keep upstream
 * diagnostic text separately from the dispatch key. */
static void xs_error(const char *name, const char *detail) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", zxv_string(name), "detail",
                       zxv_string(detail)));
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

enum { XS_SEED, XS_STATE, XS_FLOAT, XS_DOUBLE, XS_BOOLEAN, XS_INT, XS_BOUND, XS_BYTES };

static zx_value xs_method(zx_value binding, zx_value args) {
  zx_value state = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case XS_SEED:
    xs_seed(state, (uint64_t)xs_integer(args, 0));
    break;
  case XS_STATE:
    xs_store(state, (uint64_t)xs_integer(args, 0), (uint64_t)xs_integer(args, 1));
    break;
  case XS_FLOAT:
    if (zxv_length(args)) {
      xs_error("UnsupportedOperationException",
               "Range overload requires a primitive type");
    }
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
      xs_error("UnsupportedOperationException",
               "A full 64-bit result requires a Java long");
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
  zx_value self =
      u_is_undefined(context) ? zxv_object() : u_bind(xs_method, state, XS_FLOAT, 0);
  const char *methods[] = {"setSeed",     "setState", "nextFloat", "nextDouble",
                           "nextBoolean", "nextInt",  "nextLong",  "nextBytes"};
  for (int i = 0; i <= XS_BYTES; ++i) {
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
