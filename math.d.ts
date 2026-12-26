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
export declare const MathUtils: MathUtils;
