#ifndef GDX_HASH_TABLE_H
#define GDX_HASH_TABLE_H
#include <stdlib.h>
#include <string.h>

/* The hash table of libGDX's maps and sets, which gives their order. A portable Map or
 * Set finds the values, so a table is only built when a program walks through the keys
 * or when keys compare with equals(). Until then the portable order is the order of
 * insertion, and inserting the keys again gives the same table: taking a key out of
 * such a table leaves what it would be without that key. Only a larger table takes its
 * keys in the order of the smaller one.
 *
 * __slots holds a key or null for each place. Before, it is undefined, or false when
 * the table has grown. It is null for keys without an order. An insertion below
 * __limit has nothing to do here. */
enum { TABLE_END = 1 << 30 };

/* These fields are always plain numbers. */
#define table_number(object, key) zxv_as_number(u_get((object), (key)))

static int table_size(int capacity, float load) {
  double needed = ceil((float)capacity / load);
  int size = 2;
  while (size < needed) {
    size <<= 1;
  }
  return size;
}

static int table_limit(zx_value self, int capacity) {
  return (int)((float)capacity * (float)table_number(self, "__load"));
}

/* An empty table with places for CAPACITY keys, a power of two. */
static void table_begin(zx_value self, int capacity) {
  u_number(self, "__capacity", capacity);
  u_number(self, "__start", capacity);
  u_number(self, "__limit", table_limit(self, capacity));
  u_set(self, "__slots", zxv_undefined());
}

static int table_zero(int kind, zx_value key) {
  return kind >= M_INT_OBJECT && zxv_is_number(key) && zxv_as_number(key) == 0;
}

static int64_t table_item(int kind, zx_value key) {
  if (kind == M_LONG_OBJECT) {
    uint64_t bits = gdx_long_bits(key);
    return (int64_t)(bits ^ bits >> 32);
  }
  return kind >= M_INT_OBJECT ? gdx_i32(zxv_as_number(key)) : (int32_t)map_hash(key);
}

static int table_home(int64_t item, int capacity) {
  uint64_t mixed = (uint64_t)item * UINT64_C(0x9E3779B97F4A7C15);
  return (int)((mixed >> 32) * (uint64_t)capacity >> 32);
}

static void *table_memory(size_t bytes) {
  void *memory = malloc(bytes);
  if (!memory) {
    map_error("OutOfMemoryError");
  }
  return memory;
}

/* The first free place for ITEM among CELLS, which hold a number of a key or -1. */
static int table_free(const int *cells, int capacity, int64_t item) {
  int slot = table_home(item, capacity);
  while (cells[slot] >= 0) {
    slot = (slot + 1) & (capacity - 1);
  }
  return slot;
}

static int *table_cells(int capacity) {
  int *cells = table_memory((size_t)capacity * sizeof *cells);
  memset(cells, -1, (size_t)capacity * sizeof *cells);
  return cells;
}

static int *table_larger(int *cells, int capacity, int wanted, const int64_t *items) {
  int *more = table_cells(wanted);
  for (int i = 0; i < capacity; i++) {
    if (cells[i] >= 0) {
      more[table_free(more, wanted, items[cells[i]])] = cells[i];
    }
  }
  free(cells);
  return more;
}

/* Puts COUNT keys with the hashes ITEMS into an empty table one after another. The
 * table grows from CAPACITY like that of libGDX if GROWS says so. */
static void table_fill(zx_value self, zx_value keys, const int64_t *items, int count,
                       int capacity, int grows) {
  int kind = collection_key_kind(self), limit = table_limit(self, capacity);
  int *cells = table_cells(capacity);
  for (int i = 0; i < count; i++) {
    if (table_zero(kind, u_at(keys, i))) {
      continue;
    }
    cells[table_free(cells, capacity, items[i])] = i;
    if (grows && i + 1 >= limit && capacity < TABLE_END) {
      cells = table_larger(cells, capacity, capacity * 2, items);
      capacity *= 2;
      limit = table_limit(self, capacity);
    }
  }
  zx_value slots = zxv_array();
  for (int i = 0; i < capacity; i++) {
    zxv_append(slots, cells[i] < 0 ? zxv_null() : u_at(keys, cells[i]));
  }
  free(cells);
  u_set(self, "__slots", slots);
  u_number(self, "__capacity", capacity);
  u_number(self, "__limit", 0);
}

/* Lays the keys of the built table into one with CAPACITY places. */
static void table_resize(zx_value self, int capacity) {
  int kind = collection_key_kind(self), old = table_number(self, "__capacity"),
      count = 0;
  zx_value slots = u_get(self, "__slots"), keys = zxv_array();
  int64_t *items = table_memory(((size_t)old + 1) * sizeof *items);
  for (int i = 0; i < old; i++) {
    zx_value key = u_at(slots, i);
    if (!u_is_null(key)) {
      items[count++] = table_item(kind, key);
      zxv_append(keys, key);
    }
  }
  table_fill(self, keys, items, count, capacity, 0);
  free(items);
}

