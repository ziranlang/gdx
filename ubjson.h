#ifndef GDX_UBJSON_H
#define GDX_UBJSON_H
#include "charset_text.h"

/* UBJsonReader and UBJsonWriter from libGDX 1.14.2 (Apache-2.0). A number here does not
 * say whether a program holds an int, a float or a double, so the writer picks the
 * smallest of int, long, float and double that keeps the value. */
#define UBJSON_NAME "com.badlogic.gdx.utils.UBJson"

static double ub_read(zx_value in, const char *method) {
  return zxv_as_number(gdx_invoke(in, method, zxv_array()));
}

static int ub_byte(zx_value in) {
  return ub_read(in, "readByte");
}

static void ub_unknown(const char *text) {
  file_fail("GdxRuntimeException", zxv_string(text), zxv_null());
}

/* UBJSON of libGDX has no size type that starts with another letter. A string may leave
 * the letter out, and then it is the first byte of an int. */
static double ub_size(zx_value in, int type, int bare) {
  switch (type) {
  case 'i':
    return ub_byte(in) & 255;
  case 'I':
    return gdx_i32(ub_read(in, "readShort")) & 65535;
  case 'l':
    return ub_read(in, "readInt");
  case 'L':
    return ub_read(in, "readLong");
  }
  if (!bare) {
    return -1;
  }
  double size = type & 255;
  for (int i = 0; i < 3; i++) {
    size = size * 256 + (ub_byte(in) & 255);
  }
  return size;
}

static zx_value ub_string(zx_value in, int type, int key) {
  double size = type == 'S'   ? ub_size(in, ub_byte(in), 1)
                : type == 's' ? ub_byte(in) & 255
                : key         ? ub_size(in, type, 0)
                              : -1;
  if (size < 0) {
    ub_unknown("Unrecognized data type, string expected");
  }
  int count = gdx_i32(size);
  if (!count) {
    return zxv_string("");
  }
  /* The bytes are read one by one, so a wrong size ends with the input. */
  zx_value held = zxv_array();
  for (int i = 0; i < count; i++) {
    u_push(held, zxv_number(ub_byte(in)));
  }
  unsigned char *bytes = malloc(count);
  if (!bytes) {
    file_fail("OutOfMemoryError", zxv_null(), zxv_null());
  }
  for (int i = 0; i < count; i++) {
    bytes[i] = (unsigned char)(u_int(held, i) & 255);
  }
  zx_value text = zxv_string_from_utf8(bytes, count);
  free(bytes);
  return text;
}

static zx_value ub_value(int kind, double number) {
  zx_value value = json_new(zxv_null(), zxv_list(json_type_value(0)));
  json_set_kind(value, kind);
  if (kind == JV_DOUBLE || kind == JV_LONG) {
    u_number(value, "doubleValue", number);
  }
  if (kind != JV_NULL) {
    u_number(value, "longValue",
             number != number ? 0
             : fabs(number) < 9223372036854775807.0
                 ? trunc(number)
                 : copysign(9223372036854775807.0, number));
  }
  return value;
}

static zx_value ub_long(zx_value number) {
  zx_value value = ub_value(JV_LONG, gdx_long_double(number));
  u_set(value, "longValue", number);
  return value;
}

static zx_value ub_parse(zx_value self, zx_value in, int type);

static void ub_add(zx_value parent, zx_value value, int back) {
  zx_value last = u_get(parent, "last");
  u_set(value, "parent", parent);
  if (u_is_null(last)) {
    u_set(parent, "child", value);
  } else {
    u_set(last, "next", value);
    if (back) {
      u_set(value, "prev", last);
    }
  }
  u_set(parent, "last", value);
}

static zx_value ub_container(zx_value self, zx_value in, int object) {
  zx_value result = ub_value(object ? JV_OBJECT : JV_ARRAY, 0);
  int type = ub_byte(in), each = 0, size = -1, count = 0;
  if (type == '$') {
    each = ub_byte(in);
    type = ub_byte(in);
  }
  if (type == '#') {
    size = gdx_i32(ub_size(in, ub_byte(in), 0));
    if (size < 0) {
      ub_unknown("Unrecognized data type");
    }
    if (!size) {
      return result;
    }
    type = object || !each ? ub_byte(in) : each;
  }
  while (ub_read(in, "available") > 0 && type != (object ? '}' : ']')) {
    zx_value key = object ? ub_string(in, type, 1) : zxv_null();
    zx_value value = ub_parse(self, in, !object ? type : each ? each : ub_byte(in));
    u_set(value, "name", key);
    ub_add(result, value, 1);
    if (++count >= size && size > 0) {
      break;
    }
    type = object || !each ? ub_byte(in) : each;
  }
  u_number(result, "size", count);
  return result;
}

