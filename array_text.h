#ifndef GDX_ARRAY_TEXT_H
#define GDX_ARRAY_TEXT_H
#include "number_text.h"
#include <stdlib.h>

/* UTF-16 code-unit storage and libGDX CharArray ranges. String construction,
 * searching, slicing and movement use the shared portable text/array core. */
static zx_value char_array_string(zx_value self, int begin, int end,
                                  zx_value separator) {
  if (end <= begin) {
    return zxv_string("");
  }
  zx_value items = u_get(self, "items");
  const unsigned count = (unsigned)(end - begin);
  unsigned width = 0;
  if (count > 1 && !u_is_undefined(separator)) {
    separator = zxv_to_string(separator);
    width = zxv_length(separator);
  }
  if (count > 1 && width > (2147483647u - count) / (count - 1)) {
    array_error("OutOfMemoryError", "character result too large");
  }
  const unsigned length = count + (count - 1) * width;
  unsigned short *units = malloc(length * sizeof *units);
  if (!units) {
    array_error("OutOfMemoryError", "character result too large");
  }
  /* Separators may split a surrogate pair. Preserve every UTF-16 unit. */
  unsigned at = 0;
  for (int i = begin; i < end; i++) {
    if (width && i != begin) {
      at += zxv_unit_data(separator, units + at, width);
    }
    units[at++] = (unsigned short)u_at_number(items, i);
  }
  zx_value result = zxv_units_from(units, at);
  free(units);
  return result;
}

static zx_value char_array_wrap(zx_value binding, zx_value args) {
  zx_value input = u_at(args, 0);
  zx_value self = new_primitive_array(zxv_number(A_CHAR), zxv_list(zxv_number(0)));
  u_set(self, "items", input);
  u_number(self, "size",
           u_is_undefined(u_at(args, 1)) ? zxv_length(input) : u_at_number(args, 1));
  return self;
}

static zx_value char_num_chars(zx_value context, zx_value args) {
  int64_t n = (int64_t)gdx_long_bits(u_at(args, 0));
  int radix = u_int(args, 1), digits = n < 0 ? 2 : 1;
  if (!radix) {
    array_error("ArithmeticException", "/ by zero");
  }
  if (n && (radix == 1 || radix == -1)) {
    array_error("IllegalArgumentException", "invalid radix");
  }
  while ((n /= radix) != 0) {
    digits++;
  }
  return zxv_number(digits);
}

static zx_value char_append_integer(zx_value self, zx_value args) {
  int64_t n = (int64_t)gdx_long_bits(u_at(args, 0));
  int width = u_int(args, 1);
  if (n == -2147483648LL) {
    return zxv_method1(self, "append", zxv_string("-2147483648"));
  }
  if (n < 0) {
    zxv_method1(self, "append", zxv_number(45));
    n = (int64_t)(0 - (uint64_t)n);
  }
  zx_value digits = zxv_to_string(gdx_long_value((uint64_t)n));
  zx_value prefix = array_arg_count(args) > 2 ? u_at(args, 2) : zxv_number(48);
  for (int i = zxv_length(digits); i < width; i++) {
    zxv_method1(self, "append", prefix);
  }
  return zxv_method1(self, "append", digits);
}

static void char_append_element(zx_value self, zx_value value) {
  if (u_is_object(value)) {
    value = zxv_method0(value, "toString");
  }
  zxv_method1(self, "append", zxv_to_string(value));
}

static zx_value char_join(zx_value self, zx_value args, int separated) {
  zx_value source = u_at(args, 0), sep = separated ? u_at(args, 1) : zxv_null();
  if (!separated &&
      (array_arg_count(args) != 1 ||
       (!u_is_null(source) && !zxv_is_array(source) &&
        (!u_is_object(source) || (u_is_undefined(u_get(source, "hasNext")) &&
                                  u_is_undefined(u_get(source, "iterator"))))))) {
    source = args;
  }
  if (u_is_null(source)) {
    if (separated) {
      array_error("NullPointerException", "null source");
    }
    return self;
  }
  if (zxv_is_array(source)) {
    for (int i = 0; i < zxv_length(source); i++) {
      if (i && !u_is_null(sep)) {
        zxv_method1(self, "append", sep);
      }
      char_append_element(self, u_at(source, i));
    }
  } else {
    zx_value it = u_is_undefined(u_get(source, "hasNext"))
                      ? zxv_method0(source, "iterator")
                      : source;
    while (zxv_truth(zxv_method0(it, "hasNext"))) {
      char_append_element(self, zxv_method0(it, "next"));
      if (separated && zxv_truth(zxv_method0(it, "hasNext")) && !u_is_null(sep)) {
        zxv_method1(self, "append", sep);
      }
    }
  }
  return self;
}

