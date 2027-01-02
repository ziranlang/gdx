#include "value.h"
#include "type_registry.h"
#include "array_random.h"
#include "array_strings.h"
#include "long_value.h"

/* libGDX primitive-array state and coercions. Storage, slicing, searches,
 * overlap-safe movement and sorting are owned by the portable ZX array core. */
enum { A_INT, A_FLOAT, A_BYTE, A_SHORT, A_BOOL, A_CHAR, A_LONG };

static const char *array_type_name(int kind) {
  static const char *const names[] = {
      "com.badlogic.gdx.utils.IntArray",     "com.badlogic.gdx.utils.FloatArray",
      "com.badlogic.gdx.utils.ByteArray",    "com.badlogic.gdx.utils.ShortArray",
      "com.badlogic.gdx.utils.BooleanArray", "com.badlogic.gdx.utils.CharArray",
      "com.badlogic.gdx.utils.LongArray"};
  return names[kind];
}

enum {
  A_ADD,
  A_GET,
  A_SET,
  A_INCR,
  A_MUL,
  A_INSERT,
  A_SWAP,
  A_CONTAINS,
  A_INDEX,
  A_LAST_INDEX,
  A_REMOVE_VALUE,
  A_REMOVE_INDEX,
  A_POP,
  A_PEEK,
  A_FIRST,
  A_NOT_EMPTY,
  A_EMPTY,
  A_CLEAR,
  A_SHRINK,
  A_ENSURE,
  A_SIZE,
  A_REVERSE,
  A_TRUNCATE,
  A_TO_ARRAY,
  A_ADD_ALL,
  A_REMOVE_RANGE,
  A_INSERT_RANGE,
  A_REPLACE_FIRST,
  A_REPLACE_ALL,
  A_REMOVE_ALL,
  A_SORT,
  A_EQUAL,
  A_HASH
};

static void array_error(const char *name, const char *message) {
  zx_value error = zxv_object();
  u_set(error, "name", zxv_string(name));
  u_set(error, "message", zxv_string(message));
  zxv_throw(error);
}

static int array_arg_count(zx_value args) {
  int count = zxv_length(args);
  while (count > 0 && u_is_undefined(u_at(args, count - 1))) {
    count--;
  }
  return count;
}

static zx_value array_number(int kind, double value) {
  if (kind == A_BOOL) {
    return zxv_boolean(value != 0);
  }
  if (kind == A_CHAR) {
    value = fmod(trunc(value), 65536);
    return zxv_number(value < 0 ? value + 65536 : value);
  }
  if (kind == A_FLOAT) {
    return zxv_number((float)value);
  }
  double modulus = kind == A_BYTE ? 256 : kind == A_SHORT ? 65536 : 4294967296.0;
  if (value >= -modulus / 2 && value < modulus / 2) {
    return zxv_number((int)value);
  }
  value = fmod(trunc(value), modulus);
  if (value < 0) {
    value += modulus;
  }
  if (value >= modulus / 2) {
    value -= modulus;
  }
  return zxv_number(value);
}

static zx_value array_resize(zx_value self, int capacity) {
  if (capacity < 0) {
    gdx_raise("NegativeArraySizeException", "#", capacity, 0, 0);
  }
  zx_value items = u_get(self, "items");
  int size = u_num(self, "size");
  int kind = u_num(self, "__gdxArrayKind");
  if (kind == A_CHAR) {
    size = zxv_length(items);
  }
  zx_value out = zxv_method2(items, "slice", zxv_number(0),
                             zxv_number(size < capacity ? size : capacity));
  gdx_extend(out, capacity, array_number(kind, 0));
  u_set(self, "items", out);
  return out;
}

static zx_value array_reserve(zx_value self, int needed, float factor) {
  zx_value items = u_get(self, "items");
  if (needed <= zxv_length(items)) {
    return items;
  }
  int capacity = (int)((int)u_num(self, "size") * factor);
  if (u_num(self, "__gdxArrayKind") == A_CHAR && factor != 1.76f) {
    capacity = (int)zxv_length(items) + (int)zxv_length(items) / 2 + 2;
    if (capacity < needed) {
      capacity = needed;
    }
    return array_resize(self, capacity);
  }
  if (capacity < needed) {
    capacity = needed;
  }
  if (capacity < 8) {
    capacity = 8;
  }
  return array_resize(self, capacity);
}

static zx_value array_remove(zx_value self, int index) {
  int size = u_num(self, "size");
  zx_value items = u_get(self, "items");
  gdx_check_index(items, "index", index, size, 0);
  zx_value result = u_at(items, index);
  if (zxv_truth(u_get(self, "ordered"))) {
    zxv_method3(items, "copyWithin", zxv_number(index), zxv_number(index + 1),
                zxv_number(size));
  } else {
    zxv_set(items, zxv_number(index), u_at(items, size - 1));
  }
  u_number(self, "size", size - 1);
  return result;
}

