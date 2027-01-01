// Generated from the ZX01 image descriptor table.
export interface Interpolation {
  apply: ((arg0: number) => number) &
    ((arg0: number, arg1: number, arg2: number) => number);
}

export interface PlaneSide {
  name: () => string;
  ordinal: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: PlaneSide) => number;
  toString: () => string;
}

export interface FloatCounter {
  toString: () => string;
  count: number;
  total: number;
  min: number;
  max: number;
  average: number;
  latest: number;
  value: number;
  readonly mean: WindowedMean | null;
  put: (arg0: number) => void;
  reset: () => void;
}

export interface WindowedMean {
  addValue: (arg0: number) => void;
  clear: () => void;
  hasEnoughData: () => boolean;
  getMean: () => number;
  getLatest: () => number;
  getOldest: () => number;
  standardDeviation: () => number;
  getLowest: () => number;
  getHighest: () => number;
  getValueCount: () => number;
  getWindowSize: () => number;
  getWindowValues: () => number[];
}

export interface Matrix4 {
  readonly val: number[];
  getValues: () => number[];
  set: ((arg0: Matrix4 | Matrix3 | Affine2 | Quaternion | number[]) => Matrix4) &
    ((arg0: MatrixPoint3, arg1: Quaternion, arg2?: MatrixPoint3) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Matrix4) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => Matrix4) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => Matrix4) &
    ((
      arg0: MatrixPoint3,
      arg1: MatrixPoint3,
      arg2: MatrixPoint3,
      arg3: MatrixPoint3
    ) => Matrix4);
  setAsAffine: (arg0: Matrix4 | Affine2) => Matrix4;
  cpy: () => Matrix4;
  idt: () => Matrix4;
  tra: () => Matrix4;
  trn: ((arg0: MatrixPoint3) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number) => Matrix4);
  setTranslation: ((arg0: MatrixPoint3) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number) => Matrix4);
  setToTranslation: ((arg0: MatrixPoint3) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number) => Matrix4);
  setToScaling: ((arg0: MatrixPoint3) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number) => Matrix4);
  setToTranslationAndScaling: ((arg0: MatrixPoint3, arg1: MatrixPoint3) => Matrix4) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => Matrix4);
  scl: ((arg0: MatrixPoint3 | number) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number) => Matrix4);
  translate: ((arg0: MatrixPoint3) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number) => Matrix4);
  scale: (arg0: number, arg1: number, arg2: number) => Matrix4;
  lerp: (arg0: Matrix4, arg1: number) => Matrix4;
  setToLookAt: ((arg0: MatrixPoint3, arg1: MatrixPoint3) => Matrix4) &
    ((arg0: MatrixPoint3, arg1: MatrixPoint3, arg2: MatrixPoint3) => Matrix4);
  setToWorld: (arg0: MatrixPoint3, arg1: MatrixPoint3, arg2: MatrixPoint3) => Matrix4;
  rotateTowardDirection: (arg0: MatrixPoint3, arg1: MatrixPoint3) => Matrix4;
  rotateTowardTarget: (arg0: MatrixPoint3, arg1: MatrixPoint3) => Matrix4;
  avg: ((arg0: Matrix4, arg1: number) => Matrix4) &
    ((arg0: Matrix4[], arg1?: number[]) => Matrix4);
  toString: () => string;
  det: () => number;
  inv: () => Matrix4;
  mul: (arg0: Matrix4) => Matrix4;
  mulLeft: (arg0: Matrix4) => Matrix4;
  toNormalMatrix: () => Matrix4;
  det3x3: () => number;
  getScale: <T extends MatrixPoint3>(arg0: T) => T;
  getScaleX: () => number;
  getScaleXSquared: () => number;
  getScaleY: () => number;
  getScaleYSquared: () => number;
  getScaleZ: () => number;
  getScaleZSquared: () => number;
  setToOrtho: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => Matrix4;
  setToProjection: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Matrix4);
  setToOrtho2D: ((arg0: number, arg1: number, arg2: number, arg3: number) => Matrix4) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => Matrix4);
  setFromEulerAngles: (arg0: number, arg1: number, arg2: number) => Matrix4;
  setToRotation: ((arg0: MatrixPoint3, arg1: number | MatrixPoint3) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Matrix4) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => Matrix4);
  rotate: ((arg0: MatrixPoint3, arg1: number | MatrixPoint3) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Matrix4) &
    ((arg0: Quaternion) => Matrix4);
  setFromEulerAnglesRad: (arg0: number, arg1: number, arg2: number) => Matrix4;
  setToRotationRad: ((arg0: MatrixPoint3, arg1: number) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Matrix4);
  rotateRad: ((arg0: MatrixPoint3, arg1: number) => Matrix4) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Matrix4);
  getRotation: (arg0: Quaternion, arg1?: boolean) => Quaternion;
  getTranslation: <T extends MatrixPoint3>(arg0: T) => T;
  hasRotationOrScaling: () => boolean;
  extract4x3Matrix: (arg0: number[]) => void;
}

