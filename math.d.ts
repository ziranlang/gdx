// Generated from the ZX01 image descriptor table.
export interface Interpolation {
  apply: ((arg0: number) => number) &
    ((arg0: number, arg1: number, arg2: number) => number);
}

export interface FloatCounter {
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
  set: ((arg0: Matrix4 | Matrix3 | Affine2 | number[]) => Matrix4) &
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
  getTranslation: <T extends MatrixPoint3>(arg0: T) => T;
  hasRotationOrScaling: () => boolean;
  extract4x3Matrix: (arg0: number[]) => void;
}

export interface MatrixPoint3 {
  x: number;
  y: number;
  z: number;
}

export interface Affine2 {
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

export interface MathUtils {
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
  new (arg0?: Matrix4 | number[]): Matrix4;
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
export declare const MathUtils: MathUtils;
