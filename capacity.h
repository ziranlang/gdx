#ifndef GDX_CAPACITY_H
#define GDX_CAPACITY_H

/* The checks follow ObjectSet.tableSize(). */
static int table_valid(int capacity, float load, const char *what) {
  if (capacity < 0) {
    gdx_raise("IllegalArgumentException", what, capacity, 0, 0);
  }
  /* Rounding above 2^30 up to a power of two overflows in Java. */
  return !(ceil((float)capacity / load) > 1073741824.0);
}

static const char table_negative[] = "capacity must be >= 0: #",
                  table_maximum[] = "maximumCapacity must be >= 0: #";

static void table_overflow(void) {
  gdx_raise("NegativeArraySizeException", "-2147483648", 0, 0, 0);
}

static float table_load(zx_value args) {
  int copy = u_is_object(u_at(args, 0)), given = !u_is_undefined(u_at(args, 1));
  float load = given ? (float)u_at_number(args, 1) : 0.8f;
  if (copy) {
    load = u_num(u_at(args, 0), "__load");
  } else if (load <= 0 || load >= 1) {
    zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                         zxv_concat(zxv_string("loadFactor must be > 0 and < 1: "),
                                    gdx_float_text(load))));
  }
  if (!copy && !table_valid(u_is_undefined(u_at(args, 0)) ? 51 : u_int(args, 0), load,
                            table_negative)) {
    table_overflow();
  }
  return load;
}

enum { CAPACITY_CLEAR, CAPACITY_ENSURE, CAPACITY_SHRINK };

static zx_value capacity_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), order = u_get(self, "__order"),
           amount = u_at(args, 0);
  int op = u_int(binding, 1), count = u_int(args, 0);
  float load = u_num(self, "__load");
  if (op == CAPACITY_CLEAR) {
    if (u_is_undefined(amount)) {
      return zxv_call0(u_at(binding, 2));
    }
    if (!u_is_undefined(order)) {
      zxv_method0(order, "clear");
    }
    int valid = table_valid(count, load, table_negative);
    zxv_call0(u_at(binding, 2));
    if (!valid) {
      table_overflow();
    }
    int size = table_size(count, load);
    if (size < u_num(self, "__capacity")) {
      table_change(self, size);
    }
  } else if (op == CAPACITY_ENSURE) {
    int wanted = gdx_i32(u_num(self, "size") + (double)count);
    if (table_valid(wanted, load, table_negative)) {
      table_ensure(self, count);
    }
    if (!u_is_undefined(u_get(self, "__gdxSetKind")) && !u_is_undefined(order)) {
      zxv_method1(order, "ensureCapacity", amount);
    }
  } else {
    if (!table_valid(count, load, table_maximum)) {
      table_overflow();
    }
    int held = u_num(self, "size"),
        size = table_size(count < held ? held : count, load);
    if (size < u_num(self, "__capacity")) {
      table_change(self, size);
    }
  }
  return zxv_undefined();
}

/* An IdentityMap or IdentitySet compares keys by reference. Portable strings
 * and numbers have no separate identity, so equal ones are the same key. */
static zx_value identity_mark(zx_value self, const char *name) {
  u_set(self, "__identity", zxv_boolean(1));
  return gdx_identify(self, name);
}

static void capacity_bind(zx_value self) {
  zx_value clear = zxv_list(self, zxv_number(CAPACITY_CLEAR), u_get(self, "clear"));
  u_set(self, "clear", zxv_bind(capacity_method, clear));
  u_set(self, "ensureCapacity", u_bind(capacity_method, self, CAPACITY_ENSURE, 0));
  u_set(self, "shrink", u_bind(capacity_method, self, CAPACITY_SHRINK, 0));
}
#endif
