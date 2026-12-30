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

export interface DelaunayTriangulator {
  computeTriangles: ((arg0: number[] | FloatPolygon, arg1: boolean) => PointResult) &
    ((arg0: number[], arg1: number, arg2: number, arg3: boolean) => PointResult);
  trim: (
    arg0: MeshIndices,
    arg1: number[],
    arg2: number[],
    arg3: number,
    arg4: number
  ) => void;
}

export interface PointResult {
  items: number[];
  size: number;
  get: (arg0: number) => number;
  first: () => number;
  peek: () => number;
  clear: () => void;
  toArray: () => number[];
  toString: () => string;
  readonly ordered: boolean;
  removeIndex: (arg0: number) => number;
}

export interface MeshIndices {
  items: number[];
  size: number;
  removeIndex: (arg0: number) => number;
}

export interface FloatPolygon {
  items: number[];
  size: number;
}

export interface ShewchukExactPredicates {
  orient2d: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => number;
  orient2dfast: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => number;
  orient3d: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number,
    arg10: number,
    arg11: number
  ) => number;
  orient3dfast: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number,
    arg10: number,
    arg11: number
  ) => number;
  incircle: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => number;
  incirclefast: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => number;
  insphere: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number,
    arg10: number,
    arg11: number,
    arg12: number,
    arg13: number,
    arg14: number
  ) => number;
  inspherefast: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number,
    arg10: number,
    arg11: number,
    arg12: number,
    arg13: number,
    arg14: number
  ) => number;
}

export interface EarClippingTriangulator {
  computeTriangles: ((arg0: number[] | FloatPolygon) => PointResult) &
    ((arg0: number[], arg1: number, arg2: number) => PointResult);
}

export interface ConvexHull {
  computePolygon: ((arg0: number[] | FloatPolygon, arg1: boolean) => PointResult) &
    ((arg0: number[], arg1: number, arg2: number, arg3: boolean) => PointResult);
  computeIndices: ((
    arg0: number[] | FloatPolygon,
    arg1: boolean,
    arg2: boolean
  ) => PointResult) &
    ((
      arg0: number[],
      arg1: number,
      arg2: number,
      arg3: boolean,
      arg4: boolean
    ) => PointResult);
}

export interface Bresenham2 {
  line: ((arg0: GridPoint2, arg1: GridPoint2) => LinePoints) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => LinePoints) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: { obtain: () => GridPoint2 },
      arg5: LinePoints
    ) => LinePoints);
}

export interface LinePoints {
  size: number;
  items: GridPoint2[];
  add: (arg0: GridPoint2) => void;
  get: (arg0: number) => GridPoint2;
  first: () => GridPoint2;
  peek: () => GridPoint2;
  clear: () => void;
}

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

export interface SplitTriangle {
  front: number[];
  back: number[];
  numFront: number;
  numBack: number;
  total: number;
  toString: () => string;
}

export interface MinimumTranslationVector {
  normal: Vector2;
  depth: number;
}

export interface HitPlane {
  normal: HitPoint;
  d: number;
}

export interface HitPoint {
  x: number;
  y: number;
  z: number;
}

export interface IntersectionPolygon {
  getTransformedVertices: () => number[];
}

export interface ClipResult {
  getVertices: () => number[];
  setVertices: (arg0: number[]) => void;
  resetTransformations: () => void;
}

export interface HitRay {
  origin: HitPoint;
  direction: HitPoint;
}

export interface HitBox {
  min: HitPoint;
  max: HitPoint;
}

export interface HitOrientedBox {
  getBounds: () => HitBox;
  getTransform: () => { val: number[] };
}

export interface HitFrustum {
  planePoints: HitPoint[];
}