/* Item INDEX of VALUES as an array of this KIND stores it. */
static zx_value array_item(int kind, zx_value values, int index) {
  return kind == A_LONG ? gdx_long_same(u_at(values, index))
                        : array_number(kind, u_at_number(values, index));
}

static zx_value long_compare(zx_value context, zx_value args) {
  int64_t a = (int64_t)gdx_long_bits(u_at(args, 0)),
          b = (int64_t)gdx_long_bits(u_at(args, 1));
  return zxv_number(a < b ? -1 : a > b);
}

static zx_value array_compare(zx_value context, zx_value args) {
  double a = u_at_number(args, 0), b = u_at_number(args, 1);
  if (isnan(a)) {
    return zxv_number(isnan(b) ? 0 : 1);
  }
  if (isnan(b)) {
    return zxv_number(-1);
  }
  if (a == b) {
    return zxv_number(a == 0 ? signbit(b) - signbit(a) : 0);
  }
  return zxv_number(a < b ? -1 : 1);
}

static zx_value char_text_method(zx_value binding, zx_value args);
static void char_bind_numbers(zx_value self);
static void char_bind_transfer(zx_value self);
static void char_extra_bind(zx_value self);
static void char_bind_edits(zx_value self);
static zx_value char_insert_value(zx_value self, zx_value args);
static zx_value char_substitute(zx_value self, zx_value find, zx_value replacement,
                                int all, int deleting);

/* Numeric overloads lose their Java tags. Only integral UTF-16 units can
 * represent char. Other numeric inputs use the text overloads. */
static int char_unit(zx_value value) {
  if (!zxv_is_number(value)) {
    return 0;
  }
  double n = zxv_as_number(value);
  return n >= 0 && n <= 65535 && trunc(n) == n;
}

static zx_value char_numeric_text(zx_value value) {
  double n = zxv_as_number(value);
  if (trunc(n) != n && (double)(float)n == n) {
    return gdx_float_text((float)n);
  }
  return zxv_to_string(value);
}

