#ifndef GDX_DATA_STREAMS_H
#define GDX_DATA_STREAMS_H
#include "long_value.h"
#include "stream_utils.h"

/* DataInput, DataOutput and DataBuffer from libGDX 1.14.2 (Apache-2.0), with what they
 * inherit from java.io, and the checksum of its LZMA classes. */
#define DATA_NAME "com.badlogic.gdx.utils.Data"
#define CRC_NAME "com.badlogic.gdx.utils.compression.CRC"

/* A big-endian whole number. A long beyond 2^53 is rounded. */
static double data_whole(zx_value self, int size) {
  double value = 0;
  int negative = 0;
  for (int i = 0; i < size; i++) {
    int byte = little_need(self);
    negative = i ? negative : byte > 127;
    value = value * 256 + (negative ? 255 - byte : byte);
  }
  return negative ? -value - 1 : value;
}

static int data_signed(zx_value self) {
  return (signed char)(unsigned char)little_need(self);
}

/* Seven bits in each byte, the lowest first. */
static int data_packed(zx_value self, int positive) {
  uint32_t result = 0;
  for (int shift = 0; shift < 35; shift += 7) {
    int byte = data_signed(self);
    result |= (uint32_t)(byte & 127) << shift;
    if (byte >= 0) {
      break;
    }
  }
  return (int)(positive ? result : (result >> 1) ^ (0u - (result & 1)));
}

static zx_value data_text(zx_value self) {
  int count = data_packed(self, 1);
  if (!count) {
    return zxv_null();
  }
  if (--count < 0) {
    file_fail("StringIndexOutOfBoundsException",
              zxv_concat(zxv_string("offset 0, count "),
                         zxv_concat(zxv_to_string(zxv_number(count)),
                                    zxv_string(", length 32"))),
              zxv_null());
  }
  zx_value text = zxv_array();
  for (int i = 0; i < count; i++) {
    int first = little_need(self), kind = first >> 4, unit = 0;
    if (kind < 8) {
      unit = first;
    } else if (kind == 12 || kind == 13) {
      unit = (first & 31) << 6;
      unit |= little_need(self) & 63;
    } else if (kind == 14) {
      unit = (first & 15) << 12;
      unit |= (little_need(self) & 63) << 6;
      unit |= little_need(self) & 63;
    }
    u_push(text, zxv_number(unit));
  }
  unsigned short *units = file_units(count);
  for (int i = 0; i < count; i++) {
    units[i] = (unsigned short)u_int(text, i);
  }
  return file_take_units(units, count);
}

static zx_value data_read(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  uint8_t bytes[8];
  int op = u_int(binding, 1), size = 4;
  switch (op) {
  case LITTLE_SHORT:
    return zxv_number(data_whole(self, 2));
  case LITTLE_UNSIGNED_SHORT:
  case LITTLE_CHAR: {
    int high = little_need(self);
    return zxv_number(high * 256 + little_need(self));
  }
  case LITTLE_INT:
    return zxv_number(u_is_undefined(u_at(args, 0))
                          ? data_whole(self, 4)
                          : data_packed(self, zxv_truth(u_at(args, 0))));
  case LITTLE_LONG: {
    uint64_t high = (uint32_t)(int32_t)data_whole(self, 4);
    return gdx_long_value(high << 32 | (uint32_t)(int32_t)data_whole(self, 4));
  }
  case LITTLE_DOUBLE:
    size = 8;
  case LITTLE_FLOAT:
    for (int i = size - 1; i >= 0; i--) {
      bytes[i] = (uint8_t)little_need(self);
    }
    return zxv_number(ziran_unpack_float(bytes, size));
  case LITTLE_UTF + 1:
    return data_text(self);
  }
  return little_call(binding, args);
}

static zx_value data_input_new(zx_value context, zx_value args) {
  zx_value self = little_new(context, args);
  zx_value methods;
  if (gdx_class(self, "data_input", 0, &methods)) {
    for (int i = 0; i < u_count(little_names); i++) {
      gdx_share(methods, little_names[i], data_read, i, 0);
    }
    gdx_share(methods, "readString", data_read, LITTLE_UTF + 1, 0);
    gdx_identify(methods, DATA_NAME "Input");
  }

  return self;
}

