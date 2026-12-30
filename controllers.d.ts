// Generated from the ZX01 image descriptor table.
export interface FirstPersonCameraController {
  strafeLeftKey: number;
  strafeRightKey: number;
  forwardKey: number;
  backwardKey: number;
  upKey: number;
  downKey: number;
  autoUpdate: boolean;
  setVelocity: (arg0: number) => void;
  setDegreesPerPixel: (arg0: number) => void;
  update: (() => void) & ((arg0: number) => void);
  keyDown: (arg0: number) => boolean;
  keyUp: (arg0: number) => boolean;
  keyTyped: (arg0: string | number) => boolean;
  touchDown: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchUp: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchDragged: (arg0: number, arg1: number, arg2: number) => boolean;
  touchCancelled: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  mouseMoved: (arg0: number, arg1: number) => boolean;
  scrolled: (arg0: number, arg1: number) => boolean;
}

export type CameraInputController = any & {
  rotateButton: number;
  rotateAngle: number;
  translateButton: number;
  translateUnits: number;
  forwardButton: number;
  activateKey: number;
  alwaysScroll: boolean;
  scrollFactor: number;
  pinchZoomFactor: number;
  autoUpdate: boolean;
  target: any;
  translateTarget: boolean;
  forwardTarget: boolean;
  scrollTarget: boolean;
  forwardKey: number;
  backwardKey: number;
  rotateRightKey: number;
  rotateLeftKey: number;
  camera: any;
  update: () => void;
  setInvertedControls: (arg0: boolean) => void;
  zoom: (arg0: number) => boolean;
};

export interface AnimationController {
  readonly target: any;
  current: AnimationDesc | null;
  queued: AnimationDesc | null;
  queuedTransitionTime: number;
  previous: AnimationDesc | null;
  transitionCurrentTime: number;
  transitionTargetTime: number;
  inAction: boolean;
  paused: boolean;
  allowSameAnimation: boolean;
  update: (arg0: number) => void;
  setAnimation: ((arg0: string | null) => AnimationDesc) &
    ((arg0: string | null, arg1: number) => AnimationDesc) &
    ((arg0: string | null, arg1: AnimationListener | null) => AnimationDesc) &
    ((
      arg0: string | null,
      arg1: number,
      arg2: AnimationListener | null
    ) => AnimationDesc) &
    ((
      arg0: string | null,
      arg1: number,
      arg2: number,
      arg3: AnimationListener | null
    ) => AnimationDesc) &
    ((
      arg0: string | null,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: AnimationListener | null
    ) => AnimationDesc);
  animate: ((arg0: string | null, arg1: number) => AnimationDesc) &
    ((
      arg0: string | null,
      arg1: AnimationListener | null,
      arg2: number
    ) => AnimationDesc) &
    ((
      arg0: string | null,
      arg1: number,
      arg2: AnimationListener | null,
      arg3: number
    ) => AnimationDesc) &
    ((
      arg0: string | null,
      arg1: number,
      arg2: number,
      arg3: AnimationListener | null,
      arg4: number
    ) => AnimationDesc) &
    ((
      arg0: string | null,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: AnimationListener | null,
      arg6: number
    ) => AnimationDesc);
  queue: ((
    arg0: string | null,
    arg1: number,
    arg2: number,
    arg3: AnimationListener | null,
    arg4: number
  ) => AnimationDesc) &
    ((
      arg0: string | null,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: AnimationListener | null,
      arg6: number
    ) => AnimationDesc);
  action: ((
    arg0: string | null,
    arg1: number,
    arg2: number,
    arg3: AnimationListener | null,
    arg4: number
  ) => AnimationDesc) &
    ((
      arg0: string | null,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: AnimationListener | null,
      arg6: number
    ) => AnimationDesc);
}

export interface AnimationDesc {
  listener: AnimationListener | null;
  animation: any | null;
  speed: number;
  time: number;
  offset: number;
  duration: number;
  loopCount: number;
}

export interface AnimationListener {
  onEnd: (arg0: AnimationDesc) => void;
  onLoop: (arg0: AnimationDesc) => void;
}

export interface BaseAnimationController {
  readonly target: any;
}

export interface Transform {
  readonly translation: PoseVector;
  readonly rotation: PoseQuaternion;
  readonly scale: PoseVector;
  idt: () => Transform;
  reset: () => void;
  set: ((arg0: Transform) => Transform) &
    ((arg0: PoseVector, arg1: PoseQuaternion, arg2: PoseVector) => Transform);
  lerp: ((arg0: Transform, arg1: number) => Transform) &
    ((
      arg0: PoseVector,
      arg1: PoseQuaternion,
      arg2: PoseVector,
      arg3: number
    ) => Transform);
  toMatrix4: <T>(arg0: T) => T;
  toString: () => string;
}

export interface PoseVector {
  x: number;
  y: number;
  z: number;
  toString: () => string;
}

export interface PoseQuaternion {
  x: number;
  y: number;
  z: number;
  w: number;
  toString: () => string;
}

export declare const FirstPersonCameraController: {
  new (arg0: unknown): FirstPersonCameraController;
};
export declare const CameraInputController: {
  new (arg0: unknown): CameraInputController;
};
export declare const AnimationController: {
  new (arg0: any): AnimationController;
  readonly AnimationDesc: {};
  readonly AnimationListener: {};
};
export declare const BaseAnimationController: {
  new (arg0: any): BaseAnimationController;
  readonly Transform: { new (): Transform };
};
