#include <string.h>
#include "long_value.h"
#include "type_registry.h"
#include "../math/ziran_vector3.h"

/* libGDX color mutation and packing rules. Shared C99 vector arithmetic and
 * IEEE-754 byte conversion stay in math/bytes; no renderer or host I/O. */
static const char *color_axes[] = {"r", "g", "b", "a"};
static zx_value color_value(zx_value args);

static float color_limit(float x) {
  return x < 0 ? 0 : x > 1 ? 1 : x;
}

static zx_value color_store(zx_value self, const float *v, int clamp) {
  u_number(self, "r", clamp ? color_limit(v[0]) : v[0]);
  u_number(self, "g", clamp ? color_limit(v[1]) : v[1]);
  u_number(self, "b", clamp ? color_limit(v[2]) : v[2]);
  u_number(self, "a", clamp ? color_limit(v[3]) : v[3]);
  return self;
}

static void color_read(zx_value color, float *out) {
  out[0] = u_num(color, "r");
  out[1] = u_num(color, "g");
  out[2] = u_num(color, "b");
  out[3] = u_num(color, "a");
}

static uint32_t color_pack(const float *v, int format) {
  uint32_t r = (uint32_t)gdx_i32((float)(v[0] * 255)),
           g = (uint32_t)gdx_i32((float)(v[1] * 255)),
           b = (uint32_t)gdx_i32((float)(v[2] * 255)),
           a = (uint32_t)gdx_i32((float)(v[3] * 255));
  if (format == 0) {
    return (a << 24) | (b << 16) | (g << 8) | r;
  }
  if (format == 1) {
    return ((uint32_t)gdx_i32((float)(v[0] * 31)) << 11) |
           ((uint32_t)gdx_i32((float)(v[1] * 63)) << 5) |
           (uint32_t)gdx_i32((float)(v[2] * 31));
  }
  if (format == 2) {
    return ((uint32_t)gdx_i32((float)(v[0] * 15)) << 12) |
           ((uint32_t)gdx_i32((float)(v[1] * 15)) << 8) |
           ((uint32_t)gdx_i32((float)(v[2] * 15)) << 4) |
           (uint32_t)gdx_i32((float)(v[3] * 15));
  }
  if (format == 3) {
    return (r << 16) | (g << 8) | b;
  }
  if (format == 4) {
    return (r << 24) | (g << 16) | (b << 8) | a;
  }
  return (a << 24) | (r << 16) | (g << 8) | b;
}

static void color_unpack(float *out, uint32_t value, int format) {
  if (format == 1) {
    out[0] = ((value >> 11) & 31) / 31.0f;
    out[1] = ((value >> 5) & 63) / 63.0f;
    out[2] = (value & 31) / 31.0f;
    return;
  }
  if (format == 2) {
    for (int i = 0; i < 4; i++) {
      out[i] = ((value >> (12 - i * 4)) & 15) / 15.0f;
    }
    return;
  }
  if (format == 0) {
    out[0] = (value & 255) / 255.0f;
    out[1] = ((value >> 8) & 255) / 255.0f;
    out[2] = ((value >> 16) & 255) / 255.0f;
    out[3] = ((value >> 24) & 255) / 255.0f;
    return;
  }
  if (format == 3) {
    out[0] = ((value >> 16) & 255) / 255.0f;
    out[1] = ((value >> 8) & 255) / 255.0f;
    out[2] = (value & 255) / 255.0f;
    return;
  }
  if (format == 4) {
    for (int i = 0; i < 4; i++) {
      out[i] = ((value >> (24 - i * 8)) & 255) / 255.0f;
    }
    return;
  }
  out[0] = ((value >> 16) & 255) / 255.0f;
  out[1] = ((value >> 8) & 255) / 255.0f;
  out[2] = (value & 255) / 255.0f;
  out[3] = ((value >> 24) & 255) / 255.0f;
}

#include "color_hsv.h"

