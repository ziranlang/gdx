#ifndef GDX_LONG_VALUE_H
#define GDX_LONG_VALUE_H
#include "value.h"

/* Match the Java frontend's exact numeric range for long values. Reject a
 * lossy conversion before storing or looking up a different element. */
static int64_t gdx_long(double value) {
  if (!(fabs(value) <= 9007199254740991.0) || trunc(value) != value) {
    zxv_throw(zxv_record("name", zxv_string("ArithmeticException"), "message",
                         zxv_string("long outside exact numeric range")));
  }
  return (int64_t)value;
}

static uint32_t gdx_long_hash(double value) {
  uint64_t word = (uint64_t)gdx_long(value);
  return (uint32_t)(word ^ (word >> 32));
}
#endif
