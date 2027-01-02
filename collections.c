#include "value.h"
#include "type_registry.h"
#include "array_random.h"
#include "array_strings.h"
#include "long_value.h"

/* libGDX semantics over the shared portable Map/Set storage. hash_table.h gives the
 * order that the hash tables of libGDX have. */
enum {
  M_OBJECT,
  M_OBJECT_INT,
  M_OBJECT_FLOAT,
  M_OBJECT_LONG,
  M_INT_OBJECT,
  M_INT_INT,
  M_INT_FLOAT,
  M_LONG_OBJECT
};

#define GDX_UTIL "com.badlogic.gdx.utils."

static const char *map_type_name(int kind) {
  static const char *const names[] = {
      GDX_UTIL "ObjectMap",     GDX_UTIL "ObjectIntMap", GDX_UTIL "ObjectFloatMap",
      GDX_UTIL "ObjectLongMap", GDX_UTIL "IntMap",       GDX_UTIL "IntIntMap",
      GDX_UTIL "IntFloatMap",   GDX_UTIL "LongMap"};
  return names[kind];
}

enum {
  M_PUT,
  M_MISSING,
  M_GET,
  M_INCREMENT,
  M_REMOVE,
  M_EMPTY,
  M_NOT_EMPTY,
  M_CLEAR,
  M_CONTAINS_KEY,
  M_CONTAINS_VALUE,
  M_FIND,
  M_PUT_ALL,
  M_EQUAL,
  M_IDENTICAL,
  M_HASH,
  M_ENTRIES,
  M_KEYS,
  M_VALUES,
  M_ITERATOR
};

/* An exception without a text, as those of the JVM itself. */
static void map_error(const char *name) {
  zx_value error = zxv_record("name", zxv_string(name));
  zxv_throw(error);
}

static void map_nested(void) {
  gdx_raise("GdxRuntimeException", "#iterator() cannot be used nested.", 0, 0, 0);
}

static int map_equal(zx_value a, zx_value b, int identity) {
  if (zxv_equal(a, b)) {
    return 1;
  }
  if (identity || !u_is_object(a)) {
    return 0;
  }
  return u_is_function(u_get(a, "equals")) && zxv_truth(zxv_method1(a, "equals", b));
}

static zx_value map_pairs(zx_value map) {
  zx_value iterator = zxv_method0(map, "entries"), out = zxv_array();
  for (;;) {
    zx_value step = zxv_method0(iterator, "next");
    if (zxv_truth(u_get(step, "done"))) {
      break;
    }
    u_push(out, u_get(step, "value"));
  }
  return out;
}

static zx_value map_long(zx_value value) {
  if (!gdx_is_long(value)) {
    map_error("IllegalArgumentException");
  }
  return gdx_long_same(value);
}

static int collection_key_kind(zx_value self) {
  zx_value kind = u_get(self, "__gdxSetKind");
  return u_is_undefined(kind) ? u_num(self, "__gdxMapKind") : u_value_number(kind);
}

static zx_value table_slots(zx_value self);
static int table_find(zx_value self, zx_value slots, zx_value key);

static zx_value map_key(zx_value self, zx_value key) {
  int kind = collection_key_kind(self);
  if (kind == M_LONG_OBJECT) {
    return map_long(key);
  }
  if (kind >= M_INT_OBJECT) {
    return zxv_number(gdx_i32(u_value_number(key)));
  }
  if (u_is_null(key) || u_is_undefined(key)) {
    zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                         zxv_string("key cannot be null.")));
  }
  if (u_is_object(key) && !zxv_truth(u_get(self, "__identity")) &&
      !zxv_truth(zxv_method1(u_get(self, "__storage"), "has", key)) &&
      u_is_function(u_get(key, "equals"))) {
    zx_value slots =
        u_is_function(u_get(key, "hashCode")) ? table_slots(self) : zxv_null();
    if (!u_is_null(slots)) {
      int slot = table_find(self, slots, key);
      return slot < 0 ? key : u_at(slots, slot);
    }
    zx_value pairs = map_pairs(u_get(self, "__storage"));
    for (int i = 0; i < zxv_length(pairs); i++) {
      zx_value current = u_at(u_at(pairs, i), 0);
      if (map_equal(key, current, 0)) {
        return current;
      }
    }
  }
  return key;
}

static zx_value map_value(int kind, zx_value value) {
  if (kind == M_OBJECT_LONG) {
    return map_long(value);
  }
  if (kind == M_OBJECT_INT || kind == M_INT_INT) {
    return zxv_number(gdx_i32(u_value_number(value)));
  }
  if (kind == M_OBJECT_FLOAT || kind == M_INT_FLOAT) {
    return zxv_number((float)u_value_number(value));
  }
  return value;
}

static uint32_t map_identity_hash(zx_value value) {
  /* Identity hash values have no numerical contract. Store a stable per-object
   * token only when the caller requests a hash, as for Java Object.hashCode. */
  if (u_is_undefined(u_get(value, "__gdxIdentityHash"))) {
    static unsigned next = 0;
    u_number(value, "__gdxIdentityHash", ++next);
  }
  return (uint32_t)u_num(value, "__gdxIdentityHash");
}

/* A plain number does not tell its class. Each value has the hash of the smallest one
 * that holds it: Integer, Long, Float or Double. */
static uint32_t map_number_hash(double value) {
  if (value == trunc(value) && fabs(value) < 0x1p63) {
    int64_t whole = (int64_t)value;
    return whole == (int32_t)whole
               ? (uint32_t)whole
               : (uint32_t)(whole ^ (int64_t)((uint64_t)whole >> 32));
  }
  if ((float)value == value) {
    return gdx_float_bits((float)value);
  }
  uint64_t bits;
  memcpy(&bits, &value, sizeof bits);
  return (uint32_t)(bits ^ bits >> 32);
}

static uint32_t map_hash(zx_value value) {
  if (u_is_null(value) || u_is_undefined(value)) {
    return 0;
  }
  if (zxv_is_number(value)) {
    return map_number_hash(zxv_as_number(value));
  }
  if (zxv_is_string(value)) {
    return gdx_java_string_hash(value);
  }
  if (zxv_equal(value, zxv_boolean(1))) {
    return 1231;
  }
  if (zxv_equal(value, zxv_boolean(0))) {
    return 1237;
  }
  if (u_is_function(u_get(value, "hashCode"))) {
    return (uint32_t)gdx_i32(u_value_number(zxv_method0(value, "hashCode")));
  }
  return map_identity_hash(value);
}

static uint32_t map_key_hash(zx_value self, zx_value key) {
  return u_is_object(key) && zxv_truth(u_get(self, "__identity"))
             ? map_identity_hash(key)
             : map_hash(key);
}

#include "hash_table.h"
#include "capacity.h"
#include "indexed_iterator.h"
#include "array_supply.h"
#include "sorted_list.h"
#include "pooled_list.h"
#include "collections_array.h"
#include "predicates.h"
#include "array_iteration.h"

static zx_value collection_pairs(zx_value owner);
static zx_value ordered_cursor(zx_value owner, int mode, zx_value cursor);
static zx_value map_iteration(zx_value self, int projection);

