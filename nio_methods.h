#ifndef GDX_NIO_METHODS_H
#define GDX_NIO_METHODS_H
#include "nio_buffer.h"

enum {
  NIO_CAPACITY,
  NIO_POSITION,
  NIO_LIMIT,
  NIO_MARK,
  NIO_RESET,
  NIO_CLEAR,
  NIO_FLIP,
  NIO_REWIND,
  NIO_REMAINING,
  NIO_HAS_REMAINING,
  NIO_DIRECT,
  NIO_READ_ONLY,
  NIO_HAS_ARRAY,
  NIO_DUPLICATE,
  NIO_SLICE,
  NIO_COMPACT,
  NIO_ORDER,
  NIO_GET,
  NIO_PUT,
  NIO_EQUALS,
  NIO_TEXT,
  NIO_AS,
  NIO_GET_AS,
  NIO_PUT_AS
};

static const char *nio_classes[] = {"java.nio.ByteBuffer",  "java.nio.CharBuffer",
                                    "java.nio.ShortBuffer", "java.nio.IntBuffer",
                                    "java.nio.LongBuffer",  "java.nio.FloatBuffer",
                                    "java.nio.DoubleBuffer"};

static zx_value nio_new(zx_value storage, int kind, int base, int capacity,
                        zx_value little);

/* A relative transfer takes the position and moves it. */
static int nio_claim(zx_value self, int count, int write) {
  int at = nio_position(self);
  if (count > nio_limit(self) - at) {
    nio_error(write ? "BufferOverflowException" : "BufferUnderflowException",
              zxv_null());
  }
  u_number(self, "_position", at + count);
  return at;
}

static void nio_check(int at, int count, int limit) {
  if (at < 0 || count < 0 || count > limit - at) {
    nio_error("IndexOutOfBoundsException", zxv_null());
  }
}

static zx_value nio_transfer(zx_value self, zx_value args, int write) {
  int n = gdx_count(args);
  zx_value first = u_at(args, 0);
  if (n == (write ? 1 : 0) || (n == 1 && zxv_is_number(first))) {
    int at = nio_position(self);
    if (n == 1 && !write) {
      nio_check(at = u_int(args, 0), 1, nio_limit(self));
    } else if (!zxv_is_array(first) && !u_is_object(first)) {
      nio_claim(self, 1, write);
    }
    if (!write) {
      return nio_load(self, at);
    }
    if (zxv_is_number(first)) {
      nio_store(self, at, first);
      return self;
    }
  }
  if (n == 2) {
    int at = u_int(args, 0);
    nio_check(at, 1, nio_limit(self));
    nio_store(self, at, u_at(args, 1));
    return self;
  }
  if (write && u_is_function(u_get(first, "remaining"))) {
    if (zxv_equal(first, self)) {
      nio_error("IllegalArgumentException",
                zxv_string("The source buffer is this buffer"));
    }
    int count = zxv_as_number(gdx_invoke(first, "remaining", zxv_array()));
    int from = zxv_as_number(gdx_invoke(first, "position", zxv_array()));
    int at = nio_claim(self, count, 1);
    zx_value held = zxv_array();
    for (int i = 0; i < count; i++) {
      u_push(held, nio_load(first, from + i));
    }
    for (int i = 0; i < count; i++) {
      nio_store(self, at + i, u_at(held, i));
    }
    gdx_invoke(first, "position", zxv_list(zxv_number(from + count)));
    return self;
  }
  int length = zxv_length(first), from = n == 3 ? u_int(args, 1) : 0;
  int count = n == 3 ? u_int(args, 2) : length;
  nio_check(from, count, length);
  int at = nio_claim(self, count, write);
  for (int i = 0; i < count; i++) {
    if (write) {
      nio_store(self, at + i, u_at(first, from + i));
    } else {
      zxv_set(first, zxv_number(from + i), nio_load(self, at + i));
    }
  }
  return self;
}