/* A block of values of one type, from an old draft of UBJSON. */
static zx_value ub_block(zx_value self, zx_value in, int large) {
  zx_value result = ub_value(JV_ARRAY, 0);
  int type = ub_byte(in);
  double size = large ? ub_read(in, "readInt") : ub_byte(in) & 255;
  for (int i = 0; i < size; i++) {
    ub_add(result, ub_parse(self, in, type), 0);
  }
  u_number(result, "size", size);
  return result;
}

static zx_value ub_parse(zx_value self, zx_value in, int type) {
  int old = zxv_truth(u_get(self, "oldFormat"));
  switch (type) {
  case '[':
  case '{':
    return ub_container(self, in, type == '{');
  case 'Z':
    return ub_value(JV_NULL, 0);
  case 'T':
  case 'F':
    return ub_value(JV_BOOLEAN, type == 'T');
  case 'B':
  case 'U':
    return ub_value(JV_LONG, ub_byte(in) & 255);
  case 'i':
    return ub_value(JV_LONG, ub_read(in, old ? "readShort" : "readByte"));
  case 'I':
    return ub_value(JV_LONG, ub_read(in, old ? "readInt" : "readShort"));
  case 'l':
    return ub_value(JV_LONG, ub_read(in, "readInt"));
  case 'L':
    return ub_long(gdx_invoke(in, "readLong", zxv_array()));
  case 'd':
    return ub_value(JV_DOUBLE, ub_read(in, "readFloat"));
  case 'D':
    return ub_value(JV_DOUBLE, ub_read(in, "readDouble"));
  case 'C':
    return ub_value(JV_LONG, ub_read(in, "readChar"));
  case 's':
  case 'S': {
    zx_value value = ub_value(JV_STRING, 0);
    u_set(value, "stringValue", ub_string(in, type, 0));
    return value;
  }
  case 'a':
  case 'A':
    return ub_block(self, in, type == 'A');
  }
  ub_unknown("Unrecognized data type");
  return zxv_null();
}

static zx_value ub_reader_run(zx_value context, zx_value args) {
  zx_value in = u_at(context, 1);
  return ub_parse(u_at(context, 0), in, ub_byte(in));
}

static zx_value ub_open(zx_value file, zx_value args) {
  return gdx_invoke(file, "read", zxv_list(zxv_number(8192)));
}

static zx_value ub_reader_parse(zx_value self, zx_value args);

static zx_value ub_reader_again(zx_value context, zx_value args) {
  return ub_reader_parse(u_at(context, 0), zxv_list(u_at(context, 1)));
}

static zx_value ub_reader_parse(zx_value self, zx_value args) {
  zx_value input = u_at(args, 0);
  if (json_is_file(input)) {
    zx_value opened = zxv_protect(zxv_bind(ub_open, input));
    if (zxv_truth(u_at(opened, 0))) {
      opened = zxv_protect(zxv_bind(ub_reader_again, zxv_list(self, u_at(opened, 1))));
    }
    if (!zxv_truth(u_at(opened, 0))) {
      file_fail("SerializationException",
                zxv_concat(zxv_string("Error parsing file: "), zxv_to_string(input)),
                u_at(opened, 1));
    }
    return u_at(opened, 1);
  }
  int data = u_is_object(input) && u_is_function(u_get(input, "readUTF"));
  zx_value in =
      data ? input : zxv_call1(zxv_import("./contracts.c", "DataInput"), input);
  zx_value done = zxv_protect(zxv_bind(ub_reader_run, zxv_list(self, in)));
  zxv_protect(zxv_bind(json_close, in));
  if (!data) {
    /* Upstream closes a plain stream in both overloads. */
    zxv_protect(zxv_bind(json_close, in));
  }
  zx_value result = u_at(done, 1);
  if (!zxv_truth(u_at(done, 0))) {
    if (!data && json_is_io_error(result)) {
      file_fail("SerializationException", zxv_string(""), result);
    }
    zxv_throw(result);
  }
  return result;
}

static zx_value ub_reader_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("oldFormat", zxv_boolean(1));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "parse", ub_reader_parse);
    gdx_implement(methods, JSON_BASE_NAME);
    gdx_identify(methods, UBJSON_NAME "Reader");
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* The writer keeps one entry in "stack" for each open container: 1 for an array. */
static void ub_put(zx_value self, const char *method, zx_value value) {
  gdx_invoke(u_get(self, "out"), method, zxv_list(value));
}

static void ub_type(zx_value self, int type) {
  ub_put(self, "writeByte", zxv_number(type));
}

static void ub_illegal(const char *text) {
  file_fail("IllegalStateException", zxv_string(text), zxv_null());
}