static zx_value map_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           storage = u_get(self, "__storage");
  int op = u_int(binding, 1), kind = u_num(self, "__gdxMapKind");
  int primitive = kind != M_OBJECT && kind != M_INT_OBJECT && kind != M_LONG_OBJECT;
  if (op == M_EMPTY || op == M_NOT_EMPTY) {
    return zxv_boolean((u_num(self, "size") == 0) == (op == M_EMPTY));
  }
  if (op == M_CLEAR) {
    table_clear(self);
    return zxv_undefined();
  }
  if (op == M_PUT_ALL) {
    /* Only an ordered map asks another one for its order. */
    zx_value pairs = u_is_undefined(u_get(self, "__order")) ? table_pairs(first, 0)
                                                            : collection_pairs(first);
    table_ensure(self, u_num(first, "size"));
    for (int i = 0; i < zxv_length(pairs); i++) {
      zxv_method2(self, "put", u_at(u_at(pairs, i), 0), u_at(u_at(pairs, i), 1));
    }
    return zxv_undefined();
  }
  if (op >= M_ENTRIES) {
    return map_iteration(self, op == M_KEYS ? 1 : op == M_VALUES ? 2 : 0);
  }
  if (op == M_EQUAL || op == M_IDENTICAL) {
    if (zxv_equal(self, first)) {
      return zxv_boolean(1);
    }
    if (!u_is_object(first) || u_is_undefined(u_get(first, "__gdxMapKind")) ||
        u_num(first, "__gdxMapKind") != kind ||
        u_num(first, "size") != u_num(self, "size")) {
      return zxv_boolean(0);
    }
    zx_value pairs = map_pairs(storage), other = u_get(first, "__storage");
    for (int i = 0; i < zxv_length(pairs); i++) {
      zx_value pair = u_at(pairs, i), key = map_key(first, u_at(pair, 0));
      if (!zxv_truth(zxv_method1(other, "has", key)) ||
          !map_equal(u_at(pair, 1), zxv_method1(other, "get", key),
                     op == M_IDENTICAL)) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  }
  if (op == M_HASH) {
    uint32_t hash = u_num(self, "size");
    zx_value pairs = map_pairs(storage);
    for (int i = 0; i < zxv_length(pairs); i++) {
      zx_value pair = u_at(pairs, i);
      uint32_t key = kind == M_LONG_OBJECT ? (uint32_t)gdx_long_bits(u_at(pair, 0))
                                           : map_key_hash(self, u_at(pair, 0));
      uint32_t value = (kind == M_OBJECT_FLOAT || kind == M_INT_FLOAT)
                           ? gdx_float_bits(u_value_number(u_at(pair, 1)))
                       : kind == M_OBJECT_LONG ? (uint32_t)gdx_long_bits(u_at(pair, 1))
                                               : map_hash(u_at(pair, 1));
      hash += (kind >= M_INT_OBJECT ? key * 31 : key) + value;
    }
    return zxv_number(gdx_i32(hash));
  }
  if (op == M_CONTAINS_VALUE || op == M_FIND) {
    if (primitive) {
      first = map_value(kind, first);
    }
    zx_value pairs = op == M_FIND ? table_pairs(self, 1) : map_pairs(storage);
    int identity = !primitive && zxv_truth(u_at(args, 1));
    int floating = kind == M_OBJECT_FLOAT || kind == M_INT_FLOAT;
    int epsilon =
        floating &&
        !u_is_undefined(u_at(args, op == M_FIND && kind == M_INT_FLOAT ? 2 : 1));
    for (int i = 0; i < zxv_length(pairs); i++) {
      zx_value pair = u_at(pairs, i);
      int equal =
          epsilon
              ? fabs((float)(u_value_number(first) - u_value_number(u_at(pair, 1)))) <=
                    (float)u_at_number(args, 1)
              : map_equal(first, u_at(pair, 1), identity);
      if (equal) {
        return op == M_FIND ? u_at(pair, 0) : zxv_boolean(1);
      }
    }
    return op == M_FIND
               ? (kind >= M_INT_OBJECT ? u_at(args, primitive ? (epsilon ? 2 : 1) : 2)
                                       : zxv_null())
               : zxv_boolean(0);
  }
  if (kind == M_OBJECT_LONG && op != M_CONTAINS_KEY) {
    map_long(u_at(args, 1));
    if (!u_is_undefined(u_at(args, 2))) {
      map_long(u_at(args, 2));
    }
  }
  zx_value key = map_key(self, first);
  int present = zxv_truth(zxv_method1(storage, "has", key));
  zx_value old = present ? zxv_method1(storage, "get", key) : zxv_null();
  if (op == M_CONTAINS_KEY) {
    return zxv_boolean(present);
  }
  if (op == M_GET) {
    return present ? old : (u_is_undefined(u_at(args, 1)) ? zxv_null() : u_at(args, 1));
  }
  if (op == M_REMOVE) {
    if (present) {
      table_remove(self, key);
    }
    return present ? old : (primitive ? u_at(args, 1) : zxv_null());
  }
  zx_value value = u_at(args, 1);
  if (op == M_INCREMENT) {
    zx_value before = present ? old : map_value(kind, u_at(args, 1));
    value = kind == M_OBJECT_LONG
                ? gdx_long_value(gdx_long_bits(before) + gdx_long_bits(u_at(args, 2)))
                : map_value(kind,
                            zxv_number(u_value_number(before) + u_at_number(args, 2)));
    zxv_method2(storage, "set", key, value);
    if (!present) {
      table_added(self, key);
    }
    return before;
  }
  if (op == M_PUT || (op == M_MISSING && !present)) {
    zxv_method2(storage, "set", key, map_value(kind, value));
    if (!present) {
      table_added(self, key);
    }
  }
  return primitive ? (present ? old : u_at(args, 2)) : old;
}

static zx_value collection_pairs(zx_value owner) {
  zx_value order = u_get(owner, "__order");
  if (!u_is_undefined(order)) {
    zx_value pairs = zxv_array(), keys = u_get(order, "items");
    int set = !u_is_undefined(u_get(owner, "__gdxSetKind"));
    for (int i = 0; i < u_num(order, "size"); i++) {
      zx_value key = u_at(keys, i);
      u_push(pairs, zxv_list(key, set ? key : zxv_method1(owner, "get", key)));
    }
    return pairs;
  }
  return table_pairs(owner, 0);
}

enum { I_NEXT, I_HAS, I_SELF, I_REMOVE, I_RESET, I_ARRAY };

static void cursor_has_next(zx_value cursor, zx_value map, int mode, int available) {
  if (mode == 1 && collection_key_kind(map) >= M_INT_OBJECT) {
    u_set(cursor, "hasNext", zxv_boolean(available));
  } else if (mode == 1 && !u_is_undefined(u_get(map, "__gdxSetKind"))) {
    u_set(cursor, "hasNextValue", zxv_boolean(available));
  }
}

/* Puts CURSOR before the first entry: at a place of the table, which can change while
 * the program walks through it, or before pairs where the keys have no hash. */
static void cursor_start(zx_value cursor, zx_value map, int mode) {
  zx_value pairs =
      u_is_null(table_slots(map)) ? collection_pairs(map) : zxv_undefined();
  int more = zxv_is_array(pairs) && zxv_length(pairs) > 0;
  u_set(cursor, "__pairs", pairs);
  u_number(cursor, "__index", 0);
  u_number(cursor, "__last", -2);
  if (u_is_undefined(pairs)) {
    table_rewind(cursor, map);
    more = u_num(cursor, "__index") < TABLE_END / 2;
  }
  cursor_has_next(cursor, map, mode, more);
}

static zx_value map_iterator_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), map = u_get(self, "__map"),
           pairs = u_get(self, "__pairs");
  int op = u_int(binding, 1), index = table_number(self, "__index"),
      mode = table_number(self, "__mode"), table = u_is_undefined(pairs);
  if (!zxv_truth(u_get(self, "__valid"))) {
    map_nested();
  }
  if (op == I_SELF) {
    return self;
  }
  if (op == I_HAS) {
    zx_value flag = u_get(self, "hasNextValue");
    return !u_is_undefined(flag) ? flag
           : table               ? zxv_boolean(index < TABLE_END / 2)
                                 : zxv_boolean(index < zxv_length(pairs));
  }
  if (op == I_RESET) {
    cursor_start(self, map, mode);
    return zxv_undefined();
  }
  if (op == I_REMOVE) {
    int last = u_num(self, "__last");
    if (last < -1) {
      gdx_raise("IllegalStateException", "next must be called before remove.", 0, 0, 0);
    }
    u_number(self, "__last", -2);
    if (table) {
      u_number(self, "__last", last);
      table_drop(self, map);
      u_number(self, "__last", -2);
      return zxv_undefined();
    }
    zx_value key = u_at(u_at(pairs, last), 0);
    zx_value storage = u_get(map, "__storage");
    if (zxv_truth(zxv_method1(storage, "delete", key))) {
      u_number(map, "size", u_num(map, "size") - 1);
    }
    return zxv_undefined();
  }
  if (op == I_ARRAY) {
    zx_value target = u_at(args, 0);
    if (u_is_undefined(target)) {
      int kind = collection_key_kind(map);
      const char *name =
          (mode == 1 && kind == M_LONG_OBJECT) || (mode == 2 && kind == M_OBJECT_LONG)
              ? "LongArray"
          : mode == 1 && kind >= M_INT_OBJECT                            ? "IntArray"
          : mode == 2 && (kind == M_OBJECT_INT || kind == M_INT_INT)     ? "IntArray"
          : mode == 2 && (kind == M_OBJECT_FLOAT || kind == M_INT_FLOAT) ? "FloatArray"
                                                                         : "Array";
      /* Literal imports keep the provider boundary visible to the linker. */
      zx_value ctor =
          u_is(zxv_string(name), "IntArray")    ? zxv_import("./arrays.c", "IntArray")
          : u_is(zxv_string(name), "LongArray") ? zxv_import("./arrays.c", "LongArray")
          : u_is(zxv_string(name), "FloatArray")
              ? zxv_import("./arrays.c", "FloatArray")
              : zxv_undefined();
      target = u_is_undefined(ctor) ? object_array_new(zxv_array()) : zxv_call0(ctor);
    }
    while (table ? u_num(self, "__index") < TABLE_END / 2
                 : u_num(self, "__index") < zxv_length(pairs)) {
      zxv_method1(target, "add", zxv_method0(self, "next"));
    }
    return target;
  }
  int more = index < (table ? TABLE_END / 2 : (int)zxv_length(pairs));
  if (more && mode == 1) {
    zx_value flag = u_get(self, "hasNextValue");
    more = u_is_undefined(flag) || zxv_truth(flag);
  }
  if (!more) {
    map_error("NoSuchElementException");
  }
  zx_value key, value = zxv_null();
  if (table) {
    key = table_step(self, map, index);
    more = mode == 1 && u_num(self, "__index") < TABLE_END / 2;
    if (mode != 1 && !u_is_null(key)) {
      value = zxv_method1(u_get(map, "__storage"), "get", key);
    }
  } else {
    zx_value pair = u_at(pairs, index);
    key = u_at(pair, 0);
    value = u_at(pair, 1);
    more = index + 1 < zxv_length(pairs);
    u_number(self, "__last", index);
    u_number(self, "__index", index + 1);
  }
  cursor_has_next(self, map, mode, more);
  if (mode) {
    return mode == 1 ? key : value;
  }
  zx_value entry = u_get(self, "__entry");
  u_set(entry, "key", key);
  u_set(entry, "value", value);
  return entry;
}

static zx_value map_entry_text(zx_value binding, zx_value args) {
  zx_value entry = u_at(binding, 0);
  zx_value key = gdx_element_text(u_get(entry, "key"));
  int kind = u_int(binding, 1);
  zx_value text = kind == M_INT_FLOAT || kind == M_OBJECT_FLOAT
                      ? gdx_float_text(u_num(entry, "value"))
                      : gdx_element_text(u_get(entry, "value"));
  return zxv_concat(zxv_concat(key, zxv_string("=")), text);
}

