// Generated from the ZX01 image descriptor table.
export interface SphericalHarmonics {
  readonly data: number[];
  set: ((arg0: number[]) => SphericalHarmonics) &
    ((arg0: AmbientCubemap) => SphericalHarmonics) &
    ((arg0: Color) => SphericalHarmonics) &
    ((arg0: number, arg1: number, arg2: number) => SphericalHarmonics);
}

export interface AmbientCubemap {
  readonly data: number[];
  set: ((arg0: number[]) => AmbientCubemap) &
    ((arg0: AmbientCubemap) => AmbientCubemap) &
    ((arg0: Color) => AmbientCubemap) &
    ((arg0: number, arg1: number, arg2: number) => AmbientCubemap);
  clear: () => AmbientCubemap;
  clamp: () => AmbientCubemap;
  getColor: (arg0: Color, arg1: number) => Color;
  toString: () => string;
  add: ((arg0: Color) => AmbientCubemap) &
    ((arg0: Color, arg1: Vector3) => AmbientCubemap) &
    ((arg0: Color, arg1: number, arg2: number, arg3: number) => AmbientCubemap) &
    ((arg0: number, arg1: number, arg2: number) => AmbientCubemap) &
    ((arg0: number, arg1: number, arg2: number, arg3: Vector3) => AmbientCubemap) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => AmbientCubemap) &
    ((arg0: Color, arg1: Vector3, arg2: Vector3, arg3?: number) => AmbientCubemap);
}

export interface Color {
  r: number;
  g: number;
  b: number;
  a: number;
  set: ((arg0: Color, arg1?: number) => Color) &
    ((arg0: number, arg1?: number, arg2?: number, arg3?: number) => Color);
  mul: (arg0: Color | number, arg1?: number, arg2?: number, arg3?: number) => Color;
  add: (arg0: Color | number, arg1?: number, arg2?: number, arg3?: number) => Color;
  sub: (arg0: Color | number, arg1?: number, arg2?: number, arg3?: number) => Color;
  clamp: () => Color;
  lerp: ((arg0: Color, arg1: number) => Color) &
    ((arg0: number, arg1: number, arg2: number, arg3: number, arg4: number) => Color);
  premultiplyAlpha: () => Color;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  toFloatBits: () => number;
  toIntBits: () => number;
  toString: () => string;
  cpy: () => Color;
}

export interface Vector3 {
  setToRandomDirection: () => Vector3;
  toString: () => string;
  fromString: (arg0: string) => Vector3;
  rotate: ((arg0: Vector3, arg1: number) => Vector3) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Vector3);
  rotateRad: ((arg0: Vector3, arg1: number) => Vector3) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Vector3);
  setFromSpherical: (arg0: number, arg1: number) => Vector3;
  slerp: (arg0: Vector3, arg1: number) => Vector3;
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
  mul: ((arg0: { x: number; y: number; z: number; w: number }) => Vector3) &
    ((arg0: { val: number[] }) => Vector3);
  traMul: (arg0: { val: number[] }) => Vector3;
  rot: (arg0: { val: number[] }) => Vector3;
  unrotate: (arg0: { val: number[] }) => Vector3;
  untransform: (arg0: { val: number[] }) => Vector3;
  prj: (arg0: { val: number[] }) => Vector3;
  mul4x3: (arg0: number[]) => Vector3;
}

export interface SpotLight {
  readonly color: Color;
  setColor: ((arg0: Color) => SpotLight) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => SpotLight);
  set: ((arg0: SpotLight) => SpotLight) &
    ((
      arg0: Color | null,
      arg1: Vector3 | null,
      arg2: Vector3 | null,
      arg3: number,
      arg4: number,
      arg5: number
    ) => SpotLight) &
    ((
      arg0: Color | null,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => SpotLight) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: Vector3 | null,
      arg4: Vector3 | null,
      arg5: number,
      arg6: number,
      arg7: number
    ) => SpotLight) &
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
      arg9: number,
      arg10: number,
      arg11: number
    ) => SpotLight);
  equals: (arg0: unknown) => boolean;
  readonly position: Vector3;
  setPosition: ((arg0: Vector3) => SpotLight) &
    ((arg0: number, arg1: number, arg2: number) => SpotLight);
  readonly direction: Vector3;
  setDirection: ((arg0: Vector3) => SpotLight) &
    ((arg0: number, arg1: number, arg2: number) => SpotLight);
  intensity: number;
  setIntensity: (arg0: number) => SpotLight;
  cutoffAngle: number;
  setCutoffAngle: (arg0: number) => SpotLight;
  exponent: number;
  setExponent: (arg0: number) => SpotLight;
  setTarget: (arg0: Vector3) => SpotLight;
}

