#ifndef GDX_INDEXED_ITERATOR_H
#define GDX_INDEXED_ITERATOR_H

/* libGDX 1.14.2 Array, Queue and map projections normally cycle through two
 * iterators per view. An independently allocated cursor leaves both intact. */
static zx_value collections_settings;

static zx_value collections_new(zx_value binding, zx_value args) {
  return gdx_identify(zxv_object(), GDX_UTIL "Collections");
}

static zx_value iterator_acquire(zx_value owner, const char *slot) {
  if (zxv_truth(u_get(collections_settings, "allocateIterators"))) {
    return zxv_record("__valid", zxv_boolean(1));
  }
  zx_value pair = u_get(owner, slot);
  if (u_is_undefined(pair)) {
    pair = zxv_list(zxv_object(), zxv_object());
    u_set(owner, slot, pair);
  }
  zx_value first = u_at(pair, 0), second = u_at(pair, 1);
  int use_second = zxv_truth(u_get(first, "__valid"));
  u_set(first, "__valid", zxv_boolean(!use_second));
  u_set(second, "__valid", zxv_boolean(use_second));
  return use_second ? second : first;
}

/* Names a view after its owner, as "Queue.QueueIterator" or "IntMap.Keys". */
static zx_value cursor_identify(zx_value cursor, const char *owner, const char *view) {
  zx_value key = zxv_concat(zxv_string(owner), zxv_string(view));
  zxv_set(cursor, gdx_marker(key), zxv_boolean(1));
  u_set(cursor, "__gdxConcreteClass", key);
  return cursor;
}

enum { INDEXED_HAS, INDEXED_NEXT, INDEXED_REMOVE, INDEXED_RESET, INDEXED_SELF };

static zx_value indexed_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), source = u_get(self, "source");
  int index = u_num(self, "index"), op = u_int(binding, 1);
  if (op == INDEXED_SELF) {
    return self;
  }
  if (op == INDEXED_RESET) {
    u_number(self, "index", 0);
    return zxv_undefined();
  }
  if (op == INDEXED_REMOVE) {
    if (!zxv_truth(u_get(self, "allowRemove"))) {
      gdx_raise("GdxRuntimeException", "Remove not allowed.", 0, 0, 0);
    }
    u_number(self, "index", --index);
    zxv_method1(source, "removeIndex", zxv_number(index));
    return zxv_undefined();
  }
  int size = u_num(source, "size");
  if (op == INDEXED_NEXT && index >= size) {
    gdx_raise("NoSuchElementException", "#", index, 0, 0);
  }
  if (!zxv_truth(u_get(self, "__valid"))) {
    map_nested();
  }
  if (op == INDEXED_HAS) {
    return zxv_boolean(index < size);
  }
  u_number(self, "index", index + 1);
  return zxv_method1(source, "get", zxv_number(index));
}

static zx_value indexed_init(zx_value self, zx_value source, zx_value allow) {
  u_number(self, "index", 0);
  if (u_is_undefined(u_get(self, "source"))) {
    u_set(self, "source", source);
    u_set(self, "allowRemove", u_is_undefined(allow) ? zxv_boolean(1) : allow);
    static const char *const names[] = {"hasNext", "next", "remove", "reset",
                                        "iterator"};
    for (int i = 0; i <= INDEXED_SELF; i++) {
      u_set(self, names[i], u_bind(indexed_method, self, i, 0));
    }
    int queue = zxv_is_array(u_get(source, "__queueItems"));
    cursor_identify(self, queue ? GDX_UTIL "Queue.Queue" : GDX_UTIL "Array.Array",
                    "Iterator");
  }
  return self;
}

static zx_value indexed_iterator_new(zx_value binding, zx_value args) {
  zx_value self = zxv_record("__valid", zxv_boolean(1));
  return indexed_init(self, u_at(args, 0), u_at(args, 1));
}

static zx_value indexed_acquire(zx_value self, zx_value args) {
  zx_value source = u_get(self, "source");
  return indexed_init(iterator_acquire(self, "__indexedIterators"),
                      u_is_undefined(source) ? self : source,
                      u_get(self, "allowRemove"));
}

static zx_value indexed_iterable_new(zx_value binding, zx_value args) {
  zx_value self = zxv_record("source", u_at(args, 0), "allowRemove", u_at(args, 1));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "iterator", indexed_acquire);
  }
  zxv_set_prototype(self, methods);

  int queue = zxv_is_array(u_get(u_at(args, 0), "__queueItems"));
  return cursor_identify(self, queue ? GDX_UTIL "Queue.Queue" : GDX_UTIL "Array.Array",
                         "Iterable");
}
#endif
