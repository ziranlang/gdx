#ifndef GDX_RANDOM_NEXT_H
#define GDX_RANDOM_NEXT_H
#include "long_value.h"

/* nextInt(BOUND), or nextInt() without one, of a generator. A java.util.Random from
 * Java source has a method for each number of arguments. */
static zx_value gdx_next_int(zx_value random, zx_value bound) {
  int counted = u_is_function(u_get(random, "nextInt$$arity0"));
  if (u_is_undefined(bound)) {
    return counted ? zxv_method0(random, "nextInt$$arity0")
                   : zxv_method0(random, "nextInt");
  }
  return counted ? zxv_method1(random, "nextInt$$arity1", bound)
                 : zxv_method1(random, "nextInt", bound);
}

/* The bits of nextLong(). A java.util.Random from Java source makes them from two ints,
 * which also works in a program whose longs are numbers. */
static uint64_t gdx_next_long(zx_value random) {
  if (u_is_function(u_get(random, "setState")) ||
      !u_is_function(u_get(random, "nextInt$$arity0"))) {
    return gdx_long_bits(zxv_method0(random, "nextLong"));
  }
  zx_value high = gdx_next_int(random, zxv_undefined());
  zx_value low = gdx_next_int(random, zxv_undefined());
  return ((uint64_t)gdx_i32(zxv_as_number(high)) << 32) +
         (uint64_t)(int64_t)gdx_i32(zxv_as_number(low));
}
#endif