static zx_value primitive_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), items = u_get(self, "items");
  int op = u_int(binding, 1), kind = u_int(binding, 2);
  int size = u_num(self, "size"), index;
  zx_value first = u_at(args, 0), second = u_at(args, 1);
  if (kind == A_CHAR) {
    if (op == A_SET && array_arg_count(args) == 1) {
      u_number(self, "size", 0);
      return zxv_method1(self, "append", first);
    }
    if (op == A_INSERT && !char_unit(second)) {
      return char_insert_value(self, args);
    }
    if ((op == A_REPLACE_FIRST || op == A_REPLACE_ALL) && !zxv_is_number(first)) {
      return char_substitute(self, first, second, op == A_REPLACE_ALL, 0);
    }
  }
  switch (op) {
  case A_HASH: {
    if (!zxv_truth(u_get(self, "ordered"))) {
      return u_get(self, "__gdxHash");
    }
    uint32_t hash = kind == A_CHAR ? 31 + size : 1;
    for (int i = 0; i < size; i++) {
      if (kind == A_LONG) {
        hash = hash * 31 + gdx_long_hash(u_at(items, i));
        continue;
      }
      hash = hash * 31 + (kind == A_FLOAT  ? gdx_float_bits(u_at_number(items, i))
                          : kind == A_BOOL ? (zxv_truth(u_at(items, i)) ? 1231 : 1237)
                                           : (uint32_t)gdx_i32(u_at_number(items, i)));
    }
    return zxv_number(gdx_i32(hash));
  }
  case A_EQUAL: {
    if (zxv_equal(self, first)) {
      return zxv_boolean(1);
    }
    if (!u_is_object(first) || u_is_undefined(u_get(first, "__gdxArrayKind")) ||
        u_num(first, "__gdxArrayKind") != kind || !zxv_truth(u_get(self, "ordered")) ||
        !zxv_truth(u_get(first, "ordered")) || u_num(first, "size") != size) {
      return zxv_boolean(0);
    }
    zx_value other = u_get(first, "items");
    int epsilon = kind == A_FLOAT && !u_is_undefined(second);
    for (int i = 0; i < size; i++) {
      if (kind == A_LONG) {
        if (gdx_long_bits(u_at(items, i)) != gdx_long_bits(u_at(other, i))) {
          return zxv_boolean(0);
        }
        continue;
      }
      double a = u_at_number(items, i), b = u_at_number(other, i);
      if (epsilon ? fabs((float)a - (float)b) > (float)u_at_number(args, 1) : a != b) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  }
  case A_SORT: {
    zx_value active = zxv_method2(items, "slice", zxv_number(0), zxv_number(size));
    zxv_method1(
        active, "sort",
        zxv_bind(kind == A_LONG ? long_compare : array_compare, zxv_undefined()));
    for (int i = 0; i < size; i++) {
      zxv_set(items, zxv_number(i), u_at(active, i));
    }
    break;
  }
  case A_REMOVE_ALL: {
    int count = u_num(first, "size"), before = size;
    zx_value source = u_get(first, "items");
    for (int i = 0; i < count; i++) {
      if (i >= (int)u_num(first, "size")) {
        gdx_check_index(source, "index", i, u_num(first, "size"), 0);
      }
      zx_value value = u_at(source, i);
      for (int j = 0; j < size; j++) {
        if (zxv_equal(value, u_at(items, j))) {
          array_remove(self, j);
          size--;
          break;
        }
      }
    }
    return zxv_boolean(size != before);
  }
  case A_ADD: {
    int count = array_arg_count(args);
    items = array_reserve(self, size + count, count == 4 ? 1.8f : 1.75f);
    for (int i = 0; i < count; i++) {
      zxv_set(items, zxv_number(size + i), array_item(kind, args, i));
    }
    u_number(self, "size", size + count);
    break;
  }
  case A_GET:
    index = u_int(args, 0);
    gdx_check_index(items, "index", index, size, 0);
    return u_at(items, index);
  case A_SET:
    index = u_int(args, 0);
    gdx_check_index(items, "index", index, size, 0);
    zxv_set(items, zxv_number(index), array_item(kind, args, 1));
    break;
  case A_INCR:
  case A_MUL: {
    int begin = 0, end = size;
    int given = array_arg_count(args) > 1;
    double value = kind == A_LONG ? 0 : u_at_number(args, given);
    if (given) {
      index = u_int(args, 0);
      gdx_check_index(items, "index", index, size, 0);
      begin = index;
      end = index + 1;
    }
    if (kind == A_FLOAT) {
      value = (float)value;
    }
    for (int i = begin; i < end; i++) {
      if (kind == A_LONG) {
        uint64_t left = gdx_long_bits(u_at(items, i)),
                 right = gdx_long_bits(u_at(args, given));
        zxv_set(items, zxv_number(i),
                gdx_long_value(op == A_INCR ? left + right : left * right));
        continue;
      }
      double old = u_at_number(items, i);
      double result;
      if (kind == A_FLOAT) {
        result = op == A_INCR ? old + value : old * value;
      } else {
        uint32_t left = (uint32_t)(int32_t)old, right = (uint32_t)(int32_t)value;
        result = op == A_INCR ? left + right : left * right;
      }
      zxv_set(items, zxv_number(i), array_number(kind, result));
    }
    break;
  }
  case A_INSERT:
    index = u_int(args, 0);
    if (kind == A_CHAR) {
      gdx_check_place(index, size);
    }
    gdx_check_index(items, "index", index, size, 1);
    items = array_reserve(self, size + 1, 1.75f);
    if (zxv_truth(u_get(self, "ordered"))) {
      zxv_method3(items, "copyWithin", zxv_number(index + 1), zxv_number(index),
                  zxv_number(size));
    } else {
      zxv_set(items, zxv_number(size), u_at(items, index));
    }
    zxv_set(items, zxv_number(index), array_item(kind, args, 1));
    u_number(self, "size", size + 1);
    break;
  case A_SWAP: {
    index = u_int(args, 0);
    int other = u_at_number(args, 1);
    gdx_check_index(items, "first", index, size, 0);
    gdx_check_index(items, "second", other, size, 0);
    zx_value value = u_at(items, index);
    zxv_set(items, zxv_number(index), u_at(items, other));
    zxv_set(items, zxv_number(other), value);
    break;
  }
  case A_CONTAINS:
  case A_INDEX:
  case A_LAST_INDEX:
  case A_REMOVE_VALUE:
  case A_REPLACE_FIRST:
  case A_REPLACE_ALL: {
    zx_value active = zxv_method2(items, "slice", zxv_number(0), zxv_number(size));
    zx_value value = array_item(kind, args, 0);
    int found =
        zxv_as_number(op == A_LAST_INDEX ? zxv_method1(active, "lastIndexOf", value)
                                         : zxv_method1(active, "indexOf", value));
    if (op == A_CONTAINS) {
      return zxv_boolean(found >= 0);
    }
    if (op == A_INDEX || op == A_LAST_INDEX) {
      return zxv_number(found);
    }
    if (op == A_REMOVE_VALUE) {
      if (found >= 0) {
        array_remove(self, found);
      }
      return zxv_boolean(found >= 0);
    }
    int count = 0;
    for (int i = 0; i < size; i++) {
      if (zxv_equal(u_at(items, i), value)) {
        zxv_set(items, zxv_number(i), array_item(kind, args, 1));
        count++;
        if (op == A_REPLACE_FIRST) {
          break;
        }
      }
    }
    return op == A_REPLACE_FIRST ? zxv_boolean(count > 0) : zxv_number(count);
  }
  case A_REMOVE_INDEX:
    index = u_int(args, 0);
    if (kind == A_CHAR) {
      gdx_check_place(index, size);
      if (index >= zxv_length(items)) {
        gdx_no_item(index, zxv_length(items));
      }
      gdx_need_last(index, size);
    }
    return array_remove(self, index);
  case A_POP:
  case A_PEEK:
    /* LongArray checks before decrementing. Other primitive arrays use
     * items[--size] and retain the decrement even on an empty pop. */
    if (kind == A_LONG && size <= 0) {
      array_error("IllegalStateException", "Array is empty.");
    }
    if (op == A_POP) {
      u_number(self, "size", size - 1);
    }
    if (size <= 0) {
      gdx_no_item(size - 1, zxv_length(items));
    }
    return u_at(items, size - 1);
  case A_FIRST:
    if (size <= 0) {
      array_error("IllegalStateException", "Array is empty.");
    }
    return u_at(items, 0);
  case A_NOT_EMPTY:
    return zxv_boolean(size > 0);
  case A_EMPTY:
    return zxv_boolean(size == 0);
  case A_CLEAR:
    u_number(self, "size", 0);
    break;
  case A_SHRINK:
    return size == zxv_length(items) ? items : array_resize(self, size);
  case A_ENSURE:
    index = u_int(args, 0);
    gdx_need_room(index);
    return array_reserve(self, size + index, 1.75f);
  case A_SIZE:
    index = u_int(args, 0);
    gdx_need_size(index);
    if (index > zxv_length(items)) {
      array_resize(self, index < 8 ? 8 : index);
    }
    u_number(self, "size", index);
    return u_get(self, "items");
  case A_REVERSE: {
    zx_value active = zxv_method2(items, "slice", zxv_number(0), zxv_number(size));
    zxv_method0(active, "reverse");
    for (int i = 0; i < size; i++) {
      zxv_set(items, zxv_number(i), u_at(active, i));
    }
    break;
  }
  case A_TRUNCATE:
    index = u_int(args, 0);
    gdx_need_size(index);
    if (size > index) {
      u_number(self, "size", index);
    }
    break;
  case A_TO_ARRAY:
    return zxv_method2(items, "slice", zxv_number(0), zxv_number(size));
  case A_ADD_ALL: {
    int values = gdx_gives_values(args), part = !values && array_arg_count(args) > 1;
    first = values ? args : first;
    zx_value source = zxv_is_array(first) ? first : u_get(first, "items");
    int available = zxv_is_array(first) ? zxv_length(first) : u_num(first, "size");
    int offset = part ? u_at_number(args, 1) : 0;
    int count = part ? u_at_number(args, 2) : available;
    gdx_need_part("offset + length", offset, count, available);
    items = array_reserve(self, size + count, 1.75f);
    for (int i = 0; i < count; i++) {
      zxv_set(items, zxv_number(size + i), array_item(kind, source, offset + i));
    }
    u_number(self, "size", size + count);
    break;
  }
  case A_REMOVE_RANGE: {
    index = u_int(args, 0);
    int end = u_at_number(args, 1);
    if (kind == A_CHAR) {
      gdx_check_range(index, end, size);
      gdx_need_last(end, size);
    }
    gdx_check_index(items, "end", end, size, 0);
    if (index > end) {
      gdx_raise("IndexOutOfBoundsException", "start can't be > end: # > #", index, end,
                0);
    }
    gdx_check_index(items, "start", index, size, 0);
    int count = end - index + 1;
    int start = zxv_truth(u_get(self, "ordered"))
                    ? end + 1
                    : (size - count > end + 1 ? size - count : end + 1);
    zxv_method3(items, "copyWithin", zxv_number(index), zxv_number(start),
                zxv_number(size));
    u_number(self, "size", size - count);
    break;
  }
  case A_INSERT_RANGE: {
    index = u_int(args, 0);
    int count = u_at_number(args, 1);
    if (kind == A_CHAR) {
      gdx_check_place(index, size);
    }
    gdx_check_index(items, "index", index, size, 1);
    if (count < 0) {
      array_error("ArrayIndexOutOfBoundsException", "negative count");
    }
    items = array_reserve(self, size + count, kind == A_CHAR ? 1.76f : 1.75f);
    zxv_method3(items, "copyWithin", zxv_number(index + count), zxv_number(index),
                zxv_number(size));
    u_number(self, "size", size + count);
    break;
  }
  }
  return zxv_undefined();
}

