// Generated from the ZX01 image descriptor table.
export interface Group {
  getX: (arg0?: number) => number;
  getY: (arg0?: number) => number;
  setX: (arg0: number, arg1?: number) => void;
  setY: (arg0: number, arg1?: number) => void;
  getTop: () => number;
  getRight: () => number;
  setPosition: (arg0: number, arg1: number, arg2?: number) => void;
  moveBy: (arg0: number, arg1: number) => void;
  setSize: (arg0: number, arg1: number) => void;
  sizeBy: (arg0: number, arg1?: number) => void;
  setBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  setScale: (arg0: number, arg1?: number) => void;
  scaleBy: (arg0: number, arg1?: number) => void;
  rotateBy: (arg0: number) => void;
  setOrigin: (arg0: number, arg1?: number) => void;
  setColor: ((arg0: SceneColor) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getColor: () => SceneColor;
  getWidth: () => number;
  getHeight: () => number;
  getOriginX: () => number;
  getOriginY: () => number;
  getScaleX: () => number;
  getScaleY: () => number;
  getRotation: () => number;
  setWidth: (arg0: number) => void;
  setHeight: (arg0: number) => void;
  setOriginX: (arg0: number) => void;
  setOriginY: (arg0: number) => void;
  setScaleX: (arg0: number) => void;
  setScaleY: (arg0: number) => void;
  setRotation: (arg0: number) => void;
  parentToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  localToParentCoordinates: <T extends SceneVector>(arg0: T) => T;
  stageToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  localToStageCoordinates: <T extends SceneVector>(arg0: T) => T;
  localToAscendantCoordinates: <T extends SceneVector>(
    arg0: Actor | null,
    arg1: T
  ) => T;
  localToActorCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  hasParent: () => boolean;
  remove: () => boolean;
  isDescendantOf: (arg0: Actor) => boolean;
  isAscendantOf: (arg0: Actor) => boolean;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  ancestorsVisible: () => boolean;
  ascendantsVisible: () => boolean;
  getTouchable: () => SceneEnum;
  setTouchable: (arg0: SceneEnum) => void;
  isTouchable: () => boolean;
  hit: (arg0: number, arg1: number, arg2: boolean) => Actor | null;
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  getUserObject: () => unknown;
  setUserObject: (arg0: unknown) => void;
  getDebug: () => boolean;
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getChildren: () => SceneChildren;
  hasChildren: () => boolean;
  getChild: (arg0: number) => Actor;
  addActor: (arg0: Actor) => void;
  addActorAt: (arg0: number, arg1: Actor) => void;
  addActorBefore: (arg0: Actor, arg1: Actor) => void;
  addActorAfter: (arg0: Actor, arg1: Actor) => void;
  removeActor: (arg0: Actor, arg1?: boolean) => boolean;
  removeActorAt: (arg0: number, arg1: boolean) => Actor;
  clearChildren: (arg0?: boolean) => void;
  findActor: (arg0: string) => Actor | null;
  swapActor: ((arg0: number, arg1: number) => boolean) &
    ((arg0: Actor, arg1: Actor) => boolean);
  setTransform: (arg0: boolean) => void;
  isTransform: () => boolean;
  getCullingArea: () => SceneBounds | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  setDebug: (arg0: boolean, arg1?: boolean) => void;
  debugAll: () => Group;
}

export interface SceneColor {
  r: number;
  g: number;
  b: number;
  a: number;
}

export interface SceneVector {
  x: number;
  y: number;
  set: (arg0: number, arg1: number) => SceneVector;
}

export interface SceneEnum {
  name: () => string;
  ordinal: () => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: SceneEnum) => number;
}

export interface SceneChildren {
  readonly size: number;
  get: (arg0: number) => Actor;
  indexOf: (arg0: Actor, arg1: boolean) => number;
  begin: () => Actor[];
  end: () => void;
}

