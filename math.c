#include "value.h"
#include "type_registry.h"
#include <float.h>

#include "angles.h"
#include "random_xs128.h"

static double gdx_atan(double value, int degrees, int finite) {
  double n = fabs(value);
  if (finite && n > DBL_MAX) {
    n = DBL_MAX;
  }
  double c = (n - 1) / (n + 1), c2 = c * c, c3 = c * c2, c5 = c3 * c2, c7 = c5 * c2,
         c9 = c7 * c2, c11 = c9 * c2;
  double sign = isnan(value) ? NAN : value > 0 ? 1 : value < 0 ? -1 : value;
  double result = degrees
                      ? 45 + (57.2944766070562 * c - 19.05792099799635 * c3 +
                              11.089223410359068 * c5 - 6.6711120475953765 * c7 +
                              3.016813013351768 * c9 - .6715752908287405 * c11)
                      : M_PI * .25 + (.99997726 * c - .33262347 * c3 + .19354346 * c5 -
                                      .11643287 * c7 + .05265332 * c9 - .0117212 * c11);
  return degrees  ? sign * result
         : finite ? sign * (float)result
                  : (float)(sign * result);
}

static float gdx_atan2(float y, float x, int degrees, int positive) {
  float n = y / x;
  if (isnan(n)) {
    n = y == x ? 1 : -1;
  } else if (isinf(n)) {
    x = 0;
  }
  if (!degrees) {
    if (x > 0) {
      return (float)gdx_atan(n, 0, 0);
    }
    if (x < 0) {
      return (float)gdx_atan(n, 0, 0) + (y >= 0 ? GDX_PI : -GDX_PI);
    }
    return y > 0 ? x + GDX_PI / 2 : y < 0 ? x - GDX_PI / 2 : x + y;
  }
  double angle = gdx_atan(n, 1, 0);
  if (x > 0) {
    return (float)(angle + (positive && y < 0 ? 360 : 0));
  }
  if (x < 0) {
    return (float)(angle + (positive || y >= 0 ? 180 : -180));
  }
  return y > 0 ? x + 90 : y < 0 ? x + (positive ? 270 : -90) : x + y;
}

enum {
  M_SIN,
  M_COS,
  M_SIN_DEG,
  M_COS_DEG,
  M_TAN,
  M_TAN_DEG,
  M_ATAN_UNCHECKED,
  M_ATAN_UNCHECKED_DEG,
  M_ATAN,
  M_ATAN_DEG,
  M_ATAN2,
  M_ATAN2_DEG,
  M_ATAN2_360,
  M_ASIN,
  M_ACOS,
  M_ASIN_DEG,
  M_ACOS_DEG,
  M_NEXT_POWER,
  M_POWER,
  M_CLAMP,
  M_LERP,
  M_NORM,
  M_MAP,
  M_ANGLE,
  M_ANGLE_DEG,
  M_FLOOR,
  M_FLOOR_POS,
  M_CEIL,
  M_CEIL_POS,
  M_ROUND,
  M_ROUND_POS,
  M_ZERO,
  M_EQUAL,
  M_LOG,
  M_LOG2
};

