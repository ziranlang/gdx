#ifndef GDX_NUMBER_PARSE_H
#define GDX_NUMBER_PARSE_H
#include <stdlib.h>

/* Java accepts ASCII control-space padding and a numeric type suffix.
 * Hexadecimal literals require a binary exponent. Special values are
 * case-sensitive, unlike those accepted by C strtof. */
static int gdx_parse_real(zx_value text, int start, int end, int single, double *out) {
  while (start < end && zxv_char_code(text, start) <= 32) {
    ++start;
  }
  while (start < end && zxv_char_code(text, end - 1) <= 32) {
    --end;
  }
  if (start == end) {
    return 0;
  }
  int sign = zxv_char_code(text, start);
  int first = start + (sign == '+' || sign == '-');
  if (first == end) {
    return 0;
  }
  int c = zxv_char_code(text, first);
  if (c == 'N' || c == 'I') {
    zx_value name = zxv_units(text, first, end - first);
    if (zxv_equal(name, zxv_string("NaN"))) {
      *out = NAN;
    } else if (zxv_equal(name, zxv_string("Infinity"))) {
      *out = sign == '-' ? -INFINITY : INFINITY;
    } else {
      return 0;
    }
    return 1;
  }
  if (c != '.' && (c < '0' || c > '9')) {
    return 0;
  }
  int last = zxv_char_code(text, end - 1);
  if (last == 'f' || last == 'F' || last == 'd' || last == 'D') {
    --end;
  }
  char *buf = malloc((size_t)(end - start) + 1);
  if (!buf) {
    zxv_throw(zxv_record("name", zxv_string("OutOfMemoryError")));
  }
  int exponent = 0;
  for (int i = start; i < end; ++i) {
    int ch = zxv_char_code(text, i);
    if (ch <= 32 || ch >= 127) {
      free(buf);
      return 0;
    }
    if (ch == 'p' || ch == 'P') {
      exponent = 1;
    }
    buf[i - start] = (char)ch;
  }
  buf[end - start] = 0;
  char *tail;
  *out = single ? (double)strtof(buf, &tail) : strtod(buf, &tail);
  int hex =
      c == '0' && (buf[first - start + 1] == 'x' || buf[first - start + 1] == 'X');
  int valid = (!hex || exponent) && tail == buf + (end - start);
  free(buf);
  return valid;
}
#endif
