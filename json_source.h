#ifndef GDX_JSON_SOURCE_H
#define GDX_JSON_SOURCE_H
#include <stdlib.h>
#include "state_table.h"

/* What the libGDX JSON parsers read: UTF-16 units in an array. RUN carries the
 * array and the position that an error message names. */
static void json_fail(const char *name, zx_value message, zx_value cause) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message, "cause", cause));
}

static zx_value json_slice(zx_value data, int start, int count) {
  if (start < 0 || count < 0 || start + count > (int)zxv_length(data)) {
    json_error("StringIndexOutOfBoundsException");
  }
  if (!count) {
    return zxv_string("");
  }
  unsigned short *units = malloc(count * sizeof *units);
  if (!units) {
    json_error("OutOfMemoryError");
  }
  for (int i = 0; i < count; i++) {
    units[i] = (unsigned short)u_at_number(data, start + i);
  }
  zx_value text = zxv_units_from(units, count);
  free(units);
  return text;
}

/* Reading past the array is how the parsers notice an unfinished escape. */
static int json_unit(zx_value run, zx_value data, int at) {
  if (at < 0 || at >= (int)zxv_length(data)) {
    u_number(run, "at", at);
    json_error("ArrayIndexOutOfBoundsException");
  }
  return u_at_number(data, at);
}

static zx_value json_units(zx_value text) {
  zx_value data = zxv_array();
  for (int i = 0, n = zxv_length(text); i < n; i++) {
    u_push(data, zxv_number(zxv_char_code(text, i)));
  }
  return data;
}

/* The buffer starts with 1,024 units and doubles when it is full. Its unused
 * end stays zero, and a parser can run into it. */
static void json_pad(zx_value data) {
  int count = zxv_length(data), size = 1024;
  while (size <= count) {
    size *= 2;
  }
  while (count++ < size) {
    u_push(data, zxv_number(0));
  }
}

static zx_value json_decode(zx_value bytes, int count) {
  unsigned char *memory = malloc(count + 1);
  if (!memory) {
    json_error("OutOfMemoryError");
  }
  for (int i = 0; i < count; i++) {
    memory[i] = (unsigned char)(u_int(bytes, i) & 255);
  }
  zx_value text = zxv_string_from_utf8(memory, count);
  free(memory);
  return json_units(text);
}

static zx_value json_read_all(zx_value context, zx_value args) {
  zx_value reader = u_at(context, 0), data = zxv_array();
  int used = 0, size = 0;
  json_pad(data);
  for (size = zxv_length(data);;) {
    int got = zxv_as_number(
        zxv_method3(reader, "read", data, zxv_number(used), zxv_number(size - used)));
    if (got == -1) {
      return zxv_list(data, zxv_number(used));
    }
    if (got) {
      used += got;
    } else {
      json_pad(data);
      size = zxv_length(data);
    }
  }
}

static int json_is_io_error(zx_value error) {
  if (!u_is_object(error)) {
    return 0;
  }
  zx_value message = u_get(error, "message");
  zx_value name = u_get(error, "name");
  return u_is(name, "IOException") || u_is(name, "EOFException") ||
         u_is(name, "UTFDataFormatException") ||
         (zxv_is_string(message) &&
          zxv_starts_with(message, zxv_string("IOException")));
}

static zx_value json_close(zx_value reader, zx_value args) {
  return zxv_method0(reader, "close");
}

/* Returns the units, the first position and the end for any parse() overload. */
static zx_value json_open_file(zx_value file, zx_value args) {
  return gdx_invoke(file, "reader", zxv_list(zxv_string("UTF-8")));
}

static zx_value json_parse_opened(zx_value context, zx_value args) {
  return gdx_invoke(u_at(context, 0), "parse", zxv_list(u_at(context, 1)));
}

static int json_is_file(zx_value value) {
  return u_is_object(value) &&
         zxv_truth(u_get(value, "[[java:com.badlogic.gdx.files.FileHandle]]"));
}

/* A list with the answer for a FileHandle, or null for any other source. */
static zx_value json_from_file(zx_value self, zx_value args) {
  zx_value file = u_at(args, 0);
  if (!json_is_file(file)) {
    return zxv_null();
  }
  zx_value result = zxv_protect(zxv_bind(json_open_file, file));
  const char *failure = "Error reading file: ";
  if (zxv_truth(u_at(result, 0))) {
    failure = "Error parsing file: ";
    result = zxv_protect(zxv_bind(json_parse_opened, zxv_list(self, u_at(result, 1))));
  }
  if (!zxv_truth(u_at(result, 0))) {
    json_fail(
        "SerializationException",
        zxv_concat(zxv_string(failure), gdx_invoke(file, "toString", zxv_array())),
        u_at(result, 1));
  }
  return zxv_list(u_at(result, 1));
}

