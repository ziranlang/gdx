#ifndef GDX_VALUE_H
#define GDX_VALUE_H
#include "../ui/components.h"
#include "../bytes/ieee754.h"

/* These read a number without a call. The fields here are numbers, never functions that
 * give them. */
#undef u_num
#define u_value_number(value) zxv_plain_number(value)
#define u_at_number(array, index) u_value_number(u_at((array), (index)))
#define u_int(array, index) ((int)u_at_number((array), (index)))
#define u_num(object, key) u_value_number(u_get((object), (key)))

/* Java numeric representation at the compatibility boundary. */
static int32_t gdx_i32(double value) {
  if (value > -2147483649.0 && value < 2147483648.0) {
    return (int32_t)value;
  }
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
  unsigned short units[64];
  unsigned count = zxv_unit_data(text, units, 64);
  uint32_t hash = 0;
  for (unsigned i = 0; i < count; i++) {
    hash = hash * 31 + (i < 64 ? units[i] : (unsigned)zxv_char_code(text, i));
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

/* A number field whose value STORAGE holds, for code that shares the storage. */
static void gdx_number_accessor(zx_value object, zx_value storage, const char *name,
                                int kind, zx_value initial) {
  zx_value key = zxv_string(name), binding = zxv_list(storage, key, zxv_number(kind));
  zxv_set(storage, key, gdx_field_number(initial, kind));
  zx_value descriptor = zxv_record("get", zxv_bind(gdx_field_get, binding), "set",
                                   zxv_bind(gdx_field_set, binding), "enumerable",
                                   zxv_boolean(1), "configurable", zxv_boolean(1));
  zxv_define_property(object, key, descriptor);
}

/* Makes ITEMS at least COUNT long. The new places hold VALUE. */
static zx_value gdx_extend(zx_value items, int count, zx_value value) {
  double length = zxv_length(items);
  if (count > length) {
    u_number(items, "length", count);
    zxv_method2(items, "fill", value, zxv_number(length));
  }
  return items;
}

/* Reads COUNT numbers of an array, which is most of the work with a matrix. */
#define gdx_read_numbers(out, array, count)                                            \
  for (int number_at = 0; number_at < (count); number_at++) {                          \
    zx_value number_held = u_at(array, number_at);                                     \
    (out)[number_at] = zxv_value_type(number_held) == ZXV_NUMBER                       \
                           ? zxv_as_number(number_held)                                \
                           : u_value_number(number_held);                              \
  }

/* A typed client passes undefined for arguments that it leaves out. */
static int gdx_count(zx_value args) {
  int n = zxv_length(args);
  while (n && u_is_undefined(u_at(args, n - 1))) {
    n--;
  }
  return n;
}

/* A Java program keeps a number or a character as an Object in a box, which knows the
 * class. Gives the simple name of that class, or undefined for any other value. */
static zx_value gdx_box_class(zx_value value) {
  zx_value name = u_is_object(value) ? u_get(value, "$box") : zxv_undefined();
  return zxv_is_string(name) ? name : zxv_undefined();
}

static zx_value gdx_unbox(zx_value value) {
  return u_is_undefined(gdx_box_class(value)) ? value : u_get(value, "v");
}

/* A number of the class or the primitive type NAME as an Object of a Java program,
 * which says with a hook how it makes one. */
static zx_value gdx_boxed(zx_value name, zx_value value) {
  static const struct {
    const char *primitive, *type, *box;
  } kinds[] = {{"float", "java.lang.Float", "Float"},
               {"double", "java.lang.Double", "Double"},
               {"long", "java.lang.Long", "Long"},
               {"char", "java.lang.Character", "Character"},
               {"byte", "java.lang.Byte", "Byte"},
               {"short", "java.lang.Short", "Short"}};

  zx_value make = u_get(zxv_import("./services.c", "hooks"), "box");
  for (int i = 0; u_is_function(make) && i < u_count(kinds); i++) {
    if (u_is_undefined(gdx_box_class(value)) && !u_is_null(value) &&
        (u_is(name, kinds[i].primitive) || u_is(name, kinds[i].type))) {
      return zxv_call2(make, zxv_string(kinds[i].box), value);
    }
  }
  return value;
}

/* ITEMS as an array of the class TYPE, which is a class object or its name in Java. */
static zx_value gdx_typed_array(zx_value type, zx_value items) {
  zx_value make = u_get(zxv_import("./services.c", "hooks"), "array");
  return u_is_function(make) ? zxv_call2(make, type, items) : items;
}

static int gdx_is_character(zx_value value) {
  zx_value name = gdx_box_class(value);
  return !u_is_undefined(name) && u_is(name, "Character");
}

#include "shared_methods.h"
#endif
