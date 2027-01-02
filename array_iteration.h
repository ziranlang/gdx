#ifndef GDX_ARRAY_ITERATION_H
#define GDX_ARRAY_ITERATION_H

/* Appends are allowed on either array. Only mutations of existing elements
 * need isolation. The object returned by begin() is the actual backing array. */
static void snapshot_detach(zx_value self) {
  zx_value items = u_get(self, "items");
  if (!zxv_equal(items, u_get(self, "__snapshot"))) {
    return;
  }
  int size = u_num(self, "size");
  zx_value copy = u_get(self, "__recycled");
  if (zxv_is_array(copy) && zxv_length(copy) >= size) {
    u_set(self, "__recycled", zxv_null());
    for (int i = 0; i < size; i++) {
      zxv_set(copy, zxv_number(i), u_at(items, i));
    }
  } else {
    copy = zxv_method2(items, "slice", zxv_number(0), zxv_number(size));
    gdx_extend(copy, zxv_length(items), zxv_null());
  }
  u_set(self, "items", copy);
}

static zx_value snapshot_begin(zx_value self, zx_value args) {
  snapshot_detach(self);
  u_number(self, "__depth", u_num(self, "__depth") + 1);
  u_set(self, "__snapshot", u_get(self, "items"));
  return u_get(self, "items");
}

static zx_value snapshot_end(zx_value self, zx_value args) {
  int depth = u_num(self, "__depth");
  u_number(self, "__depth", depth > 0 ? depth - 1 : 0);
  zx_value old = u_get(self, "__snapshot");
  if (depth == 1 && zxv_is_array(old) && !zxv_equal(old, u_get(self, "items"))) {
    zxv_method1(old, "fill", zxv_null());
    u_set(self, "__recycled", old);
  }
  u_set(self, "__snapshot", zxv_null());
  return zxv_undefined();
}

static zx_value delayed_begin(zx_value self, zx_value args) {
  u_number(self, "__depth", u_num(self, "__depth") + 1);
  return zxv_undefined();
}

/* Keep pending indices unique and sorted. Removing from the largest index
 * down also preserves libGDX's observable last-element swaps when unordered. */
static void delayed_schedule(zx_value self, int index) {
  if (index < u_num(self, "__clear")) {
    return;
  }
  zx_value pending = u_get(self, "__pending");
  int count = zxv_length(pending), pos = count;
  while (pos && u_int(pending, pos - 1) > index) {
    pos--;
  }
  if (pos && u_int(pending, pos - 1) == index) {
    return;
  }
  u_push(pending, zxv_number(index));
  if (pos < count) {
    zxv_method3(pending, "copyWithin", zxv_number(pos + 1), zxv_number(pos),
                zxv_number(count));
    zxv_set(pending, zxv_number(pos), zxv_number(index));
  }
}

static zx_value delayed_end(zx_value self, zx_value args) {
  int depth = u_num(self, "__depth");
  if (depth == 0) {
    gdx_raise("IllegalStateException", "begin must be called before end.", 0, 0, 0);
  }
  u_number(self, "__depth", depth - 1);
  if (depth == 1) {
    zx_value pending = u_get(self, "__pending");
    int clear = u_num(self, "__clear");
    if (clear > 0 && clear == u_num(self, "size")) {
      u_set(self, "__pending", zxv_array());
      zxv_method0(self, "clear");
    } else {
      while (zxv_length(pending)) {
        int index = u_value_number(zxv_method0(pending, "pop"));
        if (index >= clear) {
          object_array_remove(self, index);
        }
      }
      for (int i = clear - 1; i >= 0; i--) {
        object_array_remove(self, i);
      }
    }
    u_number(self, "__clear", 0);
  }
  return zxv_undefined();
}

