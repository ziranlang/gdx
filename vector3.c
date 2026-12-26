#include "vector_values.h"

static ZxMathVec3 v3_coords(zx_value value) {
  return zx_vec3((float)u_num(value, "x"), (float)u_num(value, "y"),
                 (float)u_num(value, "z"));
}

static ZxMathVec3 v3_args(zx_value args) {
  zx_value first = u_at(args, 0);
  if (zxv_is_array(first)) {
    if (zxv_length(first) < 3) {
      zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
    }
    return zx_vec3((float)u_at_number(first, 0), (float)u_at_number(first, 1),
                   (float)u_at_number(first, 2));
  }
  if (u_is_object(first)) {
    ZxMathVec3 result = v3_coords(first);
    if (u_is_undefined(u_get(first, "z")) && zxv_is_number(u_at(args, 1))) {
      result.z = (float)u_at_number(args, 1);
    }
    return result;
  }
  return zx_vec3((float)u_at_number(args, 0), (float)u_at_number(args, 1),
                 (float)u_at_number(args, 2));
}

static zx_value v3_store(zx_value self, ZxMathVec3 value) {
  u_number(self, "x", (float)value.x);
  u_number(self, "y", (float)value.y);
  u_number(self, "z", (float)value.z);
  return self;
}

enum {
  V3_SET,
  V3_COPY,
  V3_ADD,
  V3_SUB,
  V3_SCALE,
  V3_UNIT,
  V3_LENGTH,
  V3_SQUARED,
  V3_DISTANCE,
  V3_DISTANCE2,
  V3_DOT,
  V3_CROSS,
  V3_ZERO,
  V3_LERP,
  V3_INTERPOLATE,
  V3_MUL_ADD,
  V3_LIMIT,
  V3_LIMIT2,
  V3_CLAMP,
  V3_SET_LENGTH,
  V3_SET_LENGTH2,
  V3_IS_UNIT,
  V3_IS_ZERO,
  V3_EPSILON,
  V3_LINE,
  V3_COLLINEAR,
  V3_OPPOSITE_COLLINEAR,
  V3_PERPENDICULAR,
  V3_SAME,
  V3_OPPOSITE
};

static zx_value v3_new_value(ZxMathVec3 value);

