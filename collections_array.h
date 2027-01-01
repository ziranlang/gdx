#ifndef GDX_COLLECTIONS_ARRAY_H
#define GDX_COLLECTIONS_ARRAY_H
static zx_value object_array_new(zx_value args);
static zx_value array_select(zx_value self, zx_value args);

static zx_value object_array_reserve(zx_value self, int needed) {
  zx_value items = u_get(self, "items");
  if (needed <= zxv_length(items)) {
    return items;
  }
  int capacity = (int)((int)u_num(self, "size") * 1.75f);
  if (capacity < 8) {
    capacity = 8;
  }
  if (capacity < needed) {
    capacity = needed;
  }
  zx_value result = zxv_method0(items, "slice");
  while (zxv_length(result) < capacity) {
    u_push(result, zxv_null());
  }
  u_set(self, "items", result);
  return result;
}

static int object_items_index(zx_value items, int size, zx_value value, int identity,
                              int last) {
  for (int n = 0; n < size; n++) {
    int i = last ? size - 1 - n : n;
    if (map_equal(value, u_at(items, i), identity)) {
      return i;
    }
  }
  return -1;
}

static int object_array_index(zx_value self, zx_value value, int identity, int last) {
  return object_items_index(u_get(self, "items"), u_num(self, "size"), value, identity,
                            last);
}

static void object_array_bounds(int index, int size, int insertion) {
  if (index < 0 || index >= size + insertion) {
    map_error("IndexOutOfBoundsException");
  }
}

static zx_value object_array_remove(zx_value self, int index) {
  int size = u_num(self, "size");
  object_array_bounds(index, size, 0);
  zx_value items = u_get(self, "items"), value = u_at(items, index);
  if (zxv_truth(u_get(self, "ordered"))) {
    zxv_method3(items, "copyWithin", zxv_number(index), zxv_number(index + 1),
                zxv_number(size));
  } else {
    zxv_set(items, zxv_number(index), u_at(items, size - 1));
  }
  zxv_set(items, zxv_number(size - 1), zxv_null());
  u_number(self, "size", size - 1);
  return value;
}

enum {
  O_ADD,
  O_ADD_ALL,
  O_GET,
  O_SET,
  O_INSERT,
  O_SWAP,
  O_CONTAINS,
  O_INDEX,
  O_LAST,
  O_REMOVE_VALUE,
  O_REMOVE_INDEX,
  O_REMOVE_RANGE,
  O_POP,
  O_PEEK,
  O_FIRST,
  O_EMPTY,
  O_NOT_EMPTY,
  O_CLEAR,
  O_SHRINK,
  O_ENSURE,
  O_SET_SIZE,
  O_REVERSE,
  O_TRUNCATE,
  O_TO_ARRAY,
  O_REMOVE_ALL,
  O_EQUAL,
  O_IDENTICAL,
  O_HASH,
  O_SORT,
  O_CONTAINS_ALL,
  O_CONTAINS_ANY,
  O_INSERT_RANGE,
  O_REPLACE_FIRST,
  O_REPLACE_ALL,
  O_RANKED,
  O_RANKED_INDEX
};

static zx_value object_array_compare_pair(zx_value comparator, zx_value a, zx_value b) {
  if (!u_is_undefined(comparator)) {
    return u_is_function(comparator) ? zxv_call2(comparator, a, b)
                                     : zxv_call2(u_get(comparator, "compare"), a, b);
  }
  if (u_is_null(a) || u_is_null(b)) {
    map_error("NullPointerException");
  }
  if (u_is_function(u_get(a, "compareTo"))) {
    return zxv_call1(u_get(a, "compareTo"), b);
  }
  return zxv_number(zxv_equal(a, b) ? 0 : zxv_less_equal(a, b) ? -1 : 1);
}

static zx_value object_array_compare(zx_value comparator, zx_value args) {
  return object_array_compare_pair(comparator, u_at(args, 0), u_at(args, 1));
}

#include "ranking.h"