static zx_value math_method(zx_value context, zx_value args) {
  int op = zxv_as_number(context);
  double da = u_at_number(args, 0), db = u_at_number(args, 1),
         dc = u_at_number(args, 2);
  float a = da, b = db, c = dc, value = 0;
  switch (op) {
  case M_SIN:
  case M_COS:
  case M_SIN_DEG:
  case M_COS_DEG:
    value = gdx_sin(a, op >= M_SIN_DEG, op == M_COS || op == M_COS_DEG);
    break;
  case M_TAN:
  case M_TAN_DEG: {
    a = op == M_TAN ? a / GDX_PI : a * (1.0f / 180.0f);
    a += .5f;
    a -= (float)floor(a);
    a -= .5f;
    a *= GDX_PI;
    float x2 = a * a, x4 = x2 * x2;
    value = a * (.0010582010582010583f * x4 - .1111111111111111f * x2 + 1) /
            (.015873015873015872f * x4 - .4444444444444444f * x2 + 1);
    break;
  }
  case M_ATAN_UNCHECKED:
    return zxv_number(gdx_atan(da, 0, 0));
  case M_ATAN_UNCHECKED_DEG:
    return zxv_number(gdx_atan(da, 1, 0));
  case M_ATAN:
  case M_ATAN_DEG:
    value = (float)gdx_atan(a, op == M_ATAN_DEG, 1);
    break;
  case M_ATAN2:
  case M_ATAN2_DEG:
  case M_ATAN2_360:
    value = gdx_atan2(a, b, op != M_ATAN2, op == M_ATAN2_360);
    break;
  case M_ASIN:
  case M_ACOS:
  case M_ASIN_DEG:
  case M_ACOS_DEG: {
    float a2 = a * a, a3 = a * a2;
    if (op == M_ASIN || op == M_ACOS) {
      float p = a >= 0 ? 1.5707288f - .2121144f * a + .0742610f * a2 - .0187293f * a3
                       : 1.5707288f + .2121144f * a + .0742610f * a2 + .0187293f * a3;
      float root = (float)sqrt(a >= 0 ? 1 - a : 1 + a);
      value = op == M_ACOS ? (a >= 0 ? root * p : GDX_PI - root * p)
                           : (a >= 0 ? GDX_PI / 2 - root * p : -GDX_PI / 2 + root * p);
    } else if (op == M_ASIN_DEG) {
      float p = a >= 0 ? 89.99613099964837f - 12.153259893949748f * a +
                             4.2548418824210055f * a2 - 1.0731098432343729f * a3
                       : 89.99613099964837f + 12.153259893949748f * a +
                             4.2548418824210055f * a2 + 1.0731098432343729f * a3;
      value = a >= 0 ? 90 - (float)sqrt(1 - a) * p : (float)sqrt(1 + a) * p - 90;
    } else {
      float p = a >= 0 ? 89.99613099964837f - 12.153259533621753f * a +
                             4.254842010910525f * a2 - 1.0731098035209208f * a3
                       : 89.99613099964837f + 12.153259533621753f * a +
                             4.254842010910525f * a2 + 1.0731098035209208f * a3;
      value = a >= 0 ? (float)sqrt(1 - a) * p : 180 - (float)sqrt(1 + a) * p;
    }
    break;
  }
  case M_NEXT_POWER: {
    int32_t number = gdx_to_int(da);
    if (number == 0) {
      return zxv_number(1);
    }
    number = gdx_i32((uint32_t)number - 1);
    number |= number >> 1;
    number |= number >> 2;
    number |= number >> 4;
    number |= number >> 8;
    number |= number >> 16;
    return zxv_number(gdx_i32((uint32_t)number + 1));
  }
  case M_POWER: {
    uint32_t v = (uint32_t)gdx_to_int(da);
    return zxv_boolean(v != 0 && (v & (v - 1)) == 0);
  }
  case M_CLAMP:
    return zxv_number(da < db ? db : da > dc ? dc : da);
  case M_LERP:
    value = a + (b - a) * c;
    break;
  case M_NORM:
    value = (c - a) / (b - a);
    break;
  case M_MAP:
    value = (float)u_at_number(args, 2) +
            ((float)u_at_number(args, 4) - a) *
                ((float)u_at_number(args, 3) - (float)u_at_number(args, 2)) / (b - a);
    break;
  case M_ANGLE:
  case M_ANGLE_DEG: {
    float full = op == M_ANGLE ? 2 * GDX_PI : 360, half = full / 2;
    float delta = (float)fmod((float)fmod(b - a, full) + full + half, full) - half;
    value = (float)fmod((float)fmod(a + delta * c, full) + full, full);
    break;
  }
  case M_FLOOR:
    return zxv_number(gdx_i32((uint32_t)gdx_to_int((double)a + 16384) - 16384));
  case M_FLOOR_POS:
    return zxv_number(gdx_to_int(a));
  case M_CEIL:
    return zxv_number(gdx_i32(16384 - (uint32_t)gdx_to_int(16384.0 - (double)a)));
  case M_CEIL_POS:
    return zxv_number(gdx_to_int((double)a + .9999999));
  case M_ROUND:
    return zxv_number(gdx_i32((uint32_t)gdx_to_int((double)a + 16384.5) - 16384));
  case M_ROUND_POS:
    return zxv_number(gdx_to_int((float)(a + .5f)));
  case M_ZERO:
    return zxv_boolean(fabs(a) <= (u_is_undefined(u_at(args, 1)) ? .000001f : b));
  case M_EQUAL:
    return zxv_boolean(fabs((float)(a - b)) <=
                       (u_is_undefined(u_at(args, 2)) ? .000001f : c));
  case M_LOG:
    value = (float)(log(b) / log(a));
    break;
  case M_LOG2:
    value = (float)(log(a) / log(2));
    break;
  }
  return zxv_number(value);
}

#include "interpolation.h"
#include "counters.h"
#include "performance.h"
#include "distribution.h"
#include "affine.h"
#include "matrix3.h"
#include "quaternion.h"
#include "matrix4.h"
#include "contract_enum.h"

