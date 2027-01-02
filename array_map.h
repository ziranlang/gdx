#ifndef GDX_ARRAY_MAP_H
#define GDX_ARRAY_MAP_H

/* ArrayMap allows duplicate keys and exposes both backing arrays. Never
 * cache an index or take a snapshot for iteration. */
static int array_map_index(zx_value map, int values, zx_value target, int identity,
                           int last) {
  zx_value items = u_get(map, values ? "values" : "keys");
  return object_items_index(items, u_num(map, "size"), target, identity, last);
}

static void array_map_resize(zx_value map, int capacity) {
  if (capacity < 0) {
    map_error("NegativeArraySizeException");
  }
  for (int v = 0; v < 2; v++) {
    const char *name = v ? "values" : "keys";
    zx_value items =
        zxv_method2(u_get(map, name), "slice", zxv_number(0), zxv_number(capacity));
    gdx_extend(items, capacity, zxv_null());
    u_set(map, name, items);
  }
}

static int array_map_capacity(int size, int minimum) {
  double grown = size * 1.75f;
  if (grown > 2147483647.0) {
    map_error("OutOfMemoryError");
  }
  int capacity = (int)grown;
  if (capacity < 8) {
    capacity = 8;
  }
  return capacity < minimum ? minimum : capacity;
}

static void array_map_delete(zx_value map, int index) {
  int size = u_num(map, "size");
  if (index >= size) {
    gdx_raise("IndexOutOfBoundsException", "#", index, 0, 0);
  }
  u_number(map, "size", size - 1);
  /* Java decrements size before the array operation detects a negative index. */
  if (index < 0) {
    map_error("ArrayIndexOutOfBoundsException");
  }
  for (int v = 0; v < 2; v++) {
    zx_value items = u_get(map, v ? "values" : "keys");
    if (zxv_truth(u_get(map, "ordered"))) {
      zxv_method3(items, "copyWithin", zxv_number(index), zxv_number(index + 1),
                  zxv_number(size));
    } else {
      zxv_set(items, zxv_number(index), u_at(items, size - 1));
    }
    zxv_set(items, zxv_number(size - 1), zxv_null());
  }
}

enum {
  AM_PUT,
  AM_MISSING,
  AM_INSERT,
  AM_ALL,
  AM_GET,
  AM_KEY,
  AM_KEY_AT,
  AM_VALUE_AT,
  AM_FIRST_KEY,
  AM_FIRST_VALUE,
  AM_PEEK_KEY,
  AM_PEEK_VALUE,
  AM_SET_KEY,
  AM_SET_VALUE,
  AM_HAS_KEY,
  AM_HAS_VALUE,
  AM_KEY_INDEX,
  AM_VALUE_INDEX,
  AM_REMOVE_KEY,
  AM_REMOVE_VALUE,
  AM_REMOVE_INDEX,
  AM_EMPTY,
  AM_NONEMPTY,
  AM_CLEAR,
  AM_SHRINK,
  AM_ENSURE,
  AM_REVERSE,
  AM_SHUFFLE,
  AM_TRUNCATE,
  AM_HASH,
  AM_EQUALS,
  AM_IDENTITY,
  AM_TEXT,
  AM_ENTRIES,
  AM_ITERATOR,
  AM_KEYS,
  AM_VALUES
};

static zx_value array_map_write(zx_value map, int op, zx_value args) {
  int insert = op == AM_INSERT;
  zx_value key = u_at(args, insert ? 1 : 0), value = u_at(args, insert ? 2 : 1);
  int indexed = insert || zxv_length(args) == 3;
  int index = indexed ? u_int(args, insert ? 0 : 2) : -1;
  int old = insert ? -1 : array_map_index(map, 0, key, 0, 0);
  if (old >= 0 && op == AM_MISSING) {
    return u_at(u_get(map, "values"), old);
  }
  if (old >= 0 && indexed) {
    array_map_delete(map, old);
  }
  int size = u_num(map, "size");
  if (!indexed) {
    index = old < 0 ? size : old;
  }
  if (index < 0 || index > size) {
    gdx_raise("IndexOutOfBoundsException", "#", index, 0, 0);
  }
  if (old < 0 && size == zxv_length(u_get(map, "keys"))) {
    array_map_resize(map, array_map_capacity(size, size + 1));
  }
  for (int v = 0; v < 2; v++) {
    zx_value items = u_get(map, v ? "values" : "keys");
    if (indexed && index < size) {
      if (!insert || zxv_truth(u_get(map, "ordered"))) {
        zxv_method3(items, "copyWithin", zxv_number(index + 1), zxv_number(index),
                    zxv_number(size));
      } else {
        zxv_set(items, zxv_number(size), u_at(items, index));
      }
    }
    zxv_set(items, zxv_number(index), v ? value : key);
  }
  if (indexed || old < 0) {
    u_number(map, "size", size + 1);
  }
  return insert ? zxv_undefined() : op == AM_MISSING ? zxv_null() : zxv_number(index);
}