/* KEY reaches the limit of the table, or goes into a built one. */
static void table_insert(zx_value self, zx_value key, int size) {
  int kind = collection_key_kind(self), capacity = table_number(self, "__capacity");
  if (table_zero(kind, key)) {
    return;
  }
  zx_value slots = u_get(self, "__slots");
  if (!zxv_is_array(slots)) {
    u_number(self, "__capacity", capacity * 2);
    u_number(self, "__limit", table_limit(self, capacity * 2));
    u_set(self, "__slots", zxv_boolean(0));
    return;
  }
  int slot = table_home(table_item(kind, key), capacity);
  while (!u_is_null(u_at(slots, slot))) {
    slot = (slot + 1) & (capacity - 1);
  }
  zxv_set(slots, zxv_number(slot), key);
  if (size >= table_limit(self, capacity) && capacity < TABLE_END) {
    table_resize(self, capacity * 2);
  }
}

/* Counts KEY, which the portable storage has now, and gives it its place. */
#define table_added(self, key)                                                         \
  do {                                                                                 \
    int size_ = (int)table_number(self, "size") + 1;                                   \
    u_number(self, "size", size_);                                                     \
    if (size_ >= table_number(self, "__limit")) {                                      \
      table_insert(self, key, size_);                                                  \
    }                                                                                  \
  } while (0)

/* The places of the table, or null if the keys have no order: Java gives keys without
 * a hash of their own any place. Those stay in the order of insertion here. */
static zx_value table_slots(zx_value self) {
  zx_value slots = u_get(self, "__slots");
  if (zxv_is_array(slots) || u_is_null(slots)) {
    return slots;
  }
  int kind = collection_key_kind(self), count = table_number(self, "size"), i = 0;
  zx_value keys = zxv_array(), iterator = zxv_method0(u_get(self, "__storage"), "keys");
  int64_t *items = table_memory(((size_t)count + 1) * sizeof *items);
  int ordered = kind >= M_INT_OBJECT || !zxv_truth(u_get(self, "__identity"));
  for (; ordered && i < count; i++) {
    zx_value key = u_get(zxv_method0(iterator, "next"), "value");
    ordered = kind >= M_INT_OBJECT || !u_is_object(key) ||
              u_is_function(u_get(key, "hashCode"));
    if (ordered) {
      items[i] = table_item(kind, key);
      zxv_append(keys, key);
    }
  }
  if (ordered) {
    table_fill(self, keys, items, count, table_number(self, "__start"), 1);
  } else {
    u_set(self, "__slots", zxv_null());
    u_number(self, "__limit", TABLE_END);
  }
  free(items);
  return u_get(self, "__slots");
}

/* The place of KEY in the built table SLOTS, or -1. */
static int table_find(zx_value self, zx_value slots, zx_value key) {
  int capacity = table_number(self, "__capacity"), kind = collection_key_kind(self);
  for (int slot = table_home(table_item(kind, key), capacity);;
       slot = (slot + 1) & (capacity - 1)) {
    zx_value other = u_at(slots, slot);
    if (u_is_null(other)) {
      return -1;
    }
    if (map_equal(key, other, 0)) {
      return slot;
    }
  }
}

/* Empties SLOT and moves keys back, as the lookup stops at an empty place. Says
 * whether another key stands in SLOT now. */
static int table_unlink(zx_value self, zx_value slots, int slot) {
  int mask = table_number(self, "__capacity") - 1, kind = collection_key_kind(self),
      empty = slot;
  for (int next = (slot + 1) & mask; !u_is_null(u_at(slots, next));
       next = (next + 1) & mask) {
    zx_value key = u_at(slots, next);
    int home = table_home(table_item(kind, key), mask + 1);
    if (((next - home) & mask) > ((empty - home) & mask)) {
      zxv_set(slots, zxv_number(empty), key);
      empty = next;
    }
  }
  zxv_set(slots, zxv_number(empty), zxv_null());
  return empty != slot;
}

/* Takes out KEY, which the portable storage has. */
static void table_remove(zx_value self, zx_value key) {
  zx_value slots = u_get(self, "__slots");
  if (zxv_equal(slots, zxv_boolean(0))) {
    slots = table_slots(self);
  }
  if (zxv_is_array(slots) && !table_zero(collection_key_kind(self), key)) {
    int slot = table_find(self, slots, key);
    for (int i = 0; slot < 0 && i < table_number(self, "__capacity"); i++) {
      /* The program has changed the key since it went in. */
      slot = zxv_same(u_at(slots, i), key) ? i : -1;
    }
    if (slot >= 0) {
      table_unlink(self, slots, slot);
    }
  }
  zxv_method1(u_get(self, "__storage"), "delete", key);
  u_number(self, "size", table_number(self, "size") - 1);
}

