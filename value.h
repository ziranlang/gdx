#ifndef GDX_VALUE_H
#define GDX_VALUE_H
#include "../ui/components.h"
#include "../bytes/ieee754.h"

/* Java numeric representation at the compatibility boundary. */
static int32_t gdx_i32(double value) {
  double word = fmod(trunc(value), 4294967296.0);
  if (word < 0) {
    word += 4294967296.0;
  }
  return word >= 2147483648.0 ? (int32_t)(word - 4294967296.0) : (int32_t)word;
}

static uint32_t gdx_float_bits(double value) {
  uint8_t bytes[4];
  ziran_pack_float(bytes, (float)value, 4);
  return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) | ((uint32_t)bytes[2] << 16) |
         ((uint32_t)bytes[3] << 24);
}
#endif