/* CharArray compares a UTF-16 unit to the upper and lower form of the
 * query, without expanding sharp s or composing adjacent surrogate units. */
static int char_matches(int stored, int query) {
  zx_value upper = zxv_method0(zxv_char(query), "toUpperCase");
  if (zxv_length(upper) != 1) {
    if ((query >= 0x1f80 && query <= 0x1faf && !(query & 8)) || query == 0x1fb3 ||
        query == 0x1fc3 || query == 0x1ff3) {
      query += 8;
    }
    upper = zxv_char(query);
  }
  return stored == zxv_char_code(upper, 0) ||
         stored == zxv_char_code(zxv_method0(upper, "toLowerCase"), 0);
}

static zx_value char_find_folded(zx_value self, zx_value args, int op) {
  zx_value needle = u_at(args, 0), items = u_get(self, "items");
  int size = u_num(self, "size"), start = op == 26 ? u_int(args, 1) : 0,
      exact = op == 28;
  if (u_is_null(needle)) {
    if (exact) {
      return zxv_boolean(0);
    }
    array_error("NullPointerException", "null search string");
  }
  if (exact && zxv_equal(needle, self)) {
    return zxv_boolean(1);
  }
  int text = zxv_is_string(needle),
      length = text ? zxv_length(needle) : u_num(needle, "size");
  if (exact && size != length) {
    return zxv_boolean(0);
  }
  if (start < 0) {
    start = 0;
  }
  if (!length && start > size) {
    start = size;
  }
  for (int i = start; i <= size - length; i++) {
    int j = 0;
    for (; j < length; j++) {
      int ch = text ? zxv_char_code(needle, j) : u_at_number(u_get(needle, "items"), j);
      if (!char_matches(u_at_number(items, i + j), ch)) {
        break;
      }
    }
    if (j == length) {
      return op == 26 ? zxv_number(i) : zxv_boolean(1);
    }
  }
  return op == 26 ? zxv_number(-1) : zxv_boolean(0);
}