static void table_clear(zx_value self) {
  zxv_method0(u_get(self, "__storage"), "clear");
  u_number(self, "size", 0);
  table_begin(self, table_number(self, "__capacity"));
}

/* Gives the table CAPACITY places. */
static void table_change(zx_value self, int capacity) {
  if (!table_number(self, "size")) {
    table_begin(self, capacity);
  } else if (zxv_is_array(table_slots(self))) {
    table_resize(self, capacity);
  } else {
    u_number(self, "__capacity", capacity);
  }
}

static void table_ensure(zx_value self, int additional) {
  int size =
      table_size(table_number(self, "size") + additional, table_number(self, "__load"));
  if (size > table_number(self, "__capacity")) {
    table_change(self, size);
  }
}

/* The entries in the order of the table, backwards where libGDX walks so. Zero stands
 * outside the table and comes first. */
static zx_value table_pairs(zx_value self, int backwards) {
  zx_value slots = table_slots(self), storage = u_get(self, "__storage");
  if (u_is_null(slots)) {
    return map_pairs(storage);
  }
  zx_value pairs = zxv_array(), zero = zxv_number(0);
  int set = !u_is_undefined(u_get(self, "__gdxSetKind")),
      capacity = table_number(self, "__capacity");
  if (collection_key_kind(self) >= M_INT_OBJECT &&
      zxv_truth(zxv_method1(storage, "has", zero))) {
    u_push(pairs, zxv_list(zero, set ? zero : zxv_method1(storage, "get", zero)));
  }
  for (int i = 0; i < capacity; i++) {
    zx_value key = u_at(slots, backwards ? capacity - 1 - i : i);
    if (!u_is_null(key)) {
      u_push(pairs, zxv_list(key, set ? key : zxv_method1(storage, "get", key)));
    }
  }
  return pairs;
}

/* Starts SELF with the same table as SOURCE, which has the same kind of keys. */
static void table_copy(zx_value self, zx_value source) {
  zx_value slots = table_slots(source), storage = u_get(self, "__storage"),
           pairs = table_pairs(source, 0);
  int set = !u_is_undefined(u_get(self, "__gdxSetKind"));
  for (int i = 0; i < zxv_length(pairs); i++) {
    zx_value pair = u_at(pairs, i);
    if (set) {
      zxv_method1(storage, "add", u_at(pair, 0));
    } else {
      zxv_method2(storage, "set", u_at(pair, 0), u_at(pair, 1));
    }
  }
  table_begin(self, table_number(source, "__capacity"));
  u_number(self, "size", table_number(source, "size"));
  if (zxv_is_array(slots)) {
    u_set(self, "__slots", zxv_method0(slots, "slice"));
    u_number(self, "__limit", 0);
  }
}

/* ---- Walking through a table ---- */

/* The next place after SLOT that has a key. */
static int table_next(zx_value slots, int slot) {
  int capacity = zxv_length(slots);
  while (++slot < capacity) {
    if (!u_is_null(u_at(slots, slot))) {
      return slot;
    }
  }
  return TABLE_END;
}

static void table_rewind(zx_value cursor, zx_value map) {
  zx_value slots = table_slots(map);
  int zero = collection_key_kind(map) >= M_INT_OBJECT &&
             zxv_truth(zxv_method1(u_get(map, "__storage"), "has", zxv_number(0)));
  u_number(cursor, "__index", zero ? -1 : table_next(slots, -1));
}

/* The key at the place SLOT of CURSOR, which goes to the next one. */
static zx_value table_step(zx_value cursor, zx_value map, int slot) {
  zx_value slots = table_slots(map);
  u_number(cursor, "__last", slot);
  u_number(cursor, "__index", table_next(slots, slot));
  return slot < 0 ? zxv_number(0) : u_at(slots, slot);
}

/* Takes out the key that CURSOR gave last. Another one can move to its place. */
static void table_drop(zx_value cursor, zx_value map) {
  int slot = table_number(cursor, "__last");
  zx_value slots = table_slots(map), key = slot < 0 ? zxv_number(0) : u_at(slots, slot);
  if (!u_is_null(key) &&
      zxv_truth(zxv_method1(u_get(map, "__storage"), "delete", key))) {
    u_number(map, "size", table_number(map, "size") - 1);
    if (slot >= 0 && table_unlink(map, slots, slot)) {
      u_number(cursor, "__index", table_number(cursor, "__index") - 1);
    }
  }
}

