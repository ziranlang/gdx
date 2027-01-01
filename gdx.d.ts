// Generated from the ZX01 image descriptor table.
export interface Vector2 {
  setToRandomDirection: () => Vector2;
  toString: () => string;
  fromString: (arg0: string) => Vector2;
  idt: (arg0: Vector2 | null) => boolean;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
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
  interpolate: (
    arg0: Vector2,
    arg1: number,
    arg2: { apply: (arg0: number) => number }
  ) => Vector2;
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
  mul: (arg0: { val: number[] }) => Vector2;
}

export interface Polyline {
  getVertices: () => number[];
  getTransformedVertices: () => number[];
  getBoundingRectangle: () => Rectangle;
  contains: ((arg0: Vector2) => boolean) & ((arg0: number, arg1: number) => boolean);
  dirty: () => void;
  setVertices: (arg0: number[]) => void;
  setOrigin: (arg0: number, arg1: number) => void;
  setPosition: (arg0: number, arg1: number) => void;
  translate: (arg0: number, arg1: number) => void;
  setRotation: (arg0: number) => void;
  rotate: (arg0: number) => void;
  setScale: (arg0: number, arg1: number) => void;
  scale: (arg0: number) => void;
  getX: () => number;
  getY: () => number;
  getOriginX: () => number;
  getOriginY: () => number;
  getScaleX: () => number;
  getScaleY: () => number;
  getRotation: () => number;
  getLength: () => number;
  getScaledLength: () => number;
  calculateLength: () => void;
  calculateScaledLength: () => void;
}

export interface Rectangle {
  x: number;
  y: number;
  width: number;
  height: number;
  toString: () => string;
  fromString: (arg0: string) => Rectangle;
  set: (
    arg0: Rectangle | number,
    arg1?: number,
    arg2?: number,
    arg3?: number
  ) => Rectangle;
  setPosition: (arg0: Vector2 | number, arg1?: number) => Rectangle;
  setSize: (arg0: number, arg1?: number) => Rectangle;
  setCenter: (arg0: Vector2 | number, arg1?: number) => Rectangle;
  getCenter: (arg0: Vector2) => Vector2;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  contains: (
    arg0: Vector2 | Rectangle | { x: number; y: number; radius: number } | number,
    arg1?: number
  ) => boolean;
  overlaps: (arg0: Rectangle) => boolean;
  area: () => number;
  perimeter: () => number;
  getPosition: (arg0: Vector2) => Vector2;
  getSize: (arg0: Vector2) => Vector2;
  getAspectRatio: () => number;
  merge: (arg0: Rectangle | Vector2 | Vector2[] | number, arg1?: number) => Rectangle;
  fitInside: (arg0: Rectangle) => Rectangle;
  fitOutside: (arg0: Rectangle) => Rectangle;
  getX: () => number;
  getY: () => number;
  getWidth: () => number;
  getHeight: () => number;
  setX: (arg0: number) => Rectangle;
  setY: (arg0: number) => Rectangle;
  setWidth: (arg0: number) => Rectangle;
  setHeight: (arg0: number) => Rectangle;
}

export interface Polygon {
  getVertices: () => number[];
  getTransformedVertices: () => number[];
  getBoundingRectangle: () => Rectangle;
  contains: ((arg0: Vector2) => boolean) & ((arg0: number, arg1: number) => boolean);
  dirty: () => void;
  setVertices: (arg0: number[]) => void;
  setOrigin: (arg0: number, arg1: number) => void;
  setPosition: (arg0: number, arg1: number) => void;
  translate: (arg0: number, arg1: number) => void;
  setRotation: (arg0: number) => void;
  rotate: (arg0: number) => void;
  setScale: (arg0: number, arg1: number) => void;
  scale: (arg0: number) => void;
  getX: () => number;
  getY: () => number;
  getOriginX: () => number;
  getOriginY: () => number;
  getScaleX: () => number;
  getScaleY: () => number;
  getRotation: () => number;
  area: () => number;
  getVertexCount: () => number;
  setVertex: (arg0: number, arg1: number, arg2: number) => void;
  getVertex: (arg0: number, arg1: Vector2) => Vector2;
  getCentroid: (arg0: Vector2) => Vector2;
  resetTransformations: () => void;
}

export interface Scaling {
  apply: (arg0: number, arg1: number, arg2: number, arg3: number) => Vector2;
}

export type GeometryUtils = object;

export interface VertexPath {
  getVertices: () => number[];
  getTransformedVertices: () => number[];
  getBoundingRectangle: () => Rectangle;
  contains: ((arg0: Vector2) => boolean) & ((arg0: number, arg1: number) => boolean);
  dirty: () => void;
  setVertices: (arg0: number[]) => void;
  setOrigin: (arg0: number, arg1: number) => void;
  setPosition: (arg0: number, arg1: number) => void;
  translate: (arg0: number, arg1: number) => void;
  setRotation: (arg0: number) => void;
  rotate: (arg0: number) => void;
  setScale: (arg0: number, arg1: number) => void;
  scale: (arg0: number) => void;
  getX: () => number;
  getY: () => number;
  getOriginX: () => number;
  getOriginY: () => number;
  getScaleX: () => number;
  getScaleY: () => number;
  getRotation: () => number;
}

