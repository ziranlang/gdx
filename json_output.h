#ifndef GDX_JSON_OUTPUT_H
#define GDX_JSON_OUTPUT_H
#include "number_text.h"

/* JsonString owns a mutable buffer. JsonWriter writes directly to the
 * caller's writer, including when the writer changes mid-document. */
static zx_value jo_buffer(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), text = u_get(self, "text");
  switch (u_int(binding, 1)) {
  case 0:
    u_set(self, "text", zxv_concat(text, zxv_to_string(u_at(args, 0))));
    return self;
  case 1:
    return text;
  case 2:
    return zxv_number(zxv_length(text));
  case 3: {
    int n = u_int(args, 0);
    if (n < 0) {
      zxv_throw(zxv_record("name", zxv_string("StringIndexOutOfBoundsException")));
      return zxv_undefined();
    }
    if (n < zxv_length(text)) {
      text = zxv_units(text, 0, n);
    }
    while (zxv_length(text) < n) {
      text = zxv_concat(text, zxv_char(0));
    }
    u_set(self, "text", text);
    break;
  }
  }
  return zxv_undefined();
}

static zx_value jo_buffer_new(void) {
  zx_value self = zxv_record("text", zxv_string(""));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const ops[] = {"append", "toString", "length", "setLength"};
    for (int i = 0; i < u_count(ops); i++) {
      gdx_share(methods, ops[i], jo_buffer, i, 0);
    }
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* The text of java.io.Writer.append(): a character, or a part of a text. */
static zx_value appended_text(zx_value args) {
  zx_value text = u_at(args, 0);
  if (zxv_is_number(text)) {
    return zxv_char((unsigned)zxv_as_number(text));
  }
  text = u_is_null(text) ? zxv_string("null") : zxv_to_string(text);
  if (zxv_length(args) < 3) {
    return text;
  }
  int start = u_int(args, 1), end = u_int(args, 2), length = zxv_length(text);
  if (start < 0 || start > end || end > length) {
    gdx_raise("StringIndexOutOfBoundsException", "begin #, end #, length #", start, end,
              length);
  }
  return zxv_units(text, start, end - start);
}

static void jo_emit(zx_value self, zx_value text) {
  zx_value sink = u_get(self, "_sink");
  if (u_is_null(sink)) {
    record_null();
    return;
  }
  if (zxv_truth(u_get(self, "_stream"))) {
    zxv_method1(sink, "write", text);
  } else {
    zxv_method1(sink, "append", text);
  }
}

static void jo_bad_state(const char *message) {
  zxv_throw(zxv_record("name", zxv_string("IllegalStateException"), "message",
                       zxv_string(message)));
}

static void jo_prefix(zx_value self, int named, zx_value name) {
  zx_value stack = u_get(self, "_stack");
  int depth = zxv_length(stack);
  zx_value frame = depth ? u_at(stack, depth - 1) : zxv_null();
  int object = depth && zxv_truth(u_get(frame, "object"));
  if (named && !object) {
    jo_bad_state("Current item must be an object.");
    return;
  }
  if (!named && object) {
    if (!zxv_truth(u_get(self, "_named"))) {
      jo_bad_state("Name must be set.");
      return;
    }
    u_set(self, "_named", zxv_boolean(0));
    return;
  }
  if (depth) {
    if (zxv_truth(u_get(frame, "comma"))) {
      jo_emit(self, zxv_string(","));
    }
    u_set(frame, "comma", zxv_boolean(1));
  }
  if (named) {
    jo_emit(self, zxv_method1(u_get(self, "_output"), "quoteName", name));
    jo_emit(self, zxv_string(":"));
  }
}

static void jo_pop(zx_value self) {
  if (zxv_truth(u_get(self, "_named"))) {
    jo_bad_state("Expected an object, array, or value since a name was set.");
    return;
  }
  zx_value stack = u_get(self, "_stack");
  if (!zxv_length(stack)) {
    jo_emit(self, zxv_char(0));
    return;
  }
  zx_value frame = zxv_method0(stack, "pop");
  jo_emit(self, zxv_string(zxv_truth(u_get(frame, "object")) ? "}" : "]"));
}

enum {
  JO_OBJECT,
  JO_ARRAY,
  JO_NAME,
  JO_SET,
  JO_VALUE,
  JO_RAW,
  JO_POP,
  JO_CLOSE,
  JO_MODE,
  JO_SINK,
  JO_TEXT,
  JO_RESET,
  JO_QUOTE,
  JO_SET_WRITER,
  JO_WRITE,
  JO_FLUSH,
  JO_APPEND
};

/* A number that fits neither an int nor a float counts as a long or a double. */
static int jo_is_long(zx_value value) {
  if (!zxv_is_number(value) && gdx_is_long(value)) {
    return 1;
  }
  double number = zxv_is_number(value) ? zxv_as_number(value) : 0;
  if (number == trunc(number)) {
    return fabs(number) > 2147483647.0;
  }
  return number == number && (double)(float)number != number;
}

/* A number as libGDX writes it: whole ones like a long, others like their class does.
 * Undefined for any other value. */
static zx_value jo_number_text(zx_value value) {
  zx_value box = gdx_box_class(value), plain = gdx_unbox(value);
  if (!zxv_is_number(plain) || gdx_is_character(value)) {
    return zxv_undefined();
  }
  double number = zxv_as_number(plain);
  if (number == trunc(number) && fabs(number) <= 0x1p63) {
    int64_t whole = number == 0x1p63 ? INT64_MAX : (int64_t)number;
    return zxv_to_string(gdx_long_value((uint64_t)whole));
  }
  return !u_is_undefined(box) && u_is(box, "Float") ? gdx_float_text((float)number)
                                                    : gdx_double_text(number);
}

static zx_value jo_operation(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0), sink = u_get(self, "_sink"),
           stack = u_get(self, "_stack");
  int op = u_int(binding, 1), n = zxv_length(args);
  switch (op) {
  case JO_OBJECT:
  case JO_ARRAY: {
    int object = op == JO_OBJECT;
    jo_prefix(self, n != 0, a);
    jo_emit(self, zxv_string(object ? "{" : "["));
    u_push(stack, zxv_record("object", zxv_boolean(object), "comma", zxv_boolean(0)));
    break;
  }
  case JO_NAME:
    jo_prefix(self, 1, a);
    u_set(self, "_named", zxv_boolean(1));
    break;
  case JO_SET:
  case JO_VALUE:
  case JO_RAW: {
    jo_prefix(self, n == 2, a);
    zx_value v = u_at(args, n - 1);
    if (op == JO_RAW) {
      jo_emit(self, zxv_to_string(gdx_is_character(v) ? v : gdx_unbox(v)));
    } else {
      int quoted = zxv_truth(u_get(self, "_quoteLong")) && jo_is_long(gdx_unbox(v));
      zx_value number = quoted ? zxv_undefined() : jo_number_text(v);
      if (!u_is_undefined(number)) {
        jo_emit(self, number);
        break;
      }
      v = gdx_is_character(v) ? v : gdx_unbox(v);
      jo_emit(self, zxv_method1(u_get(self, "_output"), "quoteValue",
                                quoted ? zxv_to_string(v) : v));
    }
    break;
  }
  case JO_POP:
    jo_pop(self);
    break;
  case JO_CLOSE:
    if (zxv_truth(u_get(self, "_named"))) {
      jo_pop(self);
      return zxv_undefined();
    }
    while (zxv_length(stack)) {
      jo_pop(self);
    }
    if (zxv_truth(u_get(self, "_stream"))) {
      return zxv_method0(sink, "close");
    }
    break;
  case JO_MODE:
    u_set(self, "_output", a);
    return zxv_undefined();
  case JO_SINK:
    return sink;
  case JO_TEXT:
    return zxv_method0(sink, "toString");
  case JO_RESET:
    zxv_method1(sink, "setLength", zxv_number(0));
    u_set(self, "_stack", zxv_array());
    u_set(self, "_named", zxv_boolean(0));
    return zxv_undefined();
  case JO_QUOTE:
    u_set(self, "_quoteLong", a);
    return zxv_undefined();
  case JO_SET_WRITER:
    u_set(self, "_sink", a);
    return zxv_undefined();
  case JO_WRITE:
    return zxv_method3(sink, "write", a, u_at(args, 1), u_at(args, 2));
  case JO_FLUSH:
    return zxv_method0(sink, "flush");
  case JO_APPEND:
    zxv_method1(sink, "write", appended_text(args));
  }
  return self;
}

