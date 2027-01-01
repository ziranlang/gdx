#ifndef GDX_NIO_BUFFER_H
#define GDX_NIO_BUFFER_H
#include "long_value.h"
#include "type_registry.h"

/* The java.nio buffers. Direct ones, which libGDX hands to its graphics driver, share
 * the bytes of one allocation; heap buffers share an array of the program. Each view
 * has its own position, limit, mark and order. */
enum {
  NIO_BYTE,
  NIO_CHAR,
  NIO_SHORT,
  NIO_INT,
  NIO_LONG,
  NIO_FLOAT,
  NIO_DOUBLE,
  NIO_KINDS,
  NIO_HEAP = 8 /* Added to the kind of a buffer on an array. */
};

static const int nio_sizes[] = {1, 2, 2, 4, 8, 4, 8};
static const char *nio_names[] = {"Byte", "Char",  "Short", "Int",
                                  "Long", "Float", "Double"};

static void nio_error(const char *name, zx_value message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message));
}

static int nio_is(zx_value value) {
  return u_is_object(value) && !u_is_undefined(u_get(value, "_storage"));
}

static int nio_kind(zx_value self) {
  return (int)u_num(self, "_kind") & (NIO_HEAP - 1);
}

static int nio_heap(zx_value self) {
  return (int)u_num(self, "_kind") & NIO_HEAP;
}

static zx_value nio_read(zx_value view, int kind, int at, zx_value little) {
  zx_value offset = zxv_number(at);
  switch (kind) {
  case NIO_BYTE:
    return zxv_method1(view, "getInt8", offset);
  case NIO_CHAR:
    return zxv_method2(view, "getUint16", offset, little);
  case NIO_SHORT:
    return zxv_method2(view, "getInt16", offset, little);
  case NIO_INT:
    return zxv_method2(view, "getInt32", offset, little);
  case NIO_FLOAT:
    return zxv_method2(view, "getFloat32", offset, little);
  case NIO_DOUBLE:
    return zxv_method2(view, "getFloat64", offset, little);
  }
  int swap = zxv_truth(little) ? 4 : 0;
  double high =
      zxv_as_number(zxv_method2(view, "getInt32", zxv_number(at + swap), little));
  double low =
      zxv_as_number(zxv_method2(view, "getUint32", zxv_number(at + 4 - swap), little));
  return zxv_number((double)gdx_long(high * 4294967296.0 + low));
}

static void nio_write(zx_value view, int kind, int at, zx_value value,
                      zx_value little) {
  zx_value offset = zxv_number(at);
  switch (kind) {
  case NIO_BYTE:
    zxv_method2(view, "setInt8", offset, value);
    return;
  case NIO_CHAR:
  case NIO_SHORT:
    zxv_method3(view, "setInt16", offset, value, little);
    return;
  case NIO_INT:
    zxv_method3(view, "setInt32", offset, value, little);
    return;
  case NIO_FLOAT:
    zxv_method3(view, "setFloat32", offset, value, little);
    return;
  case NIO_DOUBLE:
    zxv_method3(view, "setFloat64", offset, value, little);
    return;
  }
  double number = (double)gdx_long(u_value_number(value));
  double high = floor(number / 4294967296.0);
  int swap = zxv_truth(little) ? 4 : 0;
  zxv_method3(view, "setInt32", zxv_number(at + swap), zxv_number(high), little);
  zxv_method3(view, "setUint32", zxv_number(at + 4 - swap),
              zxv_number(number - high * 4294967296.0), little);
}

static int nio_place(zx_value self, int index) {
  return (int)u_num(self, "_base") + index * nio_sizes[nio_kind(self)];
}

static zx_value nio_view(zx_value self) {
  return u_get(u_get(self, "_storage"), "view");
}

/* The value of KIND at a byte place. Other kinds than bytes in an array of bytes are
 * put together in the eight bytes of the view. */
static zx_value nio_fetch(zx_value self, int kind, int place) {
  zx_value view = nio_view(self), little = u_get(self, "_little");
  if (!nio_heap(self)) {
    return nio_read(view, kind, place, little);
  }
  zx_value items = u_get(u_get(self, "_storage"), "items");
  int size = (int)u_num(u_get(self, "_storage"), "size");
  if (size > 1 || kind == NIO_BYTE) {
    return u_at(items, place / size);
  }
  for (int i = 0; i < nio_sizes[kind]; i++) {
    nio_write(view, NIO_BYTE, i, u_at(items, place + i), little);
  }
  return nio_read(view, kind, 0, little);
}