export interface Quaternion {
  x: number;
  y: number;
  z: number;
  w: number;
  toString: () => string;
  set: ((arg0: Quaternion) => Quaternion) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Quaternion) &
    ((arg0: MatrixPoint3, arg1: number) => Quaternion);
  mul: ((arg0: Quaternion | number) => Quaternion) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Quaternion);
  mulLeft: ((arg0: Quaternion) => Quaternion) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Quaternion);
  add: ((arg0: Quaternion) => Quaternion) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Quaternion);
  setFromAxis: ((arg0: MatrixPoint3, arg1: number) => Quaternion) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Quaternion);
  setFromAxisRad: ((arg0: MatrixPoint3, arg1: number) => Quaternion) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Quaternion);
  setFromCross: ((arg0: MatrixPoint3, arg1: MatrixPoint3) => Quaternion) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => Quaternion);
  exp: (arg0: number) => Quaternion;
  slerp: ((arg0: Quaternion, arg1: number) => Quaternion) &
    ((arg0: Quaternion[], arg1?: number[]) => Quaternion);
  getSwingTwist: ((arg0: MatrixPoint3, arg1: Quaternion, arg2: Quaternion) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: Quaternion,
      arg4: Quaternion
    ) => void);
  getAngleAround: ((arg0: MatrixPoint3) => number) &
    ((arg0: number, arg1: number, arg2: number) => number);
  getAngleAroundRad: ((arg0: MatrixPoint3) => number) &
    ((arg0: number, arg1: number, arg2: number) => number);
  setFromMatrix: ((arg0: Matrix3 | Matrix4) => Quaternion) &
    ((arg0: boolean, arg1: Matrix3 | Matrix4) => Quaternion);
  setFromAxes: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number
  ) => Quaternion) &
    ((
      arg0: boolean,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => Quaternion);
  setEulerAngles: (arg0: number, arg1: number, arg2: number) => Quaternion;
  setEulerAnglesRad: (arg0: number, arg1: number, arg2: number) => Quaternion;
  cpy: () => Quaternion;
  idt: () => Quaternion;
  nor: () => Quaternion;
  conjugate: () => Quaternion;
  isIdentity: (arg0?: number) => boolean;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  toMatrix: (arg0: number[]) => void;
  transform: <T extends MatrixPoint3>(arg0: T) => T;
  len: () => number;
  len2: () => number;
  dot: ((arg0: Quaternion) => number) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => number);
  getGimbalPole: () => number;
  getAngle: () => number;
  getAngleRad: () => number;
  getYaw: () => number;
  getYawRad: () => number;
  getPitch: () => number;
  getPitchRad: () => number;
  getRoll: () => number;
  getRollRad: () => number;
  getAxisAngle: (arg0: MatrixPoint3) => number;
  getAxisAngleRad: (arg0: MatrixPoint3) => number;
}