static zx_value collection_cursor(zx_value self, int mode, zx_value iterator) {
  if (u_is_undefined(u_get(iterator, "__map"))) {
    u_set(iterator, "__map", self);
    u_number(iterator, "__mode", mode);
    if (mode == 0) {
      int kind = u_num(self, "__gdxMapKind");
      zx_value entry = zxv_object();
      u_set(entry, "toString", u_bind(map_entry_text, entry, kind, 0));
      u_set(iterator, "__entry", cursor_identify(entry, map_type_name(kind), ".Entry"));
    }
    static const char *const methods[] = {"next",   "hasNext", "iterator",
                                          "remove", "reset",   "toArray"};
    for (int i = 0; i < 6; i++) {
      u_set(iterator, methods[i], u_bind(map_iterator_method, iterator, i, 0));
    }
    zx_value set = u_get(self, "__gdxSetKind");
    if (u_is_undefined(set)) {
      static const char *const views[] = {".Entries", ".Keys", ".Values"};
      cursor_identify(iterator, map_type_name(u_num(self, "__gdxMapKind")),
                      views[mode]);
    } else {
      int kind = u_value_number(set);
      cursor_identify(iterator,
                      kind == M_OBJECT       ? GDX_UTIL "ObjectSet.ObjectSet"
                      : kind == M_INT_OBJECT ? GDX_UTIL "IntSet.IntSet"
                                             : GDX_UTIL "LongSet.LongSet",
                      "Iterator");
    }
  }
  cursor_start(iterator, self, mode);
  return iterator;
}

static zx_value map_iteration(zx_value self, int mode) {
  const char *slot = mode == 0   ? "__entriesIterator"
                     : mode == 1 ? "__keysIterator"
                                 : "__valuesIterator";
  zx_value iterator = iterator_acquire(self, slot);
  return u_is_undefined(u_get(self, "__order"))
             ? collection_cursor(self, mode, iterator)
             : ordered_cursor(self, mode, iterator);
}

static zx_value map_text(zx_value self, zx_value args) {
  zx_value pairs = u_is_undefined(u_get(self, "__order")) ? table_pairs(self, 1)
                                                          : collection_pairs(self),
           parts = zxv_array(), separator = u_at(args, 0);
  int kind = u_num(self, "__gdxMapKind");
  for (int i = 0; i < zxv_length(pairs); i++) {
    zx_value key = u_at(u_at(pairs, i), 0), value = u_at(u_at(pairs, i), 1);
    zx_value left = zxv_equal(self, key) ? zxv_string("(this)") : gdx_element_text(key);
    zx_value right = zxv_equal(self, value) ? zxv_string("(this)")
                     : kind == M_OBJECT_FLOAT || kind == M_INT_FLOAT
                         ? gdx_float_text(u_value_number(value))
                         : gdx_element_text(value);
    u_push(parts, zxv_concat(zxv_concat(left, zxv_string("=")), right));
  }
  /* Maps with primitive keys print brackets and take no separator. */
  if (kind >= M_INT_OBJECT || !u_is_undefined(separator)) {
    return gdx_join_elements(parts, kind >= M_INT_OBJECT ? zxv_undefined() : separator);
  }
  zx_value body = gdx_join_elements(parts, zxv_string(", "));
  return zxv_concat(zxv_concat(zxv_string("{"), body), zxv_string("}"));
}

static zx_value new_map_value(int kind, zx_value source, int capacity, float load) {
  zx_value self = zxv_object();
  u_set(self, "__storage", zxv_new_map(zxv_array()));
  u_number(self, "__gdxMapKind", kind);
  u_number(self, "size", 0);
  u_number(self, "__load", load);
  table_begin(self, table_size(capacity, load));
  zx_value methods;
  if (gdx_class(self, "new_map", kind, &methods)) {
    static const char *const names[] = {
        "put",     "putMissing", "get",    "getAndIncrement", "remove",
        "isEmpty", "notEmpty",   "clear",  "containsKey",     "containsValue",
        "findKey", "putAll",     "equals", "equalsIdentity",  "hashCode",
        "entries", "keys",       "values", "iterator"};
    for (int i = 0; i < 19; i++) {
      if (i == M_INCREMENT &&
          (kind == M_OBJECT || kind == M_INT_OBJECT || kind == M_LONG_OBJECT)) {
        continue;
      }
      if (i == M_IDENTICAL && kind != M_OBJECT && kind != M_INT_OBJECT &&
          kind != M_LONG_OBJECT) {
        continue;
      }
      gdx_share(methods, names[i], map_method, i, 0);
    }
    gdx_share_self(methods, "toString", map_text);
    capacity_share(methods);
    gdx_identify(methods, map_type_name(kind));
  }

  if (u_is_object(source)) {
    table_copy(self, source);
  }
  return self;
}

static zx_value map_constructor(zx_value binding, zx_value args) {
  float load = table_load(args);
  zx_value source = u_at(args, 0);
  int capacity = zxv_is_number(source) ? u_int(args, 0) : 51;
  return new_map_value(zxv_as_number(binding), source, capacity, load);
}

static zx_value identity_map_new(zx_value binding, zx_value args) {
  zx_value config = u_is_object(u_at(args, 0)) ? zxv_array() : args,
           self = map_constructor(zxv_number(M_OBJECT), config);
  identity_mark(self, GDX_UTIL "IdentityMap");
  if (u_is_object(u_at(args, 0))) {
    zxv_method1(self, "putAll", u_at(args, 0));
  }
  return self;
}

#define MAP_VIEWS(map)                                                                 \
  GDX_UTIL map ".Entries", GDX_UTIL map ".Keys", GDX_UTIL map ".Values",               \
      GDX_UTIL map ".Entry"

static zx_value map_entry(int kind) {
  zx_value entry = zxv_object();
  zx_value methods;
  if (gdx_class(entry, "map_entry", kind, &methods)) {
    gdx_share(methods, "toString", map_entry_text, kind, 0);
  }

  return entry;
}

/* Entries, Keys and Values of a map, and the Entry that they hand out. */
static zx_value map_view_new(zx_value binding, zx_value args) {
  int kind = u_int(binding, 0), mode = u_int(binding, 1);
  if (mode < 3) {
    zx_value map = u_at(args, 0);
    if (u_is_null(map) || u_is_undefined(map)) {
      map_error("NullPointerException");
    }
    return collection_cursor(map, mode, zxv_record("__valid", zxv_boolean(1)));
  }
  zx_value entry = map_entry(kind), zero = zxv_number(0);
  int number = kind == M_INT_INT || kind == M_INT_FLOAT || kind == M_OBJECT_INT ||
               kind == M_OBJECT_FLOAT || kind == M_OBJECT_LONG;
  u_set(entry, "key", kind >= M_INT_OBJECT ? zero : zxv_null());
  u_set(entry, "value", number ? zero : zxv_null());
  return cursor_identify(entry, map_type_name(kind), ".Entry");
}

static zx_value map_class(int kind) {
  static const char *const views[] = {"Entries", "Keys", "Values", "Entry"};
  static const char *names[] = {MAP_VIEWS("ObjectMap"),      MAP_VIEWS("ObjectIntMap"),
                                MAP_VIEWS("ObjectFloatMap"), MAP_VIEWS("ObjectLongMap"),
                                MAP_VIEWS("IntMap"),         MAP_VIEWS("IntIntMap"),
                                MAP_VIEWS("IntFloatMap"),    MAP_VIEWS("LongMap")};
  zx_value type = gdx_register(zxv_bind(map_constructor, zxv_number(kind)),
                               map_type_name(kind), GDX_DEFAULT_CTOR, NULL);
  for (int i = 0; i < 4; i++) {
    zx_value view = zxv_bind(map_view_new, zxv_list(zxv_number(kind), zxv_number(i)));
    u_set(type, views[i],
          gdx_register(view, names[kind * 4 + i],
                       GDX_STATIC | GDX_MEMBER | (i == 3 ? GDX_DEFAULT_CTOR : 0),
                       NULL));
  }
  return type;
}

#include "sets.h"
#include "ordered.h"
#include "array_map.h"
#include "bits.h"
#include "queue.h"
#include "pools.h"
#include "pools_shared.h"