static zx_value json_source(zx_value args) {
  zx_value first = u_at(args, 0), data;
  if (u_is_null(first) || u_is_undefined(first)) {
    record_null();
  }
  if (zxv_is_string(first)) {
    data = json_units(first);
    return zxv_list(data, zxv_number(0), zxv_number(zxv_length(data)));
  }
  if (!u_is_undefined(u_at(args, 1))) {
    return zxv_list(first, zxv_number(u_int(args, 1)), zxv_number(u_int(args, 2)));
  }
  int count;
  if (u_is_function(u_get(first, "read"))) {
    zx_value result = zxv_protect(zxv_bind(json_read_all, zxv_list(first))),
             value = u_at(result, 1);
    if (u_is_function(u_get(first, "close"))) {
      zxv_protect(zxv_bind(json_close, first));
    }
    if (!zxv_truth(u_at(result, 0))) {
      if (json_is_io_error(value)) {
        json_fail("SerializationException", zxv_string("Error reading input."), value);
      }
      zxv_throw(value);
    }
    data = u_at(value, 0);
    count = u_int(value, 1);
    zx_value chars = u_get(first, "chars");
    if (u_is_undefined(chars) || zxv_truth(chars)) {
      return zxv_list(data, zxv_number(0), zxv_number(count));
    }
    data = json_decode(data, count);
  } else {
    data = json_decode(first, zxv_length(first));
  }
  count = zxv_length(data);
  json_pad(data);
  return zxv_list(data, zxv_number(0), zxv_number(count));
}

/* The error for input that stopped at AT before its end. */
static void json_near(zx_value data, int at, int end, zx_value cause) {
  int line = 1, start = at > 32 ? at - 32 : 0, rest = end - at < 64 ? end - at : 64;
  for (int i = 0; i < at; i++) {
    line += u_at_number(data, i) == '\n';
  }
  zx_value text = zxv_concat(zxv_string("Error parsing JSON on line "),
                             zxv_to_string(zxv_number(line)));
  text = zxv_concat(zxv_concat(text, zxv_string(" near: ")),
                    json_slice(data, start, at - start));
  text =
      zxv_concat(zxv_concat(text, zxv_string("*ERROR*")), json_slice(data, at, rest));
  json_fail("SerializationException", text, cause);
}

static void json_broken(zx_value data, zx_value cause) {
  json_fail("SerializationException",
            zxv_concat(zxv_string("Error parsing JSON: "),
                       json_slice(data, 0, zxv_length(data))),
            cause);
}

/* The single-letter escapes; 0 for a letter that JSON does not have. */
static int json_escape(int unit) {
  switch (unit) {
  case '"':
  case '\\':
  case '/':
    return unit;
  case 'b':
    return '\b';
  case 'f':
    return '\f';
  case 'n':
    return '\n';
  case 'r':
    return '\r';
  case 't':
    return '\t';
  }
  return 0;
}

static void json_bad_escape(int unit) {
  json_fail("SerializationException",
            zxv_concat(zxv_string("Illegal escaped character: \\"), zxv_char(unit)),
            zxv_null());
}

static int json_hex(int unit) {
  return unit >= '0' && unit <= '9'   ? unit - '0'
         : unit >= 'a' && unit <= 'f' ? unit - 'a' + 10
         : unit >= 'A' && unit <= 'F' ? unit - 'A' + 10
                                      : -1;
}

static int json_space(int unit) {
  return unit == ' ' || unit == '\t' || unit == '\n' || unit == '\f' || unit == '\r';
}

/* Skips the comment whose second character is at AT. */
static int json_comment(zx_value run, zx_value data, int at, int end) {
  if (json_unit(run, data, at++) == '/') {
    while (at != end && json_unit(run, data, at) != '\n') {
      at++;
    }
    return at - 1;
  }
  while (at + 1 < end &&
         (json_unit(run, data, at) != '*' || json_unit(run, data, at + 1) != '/')) {
    at++;
  }
  return at + 1;
}

/* Finds the end of an unquoted name or value from AT. */
static int json_bare(zx_value run, zx_value data, int at, int end, int naming,
                     int *escaped) {
  for (;;) {
    int unit = json_unit(run, data, at);
    if (unit == '\\') {
      *escaped = 1;
    } else if (unit == '/') {
      if (at + 1 != end) {
        int next = json_unit(run, data, at + 1);
        if (next == '/' || next == '*') {
          return at;
        }
      }
    } else if (unit == '\r' || unit == '\n' ||
               (naming ? unit == ':' : unit == '}' || unit == ']' || unit == ',')) {
      return at;
    }
    if (++at == end) {
      return at;
    }
  }
}

/* Finds the closing quote from AT. */
static int json_quoted(zx_value run, zx_value data, int at, int end, int *escaped) {
  for (;;) {
    int unit = json_unit(run, data, at);
    if (unit == '\\') {
      *escaped = 1;
      at++;
    } else if (unit == '"') {
      return at;
    }
    if (++at == end) {
      return at;
    }
  }
}
#endif