static zx_value v3_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  ZxMathVec3 a = v3_coords(self), b = v3_args(args);
  float length2 = (float)zx_vec3_dot(a, a);
  switch (op) {
  case V3_SET:
    return v3_store(self, b);
  case V3_COPY:
    return v3_new_value(a);
  case V3_ADD:
  case V3_SUB:
    if (zxv_is_number(first) && u_is_undefined(u_at(args, 1))) {
      b.y = b.z = b.x;
    }
    return v3_store(self, op == V3_ADD ? zx_vec3_add(a, b) : zx_vec3_sub(a, b));
  case V3_SCALE:
    if (zxv_is_number(first) && u_is_undefined(u_at(args, 1))) {
      return v3_store(self, zx_vec3_scale(a, b.x));
    }
    return v3_store(self, zx_vec3(a.x * b.x, a.y * b.y, a.z * b.z));
  case V3_UNIT:
    if (length2 == 0 || length2 == 1) {
      return self;
    }
    return v3_store(self, zx_vec3_scale(a, (float)(1 / sqrt(length2))));
  case V3_LENGTH:
    return zxv_number((float)sqrt(length2));
  case V3_SQUARED:
    return zxv_number(length2);
  case V3_DISTANCE:
  case V3_DISTANCE2: {
    ZxMathVec3 delta = zx_vec3_sub(a, b);
    float squared = (float)zx_vec3_dot(delta, delta);
    return zxv_number(op == V3_DISTANCE ? (float)sqrt(squared) : squared);
  }
  case V3_DOT:
    return zxv_number((float)vector_float_dot(a, b));
  case V3_CROSS:
    return v3_store(self, zx_vec3_cross(a, b));
  case V3_ZERO:
    return v3_store(self, zx_vec3(0, 0, 0));
  case V3_LERP:
  case V3_INTERPOLATE: {
    float t = u_at_number(args, 1);
    if (op == V3_INTERPOLATE) {
      t = u_value_number(zxv_method3(u_at(args, 2), "apply", zxv_number(0),
                                     zxv_number(1), zxv_number(t)));
    }
    return v3_store(self, zx_vec3_add(a, zx_vec3_scale(zx_vec3_sub(b, a), t)));
  }
  case V3_MUL_ADD: {
    zx_value second = u_at(args, 1);
    ZxMathVec3 increment;
    if (u_is_object(second)) {
      ZxMathVec3 c = v3_coords(second);
      increment = zx_vec3(b.x * c.x, b.y * c.y, b.z * c.z);
    } else {
      increment = zx_vec3_scale(b, (float)u_at_number(args, 1));
    }
    return v3_store(self, zx_vec3_add(a, increment));
  }
  case V3_LIMIT:
  case V3_LIMIT2:
  case V3_CLAMP:
  case V3_SET_LENGTH:
  case V3_SET_LENGTH2: {
    float wanted = b.x;
    if (op == V3_LIMIT || op == V3_SET_LENGTH) {
      wanted *= wanted;
    }
    if (op == V3_CLAMP) {
      float min = b.x * b.x, max = b.y * b.y;
      wanted = length2 > max ? max : length2 < min ? min : length2;
    }
    if (length2 == 0 || length2 == wanted ||
        ((op == V3_LIMIT || op == V3_LIMIT2) && length2 <= wanted)) {
      return self;
    }
    return v3_store(self, zx_vec3_scale(a, (float)sqrt(wanted / length2)));
  }
  case V3_IS_UNIT: {
    float margin = u_is_undefined(first) ? 0.000000001f : b.x;
    return zxv_boolean(fabs(length2 - 1) < margin);
  }
  case V3_IS_ZERO:
    return zxv_boolean(u_is_undefined(first) ? a.x == 0 && a.y == 0 && a.z == 0
                                             : length2 < b.x);
  case V3_EPSILON: {
    if (u_is_null(first)) {
      return zxv_boolean(0);
    }
    int index = u_is_object(first) ? 1 : 3;
    float epsilon =
        u_is_undefined(u_at(args, index)) ? 0.000001f : (float)u_at_number(args, index);
    return zxv_boolean(!(fabs(a.x - b.x) > epsilon || fabs(a.y - b.y) > epsilon ||
                         fabs(a.z - b.z) > epsilon));
  }
  case V3_SAME:
    return zxv_boolean(vector_float_dot(a, b) > 0);
  case V3_OPPOSITE:
    return zxv_boolean(vector_float_dot(a, b) < 0);
  case V3_LINE:
  case V3_COLLINEAR:
  case V3_OPPOSITE_COLLINEAR:
  case V3_PERPENDICULAR: {
    float epsilon =
        u_is_undefined(u_at(args, 1)) ? 0.000001f : (float)u_at_number(args, 1);
    ZxMathVec3 cross = zx_vec3_cross(a, b);
    float dot = (float)vector_float_dot(a, b);
    int matches = op == V3_PERPENDICULAR ? fabs(dot) <= epsilon
                                         : zx_vec3_dot(cross, cross) <= epsilon;
    if (op == V3_COLLINEAR) {
      matches = matches && dot > 0;
    }
    if (op == V3_OPPOSITE_COLLINEAR) {
      matches = matches && dot < 0;
    }
    return zxv_boolean(matches);
  }
  }
  return zxv_undefined();
}

static zx_value v3_new_value(ZxMathVec3 value) {
  const char *names[] = {"set",
                         "cpy",
                         "add",
                         "sub",
                         "scl",
                         "nor",
                         "len",
                         "len2",
                         "dst",
                         "dst2",
                         "dot",
                         "crs",
                         "setZero",
                         "lerp",
                         "interpolate",
                         "mulAdd",
                         "limit",
                         "limit2",
                         "clamp",
                         "setLength",
                         "setLength2",
                         "isUnit",
                         "isZero",
                         "epsilonEquals",
                         "isOnLine",
                         "isCollinear",
                         "isCollinearOpposite",
                         "isPerpendicular",
                         "hasSameDirection",
                         "hasOppositeDirection"};
  zx_value self = v3_store(vector_fields(3), value);
  for (int i = 0; i <= V3_OPPOSITE; i++) {
    u_set(self, names[i], u_bind(v3_method, self, i, 0));
  }
  return self;
}