enum {
  C_SET,
  C_MUL,
  C_ADD,
  C_SUB,
  C_CLAMP,
  C_LERP,
  C_PREMULTIPLY,
  C_EQUAL,
  C_HASH,
  C_FLOAT,
  C_INT,
  C_STRING,
  C_COPY
};

static zx_value color_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  float a[4], b[4] = {0, 0, 0, 0};
  color_read(self, a);
  if (u_is_object(first)) {
    color_read(first, b);
  } else {
    for (int i = 0; i < 4; i++) {
      b[i] = (float)u_at_number(args, i);
    }
  }
  if (op == C_COPY) {
    return color_value(zxv_list(self));
  }
  if (op == C_FLOAT || op == C_INT) {
    uint32_t bits = color_pack(a, 0);
    return op == C_FLOAT ? color_float_bits(bits) : zxv_number(gdx_i32(bits));
  }
  if (op == C_STRING) {
    uint32_t packed = color_pack(a, 4);
    zx_value text = zxv_string("");
    const char *hex = "0123456789abcdef";
    for (int i = 7; i >= 0; i--) {
      text = zxv_concat(text, zxv_char((unsigned)hex[(packed >> (i * 4)) & 15]));
    }
    return text;
  }
  if (op == C_EQUAL) {
    if (zxv_equal(self, first)) {
      return zxv_boolean(1);
    }
    if (!u_is_object(first) || !zxv_truth(u_get(first, "__gdxColor"))) {
      return zxv_boolean(0);
    }
    return zxv_boolean(color_pack(a, 0) == color_pack(b, 0) &&
                       gdx_same_class(self, first));
  }
  if (op == C_HASH) {
    uint32_t hash = 0;
    for (int i = 0; i < 4; i++) {
      hash = hash * 31 + (a[i] != 0 ? gdx_float_bits(a[i]) : 0);
    }
    return zxv_number(gdx_i32(hash));
  }
  if (op == C_SET) {
    if (u_is_object(first)) {
      if (!u_is_undefined(u_at(args, 1))) {
        b[3] = (float)u_at_number(args, 1);
        if (b[3] < 0) {
          b[3] = 0;
        } else if (b[3] > 1) {
          b[3] = 1;
        }
      }
      return color_store(self, b, 0);
    }
    if (u_is_undefined(u_at(args, 1))) {
      color_unpack(a, (uint32_t)gdx_i32(u_value_number(first)), 4);
      return color_store(self, a, 0);
    }
    return color_store(self, b, 1);
  }
  if (op == C_PREMULTIPLY) {
    ZxMathVec3 rgb = zx_vec3_scale(zx_vec3(a[0], a[1], a[2]), a[3]);
    a[0] = rgb.x;
    a[1] = rgb.y;
    a[2] = rgb.z;
    return color_store(self, a, 0);
  }
  if (op == C_ADD || op == C_SUB) {
    ZxMathVec3 rgb =
        op == C_ADD ? zx_vec3_add(zx_vec3(a[0], a[1], a[2]), zx_vec3(b[0], b[1], b[2]))
                    : zx_vec3_sub(zx_vec3(a[0], a[1], a[2]), zx_vec3(b[0], b[1], b[2]));
    a[0] = rgb.x;
    a[1] = rgb.y;
    a[2] = rgb.z;
    a[3] = op == C_ADD ? a[3] + b[3] : a[3] - b[3];
  }
  if (op == C_MUL) {
    if (!u_is_object(first) && u_is_undefined(u_at(args, 1))) {
      for (int i = 1; i < 4; i++) {
        b[i] = b[0];
      }
    }
    for (int i = 0; i < 4; i++) {
      a[i] *= b[i];
    }
  }
  if (op == C_LERP) {
    float t = u_is_object(first) ? u_at_number(args, 1) : u_at_number(args, 4);
    for (int i = 0; i < 4; i++) {
      a[i] += (float)(t * (float)(b[i] - a[i]));
    }
  }
  return color_store(self, a, 1);
}