enum {
  DATA_WRITE,
  DATA_BYTE,
  DATA_BOOLEAN,
  DATA_SHORT,
  DATA_CHAR,
  DATA_INT,
  DATA_LONG,
  DATA_FLOAT,
  DATA_DOUBLE,
  DATA_CHARS,
  DATA_BYTES,
  DATA_UTF,
  DATA_STRING,
  DATA_SIZE,
  DATA_FLUSH,
  DATA_CLOSE
};

static void data_emit(zx_value self, zx_value bytes, zx_value offset, zx_value count) {
  gdx_invoke(u_get(self, "out"), "write", zxv_list(bytes, offset, count));
  u_number(self, "written", u_num(self, "written") + zxv_as_number(count));
}

static void data_push(zx_value bytes, int value) {
  u_push(bytes, zxv_number((signed char)(unsigned char)(value & 255)));
}

/* Text in UTF-8, where a surrogate is a character of its own. */
static void data_push_text(zx_value bytes, zx_value text, int zero) {
  for (int i = 0, n = zxv_length(text); i < n; i++) {
    int unit = zxv_char_code(text, i);
    if (unit < 128 && (unit || !zero)) {
      data_push(bytes, unit);
      continue;
    }
    if (unit > 0x7ff) {
      data_push(bytes, 0xe0 | (unit >> 12));
      data_push(bytes, 0x80 | ((unit >> 6) & 63));
    } else {
      data_push(bytes, 0xc0 | (unit >> 6));
    }
    data_push(bytes, 0x80 | (unit & 63));
  }
}

static int data_pack(zx_value bytes, int value, int positive) {
  uint32_t rest = (uint32_t)value;
  int count = 1;
  if (!positive) {
    rest = (rest << 1) ^ (value < 0 ? 0xffffffffu : 0);
  }
  for (; rest >> 7; rest >>= 7, count++) {
    data_push(bytes, (int)(rest & 127) | 128);
  }
  data_push(bytes, (int)rest);
  return count;
}

static void data_push_float(zx_value bytes, double value, int size) {
  uint8_t packed[8];
  ziran_pack_float(packed, size == 4 ? (float)value : value, size);
  while (size--) {
    data_push(bytes, packed[size]);
  }
}

static zx_value data_write(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), bytes = zxv_array(),
           result = zxv_undefined();
  int op = u_int(binding, 1), text = op >= DATA_CHARS && op <= DATA_UTF;
  if (text && u_is_null(first)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  switch (op) {
  case DATA_WRITE:
    if (!zxv_is_number(first)) {
      int whole = u_is_undefined(u_at(args, 1));
      data_emit(self, first, whole ? zxv_number(0) : u_at(args, 1),
                whole ? zxv_number(zxv_length(first)) : u_at(args, 2));
      return result;
    }
  case DATA_BYTE:
    data_push(bytes, gdx_i32(zxv_as_number(first)));
    break;
  case DATA_BOOLEAN:
    data_push(bytes, zxv_truth(first));
    break;
  case DATA_SHORT:
  case DATA_CHAR: {
    int value = zxv_is_string(first) ? (int)zxv_char_code(first, 0)
                                     : gdx_i32(zxv_as_number(first));
    data_push(bytes, value >> 8);
    data_push(bytes, value);
    break;
  }
  case DATA_INT: {
    int value = gdx_i32(zxv_as_number(first));
    if (!u_is_undefined(u_at(args, 1))) {
      result = zxv_number(data_pack(bytes, value, zxv_truth(u_at(args, 1))));
      break;
    }
    for (int shift = 24; shift >= 0; shift -= 8) {
      data_push(bytes, value >> shift);
    }
    break;
  }
  case DATA_LONG: {
    uint64_t bits = gdx_long_bits(first);
    for (int shift = 56; shift >= 0; shift -= 8) {
      data_push(bytes, (int)(uint8_t)(bits >> shift));
    }
    break;
  }
  case DATA_FLOAT:
  case DATA_DOUBLE:
    data_push_float(bytes, zxv_as_number(first), op == DATA_FLOAT ? 4 : 8);
    break;
  case DATA_CHARS:
  case DATA_BYTES:
    for (int i = 0, n = zxv_length(first); i < n; i++) {
      int unit = zxv_char_code(first, i);
      if (op == DATA_CHARS) {
        data_push(bytes, unit >> 8);
      }
      data_push(bytes, unit);
    }
    break;
  case DATA_UTF: {
    zx_value body = zxv_array();
    data_push_text(body, first, 1);
    int size = zxv_length(body);
    if (size > 65535) {
      file_fail("UTFDataFormatException", zxv_null(), zxv_null());
    }
    data_push(bytes, size >> 8);
    data_push(bytes, size);
    for (int i = 0; i < size; i++) {
      u_push(bytes, u_at(body, i));
    }
    break;
  }
  case DATA_STRING:
    if (u_is_null(first)) {
      data_push(bytes, 0);
    } else {
      data_pack(bytes, (int)zxv_length(first) + 1, 1);
      data_push_text(bytes, first, 0);
    }
    break;
  case DATA_SIZE:
    return u_get(self, "written");
  case DATA_FLUSH:
    return gdx_invoke(u_get(self, "out"), "flush", bytes);
  case DATA_CLOSE:
    if (!zxv_truth(u_get(self, "closed"))) {
      u_set(self, "closed", zxv_boolean(1));
      gdx_invoke(u_get(self, "out"), "flush", bytes);
      gdx_invoke(u_get(self, "out"), "close", bytes);
    }
    return result;
  }
  /* Written one by one upstream, which shows in the size of a DataBuffer. */
  int count = zxv_length(bytes),
      step = op == DATA_STRING || !u_is_undefined(result) ? 1 : count;
  for (int i = 0; i < count; i += step) {
    data_emit(self, bytes, zxv_number(i), zxv_number(step));
  }
  return result;
}

