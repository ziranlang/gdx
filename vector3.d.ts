// Generated from the ZX01 image descriptor table.
export interface Vector3 {
  idt: (arg0: Vector3 | null) => boolean;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  x: number;
  y: number;
  z: number;
  set: (
    arg0: Vector3 | { x: number; y: number } | number[] | number,
    arg1?: number,
    arg2?: number
  ) => Vector3;
  cpy: () => Vector3;
  add: (arg0: Vector3 | number, arg1?: number, arg2?: number) => Vector3;
  sub: (arg0: Vector3 | number, arg1?: number, arg2?: number) => Vector3;
  scl: (arg0: Vector3 | number, arg1?: number, arg2?: number) => Vector3;
  nor: () => Vector3;
  len: () => number;
  len2: () => number;
  dst: (arg0: Vector3 | number, arg1?: number, arg2?: number) => number;
  dst2: (arg0: Vector3 | number, arg1?: number, arg2?: number) => number;
  dot: (arg0: Vector3 | number, arg1?: number, arg2?: number) => number;
  crs: (arg0: Vector3 | number, arg1?: number, arg2?: number) => Vector3;
  setZero: () => Vector3;
  lerp: (arg0: Vector3, arg1: number) => Vector3;
  interpolate: (
    arg0: Vector3,
    arg1: number,
    arg2: { apply: (arg0: number, arg1: number, arg2: number) => number }
  ) => Vector3;
  mulAdd: (arg0: Vector3, arg1: Vector3 | number) => Vector3;
  limit: (arg0: number) => Vector3;
  limit2: (arg0: number) => Vector3;
  clamp: (arg0: number, arg1: number) => Vector3;
  setLength: (arg0: number) => Vector3;
  setLength2: (arg0: number) => Vector3;
  isUnit: (arg0?: number) => boolean;
  isZero: (arg0?: number) => boolean;
  epsilonEquals: (
    arg0: Vector3 | number | null,
    arg1?: number,
    arg2?: number,
    arg3?: number
  ) => boolean;
  isOnLine: (arg0: Vector3, arg1?: number) => boolean;
  isCollinear: (arg0: Vector3, arg1?: number) => boolean;
  isCollinearOpposite: (arg0: Vector3, arg1?: number) => boolean;
  isPerpendicular: (arg0: Vector3, arg1?: number) => boolean;
  hasSameDirection: (arg0: Vector3) => boolean;
  hasOppositeDirection: (arg0: Vector3) => boolean;
}

export declare const Vector3: {
  new (
    arg0?: number | Vector3 | { x: number; y: number } | number[],
    arg1?: number,
    arg2?: number
  ): Vector3;
  X: Vector3;
  Y: Vector3;
  Z: Vector3;
  Zero: Vector3;
  One: Vector3;
  len: (arg0: number, arg1: number, arg2: number) => number;
  len2: (arg0: number, arg1: number, arg2: number) => number;
  dot: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => number;
  dst: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => number;
  dst2: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => number;
};