static zx_value new_primitive_array(zx_value context, zx_value args) {
  int kind = zxv_as_number(context), capacity = 16, size = 0, ordered = 1;
  zx_value first = u_at(args, 0), source = zxv_undefined();
  if (kind == A_CHAR && array_arg_count(args) == 1 && u_is_null(first)) {
    array_error("NullPointerException", "null character source");
  }
  if (kind == A_CHAR && zxv_is_string(first)) {
    first = zxv_to_string(first);
    source = zxv_array();
    size = zxv_length(first);
    capacity = size + 16;
    for (int i = 0; i < size; i++) {
      u_push(source, zxv_number(zxv_char_code(first, i)));
    }
  } else if (kind == A_CHAR && u_is_object(first) &&
             u_is_undefined(u_get(first, "__gdxArrayKind")) &&
             u_is_function(u_get(first, "length"))) {
    capacity = zxv_as_number(zxv_method0(first, "length")) + 16;
    zx_value text = zxv_to_string(zxv_method0(first, "toString"));
    source = zxv_array();
    size = zxv_length(text);
    for (int i = 0; i < size; i++) {
      u_push(source, zxv_number(zxv_char_code(text, i)));
    }
  } else if (zxv_is_array(first)) {
    source = first;
    size = capacity = zxv_length(first);
  } else if (u_is_object(first)) {
    source = u_get(first, "items");
    size = capacity = u_num(first, "size");
    ordered = zxv_truth(u_get(first, "ordered"));
  } else if (array_arg_count(args) > 1 && zxv_is_array(u_at(args, 1))) {
    ordered = zxv_truth(first);
    zx_value input = u_at(args, 1);
    int offset = u_at_number(args, 2), count = u_at_number(args, 3);
    if (offset < 0 || count < 0 || offset + count > zxv_length(input)) {
      array_error("ArrayIndexOutOfBoundsException", "invalid source range");
    }
    source =
        zxv_method2(input, "slice", zxv_number(offset), zxv_number(offset + count));
    size = capacity = count;
  } else if (array_arg_count(args) > 1) {
    ordered = zxv_truth(first);
    capacity = u_at_number(args, 1);
  } else if (array_arg_count(args)) {
    capacity = u_at_number(args, 0);
  }
  static int next_hash = 0;
  zx_value self = zxv_object();
  zx_value shared;
  if (gdx_class(self, "new_primitive_array", kind, &shared)) {
    gdx_array_random_share(shared, array_number(kind, 0));
    static const char *const names[] = {
        "add",         "get",         "set",          "incr",       "mul",
        "insert",      "swap",        "contains",     "indexOf",    "lastIndexOf",
        "removeValue", "removeIndex", "pop",          "peek",       "first",
        "notEmpty",    "isEmpty",     "clear",        "shrink",     "ensureCapacity",
        "setSize",     "reverse",     "truncate",     "toArray",    "addAll",
        "removeRange", "insertRange", "replaceFirst", "replaceAll", "removeAll",
        "sort",        "equals",      "hashCode"};
    for (int i = 0; i <= A_HASH; i++) {
      if (kind == A_BOOL &&
          (i == A_INCR || i == A_MUL || i == A_SORT || i == A_CONTAINS ||
           i == A_INDEX || i == A_LAST_INDEX || i == A_REMOVE_VALUE)) {
        continue;
      }
      if (kind == A_CHAR &&
          (i == A_EQUAL || i == A_CONTAINS || i == A_INDEX || i == A_LAST_INDEX)) {
        continue;
      }
      gdx_share(shared, names[i], primitive_method, i, kind);
    }
    if (kind != A_CHAR) {
      gdx_share(shared, "toString", gdx_array_string, kind == A_FLOAT, 0);
    }
    if (kind == A_CHAR) {
      static const char *const methods[] = {"length",
                                            "capacity",
                                            "charAt",
                                            "toString",
                                            "substring",
                                            "subSequence",
                                            "toStringAndClear",
                                            "toCharArray",
                                            "startsWith",
                                            "endsWith",
                                            "contains",
                                            "indexOf",
                                            "lastIndexOf",
                                            "setCharAt",
                                            "setLength",
                                            "trim",
                                            "trimToSize",
                                            "delete",
                                            "deleteCharAt",
                                            "equals",
                                            "equalsString",
                                            "getChars",
                                            "append",
                                            "leftString",
                                            "rightString",
                                            "midString",
                                            "indexOfIgnoreCase",
                                            "containsIgnoreCase",
                                            "equalsIgnoreCase",
                                            "appendAll",
                                            "appendWithSeparators"};
      for (int i = 0; i < u_count(methods); i++) {
        gdx_share(shared, methods[i], char_text_method, i, 0);
      }
    }
    gdx_identify(shared, array_type_name(kind));
  }

  u_number(self, "__gdxArrayKind", kind);
  u_number(self, "__gdxHash", ++next_hash);
  u_set(self, "items", zxv_array());
  u_number(self, "size", 0);
  u_set(self, "ordered", zxv_boolean(ordered));
  zx_value items = array_resize(self, capacity);
  for (int i = 0; i < size; i++) {
    zxv_set(items, zxv_number(i), array_item(kind, source, i));
  }
  u_number(self, "size", size);
  if (kind == A_CHAR) {
    char_extra_bind(self);
    char_bind_numbers(self);
    char_bind_transfer(self);
    char_bind_edits(self);
  }
  return self;
}