static void nio_keep(zx_value self, int kind, int place, zx_value value) {
  zx_value view = nio_view(self), little = u_get(self, "_little");
  if (!nio_heap(self)) {
    nio_write(view, kind, place, value, little);
    return;
  }
  zx_value items = u_get(u_get(self, "_storage"), "items");
  int size = (int)u_num(u_get(self, "_storage"), "size");
  if (size > 1 || kind == NIO_BYTE) {
    zxv_set(items, zxv_number(place / size), value);
    return;
  }
  nio_write(view, kind, 0, value, little);
  for (int i = 0; i < nio_sizes[kind]; i++) {
    zxv_set(items, zxv_number(place + i), nio_read(view, NIO_BYTE, i, little));
  }
}

/* Elements without a bounds check. A buffer of the program answers for itself. */
static zx_value nio_load(zx_value self, int index) {
  if (!nio_is(self)) {
    return gdx_invoke(self, "get", zxv_list(zxv_number(index)));
  }
  return nio_fetch(self, nio_kind(self), nio_place(self, index));
}

static int nio_read_only(zx_value self) {
  return zxv_truth(u_get(u_get(self, "_storage"), "readOnly")) ||
         zxv_truth(u_get(self, "_readOnly"));
}

static void nio_check_writable(zx_value self) {
  if (nio_read_only(self)) {
    nio_error("ReadOnlyBufferException", zxv_null());
  }
}

static void nio_store(zx_value self, int index, zx_value value) {
  nio_check_writable(self);
  nio_keep(self, nio_kind(self), nio_place(self, index), value);
}

static int nio_limit(zx_value self) {
  return (int)u_num(self, "_limit");
}

static int nio_position(zx_value self) {
  return (int)u_num(self, "_position");
}

static zx_value nio_range_text(const char *text, int a, const char *sign, int b) {
  zx_value left = zxv_concat(zxv_string(text), zxv_to_string(zxv_number(a)));
  zx_value right = zxv_concat(zxv_string(sign), zxv_to_string(zxv_number(b)));
  return zxv_concat(zxv_concat(left, right), zxv_string(")"));
}

static void nio_set_limit(zx_value self, int value) {
  int capacity = u_num(self, "_capacity");
  if (value < 0 || value > capacity) {
    nio_error("IllegalArgumentException",
              value < 0
                  ? nio_range_text("newLimit < 0: (", value, " < ", 0)
                  : nio_range_text("newLimit > capacity: (", value, " > ", capacity));
  }
  u_number(self, "_limit", value);
  if (nio_position(self) > value) {
    u_number(self, "_position", value);
  }
  if (u_num(self, "_mark") > value) {
    u_number(self, "_mark", -1);
  }
}

static void nio_set_position(zx_value self, int value) {
  int limit = nio_limit(self);
  if (value < 0 || value > limit) {
    nio_error("IllegalArgumentException",
              value < 0
                  ? nio_range_text("newPosition < 0: (", value, " < ", 0)
                  : nio_range_text("newPosition > limit: (", value, " > ", limit));
  }
  if (u_num(self, "_mark") > value) {
    u_number(self, "_mark", -1);
  }
  u_number(self, "_position", value);
}

/* Give the bytes below the position back to the reader. */
static void nio_flip(zx_value self) {
  u_number(self, "_limit", nio_position(self));
  u_number(self, "_position", 0);
  u_number(self, "_mark", -1);
}

/* COUNT items of SOURCE, encoded as KIND, from a byte place in the allocation. The
 * original writes past a short buffer; here the storage ends at the capacity. */
static void nio_copy(zx_value source, int from, zx_value target, int byte, int count,
                     int kind) {
  nio_check_writable(target);
  int size = nio_sizes[kind], base = u_num(target, "_base");
  int room = (int)u_num(target, "_capacity") * nio_sizes[nio_kind(target)];
  if (from < 0 || count < 0 || byte < 0 || count > (int)zxv_length(source) - from ||
      count * size > room - byte) {
    nio_error("IndexOutOfBoundsException", zxv_string("Invalid copy range"));
  }
  zx_value view = nio_view(target), little = zxv_boolean(1);
  for (int i = 0; i < count; i++) {
    nio_write(view, kind, base + byte + i * size, u_at(source, from + i), little);
  }
}
#endif