static zx_value iteration_mutate(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  int op = u_int(binding, 1);
  if (!zxv_is_array(u_get(self, "__pending"))) {
    snapshot_detach(self);
  } else if (u_num(self, "__depth") > 0) {
    int size = u_num(self, "size");
    if (op == O_REMOVE_VALUE) {
      int index = object_array_index(self, first, zxv_truth(second), 0);
      if (index >= 0) {
        delayed_schedule(self, index);
      }
      return zxv_boolean(index >= 0);
    }
    if (op == O_REMOVE_INDEX) {
      delayed_schedule(self, u_int(args, 0));
      return zxv_method1(self, "get", first);
    }
    if (op == O_REMOVE_RANGE) {
      int start = u_int(args, 0), end = u_int(args, 1);
      for (int i = end; i >= 0 && i >= start; i--) {
        delayed_schedule(self, i);
      }
      return zxv_undefined();
    }
    if (op == O_CLEAR) {
      u_number(self, "__clear", size);
      return zxv_undefined();
    }
    if (op == O_REMOVE_ALL) {
      /* Inherited Array.removeAll narrows the search after each match,
       * even though removeIndex only schedules the removal here. */
      int remaining = size, count = u_num(first, "size"), identity = zxv_truth(second);
      zx_value items = u_get(self, "items"), source = u_get(first, "items");
      for (int i = 0; i < count && remaining; i++) {
        zx_value value = u_at(source, i);
        if (!identity && zxv_equal(value, zxv_null())) {
          map_error("NullPointerException");
        }
        for (int j = 0; j < remaining; j++) {
          if (map_equal(value, u_at(items, j), identity)) {
            delayed_schedule(self, j);
            remaining--;
            break;
          }
        }
      }
      return zxv_boolean(remaining != size);
    }
    gdx_raise("IllegalStateException", "Invalid between begin/end.", 0, 0, 0);
  }
  return zxv_call_receiver(u_at(binding, 2), self, args);
}

static zx_value iteration_array_new(zx_value context, zx_value args) {
  int delayed = zxv_truth(context);
  zx_value self = object_array_new(args), methods;
  u_number(self, "__depth", 0);
  if (delayed) {
    u_set(self, "__pending", zxv_array());
    u_number(self, "__clear", 0);
  }
  if (!gdx_class(self, "iteration", delayed, &methods)) {
    return self;
  }

  const struct {
    const char *name;
    int op;
  } guards[] = {{"set", O_SET},
                {"insert", O_INSERT},
                {"insertRange", O_INSERT_RANGE},
                {"swap", O_SWAP},
                {"replaceFirst", O_REPLACE_FIRST},
                {"replaceAll", O_REPLACE_ALL},
                {"removeValue", O_REMOVE_VALUE},
                {"removeIndex", O_REMOVE_INDEX},
                {"removeRange", O_REMOVE_RANGE},
                {"removeAll", O_REMOVE_ALL},
                {"pop", O_POP},
                {"clear", O_CLEAR},
                {"sort", O_SORT},
                {"reverse", O_REVERSE},
                {"shuffle", -1},
                {"truncate", O_TRUNCATE},
                {"setSize", O_SET_SIZE}};

  for (int i = 0; i < u_count(guards); i++) {
    gdx_share_over(methods, guards[i].name, iteration_mutate, guards[i].op);
  }
  if (delayed) {
    gdx_share_self(methods, "begin", delayed_begin);
    gdx_share_self(methods, "end", delayed_end);
    gdx_identify(methods, GDX_UTIL "DelayedRemovalArray");
  } else {
    gdx_share_self(methods, "begin", snapshot_begin);
    gdx_share_self(methods, "end", snapshot_end);
    gdx_identify(methods, GDX_UTIL "SnapshotArray");
  }
  return self;
}

static zx_value iteration_array_with(zx_value delayed, zx_value args) {
  return iteration_array_new(delayed, zxv_list(gdx_items(args)));
}

static zx_value iteration_array_constructor(int delayed) {
  zx_value ctor = zxv_bind(iteration_array_new, zxv_boolean(delayed));
  u_set(ctor, "with", zxv_bind(iteration_array_with, zxv_boolean(delayed)));
  return ctor;
}
#endif
