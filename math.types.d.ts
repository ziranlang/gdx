export interface MathUtils {
  sin(value: number): number;
  cos(value: number): number;
  sinDeg(value: number): number;
  cosDeg(value: number): number;
  tan(value: number): number;
  tanDeg(value: number): number;
  atanUnchecked(value: number): number;
  atanUncheckedDeg(value: number): number;
  atan(value: number): number;
  atanDeg(value: number): number;
  atan2(y: number, x: number): number;
  atan2Deg(y: number, x: number): number;
  atan2Deg360(y: number, x: number): number;
  asin(value: number): number;
  acos(value: number): number;
  asinDeg(value: number): number;
  acosDeg(value: number): number;
  nextPowerOfTwo(value: number): number;
  isPowerOfTwo(value: number): boolean;
  clamp(value: number, min: number, max: number): number;
  lerp(from: number, to: number, alpha: number): number;
  norm(start: number, end: number, value: number): number;
  map(
    inStart: number,
    inEnd: number,
    outStart: number,
    outEnd: number,
    value: number
  ): number;
  lerpAngle(from: number, to: number, alpha: number): number;
  lerpAngleDeg(from: number, to: number, alpha: number): number;
  floor(value: number): number;
  floorPositive(value: number): number;
  ceil(value: number): number;
  ceilPositive(value: number): number;
  round(value: number): number;
  roundPositive(value: number): number;
  isZero(value: number, tolerance?: number): boolean;
  isEqual(a: number, b: number, tolerance?: number): boolean;
  log(base: number, value: number): number;
  log2(value: number): number;
  readonly nanoToSec: number;
  readonly FLOAT_ROUNDING_ERROR: number;
  readonly PI: number;
  readonly PI2: number;
  readonly HALF_PI: number;
  readonly E: number;
  readonly radiansToDegrees: number;
  readonly radDeg: number;
  readonly degreesToRadians: number;
  readonly degRad: number;
}