static zx_value array_with(zx_value context, zx_value args) {
  return new_primitive_array(context, zxv_list(gdx_items(args)));
}

static zx_value array_constructor(int kind) {
  zx_value result = zxv_bind(new_primitive_array, zxv_number(kind));
  u_set(result, "with", zxv_bind(array_with, zxv_number(kind)));
  return gdx_register(result, array_type_name(kind), GDX_DEFAULT_CTOR, NULL);
}

#include "array_text.h"
#include "array_unicode.h"
#include "array_edits.h"
#include "binary_heap.h"

static void zx_module_init(void) {
  zxv_type_source(
      "export interface Node { getValue():number; toString():string; } export "
      "declare const Node:{new(value:number):Node}; export interface "
      "BinaryHeap<T extends Node=Node> { "
      "size:number;add(node:T,value?:number):T; "
      "contains(node:T|null,identity:boolean):boolean;peek():T;pop():T;remove(node:T):"
      "T;notEmpty():boolean;isEmpty():boolean;clear():void;setValue(node:T,value:"
      "number):void;equals(other:unknown):boolean;hashCode():number;toString():string; "
      "} export declare const BinaryHeap:{new<T extends "
      "Node=Node>():BinaryHeap<T>;new<T extends "
      "Node=Node>(capacity:number,max:boolean):BinaryHeap<T>}; "
      "export interface CharSequence { length(): number; charAt(index: number): "
      "number; }\n"
      "export interface PrimitiveArray { toString(separator?: string | null): string; "
      "shuffle(): void; random(): number; "
      "removeAll(source: PrimitiveArray): "
      "boolean; sort(): void; equals(other: unknown, epsilon?: number): boolean; "
      "hashCode(): number; items: number[]; size: number; ordered: boolean; add(a: "
      "number, b?: number, c?: number, d?: number): void; get(index: number): "
      "number; set(index: number, value: number): void; incr(indexOrValue: number, "
      "value?: number): void; mul(indexOrValue: number, value?: number): void; "
      "insert(index: number, value: number): void; swap(first: number, second: "
      "number): void; contains(value: number): boolean; indexOf(value: number): "
      "number; lastIndexOf(value: number): number; removeValue(value: number): "
      "boolean; removeIndex(index: number): number; pop(): number; peek(): number; "
      "first(): number; notEmpty(): boolean; isEmpty(): boolean; clear(): void; "
      "shrink(): number[]; ensureCapacity(additional: number): number[]; "
      "setSize(size: number): number[]; reverse(): void; truncate(size: number): "
      "void; toArray(): number[]; addAll(source: PrimitiveArray | number[], "
      "offset?: number, length?: number): void; addAll(...values: number[]): void; "
      "removeRange(start: number, end: "
      "number): void; insertRange(index: number, count: number): void; "
      "replaceFirst(value: number, replacement: number): boolean; replaceAll(value: "
      "number, replacement: number): number; }\n"
      "export interface PrimitiveArrayConstructor { with(source: number[]): "
      "PrimitiveArray; with(...items: number[]): PrimitiveArray; new (): "
      "PrimitiveArray; new (capacity: number): "
      "PrimitiveArray; new (ordered: boolean, capacity: number): PrimitiveArray; "
      "new (source: PrimitiveArray | number[]): PrimitiveArray; new ( ordered: "
      "boolean, source: number[], offset: number, count: number ): PrimitiveArray; "
      "}\n"
      "export type LongArray = PrimitiveArray;\n"
      "export type IntArray = PrimitiveArray;\n"
      "export type FloatArray = PrimitiveArray;\n"
      "export type ByteArray = PrimitiveArray;\n"
      "export type ShortArray = PrimitiveArray;\n"
      "interface CharIterator {hasNext():boolean;next():unknown;} "
      "type CharSource=unknown[]|CharIterator|{iterator():CharIterator}; "
      "export interface CharArrayReader { read(): number; read(target: number[], "
      "offset?: number, length?: number): number; ready(): boolean; mark(limit: "
      "number): void; reset(): void; skip(count: number): number; markSupported(): "
      "boolean; close(): void; }\n"
      "export interface CharArrayWriter { write(value: string | number | number[], "
      "offset?: number, length?: number): void; append(value: string | number | null, "
      "start?: number, end?: number): CharArrayWriter; flush(): void; close(): void; "
      "}\n"
      "export interface CharArray { "
      "appendWhole(value:number|bigint):CharArray; "
      "appendFloat(value:number):CharArray; "
      "appendDouble(value:number):CharArray; "
      "appendlnWhole(value:number|bigint):CharArray; "
      "appendlnFloat(value:number):CharArray; appendlnDouble(value:number):CharArray; "
      "insertWhole(index:number,value:number|bigint):CharArray; "
      "insertFloat(index:number,value:number):CharArray; "
      "insertDouble(index:number,value:number):CharArray; "
      "reader(): CharArrayReader; writer(): CharArrayWriter; readFrom(reader: unknown, "
      "count?: number): number; appendTo(target: unknown): void; "
      "indexOfIgnoreCase(text:string,start:number):number; "
      "containsIgnoreCase(text:string):boolean; "
      "equalsIgnoreCase(value:CharArray|string|null):boolean; "
      "appendAll(values:CharSource|null):CharArray; "
      "appendAll(...values:unknown[]):CharArray; "
      "appendWithSeparators(values:CharSource,separator:string|null):CharArray; "
      "append(buffer:{remaining():number;position():number;get(index:number):number},"
      "start:number,end:number):CharArray; "
      "append(value: unknown): CharArray; appendln(value: unknown): CharArray; "
      "append(value:number,minLength:number,prefix?:number):CharArray; shuffle(): "
      "void; random(): number; "
      "removeAll(source: CharArray): boolean; sort(): "
      "void; set(text: string | CharSequence | null): CharArray; append(text: string | "
      "null, separator: string | null): CharArray; "
      "insert(index: number, value: number): void; "
      "insert(index: number, value: unknown): CharArray; "
      "insert(index: number, value: number[], offset: number, length: number): "
      "CharArray; "
      "deleteFirst(find: string | number | null): CharArray; deleteAll(find: string | "
      "number | null): CharArray; "
      "replace(find: number, text: string): CharArray; replace(start: number, end: "
      "number, text: string): CharArray; "
      "replaceAll(value: number, replacement: number): number; "
      "replaceAll(find: string, text: string): CharArray; "
      "replaceFirst(value: number, replacement: number): boolean; replaceFirst(find: "
      "string, "
      "text: string): CharArray; "
      "drainChar(index: number): number; drainChars(start: number, end: number, "
      "target: number[], offset: number): number; reverseCodePoints(): CharArray; "
      "equals(other: unknown): boolean; hashCode(): number; items: "
      "number[]; size: number; ordered: boolean; add(a: number, b?: number, c?: "
      "number, d?: number): void; get(index: number): number; set(index: number, "
      "value: number): void; incr(indexOrValue: number, value?: number): void; "
      "mul(indexOrValue: number, value?: number): void; swap(first: number, second: "
      "number): void; "
      "contains(value: number | string): boolean; indexOf(value: number | string, "
      "start?: number): number; lastIndexOf(value: number | string, start?: "
      "number): number; removeValue(value: number): boolean; removeIndex(index: "
      "number): number; pop(): number; peek(): number; first(): number; notEmpty(): "
      "boolean; isEmpty(): boolean; clear(): void; shrink(): number[]; "
      "ensureCapacity(additional: number): number[]; setSize(size: number): "
      "number[]; reverse(): void; truncate(size: number): void; toArray(): "
      "number[]; addAll(source: CharArray | number[], offset?: number, length?: "
      "number): void; addAll(...values: number[]): void; removeRange(start: number, "
      "end: number): void; "
      "insertRange(index: number, count: number): void; length(): number; capacity(): "
      "number; charAt(index: "
      "number): number; toString(separator?: string | null): string; substring(start: "
      "number, end?: number): string; subSequence(start: number, end: number): "
      "string; toStringAndClear(): string; toCharArray(start?: number, end?: "
      "number): number[]; startsWith(text: string): boolean; endsWith(text: "
      "string): boolean; setCharAt(index: number, value: number): CharArray; "
      "setLength(length: number): CharArray; trim(): CharArray; trimToSize(): void; "
      "delete(start: number, end: number): CharArray; deleteCharAt(index: number): "
      "CharArray; equalsString(text: string | null): boolean; getChars(target: "
      "number[] | null): number[]; getChars(start: number, end: number, target: "
      "number[], offset: number): void; append( value: string | number | boolean | "
      "number[] | CharSequence | null, start?: number, end?: number ): CharArray; "
      "leftString(length: number): string; rightString(length: number): string; "
      "midString(index: number, length: number): string; codePointAt(index: number): "
      "number; codePointBefore(index: number): number; codePointCount(begin: number, "
      "end: number): number; offsetByCodePoints(index: number, offset: number): "
      "number; appendCodePoint(value: number): CharArray; appendPadding(count: number, "
      "pad: number): CharArray; appendFixedWidthPadLeft(value: unknown, width: number, "
      "pad: number): CharArray; appendFixedWidthPadRight(value: unknown, width: "
      "number, pad: number): CharArray; appendNull(): CharArray; appendLine(value?: "
      "string | null): CharArray; appendln(value?: string | number | boolean | "
      "number[] | CharSequence | null, start?: number, end?: number): CharArray; "
      "appendSeparatorOrDefault(separator:number, defaultChar:number):CharArray; "
      "appendSeparator(separator: string | number | null, defaultOrIndex?: string | "
      "number | null): CharArray; }\n"
      "export interface CharArrayConstructor { "
      "numChars(value:number,radix:number):number; wrap(source: number[], length?: "
      "number): CharArray; with(source: number[]): CharArray; with(...items: "
      "number[]): CharArray; new (): CharArray; "
      "new (source: string | CharSequence): CharArray; new (capacity: number): "
      "CharArray; new (ordered: boolean, capacity: number): CharArray; new (source: "
      "CharArray | number[]): CharArray; new (ordered: boolean, source: number[], "
      "offset: number, count: number): CharArray; }\n"
      "export interface BooleanArray { toString(separator?: string | null): string; "
      "shuffle(): void; random(): boolean; items: "
      "boolean[]; size: number; ordered: "
      "boolean; add(a: boolean, b?: boolean, c?: boolean, d?: boolean): void; "
      "addAll(source: BooleanArray | boolean[], offset?: number, length?: number): "
      "void; addAll(...values: boolean[]): void; get(index: number): boolean; "
      "set(index: number, value: boolean): void; "
      "insert(index: number, value: boolean): void; insertRange(index: number, "
      "count: number): void; swap(first: number, second: number): void; "
      "replaceFirst(value: boolean, replacement: boolean): boolean; "
      "replaceAll(value: boolean, replacement: boolean): number; removeIndex(index: "
      "number): boolean; removeRange(start: number, end: number): void; "
      "removeAll(source: BooleanArray): boolean; pop(): boolean; peek(): boolean; "
      "first(): boolean; notEmpty(): boolean; isEmpty(): boolean; clear(): void; "
      "shrink(): boolean[]; ensureCapacity(additional: number): boolean[]; "
      "setSize(size: number): boolean[]; reverse(): void; truncate(size: number): "
      "void; toArray(): boolean[]; hashCode(): number; equals(other: unknown): "
      "boolean; }\n"
      "export interface BooleanArrayConstructor { with(source: boolean[]): "
      "BooleanArray; with(...items: boolean[]): BooleanArray; new (): BooleanArray; "
      "new (capacity: number): BooleanArray; "
      "new (ordered: boolean, capacity: number): BooleanArray; new (source: "
      "BooleanArray | boolean[]): BooleanArray; new ( ordered: boolean, source: "
      "boolean[], offset: number, count: number ): BooleanArray; }\n"
      "export declare const BooleanArray: BooleanArrayConstructor;\n"
      "export declare const CharArray: CharArrayConstructor;\n"
      "export declare const LongArray: PrimitiveArrayConstructor;\n"
      "export declare const IntArray: PrimitiveArrayConstructor;\n"
      "export declare const FloatArray: PrimitiveArrayConstructor;\n"
      "export declare const ByteArray: PrimitiveArrayConstructor;\n"
      "export declare const ShortArray: PrimitiveArrayConstructor;\n");
  zxv_export("BooleanArray", array_constructor(A_BOOL));
  zx_value char_constructor = array_constructor(A_CHAR);
  u_set(char_constructor, "wrap", zxv_bind(char_array_wrap, zxv_undefined()));
  u_set(char_constructor, "numChars", zxv_bind(char_num_chars, zxv_undefined()));
  zxv_export("CharArray", char_constructor);
  zxv_export("LongArray", array_constructor(A_LONG));
  zxv_export("IntArray", array_constructor(A_INT));
  zxv_export("BinaryHeap", gdx_register(zxv_bind(heap_new, zxv_null()), HEAP_NAME,
                                        GDX_DEFAULT_CTOR, NULL));
  zxv_export("Node", gdx_register(zxv_bind(heap_node_new, zxv_null()),
                                  HEAP_NAME ".Node", GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("FloatArray", array_constructor(A_FLOAT));
  zxv_export("ByteArray", array_constructor(A_BYTE));
  zxv_export("ShortArray", array_constructor(A_SHORT));
}
