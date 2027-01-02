#ifndef GDX_FILE_STREAMS_H
#define GDX_FILE_STREAMS_H
#include "charset_text.h"

/* The java.io streams of a FileHandle. File contents cross as Latin-1 text with one
 * character per byte. An input stream holds the rest of the file, and output reaches
 * the open file with every write; a writer keeps text until it is flushed. */
enum {
  INPUT_READ,
  INPUT_READ_ALL,
  INPUT_LINE,
  INPUT_AVAILABLE,
  INPUT_SKIP,
  INPUT_MARKS,
  INPUT_MARK,
  INPUT_RESET,
  INPUT_CLOSE
};

/* A byte is unsigned on its own and signed in an array. */
static zx_value file_input_read(zx_value self, zx_value args) {
  zx_value data = u_get(self, "data"), into = u_at(args, 0);
  int at = u_num(self, "at"), left = (int)zxv_length(data) - at,
      chars = zxv_truth(u_get(self, "chars"));
  if (u_is_undefined(into)) {
    if (!left) {
      return zxv_number(-1);
    }
    u_number(self, "at", at + 1);
    return zxv_number(zxv_char_code(data, at));
  }
  if (u_is_null(into)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  int whole = u_is_undefined(u_at(args, 1)), offset = whole ? 0 : u_int(args, 1),
      count = whole ? (int)zxv_length(into) : u_int(args, 2);
  file_range(into, offset, count);
  if (!count) {
    return zxv_number(0);
  }
  if (!left) {
    return zxv_number(-1);
  }
  count = count < left ? count : left;
  for (int i = 0; i < count; i++) {
    int unit = zxv_char_code(data, at + i);
    zxv_set(into, zxv_number(offset + i),
            zxv_number(chars ? unit : (signed char)(unsigned char)unit));
  }
  u_number(self, "at", at + count);
  return zxv_number(count);
}

static zx_value file_input_line(zx_value self) {
  zx_value data = u_get(self, "data");
  int start = u_num(self, "at"), size = zxv_length(data), end = start;
  if (start == size) {
    return zxv_null();
  }
  while (end < size && zxv_char_code(data, end) != '\n' &&
         zxv_char_code(data, end) != '\r') {
    end++;
  }
  int next = end + (end < size);
  if (next < size && zxv_char_code(data, end) == '\r' &&
      zxv_char_code(data, next) == '\n') {
    next++;
  }
  u_number(self, "at", next);
  return zxv_units(data, start, end - start);
}

static zx_value file_input_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), data = u_get(self, "data");
  int op = u_int(binding, 1), at = u_num(self, "at"), size = zxv_length(data);
  if (op == INPUT_CLOSE) {
    u_set(self, "closed", zxv_boolean(1));
    return zxv_undefined();
  }
  if (op == INPUT_MARKS) {
    return u_get(self, "buffered");
  }
  if (zxv_truth(u_get(self, "closed"))) {
    file_io_error("Stream closed");
  }
  switch (op) {
  case INPUT_READ:
    return file_input_read(self, args);
  case INPUT_READ_ALL:
    u_number(self, "at", size);
    return file_signed_bytes(data, at);
  case INPUT_LINE:
    return file_input_line(self);
  case INPUT_AVAILABLE:
    return zxv_truth(u_get(self, "chars")) ? zxv_boolean(at < size)
                                           : zxv_number(size - at);
  case INPUT_SKIP: {
    int count = u_int(args, 0);
    count = count < 0 ? 0 : count < size - at ? count : size - at;
    u_number(self, "at", at + count);
    return zxv_number(count);
  }
  default:
    if (!zxv_truth(u_get(self, "buffered"))) {
      file_io_error("mark/reset not supported");
    }
    if (op == INPUT_MARK) {
      u_number(self, "saved", at);
    } else if (u_num(self, "saved") < 0) {
      file_io_error("Stream not marked");
    } else {
      u_set(self, "at", u_get(self, "saved"));
    }
  }
  return zxv_undefined();
}

