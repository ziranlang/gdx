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

static zx_value gdx_bits_float(uint32_t bits) {
  uint8_t bytes[4];
  for (int i = 0; i < 4; i++) {
    bytes[i] = (uint8_t)(bits >> (i * 8));
  }
  return zxv_number(ziran_unpack_float(bytes, 4));
}

static zx_value color_float_bits(uint32_t bits) {
  return gdx_bits_float(bits & 0xfeffffffu);
}

static uint32_t gdx_float_color(float value) {
  uint32_t bits = gdx_float_bits(value);
  return bits | ((uint32_t)((bits >> 24) * (255.0f / 254.0f)) << 24);
}

/* Java's UTF-16 polynomial is an API hash contract, independent of the core
 * collection's storage hash. Both object maps and vertex aliases reuse it. */
static uint32_t gdx_java_string_hash(zx_value text) {
  uint32_t hash = 0;
  for (int i = 0; i < zxv_length(text); i++) {
    hash = hash * 31 + (unsigned)zxv_char_code(text, i);
  }
  return hash;
}

/* Public Java primitive fields use portable accessors so every frontend gets
 * the same float rounding and signed integer narrowing on assignment. */
static zx_value gdx_field_number(zx_value value, int kind) {
  double number = u_value_number(value);
  if (kind == 0) {
    return zxv_number((float)number);
  }
  if (kind == 1) {
    return zxv_number(gdx_i32(number));
  }
  if (kind == 2) {
    return zxv_number((int16_t)(uint16_t)gdx_i32(number));
  }
  if (kind == 3) {
    return zxv_number((int8_t)(uint8_t)gdx_i32(number));
  }
  if (kind == 4) {
    return zxv_boolean(zxv_truth(value));
  }
  return value;
}

static zx_value gdx_field_get(zx_value binding, zx_value args) {
  return zxv_get(u_at(binding, 0), u_at(binding, 1));
}

static zx_value gdx_field_set(zx_value binding, zx_value args) {
  zxv_set(u_at(binding, 0), u_at(binding, 1),
          gdx_field_number(u_at(args, 0), u_int(binding, 2)));
  return zxv_undefined();
}

static void gdx_number_field(zx_value object, zx_value storage, const char *name,
                             int kind, zx_value initial) {
  zx_value key = zxv_string(name), binding = zxv_list(storage, key, zxv_number(kind));
  zxv_set(storage, key, gdx_field_number(initial, kind));
  zx_value descriptor = zxv_record("get", zxv_bind(gdx_field_get, binding), "set",
                                   zxv_bind(gdx_field_set, binding), "enumerable",
                                   zxv_boolean(1), "configurable", zxv_boolean(1));
  zxv_define_property(object, key, descriptor);
}

/* A typed client passes undefined for arguments that it leaves out. */
static int gdx_count(zx_value args) {
  int n = zxv_length(args);
  while (n && u_is_undefined(u_at(args, n - 1))) {
    n--;
  }
  return n;
}
#endif
