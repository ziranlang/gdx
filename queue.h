/* libGDX 1.14.2 Queue.java (Apache-2.0, see LIBGDX-LICENSE). Logical
 * indices start at the head of a circular portable array. */
enum {
  Q_ADD_FIRST,
  Q_ADD_LAST,
  Q_RESERVE,
  Q_REMOVE_FIRST,
  Q_REMOVE_LAST,
  Q_INDEX,
  Q_REMOVE_VALUE,
  Q_REMOVE_INDEX,
  Q_NOT_EMPTY,
  Q_EMPTY,
  Q_FIRST,
  Q_LAST,
  Q_GET,
  Q_CLEAR,
  Q_ITERATOR,
  Q_STRING,
  Q_HASH,
  Q_EQUAL,
  Q_IDENTITY
};

static zx_value queue_item(zx_value queue, int index) {
  zx_value items = u_get(queue, "__queueItems");
  int head = u_num(queue, "__head");
  return u_at(items, (head + index) % zxv_length(items));
}

static zx_value queue_resize(zx_value queue, int capacity) {
  int size = u_num(queue, "size");
  zx_value items = zxv_array();
  for (int i = 0; i < size; i++) {
    u_push(items, queue_item(queue, i));
  }
  while (zxv_length(items) < capacity) {
    u_push(items, zxv_null());
  }
  u_number(queue, "__head", 0);
  u_set(queue, "__queueItems", items);
  return items;
}

static zx_value queue_remove(zx_value queue, int index) {
  int size = u_num(queue, "size"), head = u_num(queue, "__head");
  object_array_bounds(index, size, 0);
  zx_value items = u_get(queue, "__queueItems");
  int length = zxv_length(items), slot = (head + index) % length;
  zx_value value = u_at(items, slot);
  /* Move the contiguous segment on one side of the gap. Endpoint removals
   * never move data, even for a full or wrapped queue. */
  if (slot >= head && (head + size > length || index < size / 2)) {
    if (index) {
      zxv_method3(items, "copyWithin", zxv_number(head + 1), zxv_number(head),
                  zxv_number(slot));
    }
    zxv_set(items, zxv_number(head), zxv_null());
    u_number(queue, "__head", (head + 1) % length);
  } else {
    int last = (head + size - 1) % length;
    if (slot != last) {
      zxv_method3(items, "copyWithin", zxv_number(slot), zxv_number(slot + 1),
                  zxv_number(last + 1));
    }
    zxv_set(items, zxv_number(last), zxv_null());
  }
  u_number(queue, "size", size - 1);
  return value;
}

enum { QI_HAS, QI_NEXT, QI_REMOVE, QI_RESET, QI_SELF };

static zx_value queue_iterator_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), queue = u_get(self, "queue");
  int index = u_num(self, "index"), op = u_int(binding, 1);
  if (op == QI_SELF) {
    return self;
  }
  if (op == QI_RESET) {
    u_number(self, "index", 0);
    return zxv_undefined();
  }
  if (op == QI_REMOVE) {
    if (!zxv_truth(u_get(self, "allowRemove"))) {
      map_error("GdxRuntimeException");
    }
    u_number(self, "index", --index);
    queue_remove(queue, index);
    return zxv_undefined();
  }
  int size = u_num(queue, "size");
  if (op == QI_NEXT && index >= size) {
    map_error("NoSuchElementException");
  }
  if (!zxv_truth(u_get(self, "valid"))) {
    map_error("GdxRuntimeException");
  }
  if (op == QI_HAS) {
    return zxv_boolean(index < size);
  }
  u_number(self, "index", index + 1);
  object_array_bounds(index, size, 0);
  return queue_item(queue, index);
}

static zx_value queue_iterator_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object(), allow = u_at(args, 1);
  u_set(self, "queue", u_at(args, 0));
  u_set(self, "allowRemove", u_is_undefined(allow) ? zxv_boolean(1) : allow);
  u_set(self, "valid", zxv_boolean(1));
  u_number(self, "index", 0);
  const char *names[] = {"hasNext", "next", "remove", "reset", "iterator"};
  for (int i = 0; i <= QI_SELF; i++) {
    u_set(self, names[i], u_bind(queue_iterator_method, self, i, 0));
  }
  return self;
}

static zx_value queue_acquire(zx_value self, zx_value args) {
  zx_value queue = u_get(self, "queue"), allow = u_get(self, "allowRemove");
  if (u_is_undefined(queue)) {
    queue = self;
  }
  /* By default libGDX alternates between two cached iterators. A second
   * acquisition invalidates the preceding iterator until it is reused. */
  zx_value first = u_get(self, "__first"), second = u_get(self, "__second");
  if (u_is_undefined(first)) {
    zx_value params = zxv_list(queue, allow);
    first = queue_iterator_new(zxv_undefined(), params);
    second = queue_iterator_new(zxv_undefined(), params);
    u_set(self, "__first", first);
    u_set(self, "__second", second);
  }
  int use_second = zxv_truth(u_get(first, "valid"));
  zx_value active = use_second ? second : first;
  u_number(active, "index", 0);
  u_set(first, "valid", zxv_boolean(!use_second));
  u_set(second, "valid", zxv_boolean(use_second));
  return active;
}

