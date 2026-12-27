// Generated from the ZX01 image descriptor table.
export interface GridPoint3 {
  toString: () => string;
  x: number;
  y: number;
  z: number;
  set: (arg0: number | GridPoint3, arg1?: number, arg2?: number) => GridPoint3;
  add: (arg0: number | GridPoint3, arg1?: number, arg2?: number) => GridPoint3;
  sub: (arg0: number | GridPoint3, arg1?: number, arg2?: number) => GridPoint3;
  cpy: () => GridPoint3;
  dst: (arg0: number | GridPoint3, arg1?: number, arg2?: number) => number;
  dst2: (arg0: number | GridPoint3, arg1?: number, arg2?: number) => number;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
}

export interface GridPoint2 {
  toString: () => string;
  x: number;
  y: number;
  set: (arg0: number | GridPoint2, arg1?: number) => GridPoint2;
  add: (arg0: number | GridPoint2, arg1?: number) => GridPoint2;
  sub: (arg0: number | GridPoint2, arg1?: number) => GridPoint2;
  cpy: () => GridPoint2;
  dst: (arg0: number | GridPoint2, arg1?: number) => number;
  dst2: (arg0: number | GridPoint2, arg1?: number) => number;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
}

export interface Vector2 {
  x: number;
  y: number;
  set: (arg0: Vector2 | number, arg1?: number) => Vector2;
  cpy: () => Vector2;
  add: (arg0: Vector2 | number, arg1?: number) => Vector2;
  sub: (arg0: Vector2 | number, arg1?: number) => Vector2;
  scl: (arg0: Vector2 | number, arg1?: number) => Vector2;
  nor: () => Vector2;
  len: () => number;
  len2: () => number;
  dst: (arg0: Vector2 | number, arg1?: number) => number;
  dst2: (arg0: Vector2 | number, arg1?: number) => number;
  dot: (arg0: Vector2 | number, arg1?: number) => number;
  crs: (arg0: Vector2 | number, arg1?: number) => number;
  isZero: (arg0?: number) => boolean;
  setZero: () => Vector2;
  lerp: (arg0: Vector2, arg1: number) => Vector2;
  rotateRad: (arg0: number) => Vector2;
  rotateDeg: (arg0: number) => Vector2;
  mulAdd: (arg0: Vector2, arg1: number | Vector2) => Vector2;
  limit: (arg0: number) => Vector2;
  limit2: (arg0: number) => Vector2;
  clamp: (arg0: number, arg1: number) => Vector2;
  setLength: (arg0: number) => Vector2;
  setLength2: (arg0: number) => Vector2;
  angle: (arg0?: Vector2) => number;
  angleDeg: (arg0?: Vector2) => number;
  angleRad: (arg0?: Vector2) => number;
  setAngle: (arg0: number) => Vector2;
  setAngleDeg: (arg0: number) => Vector2;
  setAngleRad: (arg0: number) => Vector2;
  rotate: (arg0: number) => Vector2;
  rotateAround: (arg0: Vector2, arg1: number) => Vector2;
  rotateAroundDeg: (arg0: Vector2, arg1: number) => Vector2;
  rotateAroundRad: (arg0: Vector2, arg1: number) => Vector2;
  rotate90: (arg0: number) => Vector2;
  epsilonEquals: (
    arg0: Vector2 | number | null,
    arg1?: number,
    arg2?: number
  ) => boolean;
  isUnit: (arg0?: number) => boolean;
  isOnLine: (arg0: Vector2, arg1?: number) => boolean;
  isCollinear: (arg0: Vector2, arg1?: number) => boolean;
  isCollinearOpposite: (arg0: Vector2, arg1?: number) => boolean;
  isPerpendicular: (arg0: Vector2, arg1?: number) => boolean;
  hasSameDirection: (arg0: Vector2) => boolean;
  hasOppositeDirection: (arg0: Vector2) => boolean;
}

export interface Circle {
  toString: () => string;
  x: number;
  y: number;
  radius: number;
  set: (
    arg0: number | Vector2 | Circle,
    arg1?: number | Vector2,
    arg2?: number
  ) => void;
  setPosition: (arg0: number | Vector2, arg1?: number) => void;
  setX: (arg0: number) => void;
  setY: (arg0: number) => void;
  setRadius: (arg0: number) => void;
  contains: (arg0: number | Vector2 | Circle, arg1?: number) => boolean;
  overlaps: (arg0: Circle) => boolean;
  area: () => number;
  circumference: () => number;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
}

export interface Ellipse {
  toString: () => string;
  x: number;
  y: number;
  width: number;
  height: number;
  set: (
    arg0: number | Vector2 | Circle | Ellipse,
    arg1?: number | Vector2,
    arg2?: number,
    arg3?: number
  ) => void;
  setPosition: (arg0: number | Vector2, arg1?: number) => Ellipse;
  setSize: (arg0: number, arg1: number) => Ellipse;
  contains: (arg0: number | Vector2, arg1?: number) => boolean;
  area: () => number;
  circumference: () => number;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
}

