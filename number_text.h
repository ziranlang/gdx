#ifndef GDX_NUMBER_TEXT_H
#define GDX_NUMBER_TEXT_H
#include "long_value.h"
#include "float_text.h"

/* A number carries no kind here, and Java writes a whole float as 1.0. Each method that
 * shows the difference has an entry for every kind, such as append and appendFloat. */
enum { NUMBER_ANY, NUMBER_WHOLE, NUMBER_FLOAT, NUMBER_DOUBLE };

/* Java Double.toString(): the shortest digits that read back to the same value. */
static zx_value gdx_double_text(double value) {
  if (isnan(value)) {
    return zxv_string("NaN");
  }
  if (isinf(value)) {
    return zxv_string(value < 0 ? "-Infinity" : "Infinity");
  }
  if (value == 0) {
    return zxv_string(signbit(value) ? "-0.0" : "0.0");
  }
  zx_value text = zxv_to_string(zxv_number(fabs(value)));
  if (fabs(value) < 1e-321 && zxv_length(text) == 6) {
    /* Java writes two digits where the second one still brings the text nearer. */
    text = zxv_method1(zxv_number(fabs(value)), "toExponential", zxv_number(1));
  }
  char digits[32];
  int count = 0, point = -1, exponent = 0, length = zxv_length(text);
  for (int i = 0; i < length; i++) {
    int c = zxv_char_code(text, i);
    if (c == 'e') {
      int sign = zxv_char_code(text, i + 1) == '-' ? -1 : 1;
      for (i += 2; i < length; i++) {
        exponent = exponent * 10 + zxv_char_code(text, i) - '0';
      }
      exponent *= sign;
    } else if (c == '.') {
      point = count;
    } else if (count < 24) {
      digits[count++] = (char)c;
    }
  }
  exponent += (point < 0 ? count : point) - 1;
  int zeros = 0;
  while (zeros < count - 1 && digits[zeros] == '0') {
    zeros++;
  }
  exponent -= zeros;
  while (count > zeros + 1 && digits[count - 1] == '0') {
    count--;
  }
  int scientific = exponent < -3 || exponent >= 7;
  int whole = scientific ? 1 : exponent + 1;
  char out[64];
  int n = 0, at = zeros;
  if (value < 0) {
    out[n++] = '-';
  }
  for (int i = 0; i < (whole > 0 ? whole : 1); i++) {
    out[n++] = whole > 0 && at < count ? digits[at++] : '0';
  }
  out[n++] = '.';
  for (int i = whole; i < 0; i++) {
    out[n++] = '0';
  }
  if (at == count) {
    out[n++] = '0';
  }
  while (at < count) {
    out[n++] = digits[at++];
  }
  out[n] = 0;
  text = zxv_string(out);
  return scientific ? zxv_concat(zxv_concat(text, zxv_string("E")),
                                 zxv_to_string(zxv_number(exponent)))
                    : text;
}

static zx_value gdx_number_text(zx_value value, int kind) {
  return kind == NUMBER_FLOAT    ? gdx_float_text((float)gdx_long_double(value))
         : kind == NUMBER_DOUBLE ? gdx_double_text(gdx_long_double(value))
                                 : zxv_to_string(value);
}
#endif
