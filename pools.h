#ifndef GDX_POOLS_H
#define GDX_POOLS_H

#define POOL_NAME "com.badlogic.gdx.utils.Pool"
#define SUPPLIER_POOL "com.badlogic.gdx.utils.DefaultPool"
#define REFLECT_POOL "com.badlogic.gdx.utils.ReflectionPool"
#define MANAGER_NAME "com.badlogic.gdx.utils.PoolManager"

static zx_value pool_create(zx_value self) {
  zx_value factory = u_get(self, "__factory");
  if (u_is_undefined(factory)) {
    return gdx_invoke(self, "newObject", zxv_array());
  }
  if (u_is_null(factory)) {
    map_error("NullPointerException");
  }
  return u_is_function(factory) ? zxv_call0(factory) : zxv_method0(factory, "get");
}

static void pool_reset(zx_value item) {
  if (u_is_object(item) &&
      zxv_truth(zxv_get(item, gdx_marker(zxv_string(GDX_POOLABLE))))) {
    zxv_method0(item, "reset");
  }
}

static void pool_peak(zx_value self, zx_value stack) {
  if (zxv_length(stack) > u_num(self, "peak")) {
    u_number(self, "peak", zxv_length(stack));
  }
}

static zx_value pool_obtain(zx_value self, zx_value args) {
  zx_value stack = u_get(self, "__free");
  return zxv_length(stack) ? zxv_method0(stack, "pop") : pool_create(self);
}

static zx_value pool_fill(zx_value self, zx_value args) {
  zx_value stack = u_get(self, "__free");
  int limit = u_num(self, "max"), count = u_int(args, 0);
  for (int i = 0; i < count && (int)zxv_length(stack) < limit; i++) {
    u_push(stack, pool_create(self));
  }
  pool_peak(self, stack);
  return zxv_undefined();
}

static zx_value pool_free(zx_value self, zx_value args) {
  zx_value stack = u_get(self, "__free"), item = u_at(args, 0);
  if (u_is_null(item)) {
    gdx_raise("IllegalArgumentException", "object cannot be null.", 0, 0, 0);
  }
  if (zxv_length(stack) < u_num(self, "max")) {
    u_push(stack, item);
    pool_peak(self, stack);
  }
  pool_reset(item);
  return zxv_undefined();
}

static zx_value pool_free_all(zx_value self, zx_value args) {
  zx_value stack = u_get(self, "__free"), items = u_at(args, 0);
  if (u_is_null(items)) {
    gdx_raise("IllegalArgumentException", "objects cannot be null.", 0, 0, 0);
  }
  int count = u_num(items, "size");
  for (int i = 0; i < count; i++) {
    zx_value item = zxv_method1(items, "get", zxv_number(i));
    if (u_is_null(item)) {
      continue;
    }
    if (zxv_length(stack) < u_num(self, "max")) {
      u_push(stack, item);
    }
    pool_reset(item);
  }
  pool_peak(self, stack);
  return zxv_undefined();
}

static zx_value pool_clear(zx_value self, zx_value args) {
  zx_value stack = u_get(self, "__free");
  for (int i = 0, n = zxv_length(stack); i < n; i++) {
    pool_reset(u_at(stack, i));
  }
  u_set(self, "__free", zxv_array());
  return zxv_undefined();
}

static zx_value pool_count(zx_value self, zx_value args) {
  return zxv_number(zxv_length(u_get(self, "__free")));
}

static zx_value pool_new_object(zx_value self, zx_value args) {
  return pool_create(self);
}

/* A subclass of Pool overrides newObject() and has no factory. */
static zx_value pool_init(zx_value factory, zx_value capacity, zx_value max) {
  if (!u_is_undefined(capacity) && gdx_i32(u_value_number(capacity)) < 0) {
    gdx_raise("NegativeArraySizeException", "#", u_value_number(capacity), 0, 0);
  }
  zx_value self =
      zxv_record("__factory", factory, "__free", zxv_array(), "peak", zxv_number(0));
  u_number(self, "max",
           u_is_undefined(max) ? 2147483647 : gdx_i32(u_value_number(max)));
  zx_value methods;
  if (gdx_class(self, "pool", !u_is_undefined(factory), &methods)) {
    if (!u_is_undefined(factory)) {
      gdx_share_self(methods, "newObject", pool_new_object);
    }
    gdx_share_self(methods, "obtain", pool_obtain);
    gdx_share_self(methods, "fill", pool_fill);
    gdx_share_self(methods, "free", pool_free);
    gdx_share_self(methods, "freeAll", pool_free_all);
    gdx_share_self(methods, "clear", pool_clear);
    gdx_share_self(methods, "getFree", pool_count);
    gdx_identify(methods, POOL_NAME);
  }

  return self;
}

static zx_value pool_base_new(zx_value binding, zx_value args) {
  return pool_init(zxv_undefined(), u_at(args, 0), u_at(args, 1));
}

#define FLUSHABLE_POOL "com.badlogic.gdx.utils.FlushablePool"

enum { FLUSH_OBTAIN, FLUSH_FREE, FLUSH_FREE_ALL, FLUSH_ALL };

/* Remembers what obtain() handed out until it is freed or flushed. */
static zx_value flushable_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), used = u_get(self, "obtained"),
           first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case FLUSH_OBTAIN: {
    zx_value item = pool_obtain(self, args);
    zxv_method1(used, "add", item);
    return item;
  }
  case FLUSH_FREE:
    zxv_method2(used, "removeValue", first, zxv_boolean(1));
    return pool_free(self, args);
  case FLUSH_FREE_ALL:
    if (u_is_null(first)) {
      map_error("NullPointerException");
    }
    zxv_method2(used, "removeAll", first, zxv_boolean(1));
    return pool_free_all(self, args);
  default:
    pool_free_all(self, zxv_list(used));
    return zxv_method0(used, "clear");
  }
}

