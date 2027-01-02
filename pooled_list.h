#ifndef GDX_POOLED_LIST_H
#define GDX_POOLED_LIST_H

/* PooledLinkedList keeps the current item and the next traversal position
 * independently. Freeing a node does not invalidate a cursor pointing to it. */
enum {
  PL_ADD,
  PL_PREPEND,
  PL_SIZE,
  PL_ITER,
  PL_REVERSE,
  PL_NEXT,
  PL_PREVIOUS,
  PL_REMOVE,
  PL_LAST,
  PL_CLEAR
};

static zx_value pooled_step(zx_value list, int reverse) {
  zx_value node = u_get(list, "__cursor");
  if (u_is_null(node)) {
    return zxv_null();
  }
  u_set(list, "__current", node);
  u_set(list, "__cursor", u_get(node, reverse ? "__prev" : "__next"));
  return u_get(node, "value");
}

static zx_value pooled_remove(zx_value list, int last) {
  zx_value node = u_get(list, last ? "__tail" : "__current");
  if (u_is_null(node)) {
    return last ? zxv_null() : zxv_undefined();
  }
  zx_value pool = u_get(list, "__pool"), before = u_get(node, "__prev"),
           after = u_get(node, "__next");
  int size = (int)u_num(list, "__size") - 1;
  u_number(list, "__size", size);
  if (zxv_length(pool) < u_num(list, "__limit")) {
    u_push(pool, node);
  }
  if (!last) {
    u_set(list, "__current", zxv_null());
  }
  if (size == 0) {
    u_set(list, "__head", zxv_null());
    u_set(list, "__tail", zxv_null());
  } else {
    if (zxv_equal(node, u_get(list, "__head"))) {
      u_set(list, "__head", after);
    } else {
      if (u_is_null(before)) {
        map_error("NullPointerException");
      }
      u_set(before, "__next", after);
    }
    if (last || zxv_equal(node, u_get(list, "__tail"))) {
      u_set(list, "__tail", before);
    } else {
      if (u_is_null(after)) {
        map_error("NullPointerException");
      }
      u_set(after, "__prev", before);
    }
  }
  return last ? u_get(node, "value") : zxv_undefined();
}

static zx_value pooled_list_method(zx_value binding, zx_value args) {
  zx_value list = u_at(binding, 0);
  int op = u_int(binding, 1);
  switch (op) {
  case PL_SIZE:
    return u_get(list, "__size");
  case PL_ITER:
  case PL_REVERSE:
    u_set(list, "__cursor", u_get(list, op == PL_ITER ? "__head" : "__tail"));
    break;
  case PL_NEXT:
  case PL_PREVIOUS:
    return pooled_step(list, op == PL_PREVIOUS);
  case PL_REMOVE:
  case PL_LAST:
    return pooled_remove(list, op == PL_LAST);
  case PL_CLEAR:
    u_set(list, "__cursor", u_get(list, "__head"));
    while (!u_is_null(pooled_step(list, 0))) {
      pooled_remove(list, 0);
    }
    break;
  default: {
    int first = op == PL_PREPEND;
    zx_value pool = u_get(list, "__pool");
    zx_value node = zxv_length(pool) ? zxv_method0(pool, "pop") : zxv_object();
    zx_value neighbor = u_get(list, first ? "__head" : "__tail");
    u_set(node, "value", u_at(args, 0));
    u_set(node, "__prev", first ? zxv_null() : neighbor);
    u_set(node, "__next", first ? neighbor : zxv_null());
    if (u_is_null(neighbor)) {
      u_set(list, first ? "__tail" : "__head", node);
    } else {
      u_set(neighbor, first ? "__prev" : "__next", node);
    }
    u_set(list, first ? "__head" : "__tail", node);
    u_number(list, "__size", u_num(list, "__size") + 1);
  }
  }
  return zxv_undefined();
}

static zx_value pooled_list_new(zx_value binding, zx_value args) {
  zx_value list = zxv_record("__pool", zxv_array(), "__limit", u_at(args, 0), "__size",
                             zxv_number(0));
  u_set(list, "__head", zxv_null());
  u_set(list, "__tail", zxv_null());
  u_set(list, "__cursor", zxv_null());
  u_set(list, "__current", zxv_null());

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"add",         "addFirst", "size",     "iter",
                                        "iterReverse", "next",     "previous", "remove",
                                        "removeLast",  "clear"};
    for (int i = 0; i <= PL_CLEAR; i++) {
      gdx_share(methods, names[i], pooled_list_method, i, 0);
    }
    gdx_identify(methods, GDX_UTIL "PooledLinkedList");
  }
  zxv_set_prototype(list, methods);

  return list;
}
#endif
