#ifndef GDX_SORTED_LIST_H
#define GDX_SORTED_LIST_H

/* SortedIntList, libGDX 1.14.2 (Apache-2.0). The index and value on each
 * returned node are mutable. Lookup must read those same records. */
static zx_value sorted_node_new(zx_value binding, zx_value args) {
  return gdx_identify(zxv_record("index", zxv_number(0), "value", zxv_null()),
                      GDX_UTIL "SortedIntList.Node");
}

enum { SORTED_HAS, SORTED_NEXT, SORTED_REMOVE, SORTED_RESET };

static zx_value sorted_cursor_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), list = u_get(self, "__list");
  zx_value node = u_get(self, "__next");
  switch (u_int(binding, 1)) {
  case SORTED_HAS:
    return zxv_boolean(!u_is_null(node));
  case SORTED_NEXT:
    u_set(self, "__previous", node);
    if (u_is_null(node)) {
      map_error("NullPointerException");
    }
    u_set(self, "__next", u_get(node, "__next"));
    return node;
  case SORTED_REMOVE: {
    zx_value previous = u_get(self, "__previous");
    if (!u_is_null(previous)) {
      if (zxv_equal(previous, u_get(list, "__first"))) {
        u_set(list, "__first", node);
      } else {
        zx_value before = u_get(previous, "__before");
        if (u_is_null(before)) {
          map_error("NullPointerException");
        }
        u_set(before, "__next", node);
        if (!u_is_null(node)) {
          u_set(node, "__before", before);
        }
      }
      u_number(list, "__size", u_num(list, "__size") - 1);
    }
    return zxv_undefined();
  }
  default:
    u_set(self, "__previous", zxv_null());
    u_set(self, "__next", u_get(list, "__first"));
    return self;
  }
}

static zx_value sorted_cursor_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("__list", u_at(args, 0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *names[] = {"hasNext", "next", "remove", "reset"};
    for (int i = 0; i <= SORTED_RESET; ++i) {
      gdx_share(methods, names[i], sorted_cursor_method, i, 0);
    }
    gdx_identify(methods, GDX_UTIL "SortedIntList.Iterator");
  }
  zxv_set_prototype(self, methods);

  zxv_method0(self, "reset");
  return self;
}

static zx_value sorted_cursor(zx_value list) {
  zx_value self = u_get(list, "__iterator");
  if (zxv_truth(u_get(collections_settings, "allocateIterators"))) {
    return sorted_cursor_new(zxv_null(), zxv_list(list));
  }
  if (u_is_undefined(self)) {
    self = sorted_cursor_new(zxv_null(), zxv_list(list));
    u_set(list, "__iterator", self);
  }
  return zxv_method0(self, "reset");
}

enum {
  SORTED_SIZE,
  SORTED_EMPTY,
  SORTED_NONEMPTY,
  SORTED_ITERATE,
  SORTED_CLEAR,
  SORTED_GET,
  SORTED_INSERT
};

static zx_value sorted_list_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), current = u_get(self, "__first");
  zx_value pool = u_get(self, "__pool");
  int op = u_int(binding, 1), size = u_num(self, "__size");
  switch (op) {
  case SORTED_SIZE:
    return zxv_number(size);
  case SORTED_EMPTY:
    return zxv_boolean(size == 0);
  case SORTED_NONEMPTY:
    return zxv_boolean(size > 0);
  case SORTED_ITERATE:
    return sorted_cursor(self);
  case SORTED_CLEAR:
    while (!u_is_null(current)) {
      u_push(pool, current);
      current = u_get(current, "__next");
    }
    u_set(self, "__first", zxv_null());
    u_number(self, "__size", 0);
    return zxv_undefined();
  }
  int index = u_int(args, 0);
  zx_value before = zxv_null();
  while (!u_is_null(current) && u_num(current, "index") < index) {
    before = current;
    current = u_get(current, "__next");
  }
  int match = !u_is_null(current) && u_num(current, "index") == index;
  if (op == SORTED_GET) {
    return match ? u_get(current, "value") : zxv_null();
  }
  if (!match) {
    zx_value node =
        zxv_length(pool) ? zxv_method0(pool, "pop") : sorted_node_new(binding, args);
    u_number(node, "index", index);
    u_set(node, "__before", before);
    u_set(node, "__next", current);
    if (u_is_null(before)) {
      u_set(self, "__first", node);
    } else {
      u_set(before, "__next", node);
    }
    if (!u_is_null(current)) {
      u_set(current, "__before", node);
    }
    u_number(self, "__size", size + 1);
    current = node;
  }
  u_set(current, "value", u_at(args, 1));
  return zxv_null();
}

static zx_value sorted_list_new(zx_value binding, zx_value args) {
  zx_value self =
      zxv_record("__first", zxv_null(), "__pool", zxv_array(), "__size", zxv_number(0));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"size",  "isEmpty", "notEmpty", "iterator",
                                        "clear", "get",     "insert"};
    for (int i = 0; i <= SORTED_INSERT; ++i) {
      gdx_share(methods, names[i], sorted_list_method, i, 0);
    }
    gdx_identify(methods, GDX_UTIL "SortedIntList");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value sorted_list_type(void) {
  zx_value type = zxv_bind(sorted_list_new, zxv_undefined());
  u_set(type, "Iterator",
        gdx_register(zxv_bind(sorted_cursor_new, zxv_null()),
                     GDX_UTIL "SortedIntList.Iterator", GDX_MEMBER, NULL));
  return gdx_register(type, GDX_UTIL "SortedIntList", GDX_DEFAULT_CTOR, NULL);
}
#endif
