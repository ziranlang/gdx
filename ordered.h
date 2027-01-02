#ifndef GDX_ORDERED_H
#define GDX_ORDERED_H

/* Iteration reads the exposed order at each step. A caller may sort that
 * array or overwrite a map value after obtaining the cursor. */
static zx_value ordered_cursor_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), owner = u_get(self, "__owner"),
           order = u_get(owner, "__order");
  int op = u_int(binding, 1), mode = u_num(self, "__mode"),
      index = u_num(self, "__index"), size = u_num(order, "size");
  int set = !u_is_undefined(u_get(owner, "__gdxSetKind"));
  if (op == I_SELF) {
    return self;
  }
  if (op == I_RESET) {
    u_number(self, "__index", 0);
    u_number(self, "__last", -1);
    u_set(self, "__more", zxv_boolean(size > 0));
    return zxv_undefined();
  }
  if ((op == I_NEXT || op == I_HAS) && !zxv_truth(u_get(self, "__valid"))) {
    map_nested();
  }
  if (op == I_HAS) {
    return u_get(self, "__more");
  }
  if (op == I_REMOVE) {
    int last = set ? index - 1 : u_num(self, "__last");
    if (last < 0) {
      /* The iterator of an OrderedSet removes the item before its place. */
      if (set) {
        gdx_no_item(last, zxv_length(u_get(order, "items")));
      }
      gdx_raise("IllegalStateException", "next must be called before remove.", 0, 0, 0);
    }
    if (!mode) {
      zxv_method1(owner, "remove", u_get(u_get(self, "__entry"), "key"));
      last = index - 1;
    } else {
      zxv_method1(owner, "removeIndex", zxv_number(last));
    }
    u_number(self, "__index", last);
    u_number(self, "__last", -1);
    return zxv_undefined();
  }
  if (op == I_ARRAY) {
    zx_value target = u_at(args, 0);
    if (u_is_undefined(target)) {
      target = object_array_new(zxv_list(zxv_number(size - index)));
    }
    if (mode == 1) {
      zxv_method3(target, "addAll", order, zxv_number(index), zxv_number(size - index));
    } else {
      zxv_method1(target, "ensureCapacity", zxv_number(size - index));
      for (int i = index; i < size; i++) {
        zx_value key = u_at(u_get(order, "items"), i);
        zxv_method1(target, "add", zxv_method1(owner, "get", key));
      }
      u_number(self, "__last", size - 1);
    }
    u_number(self, "__index", size);
    u_set(self, "__more", zxv_boolean(0));
    return target;
  }
  if (!zxv_truth(u_get(self, "__more"))) {
    map_error("NoSuchElementException");
  }
  zx_value key = zxv_method1(order, "get", zxv_number(index));
  u_number(self, "__last", index);
  u_number(self, "__index", index + 1);
  u_set(self, "__more", zxv_boolean(index + 1 < size));
  if (mode == 1) {
    return key;
  }
  zx_value value = zxv_method1(owner, "get", key);
  if (mode == 2) {
    return value;
  }
  zx_value entry = u_get(self, "__entry");
  u_set(entry, "key", key);
  u_set(entry, "value", value);
  return entry;
}

static zx_value ordered_cursor(zx_value owner, int mode, zx_value cursor) {
  if (u_is_undefined(u_get(cursor, "__owner"))) {
    u_set(cursor, "__owner", owner);
    u_number(cursor, "__mode", mode);
    if (!mode) {
      zx_value entry = zxv_object();
      u_set(entry, "toString", u_bind(map_entry_text, entry, M_OBJECT, 0));
      u_set(cursor, "__entry", entry);
    }
    static const char *const methods[] = {"next",   "hasNext", "iterator",
                                          "remove", "reset",   "toArray"};
    for (int i = 0; i <= (mode ? I_ARRAY : I_RESET); i++) {
      u_set(cursor, methods[i], u_bind(ordered_cursor_method, cursor, i, 0));
    }
    if (u_is_undefined(u_get(owner, "__gdxSetKind"))) {
      static const char *const views[] = {".Entries", ".Keys", ".Values"};
      cursor_identify(cursor, GDX_UTIL "ObjectMap", views[mode]);
      cursor_identify(cursor, GDX_UTIL "OrderedMap.OrderedMap", views[mode] + 1);
    } else {
      cursor_identify(cursor, GDX_UTIL "ObjectSet.ObjectSet", "Iterator");
      cursor_identify(cursor, GDX_UTIL "OrderedSet.OrderedSet", "Iterator");
    }
  }
  zxv_method0(cursor, "reset");
  return cursor;
}