static zx_value color_value(zx_value args) {
  zx_value first = u_at(args, 0);
  float v[4] = {0, 0, 0, 0};
  if (u_is_null(first)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  if (u_is_object(first)) {
    color_read(first, v);
  } else if (!u_is_undefined(first) && u_is_undefined(u_at(args, 1))) {
    color_unpack(v, (uint32_t)gdx_i32(u_value_number(first)), 4);
  } else {
    for (int i = 0; i < 4; i++) {
      v[i] = (float)u_at_number(args, i);
    }
  }

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"set",
                                        "mul",
                                        "add",
                                        "sub",
                                        "clamp",
                                        "lerp",
                                        "premultiplyAlpha",
                                        "equals",
                                        "hashCode",
                                        "toFloatBits",
                                        "toIntBits",
                                        "toString",
                                        "cpy"};
    for (int i = 0; i < 4; i++) {
      gdx_share_number(methods, color_axes[i], 0);
    }
    u_set(methods, "__gdxColor", zxv_boolean(1));
    for (int i = 0; i < 13; i++) {
      gdx_share(methods, names[i], color_method, i, 0);
    }
    gdx_share_self(methods, "fromHsv", color_from_hsv);
    gdx_share_self(methods, "toHsv", color_to_hsv);
    gdx_identify(methods, "com.badlogic.gdx.graphics.Color");
  }
  if (!u_is_object(first) && !u_is_undefined(u_at(args, 1))) {
    for (int i = 0; i < 4; i++) {
      v[i] = color_limit(v[i]);
    }
  }
  zx_value self = zxv_record("r", zxv_number(v[0]), "g", zxv_number(v[1]), "b",
                             zxv_number(v[2]), "a", zxv_number(v[3]));
  zxv_set_prototype(self, methods);
  return self;
}

static zx_value color_constructor(zx_value binding, zx_value args) {
  return color_value(args);
}

enum {
  CS_RGB565 = 1,
  CS_RGBA4444,
  CS_RGB888,
  CS_RGBA8888,
  CS_ARGB8888,
  CS_ABGR8888,
  CS_ALPHA,
  CS_LUMINANCE_ALPHA,
  CS_INT,
  CS_FLOAT,
  CS_VALUE
};