static zx_value object_array_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), items = u_get(self, "items"), first = u_at(args, 0),
           second = u_at(args, 1);
  int op = u_int(binding, 1), size = u_num(self, "size"), index = u_value_number(first);
  if (op == O_ADD) {
    int count = zxv_length(args);
    while (count && u_is_undefined(u_at(args, count - 1))) {
      count--;
    }
    if (count == 4 && size + count > zxv_length(items)) {
      zx_value resized = zxv_method0(items, "slice");
      int capacity = (int)(size * 1.8f);
      if (capacity < 8) {
        capacity = 8;
      }
      if (capacity < size + count) {
        capacity = size + count;
      }
      while (zxv_length(resized) < capacity) {
        u_push(resized, zxv_null());
      }
      items = resized;
      u_set(self, "items", items);
    } else {
      items = object_array_reserve(self, size + count);
    }
    for (int i = 0; i < count; i++) {
      zxv_set(items, zxv_number(size + i), u_at(args, i));
    }
    u_number(self, "size", size + count);
    return zxv_undefined();
  }
  if (op == O_GET || op == O_SET) {
    object_array_bounds(index, size, 0);
    if (op == O_GET) {
      return u_at(items, index);
    }
    zxv_set(items, zxv_number(index), second);
    return zxv_undefined();
  }
  if (op == O_INSERT || op == O_INSERT_RANGE) {
    object_array_bounds(index, size, 1);
    int count = op == O_INSERT ? 1 : u_value_number(second);
    if (count < 0) {
      map_error("ArrayIndexOutOfBoundsException");
    }
    items = object_array_reserve(self, size + count);
    if (op == O_INSERT_RANGE || zxv_truth(u_get(self, "ordered"))) {
      zxv_method3(items, "copyWithin", zxv_number(index + count), zxv_number(index),
                  zxv_number(size));
    } else {
      zxv_set(items, zxv_number(size), u_at(items, index));
    }
    if (op == O_INSERT) {
      zxv_set(items, zxv_number(index), second);
    }
    u_number(self, "size", size + count);
    return zxv_undefined();
  }
  if (op == O_SWAP) {
    int other = u_value_number(second);
    object_array_bounds(index, size, 0);
    object_array_bounds(other, size, 0);
    zx_value value = u_at(items, index);
    zxv_set(items, zxv_number(index), u_at(items, other));
    zxv_set(items, zxv_number(other), value);
    return zxv_undefined();
  }
  if (op == O_CONTAINS || op == O_INDEX || op == O_LAST || op == O_REMOVE_VALUE) {
    int found = object_array_index(self, first, zxv_truth(second), op == O_LAST);
    if (op == O_INDEX || op == O_LAST) {
      return zxv_number(found);
    }
    if (op == O_REMOVE_VALUE && found >= 0) {
      object_array_remove(self, found);
    }
    return zxv_boolean(found >= 0);
  }
  if (op == O_REMOVE_INDEX) {
    return object_array_remove(self, index);
  }
  if (op == O_POP || op == O_PEEK || op == O_FIRST) {
    if (!size) {
      map_error("IllegalStateException");
    }
    if (op == O_FIRST) {
      return u_at(items, 0);
    }
    zx_value value = u_at(items, size - 1);
    if (op == O_POP) {
      zxv_set(items, zxv_number(size - 1), zxv_null());
      u_number(self, "size", size - 1);
    }
    return value;
  }
  if (op == O_EMPTY || op == O_NOT_EMPTY) {
    return zxv_boolean((size == 0) == (op == O_EMPTY));
  }
  if (op == O_CLEAR || op == O_TRUNCATE || op == O_SET_SIZE) {
    int next = op == O_CLEAR      ? 0
               : op == O_TRUNCATE ? (index < size ? index : size)
                                  : index;
    if (next < 0) {
      map_error("IllegalArgumentException");
    }
    if (op == O_SET_SIZE && next > zxv_length(items)) {
      zx_value resized = zxv_method0(items, "slice");
      int capacity = next < 8 ? 8 : next;
      while (zxv_length(resized) < capacity) {
        u_push(resized, zxv_null());
      }
      items = resized;
      u_set(self, "items", items);
    }
    for (int i = next; i < size; i++) {
      zxv_set(items, zxv_number(i), zxv_null());
    }
    u_number(self, "size", next);
    return op == O_SET_SIZE ? items : zxv_undefined();
  }
  if (op == O_SHRINK) {
    if (zxv_length(items) > size) {
      items = zxv_method2(items, "slice", zxv_number(0), zxv_number(size));
      u_set(self, "items", items);
    }
    return items;
  }
  if (op == O_ENSURE) {
    if (index < 0) {
      map_error("IllegalArgumentException");
    }
    return object_array_reserve(self, size + index);
  }
  if (op == O_TO_ARRAY) {
    if (array_type(first)) {
      zx_value result = array_supply(first, size);
      if (zxv_length(result) < size) {
        map_error("ArrayIndexOutOfBoundsException");
      }
      for (int i = 0; i < size; i++) {
        zxv_set(result, zxv_number(i), u_at(items, i));
      }
      return result;
    }
    return zxv_method2(items, "slice", zxv_number(0), zxv_number(size));
  }
  if (op == O_REVERSE || op == O_SORT) {
    return rank_range(items, first, 0, size, op == O_REVERSE);
  }
  if (op == O_RANKED || op == O_RANKED_INDEX) {
    int rank = u_int(args, 1);
    if (rank < 1) {
      map_error("GdxRuntimeException");
    }
    int selected = rank_index(items, first, rank, size, 0);
    return op == O_RANKED ? u_at(items, selected) : zxv_number(selected);
  }
  if (op == O_ADD_ALL) {
    if (gdx_gives_values(args)) {
      first = args;
      second = zxv_undefined();
    }
    zx_value source = zxv_is_array(first) ? first : u_get(first, "items");
    int available = zxv_is_array(first) ? zxv_length(first) : u_num(first, "size"),
        offset = u_is_undefined(second) ? 0 : u_value_number(second),
        count = u_is_undefined(second) ? available : u_at_number(args, 2);
    if (offset < 0 || count < 0 || offset + count > available) {
      map_error("IllegalArgumentException");
    }
    items = object_array_reserve(self, size + count);
    for (int i = 0; i < count; i++) {
      zxv_set(items, zxv_number(size + i), u_at(source, offset + i));
    }
    u_number(self, "size", size + count);
    return zxv_undefined();
  }
  if (op == O_REMOVE_RANGE) {
    int end = u_value_number(second);
    object_array_bounds(index, size, 0);
    object_array_bounds(end, size, 0);
    if (index > end) {
      map_error("IndexOutOfBoundsException");
    }
    int count = end - index + 1;
    int from = zxv_truth(u_get(self, "ordered"))
                   ? end + 1
                   : (size - count > end + 1 ? size - count : end + 1);
    zxv_method3(items, "copyWithin", zxv_number(index), zxv_number(from),
                zxv_number(size));
    for (int i = size - count; i < size; i++) {
      zxv_set(items, zxv_number(i), zxv_null());
    }
    u_number(self, "size", size - count);
    return zxv_undefined();
  }
  if (op == O_REMOVE_ALL || op == O_CONTAINS_ALL || op == O_CONTAINS_ANY) {
    zx_value source = u_get(first, "items");
    int count = u_num(first, "size"), changed = 0;
    for (int i = 0; i < count; i++) {
      int found = object_array_index(self, u_at(source, i), zxv_truth(second), 0);
      if (op == O_CONTAINS_ALL && found < 0) {
        return zxv_boolean(0);
      }
      if (op == O_CONTAINS_ANY && found >= 0) {
        return zxv_boolean(1);
      }
      if (op == O_REMOVE_ALL && found >= 0) {
        object_array_remove(self, found);
        changed = 1;
      }
    }
    return zxv_boolean(op == O_CONTAINS_ALL || (op == O_REMOVE_ALL && changed));
  }
  if (op == O_REPLACE_FIRST || op == O_REPLACE_ALL) {
    int count = 0, identity = zxv_truth(second);
    zx_value replacement = u_at(args, 2);
    for (int i = 0; i < size; i++) {
      if (map_equal(first, u_at(items, i), identity)) {
        zxv_set(items, zxv_number(i), replacement);
        count++;
        if (op == O_REPLACE_FIRST) {
          break;
        }
      }
    }
    return op == O_REPLACE_FIRST ? zxv_boolean(count > 0) : zxv_number(count);
  }
  if (op == O_EQUAL || op == O_IDENTICAL) {
    if (zxv_equal(self, first)) {
      return zxv_boolean(1);
    }
    if (!u_is_object(first) || !zxv_truth(u_get(first, "__gdxObjectArray")) ||
        !zxv_truth(u_get(self, "ordered")) || !zxv_truth(u_get(first, "ordered")) ||
        u_num(first, "size") != size) {
      return zxv_boolean(0);
    }
    for (int i = 0; i < size; i++) {
      if (!map_equal(u_at(items, i), u_at(u_get(first, "items"), i),
                     op == O_IDENTICAL)) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  }
  if (op == O_HASH) {
    if (!zxv_truth(u_get(self, "ordered"))) {
      return u_get(self, "__gdxIdentityHash");
    }
    uint32_t hash = 1;
    for (int i = 0; i < size; i++) {
      hash = hash * 31 + map_hash(u_at(items, i));
    }
    return zxv_number(gdx_i32(hash));
  }
  return zxv_undefined();
}

