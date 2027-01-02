#ifndef GDX_PREDICATES_H
#define GDX_PREDICATES_H

/* Predicate.java and AtomicQueue.java, libGDX 1.14.2 (Apache-2.0). */
#define PREDICATE_NAME GDX_UTIL "Predicate"
#define PREDICATE_ITERATOR PREDICATE_NAME ".PredicateIterator"
#define PREDICATE_ITERABLE PREDICATE_NAME ".PredicateIterable"

enum { PRED_HAS, PRED_NEXT, PRED_REMOVE, PRED_SET };

static zx_value predicate_source(zx_value source) {
  return u_is_function(u_get(source, "hasNext"))
             ? source
             : gdx_invoke(source, "iterator", zxv_array());
}

static int predicate_accepts(zx_value predicate, zx_value item) {
  return zxv_truth(u_is_function(predicate)
                       ? zxv_call1(predicate, item)
                       : gdx_invoke(predicate, "evaluate", zxv_list(item)));
}

static void predicate_reset(zx_value self, zx_value source, zx_value predicate) {
  u_set(self, "iterator", predicate_source(source));
  u_set(self, "predicate", predicate);
  u_set(self, "end", zxv_boolean(0));
  u_set(self, "peeked", zxv_boolean(0));
  u_set(self, "nextValue", zxv_null());
}

/* Null marks an empty lookahead, as in libGDX. hasNext() can therefore report
 * an accepted null element that next() then passes over. */
static int predicate_peek(zx_value self) {
  if (zxv_truth(u_get(self, "end"))) {
    return 0;
  }
  if (!u_is_null(u_get(self, "nextValue"))) {
    return 1;
  }
  u_set(self, "peeked", zxv_boolean(1));
  zx_value source = u_get(self, "iterator");
  while (zxv_truth(gdx_invoke(source, "hasNext", zxv_array()))) {
    zx_value item = gdx_invoke(source, "next", zxv_array());
    if (predicate_accepts(u_get(self, "predicate"), item)) {
      u_set(self, "nextValue", item);
      return 1;
    }
  }
  u_set(self, "end", zxv_boolean(1));
  return 0;
}

static zx_value predicate_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case PRED_HAS:
    return zxv_boolean(predicate_peek(self));
  case PRED_NEXT: {
    if (u_is_null(u_get(self, "nextValue")) && !predicate_peek(self)) {
      return zxv_null();
    }
    zx_value result = u_get(self, "nextValue");
    u_set(self, "nextValue", zxv_null());
    u_set(self, "peeked", zxv_boolean(0));
    return result;
  }
  case PRED_REMOVE:
    if (zxv_truth(u_get(self, "peeked"))) {
      zxv_throw(zxv_record(
          "name", zxv_string("GdxRuntimeException"), "message",
          zxv_string("Cannot remove between a call to hasNext() and next().")));
    }
    gdx_invoke(u_get(self, "iterator"), "remove", zxv_array());
    return zxv_undefined();
  default:
    predicate_reset(self, u_at(args, 0), u_at(args, 1));
    return zxv_undefined();
  }
}

static zx_value predicate_iterator_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object();

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"hasNext", "next", "remove", "set"};
    for (int i = 0; i <= PRED_SET; i++) {
      gdx_share(methods, names[i], predicate_method, i, 0);
    }
    gdx_identify(methods, PREDICATE_ITERATOR);
  }
  zxv_set_prototype(self, methods);

  predicate_reset(self, u_at(args, 0), u_at(args, 1));
  return self;
}

static zx_value predicate_iterable_set(zx_value self, zx_value args) {
  u_set(self, "iterable", u_at(args, 0));
  u_set(self, "predicate", u_at(args, 1));
  return zxv_undefined();
}

static zx_value predicate_iterate(zx_value self, zx_value args) {
  zx_value source = predicate_source(u_get(self, "iterable")),
           predicate = u_get(self, "predicate"), cached = u_get(self, "cachedIterator");
  if (zxv_truth(u_get(collections_settings, "allocateIterators"))) {
    return predicate_iterator_new(zxv_null(), zxv_list(source, predicate));
  }
  if (u_is_null(cached)) {
    cached = predicate_iterator_new(zxv_null(), zxv_list(source, predicate));
    u_set(self, "cachedIterator", cached);
  } else {
    predicate_reset(cached, source, predicate);
  }
  return cached;
}

static zx_value predicate_iterable_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object();
  u_set(self, "cachedIterator", zxv_null());
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "set", predicate_iterable_set);
    gdx_share_self(methods, "iterator", predicate_iterate);
    gdx_identify(methods, PREDICATE_ITERABLE);
  }
  zxv_set_prototype(self, methods);

  predicate_iterable_set(self, args);
  return self;
}

/* Array.select() keeps one view per array, like its iterators. */
static zx_value array_select(zx_value self, zx_value args) {
  zx_value parts = zxv_list(self, u_at(args, 0)), view = u_get(self, "__selected");
  if (zxv_truth(u_get(collections_settings, "allocateIterators"))) {
    return predicate_iterable_new(zxv_null(), parts);
  }
  if (u_is_undefined(view)) {
    view = predicate_iterable_new(zxv_null(), parts);
    u_set(self, "__selected", view);
  } else {
    predicate_iterable_set(view, parts);
  }
  return view;
}

static zx_value atomic_queue_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), items = u_get(self, "__items");
  int read = u_num(self, "__read"), write = u_num(self, "__write"),
      size = zxv_length(items);
  if (u_int(binding, 1)) {
    if (read == write) {
      return zxv_null();
    }
    zx_value value = u_at(items, read);
    u_number(self, "__read", (read + 1) % size);
    return value;
  }
  if (!size) {
    map_error("ArithmeticException");
  }
  int next = (write + 1) % size;
  if (next == read) {
    return zxv_boolean(0);
  }
  zxv_set(items, zxv_number(write), u_at(args, 0));
  u_number(self, "__write", next);
  return zxv_boolean(1);
}

static zx_value atomic_queue_new(zx_value binding, zx_value args) {
  zx_value self = zxv_record("__items", array_nulls(u_int(args, 0)), "__read",
                             zxv_number(0), "__write", zxv_number(0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share(methods, "put", atomic_queue_call, 0, 0);
    gdx_share(methods, "poll", atomic_queue_call, 1, 0);
    gdx_identify(methods, GDX_UTIL "AtomicQueue");
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
