#ifndef GDX_SETS_H
#define GDX_SETS_H

enum {
  SET_ADD,
  SET_BULK,
  SET_REMOVE,
  SET_CONTAINS,
  SET_GET,
  SET_FIRST,
  SET_EMPTY,
  SET_NOT_EMPTY,
  SET_CLEAR,
  SET_EQUAL,
  SET_HASH,
  SET_TEXT,
  SET_ITERATOR
};

static int set_insert(zx_value self, zx_value value) {
  zx_value storage = u_get(self, "__storage"), key = map_key(self, value);
  if (zxv_truth(zxv_method1(storage, "has", key))) {
    return 0;
  }
  zxv_method1(storage, "add", key);
  table_added(self, key);
  return 1;
}

static zx_value set_bulk(zx_value self, zx_value args) {
  zx_value source = u_at(args, 0);
  int old = u_num(self, "size"), kind = collection_key_kind(self);
  int set = u_is_object(source) && !u_is_undefined(u_get(source, "__gdxSetKind"));
  if (!set && gdx_gives_values(args)) {
    source = args;
    args = zxv_array();
  }
  int raw = zxv_is_array(source);
  if (!raw && !u_is_undefined(u_get(source, "__gdxSetKind"))) {
    zx_value pairs = u_is_undefined(u_get(self, "__order")) ? table_pairs(source, 0)
                                                            : collection_pairs(source);
    table_ensure(self, u_num(source, "size"));
    for (int i = 0; i < zxv_length(pairs); i++) {
      zxv_method1(self, "add", u_at(u_at(pairs, i), 0));
    }
  } else {
    zx_value items = raw ? source : u_get(source, "items");
    int size = raw ? zxv_length(items) : u_num(source, "size");
    int start = u_int(args, 1),
        count = u_is_undefined(u_at(args, 2)) ? size : u_int(args, 2);
    if (!raw) {
      gdx_need_part("offset + length", start, count, size);
    }
    if (count > 0) {
      table_ensure(self, count);
    }
    for (int i = 0; i < count; i++) {
      if (start < 0 || start >= size - i) {
        gdx_no_item(start + i, size);
      }
      zxv_method1(self, "add", u_at(items, start + i));
    }
  }
  return kind == M_LONG_OBJECT || (kind == M_OBJECT && raw)
             ? zxv_boolean(old != u_num(self, "size"))
             : zxv_undefined();
}

static zx_value set_hash(zx_value self) {
  zx_value pairs = collection_pairs(self);
  int wide = collection_key_kind(self) == M_LONG_OBJECT;
  uint64_t sum = zxv_length(pairs);
  for (int i = 0; i < zxv_length(pairs); i++) {
    zx_value key = u_at(u_at(pairs, i), 0);
    sum += wide ? gdx_long_bits(key) : map_key_hash(self, key);
  }
  if (wide) {
    sum ^= sum >> 32;
  }
  return zxv_number(gdx_i32((uint32_t)sum));
}

static zx_value set_text(zx_value self, zx_value separator) {
  zx_value pairs = u_is_undefined(u_get(self, "__order")) ? table_pairs(self, 1)
                                                          : collection_pairs(self),
           parts = zxv_array();
  for (int i = 0; i < zxv_length(pairs); i++) {
    zx_value key = u_at(u_at(pairs, i), 0);
    u_push(parts, zxv_equal(key, self) ? zxv_string("(this)") : gdx_element_text(key));
  }
  if (collection_key_kind(self) != M_OBJECT || !u_is_undefined(separator)) {
    return gdx_join_elements(parts, separator);
  }
  zx_value body = gdx_join_elements(parts, zxv_string(", "));
  return zxv_concat(zxv_concat(zxv_string("{"), body), zxv_string("}"));
}