export interface PointLight {
  readonly color: Color;
  setColor: ((arg0: Color) => PointLight) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => PointLight);
  set: ((arg0: PointLight) => PointLight) &
    ((arg0: Color | null, arg1: Vector3 | null, arg2: number) => PointLight) &
    ((
      arg0: Color | null,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => PointLight) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: Vector3 | null,
      arg4: number
    ) => PointLight) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => PointLight);
  equals: (arg0: unknown) => boolean;
  readonly position: Vector3;
  setPosition: ((arg0: Vector3) => PointLight) &
    ((arg0: number, arg1: number, arg2: number) => PointLight);
  intensity: number;
  setIntensity: (arg0: number) => PointLight;
}

export interface DirectionalLight {
  readonly color: Color;
  setColor: ((arg0: Color) => DirectionalLight) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => DirectionalLight);
  set: ((arg0: DirectionalLight) => DirectionalLight) &
    ((arg0: Color | null, arg1: Vector3 | null) => DirectionalLight) &
    ((
      arg0: Color | null,
      arg1: number,
      arg2: number,
      arg3: number
    ) => DirectionalLight) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: Vector3 | null
    ) => DirectionalLight) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => DirectionalLight);
  equals: (arg0: unknown) => boolean;
  readonly direction: Vector3;
  setDirection: ((arg0: Vector3) => DirectionalLight) &
    ((arg0: number, arg1: number, arg2: number) => DirectionalLight);
}

export type RayCastResult<T> = { readonly geometry?: T };
export type Collider<T> = {};
export type Octree<T> = {
  add: (arg0: T) => void;
  remove: (arg0: T) => void;
  update: (arg0: T) => void;
  getAll: <S extends OctreeResult<T>>(arg0: S) => S;
  query: <S extends OctreeResult<T>>(arg0: BoundingBox | Frustum, arg1: S) => S;
  rayCast: (arg0: Ray, arg1: RayCastResult<T>) => T | null;
  getNodesBoxes: <S extends OctreeResult<BoundingBox>>(arg0: S) => S;
};
export type OctreeResult<T> = { size: number; add: (arg0: T) => boolean };

export interface Ray {
  toString: () => string;
  mul: (arg0: { val: number[] }) => Ray;
  readonly origin: Vector3;
  readonly direction: Vector3;
  cpy: () => Ray;
  getEndPoint: (arg0: Vector3, arg1: number) => Vector3;
  set: ((arg0: Ray) => Ray) &
    ((arg0: Vector3, arg1: Vector3) => Ray) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => Ray);
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
}