static zx_value object_array_new(zx_value args) {
  static unsigned identity = 0;
  zx_value self = zxv_object(), first = u_at(args, 0), items = zxv_array(),
           source = zxv_undefined(), type = array_type(first) ? first : u_at(args, 2);
  int capacity = 16, size = 0, ordered = 1;
  if (array_type(type)) {
    /* new Array(type) or new Array(ordered, capacity, type) */
    if (!zxv_equal(type, first)) {
      ordered = zxv_truth(first);
      capacity = u_int(args, 1);
    }
    items = array_supply(type, capacity);
    capacity = 0;
  } else if (zxv_is_array(first)) {
    source = first;
    size = capacity = zxv_length(first);
  } else if (u_is_object(first)) {
    source = u_get(first, "items");
    size = capacity = u_num(first, "size");
    ordered = zxv_truth(u_get(first, "ordered"));
  } else if (zxv_is_array(u_at(args, 1))) {
    ordered = zxv_truth(first);
    zx_value input = u_at(args, 1);
    int start = u_at_number(args, 2);
    size = capacity = u_at_number(args, 3);
    if (start < 0 || capacity < 0) {
      map_error("ArrayIndexOutOfBoundsException");
    }
    source =
        zxv_method2(input, "slice", zxv_number(start), zxv_number(start + capacity));
    while (zxv_length(source) < capacity) {
      u_push(source, zxv_null());
    }
  } else if (!u_is_undefined(u_at(args, 1))) {
    ordered = zxv_truth(first);
    capacity = u_at_number(args, 1);
  } else if (!u_is_undefined(first)) {
    capacity = u_value_number(first);
  }
  if (capacity < 0) {
    map_error("NegativeArraySizeException");
  }
  for (int i = 0; i < capacity; i++) {
    u_push(items, i < size ? u_at(source, i) : zxv_null());
  }
  u_set(self, "items", items);
  u_number(self, "size", size);
  u_set(self, "ordered", zxv_boolean(ordered));
  gdx_array_random_bind(self, zxv_null());
  u_set(self, "select", zxv_bind(array_select, self));
  u_set(self, "toString", u_bind(gdx_array_string, self, 0, 0));
  u_set(self, "iterator", zxv_bind(indexed_acquire, self));
  u_set(self, "__gdxObjectArray", zxv_boolean(1));
  u_number(self, "__gdxIdentityHash", ++identity);
  const char *names[] = {"add",         "addAll",         "get",
                         "set",         "insert",         "swap",
                         "contains",    "indexOf",        "lastIndexOf",
                         "removeValue", "removeIndex",    "removeRange",
                         "pop",         "peek",           "first",
                         "isEmpty",     "notEmpty",       "clear",
                         "shrink",      "ensureCapacity", "setSize",
                         "reverse",     "truncate",       "toArray",
                         "removeAll",   "equals",         "equalsIdentity",
                         "hashCode",    "sort",           "containsAll",
                         "containsAny", "insertRange",    "replaceFirst",
                         "replaceAll",  "selectRanked",   "selectRankedIndex"};
  for (int i = 0; i <= O_RANKED_INDEX; i++) {
    u_set(self, names[i], u_bind(object_array_method, self, i, 0));
  }
  return gdx_identify(self, GDX_UTIL "Array");
}

static zx_value object_array_constructor(zx_value binding, zx_value args) {
  return object_array_new(args);
}

static zx_value object_array_with(zx_value binding, zx_value args) {
  return object_array_new(zxv_list(gdx_items(args)));
}
#endif
