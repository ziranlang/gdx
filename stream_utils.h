#ifndef GDX_STREAM_UTILS_H
#define GDX_STREAM_UTILS_H
#include "charset_text.h"
#include "long_value.h"
#include "../bytes/ieee754.h"

/* StreamUtils and LittleEndianInputStream from libGDX 1.14.2 (Apache-2.0). */
#define STREAM_NAME "com.badlogic.gdx.utils.StreamUtils"
#define LITTLE_NAME "com.badlogic.gdx.utils.LittleEndianInputStream"

static zx_value stream_zeros(int count) {
  if (count < 0) {
    file_fail("NegativeArraySizeException", zxv_to_string(zxv_number(count)),
              zxv_null());
  }
  zx_value bytes = zxv_array();
  gdx_extend(bytes, count, zxv_number(0));
  return bytes;
}

enum { BUFFER_WRITE, BUFFER_BYTES, BUFFER_RAW, BUFFER_SIZE, BUFFER_RESET, BUFFER_TEXT };

static void buffer_put(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0), data = u_get(self, "buf");
  int one = zxv_is_number(first), whole = u_is_undefined(u_at(args, 1)),
      offset = one || whole ? 0 : u_int(args, 1),
      count = one     ? 1
              : whole ? (int)zxv_length(first)
                      : u_int(args, 2);
  if (!one) {
    file_range(first, offset, count);
  }
  int used = u_num(self, "count"), size = zxv_length(data), need = used + count - size;
  if (need > 0) {
    need = need > size ? need : size;
    gdx_extend(data, zxv_length(data) + need, zxv_number(0));
  }
  for (int i = 0; i < count; i++) {
    double value = one ? zxv_as_number(first) : u_at_number(first, offset + i);
    zxv_set(data, zxv_number(used + i),
            zxv_number((signed char)(unsigned char)(gdx_i32(value) & 255)));
  }
  u_number(self, "count", used + count);
}

static zx_value buffer_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), data = u_get(self, "buf"),
           used = u_get(self, "count");
  switch (u_int(binding, 1)) {
  case BUFFER_WRITE:
    buffer_put(self, args);
    break;
  case BUFFER_BYTES:
    /* A full buffer is returned as it is. */
    return zxv_length(data) == zxv_as_number(used)
               ? data
               : zxv_method2(data, "slice", zxv_number(0), used);
  case BUFFER_RAW:
    return data;
  case BUFFER_SIZE:
    return used;
  case BUFFER_RESET:
    u_number(self, "count", 0);
    break;
  case BUFFER_TEXT: {
    int count = zxv_as_number(used);
    unsigned short *units = file_units(count);
    for (int i = 0; i < count; i++) {
      units[i] = (unsigned short)(u_int(data, i) & 255);
    }
    return file_decode(file_take_units(units, count), file_charset(u_at(args, 0)));
  }
  }
  return zxv_undefined();
}

static zx_value buffer_new(zx_value context, zx_value args) {
  int size = u_int(args, 0);
  if (size < 0) {
    file_fail("IllegalArgumentException",
              zxv_concat(zxv_string("Negative initial size: "),
                         zxv_to_string(zxv_number(size))),
              zxv_null());
  }
  zx_value self = zxv_record("buf", stream_zeros(size), "count", zxv_number(0));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"write", "toByteArray", "getBuffer",
                                        "size",  "reset",       "toString"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], buffer_call, i, 0);
    }
    gdx_share(methods, "flush", buffer_call, -1, 0);
    gdx_share(methods, "close", buffer_call, -1, 0);
    gdx_identify(methods, STREAM_NAME ".OptimizedByteArrayOutputStream");
  }
  zxv_set_prototype(self, methods);

  return self;
}

enum { STREAM_COPY, STREAM_BYTES, STREAM_STRING, STREAM_CLOSE };

static void stream_copy(zx_value input, zx_value output, zx_value buffer) {
  for (;;) {
    zx_value count = gdx_invoke(input, "read", zxv_list(buffer));
    if (zxv_as_number(count) == -1) {
      return;
    }
    gdx_invoke(output, "write", zxv_list(buffer, zxv_number(0), count));
  }
}

/* The position of the buffer stays at the first byte. */
static zx_value stream_fill(zx_value input, zx_value output, zx_value buffer) {
  zx_value start = zxv_method0(output, "position");
  int total = 0, plain = zxv_is_array(buffer);
  if (!plain) {
    buffer = stream_zeros(u_is_undefined(buffer) ? 4096 : (int)zxv_as_number(buffer));
  }
  for (;;) {
    int count = zxv_as_number(gdx_invoke(input, "read", zxv_list(buffer)));
    if (count == -1) {
      break;
    }
    /* BufferUtils.copy ends the buffer after the bytes. */
    zxv_method1(output, "limit", zxv_number(zxv_as_number(start) + total + count));
    zxv_method3(output, "put", buffer, zxv_number(0), zxv_number(count));
    total += count;
  }
  zxv_method1(output, "position", start);
  return plain ? zxv_number(total) : zxv_undefined();
}