export interface Frustum {
  readonly planes: Plane[];
  readonly planePoints: Vector3[];
  update: (arg0: { val: number[] }) => void;
  pointInFrustum: ((arg0: Vector3) => boolean) &
    ((arg0: number, arg1: number, arg2: number) => boolean);
  sphereInFrustum: ((arg0: Vector3, arg1: number) => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  sphereInFrustumWithoutNearFar: ((arg0: Vector3, arg1: number) => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  boundsInFrustum: ((arg0: BoundingBox | OrientedBoundingBox) => boolean) &
    ((arg0: Vector3, arg1: Vector3) => boolean) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => boolean);
}

export interface OrientedBoundingBox {
  readonly transform: { val: number[] };
  getVertices: () => Vector3[];
  getBounds: () => BoundingBox;
  getTransform: () => { val: number[] };
  setBounds: (arg0: BoundingBox) => void;
  setTransform: (arg0: { val: number[] }) => void;
  set: (arg0: BoundingBox, arg1: { val: number[] }) => OrientedBoundingBox;
  mul: (arg0: { val: number[] }) => void;
  contains: (arg0: Vector3 | BoundingBox | OrientedBoundingBox) => boolean;
  intersects: (arg0: BoundingBox | OrientedBoundingBox) => boolean;
  getCorner000: (arg0: Vector3) => Vector3;
  getCorner001: (arg0: Vector3) => Vector3;
  getCorner010: (arg0: Vector3) => Vector3;
  getCorner011: (arg0: Vector3) => Vector3;
  getCorner100: (arg0: Vector3) => Vector3;
  getCorner101: (arg0: Vector3) => Vector3;
  getCorner110: (arg0: Vector3) => Vector3;
  getCorner111: (arg0: Vector3) => Vector3;
}

export interface Plane {
  toString: () => string;
  readonly normal: Vector3;
  d: number;
  getNormal: () => Vector3;
  getD: () => number;
  distance: (arg0: Vector3) => number;
  isFrontFacing: (arg0: Vector3) => boolean;
  testPoint: ((arg0: Vector3) => PlaneSideValue) &
    ((arg0: number, arg1: number, arg2: number) => PlaneSideValue);
  set: ((arg0: Plane) => void) &
    ((arg0: Vector3, arg1: Vector3) => void) &
    ((arg0: Vector3, arg1: Vector3, arg2: Vector3) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void);
}

export interface PlaneSideValue {
  name: () => string;
  ordinal: () => number;
  equals: (arg0: unknown) => boolean;
  toString: () => string;
}

export interface BoundingBox {
  toString: () => string;
  readonly min: Vector3;
  readonly max: Vector3;
  set: ((arg0: BoundingBox) => BoundingBox) &
    ((arg0: Vector3, arg1: Vector3) => BoundingBox) &
    ((arg0: Vector3[]) => BoundingBox);
  mul: (arg0: { val: number[] }) => BoundingBox;
  ext: ((arg0: BoundingBox, arg1?: { val: number[] }) => BoundingBox) &
    ((arg0: Vector3, arg1?: number) => BoundingBox) &
    ((arg0: number, arg1: number, arg2: number) => BoundingBox);
  inf: () => BoundingBox;
  clr: () => BoundingBox;
  update: () => void;
  isValid: () => boolean;
  contains: (arg0: Vector3 | BoundingBox | OrientedBoundingBox) => boolean;
  intersects: (arg0: BoundingBox) => boolean;
  getCenterX: () => number;
  getCenterY: () => number;
  getCenterZ: () => number;
  getWidth: () => number;
  getHeight: () => number;
  getDepth: () => number;
  getMin: (arg0: Vector3) => Vector3;
  getMax: (arg0: Vector3) => Vector3;
  getCenter: (arg0: Vector3) => Vector3;
  getDimensions: (arg0: Vector3) => Vector3;
  getCorner000: (arg0: Vector3) => Vector3;
  getCorner001: (arg0: Vector3) => Vector3;
  getCorner010: (arg0: Vector3) => Vector3;
  getCorner011: (arg0: Vector3) => Vector3;
  getCorner100: (arg0: Vector3) => Vector3;
  getCorner101: (arg0: Vector3) => Vector3;
  getCorner110: (arg0: Vector3) => Vector3;
  getCorner111: (arg0: Vector3) => Vector3;
}

export type ShapeCollider<T> = {
  intersects: (arg0: BoundingBox | Frustum | Ray, arg1: T) => boolean | number;
};

export interface Segment {
  readonly a: Vector3;
  readonly b: Vector3;
  len: () => number;
  len2: () => number;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
}

export interface Sphere {
  readonly center: Vector3;
  radius: number;
  overlaps: (arg0: Sphere) => boolean;
  volume: () => number;
  surfaceArea: () => number;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
}

export interface PerspectiveCamera {
  readonly position: Vector3;
  readonly direction: Vector3;
  readonly up: Vector3;
  readonly projection: CameraMatrix;
  readonly view: CameraMatrix;
  readonly combined: CameraMatrix;
  readonly invProjectionView: CameraMatrix;
  readonly frustum: Frustum;
  near: number;
  far: number;
  viewportWidth: number;
  viewportHeight: number;
  update: (arg0?: boolean) => void;
  lookAt: ((arg0: Vector3) => void) &
    ((arg0: number, arg1: number, arg2: number) => void);
  normalizeUp: () => void;
  rotate: ((arg0: CameraMatrix) => void) &
    ((arg0: CameraRotation) => void) &
    ((arg0: Vector3, arg1: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  rotateAround: (arg0: Vector3, arg1: Vector3, arg2: number) => void;
  transform: (arg0: CameraMatrix) => void;
  translate: ((arg0: Vector3) => void) &
    ((arg0: number, arg1: number, arg2: number) => void);
  project: ((
    arg0: Vector3,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => Vector3) &
    ((arg0: Vector3) => Vector3);
  unproject: ((arg0: Vector3) => Vector3) &
    ((
      arg0: Vector3,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => Vector3);
  getPickRay: ((arg0: number, arg1: number) => Ray) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => Ray);
  fieldOfView: number;
}

export interface CameraMatrix {
  readonly val: number[];
}

export interface CameraRotation {
  x: number;
  y: number;
  z: number;
  w: number;
}

export interface OrthographicCamera {
  readonly position: Vector3;
  readonly direction: Vector3;
  readonly up: Vector3;
  readonly projection: CameraMatrix;
  readonly view: CameraMatrix;
  readonly combined: CameraMatrix;
  readonly invProjectionView: CameraMatrix;
  readonly frustum: Frustum;
  near: number;
  far: number;
  viewportWidth: number;
  viewportHeight: number;
  update: (arg0?: boolean) => void;
  lookAt: ((arg0: Vector3) => void) &
    ((arg0: number, arg1: number, arg2: number) => void);
  normalizeUp: () => void;
  rotateAround: (arg0: Vector3, arg1: Vector3, arg2: number) => void;
  transform: (arg0: CameraMatrix) => void;
  project: ((
    arg0: Vector3,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => Vector3) &
    ((arg0: Vector3) => Vector3);
  unproject: ((arg0: Vector3) => Vector3) &
    ((
      arg0: Vector3,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => Vector3);
  getPickRay: ((arg0: number, arg1: number) => Ray) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => Ray);
  zoom: number;
  setToOrtho: ((arg0: boolean) => void) &
    ((arg0: boolean, arg1: number, arg2: number) => void);
  rotate: ((arg0: number) => void) &
    ((arg0: CameraMatrix) => void) &
    ((arg0: CameraRotation) => void) &
    ((arg0: Vector3, arg1: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  translate: ((arg0: { x: number; y: number }) => void) &
    ((arg0: number, arg1: number, arg2?: number) => void);
}

export interface Vector4 {
  setToRandomDirection: () => Vector4;
  x: number;
  y: number;
  z: number;
  w: number;
  toString: () => string;
  fromString: (arg0: string) => Vector4;
  cpy: () => Vector4;
  setZero: () => Vector4;
  idt: (arg0: Vector4) => boolean;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  set: ((arg0: Vector4 | number[]) => Vector4) &
    ((arg0: { x: number; y: number }, arg1: number, arg2: number) => Vector4) &
    ((arg0: Vector3, arg1: number) => Vector4) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Vector4);
  add: ((arg0: Vector4 | number) => Vector4) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Vector4);
  sub: ((arg0: Vector4 | number) => Vector4) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Vector4);
  scl: ((arg0: Vector4 | number) => Vector4) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Vector4);
  mulAdd: (arg0: Vector4, arg1: Vector4 | number) => Vector4;
  lerp: (arg0: Vector4, arg1: number) => Vector4;
  interpolate: (
    arg0: Vector4,
    arg1: number,
    arg2: { apply: (arg0: number) => number }
  ) => Vector4;
  len: () => number;
  len2: () => number;
  nor: () => Vector4;
  clamp: (arg0: number, arg1: number) => Vector4;
  limit: (arg0: number) => Vector4;
  limit2: (arg0: number) => Vector4;
  setLength: (arg0: number) => Vector4;
  setLength2: (arg0: number) => Vector4;
  isUnit: (arg0?: number) => boolean;
  isZero: (arg0?: number) => boolean;
  hasSameDirection: (arg0: Vector4) => boolean;
  hasOppositeDirection: (arg0: Vector4) => boolean;
  epsilonEquals: ((arg0: Vector4 | null, arg1?: number) => boolean) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4?: number
    ) => boolean);
  dst: ((arg0: Vector4) => number) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => number);
  dst2: ((arg0: Vector4) => number) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => number);
  dot: ((arg0: Vector4) => number) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => number);
  isOnLine: (arg0: Vector4, arg1?: number) => boolean;
  isCollinear: (arg0: Vector4, arg1?: number) => boolean;
  isCollinearOpposite: (arg0: Vector4, arg1?: number) => boolean;
  isPerpendicular: (arg0: Vector4, arg1?: number) => boolean;
}

