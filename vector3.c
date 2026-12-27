#include "vector_values.h"
#include "matrix_values.h"
#include "axis_rotation.h"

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
    return v3_store(self, zx_vec3_scale(a, 1.0f / (float)sqrt(length2)));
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
                         "hasOppositeDirection",
                         "rotate",
                         "rotateRad",
                         "setFromSpherical",
                         "slerp"};
  zx_value self = v3_store(vector_fields(3), value);
  u_set(self, "[[java:com.badlogic.gdx.math.Vector3]]", zxv_boolean(1));
  const char *transforms[] = {"mul",         "traMul", "rot",   "unrotate",
                              "untransform", "prj",    "mul4x3"};
  for (int i = 0; i <= GDX_MUL43; ++i) {
    u_set(self, transforms[i], u_bind(gdx_matrix_vector, self, 3, i));
  }
  for (int i = 0; i <= V3_SLERP; i++) {
    u_set(self, names[i], u_bind(v3_method, self, i, 0));
  }
  return self;
}

static zx_value new_vector3(zx_value context, zx_value args) {
  return v3_new_value(v3_args(args));
}

#include "vector4.h"
#include "collision.h"
#include "bounding_box.h"
#include "plane.h"
#include "oriented_box.h"
#include "frustum.h"

static void zx_module_init(void) {
  zxv_type_source(
      "export interface Vector4 { setToRandomDirection(): Vector4; x: number; y: "
      "number; z: number; w: number; "
      "toString(): string; fromString(text: string): Vector4; cpy(): Vector4; "
      "setZero(): Vector4; "
      "idt(other: Vector4): boolean; equals(other: unknown): boolean; hashCode(): "
      "number; "
      "set(value: Vector4 | number[]): Vector4; "
      "set(value: {x:number; y:number}, z: number, w: number): Vector4; "
      "set(value: Vector3, w: number): Vector4; "
      "set(x: number, y: number, z: number, w: number): Vector4; "
      "add(v: Vector4 | number): Vector4; add(x: number, y: number, z: number, w: "
      "number): Vector4; "
      "sub(v: Vector4 | number): Vector4; sub(x: number, y: number, z: number, w: "
      "number): Vector4; "
      "scl(v: Vector4 | number): Vector4; scl(x: number, y: number, z: number, w: "
      "number): Vector4; "
      "mulAdd(v: Vector4, scale: Vector4 | number): Vector4; lerp(target: Vector4, "
      "alpha: number): Vector4; "
      "interpolate(target: Vector4, alpha: number, interpolator: "
      "{apply(alpha:number):number}): Vector4; "
      "len(): number; len2(): number; nor(): Vector4; clamp(min: number, max: number): "
      "Vector4; "
      "limit(value: number): Vector4; limit2(value: number): Vector4; setLength(value: "
      "number): Vector4; setLength2(value: number): Vector4; "
      "isUnit(margin?: number): boolean; isZero(margin?: number): boolean; "
      "hasSameDirection(other: Vector4): boolean; hasOppositeDirection(other: "
      "Vector4): boolean; "
      "epsilonEquals(other: Vector4 | null, epsilon?: number): boolean; "
      "epsilonEquals(x: number, y: number, z: number, w: number, epsilon?: number): "
      "boolean; "
      "dst(v: Vector4): number; dst(x: number, y: number, z: number, w: number): "
      "number; "
      "dst2(v: Vector4): number; dst2(x: number, y: number, z: number, w: number): "
      "number; "
      "dot(v: Vector4): number; dot(x: number, y: number, z: number, w: number): "
      "number; "
      "isOnLine(other: Vector4, epsilon?: number): boolean; "
      "isCollinear(other: Vector4, epsilon?: number): boolean; "
      "isCollinearOpposite(other: Vector4, epsilon?: number): boolean; "
      "isPerpendicular(other: Vector4, epsilon?: number): boolean; "
      "}\n"
      "export declare const Vector4: { new (): Vector4; "
      "new (value: Vector4 | number[]): Vector4; "
      "new (value: {x:number; y:number}, z: number, w: number): Vector4; "
      "new (value: Vector3, w: number): Vector4; "
      "new (x: number, y: number, z: number, w: number): Vector4; "
      "readonly X: Vector4; readonly Y: Vector4; readonly Z: Vector4; readonly W: "
      "Vector4; readonly Zero: Vector4; readonly One: Vector4; "
      "len(x: number, y: number, z: number, w: number): number; len2(x: number, y: "
      "number, z: number, w: number): number; "
      "dot(x1: number, y1: number, z1: number, w1: number, x2: number, y2: number, z2: "
      "number, w2: number): number; "
      "dst(x1: number, y1: number, z1: number, w1: number, x2: number, y2: number, z2: "
      "number, w2: number): number; "
      "dst2(x1: number, y1: number, z1: number, w1: number, x2: number, y2: number, "
      "z2: number, w2: number): number; "
      "};\n",
      "export interface OrientedBoundingBox { readonly transform: "
      "{val:number[]}; "
      "getVertices():Vector3[]; getBounds():BoundingBox; "
      "getTransform():{val:number[]}; "
      "setBounds(bounds:BoundingBox):void; "
      "setTransform(transform:{val:number[]}):void; "
      "set(bounds:BoundingBox, "
      "transform:{val:number[]}):OrientedBoundingBox; "
      "mul(transform:{val:number[]}):void; contains(value:Vector3 | "
      "BoundingBox | OrientedBoundingBox):boolean; "
      "intersects(box: BoundingBox | OrientedBoundingBox):boolean; "
      "getCorner000(out:Vector3):Vector3; getCorner001(out:Vector3):Vector3; "
      "getCorner010(out:Vector3):Vector3; getCorner011(out:Vector3):Vector3; "
      "getCorner100(out:Vector3):Vector3; getCorner101(out:Vector3):Vector3; "
      "getCorner110(out:Vector3):Vector3; getCorner111(out:Vector3):Vector3; }\n"
      "export declare const OrientedBoundingBox: {new (): OrientedBoundingBox; new "
      "(bounds:BoundingBox, "
      "transform?:{val:number[]}):OrientedBoundingBox};\n"
      "export interface Frustum { readonly planes: Plane[]; readonly planePoints: "
      "Vector3[]; "
      "update(inverseProjectionView: {val:number[]}): void; "
      "pointInFrustum(point: Vector3): boolean; "
      "pointInFrustum(x:number,y:number,z:number): boolean; "
      "sphereInFrustum(center: Vector3,radius:number): boolean; "
      "sphereInFrustum(x:number,y:number,z:number,radius:number): boolean; "
      "sphereInFrustumWithoutNearFar(center:Vector3,radius:number):boolean; "
      "sphereInFrustumWithoutNearFar(x:number,y:number,z:number,radius:number):boolean;"
      " "
      "boundsInFrustum(box:BoundingBox | OrientedBoundingBox):boolean; "
      "boundsInFrustum(center:Vector3,dimensions:Vector3):boolean; "
      "boundsInFrustum(x:number,y:number,z:number,halfWidth:number,halfHeight:number,"
      "halfDepth:number):boolean; }\n"
      "export declare const Frustum: {new ():Frustum};\n"
      "export interface PlaneSideValue { name(): string; ordinal(): number; "
      "equals(other: unknown): boolean; toString(): string; }\n"
      "export interface Plane { toString(): string; readonly normal: Vector3; d: "
      "number; getNormal(): "
      "Vector3; getD(): number; distance(point: Vector3): number; "
      "isFrontFacing(direction: Vector3): boolean; testPoint(point: Vector3): "
      "PlaneSideValue; testPoint(x: number,y: number,z: number): PlaneSideValue; "
      "set(other: Plane): void; set(point: Vector3, normal: Vector3): void; set(a: "
      "Vector3,b: Vector3,c: Vector3): void; set(nx: number,ny: number,nz: number,d: "
      "number): void; set(x: number,y: number,z: number,nx: number,ny: number,nz: "
      "number): void; }\n"
      "export declare const Plane: { new (): Plane; new (normal: Vector3, value: "
      "Vector3 | number): Plane; new (a: Vector3,b: Vector3,c: Vector3): Plane };\n",
      "export interface Sphere { readonly center: Vector3; radius: number; "
      "overlaps(other: Sphere): boolean; volume(): number; surfaceArea(): number; "
      "equals(other: unknown): boolean; hashCode(): number; }\n"
      "export declare const Sphere: { new (center: Vector3, radius: number): Sphere "
      "};\n"
      "export interface Segment { readonly a: Vector3; readonly b: Vector3; len(): "
      "number; len2(): number; equals(other: unknown): boolean; hashCode(): number; }\n"
      "export declare const Segment: { new (a: Vector3, b: Vector3): Segment; new (ax: "
      "number, ay: number, az: number, bx: number, by: number, bz: number): Segment "
      "};\n"
      "export interface Ray { toString(): string; mul(matrix: {val: number[]}): Ray; "
      "readonly origin: "
      "Vector3; readonly direction: Vector3; "
      "cpy(): Ray; getEndPoint(out: Vector3, distance: number): Vector3; set(ray: "
      "Ray): Ray; set(origin: Vector3, direction: Vector3): Ray; set(x: number, y: "
      "number, z: number, dx: number, dy: number, dz: number): Ray; equals(other: "
      "unknown): boolean; hashCode(): number; }\n"
      "export declare const Ray: { new (): Ray; new (origin: Vector3, direction: "
      "Vector3): Ray };\n",
      "export interface BoundingBox { toString(): string; readonly min: Vector3; "
      "readonly max: Vector3; "
      "set(box: BoundingBox): BoundingBox; set(min: Vector3,max: Vector3): "
      "BoundingBox; set(points: Vector3[]): BoundingBox; "
      "mul(matrix: {val: number[]}): BoundingBox; ext(box: BoundingBox, matrix?: {val: "
      "number[]}): BoundingBox; ext(point: Vector3, radius?: number): "
      "BoundingBox; ext(x: number,y: number,z: number): BoundingBox; "
      "inf(): BoundingBox; clr(): BoundingBox; update(): void; isValid(): boolean; "
      "contains(value: Vector3 | BoundingBox): boolean; intersects(box: BoundingBox): "
      "boolean; "
      "getCenterX(): number; getCenterY(): number; getCenterZ(): number; getWidth(): "
      "number; getHeight(): number; getDepth(): number; "
      "getMin(out: Vector3): Vector3; getMax(out: Vector3): Vector3; getCenter(out: "
      "Vector3): Vector3; getDimensions(out: Vector3): Vector3; "
      "getCorner000(out: Vector3): Vector3; getCorner001(out: Vector3): Vector3; "
      "getCorner010(out: Vector3): Vector3; getCorner011(out: Vector3): Vector3; "
      "getCorner100(out: Vector3): Vector3; getCorner101(out: Vector3): Vector3; "
      "getCorner110(out: Vector3): Vector3; getCorner111(out: Vector3): Vector3; }\n"
      "export declare const BoundingBox: { new (): BoundingBox; new (box: "
      "BoundingBox): BoundingBox; new (min: Vector3,max: Vector3): BoundingBox };\n",
      "export interface Vector3 { setToRandomDirection(): Vector3; toString(): string; "
      "fromString(text: string): "
      "Vector3; "
      "rotate(axis: Vector3, degrees: number): Vector3; rotate(degrees: number, x: "
      "number, y: number, z: number): Vector3; "
      "rotateRad(axis: Vector3, radians: number): Vector3; rotateRad(radians: number, "
      "x: number, y: number, z: number): Vector3; "
      "setFromSpherical(azimuthalAngle: number, polarAngle: number): Vector3; "
      "slerp(target: Vector3, alpha: number): Vector3; "
      "idt(other: Vector3 | null): boolean; equals(other: "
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
      "hasOppositeDirection(other: Vector3): boolean; mul(rotation: {x:number; "
      "y:number; z:number; w:number}): Vector3; mul(matrix: {val: number[]}): "
      "Vector3; traMul(matrix: {val: number[]}): Vector3; rot(matrix: {val: "
      "number[]}): Vector3; "
      "unrotate(matrix: {val: number[]}): Vector3; untransform(matrix: {val: "
      "number[]}): Vector3; "
      "prj(matrix: {val: number[]}): Vector3; mul4x3(matrix: number[]): Vector3; }\n"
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
  zxv_export("Vector4", v4_constructor());
  zxv_export("OrientedBoundingBox", zxv_bind(oriented_new, zxv_undefined()));
  zxv_export("Frustum", zxv_bind(frustum_new, zxv_undefined()));
  zxv_export("Plane", zxv_bind(plane_new, zxv_undefined()));
  zxv_export("Sphere", zxv_bind(collision_new, zxv_number(GDX_SPHERE)));
  zxv_export("Segment", zxv_bind(collision_new, zxv_number(GDX_SEGMENT)));
  zxv_export("Ray", zxv_bind(collision_new, zxv_number(GDX_RAY)));
  zxv_export("BoundingBox", zxv_bind(bounds_new, zxv_undefined()));
}
