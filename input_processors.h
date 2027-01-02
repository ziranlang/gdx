#ifndef GDX_INPUT_PROCESSORS_H
#define GDX_INPUT_PROCESSORS_H

enum { IP_ADAPTER, IP_MULTIPLEXER, IP_QUEUE };

enum {
  IP_KEY_DOWN,
  IP_KEY_UP,
  IP_TYPED,
  IP_DOWN,
  IP_UP,
  IP_CANCEL,
  IP_DRAG,
  IP_MOUSE,
  IP_SCROLL
};

static const char *ip_names[] = {"keyDown",      "keyUp",      "keyTyped",
                                 "touchDown",    "touchUp",    "touchCancelled",
                                 "touchDragged", "mouseMoved", "scrolled"};

static zx_value ip_send(zx_value processor, int event, zx_value args) {
  return zxv_call_receiver(u_get(processor, ip_names[event]), processor, args);
}

/* A drain owns only the batch present at entry. A processor may enqueue
 * more events for the next drain while it is handling this one. */
static zx_value ip_drain(zx_value self, zx_value args) {
  zx_value processor = u_at(args, 0), queue = u_get(self, "_pending");
  u_set(self, "_pending", zxv_array());
  if (!u_is_null(processor)) {
    for (int i = 0; i < zxv_length(queue); i++) {
      zx_value row = u_at(queue, i);
      if (u_is_null(row)) {
        continue;
      }
      u_set(self, "_time", u_at(row, 1));
      ip_send(processor, u_int(row, 0), u_at(row, 2));
    }
  }
  return zxv_undefined();
}

static zx_value ip_time(zx_value self, zx_value args) {
  return u_get(self, "_time");
}

static void ip_enqueue(zx_value self, int event, zx_value args) {
  zx_value queue = u_get(self, "_pending");
  int count = zxv_length(args) - 1;
  if (event == IP_DRAG || event == IP_MOUSE) {
    for (int i = zxv_length(queue) - 1; i >= 0; i--) {
      zx_value old = u_at(queue, i);
      if (!u_is_null(old) && u_int(old, 0) == event &&
          (event == IP_MOUSE || u_int(u_at(old, 2), 2) == u_int(args, 2))) {
        zxv_set(queue, zxv_number(i), zxv_null());
        break;
      }
    }
  }
  zx_value params = zxv_array();
  for (int i = 0; i < count; i++) {
    u_push(params, event == IP_SCROLL ? zxv_number((float)u_at_number(args, i))
                                      : u_at(args, i));
  }
  u_push(queue, zxv_list(zxv_number(event), u_at(args, count), params));
}

static zx_value ip_event(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int kind = u_int(binding, 1), event = u_int(binding, 2);
  if (kind == IP_QUEUE) {
    ip_enqueue(self, event, args);
  } else if (kind == IP_MULTIPLEXER) {
    zx_value list = u_get(self, "_processors");
    zx_value items = zxv_method0(list, "begin");
    int n = u_num(list, "size"), used = 0;
    for (int i = 0; i < n && !used; i++) {
      used = zxv_truth(ip_send(u_at(items, i), event, args));
    }
    zxv_method0(list, "end");
    return zxv_boolean(used);
  }
  return zxv_boolean(0);
}

static zx_value ip_list_method(zx_value binding, zx_value args) {
  zx_value list = u_at(binding, 0), a = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case 0: {
    int indexed = zxv_length(args) > 1;
    zx_value p = u_at(args, indexed);
    if (u_is_null(p)) {
      zxv_throw(zxv_record("name", zxv_string("NullPointerException"), "message",
                           zxv_string("processor cannot be null")));
    } else if (indexed) {
      zxv_method2(list, "insert", a, p);
    } else {
      zxv_method1(list, "add", p);
    }
    break;
  }
  case 1:
    if (zxv_is_number(a)) {
      zxv_method1(list, "removeIndex", a);
    } else {
      zxv_method2(list, "removeValue", a, zxv_boolean(1));
    }
    break;
  case 2:
    return u_get(list, "size");
  case 3:
    zxv_method0(list, "clear");
    break;
  case 4:
    zxv_method0(list, "clear");
    zxv_method1(list, "addAll", zxv_length(args) == 1 ? a : args);
    break;
  case 5:
    return list;
  }
  return zxv_undefined();
}

static zx_value ip_new(zx_value context, zx_value args) {
  int kind = zxv_as_number(context);
  zx_value self = zxv_object();
  if (kind == IP_QUEUE) {
    u_set(self, "_pending", zxv_array());
    u_number(self, "_time", 0);
  } else if (kind == IP_MULTIPLEXER) {
    zx_value list =
        zxv_call1(zxv_import("./collections.c", "SnapshotArray"), zxv_number(4));
    u_set(self, "_processors", list);
    if (gdx_count(args)) {
      zxv_method1(list, "addAll", zxv_is_array(u_at(args, 0)) ? u_at(args, 0) : args);
    }
    static const char *const ops[] = {"addProcessor",  "removeProcessor",
                                      "size",          "clear",
                                      "setProcessors", "getProcessors"};
    for (int i = 0; i < u_count(ops); i++) {
      u_set(self, ops[i], u_bind(ip_list_method, list, i, 0));
    }
  }
  zx_value methods;
  if (gdx_class(self, "ip", kind, &methods)) {
    for (int i = 0; i < u_count(ip_names); i++) {
      if (kind != IP_QUEUE || i != IP_CANCEL) {
        gdx_share(methods, ip_names[i], ip_event, kind, i);
      }
    }
    if (kind != IP_QUEUE) {
      gdx_implement(methods, "com.badlogic.gdx.InputProcessor");
    }
    static const char *const classes[] = {"com.badlogic.gdx.InputAdapter",
                                          "com.badlogic.gdx.InputMultiplexer",
                                          "com.badlogic.gdx.InputEventQueue"};
    if (kind == IP_QUEUE) {
      gdx_share_self(methods, "drain", ip_drain);
      gdx_share_self(methods, "getCurrentEventTime", ip_time);
    }
    gdx_identify(methods, classes[kind]);
  }

  return self;
}
#endif