export interface MatrixPoint3 {
  x: number;
  y: number;
  z: number;
}

export interface Affine2 {
  toString: () => string;
  m00: number;
  m01: number;
  m02: number;
  m10: number;
  m11: number;
  m12: number;
  idt: () => Affine2;
  set: (arg0: Affine2 | Matrix3 | Matrix4) => Affine2;
  setToProduct: (arg0: Affine2, arg1: Affine2) => Affine2;
  mul: (arg0: Affine2) => Affine2;
  preMul: (arg0: Affine2) => Affine2;
  inv: () => Affine2;
  det: () => number;
  isIdt: () => boolean;
  isTranslation: () => boolean;
  getTranslation: <T extends AffinePoint>(arg0: T) => T;
  applyTo: (arg0: AffinePoint) => void;
  setToTranslation: ((arg0: AffinePoint) => Affine2) &
    ((arg0: number, arg1: number) => Affine2);
  setToScaling: ((arg0: AffinePoint) => Affine2) &
    ((arg0: number, arg1: number) => Affine2);
  setToShearing: ((arg0: AffinePoint) => Affine2) &
    ((arg0: number, arg1: number) => Affine2);
  translate: ((arg0: AffinePoint) => Affine2) &
    ((arg0: number, arg1: number) => Affine2);
  preTranslate: ((arg0: AffinePoint) => Affine2) &
    ((arg0: number, arg1: number) => Affine2);
  scale: ((arg0: AffinePoint) => Affine2) & ((arg0: number, arg1: number) => Affine2);
  preScale: ((arg0: AffinePoint) => Affine2) &
    ((arg0: number, arg1: number) => Affine2);
  shear: ((arg0: AffinePoint) => Affine2) & ((arg0: number, arg1: number) => Affine2);
  preShear: ((arg0: AffinePoint) => Affine2) &
    ((arg0: number, arg1: number) => Affine2);
  setToRotation: ((arg0: number) => Affine2) &
    ((arg0: number, arg1: number) => Affine2);
  setToRotationRad: (arg0: number) => Affine2;
  rotate: (arg0: number) => Affine2;
  rotateRad: (arg0: number) => Affine2;
  preRotate: (arg0: number) => Affine2;
  preRotateRad: (arg0: number) => Affine2;
  setToTrnScl: ((arg0: AffinePoint, arg1: AffinePoint) => Affine2) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Affine2);
  setToTrnRotScl: ((arg0: AffinePoint, arg1: number, arg2: AffinePoint) => Affine2) &
    ((arg0: number, arg1: number, arg2: number, arg3: number, arg4: number) => Affine2);
  setToTrnRotRadScl: ((arg0: AffinePoint, arg1: number, arg2: AffinePoint) => Affine2) &
    ((arg0: number, arg1: number, arg2: number, arg3: number, arg4: number) => Affine2);
}

export interface Matrix3 {
  toString: () => string;
  val: number[];
  getValues: () => number[];
  set: (arg0: Matrix3 | Matrix4 | Affine2 | number[]) => Matrix3;
  idt: () => Matrix3;
  mul: (arg0: Matrix3) => Matrix3;
  mulLeft: (arg0: Matrix3) => Matrix3;
  det: () => number;
  inv: () => Matrix3;
  transpose: () => Matrix3;
  getRotation: () => number;
  getRotationRad: () => number;
  getTranslation: <T extends AffinePoint>(arg0: T) => T;
  getScale: <T extends AffinePoint>(arg0: T) => T;
  setToTranslation: ((arg0: AffinePoint) => Matrix3) &
    ((arg0: number, arg1: number) => Matrix3);
  translate: ((arg0: AffinePoint) => Matrix3) &
    ((arg0: number, arg1: number) => Matrix3);
  trn: ((arg0: AffinePoint) => Matrix3) & ((arg0: number, arg1: number) => Matrix3);
  setToScaling: ((arg0: AffinePoint) => Matrix3) &
    ((arg0: number, arg1: number) => Matrix3);
  scale: ((arg0: AffinePoint) => Matrix3) & ((arg0: number, arg1: number) => Matrix3);
  scl: (arg0: AffinePoint | number) => Matrix3;
  setToRotation: ((arg0: number) => Matrix3) &
    ((arg0: { x: number; y: number; z: number }, arg1: number) => Matrix3) &
    ((
      arg0: { x: number; y: number; z: number },
      arg1: number,
      arg2: number
    ) => Matrix3);
  setToRotationRad: (arg0: number) => Matrix3;
  rotate: (arg0: number) => Matrix3;
  rotateRad: (arg0: number) => Matrix3;
}