export interface Shape2D {
  contains: (arg0: any, arg1?: number) => boolean;
}

export type Vector<T> = {
  cpy: () => T;
  len: () => number;
  len2: () => number;
  set: (arg0: T) => T;
  add: (arg0: T) => T;
  sub: (arg0: T) => T;
  scl: (arg0: number | T) => T;
  nor: () => T;
  dot: (arg0: T) => number;
  dst: (arg0: T) => number;
  dst2: (arg0: T) => number;
  limit: (arg0: number) => T;
  limit2: (arg0: number) => T;
  clamp: (arg0: number, arg1: number) => T;
  setLength: (arg0: number) => T;
  setLength2: (arg0: number) => T;
  lerp: (arg0: T, arg1: number) => T;
  interpolate: (arg0: T, arg1: number, arg2: { apply: (arg0: number) => number }) => T;
  setToRandomDirection: () => T;
  isUnit: (arg0?: number) => boolean;
  isZero: (arg0?: number) => boolean;
  isOnLine: (arg0: T, arg1?: number) => boolean;
  isCollinear: (arg0: T, arg1?: number) => boolean;
  isCollinearOpposite: (arg0: T, arg1?: number) => boolean;
  isPerpendicular: (arg0: T, arg1?: number) => boolean;
  hasSameDirection: (arg0: T) => boolean;
  hasOppositeDirection: (arg0: T) => boolean;
  epsilonEquals: (arg0: T, arg1: number) => boolean;
  mulAdd: (arg0: T, arg1: number | T) => T;
  setZero: () => T;
};
export declare const GeometryUtils: {
  polygonArea: (arg0: number[], arg1: number, arg2: number) => number;
  polygonCentroid: (
    arg0: number[],
    arg1: number,
    arg2: number,
    arg3: Vector2
  ) => Vector2;
  isClockwise: (arg0: number[], arg1: number, arg2: number) => boolean;
  isCCW: (arg0: number[], arg1: number, arg2: number) => boolean;
  ensureClockwise: ((arg0: number[]) => void) &
    ((arg0: number[], arg1: number, arg2: number) => void);
  ensureCCW: ((arg0: number[]) => void) &
    ((arg0: number[], arg1: number, arg2: number) => void);
  reverseVertices: (arg0: number[], arg1: number, arg2: number) => void;
  toBarycoord: (
    arg0: Vector2,
    arg1: Vector2,
    arg2: Vector2,
    arg3: Vector2,
    arg4: Vector2
  ) => Vector2;
  fromBarycoord: ((
    arg0: Vector2,
    arg1: Vector2,
    arg2: Vector2,
    arg3: Vector2,
    arg4: Vector2
  ) => Vector2) &
    ((arg0: Vector2, arg1: number, arg2: number, arg3: number) => number);
  barycoordInsideTriangle: (arg0: Vector2) => boolean;
  lowestPositiveRoot: (arg0: number, arg1: number, arg2: number) => number;
  colinear: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => boolean;
  triangleArea: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => number;
  triangleCircumcenter: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: Vector2
  ) => Vector2;
  triangleCircumradius: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => number;
  triangleQuality: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => number;
  triangleCentroid: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: Vector2
  ) => Vector2;
  quadrilateralCentroid: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: Vector2
  ) => Vector2;
};
export declare const Polyline: { new (arg0?: number[]): Polyline };
export declare const Polygon: { new (arg0?: number[]): Polygon };
export declare const Rectangle: {
  new (
    arg0?: number | Rectangle,
    arg1?: number,
    arg2?: number,
    arg3?: number
  ): Rectangle;
  readonly tmp: Rectangle;
  readonly tmp2: Rectangle;
};
export declare const Vector: object;
export declare const Shape2D: object;
export declare const Scaling: {
  new (): Scaling;
  readonly fit: Scaling;
  readonly contain: Scaling;
  readonly fill: Scaling;
  readonly fillX: Scaling;
  readonly fillY: Scaling;
  readonly stretch: Scaling;
  readonly stretchX: Scaling;
  readonly stretchY: Scaling;
  readonly none: Scaling;
};
export declare const Vector2: {
  new (arg0?: number | Vector2, arg1?: number): Vector2;
  X: Vector2;
  Y: Vector2;
  Zero: Vector2;
  One: Vector2;
  len: (arg0: number, arg1: number) => number;
  len2: (arg0: number, arg1: number) => number;
  dot: (arg0: number, arg1: number, arg2: number, arg3: number) => number;
  dst: (arg0: number, arg1: number, arg2: number, arg3: number) => number;
  dst2: (arg0: number, arg1: number, arg2: number, arg3: number) => number;
  angleDeg: (arg0: number, arg1: number) => number;
  angleRad: (arg0: number, arg1: number) => number;
};