static void array_map_append(zx_value map, zx_value args) {
  zx_value source = u_at(args, 0);
  int size = u_num(map, "size"), available = u_num(source, "size");
  int offset = zxv_length(args) == 1 ? 0 : u_int(args, 1);
  int count = zxv_length(args) == 1 ? available : u_int(args, 2);
  gdx_need_part("offset + length", offset, count, available);
  if (count > 2147483647 - size) {
    map_error("OutOfMemoryError");
  }
  /* Upstream's growth calculation subtracts the source offset. Check the
   * actual destination extent too before writing either array. */
  int needed = size + count - offset;
  if (needed >= zxv_length(u_get(map, "keys"))) {
    array_map_resize(map, array_map_capacity(needed, needed));
  }
  if (size + count > zxv_length(u_get(map, "keys"))) {
    map_error("ArrayIndexOutOfBoundsException");
  }
  for (int v = 0; v < 2; v++) {
    const char *name = v ? "values" : "keys";
    zx_value src = u_get(source, name), dest = u_get(map, name);
    for (int i = 0; i < count; i++) {
      zxv_set(dest, zxv_number(size + i), u_at(src, offset + i));
    }
  }
  u_number(map, "size", size + count);
}

static zx_value array_map_compare(zx_value map, int op, zx_value other) {
  int size = u_num(map, "size");
  zx_value keys = u_get(map, "keys"), values = u_get(map, "values");
  if (op == AM_EQUALS || op == AM_IDENTITY) {
    if (zxv_equal(map, other)) {
      return zxv_boolean(1);
    }
    if (!u_is_object(other) || !zxv_truth(u_get(other, "__arrayMap")) ||
        size != u_num(other, "size")) {
      return zxv_boolean(0);
    }
    for (int i = 0; i < size; i++) {
      int pos = array_map_index(other, 0, u_at(keys, i), 0, 1);
      if (pos < 0 || !map_equal(u_at(values, i), u_at(u_get(other, "values"), pos),
                                op == AM_IDENTITY)) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  }
  if (op == AM_HASH) {
    uint32_t hash = 0;
    for (int i = 0; i < size; i++) {
      hash += map_hash(u_at(keys, i)) * 31u + map_hash(u_at(values, i));
    }
    return zxv_number(gdx_i32(hash));
  }
  zx_value parts = zxv_array();
  for (int i = 0; i < size; i++) {
    zx_value key = gdx_element_text(u_at(keys, i)),
             value = gdx_element_text(u_at(values, i));
    u_push(parts, zxv_concat(zxv_concat(key, zxv_string("=")), value));
  }
  zx_value body = gdx_join_elements(parts, zxv_string(", "));
  return zxv_concat(zxv_concat(zxv_string("{"), body), zxv_string("}"));
}

static zx_value array_map_cursor_method(zx_value binding, zx_value args) {
  zx_value cursor = u_at(binding, 0), map = u_get(cursor, "__map");
  int op = u_int(binding, 1), mode = u_num(cursor, "__mode");
  int index = u_num(cursor, "__index"), size = u_num(map, "size");
  if (op == I_SELF) {
    return cursor;
  }
  if (op == I_RESET) {
    u_number(cursor, "__index", 0);
    return zxv_undefined();
  }
  if (op == I_REMOVE) {
    u_number(cursor, "__index", index - 1);
    array_map_delete(map, index - 1);
    return zxv_undefined();
  }
  zx_value items = u_get(map, mode == 1 ? "keys" : "values");
  if (op == I_ARRAY) {
    /* Both toArray overloads leave the cursor in place. */
    zx_value target = u_at(args, 0);
    if (u_is_undefined(target)) {
      target = object_array_new(zxv_list(zxv_number(size - index)));
    }
    zxv_method3(target, "addAll", items, zxv_number(index), zxv_number(size - index));
    return target;
  }
  if (op == I_NEXT && index >= size) {
    gdx_raise("NoSuchElementException", "#", index, 0, 0);
  }
  if (!zxv_truth(u_get(cursor, "__valid"))) {
    map_nested();
  }
  if (op == I_HAS) {
    return zxv_boolean(index < size);
  }
  u_number(cursor, "__index", index + 1);
  if (mode) {
    return u_at(items, index);
  }
  zx_value entry = u_get(cursor, "__entry");
  u_set(entry, "key", u_at(u_get(map, "keys"), index));
  u_set(entry, "value", u_at(items, index));
  return entry;
}

static zx_value array_map_cursor(zx_value map, int mode, zx_value cursor) {
  if (u_is_undefined(u_get(cursor, "__map"))) {
    u_set(cursor, "__map", map);
    u_number(cursor, "__mode", mode);
    if (!mode) {
      zx_value entry = zxv_object();
      u_set(entry, "toString", u_bind(map_entry_text, entry, M_OBJECT, 0));
      u_set(cursor, "__entry", entry);
    }
    static const char *const methods[] = {"next",   "hasNext", "iterator",
                                          "remove", "reset",   "toArray"};
    for (int i = 0; i <= (mode ? I_ARRAY : I_RESET); i++) {
      u_set(cursor, methods[i], u_bind(array_map_cursor_method, cursor, i, 0));
    }
    static const char *const views[] = {".Entries", ".Keys", ".Values"};
    cursor_identify(cursor, GDX_UTIL "ArrayMap", views[mode]);
  }
  u_number(cursor, "__index", 0);
  return cursor;
}

static zx_value array_map_cursor_new(zx_value mode, zx_value args) {
  return array_map_cursor(u_at(args, 0), zxv_as_number(mode),
                          zxv_record("__valid", zxv_boolean(1)));
}

static void array_map_permute(zx_value map, int shuffle, int size) {
  zx_value stream =
      shuffle ? u_get(zxv_import("./math.c", "MathUtils"), "random") : zxv_undefined();
  for (int i = size - 1; i >= (shuffle ? 0 : size - size / 2); i--) {
    int other = shuffle ? gdx_random_index(stream, i + 1) : size - 1 - i;
    for (int v = 0; v < 2; v++) {
      zx_value items = u_get(map, v ? "values" : "keys"), tmp = u_at(items, i);
      zxv_set(items, zxv_number(i), u_at(items, other));
      zxv_set(items, zxv_number(other), tmp);
    }
  }
}

static zx_value array_map_method(zx_value binding, zx_value args) {
  zx_value map = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  int op = u_int(binding, 1), size = u_num(map, "size");
  zx_value keys = u_get(map, "keys"), values = u_get(map, "values");
  int capacity = zxv_length(keys);
  switch (op) {
  case AM_PUT:
  case AM_MISSING:
  case AM_INSERT:
    return array_map_write(map, op, args);
  case AM_ALL:
    array_map_append(map, args);
    break;
  case AM_GET:
  case AM_KEY:
  case AM_HAS_KEY:
  case AM_HAS_VALUE:
  case AM_KEY_INDEX:
  case AM_VALUE_INDEX:
  case AM_REMOVE_KEY:
  case AM_REMOVE_VALUE: {
    int by_value = op == AM_KEY || op == AM_HAS_VALUE || op == AM_VALUE_INDEX ||
                   op == AM_REMOVE_VALUE;
    int index = array_map_index(map, by_value, first, by_value && zxv_truth(second),
                                op == AM_GET || op == AM_KEY);
    if (op == AM_KEY_INDEX || op == AM_VALUE_INDEX) {
      return zxv_number(index);
    }
    if (op == AM_HAS_KEY || op == AM_HAS_VALUE) {
      return zxv_boolean(index >= 0);
    }
    if (op == AM_GET && index < 0 && !u_is_undefined(second)) {
      return second;
    }
    zx_value result = index < 0 ? zxv_null() : u_at(by_value ? keys : values, index);
    if (index >= 0 && (op == AM_REMOVE_KEY || op == AM_REMOVE_VALUE)) {
      array_map_delete(map, index);
    }
    return op == AM_REMOVE_VALUE ? zxv_boolean(index >= 0) : result;
  }
  case AM_KEY_AT:
  case AM_VALUE_AT:
  case AM_SET_KEY:
  case AM_SET_VALUE: {
    int index = u_int(args, 0);
    if (index >= size) {
      gdx_raise("IndexOutOfBoundsException", "#", index, 0, 0);
    }
    if (index < 0) {
      gdx_no_item(index, capacity);
    }
    zx_value items = op == AM_KEY_AT || op == AM_SET_KEY ? keys : values;
    if (op == AM_KEY_AT || op == AM_VALUE_AT) {
      return u_at(items, index);
    }
    zxv_set(items, first, second);
    break;
  }
  case AM_FIRST_KEY:
  case AM_FIRST_VALUE:
  case AM_PEEK_KEY:
  case AM_PEEK_VALUE: {
    int peek = op == AM_PEEK_KEY || op == AM_PEEK_VALUE;
    if (!size && peek) {
      gdx_no_item(-1, capacity);
    }
    if (!size) {
      gdx_raise("IllegalStateException", "Map is empty.", 0, 0, 0);
    }
    return u_at(op == AM_FIRST_KEY || op == AM_PEEK_KEY ? keys : values,
                peek ? size - 1 : 0);
  }
  case AM_REMOVE_INDEX:
    array_map_delete(map, u_int(args, 0));
    break;
  case AM_EMPTY:
  case AM_NONEMPTY:
    return zxv_boolean(op == AM_EMPTY ? size == 0 : size > 0);
  case AM_SHRINK:
    if (size != capacity) {
      array_map_resize(map, size);
    }
    break;
  case AM_ENSURE: {
    int extra = u_int(args, 0);
    gdx_need_room(extra);
    if (extra > 2147483647 - size) {
      map_error("OutOfMemoryError");
    }
    if (size + extra > capacity) {
      array_map_resize(map, array_map_capacity(size, size + extra));
    }
    break;
  }
  case AM_CLEAR:
  case AM_TRUNCATE: {
    if (op == AM_CLEAR && !u_is_undefined(first) && u_int(args, 0) < capacity) {
      u_number(map, "size", 0);
      array_map_resize(map, u_int(args, 0));
      break;
    }
    int keep = op == AM_CLEAR ? 0 : u_int(args, 0);
    gdx_need_size(keep);
    if (keep >= size) {
      break;
    }
    zxv_method3(keys, "fill", zxv_null(), zxv_number(keep), zxv_number(size));
    zxv_method3(values, "fill", zxv_null(), zxv_number(keep), zxv_number(size));
    u_number(map, "size", keep);
    break;
  }
  case AM_REVERSE:
  case AM_SHUFFLE:
    array_map_permute(map, op == AM_SHUFFLE, size);
    break;
  case AM_KEYS:
    return array_map_cursor(map, 1, iterator_acquire(map, "__keysIterator"));
  case AM_VALUES:
    return array_map_cursor(map, 2, iterator_acquire(map, "__valuesIterator"));
  case AM_ENTRIES:
  case AM_ITERATOR:
    return array_map_cursor(map, 0, iterator_acquire(map, "__entriesIterator"));
  default:
    return array_map_compare(map, op, first);
  }
  return zxv_undefined();
}

static zx_value array_map_new(zx_value binding, zx_value args) {
  zx_value map = zxv_record("__arrayMap", zxv_boolean(1), "size", zxv_number(0));
  zx_value source = u_at(args, 0);
  if (u_is_object(source) && zxv_truth(u_get(source, "__arrayMap"))) {
    u_set(map, "ordered", u_get(source, "ordered"));
    u_set(map, "size", u_get(source, "size"));
    u_set(map, "keys", zxv_method0(u_get(source, "keys"), "slice"));
    u_set(map, "values", zxv_method0(u_get(source, "values"), "slice"));
  } else if (array_type(source) || array_type(u_at(args, 2))) {
    /* The short form is unordered, unlike every other constructor. */
    int full = !array_type(source), capacity = full ? u_int(args, 1) : 16;
    u_set(map, "ordered", zxv_boolean(full && zxv_truth(source)));
    u_set(map, "keys", array_supply(u_at(args, full ? 2 : 0), capacity));
    u_set(map, "values", array_supply(u_at(args, full ? 3 : 1), capacity));
  } else {
    int explicit_order = !u_is_undefined(u_at(args, 1));
    int capacity = u_is_undefined(source) ? 16 : u_int(args, explicit_order ? 1 : 0);
    u_set(map, "ordered", explicit_order ? source : zxv_boolean(1));
    u_set(map, "keys", zxv_array());
    u_set(map, "values", zxv_array());
    array_map_resize(map, capacity);
  }

  zx_value shared;
  if (gdx_class(map, "array_map", 0, &shared)) {
    static const char *const methods[] = {
        "put",          "putMissing",     "insert",      "putAll",
        "get",          "getKey",         "getKeyAt",    "getValueAt",
        "firstKey",     "firstValue",     "peekKey",     "peekValue",
        "setKey",       "setValue",       "containsKey", "containsValue",
        "indexOfKey",   "indexOfValue",   "removeKey",   "removeValue",
        "removeIndex",  "isEmpty",        "notEmpty",    "clear",
        "shrink",       "ensureCapacity", "reverse",     "shuffle",
        "truncate",     "hashCode",       "equals",      "equalsIdentity",
        "toString",     "entries",        "iterator",    "keyIterator",
        "valueIterator"};
    for (int i = 0; i <= AM_VALUES; i++) {
      gdx_share(shared, methods[i], array_map_method, i, 0);
    }
    gdx_identify(shared, GDX_UTIL "ArrayMap");
  }

  return map;
}
#endif