export interface Camera {
  readonly position: Vector3;
  readonly direction: Vector3;
  readonly up: Vector3;
  readonly projection: CameraMatrix;
  readonly view: CameraMatrix;
  readonly combined: CameraMatrix;
  readonly invProjectionView: CameraMatrix;
  readonly frustum: Frustum;
  near: number;
  far: number;
  viewportWidth: number;
  viewportHeight: number;
  update: (arg0?: boolean) => void;
  lookAt: ((arg0: Vector3) => void) &
    ((arg0: number, arg1: number, arg2: number) => void);
  normalizeUp: () => void;
  rotate: ((arg0: CameraMatrix) => void) &
    ((arg0: CameraRotation) => void) &
    ((arg0: Vector3, arg1: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  rotateAround: (arg0: Vector3, arg1: Vector3, arg2: number) => void;
  transform: (arg0: CameraMatrix) => void;
  translate: ((arg0: Vector3) => void) &
    ((arg0: number, arg1: number, arg2: number) => void);
  project: ((
    arg0: Vector3,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => Vector3) &
    ((arg0: Vector3) => Vector3);
  unproject: ((arg0: Vector3) => Vector3) &
    ((
      arg0: Vector3,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => Vector3);
  getPickRay: ((arg0: number, arg1: number) => Ray) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => Ray);
}

export declare const SphericalHarmonics: {
  new (): SphericalHarmonics;
  new (arg0: number[]): SphericalHarmonics;
};
export declare const AmbientCubemap: {
  new (): AmbientCubemap;
  new (arg0: number[] | AmbientCubemap): AmbientCubemap;
};
export declare const SpotLight: { new (): SpotLight };
export declare const PointLight: { new (): PointLight };
export declare const DirectionalLight: { new (): DirectionalLight };
export declare const RayCastResult: { new <T>(): RayCastResult<T> };
export declare const Collider: { readonly prototype: Collider<unknown> };
export declare const Octree: {
  new <T>(
    arg0: Vector3,
    arg1: Vector3,
    arg2: number,
    arg3: number,
    arg4: ShapeCollider<T>
  ): Octree<T>;
  new <T>(
    arg0: Vector3,
    arg1: Vector3,
    arg2: number,
    arg3: number,
    arg4: Collider<T>
  ): Octree<T>;
};
export declare const BoundingBox: {
  new (): BoundingBox;
  new (arg0: BoundingBox): BoundingBox;
  new (arg0: Vector3, arg1: Vector3): BoundingBox;
};
export declare const Ray: { new (): Ray; new (arg0: Vector3, arg1: Vector3): Ray };
export declare const Segment: {
  new (arg0: Vector3, arg1: Vector3): Segment;
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ): Segment;
};
export declare const Sphere: { new (arg0: Vector3, arg1: number): Sphere };
export declare const Plane: {
  new (): Plane;
  new (arg0: Vector3, arg1: Vector3 | number): Plane;
  new (arg0: Vector3, arg1: Vector3, arg2: Vector3): Plane;
};
export declare const Frustum: { new (): Frustum };
export declare const PerspectiveCamera: {
  new (): PerspectiveCamera;
  new (arg0: number, arg1: number, arg2: number): PerspectiveCamera;
};
export declare const OrthographicCamera: {
  new (): OrthographicCamera;
  new (arg0: number, arg1: number): OrthographicCamera;
};
export declare const Camera: { new (): any };
export declare const OrientedBoundingBox: {
  new (): OrientedBoundingBox;
  new (arg0: BoundingBox, arg1?: { val: number[] }): OrientedBoundingBox;
};
export declare const Vector4: {
  new (): Vector4;
  new (arg0: Vector4 | number[]): Vector4;
  new (arg0: { x: number; y: number }, arg1: number, arg2: number): Vector4;
  new (arg0: Vector3, arg1: number): Vector4;
  new (arg0: number, arg1: number, arg2: number, arg3: number): Vector4;
  readonly X: Vector4;
  readonly Y: Vector4;
  readonly Z: Vector4;
  readonly W: Vector4;
  readonly Zero: Vector4;
  readonly One: Vector4;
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
  dst: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => number;
  dst2: (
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
