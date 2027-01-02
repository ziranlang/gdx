#ifndef GDX_VECTOR3_VALUES_H
#define GDX_VECTOR3_VALUES_H
#include "vector_values.h"
#include "matrix_values.h"
#include "axis_rotation.h"

static ZxMathVec3 v3_coords(zx_value value) {
  return zx_vec3((float)u_num(value, "x"), (float)u_num(value, "y"),
                 (float)u_num(value, "z"));
}

static ZxMathVec3 v3_args(zx_value args) {
  zx_value first = u_at(args, 0);
  double type = zxv_value_type(first);
  if (type == ZXV_ARRAY || (type > ZXV_OBJECT && zxv_is_array(first))) {
    if (zxv_length(first) < 3) {
      zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
    }
    return zx_vec3((float)u_at_number(first, 0), (float)u_at_number(first, 1),
                   (float)u_at_number(first, 2));
  }
  if (type == ZXV_OBJECT || (type > ZXV_OBJECT && u_is_object(first))) {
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

static zx_value v3_text(zx_value v) {
  return vector_text(v, 3);
}

static zx_value v3_slerp(zx_value self, ZxMathVec3 a, ZxMathVec3 b, float alpha) {
  float dot = vector_float_dot(a, b);
  if (fabs(dot) > 0.9995) {
    return v3_store(self, zx_vec3((float)a.x + ((float)b.x - (float)a.x) * alpha,
                                  (float)a.y + ((float)b.y - (float)a.y) * alpha,
                                  (float)a.z + ((float)b.z - (float)a.z) * alpha));
  }
  float theta = (float)acos(dot) * alpha;
  float tx = (float)b.x - (float)a.x * dot, ty = (float)b.y - (float)a.y * dot,
        tz = (float)b.z - (float)a.z * dot;
  float squared = tx * tx + ty * ty + tz * tz;
  float factor =
      (float)sin(theta) * (squared < 0.0001f ? 1.0f : 1.0f / (float)sqrt(squared));
  float c = cos(theta);
  v3_store(self, zx_vec3((float)a.x * c + tx * factor, (float)a.y * c + ty * factor,
                         (float)a.z * c + tz * factor));
  return zxv_method0(self, "nor");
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
  V3_OPPOSITE,
  V3_ROTATE,
  V3_ROTATE_RAD,
  V3_SPHERICAL,
  V3_SLERP
};

static zx_value v3_new_value(ZxMathVec3 value);

static zx_value v3_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == V3_SET) {
    return v3_store(self, v3_args(args));
  }
  ZxMathVec3 a = v3_coords(self), b = v3_args(args);
  float length2 = vector_float_dot(a, a);
  switch (op) {
  case V3_SLERP:
    return v3_slerp(self, a, b, u_at_number(args, 1));
  case V3_SPHERICAL: {
    float polar = gdx_sin(b.y, 0, 0);
    return v3_store(self, zx_vec3(gdx_sin(b.x, 0, 1) * polar,
                                  gdx_sin(b.x, 0, 0) * polar, gdx_sin(b.y, 0, 1)));
  }
  case V3_ROTATE:
  case V3_ROTATE_RAD: {
    int scalar = zxv_is_number(first);
    float angle = u_at_number(args, scalar ? 0 : 1);
    if (angle == 0) {
      return self;
    }
    ZxMathVec3 axis = scalar ? vector_static_args(args, 3, 1) : b;
    ZxQuatf q = quat_rotation((ZxQuatf){axis.x, axis.y, axis.z, 0},
                              op == V3_ROTATE ? angle * (GDX_PI / 180) : angle);
    ZxMat3f m = zx_quatf_matrix(q);
    return v3_store(self, zx_vec3(zx_mat3f_component(m, 0, a.x, a.y, a.z),
                                  zx_mat3f_component(m, 1, a.x, a.y, a.z),
                                  zx_mat3f_component(m, 2, a.x, a.y, a.z)));
  }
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
    return v3_store(self, vector_float_unit(a));
  case V3_LENGTH:
    return zxv_number((float)sqrt(length2));
  case V3_SQUARED:
    return zxv_number(length2);
  case V3_DISTANCE:
  case V3_DISTANCE2: {
    ZxMathVec3 delta = zx_vec3_sub(a, b);
    delta = zx_vec3((float)delta.x, (float)delta.y, (float)delta.z);
    float squared = vector_float_dot(delta, delta);
    return zxv_number(op == V3_DISTANCE ? (float)sqrt(squared) : squared);
  }
  case V3_DOT:
    return zxv_number((float)vector_float_dot(a, b));
  case V3_CROSS:
    return v3_store(self, vector_float_cross(a, b));
  case V3_ZERO:
    return v3_store(self, zx_vec3(0, 0, 0));
  case V3_LERP:
  case V3_INTERPOLATE: {
    float t = u_at_number(args, 1);
    if (op == V3_INTERPOLATE) {
      t = u_value_number(zxv_method3(u_at(args, 2), "apply", zxv_number(0),
                                     zxv_number(1), zxv_number(t)));
    }
    ZxMathVec3 way =
        zx_vec3((float)(b.x - a.x), (float)(b.y - a.y), (float)(b.z - a.z));
    return v3_store(self, vector_float_step(a, way, t));
  }
  case V3_MUL_ADD: {
    zx_value second = u_at(args, 1);
    if (!u_is_object(second)) {
      return v3_store(self, vector_float_step(a, b, u_at_number(args, 1)));
    }
    ZxMathVec3 c = v3_coords(second);
    return v3_store(self, zx_vec3(a.x + (float)(b.x * c.x), a.y + (float)(b.y * c.y),
                                  a.z + (float)(b.z * c.z)));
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
    ZxMathVec3 cross = vector_float_cross(a, b);
    float dot = (float)vector_float_dot(a, b);
    int matches = op == V3_PERPENDICULAR ? fabs(dot) <= epsilon
                                         : vector_float_dot(cross, cross) <= epsilon;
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

static zx_value v3_methods(void) {
  static zx_value methods;
  static const char *const names[] = {"set",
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
                                      "hasOppositeDirection",
                                      "rotate",
                                      "rotateRad",
                                      "setFromSpherical",
                                      "slerp"};
  static const char *const transforms[] = {"mul",         "traMul", "rot",   "unrotate",
                                           "untransform", "prj",    "mul4x3"};
  if (!gdx_new_methods(&methods)) {
    return methods;
  }
  vector_share(methods, 3);
  for (int i = 0; i <= GDX_MUL43; ++i) {
    gdx_share(methods, transforms[i], gdx_matrix_vector, 3, i);
  }
  for (int i = 0; i <= V3_SLERP; i++) {
    gdx_share(methods, names[i], v3_method, i, 0);
  }
  return methods;
}

static zx_value v3_new_value(ZxMathVec3 value) {
  zx_value self =
      zxv_record("x", zxv_number((float)value.x), "y", zxv_number((float)value.y), "z",
                 zxv_number((float)value.z));
  zxv_set_prototype(self, v3_methods());
  return self;
}

#define GDX_VECTOR3_TYPE                                                               \
  "export interface Vector3 { setToRandomDirection(): Vector3; toString(): string; "   \
  "fromString(text: string): "                                                         \
  "Vector3; "                                                                          \
  "rotate(axis: Vector3, degrees: number): Vector3; rotate(degrees: number, x: "       \
  "number, y: number, z: number): Vector3; "                                           \
  "rotateRad(axis: Vector3, radians: number): Vector3; rotateRad(radians: number, "    \
  "x: number, y: number, z: number): Vector3; "                                        \
  "setFromSpherical(azimuthalAngle: number, polarAngle: number): Vector3; "            \
  "slerp(target: Vector3, alpha: number): Vector3; "                                   \
  "idt(other: Vector3 | null): boolean; equals(other: "                                \
  "unknown): boolean; hashCode(): number; x: number; y: number; z: number; "           \
  "set(value: "                                                                        \
  "Vector3 | {x: number; y: number} | number[] | number, y?: number, z?: number): "    \
  "Vector3; cpy(): "                                                                   \
  "Vector3; add(value: Vector3 | number, y?: number, z?: number): Vector3; "           \
  "sub(value: Vector3 | number, y?: number, z?: number): Vector3; scl(value: "         \
  "Vector3 | number, y?: number, z?: number): Vector3; nor(): Vector3; len(): "        \
  "number; len2(): number; dst(value: Vector3 | number, y?: number, z?: "              \
  "number): number; dst2(value: Vector3 | number, y?: number, z?: number): "           \
  "number; dot(value: Vector3 | number, y?: number, z?: number): number; "             \
  "crs(value: Vector3 | number, y?: number, z?: number): Vector3; setZero(): "         \
  "Vector3; lerp(target: Vector3, alpha: number): Vector3; interpolate(target: "       \
  "Vector3, alpha: number, interpolation: { apply(start: number, end: number, "        \
  "alpha: number): number }): "                                                        \
  "Vector3; mulAdd(value: "                                                            \
  "Vector3, multiplier: Vector3 | number): Vector3; limit(length: number): "           \
  "Vector3; limit2(lengthSquared: number): Vector3; clamp(min: number, max: "          \
  "number): Vector3; setLength(length: number): Vector3; "                             \
  "setLength2(lengthSquared: number): Vector3; isUnit(margin?: number): "              \
  "boolean; isZero(margin?: number): boolean; epsilonEquals( value: Vector3 | "        \
  "number | null, yOrEpsilon?: number, z?: number, epsilon?: number ): boolean; "      \
  "isOnLine(other: Vector3, epsilon?: number): boolean; isCollinear(other: "           \
  "Vector3, epsilon?: number): boolean; isCollinearOpposite(other: Vector3, "          \
  "epsilon?: number): boolean; isPerpendicular(other: Vector3, epsilon?: "             \
  "number): boolean; hasSameDirection(other: Vector3): boolean; "                      \
  "hasOppositeDirection(other: Vector3): boolean; mul(rotation: {x:number; "           \
  "y:number; z:number; w:number}): Vector3; mul(matrix: {val: number[]}): "            \
  "Vector3; traMul(matrix: {val: number[]}): Vector3; rot(matrix: {val: "              \
  "number[]}): Vector3; "                                                              \
  "unrotate(matrix: {val: number[]}): Vector3; untransform(matrix: {val: "             \
  "number[]}): Vector3; "                                                              \
  "prj(matrix: {val: number[]}): Vector3; mul4x3(matrix: number[]): Vector3; }\n"

#endif