static zx_value char_text_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), items = u_get(self, "items");
  int op = u_int(binding, 1), size = u_num(self, "size");
  if (op == 22 && zxv_is_number(first) && zxv_is_number(u_at(args, 1))) {
    return char_append_integer(self, args);
  }
  if (op == 22 && zxv_is_number(first) && !char_unit(first)) {
    first = char_numeric_text(first);
  }
  int index = op == 22 && !zxv_is_number(first) ? 0 : u_value_number(first);
  if (zxv_is_string(first)) {
    first = zxv_to_string(first);
  }
  if (op == 0) {
    return zxv_number(size);
  }
  if (op == 1) {
    return zxv_number(zxv_length(items));
  }
  if (op == 2) {
    /* charAt() reads the storage, which can be longer than the text. */
    if (index < 0 || index >= zxv_length(items)) {
      gdx_no_item(index, zxv_length(items));
    }
    return u_at(items, index);
  }
  if (op == 3 || op == 6) {
    zx_value text = char_array_string(self, 0, size, op == 3 ? first : zxv_undefined());
    if (op == 6) {
      u_number(self, "size", 0);
    }
    return text;
  }
  if (op == 4 || op == 5 || op == 7 || op == 21) {
    int end = u_is_undefined(u_at(args, 1)) ? size : u_at_number(args, 1);
    if (op == 7 && u_is_undefined(first)) {
      index = 0;
    }
    if (op == 21 && array_arg_count(args) <= 1) {
      zx_value target = first;
      if (u_is_null(target) || u_is_undefined(target) || zxv_length(target) < size) {
        target = zxv_method2(items, "slice", zxv_number(0), zxv_number(size));
      } else {
        for (int i = 0; i < size; i++) {
          zxv_set(target, zxv_number(i), u_at(items, i));
        }
      }
      return target;
    }
    gdx_check_range(index, end, size);
    if (op == 21) {
      zx_value target = u_at(args, 2);
      int offset = u_at_number(args, 3);
      if (offset < 0 || offset + end - index > zxv_length(target)) {
        array_error("IndexOutOfBoundsException", "invalid target range");
      }
      for (int i = index; i < end; i++) {
        zxv_set(target, zxv_number(offset + i - index), u_at(items, i));
      }
      return zxv_undefined();
    }
    return op == 7 ? zxv_method2(items, "slice", zxv_number(index), zxv_number(end))
                   : char_array_string(self, index, end, zxv_undefined());
  }
  if (op >= 8 && op <= 12) {
    zx_value text = char_array_string(self, 0, size, zxv_undefined());
    if (zxv_is_number(first)) {
      int start = u_is_undefined(u_at(args, 1)) ? (op == 12 ? size - 1 : 0)
                                                : u_at_number(args, 1);
      int result = -1;
      if (op == 12) {
        if (start >= size) {
          start = size - 1;
        }
        for (int i = start; i >= 0; i--) {
          if (u_at_number(items, i) == index) {
            result = i;
            break;
          }
        }
      } else {
        if (start < 0) {
          start = 0;
        }
        for (int i = start; i < size; i++) {
          if (u_at_number(items, i) == index) {
            result = i;
            break;
          }
        }
      }
      return op == 10 ? zxv_boolean(result >= 0) : zxv_number(result);
    }
    if (u_is_null(first)) {
      array_error("NullPointerException", "null search string");
    }
    if (op == 8) {
      return zxv_method1(text, "startsWith", first);
    }
    if (op == 9) {
      return zxv_method1(text, "endsWith", first);
    }
    zx_value position = u_at(args, 1);
    zx_value result;
    if (op == 12) {
      result = u_is_undefined(position)
                   ? zxv_method1(text, "lastIndexOf", first)
                   : zxv_method2(text, "lastIndexOf", first, position);
    } else {
      result = u_is_undefined(position) ? zxv_method1(text, "indexOf", first)
                                        : zxv_method2(text, "indexOf", first, position);
    }
    return op == 10 ? zxv_boolean(zxv_as_number(result) >= 0) : result;
  }
  if (op == 13) {
    if (index < 0 || index >= zxv_length(items)) {
      gdx_no_item(index, zxv_length(items));
    }
    zxv_set(items, zxv_number(index), array_number(A_CHAR, u_at_number(args, 1)));
    return self;
  }
  if (op == 14) {
    if (index < 0) {
      gdx_raise("IndexOutOfBoundsException", "length: #", index, 0, 0);
    }
    items = array_reserve(self, index, 1.75f);
    zxv_method3(items, "fill", zxv_number(0), zxv_number(size), zxv_number(index));
    u_number(self, "size", index);
    return self;
  }
  if (op == 15) {
    int begin = 0, end = size;
    while (begin < end && u_at_number(items, begin) <= 32) {
      begin++;
    }
    while (begin < end && u_at_number(items, end - 1) <= 32) {
      end--;
    }
    zxv_method3(items, "copyWithin", zxv_number(0), zxv_number(begin), zxv_number(end));
    u_number(self, "size", end - begin);
    return self;
  }
  if (op == 16) {
    if (zxv_length(items) > size) {
      array_resize(self, size);
    }
    return zxv_undefined();
  }
  if (op == 17 || op == 18) {
    int end = op == 18 ? index + 1 : u_at_number(args, 1);
    if (op == 18) {
      gdx_check_place(index, size);
      gdx_need_last(index, size);
    }
    gdx_check_range(index, end, size);
    zxv_method3(items, "copyWithin", zxv_number(index), zxv_number(end),
                zxv_number(size));
    u_number(self, "size", size - end + index);
    return self;
  }
  if (op == 19 || op == 20) {
    if (u_is_null(first)) {
      return zxv_boolean(0);
    }
    if (op == 20) {
      return zxv_boolean(
          zxv_equal(char_array_string(self, 0, size, zxv_undefined()), first));
    }
    if (!u_is_object(first) || u_num(first, "__gdxArrayKind") != A_CHAR ||
        u_num(first, "size") != size) {
      return zxv_boolean(0);
    }
    for (int i = 0; i < size; i++) {
      if (!zxv_equal(u_at(items, i), u_at(u_get(first, "items"), i))) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  }
  if (op >= 29) {
    return char_join(self, args, op == 30);
  }
  if (op >= 26) {
    return char_find_folded(self, args, op);
  }
  if (op == 22) {
    if (array_arg_count(args) == 2) {
      if (size) {
        zxv_method1(self, "append", u_at(args, 1));
      }
      return zxv_method1(self, "append", first);
    }
    zx_value input = first;
    int own_array = u_is_object(first) &&
                    zxv_equal(u_get(first, "__gdxArrayKind"), zxv_number(A_CHAR));
    if (own_array) {
      input = u_get(first, "items");
    }
    if (!zxv_is_array(input)) {
      zx_value text = zxv_is_number(first) ? zxv_char((unsigned)index)
                      : u_is_object(first)
                          ? zxv_to_string(zxv_method0(first, "toString"))
                          : zxv_to_string(first);
      input = text;
    }
    int begin = 0, end = zxv_length(input);
    if (own_array) {
      end = u_num(first, "size");
    }
    if (!u_is_null(first) && !u_is_undefined(u_at(args, 1))) {
      begin = u_at_number(args, 1);
      end = u_at_number(args, 2);
      if (zxv_is_array(first)) {
        end += begin;
      }
      int length = own_array ? (int)u_num(first, "size") : (int)zxv_length(input);
      int raw = zxv_is_array(first);
      if (begin < 0 || begin > length) {
        gdx_raise("IndexOutOfBoundsException", raw ? "Invalid start: #" : NULL, begin,
                  0, 0);
      }
      if (end < begin || end > length) {
        gdx_raise("IndexOutOfBoundsException", raw ? "Invalid length: #" : NULL,
                  end - begin, 0, 0);
      }
    }
    items = array_reserve(self, size + end - begin, 1.75f);
    const int text = zxv_is_string(input);
    for (int i = begin; i < end; i++) {
      zxv_set(items, zxv_number(size + i - begin),
              text ? zxv_number(zxv_char_code(input, i))
                   : array_number(A_CHAR, u_at_number(input, i)));
    }
    u_number(self, "size", size + end - begin);
    return self;
  }
  if (op >= 23 && op <= 25) {
    /* Negative counts give an empty text, a negative start counts as the first. */
    int count = op == 25 ? u_int(args, 1) : index;
    if (count <= 0) {
      return zxv_string("");
    }
    int begin = op == 24 ? size - index : op == 25 && index > 0 ? index : 0;
    int end = op == 25 ? begin + count : op == 24 ? size : index;
    if (begin < 0) {
      begin = 0;
    }
    if (begin > size) {
      begin = size;
    }
    if (end > size) {
      end = size;
    }
    return char_array_string(self, begin, end, zxv_undefined());
  }
  return zxv_undefined();
}

