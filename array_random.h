#ifndef GDX_ARRAY_RANDOM_H
#define GDX_ARRAY_RANDOM_H
#include "random_next.h"
#include "value.h"

static int gdx_random_index(zx_value stream, int count) {
  return (int)u_value_number(gdx_next_int(stream, zxv_number(count)));
}

static zx_value gdx_array_random(zx_value binding, zx_value args) {
  (void)args;
  zx_value self = u_at(binding, 0), items = u_get(self, "items");
  int size = (int)u_num(self, "size"), shuffle = u_int(binding, 1);
  if (!size) {
    return shuffle ? zxv_undefined() : u_at(binding, 2);
  }
  zx_value stream = u_get(zxv_import("./math.c", "MathUtils"), "random");
  if (!shuffle) {
    return u_at(items, gdx_random_index(stream, size));
  }
  /* libGDX draws even for the final singleton, which affects the next call. */
  for (int i = size - 1; i >= 0; --i) {
    int j = gdx_random_index(stream, i + 1);
    zx_value old = u_at(items, i);
    zxv_set(items, zxv_number(i), u_at(items, j));
    zxv_set(items, zxv_number(j), old);
  }
  return zxv_undefined();
}

static void gdx_array_random_bind(zx_value self, zx_value empty) {
  u_set(self, "random",
        zxv_bind(gdx_array_random, zxv_list(self, zxv_number(0), empty)));
  u_set(self, "shuffle", u_bind(gdx_array_random, self, 1, 0));
}
#endif