export interface AffinePoint {
  x: number;
  y: number;
}

export type CumulativeDistribution<T = unknown> = {
  add: (arg0: T, arg1?: number) => void;
  generate: () => void;
  generateNormalized: () => void;
  generateUniform: () => void;
  value: (arg0?: number) => T;
  size: () => number;
  getInterval: (arg0: number) => number;
  getValue: (arg0: number) => T;
  setInterval: (arg0: number | T, arg1: number) => void;
  clear: () => void;
};

export interface PerformanceCounter {
  readonly name: string;
  readonly time: FloatCounter;
  readonly load: FloatCounter;
  current: number;
  valid: boolean;
  tick: (arg0?: number) => void;
  start: () => void;
  stop: () => void;
  reset: () => void;
  toString: (() => string) & (<T extends TextOutput>(arg0: T) => T);
}

export interface TextOutput {
  append: (arg0: string) => unknown;
}

export interface TimeUtils {}

export interface MathUtils {
  random: RandomXS128;
  randomInt: (arg0: number, arg1?: number) => number;
  randomLong: (arg0: number | bigint, arg1?: number | bigint) => number;
  randomFloat: (arg0?: number, arg1?: number) => number;
  randomBoolean: (arg0?: number) => boolean;
  randomSign: () => number;
  randomTriangular: (arg0?: number, arg1?: number, arg2?: number) => number;
  sin: (arg0: number) => number;
  cos: (arg0: number) => number;
  sinDeg: (arg0: number) => number;
  cosDeg: (arg0: number) => number;
  tan: (arg0: number) => number;
  tanDeg: (arg0: number) => number;
  atanUnchecked: (arg0: number) => number;
  atanUncheckedDeg: (arg0: number) => number;
  atan: (arg0: number) => number;
  atanDeg: (arg0: number) => number;
  atan2: (arg0: number, arg1: number) => number;
  atan2Deg: (arg0: number, arg1: number) => number;
  atan2Deg360: (arg0: number, arg1: number) => number;
  asin: (arg0: number) => number;
  acos: (arg0: number) => number;
  asinDeg: (arg0: number) => number;
  acosDeg: (arg0: number) => number;
  nextPowerOfTwo: (arg0: number) => number;
  isPowerOfTwo: (arg0: number) => boolean;
  clamp: (arg0: number, arg1: number, arg2: number) => number;
  lerp: (arg0: number, arg1: number, arg2: number) => number;
  norm: (arg0: number, arg1: number, arg2: number) => number;
  map: (arg0: number, arg1: number, arg2: number, arg3: number, arg4: number) => number;
  lerpAngle: (arg0: number, arg1: number, arg2: number) => number;
  lerpAngleDeg: (arg0: number, arg1: number, arg2: number) => number;
  floor: (arg0: number) => number;
  floorPositive: (arg0: number) => number;
  ceil: (arg0: number) => number;
  ceilPositive: (arg0: number) => number;
  round: (arg0: number) => number;
  roundPositive: (arg0: number) => number;
  isZero: (arg0: number, arg1?: number) => boolean;
  isEqual: (arg0: number, arg1: number, arg2?: number) => boolean;
  log: (arg0: number, arg1: number) => number;
  log2: (arg0: number) => number;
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

export type RandomXS128 = ((arg0?: number, arg1?: number) => number) & {
  setSeed: (arg0: number | bigint) => void;
  setState: (arg0: number | bigint, arg1: number | bigint) => void;
  nextFloat: () => number;
  nextDouble: () => number;
  nextBoolean: () => boolean;
  nextInt: ((arg0?: number) => number) & ((arg0: number, arg1: number) => number);
  nextGaussian: () => number;
  nextLong: (() => number | bigint) & ((arg0: number) => number);
  getState: (arg0: number) => number | bigint;
  nextBytes: (arg0: number[]) => void;
};
export type Pow = Interpolation;
export type PowIn = Interpolation;
export type PowOut = Interpolation;
export type Exp = Interpolation;
export type ExpIn = Interpolation;
export type ExpOut = Interpolation;
export type Elastic = Interpolation;
export type ElasticIn = Interpolation;
export type ElasticOut = Interpolation;
export type Swing = Interpolation;
export type SwingIn = Interpolation;
export type SwingOut = Interpolation;
export type Bounce = Interpolation;
export type BounceIn = Interpolation;
export type BounceOut = Interpolation;
export declare const BounceOut: {
  new (arg0: number): Interpolation;
  new (arg0: number[], arg1: number[]): Interpolation;
};
export declare const BounceIn: {
  new (arg0: number): Interpolation;
  new (arg0: number[], arg1: number[]): Interpolation;
};
export declare const Bounce: {
  new (arg0: number): Interpolation;
  new (arg0: number[], arg1: number[]): Interpolation;
};
export declare const SwingOut: { new (arg0: number): Interpolation };
export declare const SwingIn: { new (arg0: number): Interpolation };
export declare const PlaneSide: {
  readonly OnPlane: PlaneSide;
  readonly Back: PlaneSide;
  readonly Front: PlaneSide;
  values: () => PlaneSide[];
  valueOf: (arg0: string | null) => PlaneSide;
};
export declare const Swing: { new (arg0: number): Interpolation };
export declare const ElasticOut: {
  new (arg0: number, arg1: number, arg2: number, arg3: number): Interpolation;
};
export declare const ElasticIn: {
  new (arg0: number, arg1: number, arg2: number, arg3: number): Interpolation;
};
export declare const Elastic: {
  new (arg0: number, arg1: number, arg2: number, arg3: number): Interpolation;
};
export declare const ExpOut: { new (arg0: number, arg1: number): Interpolation };
export declare const ExpIn: { new (arg0: number, arg1: number): Interpolation };
export declare const Exp: { new (arg0: number, arg1: number): Interpolation };
export declare const PowOut: { new (arg0: number): Interpolation };
export declare const PowIn: { new (arg0: number): Interpolation };
export declare const Pow: { new (arg0: number): Interpolation };
export declare const Interpolation: {
  new (arg0: (arg0: number) => number): Interpolation;
  readonly linear: Interpolation;
  readonly smooth: Interpolation;
  readonly smooth2: Interpolation;
  readonly smoother: Interpolation;
  readonly pow2InInverse: Interpolation;
  readonly pow2OutInverse: Interpolation;
  readonly pow3InInverse: Interpolation;
  readonly pow3OutInverse: Interpolation;
  readonly sine: Interpolation;
  readonly sineIn: Interpolation;
  readonly sineOut: Interpolation;
  readonly circle: Interpolation;
  readonly circleIn: Interpolation;
  readonly circleOut: Interpolation;
  readonly pow2: Interpolation;
  readonly pow2In: Interpolation;
  readonly pow2Out: Interpolation;
  readonly pow3: Interpolation;
  readonly pow3In: Interpolation;
  readonly pow3Out: Interpolation;
  readonly pow4: Interpolation;
  readonly pow4In: Interpolation;
  readonly pow4Out: Interpolation;
  readonly pow5: Interpolation;
  readonly pow5In: Interpolation;
  readonly pow5Out: Interpolation;
  readonly exp5: Interpolation;
  readonly exp5In: Interpolation;
  readonly exp5Out: Interpolation;
  readonly exp10: Interpolation;
  readonly exp10In: Interpolation;
  readonly exp10Out: Interpolation;
  readonly elastic: Interpolation;
  readonly elasticIn: Interpolation;
  readonly elasticOut: Interpolation;
  readonly swing: Interpolation;
  readonly swingIn: Interpolation;
  readonly swingOut: Interpolation;
  readonly bounce: Interpolation;
  readonly bounceIn: Interpolation;
  readonly bounceOut: Interpolation;
  readonly fade: Interpolation;
  readonly slowFast: Interpolation;
  readonly fastSlow: Interpolation;
};
export declare const FloatCounter: { new (arg0: number): FloatCounter };
export declare const WindowedMean: { new (arg0: number): WindowedMean };
export declare const Matrix4: {
  new (arg0?: Matrix4 | Quaternion | number[]): Matrix4;
  new (arg0: MatrixPoint3, arg1: Quaternion, arg2: MatrixPoint3): Matrix4;
  det: (arg0: number[]) => number;
  inv: (arg0: number[]) => boolean;
  mul: (arg0: number[], arg1: number[]) => void;
  mulVec: ((arg0: number[], arg1: number[]) => void) &
    ((
      arg0: number[],
      arg1: number[],
      arg2: number,
      arg3: number,
      arg4: number
    ) => void);
  prj: ((arg0: number[], arg1: number[]) => void) &
    ((
      arg0: number[],
      arg1: number[],
      arg2: number,
      arg3: number,
      arg4: number
    ) => void);
  rot: ((arg0: number[], arg1: number[]) => void) &
    ((
      arg0: number[],
      arg1: number[],
      arg2: number,
      arg3: number,
      arg4: number
    ) => void);
  readonly M00: number;
  readonly M01: number;
  readonly M02: number;
  readonly M03: number;
  readonly M10: number;
  readonly M11: number;
  readonly M12: number;
  readonly M13: number;
  readonly M20: number;
  readonly M21: number;
  readonly M22: number;
  readonly M23: number;
  readonly M30: number;
  readonly M31: number;
  readonly M32: number;
  readonly M33: number;
};
export declare const Quaternion: {
  new (arg0?: Quaternion): Quaternion;
  new (arg0: number, arg1: number, arg2: number, arg3: number): Quaternion;
  new (arg0: MatrixPoint3, arg1: number): Quaternion;
  len: (arg0: number, arg1: number, arg2: number, arg3: number) => number;
  len2: (arg0: number, arg1: number, arg2: number, arg3: number) => number;
  dot: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => number;
};
export declare const Matrix3: {
  new (arg0?: Matrix3 | number[]): Matrix3;
  readonly M00: number;
  readonly M01: number;
  readonly M02: number;
  readonly M10: number;
  readonly M11: number;
  readonly M12: number;
  readonly M20: number;
  readonly M21: number;
  readonly M22: number;
};
export declare const Affine2: { new (): Affine2; new (arg0: Affine2): Affine2 };
export declare const CumulativeDistribution: {
  new <T = unknown>(): CumulativeDistribution<T>;
};
export declare const PerformanceCounter: {
  new (arg0: string, arg1?: number): PerformanceCounter;
};
export declare const TimeUtils: {
  new (): TimeUtils;
  nanoTime: () => number;
  millis: () => number;
  nanosToMillis: (arg0: number) => number;
  millisToNanos: (arg0: number) => number;
  timeSinceNanos: (arg0: number) => number;
  timeSinceMillis: (arg0: number) => number;
};
export declare const MathUtils: MathUtils;
export declare const RandomXS128: {
  new (arg0?: number | bigint, arg1?: number | bigint): RandomXS128;
};
