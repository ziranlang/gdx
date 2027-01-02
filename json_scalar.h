#ifndef GDX_JSON_SCALAR_H
#define GDX_JSON_SCALAR_H
#include "integer_parse.h"
#include "number_parse.h"
#include "number_text.h"

/* Keep the enum values shared with contracts.c. The ordinal order is the
 * public JsonValue.ValueType order from the 1.14.2 core library. */
#define JSON_VALUE_NAME "com.badlogic.gdx.utils.JsonValue"
#define JSON_ITERATOR_NAME "com.badlogic.gdx.utils.JsonValue.JsonIterator"

enum { JV_OBJECT, JV_ARRAY, JV_STRING, JV_DOUBLE, JV_LONG, JV_BOOLEAN, JV_NULL };

static const char *json_kinds[] = {"object",      "array",     "stringValue",
                                   "doubleValue", "longValue", "booleanValue",
                                   "nullValue"};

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
  } else if (gdx_is_long(value)) {
    u_number(self, "doubleValue", gdx_long_double(value));
    u_set(self, "longValue", value);
    u_set(self, "stringValue", text);
    json_set_kind(self, JV_LONG);
  } else if (!u_is_undefined(u_get(value, "ordinal"))) {
    u_set(self, "valueType", value);
  } else {
    static const char *const fields[] = {"valueType", "stringValue", "longValue",
                                         "doubleValue"};
    for (int i = 0; i < u_count(fields); i++) {
      u_set(self, fields[i], u_get(value, fields[i]));
    }
  }
}

/* A double stays one if it is whole. */
static void json_double(zx_value self, zx_value value, zx_value text) {
  json_scalar(self, value, text);
  json_set_kind(self, JV_DOUBLE);
}

static zx_value json_set_double(zx_value self, zx_value args) {
  json_double(self, u_at(args, 0),
              u_is_undefined(u_at(args, 1)) ? zxv_null() : u_at(args, 1));
  return zxv_undefined();
}

static zx_value json_kind_name(zx_value self) {
  zx_value kind = u_get(self, "valueType");
  return u_is_null(kind) ? zxv_string("null") : zxv_method0(kind, "toString");
}

static zx_value json_convert(zx_value self, int target, zx_value array) {
  int kind = json_kind(self);
  zx_value text = u_get(self, "stringValue");
  if (kind < JV_STRING || (kind == JV_NULL && target != J_STRING)) {
    /* In the order of the kinds above. */
    static const char *const names[] = {"string",  "float", "double", "long", "int",
                                        "boolean", "byte",  "short",  "char"};
    zx_value what = zxv_concat(zxv_string(names[target]), zxv_string(": "));
    gdx_raise_with("IllegalStateException", "Value cannot be converted to ",
                   zxv_concat(what, json_kind_name(self)));
  }
  zx_value whole = u_get(self, "longValue");
  double value =
      kind == JV_DOUBLE ? u_num(self, "doubleValue") : gdx_long_double(whole);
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
    zx_value rendered = zxv_to_string(kind == JV_LONG ? whole : zxv_number(value));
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
    return target == J_LONG ? json_long_value(text)
                            : zxv_number(json_integer(text, target));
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
    return kind == JV_LONG                   ? gdx_long_same(whole)
           : value >= 9223372036854775807.0  ? gdx_long_value(INT64_MAX)
           : value <= -9223372036854775808.0 ? gdx_long_value(UINT64_C(1) << 63)
                                             : gdx_long_value((uint64_t)(int64_t)value);
  }
  if (kind == JV_DOUBLE) {
    value = value > 2147483647.0    ? 2147483647.0
            : value < -2147483648.0 ? -2147483648.0
                                    : value;
  }
  int32_t word =
      kind == JV_LONG ? (int32_t)(uint32_t)gdx_long_bits(whole) : gdx_i32(value);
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
