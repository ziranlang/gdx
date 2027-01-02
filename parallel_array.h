#ifndef GDX_PARALLEL_ARRAY_H
#define GDX_PARALLEL_ARRAY_H

/* ParallelArray of libGDX 1.14.2 (Apache-2.0). Portable arrays have no component
 * type, so a channel of numbers names it: "float" or "int". */
#define PARTICLES "com.badlogic.gdx.graphics.g3d.particles."
#define PARALLEL PARTICLES "ParallelArray"

static zx_value px_throw(const char *name, zx_value message) {
  return zxv_throw(zxv_record("name", zxv_string(name), "message", message));
}

enum { CH_FLOAT, CH_INT, CH_OBJECT };

static zx_value channel_storage(int kind, int count, zx_value supplier) {
  if (count < 0) {
    px_throw("NegativeArraySizeException", zxv_to_string(zxv_number(count)));
  }
  if (kind == CH_OBJECT && u_is_function(supplier) &&
      u_is_undefined(u_get(supplier, "__gdxClass")) &&
      !u_is_object(u_get(supplier, "prototype"))) {
    return zxv_call1(supplier, zxv_number(count));
  }
  if (kind == CH_OBJECT && u_is_object(supplier) &&
      u_is_function(u_get(supplier, "get"))) {
    return gdx_invoke(supplier, "get", zxv_list(zxv_number(count)));
  }
  zx_value items = zxv_array(), empty = kind == CH_OBJECT ? zxv_null() : zxv_number(0);
  gdx_extend(items, count, empty);
  return items;
}

static void channel_check(zx_value items, int index) {
  if (index < 0 || index >= zxv_length(items)) {
    px_throw("ArrayIndexOutOfBoundsException", zxv_null());
  }
}

/* Every channel reads its values from the first argument on, as upstream does. */
static zx_value channel_add(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), values = u_at(args, 1), data = u_get(self, "data");
  int kind = u_int(binding, 1), stride = u_num(self, "strideSize"), from = 1,
      at = stride * (int)u_num(u_get(self, "__owner"), "size");
  if (zxv_is_array(values) && zxv_length(args) == 2) {
    from = 0;
  } else {
    values = args;
  }
  for (int k = 0; k < stride; k++) {
    channel_check(values, from + k);
    zx_value value = u_at(values, from + k);
    if (kind != CH_OBJECT) {
      value = gdx_unbox(value);
      if (u_is_null(value)) {
        px_throw("NullPointerException", zxv_null());
      }
      if (!zxv_is_number(value)) {
        px_throw("ClassCastException", zxv_null());
      }
      value = gdx_field_number(value, kind);
    }
    channel_check(data, at + k);
    zxv_set(data, zxv_number(at + k), value);
  }
  return zxv_undefined();
}

static zx_value channel_swap(zx_value self, zx_value args) {
  zx_value data = u_get(self, "data");
  int stride = u_num(self, "strideSize"), i = stride * u_int(args, 0),
      k = stride * u_int(args, 1);
  for (int end = i + stride; i < end; i++, k++) {
    channel_check(data, i);
    channel_check(data, k);
    zx_value held = u_at(data, i);
    zxv_set(data, zxv_number(i), u_at(data, k));
    zxv_set(data, zxv_number(k), held);
  }
  return zxv_undefined();
}

static zx_value channel_resize(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), data = u_get(self, "data");
  int count = (int)u_num(self, "strideSize") * u_int(args, 0);
  zx_value next = channel_storage(u_int(binding, 1), count, zxv_null());
  for (int i = 0; i < count && i < zxv_length(data); i++) {
    zxv_set(next, zxv_number(i), u_at(data, i));
  }
  u_set(self, "data", next);
  return zxv_undefined();
}