static zx_value color_static(zx_value binding, zx_value args) {
  int op = u_int(binding, 0), unpack = u_int(binding, 1);
  zx_value first = u_at(args, 0);
  float values[4] = {0, 0, 0, 1};
  if (unpack) {
    color_read(first, values);
    /* The bits of a float are a color too. */
    double packed = u_at_number(args, 1);
    int real =
        op == CS_ABGR8888 && (packed != trunc(packed) || fabs(packed) >= 4294967296.0);
    color_unpack(values, real ? gdx_float_color(packed) : (uint32_t)gdx_i32(packed),
                 op == CS_ABGR8888 ? 0 : op);
    color_store(first, values, 0);
    return zxv_undefined();
  }
  if (op == CS_VALUE) {
    if (u_is_null(first)) {
      zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
    }
    zx_value text = first, color = u_at(args, 1);
    if (u_is_undefined(color)) {
      color = color_value(zxv_array());
    }
    int start = zxv_char_code(text, 0) == '#';
    int length = zxv_length(text) - start;
    values[3] = 1;
    for (int i = 0; i < (length == 8 ? 4 : 3); i++) {
      int byte = 0;
      if (i * 2 + 2 > length) {
        gdx_raise("StringIndexOutOfBoundsException",
                  "Range [#, #) out of bounds for length #", i * 2, i * 2 + 2, length);
      }
      /* A sign may stand in place of the first digit, as in Integer.parseInt(). */
      int sign = zxv_char_code(text, start + i * 2);
      for (int j = sign == '+' || sign == '-'; j < 2; j++) {
        int index = start + i * 2 + j;
        int c = zxv_char_code(text, index),
            digit = c >= '0' && c <= '9'   ? c - '0'
                    : c >= 'a' && c <= 'f' ? c - 'a' + 10
                    : c >= 'A' && c <= 'F' ? c - 'A' + 10
                                           : -1;
        if (digit < 0) {
          zx_value part = zxv_concat(zxv_char(sign), zxv_char(c));
          if (j == 0) {
            part = zxv_concat(zxv_char(c), zxv_char(zxv_char_code(text, index + 1)));
          }
          gdx_raise_with("NumberFormatException", "For input string: \"",
                         zxv_concat(part, zxv_string("\" under radix 16")));
        }
        byte = byte * 16 + digit;
      }
      values[i] = (sign == '-' ? -byte : byte) / 255.0f;
    }
    return color_store(color, values, 0);
  }
  if (u_is_object(first)) {
    color_read(first, values);
  } else {
    for (int i = 0; i < 4; i++) {
      values[i] = (float)u_at_number(args, i);
    }
  }
  if (op == CS_ALPHA) {
    return zxv_number(gdx_i32((float)(values[0] * 255)));
  }
  if (op == CS_LUMINANCE_ALPHA) {
    return zxv_number(gdx_i32(((uint32_t)gdx_i32((float)(values[0] * 255)) << 8) |
                              (uint32_t)gdx_i32((float)(values[1] * 255))));
  }
  /* Whole channels in the normalized range retain the float convention. */
  int bytes = op == CS_FLOAT;
  int above_one = 0;
  for (int i = 0; i < 4 && bytes; i++) {
    double v = u_at_number(args, i);
    bytes = v >= 0 && v <= 255 && trunc(v) == v;
    above_one |= v > 1;
  }
  if (op == CS_INT || (bytes && above_one)) {
    uint32_t packed = (uint32_t)gdx_i32(u_at_number(args, 0)) |
                      ((uint32_t)gdx_i32(u_at_number(args, 1)) << 8) |
                      ((uint32_t)gdx_i32(u_at_number(args, 2)) << 16) |
                      ((uint32_t)gdx_i32(u_at_number(args, 3)) << 24);
    return op == CS_FLOAT ? color_float_bits(packed) : zxv_number(gdx_i32(packed));
  }
  if (op == CS_FLOAT) {
    return color_float_bits(color_pack(values, 0));
  }
  if (op == CS_ARGB8888 && !u_is_object(first)) {
    float alpha = values[0];
    values[0] = values[1];
    values[1] = values[2];
    values[2] = values[3];
    values[3] = alpha;
  }
  return zxv_number(gdx_i32(color_pack(values, op)));
}

/* toFloatBits() and abgr8888ToColor() for ints, then for floats. */
static zx_value color_kind(zx_value binding, zx_value args) {
  int op = zxv_as_number(binding);
  float values[4];
  if (op >= 2) {
    double packed = u_at_number(args, 1);
    color_unpack(values, op == 3 ? gdx_float_color(packed) : (uint32_t)gdx_i32(packed),
                 0);
    color_store(u_at(args, 0), values, 0);
    return zxv_undefined();
  }
  uint32_t bits = 0;
  for (int i = 0; i < 4; i++) {
    values[i] = (float)u_at_number(args, i);
    bits |= op ? 0 : (uint32_t)u_int(args, i) << 8 * i;
  }
  return color_float_bits(op ? color_pack(values, 0) : bits);
}

#define NUMBER_UTILS "com.badlogic.gdx.utils.NumberUtils"

static zx_value number_new(zx_value binding, zx_value args) {
  return gdx_identify(zxv_object(), NUMBER_UTILS);
}

/* Split signed Java longs at 32 bits. Verify the low word after joining so
 * an inexact numeric result cannot silently corrupt a binary64 payload. */
static zx_value number_double_bits(zx_value value) {
  uint8_t data[8];
  double v = u_value_number(value);
  ziran_pack_float(data, isnan(v) ? NAN : v, 8);
  uint64_t bits = 0;
  for (int i = 7; i >= 0; i--) {
    bits = bits << 8 | data[i];
  }
  double number = (double)(int64_t)bits;
  /* A number holds many of these bits exactly, although it is a large one. */
  return number < 9223372036854775807.0 && (uint64_t)(int64_t)number == bits
             ? zxv_number(number)
             : gdx_long_value(bits);
}