static zx_value nio_text(zx_value self) {
  int kind = nio_kind(self), from = nio_position(self), to = nio_limit(self);
  zx_value text = zxv_string("");
  if (kind == NIO_CHAR) {
    for (int i = from; i < to; i++) {
      text = zxv_concat(text, zxv_char(u_value_number(nio_load(self, i))));
    }
    return text;
  }
  text = zxv_concat(zxv_string("java.nio.Direct"), zxv_string(nio_names[kind]));
  text = zxv_concat(text, zxv_string(kind == NIO_BYTE                    ? "Buffer"
                                     : zxv_truth(u_get(self, "_little")) ? "BufferU"
                                                                         : "BufferS"));
  const char *labels[] = {"[pos=", " lim=", " cap="};
  const char *fields[] = {"_position", "_limit", "_capacity"};
  for (int i = 0; i < 3; i++) {
    text = zxv_concat(
        text, zxv_concat(zxv_string(labels[i]), zxv_to_string(u_get(self, fields[i]))));
  }
  return zxv_concat(text, zxv_string("]"));
}

static zx_value nio_equal(zx_value self, zx_value other) {
  if (!nio_is(other) || nio_kind(self) != nio_kind(other)) {
    return zxv_boolean(0);
  }
  int a = nio_position(self), b = nio_position(other), count = nio_limit(self) - a;
  if (count != nio_limit(other) - b) {
    return zxv_boolean(0);
  }
  for (int i = 0; i < count; i++) {
    double x = zxv_as_number(nio_load(self, a + i));
    double y = zxv_as_number(nio_load(other, b + i));
    if (x != y && (x == x || y == y)) {
      return zxv_boolean(0);
    }
  }
  return zxv_boolean(1);
}

static zx_value nio_part(zx_value self, int kind, int whole) {
  int size = nio_sizes[nio_kind(self)], from = whole ? 0 : nio_position(self);
  int count = (whole ? (int)u_num(self, "_capacity") : nio_limit(self)) - from;
  /* A byte view starts in Java's network order; its other kinds keep the order. */
  zx_value little = u_get(self, "_little");
  if (kind == NIO_BYTE) {
    little = zxv_boolean(0);
  }
  zx_value part = nio_new(u_get(self, "_storage"), kind, nio_place(self, from),
                          count * size / nio_sizes[kind], little);
  if (whole) {
    u_set(part, "_limit", u_get(self, "_limit"));
    u_set(part, "_position", u_get(self, "_position"));
    u_set(part, "_mark", u_get(self, "_mark"));
  }
  return part;
}

static zx_value nio_scalar(zx_value self, zx_value args, int kind, int write) {
  int size = nio_sizes[kind], n = gdx_count(args), at = u_int(args, 0);
  if (n == (write ? 2 : 1)) {
    nio_check(at, size, nio_limit(self));
  } else {
    at = nio_claim(self, size, write);
  }
  zx_value view = nio_view(self), little = u_get(self, "_little");
  if (!write) {
    return nio_read(view, kind, nio_place(self, at), little);
  }
  nio_write(view, kind, nio_place(self, at), u_at(args, n - 1), little);
  return self;
}

