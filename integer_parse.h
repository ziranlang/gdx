#ifndef GDX_INTEGER_PARSE_H
#define GDX_INTEGER_PARSE_H
#include "long_value.h"
#include <math.h>

/* Integer.parseInt and its relatives, limited to numbers that a double holds. */
enum { J_STRING, J_FLOAT, J_DOUBLE, J_LONG, J_INT, J_BOOLEAN, J_BYTE, J_SHORT, J_CHAR };

static void json_error(const char *name) {
  zxv_throw(zxv_record("name", zxv_string(name)));
}

static void json_missing(const char *what, zx_value name) {
  zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                       zxv_concat(zxv_string(what), zxv_to_string(name))));
}

static int json_same_case(zx_value a, zx_value b) {
  if (u_is_null(a) || u_is_null(b)) {
    return 0;
  }
  return zxv_equal(zxv_method0(a, "toLowerCase"), zxv_method0(b, "toLowerCase"));
}

static void json_not_number(zx_value text) {
  zxv_throw(zxv_record("name", zxv_string("NumberFormatException"), "message",
                       zxv_concat(zxv_concat(zxv_string("For input string: \""), text),
                                  zxv_string("\""))));
}

/* Long.parseLong: 0 if TEXT is no long, else 1 and its 64 bits. */
static int gdx_parse_long(zx_value text, uint64_t *out) {
  int n = zxv_length(text), first = n ? (int)zxv_char_code(text, 0) : 0;
  int i = first == '+' || first == '-', negative = first == '-';
  uint64_t v = 0, limit = (UINT64_C(1) << 63) - !negative;
  if (i == n) {
    return 0;
  }
  for (; i < n; i++) {
    int digit = (int)zxv_char_code(text, i) - '0';
    if (digit < 0 || digit > 9 || v > (limit - (uint64_t)digit) / 10) {
      return 0;
    }
    v = v * 10 + (uint64_t)digit;
  }
  *out = negative ? 0 - v : v;
  return 1;
}

static zx_value json_long_value(zx_value text) {
  uint64_t bits = 0;
  if (!gdx_parse_long(text, &bits)) {
    json_not_number(text);
  }
  return gdx_long_value(bits);
}

static double json_integer(zx_value text, int type) {
  int n = zxv_length(text), first = n ? zxv_char_code(text, 0) : 0;
  int i = first == '+' || first == '-', negative = first == '-';
  double limit = type == J_BYTE    ? 128
                 : type == J_SHORT ? 32768
                 : type == J_INT   ? 2147483648.0
                                   : 9007199254740992.0;
  if (!negative || type == J_LONG) {
    limit--;
  }
  if (i == n) {
    json_not_number(text);
  }
  double v = 0;
  for (; i < n; i++) {
    int digit = zxv_char_code(text, i) - '0';
    if (digit < 0 || digit > 9) {
      json_not_number(text);
    }
    v = v * 10 + digit;
    if (v > limit) {
      if (type == J_LONG) {
        json_error("ArithmeticException");
      }
      json_not_number(text);
    }
  }
  return negative ? -v : v;
}
#endif
