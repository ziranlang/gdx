#ifndef GDX_LONG_VALUE_H
#define GDX_LONG_VALUE_H
#include "value.h"

/* Match the Java frontend's exact numeric range for long values. Reject a
 * lossy conversion before storing or looking up a different element. */
static int64_t gdx_long(double value) {
  if (!(fabs(value) <= 9007199254740991.0) || trunc(value) != value) {
    zxv_throw(zxv_record("name", zxv_string("ArithmeticException"), "message",
                         zxv_string("long outside exact numeric range")));
  }
  return (int64_t)value;
}

/* A long is a number while a number is exact. Beyond, it is an integer of any size,
 * which Java programs have as a long and TypeScript as a bigint. */
static zx_value gdx_long_value(uint64_t bits) {
  int negative = (int)(bits >> 63);
  uint64_t magnitude = negative ? 0 - bits : bits;
  if (magnitude <= UINT64_C(9007199254740991)) {
    return zxv_number(negative ? -(double)magnitude : (double)magnitude);
  }
  char text[24];
  int at = sizeof text - 1;
  text[at] = 0;
  for (; magnitude; magnitude /= 10) {
    text[--at] = (char)('0' + magnitude % 10);
  }
  if (negative) {
    text[--at] = '-';
  }
  return zxv_call1(zxv_builtin(114), zxv_string(text + at)); /* BigInt() */
}

static int gdx_is_long(zx_value value) {
  return zxv_is_number(value) || u_is(zxv_typeof(value), "bigint");
}

/* The 64 bits of a long in either form. */
static uint64_t gdx_long_bits(zx_value value) {
  if (zxv_is_number(value) || !gdx_is_long(value)) {
    return (uint64_t)gdx_long(u_value_number(value));
  }
  zx_value text = zxv_to_string(value);
  int n = zxv_length(text), negative = zxv_char_code(text, 0) == '-';
  uint64_t bits = 0;
  for (int i = negative; i < n; i++) {
    bits = bits * 10 + (uint64_t)(zxv_char_code(text, i) - '0');
  }
  return negative ? 0 - bits : bits;
}

static zx_value gdx_long_same(zx_value value) {
  return zxv_is_number(value) ? zxv_number((double)gdx_long(zxv_as_number(value)))
                              : gdx_long_value(gdx_long_bits(value));
}

static double gdx_long_double(zx_value value) {
  return !zxv_is_number(value) && gdx_is_long(value)
             ? (double)(int64_t)gdx_long_bits(value)
             : u_value_number(value);
}

static uint32_t gdx_long_hash(zx_value value) {
  uint64_t word = gdx_long_bits(value);
  return (uint32_t)(word ^ (word >> 32));
}
#endif
