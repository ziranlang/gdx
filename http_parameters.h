#ifndef GDX_HTTP_PARAMETERS_H
#define GDX_HTTP_PARAMETERS_H
#include "charset_text.h"

/* HttpParametersUtils from libGDX 1.14.2 (Apache-2.0). Java's form encoding keeps
 * letters, digits and ".-*_", and writes the other characters in the charset. */
static zx_value http_text(zx_value text) {
  return u_is_null(text) ? zxv_string("null") : text;
}

static zx_value http_charset(zx_value encoding, zx_value args) {
  return zxv_number(file_charset(encoding));
}

static zx_value http_form_encode(zx_value text, zx_value encoding) {
  if (u_is_null(text) || u_is_undefined(text)) {
    record_null();
  }
  zx_value found = zxv_protect(zxv_bind(http_charset, encoding));
  if (!zxv_truth(u_at(found, 0))) {
    file_fail("IllegalArgumentException", encoding, u_at(found, 1));
  }
  FileCharset charset = (FileCharset)u_int(found, 1);
  zx_value out = zxv_string(""), other = zxv_string("");
  const char *hex = "0123456789ABCDEF";
  for (int i = 0, count = zxv_length(text); i <= count; i++) {
    int unit = i < count ? (int)zxv_char_code(text, i) : ' ';
    int plain = (unit >= '0' && unit <= '9') || (unit >= 'A' && unit <= 'Z') ||
                (unit >= 'a' && unit <= 'z') || unit == '.' || unit == '-' ||
                unit == '*' || unit == '_';
    if (!plain && unit != ' ') {
      other = zxv_concat(other, zxv_char(unit));
      continue;
    }
    zx_value bytes = file_encode(other, charset, 1);
    other = zxv_string("");
    for (int k = 0, n = zxv_length(bytes); k < n; k++) {
      int byte = (int)zxv_char_code(bytes, k) & 255;
      char code[4] = {'%', hex[byte >> 4], hex[byte & 15], 0};
      out = zxv_concat(out, zxv_string(code));
    }
    if (i < count) {
      out = zxv_concat(out, unit == ' ' ? zxv_string("+") : zxv_char(unit));
    }
  }
  return out;
}

static zx_value http_add_parameter(zx_value state, zx_value args) {
  zx_value self = u_at(state, 0), encoding = u_get(self, "defaultEncoding"),
           pair = zxv_concat(http_form_encode(u_at(args, 1), encoding),
                             http_text(u_get(self, "nameValueSeparator")));
  pair = zxv_concat(pair, http_form_encode(u_at(args, 0), encoding));
  zxv_set(state, zxv_number(1),
          zxv_concat(zxv_concat(u_at(state, 1), pair),
                     http_text(u_get(self, "parameterSeparator"))));
  return zxv_undefined();
}

/* Like upstream, this takes one character off the end, however long the separator. */
static zx_value http_parameters(zx_value self, zx_value values) {
  zx_value state = zxv_list(self, zxv_string(""));
  if (u_is_null(values)) {
    record_null();
  }
  zxv_method1(values, "forEach", zxv_bind(http_add_parameter, state));
  zx_value out = u_at(state, 1);
  int count = zxv_length(out);
  return count ? zxv_method2(out, "slice", zxv_number(0), zxv_number(count - 1)) : out;
}

static zx_value http_convert_parameters(zx_value self, zx_value args) {
  return http_parameters(self, u_at(args, 0));
}

static zx_value http_parameters_class(void) {
  zx_value type = gdx_register(zxv_record("defaultEncoding", zxv_string("UTF-8"),
                                          "nameValueSeparator", zxv_string("="),
                                          "parameterSeparator", zxv_string("&")),
                               "com.badlogic.gdx.net.HttpParametersUtils", 0, NULL);
  u_set(type, "convertHttpParameters", zxv_bind(http_convert_parameters, type));
  return type;
}
#endif
