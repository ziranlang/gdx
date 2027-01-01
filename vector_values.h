#ifndef GDX_VECTOR_VALUES_H
#define GDX_VECTOR_VALUES_H
#include "value.h"
#include "type_registry.h"
#include "vector_text.h"
#include "random_values.h"
#include "angles.h"
#include "../math/ziran_vector3.h"

/* libGDX uses float arithmetic for idt, but compares canonical Java float
 * bit patterns in equals and hashCode. */
static uint32_t vector_bits(float value) {
  return isnan(value) ? 0x7fc00000u : gdx_float_bits(value);
}

enum { VECTOR_IDT, VECTOR_EQUALS, VECTOR_HASH };

static zx_value vector_compare(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), other = u_at(args, 0);
  int op = u_int(binding, 1), dim = u_int(binding, 2);
  if (op == VECTOR_EQUALS &&
      (!u_is_object(other) || u_num(other, "__gdxVectorDimension") != dim)) {
    return zxv_boolean(0);
  }
  if (op == VECTOR_IDT && u_is_null(other)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  const char *fields[] = {"x", "y", "z", "w"};
  uint32_t hash = 1;
  for (int i = 0; i < dim; i++) {
    float a = u_num(self, fields[i]);
    if (op == VECTOR_HASH) {
      hash = hash * 31u + vector_bits(a);
    } else {
      float b = u_num(other, fields[i]);
      if (op == VECTOR_IDT ? a != b : vector_bits(a) != vector_bits(b)) {
        return zxv_boolean(0);
      }
    }
  }
  return op == VECTOR_HASH ? zxv_number((int32_t)hash) : zxv_boolean(1);
}

static zx_value vector_fields(int dim) {
  zx_value self = zxv_object(), storage = zxv_object();
  const char *fields[] = {"x", "y", "z", "w"};
  u_number(self, "__gdxVectorDimension", dim);
  for (int i = 0; i < dim; i++) {
    gdx_number_field(self, storage, fields[i], 0, zxv_number(0));
  }
  u_set(self, "setToRandomDirection", u_bind(gdx_random_direction, self, 0, dim));
  u_set(self, "toString", u_bind(vector_string_method, self, 0, dim));
  u_set(self, "fromString", u_bind(vector_string_method, self, 1, dim));
  u_set(self, "idt", u_bind(vector_compare, self, VECTOR_IDT, dim));
  u_set(self, "equals", u_bind(vector_compare, self, VECTOR_EQUALS, dim));
  u_set(self, "hashCode", u_bind(vector_compare, self, VECTOR_HASH, dim));
  const char *names[] = {"com.badlogic.gdx.math.Vector2",
                         "com.badlogic.gdx.math.Vector3",
                         "com.badlogic.gdx.math.Vector4"};
  return gdx_identify(self, names[dim - 2]);
}

enum { VS_LEN, VS_LEN2, VS_DST, VS_DST2, VS_DOT, VS_DEG, VS_RAD };

static ZxMathVec3 vector_static_args(zx_value args, int dim, int offset) {
  return zx_vec3((float)u_at_number(args, offset), (float)u_at_number(args, offset + 1),
                 dim == 3 ? (float)u_at_number(args, offset + 2) : 0);
}

/* The shared core calculates in doubles and rounds only at the end. Java rounds every
 * multiplication and addition, which shows in the last digits of many results. */
typedef struct {
  float x, y;
} Vec2f;

static Vec2f vec2f_add(Vec2f a, Vec2f b) {
  return (Vec2f){a.x + b.x, a.y + b.y};
}

static Vec2f vec2f_sub(Vec2f a, Vec2f b) {
  return (Vec2f){a.x - b.x, a.y - b.y};
}

static Vec2f vec2f_scale(Vec2f a, float k) {
  return (Vec2f){a.x * k, a.y * k};
}

static float vec2f_dot(Vec2f a, Vec2f b) {
  return a.x * b.x + a.y * b.y;
}

static float vec2f_cross(Vec2f a, Vec2f b) {
  return a.x * b.y - a.y * b.x;
}

static float vec2f_length(Vec2f a) {
  return (float)sqrt(vec2f_dot(a, a));
}

static Vec2f vec2f_rotate(Vec2f a, float radians) {
  float c = (float)cos(radians), s = (float)sin(radians);
  return (Vec2f){a.x * c - a.y * s, a.x * s + a.y * c};
}

static ZxMathVec3 vector_float_cross(ZxMathVec3 a, ZxMathVec3 b) {
  return zx_vec3((float)(a.y * b.z) - (float)(a.z * b.y),
                 (float)(a.z * b.x) - (float)(a.x * b.z),
                 (float)(a.x * b.y) - (float)(a.y * b.x));
}

/* A + B * K. */
static ZxMathVec3 vector_float_step(ZxMathVec3 a, ZxMathVec3 b, float k) {
  return zx_vec3((float)(a.x + (float)(b.x * k)), (float)(a.y + (float)(b.y * k)),
                 (float)(a.z + (float)(b.z * k)));
}

static float vector_float_dot(ZxMathVec3 a, ZxMathVec3 b) {
  float xy = (float)(a.x * b.x) + (float)(a.y * b.y);
  return (float)(xy + (float)(a.z * b.z));
}

static ZxMathVec3 vector_float_unit(ZxMathVec3 a) {
  float length2 = vector_float_dot(a, a);
  if (length2 == 0 || length2 == 1) {
    return a;
  }
  float k = 1.0f / (float)sqrt(length2);
  return zx_vec3((float)(a.x * k), (float)(a.y * k), (float)(a.z * k));
}

static zx_value vector_static(zx_value binding, zx_value args) {
  int op = u_int(binding, 1), dim = u_int(binding, 2);
  ZxMathVec3 a = vector_static_args(args, dim, 0);
  if (op == VS_DEG || op == VS_RAD) {
    float angle = (float)atan2(a.y, a.x);
    if (op == VS_DEG) {
      angle *= 180 / GDX_PI;
      if (angle < 0) {
        angle += 360;
      }
    }
    return zxv_number(angle);
  }
  if (op == VS_DST || op == VS_DST2 || op == VS_DOT) {
    ZxMathVec3 b = vector_static_args(args, dim, dim);
    if (op == VS_DOT) {
      return zxv_number(vector_float_dot(a, b));
    }
    ZxMathVec3 delta = zx_vec3_sub(b, a);
    a = zx_vec3((float)delta.x, (float)delta.y, (float)delta.z);
  }
  float squared = vector_float_dot(a, a);
  return zxv_number(op == VS_LEN || op == VS_DST ? (float)sqrt(squared) : squared);
}

static void vector_statics(zx_value constructor, int dim) {
  const char *names[] = {"len", "len2", "dst", "dst2", "dot", "angleDeg", "angleRad"};
  for (int i = 0; i <= (dim == 2 ? VS_RAD : VS_DOT); i++) {
    u_set(constructor, names[i], u_bind(vector_static, zxv_undefined(), i, dim));
  }
}
#endif
