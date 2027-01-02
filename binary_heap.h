#ifndef GDX_BINARY_HEAP_H
#define GDX_BINARY_HEAP_H

static zx_value heap_node_method(zx_value binding, zx_value args) {
  zx_value node = u_at(binding, 0);
  if (u_int(binding, 1) == 0) {
    return u_get(node, "priority");
  }
  if (u_int(binding, 1) == 1) {
    return gdx_float_text(u_num(node, "priority"));
  }
  return node;
}

#define HEAP_NAME "com.badlogic.gdx.utils.BinaryHeap"

static zx_value heap_node_new(zx_value binding, zx_value args) {
  zx_value self = zxv_record("priority", zxv_number((float)u_at_number(args, 0)),
                             "index", zxv_number(0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share(methods, "getValue", heap_node_method, 0, 0);
    gdx_share(methods, "toString", heap_node_method, 1, 0);
    gdx_share(methods, "_heapRef", heap_node_method, 2, 0);
    gdx_identify(methods, HEAP_NAME ".Node");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static void heap_place(zx_value nodes, int index, zx_value node) {
  zxv_set(nodes, zxv_number(index), node);
  u_number(node, "index", index);
}

/* libGDX inverts the strict comparison for max heaps. Equal priorities
 * move up in a max heap and choose the right child in a min heap. */
static void heap_sift(zx_value self, int index, int up) {
  zx_value nodes = u_get(self, "_nodes"), node = u_at(nodes, index);
  int n = u_num(self, "size"), max = zxv_truth(u_get(self, "_max"));
  float value = u_num(node, "priority");
  if (up) {
    while (index > 0) {
      int parent = (index - 1) / 2;
      zx_value other = u_at(nodes, parent);
      if ((value < u_num(other, "priority")) == max) {
        break;
      }
      heap_place(nodes, index, other);
      index = parent;
    }
  } else {
    while (2 * index + 1 < n) {
      int child = 2 * index + 1;
      if (child + 1 < n && ((u_num(u_at(nodes, child), "priority") <
                             u_num(u_at(nodes, child + 1), "priority")) == max)) {
        child++;
      }
      zx_value other = u_at(nodes, child);
      float next = u_num(other, "priority");
      if (next == value || ((next > value) != max)) {
        break;
      }
      heap_place(nodes, index, other);
      index = child;
    }
  }
  heap_place(nodes, index, node);
}

enum {
  HEAP_ADD,
  HEAP_CONTAINS,
  HEAP_PEEK,
  HEAP_POP,
  HEAP_REMOVE,
  HEAP_PRESENT,
  HEAP_EMPTY,
  HEAP_CLEAR,
  HEAP_CHANGE,
  HEAP_EQUALS,
  HEAP_HASH,
  HEAP_TEXT
};

static zx_value heap_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), nodes = u_get(self, "_nodes"), a = u_at(args, 0);
  int n = u_num(self, "size"), max = zxv_truth(u_get(self, "_max")),
      op = u_int(binding, 1), capacity = u_num(self, "_capacity");
  if (op == HEAP_PRESENT || op == HEAP_EMPTY) {
    return zxv_boolean(op == HEAP_PRESENT ? n > 0 : n == 0);
  }
  if (op == HEAP_PEEK) {
    if (!n) {
      array_error("IllegalStateException", "The heap is empty.");
    }
    return u_at(nodes, 0);
  }
  if (op == HEAP_CLEAR) {
    zxv_method3(nodes, "fill", zxv_null(), zxv_number(0), zxv_number(n));
    u_number(self, "size", 0);
    return zxv_undefined();
  }
  if (op == HEAP_EQUALS) {
    if (!u_is_object(a) || u_is_undefined(u_get(a, "_nodes")) ||
        u_num(a, "size") != n) {
      return zxv_boolean(0);
    }
    zx_value other = u_get(a, "_nodes");
    for (int i = 0; i < n; i++) {
      if (u_num(u_at(other, i), "priority") != u_num(u_at(nodes, i), "priority")) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  }
  if (op == HEAP_HASH) {
    uint32_t h = 1;
    for (int i = 0; i < n; i++) {
      float value = u_num(u_at(nodes, i), "priority");
      h = h * 31u + (isnan(value) ? 0x7fc00000u : gdx_float_bits(value));
    }
    return zxv_number(gdx_i32(h));
  }
  if (op == HEAP_TEXT) {
    zx_value parts = zxv_array();
    for (int i = 0; i < n; i++) {
      u_push(parts, gdx_float_text(u_num(u_at(nodes, i), "priority")));
    }
    return gdx_join_elements(parts, zxv_undefined());
  }
  if (op == HEAP_POP) {
    if (capacity == 0) {
      array_error("ArrayIndexOutOfBoundsException", "empty array");
    }
    a = n > 0 ? u_at(nodes, 0) : zxv_null();
  } else {
    if (u_is_null(a)) {
      if (op == HEAP_CONTAINS) {
        array_error("IllegalArgumentException", "node cannot be null.");
      }
      array_error("NullPointerException", "node");
    }
    a = zxv_method0(a, "_heapRef");
  }
  if (op == HEAP_CONTAINS) {
    int identity = zxv_truth(u_at(args, 1));
    for (int i = 0; i < capacity; i++) {
      zx_value other = u_at(nodes, i);
      if (!identity && (u_is_null(other) || u_is_undefined(other))) {
        array_error("NullPointerException", "node");
      }
      if (zxv_equal(other, a)) {
        return zxv_boolean(1);
      }
      if (!identity && u_is_function(u_get(other, "equals")) &&
          zxv_truth(zxv_method1(other, "equals", a))) {
        return zxv_boolean(1);
      }
    }
    return zxv_boolean(0);
  }
  if (op == HEAP_ADD) {
    if (zxv_length(args) == 2) {
      u_number(a, "priority", (float)u_at_number(args, 1));
    }
    if (n == capacity) {
      if (!n) {
        array_error("ArrayIndexOutOfBoundsException", "empty array");
      }
      u_number(self, "_capacity", 2 * n);
    }
    if (n < 0) {
      array_error("ArrayIndexOutOfBoundsException", "negative index");
    }
    heap_place(nodes, n, a);
    u_number(self, "size", n + 1);
    heap_sift(self, n, 1);
    return a;
  }
  if (op == HEAP_CHANGE) {
    float old = u_num(a, "priority"), value = u_at_number(args, 1);
    u_number(a, "priority", value);
    heap_sift(self, u_num(a, "index"), (value < old) != max);
    return zxv_undefined();
  }
  n--;
  u_number(self, "size", n);
  if (n > 0) {
    int index = op == HEAP_POP ? 0 : u_num(a, "index");
    zx_value moved = u_at(nodes, n);
    zxv_set(nodes, zxv_number(n), zxv_null());
    heap_place(nodes, index, moved);
    heap_sift(self, index,
              op != HEAP_POP &&
                  ((u_num(moved, "priority") < u_num(a, "priority")) != max));
  } else {
    zxv_set(nodes, zxv_number(0), zxv_null());
  }
  return a;
}

static zx_value heap_new(zx_value binding, zx_value args) {
  int capacity = zxv_length(args) ? u_int(args, 0) : 16;
  if (capacity < 0) {
    array_error("NegativeArraySizeException", "negative capacity");
  }
  zx_value self =
      zxv_record("size", zxv_number(0), "_capacity", zxv_number(capacity), "_nodes",
                 zxv_array(), "_max", zxv_boolean(zxv_truth(u_at(args, 1))));

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {
        "add",     "contains", "peek",     "pop",    "remove",   "notEmpty",
        "isEmpty", "clear",    "setValue", "equals", "hashCode", "toString"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], heap_method, i, 0);
    }
    gdx_identify(shared, HEAP_NAME);
  }
  zxv_set_prototype(self, shared);

  return self;
}
#endif
