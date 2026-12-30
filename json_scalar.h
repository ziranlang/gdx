#ifndef GDX_JSON_SCALAR_H
#define GDX_JSON_SCALAR_H
#include "number_parse.h"
#include "long_value.h"

/* Keep the enum values shared with contracts.c. The ordinal order is the
 * public JsonValue.ValueType order from the 1.14.2 core library. */
#define JSON_VALUE_NAME "com.badlogic.gdx.utils.JsonValue"
#define JSON_ITERATOR_NAME "com.badlogic.gdx.utils.JsonValue.JsonIterator"

enum { JV_OBJECT, JV_ARRAY, JV_STRING, JV_DOUBLE, JV_LONG, JV_BOOLEAN, JV_NULL };

enum { J_STRING, J_FLOAT, J_DOUBLE, J_LONG, J_INT, J_BOOLEAN, J_BYTE, J_SHORT, J_CHAR };

static const char *json_kinds[] = {"object",      "array",     "stringValue",
                                   "doubleValue", "longValue", "booleanValue",
                                   "nullValue"};

static void json_error(const char *name) {
  zxv_throw(zxv_record("name", zxv_string(name)));
}

static int json_kind(zx_value self) {
  return zxv_as_number(zxv_method0(u_get(self, "valueType"), "ordinal"));
}

static void json_set_kind(zx_value self, int kind) {
  u_set(self, "valueType",
        u_get(zxv_import("./contracts.c", "ValueType"), json_kinds[kind]));
}

static void json_scalar(zx_value self, zx_value value, zx_value text) {
  if (u_is_null(value) || zxv_value_type(value) == ZXV_STRING) {
    u_set(self, "stringValue", value);
    json_set_kind(self, u_is_null(value) ? JV_NULL : JV_STRING);
  } else if (zxv_value_type(value) == ZXV_BOOLEAN) {
    u_number(self, "longValue", zxv_truth(value) ? 1 : 0);
    json_set_kind(self, JV_BOOLEAN);
  } else if (zxv_is_number(value)) {
    double x = zxv_as_number(value);
    u_number(self, "doubleValue", x);
    u_number(self, "longValue", x == x ? trunc(x) : 0);
    u_set(self, "stringValue", text);
    json_set_kind(self,
                  x == trunc(x) && fabs(x) <= 9007199254740991.0 ? JV_LONG : JV_DOUBLE);
  } else if (!u_is_undefined(u_get(value, "ordinal"))) {
    u_set(self, "valueType", value);
  } else {
    const char *fields[] = {"valueType", "stringValue", "longValue", "doubleValue"};
    for (int i = 0; i < u_count(fields); i++) {
      u_set(self, fields[i], u_get(value, fields[i]));
    }
  }
}

static int json_same_case(zx_value a, zx_value b) {
  if (u_is_null(a) || u_is_null(b)) {
    return 0;
  }
  return zxv_equal(zxv_method0(a, "toLowerCase"), zxv_method0(b, "toLowerCase"));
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
    json_error("NumberFormatException");
  }
  double v = 0;
  for (; i < n; i++) {
    int digit = zxv_char_code(text, i) - '0';
    if (digit < 0 || digit > 9) {
      json_error("NumberFormatException");
    }
    v = v * 10 + digit;
    if (v > limit) {
      json_error(type == J_LONG ? "ArithmeticException" : "NumberFormatException");
    }
  }
  return negative ? -v : v;
}

static zx_value json_convert(zx_value self, int target, zx_value array) {
  int kind = json_kind(self);
  zx_value text = u_get(self, "stringValue");
  if (kind < JV_STRING || (kind == JV_NULL && target != J_STRING)) {
    json_error("IllegalStateException");
  }
  double value = u_num(self, kind == JV_DOUBLE ? "doubleValue" : "longValue");
  if (target == J_STRING) {
    if (kind == JV_NULL) {
      return zxv_null();
    }
    if (kind == JV_STRING) {
      return text;
    }
    if (kind == JV_BOOLEAN) {
      return zxv_string(value ? "true" : "false");
    }
    /* asStringArray looks up the stored spelling on the array itself. */
    if (!u_is_null(array)) {
      text = u_get(array, "stringValue");
    }
    if (!u_is_null(text)) {
      return text;
    }
    zx_value rendered = zxv_to_string(zxv_number(value));
    if (kind == JV_DOUBLE && trunc(value) == value && fabs(value) < 10000000) {
      rendered = zxv_concat(rendered, zxv_string(".0"));
    }
    return rendered;
  }
  if (kind == JV_STRING) {
    if (u_is_null(text)) {
      record_null();
    }
    if (target == J_BOOLEAN) {
      return zxv_boolean(json_same_case(text, zxv_string("true")));
    }
    if (target == J_CHAR) {
      return zxv_number(zxv_length(text) ? zxv_char_code(text, 0) : 0);
    }
    if (target == J_DOUBLE || target == J_FLOAT) {
      double result;
      if (!gdx_parse_real(text, 0, zxv_length(text), target == J_FLOAT, &result)) {
        json_error("NumberFormatException");
      }
      return zxv_number(result);
    }
    return zxv_number(json_integer(text, target));
  }
  if (target == J_BOOLEAN) {
    /* Numeric array conversion in libGDX uses equality to zero. Its scalar
     * conversion and boolean-array elements use inequality instead. */
    return zxv_boolean(!u_is_null(array) && kind != JV_BOOLEAN ? value == 0
                                                               : value != 0);
  }
  if (kind == JV_BOOLEAN) {
    value = value != 0;
  }
  if (target == J_FLOAT) {
    return zxv_number((float)value);
  }
  if (target == J_DOUBLE) {
    return zxv_number(value);
  }
  if (value != value) {
    value = 0;
  }
  if (target == J_LONG) {
    return zxv_number(gdx_long(trunc(value)));
  }
  if (kind == JV_DOUBLE) {
    value = value > 2147483647.0    ? 2147483647.0
            : value < -2147483648.0 ? -2147483648.0
                                    : value;
  }
  int32_t word = gdx_i32(value);
  if (target == J_BYTE) {
    return zxv_number((int8_t)(uint8_t)word);
  }
  if (target == J_SHORT) {
    return zxv_number((int16_t)(uint16_t)word);
  }
  if (target == J_CHAR) {
    return zxv_number((uint16_t)word);
  }
  return zxv_number(word);
}
#endif
