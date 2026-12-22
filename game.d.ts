// Generated from the ZX01 image descriptor table.
export interface FitViewport {
  update: (arg0: number, arg1: number, arg2?: boolean) => void;
  getWorldWidth: () => number;
  getWorldHeight: () => number;
  getScreenX: () => number;
  getScreenY: () => number;
  getScreenWidth: () => number;
  getScreenHeight: () => number;
  project: (arg0: Vector2) => Vector2;
  unproject: (arg0: Vector2) => Vector2;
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

export interface SpriteBatch {
  begin: () => void;
  draw: (
    arg0: Texture,
    arg1: number,
    arg2: number,
    arg3?: number,
    arg4?: number
  ) => void;
  flush: () => void;
  end: () => void;
  isDrawing: () => boolean;
  dispose: () => void;
  view: () => import("ziran").Element;
}

export interface Texture {
  getWidth: () => number;
  getHeight: () => number;
  dispose: () => void;
}

export interface Game {
  create: () => void;
  resize: (arg0: number, arg1: number) => void;
  render: () => void;
  pause: () => void;
  resume: () => void;
  dispose: () => void;
  setScreen: (arg0: Screen | null) => void;
  getScreen: () => Screen | null;
}

export interface Screen {
  show: () => void;
  hide: () => void;
  render: (arg0: number) => void;
  resize: (arg0: number, arg1: number) => void;
  pause: () => void;
  resume: () => void;
  dispose: () => void;
}

export interface ApplicationListener {
  create: () => void;
  resize: (arg0: number, arg1: number) => void;
  render: () => void;
  pause: () => void;
  resume: () => void;
  dispose: () => void;
}

export interface Host {
  frame: (arg0: number, arg1: number, arg2: number) => boolean;
  pointer: (arg0: number, arg1: number, arg2: boolean) => void;
  pause: () => void;
  resume: () => void;
  dispose: () => void;
}

export interface Services {
  graphics: {
    getWidth: () => number;
    getHeight: () => number;
    getDeltaTime: () => number;
  };
  input: {
    getX: () => number;
    getY: () => number;
    isTouched: () => boolean;
    justTouched: () => boolean;
  };
}

export declare const SpriteBatch: { new (arg0: FitViewport): SpriteBatch };
export declare const Texture: {
  new (arg0: import("ziran").Resource, arg1: number, arg2: number): Texture;
};
export declare const FitViewport: { new (arg0: number, arg1: number): FitViewport };
export declare const Game: { new (): Game };

export declare function createApplication(arg0: ApplicationListener): Host;

export declare const Gdx: Services;
