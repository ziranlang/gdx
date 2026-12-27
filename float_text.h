#ifndef GDX_FLOAT_TEXT_H
#define GDX_FLOAT_TEXT_H

/* Java Float.toString uses the closest shortest decimal that reads back to
 * the same binary32 value, with at least two significant digits considered.
 * A float needs at most nine. Check both neighbours since the rounding
 * interval at a power of two can extend farther in one direction. */
static zx_value gdx_float_text(float value) {
  if (isnan(value)) {
    return zxv_string("NaN");
  }
  int negative = (gdx_float_bits(value) >> 31) != 0;
  if (isinf(value)) {
    return zxv_string(negative ? "-Infinity" : "Infinity");
  }
  if (value == 0) {
    return zxv_string(negative ? "-0.0" : "0.0");
  }
  if (negative) {
    value = -value;
  }
  int exponent = 0;
  double scaled = value;
  while (scaled >= 10) {
    scaled /= 10;
    ++exponent;
  }
  while (scaled < 1) {
    scaled *= 10;
    --exponent;
  }
  int digits = 0, count = 2;
  for (; count <= 9; ++count) {
    int power = exponent - count + 1;
    double factor = pow(10, power < 0 ? -power : power);
    double exact = power < 0 ? value * factor : value / factor;
    int low = (int)exact;
    double tail = exact - low;
    int prefer_high = tail > .5 || (tail == .5 && (low & 1));
    int near = low + prefer_high;
    int far = low + 1 - prefer_high;
    digits = near;
    if ((float)(power < 0 ? near / factor : near * factor) == value) {
      break;
    }
    if ((float)(power < 0 ? far / factor : far * factor) == value) {
      digits = far;
      break;
    }
  }
  if (digits >= (int)pow(10, count)) {
    ++exponent;
    digits /= 10;
  }
  while (count > 1 && digits % 10 == 0) {
    --count;
    digits /= 10;
  }
  int scientific = exponent < -3 || exponent >= 7;
  int point = scientific ? 1 : exponent + 1;
  zx_value out = zxv_string(negative ? "-" : "");
  int divisor = (int)pow(10, count - 1);
  for (int i = point <= 0 ? point - 1 : 0; i < count || i <= point; ++i) {
    if (i == point) {
      out = zxv_concat(out, zxv_string("."));
    }
    int digit = 0;
    if (i >= 0 && i < count) {
      digit = digits / divisor;
      digits %= divisor;
      divisor /= 10;
    }
    out = zxv_concat(out, zxv_char('0' + digit));
  }
  if (scientific) {
    out = zxv_concat(out, zxv_string("E"));
    out = zxv_concat(out, zxv_to_string(zxv_number(exponent)));
  }
  return out;
}

static zx_value gdx_float_fields(zx_value v, const char *const fields[], int dim,
                                 const char *open, const char *close) {
  zx_value text = zxv_string(open);
  for (int i = 0; i < dim; ++i) {
    if (i) {
      text = zxv_concat(text, zxv_string(","));
    }
    text = zxv_concat(text, gdx_float_text(u_num(v, fields[i])));
  }
  return zxv_concat(text, zxv_string(close));
}

static const char *const gdx_bounds_fields[] = {"x", "y", "width", "height"};
#endif