/* ---- The fields of a table ---- */

static void table_field(zx_value rows, const char *name, const char *type,
                        zx_value value) {
  u_push(rows, zxv_list(zxv_string(name), zxv_string(type), value));
}

/* Json writes some collections field by field, as a list of name, type and value. */
static zx_value table_rows(zx_value binding, zx_value args) {
  zx_value map = u_at(args, 0), set = u_get(map, "__gdxSetKind"), rows = zxv_array();
  int kind = collection_key_kind(map), ints = kind == M_INT_INT || kind == M_INT_FLOAT;
  if (u_is_undefined(set) ? !ints && kind != M_OBJECT_LONG : kind != M_LONG_OBJECT) {
    return zxv_undefined();
  }
  zx_value slots = table_slots(map), storage = u_get(map, "__storage"),
           zero = zxv_number(0), keys = zxv_array(), values = zxv_array(),
           pairs = u_is_null(slots) ? map_pairs(storage) : zxv_undefined();
  int capacity = table_number(map, "__capacity"), shift = 64;
  for (int i = 0; i < capacity; i++) {
    /* Without an order the keys stand one after another. */
    zx_value key = !u_is_null(slots)       ? u_at(slots, i)
                   : i < zxv_length(pairs) ? u_at(u_at(pairs, i), 0)
                                           : zxv_null();
    int none = u_is_null(key) || u_is_undefined(key);
    u_push(keys, !none ? key : kind == M_OBJECT_LONG ? zxv_null() : zero);
    u_push(values,
           none || !u_is_undefined(set) ? zero : zxv_method1(storage, "get", key));
  }
  while (capacity >> (64 - shift) > 1) {
    shift--;
  }
  table_field(rows, "size", "int", u_get(map, "size"));
  table_field(rows, "keyTable",
              kind == M_OBJECT_LONG ? "java.lang.Object[]"
              : u_is_undefined(set) ? "int[]"
                                    : "long[]",
              keys);
  if (u_is_undefined(set)) {
    table_field(rows, "valueTable",
                kind == M_INT_INT     ? "int[]"
                : kind == M_INT_FLOAT ? "float[]"
                                      : "long[]",
                values);
  }
  if (kind != M_OBJECT_LONG) {
    zx_value held = zxv_method1(storage, "has", zero);
    if (ints) {
      table_field(rows, "zeroValue", kind == M_INT_INT ? "int" : "float",
                  zxv_truth(held) ? zxv_method1(storage, "get", zero) : zero);
    }
    table_field(rows, "hasZeroValue", "boolean", held);
  }
  table_field(rows, "loadFactor", "float", u_get(map, "__load"));
  table_field(rows, "threshold", "int", zxv_number(table_limit(map, capacity)));
  table_field(rows, "shift", "int", zxv_number(shift));
  table_field(rows, "mask", "int", zxv_number(capacity - 1));
  return rows;
}

static zx_value table_row(zx_value rows, const char *name) {
  for (int i = 0; i < zxv_length(rows); i++) {
    if (u_is(u_at(u_at(rows, i), 0), name)) {
      return u_at(u_at(rows, i), 2);
    }
  }
  return zxv_undefined();
}

/* Gives MAP the table that ROWS describe. */
static zx_value table_read(zx_value binding, zx_value args) {
  zx_value map = u_at(args, 0), rows = u_at(args, 1),
           keys = table_row(rows, "keyTable"), values = table_row(rows, "valueTable"),
           storage = u_get(map, "__storage"), slots = zxv_array(), zero = zxv_number(0);
  int kind = collection_key_kind(map), capacity = zxv_length(keys),
      set = u_is_undefined(values), size = 0;
  table_clear(map);
  u_set(map, "__load", table_row(rows, "loadFactor"));
  table_begin(map, capacity);
  for (int i = 0; i < capacity; i++) {
    zx_value key = u_at(keys, i);
    int none = u_is_null(key) || u_is_undefined(key) || table_zero(kind, key);
    u_push(slots, none ? zxv_null() : key);
    if (!none) {
      size++;
      if (set) {
        zxv_method1(storage, "add", key);
      } else {
        zxv_method2(storage, "set", key, map_value(kind, u_at(values, i)));
      }
    }
  }
  if (zxv_truth(table_row(rows, "hasZeroValue"))) {
    size++;
    if (set) {
      zxv_method1(storage, "add", zero);
    } else {
      zxv_method2(storage, "set", zero, map_value(kind, table_row(rows, "zeroValue")));
    }
  }
  u_number(map, "size", size);
  if (!u_is_null(table_slots(map))) {
    u_set(map, "__slots", slots);
    u_number(map, "__capacity", capacity);
  }
  return zxv_undefined();
}
#endif