static zx_value flushable_new(zx_value binding, zx_value args) {
  zx_value self = pool_base_new(binding, args);
  u_set(self, "obtained", object_array_new(zxv_array()));

  zx_value methods;
  if (gdx_class(self, "flushable", 0, &methods)) {
    static const char *const names[] = {"obtain", "free", "freeAll", "flush"};
    for (int i = 0; i <= FLUSH_ALL; i++) {
      gdx_share(methods, names[i], flushable_call, i, 0);
    }
    gdx_identify(methods, FLUSHABLE_POOL);
  }

  return self;
}

/* A nested class follows its owner with a "$". */
static zx_value pool_class_name(zx_value type, zx_value info) {
  zx_value java = u_get(type, "getName");
  return u_is_function(java) ? zxv_call_receiver(java, type, zxv_array())
                             : u_get(u_is_undefined(info) ? type : info, "name");
}

static zx_value pool_new(zx_value reflect, zx_value args) {
  zx_value factory = u_at(args, 0);
  if (zxv_truth(reflect)) {
    if (u_is_null(factory)) {
      map_error("NullPointerException");
    }
    zx_value info = gdx_known_class(factory);
    if (u_is_undefined(info) || !((int)u_num(info, "flags") & GDX_DEFAULT_CTOR)) {
      zxv_throw(zxv_record(
          "name", zxv_string("RuntimeException"), "message",
          zxv_concat(
              zxv_string("Class cannot be created (missing no-arg constructor): "),
              pool_class_name(factory, info))));
    }
    factory = u_get(info, u_is_undefined(u_get(info, "create")) ? "class" : "create");
  }
  zx_value self = pool_init(factory, u_at(args, 1), u_at(args, 2));
  return gdx_identify(self, zxv_truth(reflect) ? REFLECT_POOL : SUPPLIER_POOL);
}

enum {
  PM_ADD,
  PM_GET,
  PM_MAYBE_GET,
  PM_HAS,
  PM_OBTAIN,
  PM_MAYBE_OBTAIN,
  PM_FREE,
  PM_CLEAR
};

static void pool_manager_error(zx_value key, int op) {
  zx_value info = zxv_get(gdx_class_table(), key);
  if (u_is_undefined(info)) {
    map_error("GdxRuntimeException");
  }
  const char *start =
      op == PM_ADD      ? "Attempt to add pool with already existing class: class "
      : op == PM_FREE   ? "Attempt to free pooled object with unknown class: class "
      : op == PM_OBTAIN ? "Attempt to get pooled object with unknown class: class "
                        : "Attempt to get pool with unknown class: class ";
  zx_value simple = gdx_info_simple(info),
           text = zxv_concat(zxv_string(start), u_get(info, "name")),
           usage =
               zxv_concat(zxv_string(", register using PoolManager#addPool("), simple);
  if (op == PM_ADD) {
    usage = zxv_concat(usage, zxv_concat(zxv_string(", "), simple));
  }
  usage = zxv_concat(usage, zxv_string("::new)"));
  zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                       zxv_concat(text, usage)));
}

static zx_value pool_manager_call(zx_value context, zx_value args) {
  zx_value pools = u_get(context, "pools"), value = u_at(args, 0);
  int op = u_num(context, "op");
  if (op == PM_CLEAR) {
    zx_value pairs = map_pairs(pools);
    for (int i = 0; i < zxv_length(pairs); i++) {
      zxv_method0(u_at(u_at(pairs, i), 1), "clear");
    }
    return zxv_undefined();
  }
  if (u_is_null(value)) {
    map_error(op == PM_FREE ? "NullPointerException" : "IllegalArgumentException");
  }
  zx_value key;
  if (op == PM_FREE) {
    key = gdx_class_name(value);
  } else {
    zx_value info = gdx_known_class(value);
    key = u_is_undefined(info) ? value : u_get(info, "name");
  }
  zx_value pool = zxv_method1(pools, "get", key);
  if (op == PM_ADD) {
    zx_value supplied = u_at(args, 1);
    if (u_is_function(supplied) ||
        (u_is_object(supplied) && u_is_function(u_get(supplied, "get")))) {
      zx_value create = zxv_array();
      u_push(create, supplied);
      supplied = pool_new(zxv_boolean(0), create);
    }
    /* Registration replaces the previous pool even when it reports a duplicate. */
    zxv_method2(pools, "set", key, supplied);
    if (!u_is_undefined(pool) && !u_is_null(pool)) {
      pool_manager_error(key, op);
    }
    return zxv_undefined();
  }
  if (op == PM_HAS) {
    return zxv_method1(pools, "has", key);
  }
  if (u_is_undefined(pool) || u_is_null(pool)) {
    if (op == PM_MAYBE_GET || op == PM_MAYBE_OBTAIN) {
      return zxv_null();
    }
    pool_manager_error(key, op);
  }
  if (op == PM_FREE) {
    return zxv_method1(pool, "free", value);
  }
  return op == PM_OBTAIN || op == PM_MAYBE_OBTAIN ? zxv_method0(pool, "obtain") : pool;
}

static zx_value pool_manager_new(zx_value context, zx_value args) {
  zx_value pools = zxv_new_map(zxv_array()), self = zxv_object();
  static const char *const names[] = {"addPool", "getPool", "getPoolOrNull",
                                      "hasPool", "obtain",  "obtainOrNull",
                                      "free",    "clear"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i],
          zxv_bind(pool_manager_call, zxv_record("pools", pools, "op", zxv_number(i))));
  }
  return gdx_identify(self, MANAGER_NAME);
}
#endif