export interface Actor {
  getX: (arg0?: number) => number;
  getY: (arg0?: number) => number;
  setX: (arg0: number, arg1?: number) => void;
  setY: (arg0: number, arg1?: number) => void;
  getTop: () => number;
  getRight: () => number;
  setPosition: (arg0: number, arg1: number, arg2?: number) => void;
  moveBy: (arg0: number, arg1: number) => void;
  setSize: (arg0: number, arg1: number) => void;
  sizeBy: (arg0: number, arg1?: number) => void;
  setBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  setScale: (arg0: number, arg1?: number) => void;
  scaleBy: (arg0: number, arg1?: number) => void;
  rotateBy: (arg0: number) => void;
  setOrigin: (arg0: number, arg1?: number) => void;
  setColor: ((arg0: SceneColor) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getColor: () => SceneColor;
  getWidth: () => number;
  getHeight: () => number;
  getOriginX: () => number;
  getOriginY: () => number;
  getScaleX: () => number;
  getScaleY: () => number;
  getRotation: () => number;
  setWidth: (arg0: number) => void;
  setHeight: (arg0: number) => void;
  setOriginX: (arg0: number) => void;
  setOriginY: (arg0: number) => void;
  setScaleX: (arg0: number) => void;
  setScaleY: (arg0: number) => void;
  setRotation: (arg0: number) => void;
  parentToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  localToParentCoordinates: <T extends SceneVector>(arg0: T) => T;
  stageToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  localToStageCoordinates: <T extends SceneVector>(arg0: T) => T;
  localToAscendantCoordinates: <T extends SceneVector>(
    arg0: Actor | null,
    arg1: T
  ) => T;
  localToActorCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  hasParent: () => boolean;
  remove: () => boolean;
  isDescendantOf: (arg0: Actor) => boolean;
  isAscendantOf: (arg0: Actor) => boolean;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  ancestorsVisible: () => boolean;
  ascendantsVisible: () => boolean;
  getTouchable: () => SceneEnum;
  setTouchable: (arg0: SceneEnum) => void;
  isTouchable: () => boolean;
  hit: (arg0: number, arg1: number, arg2: boolean) => Actor | null;
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  getUserObject: () => unknown;
  setUserObject: (arg0: unknown) => void;
  getDebug: () => boolean;
  setDebug: (arg0: boolean) => void;
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
}

export interface SceneBounds {
  x: number;
  y: number;
  width: number;
  height: number;
}

export interface TypeEnum {
  readonly touchDown: SceneEnum;
  readonly touchUp: SceneEnum;
  readonly touchDragged: SceneEnum;
  readonly mouseMoved: SceneEnum;
  readonly enter: SceneEnum;
  readonly exit: SceneEnum;
  readonly scrolled: SceneEnum;
  readonly keyDown: SceneEnum;
  readonly keyUp: SceneEnum;
  readonly keyTyped: SceneEnum;
  values: () => SceneEnum[];
  valueOf: (arg0: string) => SceneEnum;
}

export interface InputEvent {
  handle: () => void;
  stop: () => void;
  cancel: () => void;
  reset: () => void;
  getTarget: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getListenerActor: () => Actor | null;
  setListenerActor: (arg0: Actor | null) => void;
  getBubbles: () => boolean;
  setBubbles: (arg0: boolean) => void;
  isHandled: () => boolean;
  isStopped: () => boolean;
  isCancelled: () => boolean;
  isCapture: () => boolean;
  setCapture: (arg0: boolean) => void;
  getStageX: () => number;
  setStageX: (arg0: number) => void;
  getStageY: () => number;
  setStageY: (arg0: number) => void;
  getType: () => SceneEnum | null;
  setType: (arg0: SceneEnum | null) => void;
  getPointer: () => number;
  setPointer: (arg0: number) => void;
  getButton: () => number;
  setButton: (arg0: number) => void;
  getKeyCode: () => number;
  setKeyCode: (arg0: number) => void;
  getCharacter: () => number;
  setCharacter: (arg0: number | string) => void;
  getScrollAmountX: () => number;
  setScrollAmountX: (arg0: number) => void;
  getScrollAmountY: () => number;
  setScrollAmountY: (arg0: number) => void;
  getRelatedActor: () => Actor | null;
  setRelatedActor: (arg0: Actor | null) => void;
  toCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  isTouchFocusCancel: () => boolean;
  getTouchFocus: () => boolean;
  setTouchFocus: (arg0: boolean) => void;
  toString: () => string;
}

export interface Event {
  handle: () => void;
  stop: () => void;
  cancel: () => void;
  reset: () => void;
  getTarget: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getListenerActor: () => Actor | null;
  setListenerActor: (arg0: Actor | null) => void;
  getBubbles: () => boolean;
  setBubbles: (arg0: boolean) => void;
  isHandled: () => boolean;
  isStopped: () => boolean;
  isCancelled: () => boolean;
  isCapture: () => boolean;
  setCapture: (arg0: boolean) => void;
}

export declare const Group: { new (): Group };
export declare const Actor: { new (): Actor };
export declare const Type: TypeEnum;
export declare const InputEvent: { new (): InputEvent };
export declare const Event: { new (): Event };