export interface IntersectionPoints {
  size: number;
  get: (arg0: number) => Vector2;
  peek: () => Vector2;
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

export declare const GridPoint3: {
  new (arg0?: number | GridPoint3, arg1?: number, arg2?: number): GridPoint3;
};
export declare const GridPoint2: {
  new (arg0?: number | GridPoint2, arg1?: number): GridPoint2;
};
export declare const DelaunayTriangulator: { new (): DelaunayTriangulator };
export declare const ShewchukExactPredicates: { new (): ShewchukExactPredicates };
export declare const EarClippingTriangulator: { new (): EarClippingTriangulator };
export declare const ConvexHull: { new (): ConvexHull };
export declare const Bresenham2: { new (): Bresenham2 };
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
export declare const Path: {};
export declare const SplitTriangle: { new (arg0: number): SplitTriangle };
export declare const MinimumTranslationVector: { new (): MinimumTranslationVector };
export declare const Intersector: {
  splitTriangle: (arg0: number[], arg1: HitPlane, arg2: SplitTriangle) => void;
  intersectPolygons: ((
    arg0: IntersectionPolygon,
    arg1: IntersectionPolygon,
    arg2: ClipResult | null
  ) => boolean) &
    ((arg0: FloatPolygon, arg1: FloatPolygon) => boolean);
  intersectPolygonEdges: (arg0: FloatPolygon, arg1: FloatPolygon) => boolean;
  overlapConvexPolygons: ((
    arg0: IntersectionPolygon,
    arg1: IntersectionPolygon,
    arg2?: MinimumTranslationVector | null
  ) => boolean) &
    ((
      arg0: number[],
      arg1: number[],
      arg2: MinimumTranslationVector | null
    ) => boolean) &
    ((
      arg0: number[],
      arg1: number,
      arg2: number,
      arg3: number[],
      arg4: number,
      arg5: number,
      arg6: MinimumTranslationVector | null
    ) => boolean);
  intersectSegmentCircle: ((
    arg0: Vector2,
    arg1: Vector2,
    arg2: Circle,
    arg3: MinimumTranslationVector | null
  ) => boolean) &
    ((arg0: Vector2, arg1: Vector2, arg2: Vector2, arg3: number) => boolean);
  isPointInTriangle: ((
    arg0: HitPoint,
    arg1: HitPoint,
    arg2: HitPoint,
    arg3: HitPoint
  ) => boolean) &
    ((arg0: Vector2, arg1: Vector2, arg2: Vector2, arg3: Vector2) => boolean) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number
    ) => boolean);
  intersectSegmentPlane: (
    arg0: HitPoint,
    arg1: HitPoint,
    arg2: HitPlane,
    arg3: HitPoint
  ) => boolean;
  intersectLinePlane: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: HitPlane,
    arg7: HitPoint | null
  ) => number;
  intersectRayPlane: (arg0: HitRay, arg1: HitPlane, arg2: HitPoint | null) => boolean;
  intersectPlanes: (
    arg0: HitPlane,
    arg1: HitPlane,
    arg2: HitPlane,
    arg3: HitPoint
  ) => boolean;
  intersectBoundsPlaneFast: ((arg0: HitBox, arg1: HitPlane) => boolean) &
    ((arg0: HitPoint, arg1: HitPoint, arg2: HitPoint, arg3: number) => boolean);
  intersectRayTriangle: (
    arg0: HitRay,
    arg1: HitPoint,
    arg2: HitPoint,
    arg3: HitPoint,
    arg4: HitPoint | null
  ) => boolean;
  intersectRayTriangles: ((
    arg0: HitRay,
    arg1: number[] | HitPoint[],
    arg2: HitPoint | null
  ) => boolean) &
    ((
      arg0: HitRay,
      arg1: number[],
      arg2: number[],
      arg3: number,
      arg4: HitPoint | null
    ) => boolean);
  intersectRaySphere: (
    arg0: HitRay,
    arg1: HitPoint,
    arg2: number,
    arg3: HitPoint | null
  ) => boolean;
  intersectRayBounds: (arg0: HitRay, arg1: HitBox, arg2: HitPoint | null) => boolean;
  intersectRayBoundsFast: ((arg0: HitRay, arg1: HitBox) => boolean) &
    ((arg0: HitRay, arg1: HitPoint, arg2: HitPoint) => boolean);
  intersectRayOrientedBounds: ((
    arg0: HitRay,
    arg1: HitBox,
    arg2: { val: number[] },
    arg3: HitPoint | null
  ) => boolean) &
    ((arg0: HitRay, arg1: HitOrientedBox, arg2: HitPoint | null) => boolean);
  intersectRayOrientedBoundsFast: ((
    arg0: HitRay,
    arg1: HitBox,
    arg2: { val: number[] }
  ) => boolean) &
    ((arg0: HitRay, arg1: HitOrientedBox) => boolean);
  intersectFrustumBounds: (arg0: HitFrustum, arg1: HitBox | HitOrientedBox) => boolean;
  hasOverlap: (arg0: HitPoint[], arg1: HitPoint[], arg2: HitPoint[]) => boolean;
  pointLineSide: ((arg0: Vector2, arg1: Vector2, arg2: Vector2) => number) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => number);
  isPointInPolygon: ((arg0: IntersectionPoints, arg1: Vector2) => boolean) &
    ((
      arg0: number[],
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => boolean);
  distanceLinePoint: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => number;
  distanceSegmentPoint: ((arg0: Vector2, arg1: Vector2, arg2: Vector2) => number) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => number);
  nearestSegmentPoint: ((
    arg0: Vector2,
    arg1: Vector2,
    arg2: Vector2,
    arg3: Vector2
  ) => Vector2) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: Vector2
    ) => Vector2);
  intersectLines: ((
    arg0: Vector2,
    arg1: Vector2,
    arg2: Vector2,
    arg3: Vector2,
    arg4: Vector2 | null
  ) => boolean) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: Vector2 | null
    ) => boolean);
  intersectSegments: ((
    arg0: Vector2,
    arg1: Vector2,
    arg2: Vector2,
    arg3: Vector2,
    arg4: Vector2 | null
  ) => boolean) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: Vector2 | null
    ) => boolean);
  intersectRayRay: (
    arg0: Vector2,
    arg1: Vector2,
    arg2: Vector2,
    arg3: Vector2
  ) => number;
  intersectSegmentRectangle: ((
    arg0: Vector2,
    arg1: Vector2,
    arg2: Rectangle
  ) => boolean) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: Rectangle
    ) => boolean);
  intersectLinePolygon: (
    arg0: Vector2,
    arg1: Vector2,
    arg2: IntersectionPolygon
  ) => boolean;
  intersectSegmentPolygon: (
    arg0: Vector2,
    arg1: Vector2,
    arg2: IntersectionPolygon
  ) => boolean;
  intersectRectangles: (arg0: Rectangle, arg1: Rectangle, arg2: Rectangle) => boolean;
  overlaps: ((arg0: Circle, arg1: Circle | Rectangle) => boolean) &
    ((arg0: Rectangle, arg1: Rectangle) => boolean);
};