static int ub_in_object(zx_value self) {
  zx_value stack = u_get(self, "stack");
  int depth = zxv_length(stack);
  return depth && !u_int(stack, depth - 1);
}

static void ub_check_name(zx_value self) {
  if (ub_in_object(self)) {
    if (!zxv_truth(u_get(self, "named"))) {
      ub_illegal("Name must be set.");
    }
    u_set(self, "named", zxv_boolean(0));
  }
}

static void ub_start(zx_value self, int array) {
  ub_check_name(self);
  ub_type(self, array ? '[' : '{');
  u_push(u_get(self, "stack"), zxv_number(array));
}

static void ub_pop(zx_value self, int silent) {
  zx_value stack = u_get(self, "stack");
  if (zxv_truth(u_get(self, "named"))) {
    ub_illegal("Expected an object, array, or value since a name was set.");
  }
  if (!zxv_length(stack)) {
    ub_illegal("Array is empty.");
  }
  int array = zxv_as_number(zxv_method0(stack, "pop"));
  if (!silent) {
    ub_type(self, array ? ']' : '}');
  }
}

static void ub_text(zx_value self, zx_value text) {
  if (u_is_null(text)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  zx_value bytes = file_signed_bytes(file_encode(text, CHARSET_UTF8, 0), 0);
  int count = zxv_length(bytes), type = count < 128 ? 'i' : count < 32768 ? 'I' : 'l';
  ub_type(self, type);
  ub_put(self,
         type == 'i'   ? "writeByte"
         : type == 'I' ? "writeShort"
                       : "writeInt",
         zxv_number(count));
  ub_put(self, "write", bytes);
}

static void ub_name(zx_value self, zx_value name) {
  if (!ub_in_object(self)) {
    ub_illegal("Current item must be an object.");
  }
  ub_text(self, name);
  u_set(self, "named", zxv_boolean(1));
}

static int ub_number_type(zx_value number) {
  if (!zxv_is_number(number)) {
    return 'L';
  }
  double value = zxv_as_number(number);
  if (value == trunc(value) && !(value == 0 && signbit(value))) {
    if (fabs(value) <= 2147483647.0 || value == -2147483648.0) {
      return 'l';
    }
    if (fabs(value) <= 9007199254740992.0) {
      return 'L';
    }
  }
  return value != value || (double)(float)value == value ? 'd' : 'D';
}

static void ub_number(zx_value self, int type, zx_value value) {
  ub_put(self,
         type == 'i'   ? "writeByte"
         : type == 'I' ? "writeShort"
         : type == 'C' ? "writeChar"
         : type == 'l' ? "writeInt"
         : type == 'L' ? "writeLong"
         : type == 'd' ? "writeFloat"
                       : "writeDouble",
         value);
}

static void ub_tree(zx_value self, zx_value value) {
  zx_value name = u_get(value, "name");
  int kind = json_kind(value);
  if (!u_is_null(name)) {
    ub_name(self, name);
  }
  if (kind <= JV_ARRAY) {
    ub_start(self, kind == JV_ARRAY);
    for (zx_value child = u_get(value, "child"); !u_is_null(child);
         child = u_get(child, "next")) {
      ub_tree(self, child);
    }
    ub_pop(self, 0);
    return;
  }
  ub_check_name(self);
  zx_value number = u_get(value, kind == JV_DOUBLE ? "doubleValue" : "longValue");
  if (kind == JV_NULL) {
    ub_type(self, 'Z');
  } else if (kind == JV_BOOLEAN) {
    ub_type(self, zxv_as_number(number) != 0 ? 'T' : 'F');
  } else if (kind == JV_STRING) {
    ub_type(self, 'S');
    ub_text(self, u_get(value, "stringValue"));
  } else {
    ub_type(self, kind == JV_LONG ? 'L' : 'D');
    ub_number(self, kind == JV_LONG ? 'L' : 'D', number);
  }
}

static void ub_list(zx_value self, zx_value values, int forced) {
  int count = zxv_length(values), type = 'l';
  zx_value first = u_at(values, 0);
  ub_start(self, 1);
  if (zxv_value_type(first) == ZXV_BOOLEAN) {
    for (int i = 0; i < count; i++) {
      ub_type(self, zxv_truth(u_at(values, i)) ? 'T' : 'F');
    }
    ub_pop(self, 0);
    return;
  }
  if (count && !gdx_is_long(first)) {
    type = 'S';
  }
  int fits = 1, whole = 1, wide = 0;
  for (int i = 0; !forced && i < count && type != 'S'; i++) {
    double value = gdx_long_double(u_at(values, i));
    int each = ub_number_type(u_at(values, i));
    whole &= each == 'l' || each == 'L';
    wide |= each == 'L';
    fits &= value != value || (double)(float)value == value;
  }
  if (type != 'S') {
    type = whole ? wide ? 'L' : 'l' : fits ? 'd' : 'D';
  }
  if (forced) {
    type = forced;
  }
  ub_type(self, '$');
  ub_type(self, type);
  ub_type(self, '#');
  ub_type(self, 'l');
  ub_put(self, "writeInt", zxv_number(count));
  for (int i = 0; i < count; i++) {
    if (type == 'S') {
      ub_text(self, u_at(values, i));
    } else {
      ub_number(self, type, u_at(values, i));
    }
  }
  ub_pop(self, 1);
}

static void ub_write(zx_value self, zx_value value) {
  static const char *const classes[] = {"Byte", "Short", "Character", "Integer",
                                        "Long", "Float", "Double"};
  zx_value box = gdx_box_class(value);
  for (int i = 0; !u_is_undefined(box) && i < u_count(classes); i++) {
    if (u_is(box, classes[i])) {
      ub_check_name(self);
      ub_type(self, "iIClLdD"[i] == 'C' ? 'I' : "iIClLdD"[i]);
      ub_number(self, "iIClLdD"[i], gdx_unbox(value));
      return;
    }
  }
  if (zxv_is_array(value)) {
    ub_list(self, value, 0);
    return;
  }
  if (u_is_object(value)) {
    if (!u_is_undefined(u_get(value, "valueType"))) {
      ub_tree(self, value);
      return;
    }
    file_fail("IOException", zxv_string("Unknown object type."), zxv_null());
  }
  ub_check_name(self);
  if (u_is_null(value) || u_is_undefined(value)) {
    ub_type(self, 'Z');
  } else if (zxv_value_type(value) == ZXV_BOOLEAN) {
    ub_type(self, zxv_truth(value) ? 'T' : 'F');
  } else if (gdx_is_long(value)) {
    int type = ub_number_type(value);
    ub_type(self, type);
    ub_number(self, type, value);
  } else {
    ub_type(self, 'S');
    ub_text(self, value);
  }
}

enum { UB_OBJECT, UB_ARRAY, UB_NAME, UB_VALUE, UB_SET, UB_POP, UB_FLUSH, UB_CLOSE };

static zx_value ub_writer_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  int type = u_int(binding, 2);
  if (type) {
    if (op == UB_SET) {
      ub_name(self, first);
      first = u_at(args, 1);
    }
    if (zxv_is_array(first)) {
      ub_list(self, first, type);
    } else {
      ub_check_name(self);
      /* libGDX emits I for a single char and C for a packed char array. */
      ub_type(self, type == 'C' ? 'I' : type);
      ub_number(self, type, first);
    }
    return self;
  }
  switch (op) {
  case UB_OBJECT:
  case UB_ARRAY:
    if (!u_is_undefined(first)) {
      ub_name(self, first);
    }
    ub_start(self, op == UB_ARRAY);
    break;
  case UB_NAME:
    ub_name(self, first);
    break;
  case UB_VALUE:
    ub_write(self, first);
    break;
  case UB_SET:
    ub_name(self, first);
    ub_write(self, u_at(args, 1));
    break;
  case UB_POP:
    ub_pop(self, 0);
    break;
  case UB_CLOSE:
    while (zxv_length(u_get(self, "stack"))) {
      ub_pop(self, 0);
    }
  case UB_FLUSH:
    gdx_invoke(u_get(self, "out"), op == UB_CLOSE ? "close" : "flush", zxv_array());
    return zxv_undefined();
  }
  return self;
}

static zx_value ub_writer_new(zx_value context, zx_value args) {
  zx_value out = u_at(args, 0);
  if (!u_is_object(out) || !u_is_function(u_get(out, "writeUTF"))) {
    out = zxv_call1(zxv_import("./contracts.c", "DataOutput"), out);
  }
  zx_value self = zxv_record("out", out, "stack", zxv_array(), "named", zxv_boolean(0));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"object", "array", "name",  "value",
                                        "set",    "pop",   "flush", "close"};
    static const char *const values[] = {"valueByte", "valueShort", "valueChar",
                                         "valueLong", "valueFloat", "valueDouble"};
    static const char *const sets[] = {"setByte", "setShort", "setChar",
                                       "setLong", "setFloat", "setDouble"};
    static const int types[] = {'i', 'I', 'C', 'L', 'd', 'D'};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], ub_writer_call, i, 0);
    }
    for (int i = 0; i < u_count(types); i++) {
      gdx_share(methods, values[i], ub_writer_call, UB_VALUE, types[i]);
      gdx_share(methods, sets[i], ub_writer_call, UB_SET, types[i]);
    }
    gdx_identify(methods, UBJSON_NAME "Writer");
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