static zx_value queue_iterable_new(zx_value binding, zx_value args) {
  zx_value self = zxv_record("queue", u_at(args, 0), "allowRemove", u_at(args, 1));
  u_set(self, "iterator", zxv_bind(queue_acquire, self));
  return self;
}

static zx_value queue_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), size = u_num(self, "size"), head = u_num(self, "__head");
  zx_value items = u_get(self, "__queueItems");
  int length = zxv_length(items);
  if (op == Q_ADD_FIRST || op == Q_ADD_LAST) {
    if (!length) {
      map_error("ArrayIndexOutOfBoundsException");
    }
    if (size == length) {
      length *= 2;
      items = queue_resize(self, length);
      head = 0;
    }
    int slot = (head + size) % length;
    if (op == Q_ADD_FIRST) {
      slot = (head + length - 1) % length;
      u_number(self, "__head", slot);
    }
    zxv_set(items, zxv_number(slot), first);
    u_number(self, "size", size + 1);
  } else if (op == Q_RESERVE) {
    int needed = gdx_i32(size + u_at_number(args, 0));
    if (needed > length) {
      queue_resize(self, needed);
    }
  } else if (op == Q_CLEAR) {
    for (int i = 0; i < size; i++) {
      zxv_set(items, zxv_number((head + i) % length), zxv_null());
    }
    u_number(self, "size", 0);
    u_number(self, "__head", 0);
  } else if (op == Q_EMPTY || op == Q_NOT_EMPTY) {
    return zxv_boolean(op == Q_EMPTY ? size == 0 : size > 0);
  } else if (op == Q_ITERATOR) {
    return queue_acquire(self, args);
  } else if (op == Q_INDEX || op == Q_REMOVE_VALUE) {
    int identity = zxv_truth(u_at(args, 1));
    for (int i = 0; i < size; i++) {
      if (map_equal(first, queue_item(self, i), identity)) {
        if (op == Q_INDEX) {
          return zxv_number(i);
        }
        queue_remove(self, i);
        return zxv_boolean(1);
      }
    }
    return op == Q_INDEX ? zxv_number(-1) : zxv_boolean(0);
  } else if (op == Q_EQUAL || op == Q_IDENTITY) {
    if (!u_is_object(first) || !zxv_is_array(u_get(first, "__queueItems")) ||
        u_num(first, "size") != size) {
      return zxv_boolean(0);
    }
    for (int i = 0; i < size; i++) {
      if (!map_equal(queue_item(self, i), queue_item(first, i), op == Q_IDENTITY)) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  } else if (op == Q_HASH) {
    uint32_t hash = size + 1;
    for (int i = 0; i < size; i++) {
      hash = hash * 31u + map_hash(queue_item(self, i));
    }
    return zxv_number((int32_t)hash);
  } else if (op == Q_STRING) {
    int brackets = u_is_undefined(first);
    zx_value parts = zxv_array();
    for (int i = 0; i < size; i++) {
      zx_value value = queue_item(self, i);
      u_push(parts, u_is_object(value) && u_is_function(u_get(value, "toString"))
                        ? zxv_method0(value, "toString")
                        : zxv_to_string(value));
    }
    zx_value text =
        zxv_method1(parts, "join", brackets ? zxv_string(", ") : zxv_to_string(first));
    return brackets ? zxv_concat(zxv_concat(zxv_string("["), text), zxv_string("]"))
                    : text;
  } else {
    int indexed = op == Q_GET || op == Q_REMOVE_INDEX;
    if (!indexed && !size) {
      map_error("NoSuchElementException");
    }
    int index =
        indexed ? u_int(args, 0) : (op == Q_LAST || op == Q_REMOVE_LAST ? size - 1 : 0);
    object_array_bounds(index, size, 0);
    if (op == Q_GET || op == Q_FIRST || op == Q_LAST) {
      return queue_item(self, index);
    }
    return queue_remove(self, index);
  }
  return zxv_undefined();
}

static zx_value queue_new(zx_value binding, zx_value args) {
  int capacity = u_is_undefined(u_at(args, 0)) ? 16 : u_int(args, 0);
  if (capacity < 0) {
    map_error("NegativeArraySizeException");
  }
  zx_value self = zxv_record("size", zxv_number(0));
  queue_resize(self, capacity);
  const char *names[] = {"addFirst",   "addLast", "ensureCapacity", "removeFirst",
                         "removeLast", "indexOf", "removeValue",    "removeIndex",
                         "notEmpty",   "isEmpty", "first",          "last",
                         "get",        "clear",   "iterator",       "toString",
                         "hashCode",   "equals",  "equalsIdentity"};
  for (int i = 0; i <= Q_IDENTITY; i++) {
    u_set(self, names[i], u_bind(queue_method, self, i, 0));
  }
  return self;
}