/* DATA holds characters for a reader and bytes otherwise. */
static zx_value file_input(zx_value data, int chars, int buffered) {
  zx_value self = zxv_record("data", data, "at", zxv_number(0), "saved", zxv_number(-1),
                             "chars", zxv_boolean(chars), "buffered",
                             zxv_boolean(buffered), "closed", zxv_boolean(0));
  static const char *const names[] = {"read",      "readAllBytes", "readLine",
                                      "available", "skip",         "markSupported",
                                      "mark",      "reset",        "close"};
  for (int i = 0; i < u_count(names); i++) {
    if (chars ? i == INPUT_READ_ALL : i == INPUT_LINE) {
      continue;
    }
    u_set(self, chars && i == INPUT_AVAILABLE ? "ready" : names[i],
          u_bind(file_input_call, self, i, 0));
  }
  return self;
}

enum { OUTPUT_WRITE, OUTPUT_FLUSH, OUTPUT_CLOSE, OUTPUT_APPEND };

static void file_output_send(zx_value self, zx_value bytes) {
  if (zxv_length(bytes)) {
    zxv_call_receiver(
        zxv_import("ziran/process/fs", "writeSync"), zxv_undefined(),
        zxv_list(u_get(self, "file"), bytes, zxv_null(), zxv_string("latin1")));
  }
}

/* What write() was given, as text with one character per byte or UTF-16 unit. */
static zx_value file_output_data(zx_value args, int chars) {
  zx_value first = u_at(args, 0);
  if (u_is_null(first)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  if (zxv_is_number(first)) {
    return zxv_char((unsigned)gdx_i32(zxv_as_number(first)) & (chars ? 65535 : 255));
  }
  int whole = u_is_undefined(u_at(args, 1)), offset = whole ? 0 : u_int(args, 1),
      count = whole ? (int)zxv_length(first) : u_int(args, 2);
  file_range(first, offset, count);
  if (zxv_is_string(first)) {
    return zxv_units(first, offset, count);
  }
  unsigned short *units = file_units(count);
  for (int i = 0; i < count; i++) {
    units[i] = (unsigned short)(u_int(first, offset + i) & (chars ? 65535 : 255));
  }
  return file_take_units(units, count);
}

static zx_value file_output_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), charset = u_get(self, "charset");
  int op = u_int(binding, 1), chars = !u_is_null(charset);
  if (zxv_truth(u_get(self, "closed"))) {
    if (op == OUTPUT_CLOSE || (op == OUTPUT_FLUSH && !chars)) {
      return zxv_undefined();
    }
    file_io_error("Stream Closed");
  }
  if (op == OUTPUT_WRITE || op == OUTPUT_APPEND) {
    zx_value data = file_output_data(args, chars);
    if (chars) {
      u_set(self, "held", zxv_concat(u_get(self, "held"), data));
    } else {
      file_output_send(self, data);
    }
    return op == OUTPUT_APPEND ? self : zxv_undefined();
  }
  if (chars && zxv_length(u_get(self, "held"))) {
    int kind = zxv_as_number(charset);
    file_output_send(self, file_encode(u_get(self, "held"), (FileCharset)kind,
                                       !zxv_truth(u_get(self, "started"))));
    u_set(self, "held", zxv_string(""));
    u_set(self, "started", zxv_boolean(1));
  }
  if (op == OUTPUT_CLOSE) {
    u_set(self, "closed", zxv_boolean(1));
    zxv_call1(zxv_import("ziran/process/fs", "closeSync"), u_get(self, "file"));
  }
  return zxv_undefined();
}

/* CHARSET is null for a byte stream. */
static zx_value file_output(zx_value file, zx_value charset) {
  zx_value self = zxv_record("file", file, "charset", charset, "held", zxv_string(""),
                             "started", zxv_boolean(0), "closed", zxv_boolean(0));

  zx_value methods;
  if (gdx_class(self, "file_output", !u_is_null(charset), &methods)) {
    static const char *const names[] = {"write", "flush", "close", "append"};
    for (int i = 0; i < (u_is_null(charset) ? OUTPUT_APPEND : OUTPUT_APPEND + 1); i++) {
      gdx_share(methods, names[i], file_output_call, i, 0);
    }
  }

  return self;
}

static zx_value file_close_now(zx_value stream, zx_value args) {
  return zxv_method0(stream, "close");
}

static void file_close_quietly(zx_value stream) {
  if (!file_absent(stream)) {
    zxv_protect(zxv_bind(file_close_now, stream));
  }
}
#endif