/* value(number) and set(name, number) for a number of one kind. */
static zx_value jo_number(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int n = zxv_length(args), kind = u_int(binding, 2);
  zx_value text = gdx_number_text(u_at(args, n - 1), kind);
  jo_prefix(self, n == 2, u_at(args, 0));
  if (kind != NUMBER_FLOAT && zxv_truth(u_get(self, "_quoteLong"))) {
    text = zxv_method1(u_get(self, "_output"), "quoteValue", text);
  }
  jo_emit(self, text);
  return self;
}

static zx_value json_output_new(zx_value context, zx_value args) {
  int stream = zxv_truth(context);
  if (!stream && gdx_count(args) && u_int(args, 0) < 0) {
    zxv_throw(zxv_record("name", zxv_string("NegativeArraySizeException")));
    return zxv_undefined();
  }
  zx_value self = zxv_record("_sink", stream ? u_at(args, 0) : jo_buffer_new(),
                             "_stream", context, "_stack", zxv_array(), "_output",
                             u_get(zxv_import("./contracts.c", "OutputType"), "json"));
  u_set(self, "_named", zxv_boolean(0));
  u_set(self, "_quoteLong", zxv_boolean(0));
  const char *ops[] = {"object",
                       "array",
                       "name",
                       "set",
                       "value",
                       "json",
                       "pop",
                       "close",
                       "setOutputType",
                       stream ? "getWriter" : "getBuffer",
                       "toString",
                       "reset",
                       "setQuoteLongValues",
                       "setWriter",
                       "write",
                       "flush",
                       "append"};
  for (int i = 0; i < u_count(ops); i++) {
    if (stream ? (i == JO_TEXT || i == JO_RESET) : i >= JO_SET_WRITER) {
      continue;
    }
    u_set(self, ops[i], u_bind(jo_operation, self, i, 0));
  }

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const numbers[] = {"valueLong", "valueFloat", "valueDouble",
                                          "setLong",   "setFloat",   "setDouble"};
    for (int i = 0; i < u_count(numbers); i++) {
      gdx_share(methods, numbers[i], jo_number, 0, NUMBER_WHOLE + i % 3);
    }
  }
  zxv_set_prototype(self, methods);

  return gdx_identify(self, stream ? "com.badlogic.gdx.utils.JsonWriter"
                                   : "com.badlogic.gdx.utils.JsonString");
}
#endif