/* CharArray.reader() and writer(), which share the storage of the array. */
enum {
  CHAR_READ,
  CHAR_READY,
  CHAR_MARK,
  CHAR_RESET,
  CHAR_SKIP,
  CHAR_MARKABLE,
  CHAR_CLOSE,
  CHAR_WRITE,
  CHAR_APPEND
};

static zx_value char_stream_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), array = u_get(self, "__array"),
           first = u_at(args, 0);
  int op = u_int(binding, 1), size = u_num(array, "size"), at = u_num(self, "__at");
  switch (op) {
  case CHAR_READ: {
    if (u_is_undefined(first)) {
      if (at >= size) {
        return zxv_number(-1);
      }
      u_number(self, "__at", at + 1);
      return u_at(u_get(array, "items"), at);
    }
    int whole = u_is_undefined(u_at(args, 1)), room = zxv_length(first),
        offset = whole ? 0 : u_int(args, 1), count = whole ? room : u_int(args, 2);
    if (offset < 0 || count < 0 || (double)offset + count > room) {
      array_error("IndexOutOfBoundsException", "range");
    }
    if (!count) {
      return zxv_number(0);
    }
    if (at >= size) {
      return zxv_number(-1);
    }
    count = count < size - at ? count : size - at;
    for (int i = 0; i < count; i++) {
      zxv_set(first, zxv_number(offset + i), u_at(u_get(array, "items"), at + i));
    }
    u_number(self, "__at", at + count);
    return zxv_number(count);
  }
  case CHAR_READY:
    return zxv_boolean(at < size);
  case CHAR_MARK:
    u_number(self, "__mark", at);
    break;
  case CHAR_RESET:
    u_number(self, "__at", u_num(self, "__mark"));
    break;
  case CHAR_SKIP: {
    double count = zxv_as_number(first);
    count = at + count > size ? size - at : count;
    if (count < 0) {
      return zxv_number(0);
    }
    u_number(self, "__at", at + count);
    return zxv_number(count);
  }
  case CHAR_MARKABLE:
    return zxv_boolean(1);
  case CHAR_WRITE:
    /* libGDX hands the length of a part of a text on as its end. */
    gdx_invoke(array, "append",
               zxv_is_number(first) ? zxv_list(zxv_number(u_int(args, 0) & 65535))
                                    : args);
    break;
  case CHAR_APPEND:
    gdx_invoke(array, "append", args);
    return self;
  }
  return zxv_undefined();
}