static zx_value channel_make(zx_value owner, int kind, zx_value id, int stride,
                             int size, zx_value supplier) {
  zx_value self = zxv_object();
  zx_value methods;
  if (gdx_class(self, "channel", kind, &methods)) {
    gdx_share_number(methods, "id", 1);
    gdx_share_number(methods, "strideSize", 1);
    gdx_share(methods, "add", channel_add, kind, 0);
    gdx_share_self(methods, "swap", channel_swap);
    gdx_share(methods, "setCapacity", channel_resize, kind, 0);
    gdx_implement(methods, PARALLEL ".Channel");
    static const char *const classes[] = {
        PARALLEL ".FloatChannel", PARALLEL ".IntChannel", PARALLEL ".ObjectChannel"};
    gdx_identify(methods, classes[kind]);
  }
  zxv_set(self, zxv_string("id"), gdx_field_number(id, 1));
  zxv_set(self, zxv_string("strideSize"), gdx_field_number(zxv_number(stride), 1));
  zx_value data = channel_storage(kind, size * stride, supplier);
  u_set(self, "data", data);
  u_set(self, "__owner", owner);

  return self;
}

/* The array that a channel belongs to comes first, as for Java's inner classes. */
static zx_value channel_new(zx_value kind, zx_value args) {
  zx_value owner = u_at(args, 0);
  if (u_is_null(owner) || u_is_undefined(owner)) {
    px_throw("NullPointerException", zxv_null());
  }
  return channel_make(owner, (int)zxv_as_number(kind), u_at(args, 1), u_int(args, 2),
                      u_int(args, 3), u_at(args, 4));
}

/* Java names a type of numbers with a class object. */
static int channel_kind(zx_value type) {
  int named = !u_is_null(type) && u_is_function(u_get(type, "getName"));
  zx_value name = named ? zxv_method0(type, "getName") : type;
  return u_is(name, "float") ? CH_FLOAT : u_is(name, "int") ? CH_INT : CH_OBJECT;
}

static zx_value channel_supply(zx_value type, zx_value args) {
  return channel_storage(channel_kind(type), u_int(args, 0), zxv_null());
}

/* A type names the numbers of a channel or is a class. A supplier makes the array. */
static zx_value descriptor_make(zx_value unused, zx_value args) {
  zx_value self = zxv_object(), type = u_at(args, 1), methods;
  if (gdx_class(self, "channel_descriptor", 0, &methods)) {
    gdx_identify(methods, PARALLEL ".ChannelDescriptor");
  }
  gdx_number_field(self, "id", 1, u_at(args, 0));
  gdx_number_field(self, "count", 1, u_at(args, 2));
  int named = zxv_is_string(type) || !u_is_undefined(u_get(type, "__gdxClass")) ||
              u_is_function(u_get(type, "getName"));
  u_set(self, "type", named ? type : zxv_null());
  u_set(self, "arraySupplier",
        named ? zxv_record("get", zxv_bind(channel_supply, type)) : type);
  return self;
}

enum {
  PA_ADD_CHANNEL,
  PA_GET_CHANNEL,
  PA_REMOVE_ARRAY,
  PA_ADD,
  PA_REMOVE,
  PA_CLEAR,
  PA_CAPACITY
};

static int parallel_find(zx_value channels, double id) {
  for (int i = 0; i < zxv_length(channels); i++) {
    if (u_num(u_at(channels, i), "id") == id) {
      return i;
    }
  }
  return -1;
}

static zx_value parallel_channel(zx_value self, zx_value channels, zx_value args,
                                 int make) {
  zx_value descriptor = u_at(args, 0), start = u_at(args, 1);
  if (u_is_null(descriptor)) {
    px_throw("NullPointerException", zxv_null());
  }
  int at = parallel_find(channels, u_num(descriptor, "id"));
  if (at >= 0 || !make) {
    return at < 0 ? zxv_null() : u_at(channels, at);
  }
  zx_value channel =
      channel_make(self, channel_kind(u_get(descriptor, "type")),
                   u_get(descriptor, "id"), u_num(descriptor, "count"),
                   u_num(self, "capacity"), u_get(descriptor, "arraySupplier"));
  if (!u_is_undefined(start) && !u_is_null(start)) {
    zxv_method1(start, "init", channel);
  }
  u_push(channels, channel);
  return channel;
}