static zx_value data_output_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("out", u_at(args, 0), "written", zxv_number(0));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "write",       "writeByte",  "writeBoolean", "writeShort",
        "writeChar",   "writeInt",   "writeLong",    "writeFloat",
        "writeDouble", "writeChars", "writeBytes",   "writeUTF",
        "writeString", "size",       "flush",        "close"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], data_write, i, 0);
    }
    gdx_identify(methods, DATA_NAME "Output");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value data_buffer_new(zx_value context, zx_value args) {
  zx_value size = u_at(args, 0),
           bytes = buffer_new(context,
                              zxv_list(u_is_undefined(size) ? zxv_number(32) : size)),
           self = data_output_new(context, zxv_list(bytes));
  u_set(self, "getBuffer", u_get(bytes, "getBuffer"));
  u_set(self, "toArray", u_get(bytes, "toByteArray"));
  return gdx_identify(self, DATA_NAME "Buffer");
}

static uint32_t crc_step(uint32_t value, int byte) {
  uint32_t row = (value ^ (uint32_t)byte) & 255;
  for (int bit = 0; bit < 8; bit++) {
    row = row & 1 ? (row >> 1) ^ 0xedb88320u : row >> 1;
  }
  return row ^ (value >> 8);
}

enum { CRC_INIT, CRC_UPDATE, CRC_BYTE, CRC_DIGEST };

static zx_value crc_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), data = u_at(args, 0);
  uint32_t value = (uint32_t)gdx_i32(u_num(self, "_value"));
  int op = u_int(binding, 1);
  if (op == CRC_DIGEST) {
    return zxv_number((int32_t)~value);
  }
  if (op == CRC_INIT) {
    value = 0xffffffffu;
  } else if (op == CRC_BYTE) {
    value = crc_step(value, gdx_i32(zxv_as_number(data)));
  } else {
    int whole = u_is_undefined(u_at(args, 1)), offset = whole ? 0 : u_int(args, 1),
        count = whole ? (int)zxv_length(data) : u_int(args, 2);
    for (int i = 0; i < count; i++) {
      if (offset + i < 0 || offset + i >= (int)zxv_length(data)) {
        u_number(self, "_value", (int32_t)value);
        file_fail("ArrayIndexOutOfBoundsException", zxv_null(), zxv_null());
      }
      value = crc_step(value, u_int(data, offset + i));
    }
  }
  u_number(self, "_value", (int32_t)value);
  return zxv_undefined();
}

static zx_value crc_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("_value", zxv_number(-1));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"Init", "Update", "UpdateByte", "GetDigest"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], crc_call, i, 0);
    }
    gdx_identify(methods, CRC_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value crc_class(void) {
  zx_value type = gdx_register(zxv_bind(crc_new, zxv_null()), CRC_NAME,
                               GDX_DEFAULT_CTOR, NULL),
           table = zxv_array();
  for (int i = 0; i < 256; i++) {
    u_push(table, zxv_number((int32_t)crc_step(0, i)));
  }
  u_set(type, "Table", table);
  return type;
}
#endif