static zx_value number_bits_double(zx_value value) {
  double v = gdx_long_double(value);
  if (!(v >= -9223372036854775808.0 && v <= 9223372036854775807.0 && trunc(v) == v)) {
    zxv_throw(zxv_string("Expected signed long bits"));
  }
  uint64_t bits = zxv_is_number(value) ? (uint64_t)(int64_t)v : gdx_long_bits(value);
  uint8_t data[8];
  for (int i = 0; i < 8; i++) {
    data[i] = (uint8_t)(bits >> 8 * i);
  }
  return zxv_number(ziran_unpack_float(data, 8));
}

static zx_value number_convert(zx_value binding, zx_value args) {
  int op = zxv_as_number(binding);
  if (op >= 5) {
    return op == 5 ? number_double_bits(u_at(args, 0))
                   : number_bits_double(u_at(args, 0));
  }
  double v = u_at_number(args, 0);
  if (op == 3) {
    return color_float_bits((uint32_t)gdx_i32(v));
  }
  if (op == 4) {
    return gdx_bits_float((uint32_t)gdx_i32(v));
  }
  uint32_t bits = op == 2 ? gdx_float_color(v) : gdx_float_bits(v);
  if (op == 0 && (bits & 0x7fffffff) > 0x7f800000) {
    bits = 0x7fc00000;
  }
  return zxv_number(gdx_i32(bits));
}