export type BSpline<T> = SplinePath<T> & {
  degree: number;
  knots: CurvePoints<T>;
  set: (arg0: T[], arg1: number, arg2: boolean) => any;
};
export type CurvePoints<T> = {
  size: number;
  items: T[];
  get: (arg0: number) => T;
  first: () => T;
  peek: () => T;
  add: (arg0: T) => void;
  clear: () => void;
};
export type SplinePath<T> = Path<T> & {
  controlPoints: T[];
  continuous: boolean;
  spanCount: number;
  valueAt: ((arg0: T, arg1: number) => T) &
    ((arg0: T, arg1: number, arg2: number) => T);
  derivativeAt: ((arg0: T, arg1: number) => T) &
    ((arg0: T, arg1: number, arg2: number) => T);
  nearest: ((arg0: T) => number) & ((arg0: T, arg1: number, arg2: number) => number);
  approximate: ((arg0: T) => number) &
    ((arg0: T, arg1: number) => number) &
    ((arg0: T, arg1: number, arg2: number) => number);
};
export type Path<T> = {
  valueAt: (arg0: T, arg1: number) => T;
  derivativeAt: (arg0: T, arg1: number) => T;
  approximate: (arg0: T) => number;
  locate: (arg0: T) => number;
  approxLength: (arg0: number) => number;
};
export type CatmullRomSpline<T> = SplinePath<T> & {
  set: (arg0: T[], arg1: boolean) => any;
};
export type Bezier<T> = Path<T> & {
  points: CurvePoints<T>;
  set: ((...arg0: T[]) => any) &
    ((arg0: T[]) => any) &
    ((arg0: T[] | CurvePoints<T>, arg1: number, arg2: number) => any);
};
export declare const GridPoint3: {
  new (arg0?: number | GridPoint3, arg1?: number, arg2?: number): GridPoint3;
};
export declare const GridPoint2: {
  new (arg0?: number | GridPoint2, arg1?: number): GridPoint2;
};
export declare const Ellipse: {
  new (
    arg0?: number | Vector2 | Circle | Ellipse,
    arg1?: number | Vector2,
    arg2?: number,
    arg3?: number
  ): Ellipse;
};
export declare const Circle: {
  new (
    arg0?: number | Vector2 | Circle,
    arg1?: number | Vector2,
    arg2?: number
  ): Circle;
};
export declare const BSpline: {
  new <T>(): BSpline<T>;
  new <T>(arg0: T[], arg1: number, arg2: boolean): BSpline<T>;
  calculate: (<T>(
    arg0: T,
    arg1: number,
    arg2: T[],
    arg3: number,
    arg4: boolean,
    arg5: T
  ) => T) &
    (<T>(
      arg0: T,
      arg1: number,
      arg2: number,
      arg3: T[],
      arg4: number,
      arg5: boolean,
      arg6: T
    ) => T);
  derivative: (<T>(
    arg0: T,
    arg1: number,
    arg2: T[],
    arg3: number,
    arg4: boolean,
    arg5: T
  ) => T) &
    (<T>(
      arg0: T,
      arg1: number,
      arg2: number,
      arg3: T[],
      arg4: number,
      arg5: boolean,
      arg6: T
    ) => T);
  cubic: (<T>(arg0: T, arg1: number, arg2: T[], arg3: boolean, arg4: T) => T) &
    (<T>(arg0: T, arg1: number, arg2: number, arg3: T[], arg4: boolean, arg5: T) => T);
  cubic_derivative: (<T>(
    arg0: T,
    arg1: number,
    arg2: T[],
    arg3: boolean,
    arg4: T
  ) => T) &
    (<T>(arg0: T, arg1: number, arg2: number, arg3: T[], arg4: boolean, arg5: T) => T);
};
export declare const CatmullRomSpline: {
  new <T>(): CatmullRomSpline<T>;
  new <T>(arg0: T[], arg1: boolean): CatmullRomSpline<T>;
  calculate: (<T>(arg0: T, arg1: number, arg2: T[], arg3: boolean, arg4: T) => T) &
    (<T>(arg0: T, arg1: number, arg2: number, arg3: T[], arg4: boolean, arg5: T) => T);
  derivative: (<T>(arg0: T, arg1: number, arg2: T[], arg3: boolean, arg4: T) => T) &
    (<T>(arg0: T, arg1: number, arg2: number, arg3: T[], arg4: boolean, arg5: T) => T);
};
export declare const Bezier: {
  new <T>(...arg0: T[]): Bezier<T>;
  new <T>(arg0: T[]): Bezier<T>;
  new <T>(arg0: T[] | CurvePoints<T>, arg1: number, arg2: number): Bezier<T>;
  linear: <T>(arg0: T, arg1: number, arg2: T, arg3: T, arg4: T) => T;
  linear_derivative: <T>(arg0: T, arg1: number, arg2: T, arg3: T, arg4: T) => T;
  quadratic: <T>(arg0: T, arg1: number, arg2: T, arg3: T, arg4: T, arg5: T) => T;
  quadratic_derivative: <T>(
    arg0: T,
    arg1: number,
    arg2: T,
    arg3: T,
    arg4: T,
    arg5: T
  ) => T;
  cubic: <T>(arg0: T, arg1: number, arg2: T, arg3: T, arg4: T, arg5: T, arg6: T) => T;
  cubic_derivative: <T>(
    arg0: T,
    arg1: number,
    arg2: T,
    arg3: T,
    arg4: T,
    arg5: T,
    arg6: T
  ) => T;
};
