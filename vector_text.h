#ifndef GDX_VECTOR_TEXT_H
#define GDX_VECTOR_TEXT_H
#include "float_text.h"
#include <stdlib.h>

static const char *const vector_text_fields[] = {"x", "y", "z", "w"};

static zx_value vector_text(zx_value v, int dim) {
  return gdx_float_fields(v, vector_text_fields, dim, "(", ")");
}

/* Java accepts ASCII control-space padding and a numeric type suffix.
 * Hexadecimal literals require a binary exponent. Special values are
 * case-sensitive, unlike those accepted by C strtof. */
static int vector_component(zx_value text, int start, int end, float *out) {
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
  *out = strtof(buf, &tail);
  int hex =
      c == '0' && (buf[first - start + 1] == 'x' || buf[first - start + 1] == 'X');
  int valid = (!hex || exponent) && tail == buf + (end - start);
  free(buf);
  return valid;
}

static zx_value vector_string_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), text = u_at(args, 0);
  int dim = u_int(binding, 2);
  int bounds = dim == 4 && !u_is_undefined(u_get(self, "__gdxRectangle"));
  if (!u_int(binding, 1)) {
    return bounds ? gdx_float_fields(self, gdx_bounds_fields, 4, "[", "]")
                  : vector_text(self, dim);
  }
  if (u_is_null(text)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  int n = zxv_length(text), start = 1;
  float components[4];
  int ok = n >= 2 && zxv_char_code(text, 0) == (bounds ? '[' : '(') &&
           zxv_char_code(text, n - 1) == (bounds ? ']' : ')');
  for (int i = 0; ok && i < dim; ++i) {
    int end = i + 1 == dim ? n - 1 : (int)zxv_find(text, zxv_string(","), start);
    ok = end > start && vector_component(text, start, end, &components[i]);
    start = end + 1;
  }
  if (!ok) {
    zx_value message = zxv_concat(zxv_string(bounds     ? "Malformed Rectangle: "
                                             : dim == 2 ? "Malformed Vector2: "
                                             : dim == 3 ? "Malformed Vector3: "
                                                        : "Malformed Vector4: "),
                                  text);
    zxv_throw(
        zxv_record("name", zxv_string("GdxRuntimeException"), "message", message));
  }
  /* Do not mutate the receiver until every component is valid. */
  const char *const *fields = bounds ? gdx_bounds_fields : vector_text_fields;
  for (int i = 0; i < dim; ++i) {
    u_number(self, fields[i], components[i]);
  }
  return self;
}
#endif