static void zx_module_init(void) {
  zx_value numbers = gdx_register(zxv_bind(number_new, zxv_null()), NUMBER_UTILS,
                                  GDX_DEFAULT_CTOR, NULL);
  static const char *const conversions[] = {
      "floatToIntBits", "floatToRawIntBits", "floatToIntColor", "intToFloatColor",
      "intBitsToFloat", "doubleToLongBits",  "longBitsToDouble"};
  for (int i = 0; i < u_count(conversions); i++) {
    u_set(numbers, conversions[i], zxv_bind(number_convert, zxv_number(i)));
  }
  zxv_export("NumberUtils", numbers);
  zxv_type_source(
      "export interface NumberUtils {} export declare const "
      "NumberUtils:{new():NumberUtils;floatToIntBits(v:number):number;"
      "floatToRawIntBits(v:number):number;floatToIntColor(v:number):number;"
      "doubleToLongBits(v:number):number;longBitsToDouble(v:number|bigint):number;"
      "intToFloatColor(v:number):number;intBitsToFloat(v:number):number;}; "
      "export interface Color { r: number; g: number; b: number; a: number; "
      "set(color: Color, alpha?: number): Color; set(r: number, g?: number, b?: "
      "number, a?: number): Color; mul(color: Color | number, g?: number, b?: "
      "number, a?: number): Color; add(color: Color | number, g?: number, b?: "
      "number, a?: number): Color; sub(color: Color | number, g?: number, b?: "
      "number, a?: number): Color; clamp(): Color; lerp(color: Color, t: number): "
      "Color; lerp(r: number, g: number, b: number, a: number, t: number): Color; "
      "premultiplyAlpha(): Color; equals(other: unknown): boolean; hashCode(): "
      "number; toFloatBits(): number; toIntBits(): number; toString(): string; "
      "cpy(): Color; fromHsv(h: number | number[], s?: number, v?: number): Color; "
      "toHsv(hsv: number[]): number[]; }\n"
      "export interface ColorConstructor { new (): Color; new (rgba: number): "
      "Color; new (color: Color | null): Color; new (r: number, g: number, b: "
      "number, a: number): Color; valueOf(hex: string | null, color?: Color): "
      "Color; alpha(alpha: number): number; luminanceAlpha(luminance: number, "
      "alpha: number): number; toIntBits(r: number, g: number, b: number, a: "
      "number): number; toFloatBits(r: number, g: number, b: number, a: number): "
      "number; toFloatBitsWhole(r: number, g: number, b: number, a: number): number; "
      "toFloatBitsFloat(r: number, g: number, b: number, a: number): number; "
      "abgr8888ToColorWhole(color: Color, value: number): void; "
      "abgr8888ToColorFloat(color: Color, value: number): void; rgb565(color: Color): "
      "number; rgb565(r: number, g: number, b: "
      "number): number; rgba4444(color: Color): number; rgba4444(r: number, g: "
      "number, b: number, a: number): number; rgb888(color: Color): number; "
      "rgb888(r: number, g: number, b: number): number; rgba8888(color: Color): "
      "number; rgba8888(r: number, g: number, b: number, a: number): number; "
      "argb8888(color: Color): number; argb8888(a: number, r: number, g: number, b: "
      "number): number; rgb565ToColor(color: Color, value: number): void; "
      "rgba4444ToColor(color: Color, value: number): void; rgb888ToColor(color: "
      "Color, value: number): void; rgba8888ToColor(color: Color, value: number): "
      "void; argb8888ToColor(color: Color, value: number): void; "
      "abgr8888ToColor(color: Color, value: number): void; readonly "
      "WHITE_FLOAT_BITS: number; readonly WHITE: Color; readonly LIGHT_GRAY: Color; "
      "readonly GRAY: Color; readonly DARK_GRAY: Color; readonly BLACK: Color; "
      "readonly CLEAR: Color; readonly CLEAR_WHITE: Color; readonly BLUE: Color; "
      "readonly NAVY: Color; readonly ROYAL: Color; readonly SLATE: Color; readonly "
      "SKY: Color; readonly CYAN: Color; readonly TEAL: Color; readonly GREEN: "
      "Color; readonly CHARTREUSE: Color; readonly LIME: Color; readonly FOREST: "
      "Color; readonly OLIVE: Color; readonly YELLOW: Color; readonly GOLD: Color; "
      "readonly GOLDENROD: Color; readonly ORANGE: Color; readonly BROWN: Color; "
      "readonly TAN: Color; readonly FIREBRICK: Color; readonly RED: Color; "
      "readonly SCARLET: Color; readonly CORAL: Color; readonly SALMON: Color; "
      "readonly PINK: Color; readonly MAGENTA: Color; readonly PURPLE: Color; "
      "readonly VIOLET: Color; readonly MAROON: Color; }\n"
      "export declare const Color: ColorConstructor;\n");
  zx_value ctor = zxv_bind(color_constructor, zxv_undefined());
  static const char *const names[] = {
      "rgb565", "rgba4444",       "rgb888",    "rgba8888",    "argb8888", "abgr8888",
      "alpha",  "luminanceAlpha", "toIntBits", "toFloatBits", "valueOf"};
  /* Static callbacks capture the operation directly, in the same portable
   * value shape as the typed constructor. */
  for (int i = 1; i <= 11; i++) {
    if (i != 6) {
      u_set(ctor, names[i - 1],
            zxv_bind(color_static, zxv_list(zxv_number(i), zxv_number(0))));
    }
  }
  static const char *const kinds[] = {"toFloatBitsWhole", "toFloatBitsFloat",
                                      "abgr8888ToColorWhole", "abgr8888ToColorFloat"};
  for (int i = 0; i < 4; i++) {
    u_set(ctor, kinds[i], zxv_bind(color_kind, zxv_number(i)));
  }
  static const char *const unpack[] = {"rgb565ToColor",   "rgba4444ToColor",
                                       "rgb888ToColor",   "rgba8888ToColor",
                                       "argb8888ToColor", "abgr8888ToColor"};
  for (int i = 1; i <= 6; i++) {
    u_set(ctor, unpack[i - 1],
          zxv_bind(color_static, zxv_list(zxv_number(i), zxv_number(1))));
  }
  u_set(ctor, "WHITE",
        color_value(
            zxv_list(zxv_number(1), zxv_number(1), zxv_number(1), zxv_number(1))));
  u_set(ctor, "LIGHT_GRAY", color_value(zxv_list(zxv_number(0xbfbfbfff))));
  u_set(ctor, "GRAY", color_value(zxv_list(zxv_number(0x7f7f7fff))));
  u_set(ctor, "DARK_GRAY", color_value(zxv_list(zxv_number(0x3f3f3fff))));
  u_set(ctor, "BLACK",
        color_value(
            zxv_list(zxv_number(0), zxv_number(0), zxv_number(0), zxv_number(1))));
  u_set(ctor, "CLEAR",
        color_value(
            zxv_list(zxv_number(0), zxv_number(0), zxv_number(0), zxv_number(0))));
  u_set(ctor, "CLEAR_WHITE",
        color_value(
            zxv_list(zxv_number(1), zxv_number(1), zxv_number(1), zxv_number(0))));
  u_set(ctor, "BLUE",
        color_value(
            zxv_list(zxv_number(0), zxv_number(0), zxv_number(1), zxv_number(1))));
  u_set(ctor, "NAVY",
        color_value(
            zxv_list(zxv_number(0), zxv_number(0), zxv_number(0.5), zxv_number(1))));
  u_set(ctor, "ROYAL", color_value(zxv_list(zxv_number(0x4169e1ff))));
  u_set(ctor, "SLATE", color_value(zxv_list(zxv_number(0x708090ff))));
  u_set(ctor, "SKY", color_value(zxv_list(zxv_number(0x87ceebff))));
  u_set(ctor, "CYAN",
        color_value(
            zxv_list(zxv_number(0), zxv_number(1), zxv_number(1), zxv_number(1))));
  u_set(ctor, "TEAL",
        color_value(
            zxv_list(zxv_number(0), zxv_number(0.5), zxv_number(0.5), zxv_number(1))));
  u_set(ctor, "GREEN", color_value(zxv_list(zxv_number(0x00ff00ff))));
  u_set(ctor, "CHARTREUSE", color_value(zxv_list(zxv_number(0x7fff00ff))));
  u_set(ctor, "LIME", color_value(zxv_list(zxv_number(0x32cd32ff))));
  u_set(ctor, "FOREST", color_value(zxv_list(zxv_number(0x228b22ff))));
  u_set(ctor, "OLIVE", color_value(zxv_list(zxv_number(0x6b8e23ff))));
  u_set(ctor, "YELLOW", color_value(zxv_list(zxv_number(0xffff00ff))));
  u_set(ctor, "GOLD", color_value(zxv_list(zxv_number(0xffd700ff))));
  u_set(ctor, "GOLDENROD", color_value(zxv_list(zxv_number(0xdaa520ff))));
  u_set(ctor, "ORANGE", color_value(zxv_list(zxv_number(0xffa500ff))));
  u_set(ctor, "BROWN", color_value(zxv_list(zxv_number(0x8b4513ff))));
  u_set(ctor, "TAN", color_value(zxv_list(zxv_number(0xd2b48cff))));
  u_set(ctor, "FIREBRICK", color_value(zxv_list(zxv_number(0xb22222ff))));
  u_set(ctor, "RED", color_value(zxv_list(zxv_number(0xff0000ff))));
  u_set(ctor, "SCARLET", color_value(zxv_list(zxv_number(0xff341cff))));
  u_set(ctor, "CORAL", color_value(zxv_list(zxv_number(0xff7f50ff))));
  u_set(ctor, "SALMON", color_value(zxv_list(zxv_number(0xfa8072ff))));
  u_set(ctor, "PINK", color_value(zxv_list(zxv_number(0xff69b4ff))));
  u_set(ctor, "MAGENTA",
        color_value(
            zxv_list(zxv_number(1), zxv_number(0), zxv_number(1), zxv_number(1))));
  u_set(ctor, "PURPLE", color_value(zxv_list(zxv_number(0xa020f0ff))));
  u_set(ctor, "VIOLET", color_value(zxv_list(zxv_number(0xee82eeff))));
  u_set(ctor, "MAROON", color_value(zxv_list(zxv_number(0xb03060ff))));
  u_set(ctor, "WHITE_FLOAT_BITS", zxv_method0(u_get(ctor, "WHITE"), "toFloatBits"));
  zxv_export("Color", gdx_register(ctor, "com.badlogic.gdx.graphics.Color",
                                   GDX_DEFAULT_CTOR, NULL));
}