static zx_value stream_close(zx_value stream, zx_value args) {
  return gdx_invoke(stream, "close", zxv_array());
}

static zx_value stream_call(zx_value op, zx_value args) {
  zx_value input = u_at(args, 0), second = u_at(args, 1);
  int kind = zxv_as_number(op);
  if (kind == STREAM_CLOSE) {
    if (!file_absent(input)) {
      zxv_protect(zxv_bind(stream_close, input));
    }
    return zxv_undefined();
  }
  if (file_absent(input)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  if (kind == STREAM_COPY) {
    zx_value buffer = u_at(args, 2);
    if (u_is_object(second) && u_is_function(u_get(second, "position"))) {
      return stream_fill(input, second, buffer);
    }
    stream_copy(input, second,
                u_is_undefined(buffer)  ? stream_zeros(4096)
                : zxv_is_number(buffer) ? stream_zeros(zxv_as_number(buffer))
                                        : buffer);
    return zxv_undefined();
  }
  zx_value size =
      u_is_undefined(second) ? gdx_invoke(input, "available", zxv_array()) : second;
  FileCharset charset =
      kind == STREAM_STRING ? file_charset(u_at(args, 2)) : CHARSET_LATIN1;
  int count = zxv_as_number(size);
  zx_value held = buffer_new(zxv_null(), zxv_list(zxv_number(count > 0 ? count : 0)));
  stream_copy(input, held, stream_zeros(4096));
  if (kind == STREAM_BYTES) {
    return zxv_method0(held, "toByteArray");
  }
  static const char *const names[] = {"UTF-8",  "ISO-8859-1", "US-ASCII",
                                      "UTF-16", "UTF-16BE",   "UTF-16LE"};
  return zxv_method1(held, "toString", zxv_string(names[charset]));
}

static zx_value stream_new(zx_value context, zx_value args) {
  return gdx_identify(zxv_object(), STREAM_NAME);
}

static zx_value stream_class(void) {
  zx_value type = gdx_register(zxv_bind(stream_new, zxv_null()), STREAM_NAME,
                               GDX_DEFAULT_CTOR, NULL);
  static const char *const names[] = {"copyStream", "copyStreamToByteArray",
                                      "copyStreamToString", "closeQuietly"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(type, names[i], zxv_bind(stream_call, zxv_number(i)));
  }
  u_number(type, "DEFAULT_BUFFER_SIZE", 4096);
  u_set(type, "EMPTY_BYTES", zxv_array());
  return type;
}

/* The next byte or -1. readLine() may hold back the byte after a carriage return. */
static int little_byte(zx_value self) {
  zx_value held = u_get(self, "__held");
  if (!u_is_null(held)) {
    u_set(self, "__held", zxv_null());
    return zxv_as_number(held);
  }
  return zxv_as_number(gdx_invoke(u_get(self, "in"), "read", zxv_array()));
}

static int little_need(zx_value self) {
  int byte = little_byte(self);
  if (byte < 0) {
    file_fail("EOFException", zxv_null(), zxv_null());
  }
  return byte;
}

static void little_fill(zx_value self, zx_value into, int at, int count) {
  if (count < 0 || at < 0 || at > (int)zxv_length(into) - count) {
    file_fail("IndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  for (; count; count--, at++) {
    zxv_set(into, zxv_number(at),
            zxv_number((signed char)(unsigned char)little_need(self)));
  }
}

static zx_value little_line(zx_value self) {
  zx_value line = zxv_string("");
  int unit = little_byte(self);
  if (unit < 0) {
    return zxv_null();
  }
  while (unit >= 0 && unit != '\n') {
    if (unit == '\r') {
      unit = little_byte(self);
      if (unit != '\n' && unit != -1) {
        u_number(self, "__held", unit);
      }
      break;
    }
    line = zxv_concat(line, zxv_char(unit));
    unit = little_byte(self);
  }
  return line;
}

/* DataInput's modified UTF-8, where the length and the bytes are big-endian. */
static zx_value little_text(zx_value self) {
  int size = little_need(self) * 256;
  size += little_need(self);
  zx_value bytes = stream_zeros(size);
  little_fill(self, bytes, 0, size);
  unsigned short *units = file_units(size);
  int used = 0, at = 0;
  while (at < size) {
    int first = u_int(bytes, at) & 255, more = first < 128                     ? 0
                                               : first >= 0xc0 && first < 0xe0 ? 1
                                               : first >= 0xe0 && first < 0xf0 ? 2
                                                                               : -1;
    int value = more == 1 ? first & 31 : more == 2 ? first & 15 : first;
    at += more + 1;
    if (more < 0 || at > size) {
      break;
    }
    for (int i = more; i > 0 && more > 0; i--) {
      int next = u_int(bytes, at - i) & 255;
      more = (next & 0xc0) == 0x80 ? more : -1;
      value = value * 64 + (next & 63);
    }
    if (more < 0) {
      at = size + 1;
      break;
    }
    units[used++] = (unsigned short)value;
    if (at == size) {
      return file_take_units(units, used);
    }
  }
  zx_value text = file_take_units(units, used);
  if (size) {
    file_fail("UTFDataFormatException", zxv_null(), zxv_null());
  }
  return text;
}

enum {
  LITTLE_FULLY,
  LITTLE_SKIP,
  LITTLE_BOOLEAN,
  LITTLE_BYTE,
  LITTLE_UNSIGNED_BYTE,
  LITTLE_SHORT,
  LITTLE_UNSIGNED_SHORT,
  LITTLE_CHAR,
  LITTLE_INT,
  LITTLE_LONG,
  LITTLE_FLOAT,
  LITTLE_DOUBLE,
  LITTLE_LINE,
  LITTLE_UTF
};

static zx_value little_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  uint8_t bytes[8];
  switch (op) {
  case LITTLE_FULLY: {
    int whole = u_is_undefined(u_at(args, 1));
    if (u_is_null(first)) {
      file_fail("NullPointerException", zxv_null(), zxv_null());
    }
    little_fill(self, first, whole ? 0 : u_int(args, 1),
                whole ? (int)zxv_length(first) : u_int(args, 2));
    return zxv_undefined();
  }
  case LITTLE_SKIP: {
    int total = 0, count = u_int(args, 0);
    while (total < count) {
      int step = zxv_as_number(
          gdx_invoke(u_get(self, "in"), "skip", zxv_list(zxv_number(count - total))));
      if (step <= 0) {
        break;
      }
      total += step;
    }
    return zxv_number(total);
  }
  case LITTLE_BOOLEAN:
    return zxv_boolean(little_need(self) != 0);
  case LITTLE_BYTE:
    return zxv_number((signed char)(unsigned char)little_need(self));
  case LITTLE_UNSIGNED_BYTE:
    return zxv_number(little_need(self));
  case LITTLE_SHORT:
  case LITTLE_UNSIGNED_SHORT: {
    /* Past the end every byte reads as 255. */
    int low = little_byte(self) & 255, value = low + (little_byte(self) & 255) * 256;
    return zxv_number(op == LITTLE_SHORT && value > 32767 ? value - 65536 : value);
  }
  case LITTLE_CHAR: {
    int high = little_byte(self), low = little_byte(self);
    if (high < 0 || low < 0) {
      file_fail("EOFException", zxv_null(), zxv_null());
    }
    return zxv_number(high * 256 + low);
  }
  case LITTLE_LINE:
    return little_line(self);
  case LITTLE_UTF:
    return little_text(self);
  }
  int size = op == LITTLE_LONG || op == LITTLE_DOUBLE ? 8 : 4;
  for (int i = 0; i < size; i++) {
    bytes[i] = (uint8_t)(little_byte(self) & 255);
  }
  if (op == LITTLE_FLOAT || op == LITTLE_DOUBLE) {
    return zxv_number(ziran_unpack_float(bytes, size));
  }
  uint64_t value = 0;
  for (int i = size - 1; i >= 0; i--) {
    value = value << 8 | bytes[i];
  }
  return size == 8 ? gdx_long_value(value) : zxv_number((int32_t)(uint32_t)value);
}

/* What FilterInputStream passes on. */
static zx_value little_pass(zx_value binding, zx_value args) {
  zx_value in = u_get(u_at(binding, 0), "in");
  return zxv_call_receiver(zxv_get(in, u_at(binding, 1)), in, args);
}

static const char *little_names[] = {
    "readFully", "skipBytes",         "readBoolean", "readByte", "readUnsignedByte",
    "readShort", "readUnsignedShort", "readChar",    "readInt",  "readLong",
    "readFloat", "readDouble",        "readLine",    "readUTF"};

static zx_value little_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("in", u_at(args, 0), "__held", zxv_null());
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    for (int i = 0; i < u_count(little_names); i++) {
      gdx_share(methods, little_names[i], little_call, i, 0);
    }
    static const char *const passed[] = {"read", "skip",  "available", "markSupported",
                                         "mark", "reset", "close"};
    for (int i = 0; i < u_count(passed); i++) {
      gdx_share_with(methods, passed[i], little_pass, zxv_list(zxv_string(passed[i])));
    }
    gdx_identify(methods, LITTLE_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