static zx_value set_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           storage = u_get(self, "__storage");
  int op = u_int(binding, 1), size = u_num(self, "size");
  if (op == SET_ADD) {
    return zxv_boolean(set_insert(self, first));
  }
  if (op == SET_BULK) {
    return set_bulk(self, args);
  }
  if (op == SET_EMPTY || op == SET_NOT_EMPTY) {
    return zxv_boolean((size == 0) == (op == SET_EMPTY));
  }
  if (op == SET_CLEAR) {
    table_clear(self);
    return zxv_undefined();
  }
  if (op == SET_FIRST) {
    if (!size) {
      static const char *const texts[] = {"ObjectSet is empty.", "IntSet is empty.",
                                          "LongSet is empty.", "Array is empty."};
      int kind = u_num(self, "__gdxSetKind"),
          ordered = !u_is_undefined(u_get(self, "__order"));
      gdx_raise("IllegalStateException",
                texts[ordered                 ? 3
                      : kind == M_INT_OBJECT  ? 1
                      : kind == M_LONG_OBJECT ? 2
                                              : 0],
                0, 0, 0);
    }
    return u_at(u_at(collection_pairs(self), 0), 0);
  }
  if (op == SET_ITERATOR) {
    return map_iteration(self, 1);
  }
  if (op == SET_HASH) {
    return set_hash(self);
  }
  if (op == SET_TEXT) {
    return set_text(self, first);
  }
  if (op == SET_EQUAL) {
    if (zxv_equal(self, first)) {
      return zxv_boolean(1);
    }
    if (!u_is_object(first) ||
        !zxv_equal(u_get(first, "__gdxSetKind"), u_get(self, "__gdxSetKind")) ||
        u_num(first, "size") != size) {
      return zxv_boolean(0);
    }
    zx_value pairs = collection_pairs(self);
    for (int i = 0; i < size; i++) {
      if (!zxv_truth(zxv_method1(first, "contains", u_at(u_at(pairs, i), 0)))) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  }
  zx_value key = map_key(self, first);
  if (op == SET_REMOVE) {
    int held = zxv_truth(zxv_method1(storage, "has", key));
    if (held) {
      table_remove(self, key);
    }
    return zxv_boolean(held);
  }
  int present = zxv_truth(zxv_method1(storage, "has", key));
  return op == SET_GET ? (present ? key : zxv_null()) : zxv_boolean(present);
}

static const char *set_type_name(int kind) {
  return kind == M_OBJECT       ? GDX_UTIL "ObjectSet"
         : kind == M_INT_OBJECT ? GDX_UTIL "IntSet"
                                : GDX_UTIL "LongSet";
}

static zx_value set_new(zx_value kind, zx_value args) {
  zx_value first = u_at(args, 0), self = zxv_object();
  int copy = u_is_object(first);
  float load = table_load(args);
  u_set(self, "__gdxSetKind", kind);
  u_set(self, "__storage", zxv_new_set(zxv_array()));
  u_number(self, "size", 0);
  u_number(self, "__load", load);
  table_begin(self, table_size(zxv_is_number(first) ? u_int(args, 0) : 51, load));

  zx_value methods;
  if (gdx_class(self, "set", (int)zxv_as_number(kind), &methods)) {
    static const char *const names[] = {
        "add",      "addAll", "remove", "contains", "get",      "first",   "isEmpty",
        "notEmpty", "clear",  "equals", "hashCode", "toString", "iterator"};
    for (int i = 0; i <= SET_ITERATOR; i++) {
      if (i != SET_GET || u_value_number(kind) == M_OBJECT) {
        gdx_share(methods, names[i], set_method, i, 0);
      }
    }
    capacity_share(methods);
    gdx_identify(methods, set_type_name(zxv_as_number(kind)));
  }

  if (copy && zxv_equal(u_get(first, "__gdxSetKind"), kind)) {
    table_copy(self, first);
  } else if (copy) {
    set_bulk(self, args);
  }
  return self;
}

static zx_value set_with(zx_value kind, zx_value args) {
  zx_value items = gdx_items(args),
           self = set_new(kind, zxv_list(zxv_number(zxv_length(items))));
  set_bulk(self, zxv_list(items));
  return self;
}

static zx_value identity_set_new(zx_value binding, zx_value args) {
  int copy = u_is_object(u_at(args, 0));
  zx_value self = set_new(zxv_number(M_OBJECT), copy ? zxv_array() : args);
  identity_mark(self, GDX_UTIL "IdentitySet");
  if (copy) {
    set_bulk(self, args);
  }
  return self;
}

static zx_value identity_set_with(zx_value binding, zx_value args) {
  zx_value self = identity_set_new(binding, zxv_array());
  set_bulk(self, zxv_list(gdx_items(args)));
  return self;
}

static zx_value set_constructor(int kind) {
  zx_value ctor = zxv_bind(set_new, zxv_number(kind));
  u_set(ctor, "with", zxv_bind(set_with, zxv_number(kind)));
  return gdx_register(ctor, set_type_name(kind), GDX_DEFAULT_CTOR, NULL);
}

static zx_value set_cursor_new(zx_value binding, zx_value args) {
  return collection_cursor(u_at(args, 0), 1, zxv_record("__valid", zxv_boolean(1)));
}
#endif