static zx_value new_vector3(zx_value context, zx_value args) {
  return v3_new_value(v3_args(args));
}

static void zx_module_init(void) {
  zxv_type_source(
      "export interface Vector3 { idt(other: Vector3 | null): boolean; equals(other: "
      "unknown): boolean; hashCode(): number; x: number; y: number; z: number; "
      "set(value: "
      "Vector3 | {x: number; y: number} | number[] | number, y?: number, z?: number): "
      "Vector3; cpy(): "
      "Vector3; add(value: Vector3 | number, y?: number, z?: number): Vector3; "
      "sub(value: Vector3 | number, y?: number, z?: number): Vector3; scl(value: "
      "Vector3 | number, y?: number, z?: number): Vector3; nor(): Vector3; len(): "
      "number; len2(): number; dst(value: Vector3 | number, y?: number, z?: "
      "number): number; dst2(value: Vector3 | number, y?: number, z?: number): "
      "number; dot(value: Vector3 | number, y?: number, z?: number): number; "
      "crs(value: Vector3 | number, y?: number, z?: number): Vector3; setZero(): "
      "Vector3; lerp(target: Vector3, alpha: number): Vector3; interpolate(target: "
      "Vector3, alpha: number, interpolation: { apply(start: number, end: number, "
      "alpha: number): number }): "
      "Vector3; mulAdd(value: "
      "Vector3, multiplier: Vector3 | number): Vector3; limit(length: number): "
      "Vector3; limit2(lengthSquared: number): Vector3; clamp(min: number, max: "
      "number): Vector3; setLength(length: number): Vector3; "
      "setLength2(lengthSquared: number): Vector3; isUnit(margin?: number): "
      "boolean; isZero(margin?: number): boolean; epsilonEquals( value: Vector3 | "
      "number | null, yOrEpsilon?: number, z?: number, epsilon?: number ): boolean; "
      "isOnLine(other: Vector3, epsilon?: number): boolean; isCollinear(other: "
      "Vector3, epsilon?: number): boolean; isCollinearOpposite(other: Vector3, "
      "epsilon?: number): boolean; isPerpendicular(other: Vector3, epsilon?: "
      "number): boolean; hasSameDirection(other: Vector3): boolean; "
      "hasOppositeDirection(other: Vector3): boolean; }\n"
      "export declare const Vector3: { new (x?: number | Vector3 | {x: number; y: "
      "number} | number[], y?: "
      "number, z?: number): Vector3; X: Vector3; Y: Vector3; Z: Vector3; Zero: "
      "Vector3; One: Vector3; len(x: number, y: number, z: number): number; len2(x: "
      "number, y: number, z: number): number; dot(x1: number, y1: number, z1: number, "
      "x2: number, y2: number, z2: number): number; dst(x1: number, y1: number, z1: "
      "number, x2: number, y2: number, z2: number): number; dst2(x1: number, y1: "
      "number, z1: number, x2: number, y2: number, z2: number): number; };\n");
  zx_value constructor = zxv_bind(new_vector3, zxv_undefined());
  vector_statics(constructor, 3);
  u_set(constructor, "X", v3_new_value(zx_vec3(1, 0, 0)));
  u_set(constructor, "Y", v3_new_value(zx_vec3(0, 1, 0)));
  u_set(constructor, "Z", v3_new_value(zx_vec3(0, 0, 1)));
  u_set(constructor, "Zero", v3_new_value(zx_vec3(0, 0, 0)));
  u_set(constructor, "One", v3_new_value(zx_vec3(1, 1, 1)));
  zxv_export("Vector3", constructor);
}