static zx_value ordered_cursor_new(zx_value mode, zx_value args) {
  return ordered_cursor(u_at(args, 0), u_value_number(mode),
                        zxv_record("__valid", zxv_boolean(1)));
}

static zx_value ordered_view(zx_value self, zx_value args) {
  return u_get(self, "__order");
}

static zx_value ordered_remove_index(zx_value self, zx_value args) {
  zx_value key = object_array_remove(u_get(self, "__order"), u_int(args, 0));
  zx_value storage = u_get(self, "__storage");
  int set = !u_is_undefined(u_get(self, "__gdxSetKind"));
  zx_value result = set ? key : zxv_method1(self, "get", key);
  zx_value held = map_key(self, key);
  if (zxv_truth(zxv_method1(storage, "has", held))) {
    table_remove(self, held);
  }
  return result;
}

static zx_value ordered_alter(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), order = u_get(self, "__order"),
           storage = u_get(self, "__storage");
  int index = u_int(binding, 1) ? u_int(args, 0)
                                : object_array_index(order, u_at(args, 0), 0, 0);
  if (index < 0 || index >= u_num(self, "size")) {
    return zxv_boolean(0);
  }
  zx_value after = map_key(self, u_at(args, 1));
  if (zxv_truth(zxv_method1(storage, "has", after))) {
    return zxv_boolean(0);
  }
  zx_value before = map_key(self, u_at(u_get(order, "items"), index));
  if (u_is_undefined(u_get(self, "__gdxSetKind"))) {
    zx_value value = zxv_method1(storage, "get", before);
    table_remove(self, before);
    zxv_method2(storage, "set", after, value);
  } else {
    table_remove(self, before);
    zxv_method1(storage, "add", after);
  }
  table_added(self, after);
  zxv_method2(order, "set", zxv_number(index), after);
  return zxv_boolean(1);
}

static zx_value ordered_add(zx_value self, zx_value args) {
  zx_value value = u_at(args, 0), order = u_get(self, "__order");
  int added = set_insert(self, value);
  if (u_is_undefined(u_at(args, 1))) {
    if (added) {
      zxv_method1(order, "add", value);
    }
  } else {
    int index = u_int(args, 1);
    if (!added) {
      int from = object_array_index(order, value, 1, 0);
      if (from == index) {
        return zxv_boolean(0);
      }
      value = object_array_remove(order, from);
    }
    zxv_method2(order, "insert", zxv_number(index), value);
  }
  return zxv_boolean(added);
}

static zx_value ordered_mutation(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), order = u_get(self, "__order");
  int before = u_num(self, "size");
  zx_value result = zxv_call_receiver(u_at(binding, 2), self, args);
  if (u_int(binding, 1)) {
    zxv_method0(order, "clear");
  } else if (before > u_num(self, "size")) {
    zxv_method2(order, "removeValue", u_at(args, 0), zxv_boolean(0));
  } else if (before < u_num(self, "size")) {
    zxv_method1(order, "add", u_at(args, 0));
  }
  return result;
}

static zx_value ordered_new(zx_value binding, zx_value args) {
  int set = zxv_truth(binding);
  zx_value first = u_at(args, 0);
  int copy = u_is_object(first);
  zx_value config = copy ? zxv_array() : args;
  zx_value self = set ? set_new(zxv_number(M_OBJECT), config)
                      : map_constructor(zxv_number(M_OBJECT), config);
  zx_value order = object_array_new(copy ? zxv_list(zxv_number(u_num(first, "size")))
                                         : zxv_list(first));
  u_set(self, "__order", order);
  zx_value methods;
  if (gdx_class(self, "ordered", set, &methods)) {
    gdx_share_self(methods, set ? "orderedItems" : "orderedKeys", ordered_view);
    gdx_share_self(methods, "removeIndex", ordered_remove_index);
    gdx_share(methods, "alter", ordered_alter, 0, 0);
    gdx_share(methods, "alterIndex", ordered_alter, 1, 0);
    if (set) {
      gdx_share_self(methods, "add", ordered_add);
    }
    static const char *const names[] = {"clear", "remove", "put", "putMissing"};
    for (int i = 0; i < (set ? 2 : 4); i++) {
      gdx_share_over(methods, names[i], ordered_mutation, i == 0);
    }
    gdx_identify(methods, set ? GDX_UTIL "OrderedSet" : GDX_UTIL "OrderedMap");
  }

  if (copy) {
    gdx_invoke(self, set ? "addAll" : "putAll", zxv_list(first));
  }
  return self;
}

static zx_value ordered_with(zx_value binding, zx_value args) {
  zx_value self = ordered_new(zxv_boolean(1), zxv_array());
  set_bulk(self, zxv_list(gdx_items(args)));
  return self;
}
#endif