static void zx_module_init(void) {
  zxv_type_source(
      "import type { IntArray, LongArray } from \"./arrays.c\";\n"
      "export type Collections = object;\n"
      "export type Pools = object;\n"

      "export interface Poolable {reset():void;}\n"
      "export declare const Poolable:object;\n"
      "export interface PoolSupplier<T> {get():T;}\n"
      "export declare const PoolSupplier:object;\n"
      "export interface Pool<T> {readonly max:number;peak:number;newObject:()=>T;"
      "obtain():T;fill(count:number):void;free(item:T|null):void;"
      "freeAll(items:GdxArray<T>|null):void;getFree():number;clear():void;"
      "}\n"
      "export declare const "
      "Pool:{new<T>(initialCapacity?:number,max?:number):Pool<T>;};\n"
      "export interface FlushablePool<T> extends Pool<T> {flush():void;}\n"
      "export declare const "
      "FlushablePool:{new<T>(initialCapacity?:number,max?:number):FlushablePool<T>;"
      "};\n"
      "export interface DefaultPool<T> extends Pool<T> {}\n"
      "export declare const "
      "DefaultPool:{new<T>(supplier:PoolSupplier<T>|(()=>T),initialCapacity?:number"
      ",max?:number):DefaultPool<T>;};\n"
      "interface PoolClass<T>{new (...args:any[]):T;}\n"
      "interface JavaPoolClass{getName():string;}\n"
      "export interface ReflectionPool<T> extends Pool<T> {}\n"
      "export declare const "
      "ReflectionPool:{new<T>(type:PoolClass<T>|JavaPoolClass,initialCapacity?:numb"
      "er,max?:number):ReflectionPool<T>;};\n"
      "export interface PoolManager "
      "{\n"
      "addPool<T>(type:PoolClass<T>|JavaPoolClass,pool:Pool<T>|PoolSupplier<T>|(()="
      ">T)):void;\n"
      "getPool<T>(type:PoolClass<T>|JavaPoolClass):Pool<T>;"
      "\n"
      "getPoolOrNull<T>(type:PoolClass<T>|JavaPoolClass):Pool<T>|null;"
      "\n"
      "hasPool(type:PoolClass<unknown>|JavaPoolClass):boolean;"
      "\n"
      "obtain<T>(type:PoolClass<T>|JavaPoolClass):T;"
      "\n"
      "obtainOrNull<T>(type:PoolClass<T>|JavaPoolClass):T|null;"
      "\n"
      "free<T>(object:T):void;clear():void;}\n"
      "export declare const PoolManager:{new():PoolManager;};\n"
      "export declare const Pools:{WARN_ON_REFLECTION_POOL_CREATION:boolean;"
      "THROW_ON_REFLECTION_POOL_CREATION:boolean;"
      "get<T>(type:PoolClass<T>,max?:number):Pool<T>;"
      "get(type:JavaPoolClass,max?:number):Pool<any>;"
      "set<T>(type:PoolClass<T>|JavaPoolClass,pool:Pool<T>):void;"
      "set<T>(supplier:PoolSupplier<T>|(()=>T),max?:number):void;"
      "obtain<T>(type:PoolClass<T>):T;obtain(type:JavaPoolClass):any;"
      "free(object:unknown):void;"
      "freeAll(objects:GdxArray<any>|null,samePool?:boolean):void;};\n"
      "export interface ArraySupplier<T> {get(size:number):T;}\n"
      "export type ArrayType<T>=PoolClass<any>|JavaPoolClass|ArraySupplier<T[]>|((s"
      "ize:number)=>T[]);\n"
      "export declare const ArraySupplier:{readonly ANY:ArraySupplier<any>;"
      "object<T>():ArraySupplier<T>;};\n"
      "export interface Predicate<T> {evaluate(item:T):boolean;}\n"
      "export declare const Predicate:object;\n"
      "type Accepts<T>=Predicate<T>|((item:T)=>boolean);\n"
      "interface Cursor<T>{hasNext():boolean;next():T;remove():void;"
      "}\n"
      "interface Source<T>{iterator():Cursor<T>;}\n"
      "export interface PredicateIterator<T> {nextValue:T|null;iterator:Cursor<T>;"
      "predicate:Accepts<any>;end:boolean;peeked:boolean;hasNext():boolean;"
      "next():T;remove():void;"
      "set(source:Cursor<any>|Source<any>,predicate:Accepts<any>):void;}\n"
      "export declare const "
      "PredicateIterator:{new<T>(source:Cursor<T>|Source<T>,predicate:Accepts<T>):P"
      "redicateIterator<T>;};\n"
      "export interface PredicateIterable<T> "
      "{cachedIterator:PredicateIterator<T>|null;iterable:Source<T>;"
      "predicate:Accepts<any>;iterator():PredicateIterator<T>;"
      "set(source:Source<any>,predicate:Accepts<any>):void;}\n"
      "export declare const "
      "PredicateIterable:{new<T>(source:Source<T>,predicate:Accepts<T>):PredicateIt"
      "erable<T>;};\n"
      "export interface AtomicQueue<T> {put(value:T|null):boolean;poll():T|null;"
      "}\n"
      "export declare const AtomicQueue:{new<T>(capacity:number):AtomicQueue<T>;};"
      "\n"
      "export interface IdentityMap<K = unknown, V = unknown> extends "
      "ObjectMap<K,V> {}\n"
      "export declare const "
      "IdentityMap:{new<K,V>(capacity?:number,loadFactor?:number):IdentityMap<K,V>;"
      "new<K,V>(source:IdentityMap<K,V>):IdentityMap<K,V>;};\n"
      "export interface IdentitySet<T = unknown> extends ObjectSet<T> {}\n"
      "export declare const "
      "IdentitySet:{new<T>(capacity?:number,loadFactor?:number):IdentitySet<T>;"
      "new<T>(source:IdentitySet<T>):IdentitySet<T>;"
      "with<T>(source: T[]): IdentitySet<T>; with<T>(...items: T[]): "
      "IdentitySet<T>;};\n"
      "export interface ArrayMap<K = unknown, V = unknown> {\n"
      " keys: K[]; values: V[]; size: number; ordered: boolean;\n"
      " put(key: K, value: V, index?: number): number; putMissing(key: K, value: "
      "V): V | null;\n"
      " insert(index: number, key: K, value: V): void;\n"
      " putAll(map: ArrayMap<K, V>): void; putAll(map: ArrayMap<K, V>, offset: "
      "number, count: number): void;\n"
      " get(key: K, defaultValue?: V): V | null; getKey(value: V, identity: "
      "boolean): K | null;\n"
      " getKeyAt(index: number): K; getValueAt(index: number): V;\n"
      " firstKey(): K; firstValue(): V; peekKey(): K; peekValue(): V;\n"
      " setKey(index: number, key: K): void; setValue(index: number, value: V): "
      "void;\n"
      " containsKey(key: K): boolean; containsValue(value: V, identity: boolean): "
      "boolean;\n"
      " indexOfKey(key: K): number; indexOfValue(value: V, identity: boolean): "
      "number;\n"
      " removeKey(key: K): V | null; removeValue(value: V, identity: boolean): "
      "boolean;\n"
      " removeIndex(index: number): void; isEmpty(): boolean; notEmpty(): boolean;"
      "\n"
      " clear(maximumCapacity?: number): void; shrink(): void; "
      "ensureCapacity(additional: number): void;\n"
      " reverse(): void; shuffle(): void; truncate(size: number): void; "
      "hashCode(): number;\n"
      " equals(other: unknown): boolean; equalsIdentity(other: unknown): boolean; "
      "toString(): string;\n"
      " keyIterator(): Keys<K>; valueIterator(): Values<V>; entries(): "
      "MapEntries<K,V>; iterator(): MapEntries<K,V>; }\n"
      "export declare const ArrayMap: { new <K, V>(capacity?: number): ArrayMap<K, "
      "V>;\n"
      " new <K, V>(ordered: boolean, capacity: number): ArrayMap<K, V>;\n"
      " new <K, V>(keys: ArrayType<K>, values: ArrayType<V>): ArrayMap<K, V>;\n"
      " new <K, V>(ordered: boolean, capacity: number, keys: ArrayType<K>, values: "
      "ArrayType<V>): ArrayMap<K, V>;\n"
      " new <K, V>(other: ArrayMap<K, V>): ArrayMap<K, V>; };\n"
      "export interface Keys<K = unknown> extends MapValues<K> {}\n"
      "export interface Values<V = unknown> extends MapValues<V> {}\n"
      "export interface Entries<K = unknown, V = unknown> extends MapEntries<K,V> "
      "{}\n"
      "export declare const Keys: { new <K>(map: ArrayMap<K, any>): Keys<K> };"
      "\n"
      "export declare const Values: { new <V>(map: ArrayMap<any, V>): Values<V> };"
      "\n"
      "export declare const Entries: { new <K,V>(map: ArrayMap<K,V>): Entries<K,V> "
      "};\n"
      "export interface PooledLinkedList<T = unknown> { add(value: T | null): void;"
      " addFirst(value: T | null): void; size(): number; iter(): void; "
      "iterReverse(): void; next(): T | null; previous(): T | null; remove(): void;"
      " removeLast(): T | null; clear(): void; }\n"
      "export declare const PooledLinkedList: { new <T>(maxPoolSize: number): "
      "PooledLinkedList<T> };\n"
      "export interface OrderedSet<T = unknown> extends ObjectSet<T> { add(key: T, "
      "index?: number): boolean; orderedItems(): GdxArray<T>; removeIndex(index: "
      "number): T; alter(before: T, after: T): boolean; alterIndex(index: number, "
      "after: T): boolean; }\n"
      "export interface OrderedMap<K = unknown, V = unknown> extends ObjectMap<K, "
      "V> { orderedKeys(): GdxArray<K>; removeIndex(index: number): V | null; "
      "alter(before: K, after: K): boolean; alterIndex(index: number, after: K): "
      "boolean; }\n"
      "export declare const OrderedSet: { new <T>(): OrderedSet<T>; new "
      "<T>(capacity: number, loadFactor?: number): OrderedSet<T>; new <T>(source: "
      "OrderedSet<T>): OrderedSet<T>; with<T>(source: T[]): OrderedSet<T>; "
      "with<T>(...items: T[]): OrderedSet<T> };"
      "\n"
      "export declare const OrderedMap: { new <K, V>(): OrderedMap<K, V>; new <K, "
      "V>(capacity: number, loadFactor?: number): OrderedMap<K, V>; new <K, "
      "V>(source: OrderedMap<K, V>): OrderedMap<K, V> };\n"
      "export type OrderedSetIterator<T = unknown> = ObjectSetIterator<T>;\n"
      "export type OrderedMapKeys<K = unknown> = MapValues<K>;\n"
      "export type OrderedMapValues<V = unknown> = MapValues<V>;\n"
      "export type OrderedMapEntries<K = unknown, V = unknown> = MapEntries<K, V>;\n"
      "export declare const OrderedSetIterator: { new <T>(set: OrderedSet<T>): "
      "ObjectSetIterator<T> };\n"
      "export declare const OrderedMapKeys: { new <K>(map: OrderedMap<K, any>): "
      "MapValues<K> };\n"
      "export declare const OrderedMapValues: { new <V>(map: OrderedMap<any, V>): "
      "MapValues<V> };\n"
      "export declare const OrderedMapEntries: { new <K, V>(map: OrderedMap<K, "
      "V>): MapEntries<K, V> };\n"
      "export interface ObjectSet<T = unknown> { size: number; "
      "ensureCapacity(additional: number): void; shrink(maximumCapacity: number): "
      "void; add(value: T): boolean; contains(value: T): boolean; remove(value: "
      "T): boolean; first(): T; clear(maximumCapacity?: number): void; isEmpty(): "
      "boolean; notEmpty(): boolean; equals(other: unknown): boolean; hashCode(): "
      "number; iterator(): ObjectSetIterator<T>; get(value: T): T | null; "
      "toString(separator?: string): string; addAll(source: T[], offset?: number, "
      "count?: number): boolean; addAll(source: GdxArray<T>, offset?: number, "
      "count?: number): void; addAll(source: ObjectSet<T>): void; addAll(...values: "
      "T[]): boolean; }\n"
      "export interface ObjectSetIterator<T> { hasNextValue:boolean; next(): T; "
      "remove(): void; reset(): "
      "void; hasNext(): boolean; iterator(): ObjectSetIterator<T>; "
      "toArray(target?: GdxArray<T>): GdxArray<T>; }\n"
      "export declare const ObjectSet: { new <T>(): ObjectSet<T>; new "
      "<T>(capacity: number, loadFactor?: number): ObjectSet<T>; new <T>(source: "
      "ObjectSet<T>): ObjectSet<T>; with<T>(source: T[]): ObjectSet<T>; "
      "with<T>(...items: T[]): ObjectSet<T> };\n"
      "export declare const ObjectSetIterator: { new <T>(set: ObjectSet<T>): "
      "ObjectSetIterator<T> };\n"
      "export interface IntSet { size: number; ensureCapacity(additional: number): "
      "void; shrink(maximumCapacity: number): void; add(value: number): boolean; "
      "contains(value: number): boolean; remove(value: number): boolean; first(): "
      "number; clear(maximumCapacity?: number): void; isEmpty(): boolean; "
      "notEmpty(): boolean; equals(other: unknown): boolean; hashCode(): number; "
      "iterator(): IntSetIterator; toString(): string; addAll(source: number[] | { "
      "items: number[]; size: number }, offset?: number, count?: number): void; "
      "addAll(source: IntSet): void; addAll(...values: number[]): void; }\n"
      "export interface IntSetIterator { next(): number; remove(): void; reset(): "
      "void; hasNext: boolean; toArray(): IntArray; }\n"
      "export declare const IntSet: { new (): IntSet; new (capacity: number, "
      "loadFactor?: number): IntSet; new (source: IntSet): IntSet; with(source: "
      "number[]): IntSet; with(...items: number[]): IntSet };\n"
      "export declare const IntSetIterator: { new (set: IntSet): IntSetIterator };"
      "\n"
      "export interface LongSet { size: number; ensureCapacity(additional: "
      "number): void; shrink(maximumCapacity: number): void; add(value: number): "
      "boolean; contains(value: number): boolean; remove(value: number): boolean; "
      "first(): number; clear(maximumCapacity?: number): void; isEmpty(): boolean; "
      "notEmpty(): boolean; equals(other: unknown): boolean; hashCode(): number; "
      "iterator(): LongSetIterator; toString(): string; addAll(source: number[] | "
      "{ items: number[]; size: number }, offset?: number, count?: number): "
      "boolean; addAll(source: LongSet): boolean; addAll(...values: number[]): "
      "boolean; }\n"
      "export interface LongSetIterator { next(): number; remove(): void; reset(): "
      "void; hasNext: boolean; toArray(): LongArray; }\n"
      "export declare const LongSet: { new (): LongSet; new (capacity: number, "
      "loadFactor?: number): LongSet; new (source: LongSet): LongSet; with(source: "
      "number[]): LongSet; with(...items: number[]): LongSet };\n"
      "export declare const LongSetIterator: { new (set: LongSet): LongSetIterator "
      "};\n"
      "export interface LongQueue { size: number; addFirst(value: number): void; "
      "addLast(value: number): void; ensureCapacity(additional: number): void; "
      "removeFirst(): number; removeLast(): number; indexOf(value: number): number;"
      " removeValue(value: number): boolean; removeIndex(index: number): number; "
      "notEmpty(): boolean; isEmpty(): boolean; first(): number; last(): number; "
      "get(index: number): number; clear(): void; toString(separator?: string): "
      "string; hashCode(): number; equals(other: unknown): boolean; }\n"
      "export declare const LongQueue: { new (initialSize?: number): LongQueue };"
      "\n"
      "export interface Queue<T = unknown> { size: number; addFirst(value: T | "
      "null): void; addLast(value: T | null): void; ensureCapacity(additional: "
      "number): void; removeFirst(): T | null; removeLast(): T | null; "
      "indexOf(value: T | null, identity: boolean): number; removeValue(value: T | "
      "null, identity: boolean): boolean; removeIndex(index: number): T | null; "
      "notEmpty(): boolean; isEmpty(): boolean; first(): T | null; last(): T | "
      "null; get(index: number): T | null; clear(): void; iterator(): "
      "QueueIterator<T>; toString(separator?: string): string; hashCode(): number; "
      "equals(other: unknown): boolean; equalsIdentity(other: unknown): boolean; "
      "}\n"
      "export interface QueueIterator<T = unknown> { hasNext(): boolean; next(): T; "
      "remove(): void; reset(): void; iterator(): QueueIterator<T>; "
      "}\n"
      "export interface QueueIterable<T = unknown> { iterator(): QueueIterator<T>; "
      "}\n"
      "export declare const Queue: { new <T>(initialSize?: number, type?: "
      "ArrayType<T>): Queue<T> };\n"
      "export declare const QueueIterator: { new <T>(queue: Queue<T>, "
      "allowRemove?: boolean): QueueIterator<T> };\n"
      "export declare const QueueIterable: { new <T>(queue: Queue<T>, "
      "allowRemove?: boolean): QueueIterable<T> };\n"
      "export interface Bits { get(index: number): boolean; getAndClear(index: "
      "number): boolean; getAndSet(index: number): boolean; set(index: number): "
      "void; flip(index: number): void; clear(index?: number): void; numBits(): "
      "number; length(): number; notEmpty(): boolean; isEmpty(): boolean; "
      "nextSetBit(from: number): number; nextClearBit(from: number): number; "
      "and(other: Bits | null): void; andNot(other: Bits | null): void; or(other: "
      "Bits | null): void; xor(other: Bits | null): void; intersects(other: Bits | "
      "null): boolean; containsAll(other: Bits | null): boolean; hashCode(): "
      "number; equals(other: unknown): boolean; }\n"
      "export declare const Bits: { new (source?: number | Bits | null): Bits };"
      "\n"
      "export interface MapEntry<K = unknown, V = unknown> { key: K; value: V; "
      "toString(): string; }\n"
      "export interface MapEntries<K = unknown, V = unknown> { next(): MapEntry<K, "
      "V>; hasNext(): boolean; iterator(): MapEntries<K, V>; remove(): void; "
      "reset(): void; }\n"
      "export interface MapValues<T = unknown> { next(): T; hasNext(): boolean; "
      "iterator(): MapValues<T>; remove(): void; reset(): void; toArray(): "
      "GdxArray<T>; toArray(target: GdxArray<T>): GdxArray<T>; }\n"
      "export interface PrimitiveMapValues<T = number> { next(): T; hasNext(): "
      "boolean; iterator(): PrimitiveMapValues<T>; remove(): void; reset(): void; "
      "toArray(): { items: T[]; size: number; sort(): void; get(index: number): T "
      "}; toArray(target: { add(value: T): void }): unknown; }\n"
      "export interface ObjectMap<K = unknown, V = unknown> { size: number; "
      "ensureCapacity(additional: number): void; shrink(maximumCapacity: number): "
      "void; toString(separator?: string): string; put(key: K, value: V | null): V "
      "| null; putMissing(key: K, value: V | null): V | null; get(key: K, "
      "defaultValue?: V | null): V | null; remove(key: K): V | null; "
      "containsValue(value: V | null, identity: boolean): boolean; "
      "equalsIdentity(other: unknown): boolean; putAll(other: ObjectMap<K, V>): "
      "void; containsKey(key: K): boolean; findKey(value: V | null, identity: "
      "boolean): K | null; isEmpty(): boolean; notEmpty(): boolean; "
      "clear(maximumCapacity?: number): void; equals(other: unknown): boolean; "
      "hashCode(): number; entries(): MapEntries<K, V>; iterator(): MapEntries<K, "
      "V>; keys(): MapValues<K>; values(): MapValues<V>; }\n"
      "export interface ObjectMapConstructor { readonly Entries: { new <K, V>(map: "
      "ObjectMap<K, V>): MapEntries<K, V> }; readonly Keys: { new <K, V>(map: "
      "ObjectMap<K, V>): MapValues<K> }; readonly Values: { new <K, V>(map: "
      "ObjectMap<K, V>): MapValues<V> }; readonly Entry: { new <K, V>(): MapEntry<K | "
      "null, V | null> }; new <K, V>(capacity: number, "
      "loadFactor?: number): ObjectMap<K, V>; new <K, V>(): ObjectMap<K, V>; new "
      "<K, V>(source: ObjectMap<K, V>): ObjectMap<K, V>; }\n"
      "export interface ObjectIntMap<K = unknown> { size: number; "
      "ensureCapacity(additional: number): void; shrink(maximumCapacity: number): "
      "void; toString(separator?: string): string; put(key: K, value: number): "
      "void; put(key: K, value: number, defaultValue: number): number; "
      "putMissing(key: K, value: number): void; putMissing(key: K, value: number, "
      "defaultValue: number): number; get(key: K, defaultValue: number): number; "
      "getAndIncrement(key: K, defaultValue: number, increment: number): number; "
      "remove(key: K, defaultValue: number): number; containsValue(value: number, "
      "epsilon?: number): boolean; putAll(other: ObjectIntMap<K>): void; "
      "containsKey(key: K): boolean; findKey(value: number, epsilon?: number): K | "
      "null; isEmpty(): boolean; notEmpty(): boolean; clear(maximumCapacity?: "
      "number): void; equals(other: unknown): boolean; hashCode(): number; "
      "entries(): MapEntries<K, number>; iterator(): MapEntries<K, number>; "
      "keys(): MapValues<K>; values(): PrimitiveMapValues<number>; }\n"
      "export interface ObjectIntMapConstructor { readonly Entries: { new <K>(map: "
      "ObjectIntMap<K>): MapEntries<K, number> }; readonly Keys: { new <K>(map: "
      "ObjectIntMap<K>): MapValues<K> }; readonly Values: { new <K>(map: "
      "ObjectIntMap<K>): PrimitiveMapValues<number> }; readonly Entry: { new <K>(): "
      "MapEntry<K | null, number> }; new <K>(capacity: number, "
      "loadFactor?: number): ObjectIntMap<K>; new <K>(): ObjectIntMap<K>; new "
      "<K>(source: ObjectIntMap<K>): ObjectIntMap<K>; }\n"
      "export interface ObjectLongMap<K = unknown> { size: number; "
      "ensureCapacity(additional: number): void; shrink(maximumCapacity: number): "
      "void; toString(separator?: string): string; put(key: K, value: number): "
      "void; put(key: K, value: number, defaultValue: number): number; "
      "putMissing(key: K, value: number): void; putMissing(key: K, value: number, "
      "defaultValue: number): number; get(key: K, defaultValue: number): number; "
      "getAndIncrement(key: K, defaultValue: number, increment: number): number; "
      "remove(key: K, defaultValue: number): number; containsValue(value: number): "
      "boolean; putAll(other: ObjectLongMap<K>): void; containsKey(key: K): "
      "boolean; findKey(value: number): K | null; isEmpty(): boolean; notEmpty(): "
      "boolean; clear(maximumCapacity?: number): void; equals(other: unknown): "
      "boolean; hashCode(): number; entries(): MapEntries<K, number>; iterator(): "
      "MapEntries<K, number>; keys(): MapValues<K>; values(): "
      "PrimitiveMapValues<number>; }\n"
      "export interface ObjectLongMapConstructor { readonly Entries: { new <K>(map: "
      "ObjectLongMap<K>): MapEntries<K, number> }; readonly Keys: { new <K>(map: "
      "ObjectLongMap<K>): MapValues<K> }; readonly Values: { new <K>(map: "
      "ObjectLongMap<K>): PrimitiveMapValues<number> }; readonly Entry: { new <K>(): "
      "MapEntry<K | null, number> }; new <K>(capacity: number, "
      "loadFactor?: number): ObjectLongMap<K>; new <K>(): ObjectLongMap<K>; new "
      "<K>(source: ObjectLongMap<K>): ObjectLongMap<K>; }\n"
      "export interface ObjectFloatMap<K = unknown> { size: number; "
      "ensureCapacity(additional: number): void; shrink(maximumCapacity: number): "
      "void; toString(separator?: string): string; put(key: K, value: number): "
      "void; put(key: K, value: number, defaultValue: number): number; "
      "putMissing(key: K, value: number): void; putMissing(key: K, value: number, "
      "defaultValue: number): number; get(key: K, defaultValue: number): number; "
      "getAndIncrement(key: K, defaultValue: number, increment: number): number; "
      "remove(key: K, defaultValue: number): number; containsValue(value: number, "
      "epsilon?: number): boolean; putAll(other: ObjectFloatMap<K>): void; "
      "containsKey(key: K): boolean; findKey(value: number, epsilon?: number): K | "
      "null; isEmpty(): boolean; notEmpty(): boolean; clear(maximumCapacity?: "
      "number): void; equals(other: unknown): boolean; hashCode(): number; "
      "entries(): MapEntries<K, number>; iterator(): MapEntries<K, number>; "
      "keys(): MapValues<K>; values(): PrimitiveMapValues<number>; }\n"
      "export interface ObjectFloatMapConstructor { readonly Entries: { new <K>(map: "
      "ObjectFloatMap<K>): MapEntries<K, number> }; readonly Keys: { new <K>(map: "
      "ObjectFloatMap<K>): MapValues<K> }; readonly Values: { new <K>(map: "
      "ObjectFloatMap<K>): PrimitiveMapValues<number> }; readonly Entry: { new <K>(): "
      "MapEntry<K | null, number> }; new <K>(capacity: number, "
      "loadFactor?: number): ObjectFloatMap<K>; new <K>(): ObjectFloatMap<K>; new "
      "<K>(source: ObjectFloatMap<K>): ObjectFloatMap<K>; }\n"
      "export interface IntMap<V = unknown> { size: number; "
      "ensureCapacity(additional: number): void; shrink(maximumCapacity: number): "
      "void; toString(): string; put(key: number, value: V | null): V | null; "
      "putMissing(key: number, value: V | null): V | null; get(key: number, "
      "defaultValue?: V | null): V | null; remove(key: number): V | null; "
      "containsValue(value: V | null, identity: boolean): boolean; "
      "equalsIdentity(other: unknown): boolean; putAll(other: IntMap<V>): void; "
      "containsKey(key: number): boolean; findKey(value: V | null, identity: "
      "boolean, notFound: number): number; isEmpty(): boolean; notEmpty(): boolean;"
      " clear(maximumCapacity?: number): void; equals(other: unknown): boolean; "
      "hashCode(): number; entries(): MapEntries<number, V>; iterator(): "
      "MapEntries<number, V>; keys(): PrimitiveMapKeys; values(): MapValues<V>; "
      "}\n"
      "export interface IntMapConstructor { readonly Entries: { new <V>(map: "
      "IntMap<V>): MapEntries<number, V> }; readonly Keys: { new <V>(map: IntMap<V>): "
      "PrimitiveMapValues<number> }; readonly Values: { new <V>(map: IntMap<V>): "
      "MapValues<V> }; readonly Entry: { new <V>(): MapEntry<number, V | null> }; new "
      "<V>(capacity: number, loadFactor?: "
      "number): IntMap<V>; new <V>(): IntMap<V>; new <V>(source: IntMap<V>): "
      "IntMap<V>; }\n"
      "export interface LongMap<V = unknown> { size: number; "
      "ensureCapacity(additional: number): void; shrink(maximumCapacity: number): "
      "void; toString(): string; put(key: number, value: V | null): V | null; "
      "putMissing(key: number, value: V | null): V | null; get(key: number, "
      "defaultValue?: V | null): V | null; remove(key: number): V | null; "
      "containsValue(value: V | null, identity: boolean): boolean; "
      "equalsIdentity(other: unknown): boolean; putAll(other: LongMap<V>): void; "
      "containsKey(key: number): boolean; findKey(value: V | null, identity: "
      "boolean, notFound: number): number; isEmpty(): boolean; notEmpty(): boolean;"
      " clear(maximumCapacity?: number): void; equals(other: unknown): boolean; "
      "hashCode(): number; entries(): MapEntries<number, V | null>; iterator(): "
      "MapEntries<number, V | null>; keys(): PrimitiveMapKeys; values(): "
      "MapValues<V | null>; }\n"
      "export interface LongMapConstructor { readonly Entries: { new <V>(map: "
      "LongMap<V>): MapEntries<number, V> }; readonly Keys: { new <V>(map: "
      "LongMap<V>): PrimitiveMapValues<number> }; readonly Values: { new <V>(map: "
      "LongMap<V>): MapValues<V> }; readonly Entry: { new <V>(): MapEntry<number, V | "
      "null> }; new <V>(capacity: number, "
      "loadFactor?: number): LongMap<V>; new <V>(): LongMap<V>; new <V>(source: "
      "LongMap<V>): LongMap<V>; }\n"
      "export interface IntIntMap { size: number; ensureCapacity(additional: "
      "number): void; shrink(maximumCapacity: number): void; toString(): string; "
      "put(key: number, value: number): void; put(key: number, value: number, "
      "defaultValue: number): number; putMissing(key: number, value: number): void;"
      " putMissing(key: number, value: number, defaultValue: number): number; "
      "get(key: number, defaultValue: number): number; getAndIncrement(key: "
      "number, defaultValue: number, increment: number): number; remove(key: "
      "number, defaultValue: number): number; containsValue(value: number, "
      "epsilon?: number): boolean; putAll(other: IntIntMap): void; "
      "containsKey(key: number): boolean; findKey(value: number, notFound: "
      "number): number; findKey(value: number, epsilon: number, notFound: number): "
      "number; isEmpty(): boolean; notEmpty(): boolean; clear(maximumCapacity?: "
      "number): void; equals(other: unknown): boolean; hashCode(): number; "
      "entries(): MapEntries<number, number>; iterator(): MapEntries<number, "
      "number>; keys(): PrimitiveMapKeys; values(): PrimitiveMapValues<number>; "
      "}\n"
      "export interface IntIntMapConstructor { readonly Entries: { new (map: "
      "IntIntMap): MapEntries<number, number> }; readonly Keys: { new (map: "
      "IntIntMap): PrimitiveMapValues<number> }; readonly Values: { new (map: "
      "IntIntMap): PrimitiveMapValues<number> }; readonly Entry: { new (): "
      "MapEntry<number, number> }; new (capacity: number, loadFactor?: "
      "number): IntIntMap; new (): IntIntMap; new (source: IntIntMap): IntIntMap; "
      "}\n"
      "export interface IntFloatMap { size: number; ensureCapacity(additional: "
      "number): void; shrink(maximumCapacity: number): void; toString(): string; "
      "put(key: number, value: number): void; put(key: number, value: number, "
      "defaultValue: number): number; putMissing(key: number, value: number): void;"
      " putMissing(key: number, value: number, defaultValue: number): number; "
      "get(key: number, defaultValue: number): number; getAndIncrement(key: "
      "number, defaultValue: number, increment: number): number; remove(key: "
      "number, defaultValue: number): number; containsValue(value: number, "
      "epsilon?: number): boolean; putAll(other: IntFloatMap): void; "
      "containsKey(key: number): boolean; findKey(value: number, notFound: "
      "number): number; findKey(value: number, epsilon: number, notFound: number): "
      "number; isEmpty(): boolean; notEmpty(): boolean; clear(maximumCapacity?: "
      "number): void; equals(other: unknown): boolean; hashCode(): number; "
      "entries(): MapEntries<number, number>; iterator(): MapEntries<number, "
      "number>; keys(): PrimitiveMapKeys; values(): PrimitiveMapValues<number>; "
      "}\n"
      "export interface IntFloatMapConstructor { readonly Entries: { new (map: "
      "IntFloatMap): MapEntries<number, number> }; readonly Keys: { new (map: "
      "IntFloatMap): PrimitiveMapValues<number> }; readonly Values: { new (map: "
      "IntFloatMap): PrimitiveMapValues<number> }; readonly Entry: { new (): "
      "MapEntry<number, number> }; new (capacity: number, "
      "loadFactor?: number): IntFloatMap; new (): IntFloatMap; new (source: "
      "IntFloatMap): IntFloatMap; }\n"
      "export interface Node<T = unknown> { index: number; value: T | null; "
      "}\n"
      "export interface SortedIntListIterator<T> { hasNext(): boolean; next(): "
      "Node<T>; remove(): void; reset(): SortedIntListIterator<T>; }\n"
      "export interface SortedIntList<T = unknown> { insert(index: number, value: "
      "T | null): T | null; get(index: number): T | null; clear(): void; size(): "
      "number; isEmpty(): boolean; notEmpty(): boolean; iterator(): "
      "SortedIntListIterator<T>; }\n"
      "export declare const Node: { new <T>(): Node<T> };\n"
      "export declare const SortedIntList: { new <T>(): SortedIntList<T>; Iterator: { "
      "new <T>(list: SortedIntList<T>): SortedIntListIterator<T> } };"
      "\n"
      "export type GdxComparator<T> = ((left: T, right: T) => number) | { "
      "compare(left: T, right: T): number };\n"
      "export interface Sort { sort<T>(items: GdxArray<T> | T[], comparator?: "
      "GdxComparator<T>): void; sort<T>(items: T[], start: number, end: number): "
      "void; sort<T>(items: T[], comparator: GdxComparator<T>, start: number, end: "
      "number): void; }\n"
      "export interface Select { select<T>(items: T[], comparator: "
      "GdxComparator<T>, rank: number, size: number): T; selectIndex<T>(items: "
      "T[], comparator: GdxComparator<T>, rank: number, size: number): number; "
      "}\n"
      "export interface QuickSelect<T = unknown> { select(items: T[], comparator: "
      "GdxComparator<T>, rank: number, size: number): number; }\n"
      "export declare const Sort: { new (): Sort; instance(): Sort };\n"
      "export declare const Select: { new (): Select; instance(): Select };"
      "\n"
      "export declare const QuickSelect: { new <T>(): QuickSelect<T> };\n"
      "export declare const Collections: { new (): object; allocateIterators: "
      "boolean };\n"
      "export interface ArrayIterator<T = unknown> { hasNext(): boolean; next(): T; "
      "remove(): void; reset(): void; iterator(): ArrayIterator<T>; "
      "}\n"
      "export interface ArrayIterable<T = unknown> { iterator(): ArrayIterator<T>; "
      "}\n"
      "export declare const ArrayIterator: { new <T>(array: GdxArray<T>, "
      "allowRemove?: boolean): ArrayIterator<T> };\n"
      "export declare const ArrayIterable: { new <T>(array: GdxArray<T>, "
      "allowRemove?: boolean): ArrayIterable<T> };\n"
      "export interface GdxArray<T = unknown> { iterator(): ArrayIterator<T>; "
      "toString(separator?: string | null): string; shuffle(): void; random(): T | "
      "null; items: T[]; size: number; ordered: boolean; add(a: T | null, b?: T | "
      "null, c?: T | null, d?: T | null): void; addAll(source: GdxArray<T> | T[], "
      "offset?: number, length?: number): void; addAll(...values: (T | null)[]): void; "
      "get(index: number): T; set(index: "
      "number, value: T): void; insert(index: number, value: T): void; "
      "insertRange(index: number, count: number): void; swap(first: number, "
      "second: number): void; contains(value: T | null, identity: boolean): "
      "boolean; indexOf(value: T | null, identity: boolean): number; "
      "lastIndexOf(value: T | null, identity: boolean): number; removeValue(value: "
      "T | null, identity: boolean): boolean; removeIndex(index: number): T; "
      "removeRange(start: number, end: number): void; removeAll(source: "
      "GdxArray<T>, identity: boolean): boolean; pop(): T; peek(): T; first(): T; "
      "isEmpty(): boolean; notEmpty(): boolean; clear(): void; shrink(): T[]; "
      "ensureCapacity(additional: number): T[]; setSize(size: number): T[]; "
      "reverse(): void; truncate(size: number): void; toArray(type?: "
      "ArrayType<any>): T[]; select(predicate: Accepts<any>): PredicateIterable<T>;"
      " equals(other: unknown): boolean; equalsIdentity(other: unknown): boolean; "
      "hashCode(): number; sort(comparator?: GdxComparator<T>): void; "
      "selectRanked(comparator: GdxComparator<T>, rank: number): T; "
      "selectRankedIndex(comparator: GdxComparator<T>, rank: number): number; "
      "containsAll(source: GdxArray<T>, identity: boolean): boolean; "
      "containsAny(source: GdxArray<T>, identity: boolean): boolean; "
      "replaceFirst(value: T | null, identity: boolean, replacement: T): boolean; "
      "replaceAll(value: T | null, identity: boolean, replacement: T): number; "
      "}\n"
      "export interface GdxArrayConstructor { new <T>(): GdxArray<T>; new "
      "<T>(capacity: number): GdxArray<T>; new <T>(ordered: boolean, capacity: "
      "number): GdxArray<T>; new <T>(source: GdxArray<T> | T[]): GdxArray<T>; new "
      "<T>(ordered: boolean, source: T[], offset: number, count: number): "
      "GdxArray<T>; new <T>(type: ArrayType<T>): GdxArray<T>; new <T>(ordered: "
      "boolean, capacity: number, type: ArrayType<T>): GdxArray<T>; "
      "with<T>(source: T[]): GdxArray<T>; with<T>(...items: T[]): GdxArray<T>; "
      "of<T>(type: ArrayType<T>): GdxArray<T>; "
      "of<T>(ordered: boolean, capacity: number, type: ArrayType<T>): GdxArray<T>; "
      "}\n"
      "export interface SnapshotArray<T = unknown> extends GdxArray<T> { begin(): "
      "(T | null)[]; end(): void; }\n"
      "export interface SnapshotArrayConstructor { new <T>(): SnapshotArray<T>; "
      "new <T>(capacity: number): SnapshotArray<T>; new <T>(ordered: boolean, "
      "capacity: number): SnapshotArray<T>; new <T>(source: GdxArray<T> | T[]): "
      "SnapshotArray<T>; new <T>(ordered: boolean, source: T[], offset: number, "
      "count: number): SnapshotArray<T>; new <T>(type: ArrayType<T>): "
      "SnapshotArray<T>; new <T>(ordered: boolean, capacity: number, type: "
      "ArrayType<T>): SnapshotArray<T>; with<T>(source: T[]): SnapshotArray<T>; "
      "with<T>(...items: T[]): SnapshotArray<T>; "
      "}\n"
      "export declare const SnapshotArray: SnapshotArrayConstructor;\n"
      "export interface DelayedRemovalArray<T = unknown> extends GdxArray<T> { "
      "begin(): void; end(): void; }\n"
      "export interface DelayedRemovalArrayConstructor { new <T>(): "
      "DelayedRemovalArray<T>; new <T>(capacity: number): DelayedRemovalArray<T>; "
      "new <T>(ordered: boolean, capacity: number): DelayedRemovalArray<T>; new "
      "<T>(source: GdxArray<T> | T[]): DelayedRemovalArray<T>; new <T>(ordered: "
      "boolean, source: T[], offset: number, count: number): "
      "DelayedRemovalArray<T>; new <T>(type: ArrayType<T>): DelayedRemovalArray<T>;"
      " new <T>(ordered: boolean, capacity: number, type: ArrayType<T>): "
      "DelayedRemovalArray<T>; with<T>(source: T[]): DelayedRemovalArray<T>; "
      "with<T>(...items: T[]): DelayedRemovalArray<T>; "
      "}\n"
      "export declare const DelayedRemovalArray: DelayedRemovalArrayConstructor;"
      "\n"
      "export interface PrimitiveMapKeys { hasNext: boolean; next(): number; "
      "remove(): void; reset(): void; toArray(): { items: number[]; size: number; "
      "sort(): void; get(index: number): number }; toArray(target: { add(value: "
      "number): void }): unknown; }\n"
      "export type Array<T = unknown> = GdxArray<T>;\n"
      "export declare const Array: GdxArrayConstructor;\n"
      "export declare const LongMap: LongMapConstructor;\n"
      "export declare const ObjectLongMap: ObjectLongMapConstructor;\n"
      "export declare const ObjectMap: ObjectMapConstructor;\n"
      "export declare const ObjectIntMap: ObjectIntMapConstructor;\n"
      "export declare const ObjectFloatMap: ObjectFloatMapConstructor;\n"
      "export declare const IntMap: IntMapConstructor;\n"
      "export declare const IntIntMap: IntIntMapConstructor;\n"
      "export declare const IntFloatMap: IntFloatMapConstructor;\n");

  zx_value array = zxv_bind(object_array_constructor, zxv_undefined());
  u_set(array, "with", zxv_bind(object_array_with, zxv_undefined()));
  u_set(array, "of", zxv_bind(object_array_constructor, zxv_undefined()));
  collections_settings = zxv_bind(collections_new, zxv_undefined());
  u_set(collections_settings, "allocateIterators", zxv_boolean(0));
  zx_value services = zxv_import("./services.c", "services");
  u_set(services, "tableRows", zxv_bind(table_rows, zxv_null()));
  u_set(services, "tableRead", zxv_bind(table_read, zxv_null()));
  zxv_export("SnapshotArray",
             gdx_register(iteration_array_constructor(0), GDX_UTIL "SnapshotArray",
                          GDX_DEFAULT_CTOR, GDX_UTIL "Array"));
  zxv_export("DelayedRemovalArray", gdx_register(iteration_array_constructor(1),
                                                 GDX_UTIL "DelayedRemovalArray",
                                                 GDX_DEFAULT_CTOR, GDX_UTIL "Array"));
  zx_value ordered_set = zxv_bind(ordered_new, zxv_boolean(1));
  u_set(ordered_set, "with", zxv_bind(ordered_with, zxv_undefined()));
  zxv_export("ArrayMap", gdx_register(zxv_bind(array_map_new, zxv_undefined()),
                                      GDX_UTIL "ArrayMap", GDX_DEFAULT_CTOR, NULL));
  zxv_export("Keys",
             gdx_register(zxv_bind(array_map_cursor_new, zxv_number(1)),
                          GDX_UTIL "ArrayMap.Keys", GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("Values",
             gdx_register(zxv_bind(array_map_cursor_new, zxv_number(2)),
                          GDX_UTIL "ArrayMap.Values", GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("Entries",
             gdx_register(zxv_bind(array_map_cursor_new, zxv_number(0)),
                          GDX_UTIL "ArrayMap.Entries", GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("PooledLinkedList",
             gdx_register(zxv_bind(pooled_list_new, zxv_undefined()),
                          GDX_UTIL "PooledLinkedList", 0, NULL));
  zxv_export("OrderedSet", gdx_register(ordered_set, GDX_UTIL "OrderedSet",
                                        GDX_DEFAULT_CTOR, GDX_UTIL "ObjectSet"));
  zxv_export("OrderedMap",
             gdx_register(zxv_bind(ordered_new, zxv_boolean(0)), GDX_UTIL "OrderedMap",
                          GDX_DEFAULT_CTOR, GDX_UTIL "ObjectMap"));
  zxv_export("OrderedSetIterator",
             gdx_register(zxv_bind(ordered_cursor_new, zxv_number(1)),
                          GDX_UTIL "OrderedSet.OrderedSetIterator",
                          GDX_STATIC | GDX_MEMBER,
                          GDX_UTIL "ObjectSet.ObjectSetIterator"));
  zxv_export("OrderedMapEntries",
             gdx_register(zxv_bind(ordered_cursor_new, zxv_number(0)),
                          GDX_UTIL "OrderedMap.OrderedMapEntries",
                          GDX_STATIC | GDX_MEMBER, GDX_UTIL "ObjectMap.Entries"));
  zxv_export("OrderedMapKeys",
             gdx_register(zxv_bind(ordered_cursor_new, zxv_number(1)),
                          GDX_UTIL "OrderedMap.OrderedMapKeys", GDX_STATIC | GDX_MEMBER,
                          GDX_UTIL "ObjectMap.Keys"));
  zxv_export("OrderedMapValues",
             gdx_register(zxv_bind(ordered_cursor_new, zxv_number(2)),
                          GDX_UTIL "OrderedMap.OrderedMapValues",
                          GDX_STATIC | GDX_MEMBER, GDX_UTIL "ObjectMap.Values"));
  zxv_export("ObjectSet", set_constructor(M_OBJECT));
  zxv_export("ObjectSetIterator",
             gdx_register(zxv_bind(set_cursor_new, zxv_undefined()),
                          GDX_UTIL "ObjectSet.ObjectSetIterator",
                          GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("IntSet", set_constructor(M_INT_OBJECT));
  zxv_export("IntSetIterator", gdx_register(zxv_bind(set_cursor_new, zxv_undefined()),
                                            GDX_UTIL "IntSet.IntSetIterator",
                                            GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("LongSet", set_constructor(M_LONG_OBJECT));
  zxv_export("LongSetIterator", gdx_register(zxv_bind(set_cursor_new, zxv_undefined()),
                                             GDX_UTIL "LongSet.LongSetIterator",
                                             GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("SortedIntList", sorted_list_type());
  zxv_export("Node", gdx_register(zxv_bind(sorted_node_new, zxv_undefined()),
                                  GDX_UTIL "SortedIntList.Node",
                                  GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, NULL));
  zxv_export("Sort", ranking_constructor(RANK_SORT));
  zxv_export("QuickSelect", ranking_constructor(RANK_QUICK));
  zxv_export("Select", ranking_constructor(RANK_SELECT));
  zxv_export("Collections", gdx_register(collections_settings, GDX_UTIL "Collections",
                                         GDX_DEFAULT_CTOR, NULL));
  zxv_export("ArrayIterator",
             gdx_register(zxv_bind(indexed_iterator_new, zxv_undefined()),
                          GDX_UTIL "Array.ArrayIterator", GDX_STATIC | GDX_MEMBER,
                          NULL));
  zxv_export("ArrayIterable",
             gdx_register(zxv_bind(indexed_iterable_new, zxv_undefined()),
                          GDX_UTIL "Array.ArrayIterable", GDX_STATIC | GDX_MEMBER,
                          NULL));
  zxv_export("LongQueue", gdx_register(zxv_bind(queue_new, zxv_boolean(1)),
                                       GDX_UTIL "LongQueue", GDX_DEFAULT_CTOR, NULL));
  zxv_export("Queue", gdx_register(zxv_bind(queue_new, zxv_boolean(0)),
                                   GDX_UTIL "Queue", GDX_DEFAULT_CTOR, NULL));
  zxv_export("QueueIterator",
             gdx_register(zxv_bind(indexed_iterator_new, zxv_undefined()),
                          GDX_UTIL "Queue.QueueIterator", GDX_STATIC | GDX_MEMBER,
                          NULL));
  zxv_export("QueueIterable",
             gdx_register(zxv_bind(indexed_iterable_new, zxv_undefined()),
                          GDX_UTIL "Queue.QueueIterable", GDX_STATIC | GDX_MEMBER,
                          NULL));
  zxv_export("Bits", gdx_register(zxv_bind(bits_new, zxv_undefined()), GDX_UTIL "Bits",
                                  GDX_DEFAULT_CTOR, NULL));
  zxv_export("Pool",
             gdx_register(zxv_bind(pool_base_new, zxv_null()), POOL_NAME, 0, NULL));
  zxv_export("PoolSupplier", gdx_register(zxv_object(), SUPPLIER_POOL ".PoolSupplier",
                                          GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("FlushablePool", gdx_register(zxv_bind(flushable_new, zxv_null()),
                                           FLUSHABLE_POOL, 0, POOL_NAME));
  zxv_export("Pools", pools_class());
  zxv_export("ArraySupplier", array_supplier_class());
  zxv_export("Predicate", gdx_register(zxv_object(), PREDICATE_NAME, 0, NULL));
  zxv_export("PredicateIterator",
             gdx_register(zxv_bind(predicate_iterator_new, zxv_null()),
                          PREDICATE_ITERATOR, GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("PredicateIterable",
             gdx_register(zxv_bind(predicate_iterable_new, zxv_null()),
                          PREDICATE_ITERABLE, GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("AtomicQueue", gdx_register(zxv_bind(atomic_queue_new, zxv_null()),
                                         GDX_UTIL "AtomicQueue", 0, NULL));
  zxv_export("IdentityMap", gdx_register(zxv_bind(identity_map_new, zxv_null()),
                                         GDX_UTIL "IdentityMap", GDX_DEFAULT_CTOR,
                                         GDX_UTIL "ObjectMap"));
  zx_value identities = zxv_bind(identity_set_new, zxv_null());
  u_set(identities, "with", zxv_bind(identity_set_with, zxv_null()));
  zxv_export("IdentitySet", gdx_register(identities, GDX_UTIL "IdentitySet",
                                         GDX_DEFAULT_CTOR, GDX_UTIL "ObjectSet"));
  zxv_export("Poolable",
             gdx_register(zxv_object(), GDX_POOLABLE, GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("DefaultPool", gdx_register(zxv_bind(pool_new, zxv_boolean(0)),
                                         SUPPLIER_POOL, 0, POOL_NAME));
  zxv_export("ReflectionPool", gdx_register(zxv_bind(pool_new, zxv_boolean(1)),
                                            REFLECT_POOL, 0, POOL_NAME));
  zxv_export("PoolManager", gdx_register(zxv_bind(pool_manager_new, zxv_null()),
                                         MANAGER_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("Array", gdx_register(array, GDX_UTIL "Array", GDX_DEFAULT_CTOR, NULL));
  zxv_export("LongMap", map_class(M_LONG_OBJECT));
  zxv_export("ObjectLongMap", map_class(M_OBJECT_LONG));
  zxv_export("ObjectMap", map_class(M_OBJECT));
  zxv_export("ObjectIntMap", map_class(M_OBJECT_INT));
  zxv_export("ObjectFloatMap", map_class(M_OBJECT_FLOAT));
  zxv_export("IntMap", map_class(M_INT_OBJECT));
  zxv_export("IntIntMap", map_class(M_INT_INT));
  zxv_export("IntFloatMap", map_class(M_INT_FLOAT));
}