static zx_value nio_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), extra = u_int(binding, 2);
  int position = nio_position(self), limit = nio_limit(self);
  if (op == NIO_PUT || op == NIO_PUT_AS || op == NIO_COMPACT) {
    nio_check_writable(self);
  }
  switch (op) {
  case NIO_CAPACITY:
    return u_get(self, "_capacity");
  case NIO_POSITION:
    if (!gdx_count(args)) {
      return zxv_number(position);
    }
    nio_set_position(self, u_int(args, 0));
    break;
  case NIO_LIMIT:
    if (!gdx_count(args)) {
      return zxv_number(limit);
    }
    nio_set_limit(self, u_int(args, 0));
    break;
  case NIO_MARK:
    u_number(self, "_mark", position);
    break;
  case NIO_RESET:
    if (u_num(self, "_mark") < 0) {
      nio_error("InvalidMarkException", zxv_null());
    }
    u_set(self, "_position", u_get(self, "_mark"));
    break;
  case NIO_CLEAR:
    u_set(self, "_limit", u_get(self, "_capacity"));
  case NIO_REWIND:
    u_number(self, "_position", 0);
    u_number(self, "_mark", -1);
    break;
  case NIO_FLIP:
    nio_flip(self);
    break;
  case NIO_REMAINING:
    return zxv_number(limit - position);
  case NIO_HAS_REMAINING:
    return zxv_boolean(position < limit);
  case NIO_DIRECT:
    return zxv_boolean(1);
  case NIO_READ_ONLY:
    return zxv_boolean(nio_read_only(self));
  case NIO_HAS_ARRAY:
    return zxv_boolean(0);
  case NIO_DUPLICATE:
    return nio_part(self, nio_kind(self), 1);
  case NIO_SLICE:
    return nio_part(self, nio_kind(self), 0);
  case NIO_COMPACT:
    for (int i = position; i < limit; i++) {
      nio_store(self, i - position, nio_load(self, i));
    }
    u_number(self, "_position", limit - position);
    u_set(self, "_limit", u_get(self, "_capacity"));
    u_number(self, "_mark", -1);
    break;
  case NIO_ORDER:
    if (!gdx_count(args)) {
      return zxv_string(zxv_truth(u_get(self, "_little")) ? "LITTLE_ENDIAN"
                                                          : "BIG_ENDIAN");
    }
    u_set(self, "_little", zxv_boolean(!u_is(u_at(args, 0), "BIG_ENDIAN")));
    break;
  case NIO_GET:
  case NIO_PUT:
    return nio_transfer(self, args, op == NIO_PUT);
  case NIO_EQUALS:
    return nio_equal(self, u_at(args, 0));
  case NIO_TEXT:
    return nio_text(self);
  case NIO_AS:
    return nio_part(self, extra, 0);
  case NIO_GET_AS:
  case NIO_PUT_AS:
    return nio_scalar(self, args, extra, op == NIO_PUT_AS);
  }
  return self;
}

static zx_value nio_new(zx_value storage, int kind, int base, int capacity,
                        zx_value little) {
  zx_value self = zxv_record("_storage", storage, "_kind", zxv_number(kind), "_base",
                             zxv_number(base), "_capacity", zxv_number(capacity));
  u_set(self, "_little", little);
  u_number(self, "_position", 0);
  u_number(self, "_limit", capacity);
  u_number(self, "_mark", -1);
  const char *names[] = {
      "capacity", "position",  "limit",     "mark",         "reset",    "clear",
      "flip",     "rewind",    "remaining", "hasRemaining", "isDirect", "isReadOnly",
      "hasArray", "duplicate", "slice",     "compact",      "order",    "get",
      "put",      "equals",    "toString"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(nio_method, self, i, 0));
  }
  if (kind == NIO_BYTE) {
    const char *views[] = {"",
                           "asCharBuffer",
                           "asShortBuffer",
                           "asIntBuffer",
                           "asLongBuffer",
                           "asFloatBuffer",
                           "asDoubleBuffer"};
    const char *reads[] = {"",        "getChar",  "getShort", "getInt",
                           "getLong", "getFloat", "getDouble"};
    const char *writes[] = {"",        "putChar",  "putShort", "putInt",
                            "putLong", "putFloat", "putDouble"};
    for (int i = NIO_CHAR; i < NIO_KINDS; i++) {
      u_set(self, views[i], u_bind(nio_method, self, NIO_AS, i));
      u_set(self, reads[i], u_bind(nio_method, self, NIO_GET_AS, i));
      u_set(self, writes[i], u_bind(nio_method, self, NIO_PUT_AS, i));
    }
  }
  gdx_implement(self, "java.nio.Buffer");
  return gdx_identify(self, nio_classes[kind]);
}
#endif