static zx_value char_stream(zx_value array, int writes) {
  zx_value self =
      zxv_record("__array", array, "__at", zxv_number(0), "__mark", zxv_number(0));

  if (writes) {
    static const char *const output[] = {"write", "append", "flush", "close"};
    for (int i = 0; i < u_count(output); i++) {
      u_set(self, output[i],
            u_bind(char_stream_method, self,
                   !i       ? CHAR_WRITE
                   : i == 1 ? CHAR_APPEND
                            : CHAR_CLOSE,
                   0));
    }
    return self;
  }
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"read", "ready",         "mark", "reset",
                                        "skip", "markSupported", "close"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], char_stream_method, i, 0);
    }
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* Reads up to "limit" units, or all of them when that is negative. */
static zx_value char_read_from(zx_value self, zx_value reader, int limit) {
  if (u_is_null(reader)) {
    array_error("NullPointerException", "null reader");
  }
  int total = -1;
  for (;;) {
    int size = u_num(self, "size"),
        room = limit < 0 ? 1 : limit - (total < 0 ? 0 : total);
    if (!room) {
      break;
    }
    zx_value items = array_reserve(self, size + room, 1.75f);
    int count = limit < 0 ? (int)zxv_length(items) - size : room;
    count = zxv_as_number(
        zxv_call_receiver(u_get(reader, "read"), reader,
                          zxv_list(items, zxv_number(size), zxv_number(count))));
    if (count == -1) {
      break;
    }
    total = (total < 0 ? 0 : total) + count;
    u_number(self, "size", size + count);
  }
  return zxv_number(total);
}

enum { CHAR_READER, CHAR_WRITER, CHAR_READ_FROM, CHAR_APPEND_TO };

static zx_value char_transfer(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  int op = u_int(binding, 1), size = u_num(self, "size");
  if (op <= CHAR_WRITER) {
    return char_stream(self, op == CHAR_WRITER);
  }
  if (op == CHAR_READ_FROM) {
    if (u_is_object(first) &&
        u_is(u_get(first, "__gdxConcreteClass"), "java.nio.CharBuffer")) {
      int count = zxv_as_number(zxv_method0(first, "remaining"));
      if (count > INT32_MAX - size) {
        array_error("OutOfMemoryError", "character result too large");
      }
      zx_value items = array_reserve(self, size + count, 1.75f);
      zxv_method3(first, "get", items, zxv_number(size), zxv_number(count));
      u_number(self, "size", size + count);
      return zxv_number(count);
    }
    int limit = u_is_undefined(second) ? -1 : u_int(args, 1);
    return !u_is_undefined(second) && limit <= 0 ? zxv_number(0)
                                                 : char_read_from(self, first, limit);
  }
  if (u_is_null(first)) {
    array_error("NullPointerException", "null target");
  }
  if (u_is_undefined(u_get(first, "write"))) {
    zxv_call_receiver(u_get(first, "append"), first,
                      zxv_list(zxv_method0(self, "toString")));
  } else {
    zxv_call_receiver(u_get(first, "write"), first,
                      zxv_list(u_get(self, "items"), zxv_number(0), zxv_number(size)));
  }
  return zxv_undefined();
}

/* append, appendln and insert for the text of a number of one kind. */
static zx_value char_number(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  zx_value text = gdx_number_text(u_at(args, op == 2), u_int(binding, 2));
  return op == 2 ? zxv_method2(self, "insert", u_at(args, 0), text)
         : op    ? zxv_method1(self, "appendln", text)
                 : zxv_method1(self, "append", text);
}

static void char_bind_numbers(zx_value self) {
  static const char *const names[3][3] = {
      {"appendWhole", "appendFloat", "appendDouble"},
      {"appendlnWhole", "appendlnFloat", "appendlnDouble"},
      {"insertWhole", "insertFloat", "insertDouble"}};
  zx_value methods;
  if (gdx_class(self, "char_bind_numbers", 0, &methods)) {
    for (int op = 0; op < 3; op++) {
      for (int kind = NUMBER_WHOLE; kind <= NUMBER_DOUBLE; kind++) {
        gdx_share(methods, names[op][kind - 1], char_number, op, kind);
      }
    }
  }
}

static void char_bind_transfer(zx_value self) {
  zx_value methods;
  if (gdx_class(self, "char_bind_transfer", 0, &methods)) {
    static const char *const names[] = {"reader", "writer", "readFrom", "appendTo"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], char_transfer, i, 0);
    }
  }
}
#endif