static void zx_module_init(void) {
  zxv_type_source(
      "export interface PlaneSide { name(): string; ordinal(): number; equals(other: "
      "unknown): boolean; compareTo(other: PlaneSide): number; toString(): string; }\n"
      "export declare const PlaneSide: { readonly OnPlane: PlaneSide; readonly Back: "
      "PlaneSide; readonly Front: PlaneSide; values(): PlaneSide[]; valueOf(name: "
      "string | null): PlaneSide; };\n"
      "export interface MatrixPoint3 { x: number; y: number; z: number; }\n"
      "export interface Quaternion extends MatrixPoint3 { w: number; toString(): "
      "string; "
      "set(other: Quaternion): Quaternion; "
      "set(x: number, y: number, z: number, w: number): Quaternion; "
      "set(axis: MatrixPoint3, angle: number): Quaternion; "
      "mul(other: Quaternion | number): Quaternion; "
      "mul(x: number, y: number, z: number, w: number): Quaternion; "
      "mulLeft(other: Quaternion): Quaternion; "
      "mulLeft(x: number, y: number, z: number, w: number): Quaternion; "
      "add(other: Quaternion): Quaternion; "
      "add(x: number, y: number, z: number, w: number): Quaternion; "
      "setFromAxis(axis: MatrixPoint3, angle: number): Quaternion; "
      "setFromAxis(x: number, y: number, z: number, angle: number): Quaternion; "
      "setFromAxisRad(axis: MatrixPoint3, angle: number): Quaternion; "
      "setFromAxisRad(x: number, y: number, z: number, angle: number): Quaternion; "
      "setFromCross(a: MatrixPoint3, b: MatrixPoint3): Quaternion; "
      "setFromCross(x: number, y: number, z: number, x2: number, y2: number, z2: "
      "number): Quaternion; "
      "exp(alpha: number): Quaternion; slerp(end: Quaternion, alpha: number): "
      "Quaternion; "
      "slerp(values: Quaternion[], weights?: number[]): Quaternion; "
      "getSwingTwist(axis: MatrixPoint3, swing: Quaternion, twist: Quaternion): void; "
      "getSwingTwist(x: number, y: number, z: number, swing: Quaternion, twist: "
      "Quaternion): void; "
      "getAngleAround(axis: MatrixPoint3): number; getAngleAround(x: number, y: "
      "number, z: number): number; "
      "getAngleAroundRad(axis: MatrixPoint3): number; getAngleAroundRad(x: number, y: "
      "number, z: number): number; "
      "setFromMatrix(matrix: Matrix3 | Matrix4): Quaternion; "
      "setFromMatrix(normalizeAxes: boolean, matrix: Matrix3 | Matrix4): Quaternion; "
      "setFromAxes(xx:number,xy:number,xz:number,yx:number,yy:number,yz:number,zx:"
      "number,zy:number,zz:number): Quaternion; "
      "setFromAxes(normalizeAxes:boolean,xx:number,xy:number,xz:number,yx:number,yy:"
      "number,yz:number,zx:number,zy:number,zz:number): Quaternion; "
      "setEulerAngles(yaw: number, pitch: number, roll: number): Quaternion; "
      "setEulerAnglesRad(yaw: number, pitch: number, roll: number): Quaternion; "
      "cpy(): Quaternion; idt(): Quaternion; nor(): Quaternion; conjugate(): "
      "Quaternion; "
      "isIdentity(tolerance?: number): boolean; equals(other: unknown): boolean; "
      "hashCode(): number; "
      "toMatrix(matrix: number[]): void; transform<T extends MatrixPoint3>(v: T): T; "
      "len(): number; len2(): number; dot(other: Quaternion): number; dot(x: number, "
      "y: number, z: number, w: number): number; "
      "getGimbalPole(): number; getAngle(): number; getAngleRad(): number; "
      "getYaw(): number; getYawRad(): number; getPitch(): number; getPitchRad(): "
      "number; "
      "getRoll(): number; getRollRad(): number; getAxisAngle(axis: MatrixPoint3): "
      "number; getAxisAngleRad(axis: MatrixPoint3): number; }\n"
      "export declare const Quaternion: { new (other?: Quaternion): Quaternion; "
      "new (x: number, y: number, z: number, w: number): Quaternion; new (axis: "
      "MatrixPoint3, angle: number): Quaternion; "
      "len(x: number, y: number, z: number, w: number): number; len2(x: number, y: "
      "number, z: number, w: number): number; "
      "dot(x: number, y: number, z: number, w: number, bx: number, by: number, bz: "
      "number, bw: number): number; };\n"
      "export interface Matrix4 { readonly val: number[]; getValues(): number[]; "
      "set(other: Matrix4 | Matrix3 | Affine2 | Quaternion | number[]): Matrix4; "
      "set(position: MatrixPoint3, orientation: Quaternion, scale?: MatrixPoint3): "
      "Matrix4; "
      "set(x: number, y: number, z: number, w: number): Matrix4; "
      "set(tx: number, ty: number, tz: number, x: number, y: number, z: number, w: "
      "number): Matrix4; "
      "set(tx: number, ty: number, tz: number, x: number, y: number, z: number, w: "
      "number, sx: number, sy: number, sz: number): Matrix4; "
      "set(x: MatrixPoint3, y: MatrixPoint3, z: MatrixPoint3, position: MatrixPoint3): "
      "Matrix4; "
      "setAsAffine(other: Matrix4 | Affine2): Matrix4; cpy(): Matrix4; idt(): Matrix4; "
      "tra(): Matrix4; "
      "trn(v: MatrixPoint3): Matrix4; trn(x: number, y: number, z: number): Matrix4; "
      "setTranslation(v: MatrixPoint3): Matrix4; setTranslation(x: number, y: number, "
      "z: number): Matrix4; "
      "setToTranslation(v: MatrixPoint3): Matrix4; setToTranslation(x: number, y: "
      "number, z: number): Matrix4; "
      "setToScaling(v: MatrixPoint3): Matrix4; setToScaling(x: number, y: number, z: "
      "number): Matrix4; "
      "setToTranslationAndScaling(t: MatrixPoint3, s: MatrixPoint3): Matrix4; "
      "setToTranslationAndScaling(x: number, y: number, z: number, sx: number, sy: "
      "number, sz: number): Matrix4; "
      "scl(v: MatrixPoint3 | number): Matrix4; "
      "scl(x: number, y: number, z: number): Matrix4; "
      "translate(v: MatrixPoint3): Matrix4; "
      "translate(x: number, y: number, z: number): Matrix4; "
      "scale(x: number, y: number, z: number): Matrix4; "
      "lerp(other: Matrix4, t: number): Matrix4; "
      "setToLookAt(direction: MatrixPoint3, up: MatrixPoint3): Matrix4; "
      "setToLookAt(position: MatrixPoint3, target: MatrixPoint3, up: MatrixPoint3): "
      "Matrix4; "
      "setToWorld(position: MatrixPoint3, forward: MatrixPoint3, up: MatrixPoint3): "
      "Matrix4; "
      "rotateTowardDirection(direction: MatrixPoint3, up: MatrixPoint3): Matrix4; "
      "rotateTowardTarget(target: MatrixPoint3, up: MatrixPoint3): Matrix4; "
      "avg(other: Matrix4, weight: number): Matrix4; "
      "avg(matrices: Matrix4[], weights?: number[]): Matrix4; toString(): string; "
      "det(): number; inv(): Matrix4; mul(other: Matrix4): Matrix4; "
      "mulLeft(other: Matrix4): Matrix4; toNormalMatrix(): Matrix4; "
      "det3x3(): number; "
      "getScale<T extends MatrixPoint3>(out: T): T; "
      "getScaleX(): number; getScaleXSquared(): number; "
      "getScaleY(): number; getScaleYSquared(): number; "
      "getScaleZ(): number; getScaleZSquared(): number; "
      "setToOrtho(left: number, right: number, bottom: number, top: number, near: "
      "number, far: number): Matrix4; "
      "setToProjection(left: number, right: number, bottom: number, top: number, near: "
      "number, far: number): Matrix4; "
      "setToProjection(near: number, far: number, fovy: number, aspect: number): "
      "Matrix4; "
      "setToOrtho2D(x: number, y: number, width: number, height: number): Matrix4; "
      "setToOrtho2D(x: number, y: number, width: number, height: number, near: number, "
      "far: number): Matrix4; "
      "setFromEulerAngles(yaw: number, pitch: number, roll: number): Matrix4; "
      "setToRotation(axis: MatrixPoint3, angle: number | MatrixPoint3): Matrix4; "
      "setToRotation(x: number, y: number, z: number, angle: number): Matrix4; "
      "rotate(axis: MatrixPoint3, angle: number | MatrixPoint3): Matrix4; "
      "rotate(x: number, y: number, z: number, angle: number): Matrix4; "
      "setFromEulerAnglesRad(yaw: number, pitch: number, roll: number): Matrix4; "
      "setToRotationRad(axis: MatrixPoint3, angle: number): Matrix4; "
      "setToRotationRad(x: number, y: number, z: number, angle: number): Matrix4; "
      "rotateRad(axis: MatrixPoint3, angle: number): Matrix4; "
      "rotateRad(x: number, y: number, z: number, angle: number): Matrix4; "
      "rotate(q: Quaternion): Matrix4; "
      "setToRotation(x: number, y: number, z: number, x2: number, y2: number, z2: "
      "number): Matrix4; "
      "getRotation(rotation: Quaternion, normalizeAxes?: boolean): Quaternion; "
      "getTranslation<T extends MatrixPoint3>(v: T): T; hasRotationOrScaling(): "
      "boolean; "
      "extract4x3Matrix(dst: number[]): void; }\n"
      "export declare const Matrix4: { new (other?: Matrix4 | Quaternion | number[]): "
      "Matrix4; "
      "new (position: MatrixPoint3, orientation: Quaternion, scale: MatrixPoint3): "
      "Matrix4; "
      "det(values: number[]): number; inv(values: number[]): boolean; "
      "mul(left: number[], right: number[]): void; "
      "mulVec(matrix: number[], points: number[]): void; "
      "mulVec(matrix: number[], points: number[], offset: number, count: number, "
      "stride: number): void; "
      "prj(matrix: number[], points: number[]): void; "
      "prj(matrix: number[], points: number[], offset: number, count: number, stride: "
      "number): void; "
      "rot(matrix: number[], points: number[]): void; "
      "rot(matrix: number[], points: number[], offset: number, count: number, stride: "
      "number): void; "
      "readonly M00: number; readonly M01: number; readonly M02: number; readonly M03: "
      "number; "
      "readonly M10: number; readonly M11: number; readonly M12: number; readonly M13: "
      "number; "
      "readonly M20: number; readonly M21: number; readonly M22: number; readonly M23: "
      "number; "
      "readonly M30: number; readonly M31: number; readonly M32: number; readonly M33: "
      "number; };\n"
      "export interface Matrix3 { toString(): string; val: number[]; getValues(): "
      "number[]; set(other: "
      "Matrix3 | Matrix4 | Affine2 | number[]): Matrix3; idt(): Matrix3; mul(other: "
      "Matrix3): "
      "Matrix3; mulLeft(other: Matrix3): Matrix3; det(): number; inv(): Matrix3; "
      "transpose(): Matrix3; "
      "getRotation(): number; getRotationRad(): number; getTranslation<T extends "
      "AffinePoint>(v: T): T; getScale<T extends AffinePoint>(v: T): T; "
      "setToTranslation(v: AffinePoint): Matrix3; setToTranslation(x: number,y: "
      "number): Matrix3; translate(v: AffinePoint): Matrix3; translate(x: number,y: "
      "number): Matrix3; trn(v: AffinePoint): Matrix3; trn(x: number,y: number): "
      "Matrix3; "
      "setToScaling(v: AffinePoint): Matrix3; setToScaling(x: number,y: number): "
      "Matrix3; scale(v: AffinePoint): Matrix3; scale(x: number,y: number): Matrix3; "
      "scl(v: AffinePoint | number): Matrix3; "
      "setToRotation(degrees: number): Matrix3; setToRotation(axis: {x: number; y: "
      "number; z: number}, degrees: number): Matrix3; setToRotation(axis: {x: number; "
      "y: number; z: number}, cos: number, sin: number): Matrix3; "
      "setToRotationRad(radians: number): Matrix3; rotate(degrees: number): Matrix3; "
      "rotateRad(radians: number): Matrix3; }\n"
      "export declare const Matrix3: { new (other?: Matrix3 | number[]): Matrix3; "
      "readonly M00: number; readonly M01: number; readonly M02: number; readonly M10: "
      "number; readonly M11: number; readonly M12: number; readonly M20: number; "
      "readonly M21: number; readonly M22: number; };\n",
      "export interface AffinePoint { x: number; y: number; }\n"
      "export interface Affine2 { toString(): string; m00: number; m01: number; m02: "
      "number; m10: number; "
      "m11: number; m12: number; "
      "idt(): Affine2; set(other: Affine2 | Matrix3 | Matrix4): Affine2; "
      "setToProduct(left: "
      "Affine2, right: Affine2): Affine2; mul(other: Affine2): Affine2; preMul(other: "
      "Affine2): Affine2; inv(): Affine2; det(): number; "
      "isIdt(): boolean; isTranslation(): boolean; getTranslation<T extends "
      "AffinePoint>(point: T): T; applyTo(point: AffinePoint): void; "
      "setToTranslation(v: AffinePoint): Affine2; setToTranslation(x: number,y: "
      "number): Affine2; setToScaling(v: AffinePoint): Affine2; setToScaling(x: "
      "number,y: number): Affine2; setToShearing(v: AffinePoint): Affine2; "
      "setToShearing(x: number,y: number): Affine2; "
      "translate(v: AffinePoint): Affine2; translate(x: number,y: number): Affine2; "
      "preTranslate(v: AffinePoint): Affine2; preTranslate(x: number,y: number): "
      "Affine2; "
      "scale(v: AffinePoint): Affine2; scale(x: number,y: number): Affine2; "
      "preScale(v: AffinePoint): Affine2; preScale(x: number,y: number): Affine2; "
      "shear(v: AffinePoint): Affine2; shear(x: number,y: number): Affine2; "
      "preShear(v: AffinePoint): Affine2; preShear(x: number,y: number): Affine2; "
      "setToRotation(degrees: number): Affine2; setToRotation(cos: number,sin: "
      "number): Affine2; setToRotationRad(radians: number): Affine2; "
      "rotate(degrees: number): Affine2; rotateRad(radians: number): Affine2; "
      "preRotate(degrees: number): Affine2; preRotateRad(radians: number): Affine2; "
      "setToTrnScl(trn: AffinePoint,scale: AffinePoint): Affine2; setToTrnScl(x: "
      "number,y: number,sx: number,sy: number): Affine2; "
      "setToTrnRotScl(trn: AffinePoint,degrees: number,scale: AffinePoint): Affine2; "
      "setToTrnRotScl(x: number,y: number,degrees: number,sx: number,sy: number): "
      "Affine2; "
      "setToTrnRotRadScl(trn: AffinePoint,radians: number,scale: AffinePoint): "
      "Affine2; setToTrnRotRadScl(x: number,y: number,radians: number,sx: number,sy: "
      "number): Affine2; }\n"
      "export declare const Affine2: { new (): Affine2; new (other: Affine2): Affine2 "
      "};\n",
      "export interface CumulativeDistribution<T = unknown> { add(value: T, interval?: "
      "number): void; "
      "generate(): void; generateNormalized(): void; generateUniform(): void; "
      "value(probability?: number): T; "
      "size(): number; getInterval(index: number): number; getValue(index: number): T; "
      "setInterval(indexOrValue: number | T, interval: number): void; clear(): void; "
      "}\n"
      "export declare const CumulativeDistribution: {new <T = unknown>(): "
      "CumulativeDistribution<T>};\n"
      "export interface RandomXS128 { (start?: number, end?: number): number; "
      "setSeed(seed: number | bigint): void; setState(a: number | bigint, "
      "b: number | bigint): void; "
      "nextFloat(): number; nextDouble(): number; nextBoolean(): boolean; "
      "nextInt(bound?: number): number; nextInt(origin: number, bound: number): "
      "number; "
      "nextGaussian(): number; nextLong(): number | bigint; "
      "nextLong(bound: number): number; getState(index: number): number | bigint; "
      "nextBytes(bytes: number[]): void; }\n"
      "export declare const RandomXS128: {new (seed?: number | bigint, "
      "second?: number | bigint): RandomXS128};\n"
      "export interface MathUtils { random: RandomXS128; "
      "randomInt(start: number, end?: number): number; randomLong(start: number | "
      "bigint, end?: number | bigint): number; randomFloat(start?: number, end?: "
      "number): number; "
      "randomBoolean(chance?: number): boolean; randomSign(): number; "
      "randomTriangular(min?: number, max?: number, mode?: number): number; sin(value: "
      "number): number; cos(value: number): "
      "number; sinDeg(value: number): number; cosDeg(value: number): number; "
      "tan(value: number): number; tanDeg(value: number): number; "
      "atanUnchecked(value: number): number; atanUncheckedDeg(value: number): "
      "number; atan(value: number): number; atanDeg(value: number): number; "
      "atan2(y: number, x: number): number; atan2Deg(y: number, x: number): number; "
      "atan2Deg360(y: number, x: number): number; asin(value: number): number; "
      "acos(value: number): number; asinDeg(value: number): number; acosDeg(value: "
      "number): number; nextPowerOfTwo(value: number): number; isPowerOfTwo(value: "
      "number): boolean; clamp(value: number, min: number, max: number): number; "
      "lerp(from: number, to: number, alpha: number): number; norm(start: number, "
      "end: number, value: number): number; map( inStart: number, inEnd: number, "
      "outStart: number, outEnd: number, value: number ): number; lerpAngle(from: "
      "number, to: number, alpha: number): number; lerpAngleDeg(from: number, to: "
      "number, alpha: number): number; floor(value: number): number; "
      "floorPositive(value: number): number; ceil(value: number): number; "
      "ceilPositive(value: number): number; round(value: number): number; "
      "roundPositive(value: number): number; isZero(value: number, tolerance?: "
      "number): boolean; isEqual(a: number, b: number, tolerance?: number): "
      "boolean; log(base: number, value: number): number; log2(value: number): "
      "number; readonly nanoToSec: number; readonly FLOAT_ROUNDING_ERROR: number; "
      "readonly PI: number; readonly PI2: number; readonly HALF_PI: number; "
      "readonly E: number; readonly radiansToDegrees: number; readonly radDeg: "
      "number; readonly degreesToRadians: number; readonly degRad: number; }\n"
      "export declare const MathUtils: MathUtils;\n"
      "export interface WindowedMean { addValue(value: number): void; clear(): void; "
      "hasEnoughData(): boolean; getMean(): number; getLatest(): number; getOldest(): "
      "number; standardDeviation(): number; getLowest(): number; getHighest(): number; "
      "getValueCount(): number; getWindowSize(): number; getWindowValues(): number[]; "
      "}\n"
      "export declare const WindowedMean: { new (windowSize: number): WindowedMean };\n"
      "export interface FloatCounter { toString(): string; count: number; total: "
      "number; min: number; max: "
      "number; average: number; latest: number; value: number; readonly mean: "
      "WindowedMean | null; put(value: number): void; reset(): void; }\n"
      "export declare const FloatCounter: { new (windowSize: number): FloatCounter };\n"
      "export interface PerformanceCounter { readonly name:string; readonly "
      "time:FloatCounter; readonly load:FloatCounter; current:number; "
      "valid:boolean; tick(delta?:number):void; start():void; stop():void; "
      "reset():void; toString():string; toString<T extends "
      "TextOutput>(out:T):T; }\n"
      "interface TextOutput {append(text:string):unknown;}\n"
      "export declare const PerformanceCounter:{new(name:string,"
      "windowSize?:number):PerformanceCounter;};\n"
      "export interface TimeUtils {}\n"
      "export declare const TimeUtils:{new():TimeUtils;nanoTime():number;"
      "millis():number;nanosToMillis(nanos:number):number;"
      "millisToNanos(millis:number):number;"
      "timeSinceNanos(previous:number):number;"
      "timeSinceMillis(previous:number):number;};\n"
      "export interface Interpolation { apply(alpha: number): number; apply(start: "
      "number, end: number, alpha: number): number; }\n"
      "export declare const Interpolation: { "
      "/** Your own curve from 0 to 1. */ "
      "new (shape: (alpha: number) => number): Interpolation; "
      "readonly linear: Interpolation; "
      "readonly smooth: Interpolation; "
      "readonly smooth2: Interpolation; "
      "readonly smoother: Interpolation; "
      "readonly pow2InInverse: Interpolation; "
      "readonly pow2OutInverse: Interpolation; "
      "readonly pow3InInverse: Interpolation; "
      "readonly pow3OutInverse: Interpolation; "
      "readonly sine: Interpolation; "
      "readonly sineIn: Interpolation; "
      "readonly sineOut: Interpolation; "
      "readonly circle: Interpolation; "
      "readonly circleIn: Interpolation; "
      "readonly circleOut: Interpolation; "
      "readonly pow2: Interpolation; "
      "readonly pow2In: Interpolation; "
      "readonly pow2Out: Interpolation; "
      "readonly pow3: Interpolation; "
      "readonly pow3In: Interpolation; "
      "readonly pow3Out: Interpolation; "
      "readonly pow4: Interpolation; "
      "readonly pow4In: Interpolation; "
      "readonly pow4Out: Interpolation; "
      "readonly pow5: Interpolation; "
      "readonly pow5In: Interpolation; "
      "readonly pow5Out: Interpolation; "
      "readonly exp5: Interpolation; "
      "readonly exp5In: Interpolation; "
      "readonly exp5Out: Interpolation; "
      "readonly exp10: Interpolation; "
      "readonly exp10In: Interpolation; "
      "readonly exp10Out: Interpolation; "
      "readonly elastic: Interpolation; "
      "readonly elasticIn: Interpolation; "
      "readonly elasticOut: Interpolation; "
      "readonly swing: Interpolation; "
      "readonly swingIn: Interpolation; "
      "readonly swingOut: Interpolation; "
      "readonly bounce: Interpolation; "
      "readonly bounceIn: Interpolation; "
      "readonly bounceOut: Interpolation; "
      "readonly fade: Interpolation; "
      "readonly slowFast: Interpolation; "
      "readonly fastSlow: Interpolation; "
      "};\n"
      "export type Pow = Interpolation;\n"
      "export declare const Pow: { new (power: number): Interpolation; };\n"
      "export type PowIn = Interpolation;\n"
      "export declare const PowIn: { new (power: number): Interpolation; };\n"
      "export type PowOut = Interpolation;\n"
      "export declare const PowOut: { new (power: number): Interpolation; };\n"
      "export type Exp = Interpolation;\n"
      "export declare const Exp: { new (value: number, power: number): Interpolation; "
      "};\n"
      "export type ExpIn = Interpolation;\n"
      "export declare const ExpIn: { new (value: number, power: number): "
      "Interpolation; };\n"
      "export type ExpOut = Interpolation;\n"
      "export declare const ExpOut: { new (value: number, power: number): "
      "Interpolation; };\n"
      "export type Elastic = Interpolation;\n"
      "export declare const Elastic: { new (value: number, power: number, bounces: "
      "number, scale: number): Interpolation; };\n"
      "export type ElasticIn = Interpolation;\n"
      "export declare const ElasticIn: { new (value: number, power: number, bounces: "
      "number, scale: number): Interpolation; };\n"
      "export type ElasticOut = Interpolation;\n"
      "export declare const ElasticOut: { new (value: number, power: number, bounces: "
      "number, scale: number): Interpolation; };\n"
      "export type Swing = Interpolation;\n"
      "export declare const Swing: { new (scale: number): Interpolation; };\n"
      "export type SwingIn = Interpolation;\n"
      "export declare const SwingIn: { new (scale: number): Interpolation; };\n"
      "export type SwingOut = Interpolation;\n"
      "export declare const SwingOut: { new (scale: number): Interpolation; };\n"
      "export type Bounce = Interpolation;\n"
      "export declare const Bounce: { new (bounces: number): Interpolation; new "
      "(widths: number[], heights: number[]): Interpolation; };\n"
      "export type BounceIn = Interpolation;\n"
      "export declare const BounceIn: { new (bounces: number): Interpolation; new "
      "(widths: number[], heights: number[]): Interpolation; };\n"
      "export type BounceOut = Interpolation;\n"
      "export declare const BounceOut: { new (bounces: number): Interpolation; new "
      "(widths: number[], heights: number[]): Interpolation; };\n");
  zx_value value = zxv_object();
  static const char *const names[] = {"sin",           "cos",
                                      "sinDeg",        "cosDeg",
                                      "tan",           "tanDeg",
                                      "atanUnchecked", "atanUncheckedDeg",
                                      "atan",          "atanDeg",
                                      "atan2",         "atan2Deg",
                                      "atan2Deg360",   "asin",
                                      "acos",          "asinDeg",
                                      "acosDeg",       "nextPowerOfTwo",
                                      "isPowerOfTwo",  "clamp",
                                      "lerp",          "norm",
                                      "map",           "lerpAngle",
                                      "lerpAngleDeg",  "floor",
                                      "floorPositive", "ceil",
                                      "ceilPositive",  "round",
                                      "roundPositive", "isZero",
                                      "isEqual",       "log",
                                      "log2"};
  for (int i = 0; i <= M_LOG2; i++) {
    u_set(value, names[i], zxv_bind(math_method, zxv_number(i)));
  }
  u_number(value, "nanoToSec", 1.0f / 1000000000.0f);
  u_number(value, "FLOAT_ROUNDING_ERROR", .000001f);
  u_number(value, "PI", GDX_PI);
  u_number(value, "PI2", 2 * GDX_PI);
  u_number(value, "HALF_PI", GDX_PI / 2);
  u_number(value, "E", (float)M_E);
  u_number(value, "radiansToDegrees", 180 / GDX_PI);
  u_number(value, "radDeg", 180 / GDX_PI);
  u_number(value, "degreesToRadians", GDX_PI / 180);
  u_number(value, "degRad", GDX_PI / 180);
  u_set(value, "random", xs_new(value, zxv_array()));
  u_set(value, "randomInt", u_bind(gdx_random_kind, value, RANDOM_INT, 0));
  u_set(value, "randomLong", u_bind(gdx_random_kind, value, RANDOM_LONG, 0));
  u_set(value, "randomFloat", u_bind(gdx_random_kind, value, RANDOM_FLOAT, 0));
  u_set(value, "randomBoolean", u_bind(gdx_random_method, value, 0, 0));
  u_set(value, "randomSign", u_bind(gdx_random_method, value, 1, 0));
  u_set(value, "randomTriangular", u_bind(gdx_random_method, value, 2, 0));
  zxv_export("RandomXS128",
             gdx_register(zxv_bind(xs_new, zxv_undefined()),
                          "com.badlogic.gdx.math.RandomXS128", GDX_DEFAULT_CTOR, NULL));
  zxv_export("MathUtils",
             gdx_register(value, "com.badlogic.gdx.math.MathUtils", 0, NULL));
  zxv_export("TimeUtils", time_type());
  zxv_export("PerformanceCounter", gdx_register(zxv_bind(performance_new, zxv_null()),
                                                COUNTER_NAME, 0, NULL));
  zxv_export("CumulativeDistribution",
             gdx_register(zxv_bind(dist_new, value),
                          "com.badlogic.gdx.math.CumulativeDistribution",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("Affine2",
             gdx_register(zxv_bind(affine_new, zxv_undefined()),
                          "com.badlogic.gdx.math.Affine2", GDX_DEFAULT_CTOR, NULL));
  zxv_export("Matrix3",
             gdx_register(mat3_constructor(), "com.badlogic.gdx.math.Matrix3",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("Quaternion",
             gdx_register(quat_constructor(), "com.badlogic.gdx.math.Quaternion",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("Matrix4",
             gdx_register(mat4_constructor(), "com.badlogic.gdx.math.Matrix4",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("WindowedMean",
             gdx_register(zxv_bind(window_new, zxv_undefined()),
                          "com.badlogic.gdx.math.WindowedMean", 0, NULL));
  zxv_export("FloatCounter",
             gdx_register(zxv_bind(counter_new, zxv_undefined()),
                          "com.badlogic.gdx.math.FloatCounter", 0, NULL));
  zxv_export("Interpolation",
             gdx_register(interpolation_curves(), "com.badlogic.gdx.math.Interpolation",
                          0, NULL));
  zxv_export("Pow", gdx_register(u_bind(curve_new, zxv_undefined(), I_POW, I_BOTH),
                                 "com.badlogic.gdx.math.Interpolation.Pow",
                                 GDX_MEMBER | GDX_STATIC,
                                 "com.badlogic.gdx.math.Interpolation"));
  zxv_export("PowIn", gdx_register(u_bind(curve_new, zxv_undefined(), I_POW, I_IN),
                                   "com.badlogic.gdx.math.Interpolation.PowIn",
                                   GDX_MEMBER | GDX_STATIC,
                                   "com.badlogic.gdx.math.Interpolation.Pow"));
  zxv_export("PowOut", gdx_register(u_bind(curve_new, zxv_undefined(), I_POW, I_OUT),
                                    "com.badlogic.gdx.math.Interpolation.PowOut",
                                    GDX_MEMBER | GDX_STATIC,
                                    "com.badlogic.gdx.math.Interpolation.Pow"));
  zxv_export("Exp", gdx_register(u_bind(curve_new, zxv_undefined(), I_EXP, I_BOTH),
                                 "com.badlogic.gdx.math.Interpolation.Exp",
                                 GDX_MEMBER | GDX_STATIC,
                                 "com.badlogic.gdx.math.Interpolation"));
  zxv_export("ExpIn", gdx_register(u_bind(curve_new, zxv_undefined(), I_EXP, I_IN),
                                   "com.badlogic.gdx.math.Interpolation.ExpIn",
                                   GDX_MEMBER | GDX_STATIC,
                                   "com.badlogic.gdx.math.Interpolation.Exp"));
  zxv_export("ExpOut", gdx_register(u_bind(curve_new, zxv_undefined(), I_EXP, I_OUT),
                                    "com.badlogic.gdx.math.Interpolation.ExpOut",
                                    GDX_MEMBER | GDX_STATIC,
                                    "com.badlogic.gdx.math.Interpolation.Exp"));
  zxv_export("Elastic",
             gdx_register(u_bind(curve_new, zxv_undefined(), I_ELASTIC, I_BOTH),
                          "com.badlogic.gdx.math.Interpolation.Elastic",
                          GDX_MEMBER | GDX_STATIC,
                          "com.badlogic.gdx.math.Interpolation"));
  zxv_export("ElasticIn",
             gdx_register(u_bind(curve_new, zxv_undefined(), I_ELASTIC, I_IN),
                          "com.badlogic.gdx.math.Interpolation.ElasticIn",
                          GDX_MEMBER | GDX_STATIC,
                          "com.badlogic.gdx.math.Interpolation.Elastic"));
  zxv_export("ElasticOut",
             gdx_register(u_bind(curve_new, zxv_undefined(), I_ELASTIC, I_OUT),
                          "com.badlogic.gdx.math.Interpolation.ElasticOut",
                          GDX_MEMBER | GDX_STATIC,
                          "com.badlogic.gdx.math.Interpolation.Elastic"));
  zxv_export("Swing", gdx_register(u_bind(curve_new, zxv_undefined(), I_SWING, I_BOTH),
                                   "com.badlogic.gdx.math.Interpolation.Swing",
                                   GDX_MEMBER | GDX_STATIC,
                                   "com.badlogic.gdx.math.Interpolation"));
  /* Plane uses it, and the module of the other enums is large. */
  zx_value sides =
      zxv_list(zxv_string("OnPlane"), zxv_string("Back"), zxv_string("Front"));
  zxv_export("PlaneSide",
             gdx_register(contract_enum(sides), "com.badlogic.gdx.math.Plane.PlaneSide",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("SwingIn", gdx_register(u_bind(curve_new, zxv_undefined(), I_SWING, I_IN),
                                     "com.badlogic.gdx.math.Interpolation.SwingIn",
                                     GDX_MEMBER | GDX_STATIC,
                                     "com.badlogic.gdx.math.Interpolation"));
  zxv_export("SwingOut",
             gdx_register(u_bind(curve_new, zxv_undefined(), I_SWING, I_OUT),
                          "com.badlogic.gdx.math.Interpolation.SwingOut",
                          GDX_MEMBER | GDX_STATIC,
                          "com.badlogic.gdx.math.Interpolation"));
  zxv_export("Bounce",
             gdx_register(u_bind(curve_new, zxv_undefined(), I_BOUNCE, I_BOTH),
                          "com.badlogic.gdx.math.Interpolation.Bounce",
                          GDX_MEMBER | GDX_STATIC,
                          "com.badlogic.gdx.math.Interpolation.BounceOut"));
  zxv_export("BounceIn",
             gdx_register(u_bind(curve_new, zxv_undefined(), I_BOUNCE, I_IN),
                          "com.badlogic.gdx.math.Interpolation.BounceIn",
                          GDX_MEMBER | GDX_STATIC,
                          "com.badlogic.gdx.math.Interpolation.BounceOut"));
  zxv_export("BounceOut",
             gdx_register(u_bind(curve_new, zxv_undefined(), I_BOUNCE, I_OUT),
                          "com.badlogic.gdx.math.Interpolation.BounceOut",
                          GDX_MEMBER | GDX_STATIC,
                          "com.badlogic.gdx.math.Interpolation"));
}