static zx_value parallel_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), channels = u_get(self, "arrays");
  int op = u_int(binding, 1), count = zxv_length(channels), size = u_num(self, "size");
  switch (op) {
  case PA_ADD_CHANNEL:
  case PA_GET_CHANNEL:
    return parallel_channel(self, channels, args, op == PA_ADD_CHANNEL);
  case PA_REMOVE_ARRAY: {
    int at = parallel_find(channels, u_int(args, 0));
    channel_check(channels, at);
    zx_value last = zxv_method0(channels, "pop");
    if (at < count - 1) {
      zxv_set(channels, zxv_number(at), last);
    }
    break;
  }
  case PA_ADD: {
    zx_value values =
        zxv_length(args) == 1 && zxv_is_array(u_at(args, 0)) ? u_at(args, 0) : args;
    if (size == (int)u_num(self, "capacity")) {
      px_throw("GdxRuntimeException",
               zxv_string("Capacity reached, cannot add other elements"));
    }
    for (int i = 0; i < count; i++) {
      gdx_invoke(u_at(channels, i), "add", zxv_list(zxv_number(0), values));
    }
    u_number(self, "size", size + 1);
    break;
  }
  case PA_REMOVE:
    for (int i = 0; i < count; i++) {
      zxv_method2(u_at(channels, i), "swap", u_at(args, 0), zxv_number(size - 1));
    }
    u_number(self, "size", size - 1);
    break;
  case PA_CLEAR:
    u_set(self, "arrays", zxv_array());
    u_number(self, "size", 0);
    break;
  case PA_CAPACITY:
    if (u_int(args, 0) != (int)u_num(self, "capacity")) {
      for (int i = 0; i < count; i++) {
        zxv_method1(u_at(channels, i), "setCapacity", u_at(args, 0));
      }
      u_set(self, "capacity", u_at(args, 0));
    }
    break;
  }
  return zxv_undefined();
}

static zx_value parallel_new(zx_value unused, zx_value args) {
  zx_value self = zxv_object();
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"addChannel", "getChannel",    "removeArray",
                                        "addElement", "removeElement", "clear",
                                        "setCapacity"};
    gdx_share_number(methods, "capacity", 1);
    gdx_share_number(methods, "size", 1);
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], parallel_method, i, 0);
    }
    gdx_identify(methods, PARALLEL);
  }
  zxv_set_prototype(self, methods);
  zxv_set(self, zxv_string("capacity"), gdx_field_number(u_at(args, 0), 1));
  zxv_set(self, zxv_string("size"), gdx_field_number(zxv_number(0), 1));
  u_set(self, "arrays", zxv_array());

  return self;
}

static zx_value parallel_class(void) {
  zx_value type = gdx_register(zxv_bind(parallel_new, zxv_null()), PARALLEL, 0, NULL);
  const int inner = GDX_MEMBER;
  u_set(type, "Channel", gdx_register(zxv_object(), PARALLEL ".Channel", inner, NULL));
  u_set(type, "ChannelInitializer",
        gdx_register(zxv_object(), PARALLEL ".ChannelInitializer", inner | GDX_STATIC,
                     NULL));
  u_set(type, "ChannelDescriptor",
        gdx_register(zxv_bind(descriptor_make, zxv_null()),
                     PARALLEL ".ChannelDescriptor", inner | GDX_STATIC, NULL));
  u_set(type, "FloatChannel",
        gdx_register(zxv_bind(channel_new, zxv_number(CH_FLOAT)),
                     PARALLEL ".FloatChannel", inner, PARALLEL ".Channel"));
  u_set(type, "IntChannel",
        gdx_register(zxv_bind(channel_new, zxv_number(CH_INT)), PARALLEL ".IntChannel",
                     inner, PARALLEL ".Channel"));
  u_set(type, "ObjectChannel",
        gdx_register(zxv_bind(channel_new, zxv_number(CH_OBJECT)),
                     PARALLEL ".ObjectChannel", inner, PARALLEL ".Channel"));
  return type;
}
#endif
