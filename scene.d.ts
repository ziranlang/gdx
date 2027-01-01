// Generated from the ZX01 image descriptor table.
export interface VerticalGroup {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  debugAll: () => Group;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  setRound: (arg0: boolean) => void;
  getColumns: () => number;
  padTop: (arg0: number) => VerticalGroup;
  getPadTop: () => number;
  padLeft: (arg0: number) => VerticalGroup;
  getPadLeft: () => number;
  padBottom: (arg0: number) => VerticalGroup;
  getPadBottom: () => number;
  padRight: (arg0: number) => VerticalGroup;
  getPadRight: () => number;
  space: (arg0: number) => VerticalGroup;
  getSpace: () => number;
  wrapSpace: (arg0: number) => VerticalGroup;
  getWrapSpace: () => number;
  fill: (arg0?: number) => VerticalGroup;
  getFill: () => number;
  reverse: (arg0?: boolean) => VerticalGroup;
  getReverse: () => boolean;
  expand: (arg0?: boolean) => VerticalGroup;
  getExpand: () => boolean;
  wrap: (arg0?: boolean) => VerticalGroup;
  getWrap: () => boolean;
  grow: () => VerticalGroup;
  pad: ((arg0: number) => VerticalGroup) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => VerticalGroup);
  getAlign: () => number;
  align: (arg0: number) => VerticalGroup;
  columnAlign: (arg0: number) => VerticalGroup;
  center: () => VerticalGroup;
  columnCenter: () => VerticalGroup;
  top: () => VerticalGroup;
  columnTop: () => VerticalGroup;
  bottom: () => VerticalGroup;
  columnBottom: () => VerticalGroup;
  left: () => VerticalGroup;
  columnLeft: () => VerticalGroup;
  right: () => VerticalGroup;
  columnRight: () => VerticalGroup;
}

export interface Actor {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
}

export interface SceneBounds {
  x: number;
  y: number;
  width: number;
  height: number;
}

export interface Stage {
  pools: any;
  actorRemoved: (arg0: Actor) => void;
  isInsideViewport: (arg0: number, arg1: number) => boolean;
  act: (arg0?: number) => void;
  draw: () => void;
  dispose: () => void;
  getActionsRequestRendering: () => boolean;
  setActionsRequestRendering: (arg0: boolean) => void;
  setDebugAll: (arg0: boolean) => void;
  setDebugInvisible: (arg0: boolean) => void;
  isDebugAll: () => boolean;
  setDebugUnderMouse: (arg0: boolean) => void;
  setDebugParentUnderMouse: (arg0: boolean) => void;
  setDebugTableUnderMouse: (arg0: boolean | SceneEnum | null) => void;
  getDebugColor: () => any;
  calculateScissors: (arg0: SceneBounds, arg1: SceneBounds) => void;
  touchDown: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchUp: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchDragged: (arg0: number, arg1: number, arg2: number) => boolean;
  touchCancelled: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  mouseMoved: (arg0: number, arg1: number) => boolean;
  scrolled: (arg0: number, arg1: number) => boolean;
  keyDown: (arg0: number) => boolean;
  keyUp: (arg0: number) => boolean;
  keyTyped: (arg0: number | string) => boolean;
  addTouchFocus: (
    arg0: EventListener,
    arg1: Actor,
    arg2: Actor,
    arg3: number,
    arg4: number
  ) => void;
  removeTouchFocus: (
    arg0: EventListener,
    arg1: Actor,
    arg2: Actor,
    arg3: number,
    arg4: number
  ) => void;
  cancelTouchFocus: (arg0?: Actor) => void;
  cancelTouchFocusExcept: (arg0: EventListener | null, arg1: Actor | null) => void;
  getRoot: () => Group;
  setRoot: (arg0: Group) => void;
  getActors: () => any;
  addActor: (arg0: Actor) => void;
  addAction: (arg0: SceneAction) => void;
  getKeyboardFocus: () => Actor | null;
  getScrollFocus: () => Actor | null;
  setKeyboardFocus: (arg0: Actor | null) => boolean;
  setScrollFocus: (arg0: Actor | null) => boolean;
  unfocus: (arg0: Actor) => void;
  unfocusAll: () => void;
  clear: () => void;
  hit: (arg0: number, arg1: number, arg2: boolean) => Actor | null;
  getWidth: () => number;
  getHeight: () => number;
  getBatch: () => any;
  getCamera: () => any;
  getViewport: () => any;
  setViewport: (arg0: any) => void;
  stageToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToStageCoordinates: <T extends SceneVector>(arg0: T) => T;
  toScreenCoordinates: <T extends SceneVector>(arg0: T, arg1: unknown) => T;
  addListener: (arg0: EventListener) => boolean;
  removeListener: (arg0: EventListener) => boolean;
  addCaptureListener: (arg0: EventListener) => boolean;
  removeCaptureListener: (arg0: EventListener) => boolean;
}

export interface SceneEnum {
  name: () => string;
  ordinal: () => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: SceneEnum) => number;
}

export interface EventListener {
  handle: (arg0: Event) => boolean;
}

export interface Group {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  debugAll: () => Group;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
}

export interface SceneVector {
  x: number;
  y: number;
  set: (arg0: number, arg1: number) => SceneVector;
}

export interface SceneColor {
  r: number;
  g: number;
  b: number;
  a: number;
}

export interface SceneAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
}

export interface HorizontalGroup {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  debugAll: () => Group;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  setRound: (arg0: boolean) => void;
  getRows: () => number;
  padTop: (arg0: number) => HorizontalGroup;
  getPadTop: () => number;
  padLeft: (arg0: number) => HorizontalGroup;
  getPadLeft: () => number;
  padBottom: (arg0: number) => HorizontalGroup;
  getPadBottom: () => number;
  padRight: (arg0: number) => HorizontalGroup;
  getPadRight: () => number;
  space: (arg0: number) => HorizontalGroup;
  getSpace: () => number;
  wrapSpace: (arg0: number) => HorizontalGroup;
  getWrapSpace: () => number;
  fill: (arg0?: number) => HorizontalGroup;
  getFill: () => number;
  reverse: (arg0?: boolean) => HorizontalGroup;
  getReverse: () => boolean;
  expand: (arg0?: boolean) => HorizontalGroup;
  getExpand: () => boolean;
  wrap: (arg0?: boolean) => HorizontalGroup;
  getWrap: () => boolean;
  wrapReverse: (arg0?: boolean) => HorizontalGroup;
  getWrapReverse: () => boolean;
  grow: () => HorizontalGroup;
  pad: ((arg0: number) => HorizontalGroup) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => HorizontalGroup);
  getAlign: () => number;
  align: (arg0: number) => HorizontalGroup;
  rowAlign: (arg0: number) => HorizontalGroup;
  center: () => HorizontalGroup;
  rowCenter: () => HorizontalGroup;
  top: () => HorizontalGroup;
  rowTop: () => HorizontalGroup;
  bottom: () => HorizontalGroup;
  rowBottom: () => HorizontalGroup;
  left: () => HorizontalGroup;
  rowLeft: () => HorizontalGroup;
  right: () => HorizontalGroup;
  rowRight: () => HorizontalGroup;
}

export type Node<N = any, V = any, A extends Actor = Actor> = {
  addToTree: (arg0: Tree<N, V>, arg1: number) => number;
  removeFromTree: (arg0: Tree<N, V>, arg1: number) => void;
  setExpanded: (arg0: boolean) => void;
  isExpanded: () => boolean;
  add: (arg0: N) => void;
  addAll: (arg0: SelectionArray<N>) => void;
  insert: (arg0: number, arg1: N) => void;
  remove: (() => void) & ((arg0: N) => void);
  clearChildren: () => void;
  getTree: () => Tree<N, V> | null;
  setActor: (arg0: A) => void;
  getActor: () => A;
  getChildren: () => any;
  hasChildren: () => boolean;
  updateChildren: () => void;
  getParent: () => N | null;
  setIcon: (arg0: SceneDrawable | null) => void;
  getIcon: () => any | null;
  getValue: () => V | null;
  setValue: (arg0: V | null) => void;
  getLevel: () => number;
  findNode: (arg0: V | null) => N | null;
  collapseAll: () => void;
  expandAll: () => void;
  expandTo: () => void;
  isSelectable: () => boolean;
  setSelectable: (arg0: boolean) => void;
  findExpandedValues: (arg0: SelectionArray<V>) => void;
  restoreExpandedValues: (arg0: SelectionArray<V>) => void;
  getHeight: () => number;
  isAscendantOf: (arg0: N | null) => boolean;
  isDescendantOf: (arg0: N | null) => boolean;
};

export interface SceneDrawable {
  getMinWidth: () => number;
  getMinHeight: () => number;
  getTopHeight: () => number;
  getBottomHeight: () => number;
  getLeftWidth: () => number;
  getRightWidth: () => number;
}

export type SelectionArray<T> = {
  size: number;
  get: (arg0: number) => T;
  add: (arg0: T) => void;
  peek: () => T;
  swap: (arg0: number, arg1: number) => void;
  toString: () => string;
};
export type Tree<N = any, V = any> = {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  debugAll: () => Group;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  drawBackground: (arg0: any, arg1: number) => void;
  drawIcons: (
    arg0: any,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: N | null,
    arg6: any,
    arg7: number,
    arg8: number
  ) => number;
  drawSelection: (
    arg0: N,
    arg1: any,
    arg2: any,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number
  ) => void;
  drawOver: (
    arg0: N,
    arg1: any,
    arg2: any,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number
  ) => void;
  drawExpandIcon: (arg0: N, arg1: any, arg2: any, arg3: number, arg4: number) => void;
  drawIcon: (arg0: N, arg1: any, arg2: any, arg3: number, arg4: number) => void;
  getExpandIcon: (arg0: N, arg1: number) => any;
  setStyle: (arg0: SceneTreeStyle | null) => void;
  getStyle: () => SceneTreeStyle;
  add: (arg0: N) => void;
  insert: (arg0: number, arg1: N) => void;
  remove: (() => boolean) & ((arg0: N) => void);
  getNodeAt: (arg0: number) => N | null;
  getSelection: () => Selection<N>;
  getSelectedNode: () => N | null;
  getSelectedValue: () => V | null;
  getRootNodes: () => any;
  getNodes: () => any;
  updateRootNodes: () => void;
  getOverNode: () => N | null;
  getOverValue: () => V | null;
  setOverNode: (arg0: N | null) => void;
  setPadding: ((arg0: number) => void) & ((arg0: number, arg1: number) => void);
  setIndentSpacing: (arg0: number) => void;
  getIndentSpacing: () => number;
  setYSpacing: (arg0: number) => void;
  getYSpacing: () => number;
  setIconSpacing: (arg0: number, arg1: number) => void;
  findExpandedValues: (arg0: SelectionArray<V>) => void;
  restoreExpandedValues: (arg0: SelectionArray<V>) => void;
  findNode: (arg0: V | null) => N | null;
  collapseAll: () => void;
  expandAll: () => void;
  getClickListener: () => ClickListener;
};

export interface SceneTreeStyle {
  plus: any;
  minus: any;
  plusOver: any;
  minusOver: any;
  over: any;
  selection: any;
  background: any;
}

export interface ClickListener {
  handle: (arg0: Event) => boolean;
  touchDown: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  touchUp: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  touchDragged: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  mouseMoved: (arg0: InputEvent, arg1: number, arg2: number) => boolean;
  enter: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  exit: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  scrolled: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  keyDown: (arg0: InputEvent, arg1: number) => boolean;
  keyUp: (arg0: InputEvent, arg1: number) => boolean;
  keyTyped: (arg0: InputEvent, arg1: number | string) => boolean;
  cancel: () => void;
  getButton: () => number;
  setButton: (arg0: number) => void;
  getTapSquareSize: () => number;
  setTapSquareSize: (arg0: number) => void;
  getTouchDownX: () => number;
  getTouchDownY: () => number;
  clicked: (arg0: InputEvent, arg1: number, arg2: number) => void;
  isPressed: () => boolean;
  isOver: (() => boolean) & ((arg0: Actor, arg1: number, arg2: number) => boolean);
  inTapSquare: (() => boolean) & ((arg0: number, arg1: number) => boolean);
  invalidateTapSquare: () => void;
  getPressedButton: () => number;
  getPressedPointer: () => number;
  getTapCount: () => number;
  setTapCount: (arg0: number) => void;
  setTapCountInterval: (arg0: number) => void;
  isVisualPressed: () => boolean;
  setVisualPressed: (arg0: boolean) => void;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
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

export type Selection<T> = {
  changed: () => void;
  items: () => any;
  iterator: () => SelectionIterator<T>;
  toString: () => string;
  toArray: (arg0?: any) => any;
  size: () => number;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  hasItems: () => boolean;
  first: () => T | null;
  getLastSelected: () => T | null;
  contains: (arg0: T | null) => boolean;
  add: (arg0: T | null) => void;
  remove: (arg0: T | null) => void;
  choose: (arg0: T | null) => void;
  set: (arg0: T | null) => void;
  addAll: (arg0: SelectionArray<T>) => void;
  setAll: (arg0: SelectionArray<T>) => void;
  removeAll: (arg0: SelectionArray<T>) => void;
  clear: () => void;
  setActor: (arg0: Actor | null) => void;
  fireChangeEvent: () => boolean;
  isDisabled: () => boolean;
  setDisabled: (arg0: boolean) => void;
  getToggle: () => boolean;
  setToggle: (arg0: boolean) => void;
  getMultiple: () => boolean;
  setMultiple: (arg0: boolean) => void;
  getRequired: () => boolean;
  setRequired: (arg0: boolean) => void;
  getProgrammaticChangeEvents: () => boolean;
  setProgrammaticChangeEvents: (arg0: boolean) => void;
};
export type SelectionIterator<T> = {
  next: () => T;
  remove: () => void;
  hasNext: () => boolean;
};

export interface Skin {
  getDrawable: (arg0: string) => any;
  dispose: () => void;
  getJsonLoader: (arg0: any) => any;
  getJsonClassTags: () => any;
  add: (arg0: string, arg1: unknown, arg2?: unknown) => void;
  remove: (arg0: string, arg1: unknown) => void;
  get: ((arg0: unknown) => any) & ((arg0: string, arg1: unknown) => any);
  optional: (arg0: string, arg1: unknown) => any;
  has: (arg0: string, arg1: unknown) => boolean;
  getAll: (arg0: unknown) => any;
  find: (arg0: unknown) => string | null;
  getColor: (arg0: string) => any;
  getTiledDrawable: (arg0: string) => any;
  getPatch: (arg0: string) => any;
  getSprite: (arg0: string) => any;
  newDrawable: ((arg0: string | SceneDrawable, arg1?: SceneColor) => any) &
    ((
      arg0: string | SceneDrawable,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => any);
  getFont: (arg0: string) => any;
  scale: (arg0: SceneDrawable) => void;
  setScale: (arg0: number) => void;
  setEnabled: (arg0: Actor | Styleable, arg1: boolean) => void;
  setEnabledReflection: (arg0: Actor, arg1: boolean) => void;
  getAtlas: () => any | null;
  addRegions: (arg0: unknown) => void;
  load: (arg0: unknown) => void;
  getRegion: (arg0: string) => any;
  getRegions: (arg0: string) => any | null;
}

export type Styleable<T = any> = { getStyle: () => any; setStyle: (arg0: any) => void };

export interface SceneTooltipStyle {
  label: any;
  background: any;
  wrapWidth: number;
}

export type TextTooltip = Tooltip<Label> & {
  newLabel: (arg0: string | null, arg1: any) => Label;
  setStyle: (arg0: SceneTooltipStyle | null) => void;
  getStyle: () => SceneTooltipStyle;
};

export interface Label {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  computePrefSize: (arg0: any) => void;
  getBitmapFontCache: () => any;
  setStyle: (arg0: SceneLabelStyle | null) => void;
  getStyle: () => SceneLabelStyle;
  getText: () => any;
  setText: ((arg0: number) => boolean) & ((arg0: string | SceneText | null) => void);
  textEquals: (arg0: string | SceneText) => boolean;
  getGlyphLayout: () => any;
  getFontScaleX: () => number;
  getFontScaleY: () => number;
  setFontScale: (arg0: number, arg1?: number) => void;
  setFontScaleX: (arg0: number) => void;
  setFontScaleY: (arg0: number) => void;
  setAlignment: (arg0: number, arg1?: number) => void;
  getLabelAlign: () => number;
  getLineAlign: () => number;
  getWrap: () => boolean;
  setWrap: (arg0: boolean) => void;
  setEllipsis: (arg0: string | boolean | null) => void;
  getJustify: () => any;
  setJustify: (arg0: SceneEnum | null) => void;
  draw: (arg0: unknown, arg1: number) => void;
}

export interface SceneLabelStyle {
  font: any;
  fontColor: any;
  background: any;
}

export interface SceneText {
  toString: () => string;
}

export interface TooltipManager {
  initialTime: number;
  subsequentTime: number;
  resetTime: number;
  maxWidth: number;
  offsetX: number;
  offsetY: number;
  edgeDistance: number;
  enabled: boolean;
  animations: boolean;
  touchDown: (arg0: Tooltip) => void;
  enter: (arg0: Tooltip) => void;
  hide: (arg0: Tooltip) => void;
  hideAll: () => void;
  instant: () => void;
  showAction: (arg0: Tooltip) => void;
  hideAction: (arg0: Tooltip) => void;
}

export type Tooltip<T extends Actor = Actor> = {
  handle: (arg0: Event) => boolean;
  touchDown: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  touchUp: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  touchDragged: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  mouseMoved: (arg0: InputEvent, arg1: number, arg2: number) => boolean;
  enter: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  exit: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  scrolled: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  keyDown: (arg0: InputEvent, arg1: number) => boolean;
  keyUp: (arg0: InputEvent, arg1: number) => boolean;
  keyTyped: (arg0: InputEvent, arg1: number | string) => boolean;
  getManager: () => TooltipManager;
  getContainer: () => Container;
  setActor: (arg0: T | null) => void;
  getActor: () => T;
  setInstant: (arg0: boolean) => void;
  setAlways: (arg0: boolean) => void;
  setTouchIndependent: (arg0: boolean) => void;
  hide: () => void;
};
export type Container<T = Actor> = {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  debugAll: () => Group;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  drawBackground: (arg0: any, arg1: number, arg2: number, arg3: number) => void;
  getActor: () => T | null;
  setActor: (arg0: T | null) => void;
  getBackground: () => any | null;
  setBackground: ((arg0: SceneDrawable | null) => void) &
    ((arg0: SceneDrawable | null, arg1: boolean) => void);
  background: (arg0: SceneDrawable | null) => Container<T>;
  clip: (() => Container<T>) & ((arg0: boolean) => Container<T>);
  getClip: () => boolean;
  setClip: (arg0: boolean) => void;
  setRound: (arg0: boolean) => void;
  minWidth: (arg0: number | Value) => Container<T>;
  minHeight: (arg0: number | Value) => Container<T>;
  getMinHeightValue: () => Value;
  prefWidth: (arg0: number | Value) => Container<T>;
  getPrefWidthValue: () => Value;
  prefHeight: (arg0: number | Value) => Container<T>;
  getPrefHeightValue: () => Value;
  maxWidth: (arg0: number | Value) => Container<T>;
  getMaxWidthValue: () => Value;
  maxHeight: (arg0: number | Value) => Container<T>;
  getMaxHeightValue: () => Value;
  padTop: (arg0: number | Value) => Container<T>;
  getPadTop: () => number;
  getPadTopValue: () => Value;
  padLeft: (arg0: number | Value) => Container<T>;
  getPadLeft: () => number;
  getPadLeftValue: () => Value;
  padBottom: (arg0: number | Value) => Container<T>;
  getPadBottom: () => number;
  getPadBottomValue: () => Value;
  padRight: (arg0: number | Value) => Container<T>;
  getPadRight: () => number;
  getPadRightValue: () => Value;
  width: (arg0: number | Value) => Container<T>;
  height: (arg0: number | Value) => Container<T>;
  size: ((arg0: number | Value) => Container<T>) &
    ((arg0: number, arg1: number) => Container<T>) &
    ((arg0: Value, arg1: Value) => Container<T>);
  minSize: ((arg0: number | Value) => Container<T>) &
    ((arg0: number, arg1: number) => Container<T>) &
    ((arg0: Value, arg1: Value) => Container<T>);
  prefSize: ((arg0: number | Value) => Container<T>) &
    ((arg0: number, arg1: number) => Container<T>) &
    ((arg0: Value, arg1: Value) => Container<T>);
  maxSize: ((arg0: number | Value) => Container<T>) &
    ((arg0: number, arg1: number) => Container<T>) &
    ((arg0: Value, arg1: Value) => Container<T>);
  pad: ((arg0: number | Value) => Container<T>) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Container<T>) &
    ((arg0: Value, arg1: Value, arg2: Value, arg3: Value) => Container<T>);
  fill: (() => Container<T>) &
    ((arg0: boolean) => Container<T>) &
    ((arg0: number, arg1: number) => Container<T>) &
    ((arg0: boolean, arg1: boolean) => Container<T>);
  fillX: () => Container<T>;
  fillY: () => Container<T>;
  getPadX: () => number;
  getFillX: () => number;
  getPadY: () => number;
  getFillY: () => number;
  center: () => Container<T>;
  left: () => Container<T>;
  top: () => Container<T>;
  right: () => Container<T>;
  bottom: () => Container<T>;
  align: (arg0: number) => Container<T>;
  getAlign: () => number;
};

export interface Value {
  get: (() => number) & ((arg0: Actor | null) => number);
}

export interface ActorGestureListener {
  handle: (arg0: Event) => boolean;
  touchDown: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  touchUp: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  tap: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  longPress: (arg0: Actor, arg1: number, arg2: number) => boolean;
  fling: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  pan: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  panStop: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  zoom: (arg0: InputEvent, arg1: number, arg2: number) => void;
  pinch: (
    arg0: InputEvent,
    arg1: ScenePoint,
    arg2: ScenePoint,
    arg3: ScenePoint,
    arg4: ScenePoint
  ) => void;
  getGestureDetector: () => any;
  getTouchDownTarget: () => Actor | null;
}

export interface ScenePoint {
  x: number;
  y: number;
}

export interface ScrollPane {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  debugAll: () => Group;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  addCaptureListener: (() => void) & ((arg0: EventListener) => boolean);
  getFlickScrollListener: () => ActorGestureListener;
  addScrollListener: () => void;
  drawScrollBars: (
    arg0: any,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  scrollX: (arg0: number) => void;
  scrollY: (arg0: number) => void;
  visualScrollX: (arg0: number) => void;
  visualScrollY: (arg0: number) => void;
  getMouseWheelX: () => number;
  getMouseWheelY: () => number;
  smoothScroll: (arg0: number, arg1: number) => number;
  getActor: () => Actor | null;
  setActor: (arg0: Actor | null) => void;
  getWidget: () => Actor | null;
  cancelTouchFocus: () => void;
  setCancelTouchFocus: (arg0: boolean) => void;
  setWidget: (arg0: Actor | null) => void;
  getStyle: () => ScrollStyle;
  setStyle: (arg0: ScrollStyle) => void;
  getScrollX: () => number;
  getScrollY: () => number;
  setScrollX: (arg0: number) => void;
  setScrollY: (arg0: number) => void;
  getMaxX: () => number;
  getMaxY: () => number;
  getScrollWidth: () => number;
  getScrollHeight: () => number;
  getScrollBarWidth: () => number;
  getScrollBarHeight: () => number;
  getScrollPercentX: () => number;
  getScrollPercentY: () => number;
  setScrollPercentX: (arg0: number) => void;
  setScrollPercentY: (arg0: number) => void;
  getVisualScrollX: () => number;
  getVisualScrollY: () => number;
  getVisualScrollPercentX: () => number;
  getVisualScrollPercentY: () => number;
  updateVisualScroll: () => void;
  setScrollingDisabled: (arg0: boolean, arg1: boolean) => void;
  isScrollingDisabledX: () => boolean;
  isScrollingDisabledY: () => boolean;
  isScrollX: () => boolean;
  isScrollY: () => boolean;
  isLeftEdge: () => boolean;
  isRightEdge: () => boolean;
  isTopEdge: () => boolean;
  isBottomEdge: () => boolean;
  setForceScroll: (arg0: boolean, arg1: boolean) => void;
  isForceScrollX: () => boolean;
  isForceScrollY: () => boolean;
  setOverscroll: (arg0: boolean, arg1: boolean) => void;
  setupOverscroll: (arg0: number, arg1: number, arg2: number) => void;
  getOverscrollDistance: () => number;
  setFadeScrollBars: (arg0: boolean) => void;
  getFadeScrollBars: () => boolean;
  setupFadeScrollBars: (arg0: number, arg1: number) => void;
  setScrollbarsVisible: (arg0: boolean) => void;
  setScrollbarsOnTop: (arg0: boolean) => void;
  setScrollBarPositions: (arg0: boolean, arg1: boolean) => void;
  setScrollBarTouch: (arg0: boolean) => void;
  setVariableSizeKnobs: (arg0: boolean) => void;
  getVariableSizeKnobs: () => boolean;
  setFlickScroll: (arg0: boolean) => void;
  setFlickScrollTapSquareSize: (arg0: number) => void;
  setSmoothScrolling: (arg0: boolean) => void;
  setClamp: (arg0: boolean) => void;
  setFlingTime: (arg0: number) => void;
  fling: (arg0: number, arg1: number, arg2: number) => void;
  isFlinging: () => boolean;
  isDragging: () => boolean;
  isPanning: () => boolean;
  cancel: () => void;
  setVelocityX: (arg0: number) => void;
  setVelocityY: (arg0: number) => void;
  getVelocityX: () => number;
  getVelocityY: () => number;
  scrollTo: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4?: boolean,
    arg5?: boolean
  ) => void;
}

export interface ScrollStyle {
  background: SceneDrawable | null;
  corner: SceneDrawable | null;
  hScroll: SceneDrawable | null;
  hScrollKnob: SceneDrawable | null;
  vScroll: SceneDrawable | null;
  vScrollKnob: SceneDrawable | null;
}

export interface DragScrollListener {
  handle: (arg0: Event) => boolean;
  touchDown: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  touchUp: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  touchDragged: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  mouseMoved: (arg0: InputEvent, arg1: number, arg2: number) => boolean;
  enter: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  exit: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  scrolled: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  keyDown: (arg0: InputEvent, arg1: number) => boolean;
  keyUp: (arg0: InputEvent, arg1: number) => boolean;
  keyTyped: (arg0: InputEvent, arg1: number | string) => boolean;
  cancel: () => void;
  getButton: () => number;
  setButton: (arg0: number) => void;
  getTapSquareSize: () => number;
  setTapSquareSize: (arg0: number) => void;
  getTouchDownX: () => number;
  getTouchDownY: () => number;
  getDragDistance: () => number;
  isDragging: () => boolean;
  drag: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  dragStart: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  dragStop: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  getDeltaX: () => number;
  getDragStartX: () => number;
  getStageTouchDownX: () => number;
  getDragX: () => number;
  setDragStartX: (arg0: number) => void;
  getDeltaY: () => number;
  getDragStartY: () => number;
  getStageTouchDownY: () => number;
  getDragY: () => number;
  setDragStartY: (arg0: number) => void;
  setup: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  setPadding: (arg0: number, arg1: number) => void;
  isAbove: (arg0: number) => boolean;
  isBelow: (arg0: number) => boolean;
  scroll: (arg0: number) => void;
}

export interface DragAndDrop {
  addSource: (arg0: Source) => void;
  removeSource: (arg0: Source) => void;
  addTarget: (arg0: Target) => void;
  removeTarget: (arg0: Target) => void;
  clear: () => void;
  cancelTouchFocusExcept: (arg0: Source) => void;
  setTapSquareSize: (arg0: number) => void;
  setButton: (arg0: number) => void;
  setDragActorPosition: (arg0: number, arg1: number) => void;
  setTouchOffset: (arg0: number, arg1: number) => void;
  isDragging: () => boolean;
  getDragActor: () => Actor | null;
  getDragPayload: () => Payload | null;
  getDragSource: () => Source | null;
  setDragTime: (arg0: number) => void;
  getDragTime: () => number;
  isDragValid: () => boolean;
  setCancelTouchFocus: (arg0: boolean) => void;
  setKeepWithinStage: (arg0: boolean) => void;
}

export interface Source {
  getActor: () => Actor;
  dragStart: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number
  ) => Payload | null;
  drag: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  dragStop: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Payload | null,
    arg5: Target | null
  ) => void;
}

export interface Payload {
  getObject: () => unknown;
  setObject: (arg0: unknown) => void;
  getDragActor: () => Actor | null;
  setDragActor: (arg0: Actor | null) => void;
  getValidDragActor: () => Actor | null;
  setValidDragActor: (arg0: Actor | null) => void;
  getInvalidDragActor: () => Actor | null;
  setInvalidDragActor: (arg0: Actor | null) => void;
}

export interface Target {
  getActor: () => Actor;
  drag: (
    arg0: Source,
    arg1: Payload,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  drop: (arg0: Source, arg1: Payload, arg2: number, arg3: number, arg4: number) => void;
  reset: (arg0: Source, arg1: Payload) => void;
}

export interface SceneWindowStyle {
  background: any;
  titleFont: any;
  titleFontColor: any;
  stageBackground: any;
}

export interface Dialog {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  drawBackground: (arg0: any, arg1: number, arg2: number, arg3: number) => void;
  add: ((arg0: string, arg1?: string, arg2?: string | SceneColor) => Cell) &
    ((arg0?: Actor | null) => Cell) &
    ((arg0: Actor[]) => Table) &
    ((arg0: Actor, arg1: Actor, ...arg2: Actor[]) => Table);
  stack: ((...arg0: Actor[]) => Cell) & ((arg0: Actor[]) => Cell);
  getCell: (arg0: Actor) => Cell | null;
  getCells: () => any;
  row: () => Cell;
  defaults: () => Cell;
  columnDefaults: (arg0: number) => Cell;
  reset: () => void;
  getRows: () => number;
  getColumns: () => number;
  getRow: (arg0: number) => number;
  getColumnWidth: (arg0: number) => number;
  getColumnMinWidth: (arg0: number) => number;
  getColumnPrefWidth: (arg0: number) => number;
  getRowHeight: (arg0: number) => number;
  getRowMinHeight: (arg0: number) => number;
  getRowPrefHeight: (arg0: number) => number;
  getSkin: () => Skin | null;
  setSkin: (arg0: TableSkin | null) => void;
  getBackground: () => any | null;
  setBackground: (arg0: SceneDrawable | string | null) => void;
  background: (arg0: SceneDrawable | string | null) => Table;
  pad: ((arg0: number | Value) => Table) &
    ((
      arg0: number | Value,
      arg1: number | Value,
      arg2: number | Value,
      arg3: number | Value
    ) => Table);
  padTop: (arg0: number | Value) => Table;
  padLeft: (arg0: number | Value) => Table;
  padBottom: (arg0: number | Value) => Table;
  padRight: (arg0: number | Value) => Table;
  getPadTopValue: () => Value;
  getPadLeftValue: () => Value;
  getPadBottomValue: () => Value;
  getPadRightValue: () => Value;
  getPadTop: () => number;
  getPadLeft: () => number;
  getPadBottom: () => number;
  getPadRight: () => number;
  getPadX: () => number;
  getPadY: () => number;
  align: (arg0: number) => Table;
  getAlign: () => number;
  center: () => Table;
  left: () => Table;
  top: () => Table;
  right: () => Table;
  bottom: () => Table;
  setRound: (arg0: boolean) => void;
  setClip: (arg0: boolean) => void;
  clip: (arg0?: boolean) => Table;
  getClip: () => boolean;
  debug: (arg0?: SceneEnum) => Table;
  debugTable: () => Table;
  debugCell: () => Table;
  debugActor: () => Table;
  debugAll: () => Table;
  getTableDebug: () => SceneEnum;
  edge: number;
  dragging: boolean;
  newLabel: (arg0: string, arg1: any) => Label;
  drawStageBackground: (
    arg0: any,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  setStyle: (arg0: SceneWindowStyle | null) => void;
  getStyle: () => SceneWindowStyle;
  keepWithinStage: () => void;
  setKeepWithinStage: (arg0: boolean) => void;
  isMovable: () => boolean;
  setMovable: (arg0: boolean) => void;
  isModal: () => boolean;
  setModal: (arg0: boolean) => void;
  isResizable: () => boolean;
  setResizable: (arg0: boolean) => void;
  setResizeBorder: (arg0: number) => void;
  isDragging: () => boolean;
  getTitleTable: () => Table;
  getTitleLabel: () => Label;
  ignoreTouchDown: InputListener;
  getContentTable: () => Table;
  getButtonTable: () => Table;
  text: ((arg0: Label) => Dialog) &
    ((arg0: string | null, arg1?: SceneLabelStyle) => Dialog);
  button: ((arg0: Button, arg1?: unknown) => Dialog) &
    ((arg0: string | null, arg1?: unknown, arg2?: SceneTextStyle) => Dialog);
  show: (arg0: Stage, arg1?: SceneAction | null) => Dialog;
  hide: (arg0?: SceneAction | null) => void;
  setObject: (arg0: Actor, arg1: unknown) => void;
  key: (arg0: number, arg1: unknown) => Dialog;
  result: (arg0: unknown) => void;
  cancel: () => void;
}

export interface TableSkin {
  getDrawable: (arg0: string) => any;
}

export interface Table {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  drawBackground: (arg0: any, arg1: number, arg2: number, arg3: number) => void;
  add: ((arg0: string, arg1?: string, arg2?: string | SceneColor) => Cell) &
    ((arg0?: Actor | null) => Cell) &
    ((arg0: Actor[]) => Table) &
    ((arg0: Actor, arg1: Actor, ...arg2: Actor[]) => Table);
  stack: ((...arg0: Actor[]) => Cell) & ((arg0: Actor[]) => Cell);
  getCell: (arg0: Actor) => Cell | null;
  getCells: () => any;
  row: () => Cell;
  defaults: () => Cell;
  columnDefaults: (arg0: number) => Cell;
  reset: () => void;
  getRows: () => number;
  getColumns: () => number;
  getRow: (arg0: number) => number;
  getColumnWidth: (arg0: number) => number;
  getColumnMinWidth: (arg0: number) => number;
  getColumnPrefWidth: (arg0: number) => number;
  getRowHeight: (arg0: number) => number;
  getRowMinHeight: (arg0: number) => number;
  getRowPrefHeight: (arg0: number) => number;
  getSkin: () => Skin | null;
  setSkin: (arg0: TableSkin | null) => void;
  getBackground: () => any | null;
  setBackground: (arg0: SceneDrawable | string | null) => void;
  background: (arg0: SceneDrawable | string | null) => Table;
  pad: ((arg0: number | Value) => Table) &
    ((
      arg0: number | Value,
      arg1: number | Value,
      arg2: number | Value,
      arg3: number | Value
    ) => Table);
  padTop: (arg0: number | Value) => Table;
  padLeft: (arg0: number | Value) => Table;
  padBottom: (arg0: number | Value) => Table;
  padRight: (arg0: number | Value) => Table;
  getPadTopValue: () => Value;
  getPadLeftValue: () => Value;
  getPadBottomValue: () => Value;
  getPadRightValue: () => Value;
  getPadTop: () => number;
  getPadLeft: () => number;
  getPadBottom: () => number;
  getPadRight: () => number;
  getPadX: () => number;
  getPadY: () => number;
  align: (arg0: number) => Table;
  getAlign: () => number;
  center: () => Table;
  left: () => Table;
  top: () => Table;
  right: () => Table;
  bottom: () => Table;
  setRound: (arg0: boolean) => void;
  setClip: (arg0: boolean) => void;
  clip: (arg0?: boolean) => Table;
  getClip: () => boolean;
  debug: (arg0?: SceneEnum) => Table;
  debugTable: () => Table;
  debugCell: () => Table;
  debugActor: () => Table;
  debugAll: () => Table;
  getTableDebug: () => SceneEnum;
}

export interface InputListener {
  handle: (arg0: Event) => boolean;
  touchDown: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  touchUp: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  touchDragged: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  mouseMoved: (arg0: InputEvent, arg1: number, arg2: number) => boolean;
  enter: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  exit: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  scrolled: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  keyDown: (arg0: InputEvent, arg1: number) => boolean;
  keyUp: (arg0: InputEvent, arg1: number) => boolean;
  keyTyped: (arg0: InputEvent, arg1: number | string) => boolean;
}

export interface Button {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  drawBackground: (arg0: any, arg1: number, arg2: number, arg3: number) => void;
  add: ((arg0: string, arg1?: string, arg2?: string | SceneColor) => Cell) &
    ((arg0?: Actor | null) => Cell) &
    ((arg0: Actor[]) => Table) &
    ((arg0: Actor, arg1: Actor, ...arg2: Actor[]) => Table);
  stack: ((...arg0: Actor[]) => Cell) & ((arg0: Actor[]) => Cell);
  getCell: (arg0: Actor) => Cell | null;
  getCells: () => any;
  row: () => Cell;
  defaults: () => Cell;
  columnDefaults: (arg0: number) => Cell;
  reset: () => void;
  getRows: () => number;
  getColumns: () => number;
  getRow: (arg0: number) => number;
  getColumnWidth: (arg0: number) => number;
  getColumnMinWidth: (arg0: number) => number;
  getColumnPrefWidth: (arg0: number) => number;
  getRowHeight: (arg0: number) => number;
  getRowMinHeight: (arg0: number) => number;
  getRowPrefHeight: (arg0: number) => number;
  getSkin: () => Skin | null;
  setSkin: (arg0: TableSkin | null) => void;
  getBackground: () => any | null;
  setBackground: (arg0: SceneDrawable | string | null) => void;
  background: (arg0: SceneDrawable | string | null) => Table;
  pad: ((arg0: number | Value) => Table) &
    ((
      arg0: number | Value,
      arg1: number | Value,
      arg2: number | Value,
      arg3: number | Value
    ) => Table);
  padTop: (arg0: number | Value) => Table;
  padLeft: (arg0: number | Value) => Table;
  padBottom: (arg0: number | Value) => Table;
  padRight: (arg0: number | Value) => Table;
  getPadTopValue: () => Value;
  getPadLeftValue: () => Value;
  getPadBottomValue: () => Value;
  getPadRightValue: () => Value;
  getPadTop: () => number;
  getPadLeft: () => number;
  getPadBottom: () => number;
  getPadRight: () => number;
  getPadX: () => number;
  getPadY: () => number;
  align: (arg0: number) => Table;
  getAlign: () => number;
  center: () => Table;
  left: () => Table;
  top: () => Table;
  right: () => Table;
  bottom: () => Table;
  setRound: (arg0: boolean) => void;
  setClip: (arg0: boolean) => void;
  clip: (arg0?: boolean) => Table;
  getClip: () => boolean;
  debug: (arg0?: SceneEnum) => Table;
  debugTable: () => Table;
  debugCell: () => Table;
  debugActor: () => Table;
  debugAll: () => Table;
  getTableDebug: () => SceneEnum;
  getBackgroundDrawable: () => any | null;
  setChecked: (arg0: boolean) => void;
  toggle: () => void;
  isChecked: () => boolean;
  isPressed: () => boolean;
  isOver: () => boolean;
  getClickListener: () => ClickListener;
  isDisabled: () => boolean;
  setDisabled: (arg0: boolean) => void;
  setProgrammaticChangeEvents: (arg0: boolean) => void;
  getProgrammaticChangeEvents: () => boolean;
  setStyle: (arg0: SceneButtonStyle | null) => void;
  getStyle: () => any;
  getButtonGroup: () => ButtonGroup<Button> | null;
}

export interface SceneButtonStyle {
  up: any;
  down: any;
  checked: any;
}

export interface SceneTextStyle {
  up: any;
  down: any;
  checked: any;
  font: any;
  fontColor: any;
}

export type ButtonGroup<T extends Button> = {
  canCheck: (arg0: T, arg1: boolean) => boolean;
  add: ((...arg0: T[]) => void) & ((arg0: T[]) => void);
  remove: ((arg0: T[]) => void) & ((...arg0: T[]) => void);
  clear: () => void;
  uncheckAll: () => void;
  setChecked: (arg0: string | null) => void;
  getChecked: () => T | null;
  getCheckedIndex: () => number;
  getAllChecked: () => any;
  getButtons: () => any;
  setMinCheckCount: (arg0: number) => void;
  setMaxCheckCount: (arg0: number) => void;
  setUncheckLast: (arg0: boolean) => void;
};
export type Cell<T = Actor> = {
  getTable: () => Table | null;
  setTable: (arg0: Table | null) => void;
  getActor: () => T | null;
  setActor: <A = Actor>(arg0: A | null) => Cell<A>;
  clearActor: () => Cell<T>;
  hasActor: () => boolean;
  row: () => void;
  getRow: () => number;
  getColumn: () => number;
  isEndRow: () => boolean;
  getComputedPadTop: () => number;
  getComputedPadLeft: () => number;
  getComputedPadBottom: () => number;
  getComputedPadRight: () => number;
  toString: () => string;
  minWidth: (arg0: number | Value) => Cell<T>;
  getMinWidth: () => number;
  getMinWidthValue: () => Value;
  minHeight: (arg0: number | Value) => Cell<T>;
  getMinHeight: () => number;
  getMinHeightValue: () => Value;
  prefWidth: (arg0: number | Value) => Cell<T>;
  getPrefWidth: () => number;
  getPrefWidthValue: () => Value;
  prefHeight: (arg0: number | Value) => Cell<T>;
  getPrefHeight: () => number;
  getPrefHeightValue: () => Value;
  maxWidth: (arg0: number | Value) => Cell<T>;
  getMaxWidth: () => number;
  getMaxWidthValue: () => Value;
  maxHeight: (arg0: number | Value) => Cell<T>;
  getMaxHeight: () => number;
  getMaxHeightValue: () => Value;
  spaceTop: (arg0: number | Value) => Cell<T>;
  getSpaceTop: () => number;
  getSpaceTopValue: () => Value;
  spaceLeft: (arg0: number | Value) => Cell<T>;
  getSpaceLeft: () => number;
  getSpaceLeftValue: () => Value;
  spaceBottom: (arg0: number | Value) => Cell<T>;
  getSpaceBottom: () => number;
  getSpaceBottomValue: () => Value;
  spaceRight: (arg0: number | Value) => Cell<T>;
  getSpaceRight: () => number;
  getSpaceRightValue: () => Value;
  padTop: (arg0: number | Value) => Cell<T>;
  getPadTop: () => number;
  getPadTopValue: () => Value;
  padLeft: (arg0: number | Value) => Cell<T>;
  getPadLeft: () => number;
  getPadLeftValue: () => Value;
  padBottom: (arg0: number | Value) => Cell<T>;
  getPadBottom: () => number;
  getPadBottomValue: () => Value;
  padRight: (arg0: number | Value) => Cell<T>;
  getPadRight: () => number;
  getPadRightValue: () => Value;
  width: (arg0: number | Value) => Cell<T>;
  height: (arg0: number | Value) => Cell<T>;
  size: ((arg0: number | Value) => Cell<T>) &
    ((arg0: number, arg1: number) => Cell<T>) &
    ((arg0: Value, arg1: Value) => Cell<T>);
  minSize: ((arg0: number | Value) => Cell<T>) &
    ((arg0: number, arg1: number) => Cell<T>) &
    ((arg0: Value, arg1: Value) => Cell<T>);
  prefSize: ((arg0: number | Value) => Cell<T>) &
    ((arg0: number, arg1: number) => Cell<T>) &
    ((arg0: Value, arg1: Value) => Cell<T>);
  maxSize: ((arg0: number | Value) => Cell<T>) &
    ((arg0: number, arg1: number) => Cell<T>) &
    ((arg0: Value, arg1: Value) => Cell<T>);
  space: ((arg0: number | Value) => Cell<T>) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Cell<T>) &
    ((arg0: Value, arg1: Value, arg2: Value, arg3: Value) => Cell<T>);
  pad: ((arg0: number | Value) => Cell<T>) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Cell<T>) &
    ((arg0: Value, arg1: Value, arg2: Value, arg3: Value) => Cell<T>);
  fill: (() => Cell<T>) &
    ((arg0: boolean) => Cell<T>) &
    ((arg0: number, arg1: number) => Cell<T>) &
    ((arg0: boolean, arg1: boolean) => Cell<T>);
  fillX: () => Cell<T>;
  fillY: () => Cell<T>;
  expand: (() => Cell<T>) &
    ((arg0: number, arg1: number) => Cell<T>) &
    ((arg0: boolean, arg1: boolean) => Cell<T>);
  expandX: () => Cell<T>;
  expandY: () => Cell<T>;
  grow: () => Cell<T>;
  growX: () => Cell<T>;
  growY: () => Cell<T>;
  uniform: (() => Cell<T>) &
    ((arg0: boolean) => Cell<T>) &
    ((arg0: boolean, arg1: boolean) => Cell<T>);
  uniformX: () => Cell<T>;
  uniformY: () => Cell<T>;
  getPadX: () => number;
  getFillX: () => number;
  getExpandX: () => number;
  getUniformX: () => boolean | null;
  getPadY: () => number;
  getFillY: () => number;
  getExpandY: () => number;
  getUniformY: () => boolean | null;
  center: () => Cell<T>;
  left: () => Cell<T>;
  top: () => Cell<T>;
  right: () => Cell<T>;
  bottom: () => Cell<T>;
  align: (arg0: number) => Cell<T>;
  getAlign: () => number;
  colspan: (arg0: number) => Cell<T>;
  getColspan: () => number;
  setActorBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  setActorX: (arg0: number) => void;
  getActorX: () => number;
  setActorY: (arg0: number) => void;
  getActorY: () => number;
  setActorWidth: (arg0: number) => void;
  getActorWidth: () => number;
  setActorHeight: (arg0: number) => void;
  getActorHeight: () => number;
  reset: () => void;
};

export interface Window {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  drawBackground: (arg0: any, arg1: number, arg2: number, arg3: number) => void;
  add: ((arg0: string, arg1?: string, arg2?: string | SceneColor) => Cell) &
    ((arg0?: Actor | null) => Cell) &
    ((arg0: Actor[]) => Table) &
    ((arg0: Actor, arg1: Actor, ...arg2: Actor[]) => Table);
  stack: ((...arg0: Actor[]) => Cell) & ((arg0: Actor[]) => Cell);
  getCell: (arg0: Actor) => Cell | null;
  getCells: () => any;
  row: () => Cell;
  defaults: () => Cell;
  columnDefaults: (arg0: number) => Cell;
  reset: () => void;
  getRows: () => number;
  getColumns: () => number;
  getRow: (arg0: number) => number;
  getColumnWidth: (arg0: number) => number;
  getColumnMinWidth: (arg0: number) => number;
  getColumnPrefWidth: (arg0: number) => number;
  getRowHeight: (arg0: number) => number;
  getRowMinHeight: (arg0: number) => number;
  getRowPrefHeight: (arg0: number) => number;
  getSkin: () => Skin | null;
  setSkin: (arg0: TableSkin | null) => void;
  getBackground: () => any | null;
  setBackground: (arg0: SceneDrawable | string | null) => void;
  background: (arg0: SceneDrawable | string | null) => Table;
  pad: ((arg0: number | Value) => Table) &
    ((
      arg0: number | Value,
      arg1: number | Value,
      arg2: number | Value,
      arg3: number | Value
    ) => Table);
  padTop: (arg0: number | Value) => Table;
  padLeft: (arg0: number | Value) => Table;
  padBottom: (arg0: number | Value) => Table;
  padRight: (arg0: number | Value) => Table;
  getPadTopValue: () => Value;
  getPadLeftValue: () => Value;
  getPadBottomValue: () => Value;
  getPadRightValue: () => Value;
  getPadTop: () => number;
  getPadLeft: () => number;
  getPadBottom: () => number;
  getPadRight: () => number;
  getPadX: () => number;
  getPadY: () => number;
  align: (arg0: number) => Table;
  getAlign: () => number;
  center: () => Table;
  left: () => Table;
  top: () => Table;
  right: () => Table;
  bottom: () => Table;
  setRound: (arg0: boolean) => void;
  setClip: (arg0: boolean) => void;
  clip: (arg0?: boolean) => Table;
  getClip: () => boolean;
  debug: (arg0?: SceneEnum) => Table;
  debugTable: () => Table;
  debugCell: () => Table;
  debugActor: () => Table;
  debugAll: () => Table;
  getTableDebug: () => SceneEnum;
  edge: number;
  dragging: boolean;
  newLabel: (arg0: string, arg1: any) => Label;
  drawStageBackground: (
    arg0: any,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  setStyle: (arg0: SceneWindowStyle | null) => void;
  getStyle: () => SceneWindowStyle;
  keepWithinStage: () => void;
  setKeepWithinStage: (arg0: boolean) => void;
  isMovable: () => boolean;
  setMovable: (arg0: boolean) => void;
  isModal: () => boolean;
  setModal: (arg0: boolean) => void;
  isResizable: () => boolean;
  setResizable: (arg0: boolean) => void;
  setResizeBorder: (arg0: number) => void;
  isDragging: () => boolean;
  getTitleTable: () => Table;
  getTitleLabel: () => Label;
}

export type ArraySelection<T> = Selection<T> & {
  getRangeSelect: () => boolean;
  setRangeSelect: (arg0: boolean) => void;
  validate: () => void;
};

export interface PaneStyle {
  handle: SceneDrawable | null;
}

export interface SplitPane {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  debugAll: () => Group;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  clampSplitAmount: () => void;
  getStyle: () => PaneStyle;
  setStyle: (arg0: PaneStyle) => void;
  setFirstWidget: (arg0: Actor | null) => void;
  setSecondWidget: (arg0: Actor | null) => void;
  setSplitAmount: (arg0: number) => void;
  getSplitAmount: () => number;
  setMinSplitAmount: (arg0: number) => void;
  getMinSplitAmount: () => number;
  setMaxSplitAmount: (arg0: number) => void;
  getMaxSplitAmount: () => number;
  setVertical: (arg0: boolean) => void;
  isVertical: () => boolean;
  isCursorOverHandle: () => boolean;
}

export interface Image {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  getDrawable: () => any | null;
  setDrawable: ((arg0: SceneDrawable | null) => void) &
    ((arg0: TableSkin, arg1: string) => void);
  getAlign: () => number;
  setAlign: (arg0: number) => void;
  setScaling: (arg0: ImageScaling | null) => void;
  getImageX: () => number;
  getImageY: () => number;
  getImageWidth: () => number;
  getImageHeight: () => number;
}

export interface ImageScaling {
  apply: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => { x: number; y: number };
}

export interface ImageTexture {
  getWidth: () => number;
  getHeight: () => number;
  dispose: () => void;
}

export interface ImagePatch {
  getTotalWidth: () => number;
  getTotalHeight: () => number;
}

export interface ImageRegion {
  getRegionWidth: () => number;
  getRegionHeight: () => number;
}

export interface Stack {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  debugAll: () => Group;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  add: (arg0: Actor) => void;
}

export interface SceneBarStyle {
  background: SceneDrawable | null;
  knob: SceneDrawable | null;
  disabledBackground: SceneDrawable | null;
  disabledKnob: SceneDrawable | null;
  knobBefore: SceneDrawable | null;
  disabledKnobBefore: SceneDrawable | null;
  knobAfter: SceneDrawable | null;
  disabledKnobAfter: SceneDrawable | null;
}

export interface ProgressBar {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  getBackgroundDrawable: () => any | null;
  getKnobDrawable: () => any | null;
  getKnobBeforeDrawable: () => any | null;
  getKnobAfterDrawable: () => any | null;
  getKnobPosition: () => number;
  round: (arg0: number) => number;
  clamp: (arg0: number) => number;
  getMinValue: () => number;
  getMaxValue: () => number;
  getValue: () => number;
  setValue: (arg0: number) => boolean;
  getStepSize: () => number;
  setStepSize: (arg0: number) => void;
  setRange: (arg0: number, arg1: number) => void;
  getStyle: () => SceneBarStyle;
  setStyle: (arg0: SceneBarStyle) => void;
  isVertical: () => boolean;
  isDisabled: () => boolean;
  setDisabled: (arg0: boolean) => void;
  setRound: (arg0: boolean) => void;
  getProgrammaticChangeEvents: () => boolean;
  setProgrammaticChangeEvents: (arg0: boolean) => void;
  getVisualValue: () => number;
  getPercent: () => number;
  getVisualPercent: () => number;
  isAnimating: () => boolean;
  updateVisualValue: () => void;
  setAnimateInterpolation: (arg0: SceneCurve | null) => void;
  setVisualInterpolation: (arg0: SceneCurve) => void;
  setAnimateDuration: (arg0: number) => void;
}

export interface SceneCurve {
  apply: (arg0: number) => number;
}

export interface SceneSliderStyle {
  background: SceneDrawable | null;
  knob: SceneDrawable | null;
  disabledBackground: SceneDrawable | null;
  disabledKnob: SceneDrawable | null;
  knobBefore: SceneDrawable | null;
  disabledKnobBefore: SceneDrawable | null;
  knobAfter: SceneDrawable | null;
  disabledKnobAfter: SceneDrawable | null;
  backgroundDown: any;
  backgroundOver: any;
  knobDown: any;
  knobOver: any;
}

export interface Slider {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  getBackgroundDrawable: () => any | null;
  getKnobDrawable: () => any | null;
  getKnobBeforeDrawable: () => any | null;
  getKnobAfterDrawable: () => any | null;
  getKnobPosition: () => number;
  round: (arg0: number) => number;
  clamp: (arg0: number) => number;
  getMinValue: () => number;
  getMaxValue: () => number;
  getValue: () => number;
  setValue: (arg0: number) => boolean;
  getStepSize: () => number;
  setStepSize: (arg0: number) => void;
  setRange: (arg0: number, arg1: number) => void;
  setStyle: (arg0: SceneBarStyle) => void;
  isVertical: () => boolean;
  isDisabled: () => boolean;
  setDisabled: (arg0: boolean) => void;
  setRound: (arg0: boolean) => void;
  getProgrammaticChangeEvents: () => boolean;
  setProgrammaticChangeEvents: (arg0: boolean) => void;
  getVisualValue: () => number;
  getPercent: () => number;
  getVisualPercent: () => number;
  isAnimating: () => boolean;
  updateVisualValue: () => void;
  setAnimateInterpolation: (arg0: SceneCurve | null) => void;
  setVisualInterpolation: (arg0: SceneCurve) => void;
  setAnimateDuration: (arg0: number) => void;
  snap: (arg0: number) => number;
  getStyle: () => any;
  setButton: (arg0: number) => void;
  isDragging: () => boolean;
  isOver: () => boolean;
  getSnapToValues: () => number[] | null;
  getSnapToValuesThreshold: () => number;
  setSnapToValues: ((arg0: number[] | null, arg1: number) => void) &
    ((arg0: number, arg1: number[] | null) => void) &
    ((arg0: number, ...arg1: number[]) => void);
  setVisualInterpolationInverse: (arg0: SceneCurve) => void;
  setVisualPercent: (arg0: number) => void;
}

export interface WidgetGroup {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  debugAll: () => Group;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
}

export interface ParticleEffectActor {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  running: boolean;
  lastDelta: number;
  ownsEffect: boolean;
  start: () => void;
  cancel: () => void;
  allowCompletion: () => void;
  dispose: () => void;
  isRunning: () => boolean;
  getEffect: () => any;
  isResetOnStart: () => boolean;
  setResetOnStart: (arg0: boolean) => ParticleEffectActor;
  isAutoRemove: () => boolean;
  setAutoRemove: (arg0: boolean) => ParticleEffectActor;
}

export interface Widget {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
}

export interface ImageButton {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  drawBackground: (arg0: any, arg1: number, arg2: number, arg3: number) => void;
  add: ((arg0: string, arg1?: string, arg2?: string | SceneColor) => Cell) &
    ((arg0?: Actor | null) => Cell) &
    ((arg0: Actor[]) => Table) &
    ((arg0: Actor, arg1: Actor, ...arg2: Actor[]) => Table);
  stack: ((...arg0: Actor[]) => Cell) & ((arg0: Actor[]) => Cell);
  getCell: (arg0: Actor) => Cell | null;
  getCells: () => any;
  row: () => Cell;
  defaults: () => Cell;
  columnDefaults: (arg0: number) => Cell;
  reset: () => void;
  getRows: () => number;
  getColumns: () => number;
  getRow: (arg0: number) => number;
  getColumnWidth: (arg0: number) => number;
  getColumnMinWidth: (arg0: number) => number;
  getColumnPrefWidth: (arg0: number) => number;
  getRowHeight: (arg0: number) => number;
  getRowMinHeight: (arg0: number) => number;
  getRowPrefHeight: (arg0: number) => number;
  getSkin: () => Skin | null;
  setSkin: (arg0: TableSkin | null) => void;
  getBackground: () => any | null;
  setBackground: (arg0: SceneDrawable | string | null) => void;
  background: (arg0: SceneDrawable | string | null) => Table;
  pad: ((arg0: number | Value) => Table) &
    ((
      arg0: number | Value,
      arg1: number | Value,
      arg2: number | Value,
      arg3: number | Value
    ) => Table);
  padTop: (arg0: number | Value) => Table;
  padLeft: (arg0: number | Value) => Table;
  padBottom: (arg0: number | Value) => Table;
  padRight: (arg0: number | Value) => Table;
  getPadTopValue: () => Value;
  getPadLeftValue: () => Value;
  getPadBottomValue: () => Value;
  getPadRightValue: () => Value;
  getPadTop: () => number;
  getPadLeft: () => number;
  getPadBottom: () => number;
  getPadRight: () => number;
  getPadX: () => number;
  getPadY: () => number;
  align: (arg0: number) => Table;
  getAlign: () => number;
  center: () => Table;
  left: () => Table;
  top: () => Table;
  right: () => Table;
  bottom: () => Table;
  setRound: (arg0: boolean) => void;
  setClip: (arg0: boolean) => void;
  clip: (arg0?: boolean) => Table;
  getClip: () => boolean;
  debug: (arg0?: SceneEnum) => Table;
  debugTable: () => Table;
  debugCell: () => Table;
  debugActor: () => Table;
  debugAll: () => Table;
  getTableDebug: () => SceneEnum;
  getBackgroundDrawable: () => any | null;
  setChecked: (arg0: boolean) => void;
  toggle: () => void;
  isChecked: () => boolean;
  isPressed: () => boolean;
  isOver: () => boolean;
  getClickListener: () => ClickListener;
  isDisabled: () => boolean;
  setDisabled: (arg0: boolean) => void;
  setProgrammaticChangeEvents: (arg0: boolean) => void;
  getProgrammaticChangeEvents: () => boolean;
  setStyle: (arg0: SceneButtonStyle | null) => void;
  getButtonGroup: () => ButtonGroup<Button> | null;
  newImage: () => Image;
  getImageDrawable: () => any | null;
  updateImage: () => void;
  getImage: () => Image;
  getImageCell: () => Cell;
  getStyle: () => any;
}

export interface SceneImageStyle {
  up: any;
  down: any;
  checked: any;
  imageUp: any;
  imageDown: any;
  imageChecked: any;
  imageOver: any;
  imageDisabled: any;
  imageCheckedDown: any;
  imageCheckedOver: any;
}

export interface SceneCheckStyle {
  up: any;
  down: any;
  checked: any;
  font: any;
  fontColor: any;
  checkboxOn: any;
  checkboxOff: any;
}

export interface CheckBox {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  drawBackground: (arg0: any, arg1: number, arg2: number, arg3: number) => void;
  add: ((arg0: string, arg1?: string, arg2?: string | SceneColor) => Cell) &
    ((arg0?: Actor | null) => Cell) &
    ((arg0: Actor[]) => Table) &
    ((arg0: Actor, arg1: Actor, ...arg2: Actor[]) => Table);
  stack: ((...arg0: Actor[]) => Cell) & ((arg0: Actor[]) => Cell);
  getCell: (arg0: Actor) => Cell | null;
  getCells: () => any;
  row: () => Cell;
  defaults: () => Cell;
  columnDefaults: (arg0: number) => Cell;
  reset: () => void;
  getRows: () => number;
  getColumns: () => number;
  getRow: (arg0: number) => number;
  getColumnWidth: (arg0: number) => number;
  getColumnMinWidth: (arg0: number) => number;
  getColumnPrefWidth: (arg0: number) => number;
  getRowHeight: (arg0: number) => number;
  getRowMinHeight: (arg0: number) => number;
  getRowPrefHeight: (arg0: number) => number;
  getSkin: () => Skin | null;
  setSkin: (arg0: TableSkin | null) => void;
  getBackground: () => any | null;
  setBackground: (arg0: SceneDrawable | string | null) => void;
  background: (arg0: SceneDrawable | string | null) => Table;
  pad: ((arg0: number | Value) => Table) &
    ((
      arg0: number | Value,
      arg1: number | Value,
      arg2: number | Value,
      arg3: number | Value
    ) => Table);
  padTop: (arg0: number | Value) => Table;
  padLeft: (arg0: number | Value) => Table;
  padBottom: (arg0: number | Value) => Table;
  padRight: (arg0: number | Value) => Table;
  getPadTopValue: () => Value;
  getPadLeftValue: () => Value;
  getPadBottomValue: () => Value;
  getPadRightValue: () => Value;
  getPadTop: () => number;
  getPadLeft: () => number;
  getPadBottom: () => number;
  getPadRight: () => number;
  getPadX: () => number;
  getPadY: () => number;
  align: (arg0: number) => Table;
  getAlign: () => number;
  center: () => Table;
  left: () => Table;
  top: () => Table;
  right: () => Table;
  bottom: () => Table;
  setRound: (arg0: boolean) => void;
  setClip: (arg0: boolean) => void;
  clip: (arg0?: boolean) => Table;
  getClip: () => boolean;
  debug: (arg0?: SceneEnum) => Table;
  debugTable: () => Table;
  debugCell: () => Table;
  debugActor: () => Table;
  debugAll: () => Table;
  getTableDebug: () => SceneEnum;
  getBackgroundDrawable: () => any | null;
  setChecked: (arg0: boolean) => void;
  toggle: () => void;
  isChecked: () => boolean;
  isPressed: () => boolean;
  isOver: () => boolean;
  getClickListener: () => ClickListener;
  isDisabled: () => boolean;
  setDisabled: (arg0: boolean) => void;
  setProgrammaticChangeEvents: (arg0: boolean) => void;
  getProgrammaticChangeEvents: () => boolean;
  setStyle: (arg0: SceneButtonStyle | null) => void;
  getButtonGroup: () => ButtonGroup<Button> | null;
  newLabel: (arg0: string | null, arg1: any) => Label;
  getFontColor: () => any | null;
  newImage: () => Image;
  getImageDrawable: () => any | null;
  getImage: () => Image;
  getImageCell: () => Cell;
  getStyle: () => any;
  getLabel: () => Label;
  setLabel: (arg0: Label) => void;
  getLabelCell: () => Cell;
  getText: () => any;
  setText: (arg0: string | null) => void;
}

export interface SceneImageTextStyle {
  font: any;
  fontColor: any;
  up: any;
  down: any;
  checked: any;
  imageUp: any;
  imageDown: any;
  imageChecked: any;
  imageOver: any;
  imageDisabled: any;
  imageCheckedDown: any;
  imageCheckedOver: any;
}

export interface ImageTextButton {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  drawBackground: (arg0: any, arg1: number, arg2: number, arg3: number) => void;
  add: ((arg0: string, arg1?: string, arg2?: string | SceneColor) => Cell) &
    ((arg0?: Actor | null) => Cell) &
    ((arg0: Actor[]) => Table) &
    ((arg0: Actor, arg1: Actor, ...arg2: Actor[]) => Table);
  stack: ((...arg0: Actor[]) => Cell) & ((arg0: Actor[]) => Cell);
  getCell: (arg0: Actor) => Cell | null;
  getCells: () => any;
  row: () => Cell;
  defaults: () => Cell;
  columnDefaults: (arg0: number) => Cell;
  reset: () => void;
  getRows: () => number;
  getColumns: () => number;
  getRow: (arg0: number) => number;
  getColumnWidth: (arg0: number) => number;
  getColumnMinWidth: (arg0: number) => number;
  getColumnPrefWidth: (arg0: number) => number;
  getRowHeight: (arg0: number) => number;
  getRowMinHeight: (arg0: number) => number;
  getRowPrefHeight: (arg0: number) => number;
  getSkin: () => Skin | null;
  setSkin: (arg0: TableSkin | null) => void;
  getBackground: () => any | null;
  setBackground: (arg0: SceneDrawable | string | null) => void;
  background: (arg0: SceneDrawable | string | null) => Table;
  pad: ((arg0: number | Value) => Table) &
    ((
      arg0: number | Value,
      arg1: number | Value,
      arg2: number | Value,
      arg3: number | Value
    ) => Table);
  padTop: (arg0: number | Value) => Table;
  padLeft: (arg0: number | Value) => Table;
  padBottom: (arg0: number | Value) => Table;
  padRight: (arg0: number | Value) => Table;
  getPadTopValue: () => Value;
  getPadLeftValue: () => Value;
  getPadBottomValue: () => Value;
  getPadRightValue: () => Value;
  getPadTop: () => number;
  getPadLeft: () => number;
  getPadBottom: () => number;
  getPadRight: () => number;
  getPadX: () => number;
  getPadY: () => number;
  align: (arg0: number) => Table;
  getAlign: () => number;
  center: () => Table;
  left: () => Table;
  top: () => Table;
  right: () => Table;
  bottom: () => Table;
  setRound: (arg0: boolean) => void;
  setClip: (arg0: boolean) => void;
  clip: (arg0?: boolean) => Table;
  getClip: () => boolean;
  debug: (arg0?: SceneEnum) => Table;
  debugTable: () => Table;
  debugCell: () => Table;
  debugActor: () => Table;
  debugAll: () => Table;
  getTableDebug: () => SceneEnum;
  getBackgroundDrawable: () => any | null;
  setChecked: (arg0: boolean) => void;
  toggle: () => void;
  isChecked: () => boolean;
  isPressed: () => boolean;
  isOver: () => boolean;
  getClickListener: () => ClickListener;
  isDisabled: () => boolean;
  setDisabled: (arg0: boolean) => void;
  setProgrammaticChangeEvents: (arg0: boolean) => void;
  getProgrammaticChangeEvents: () => boolean;
  setStyle: (arg0: SceneButtonStyle | null) => void;
  getButtonGroup: () => ButtonGroup<Button> | null;
  newImage: () => Image;
  newLabel: (arg0: string | null, arg1: any) => Label;
  getImageDrawable: () => any | null;
  updateImage: () => void;
  getFontColor: () => any | null;
  getImage: () => Image;
  getImageCell: () => Cell;
  getStyle: () => any;
  getLabel: () => Label;
  setLabel: (arg0: Label) => void;
  getLabelCell: () => Cell;
  getText: () => any;
  setText: (arg0: string | LabelText | null) => void;
}

export interface LabelText {
  size: number;
  append: (arg0: unknown) => LabelText;
  clear: () => void;
  toString: () => string;
}

export interface TextButton {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  drawBackground: (arg0: any, arg1: number, arg2: number, arg3: number) => void;
  add: ((arg0: string, arg1?: string, arg2?: string | SceneColor) => Cell) &
    ((arg0?: Actor | null) => Cell) &
    ((arg0: Actor[]) => Table) &
    ((arg0: Actor, arg1: Actor, ...arg2: Actor[]) => Table);
  stack: ((...arg0: Actor[]) => Cell) & ((arg0: Actor[]) => Cell);
  getCell: (arg0: Actor) => Cell | null;
  getCells: () => any;
  row: () => Cell;
  defaults: () => Cell;
  columnDefaults: (arg0: number) => Cell;
  reset: () => void;
  getRows: () => number;
  getColumns: () => number;
  getRow: (arg0: number) => number;
  getColumnWidth: (arg0: number) => number;
  getColumnMinWidth: (arg0: number) => number;
  getColumnPrefWidth: (arg0: number) => number;
  getRowHeight: (arg0: number) => number;
  getRowMinHeight: (arg0: number) => number;
  getRowPrefHeight: (arg0: number) => number;
  getSkin: () => Skin | null;
  setSkin: (arg0: TableSkin | null) => void;
  getBackground: () => any | null;
  setBackground: (arg0: SceneDrawable | string | null) => void;
  background: (arg0: SceneDrawable | string | null) => Table;
  pad: ((arg0: number | Value) => Table) &
    ((
      arg0: number | Value,
      arg1: number | Value,
      arg2: number | Value,
      arg3: number | Value
    ) => Table);
  padTop: (arg0: number | Value) => Table;
  padLeft: (arg0: number | Value) => Table;
  padBottom: (arg0: number | Value) => Table;
  padRight: (arg0: number | Value) => Table;
  getPadTopValue: () => Value;
  getPadLeftValue: () => Value;
  getPadBottomValue: () => Value;
  getPadRightValue: () => Value;
  getPadTop: () => number;
  getPadLeft: () => number;
  getPadBottom: () => number;
  getPadRight: () => number;
  getPadX: () => number;
  getPadY: () => number;
  align: (arg0: number) => Table;
  getAlign: () => number;
  center: () => Table;
  left: () => Table;
  top: () => Table;
  right: () => Table;
  bottom: () => Table;
  setRound: (arg0: boolean) => void;
  setClip: (arg0: boolean) => void;
  clip: (arg0?: boolean) => Table;
  getClip: () => boolean;
  debug: (arg0?: SceneEnum) => Table;
  debugTable: () => Table;
  debugCell: () => Table;
  debugActor: () => Table;
  debugAll: () => Table;
  getTableDebug: () => SceneEnum;
  getBackgroundDrawable: () => any | null;
  setChecked: (arg0: boolean) => void;
  toggle: () => void;
  isChecked: () => boolean;
  isPressed: () => boolean;
  isOver: () => boolean;
  getClickListener: () => ClickListener;
  isDisabled: () => boolean;
  setDisabled: (arg0: boolean) => void;
  setProgrammaticChangeEvents: (arg0: boolean) => void;
  getProgrammaticChangeEvents: () => boolean;
  setStyle: (arg0: SceneButtonStyle | null) => void;
  getButtonGroup: () => ButtonGroup<Button> | null;
  newLabel: (arg0: string | null, arg1: any) => Label;
  getFontColor: () => any | null;
  getStyle: () => any;
  getLabel: () => Label;
  setLabel: (arg0: Label) => void;
  getLabelCell: () => Cell;
  getText: () => any;
  setText: (arg0: string | null) => void;
}

export interface SceneListStyle {
  font: any;
  fontColorSelected: any;
  fontColorUnselected: any;
  selection: any;
  down: any;
  over: any;
  background: any;
}

export type List<T> = {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  drawBackground: (arg0: any, arg1: number) => void;
  drawSelection: (
    arg0: any,
    arg1: any | null,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  drawItem: (
    arg0: any,
    arg1: any,
    arg2: number,
    arg3: T,
    arg4: number,
    arg5: number,
    arg6: number
  ) => any;
  setItems: ((...arg0: T[]) => void) &
    ((arg0: T[]) => void) &
    ((arg0: SelectionArray<T>) => void);
  getItems: () => any;
  clearItems: () => void;
  setStyle: (arg0: SceneListStyle | null) => void;
  getStyle: () => SceneListStyle;
  getSelected: () => T | null;
  getSelectedIndex: () => number;
  setSelected: (arg0: T | null) => void;
  setSelectedIndex: (arg0: number) => void;
  getSelection: () => ArraySelection<T>;
  setSelection: (arg0: ArraySelection<T>) => void;
  getItemAt: (arg0: number) => T | null;
  getItemIndexAt: (arg0: number) => number;
  getOverItem: () => T | null;
  getPressedItem: () => T | null;
  getItemHeight: () => number;
  getKeyListener: () => InputListener;
  setTypeToSelect: (arg0: boolean) => void;
  setCullingArea: (arg0: SceneBounds | null) => void;
  getCullingArea: () => any | null;
  getAlignment: () => number;
  setAlignment: (arg0: number) => void;
  toString: (arg0?: T) => string;
  draw: (arg0: unknown, arg1: number) => void;
};
export type SelectBoxScrollPane<T> = {
  clear: (arg0?: boolean) => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  draw: (arg0: unknown, arg1: number) => void;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  setDebug: ((arg0: boolean) => void) & ((arg0: boolean, arg1?: boolean) => void);
  debug: () => Actor;
  getZIndex: () => number;
  setZIndex: (arg0: number) => boolean;
  toFront: () => void;
  toBack: () => void;
  toString: () => string;
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getChildren: () => any;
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
  getCullingArea: () => any | null;
  setCullingArea: (arg0: SceneBounds | null) => void;
  localToDescendantCoordinates: <T extends SceneVector>(arg0: Actor, arg1: T) => T;
  debugAll: () => Group;
  drawChildren: (arg0: any, arg1: number) => void;
  drawDebugChildren: (arg0: any) => void;
  computeTransform: () => any;
  applyTransform: (arg0: any | any, arg1: any) => void;
  resetTransform: (arg0: any | any) => void;
  childrenChanged: () => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  addCaptureListener: (() => void) & ((arg0: EventListener) => boolean);
  getFlickScrollListener: () => ActorGestureListener;
  addScrollListener: () => void;
  drawScrollBars: (
    arg0: any,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  scrollX: (arg0: number) => void;
  scrollY: (arg0: number) => void;
  visualScrollX: (arg0: number) => void;
  visualScrollY: (arg0: number) => void;
  getMouseWheelX: () => number;
  getMouseWheelY: () => number;
  smoothScroll: (arg0: number, arg1: number) => number;
  getActor: () => Actor | null;
  setActor: (arg0: Actor | null) => void;
  getWidget: () => Actor | null;
  cancelTouchFocus: () => void;
  setCancelTouchFocus: (arg0: boolean) => void;
  setWidget: (arg0: Actor | null) => void;
  getStyle: () => ScrollStyle;
  setStyle: (arg0: ScrollStyle) => void;
  getScrollX: () => number;
  getScrollY: () => number;
  setScrollX: (arg0: number) => void;
  setScrollY: (arg0: number) => void;
  getMaxX: () => number;
  getMaxY: () => number;
  getScrollWidth: () => number;
  getScrollHeight: () => number;
  getScrollBarWidth: () => number;
  getScrollBarHeight: () => number;
  getScrollPercentX: () => number;
  getScrollPercentY: () => number;
  setScrollPercentX: (arg0: number) => void;
  setScrollPercentY: (arg0: number) => void;
  getVisualScrollX: () => number;
  getVisualScrollY: () => number;
  getVisualScrollPercentX: () => number;
  getVisualScrollPercentY: () => number;
  updateVisualScroll: () => void;
  setScrollingDisabled: (arg0: boolean, arg1: boolean) => void;
  isScrollingDisabledX: () => boolean;
  isScrollingDisabledY: () => boolean;
  isScrollX: () => boolean;
  isScrollY: () => boolean;
  isLeftEdge: () => boolean;
  isRightEdge: () => boolean;
  isTopEdge: () => boolean;
  isBottomEdge: () => boolean;
  setForceScroll: (arg0: boolean, arg1: boolean) => void;
  isForceScrollX: () => boolean;
  isForceScrollY: () => boolean;
  setOverscroll: (arg0: boolean, arg1: boolean) => void;
  setupOverscroll: (arg0: number, arg1: number, arg2: number) => void;
  getOverscrollDistance: () => number;
  setFadeScrollBars: (arg0: boolean) => void;
  getFadeScrollBars: () => boolean;
  setupFadeScrollBars: (arg0: number, arg1: number) => void;
  setScrollbarsVisible: (arg0: boolean) => void;
  setScrollbarsOnTop: (arg0: boolean) => void;
  setScrollBarPositions: (arg0: boolean, arg1: boolean) => void;
  setScrollBarTouch: (arg0: boolean) => void;
  setVariableSizeKnobs: (arg0: boolean) => void;
  getVariableSizeKnobs: () => boolean;
  setFlickScroll: (arg0: boolean) => void;
  setFlickScrollTapSquareSize: (arg0: number) => void;
  setSmoothScrolling: (arg0: boolean) => void;
  setClamp: (arg0: boolean) => void;
  setFlingTime: (arg0: number) => void;
  fling: (arg0: number, arg1: number, arg2: number) => void;
  isFlinging: () => boolean;
  isDragging: () => boolean;
  isPanning: () => boolean;
  cancel: () => void;
  setVelocityX: (arg0: number) => void;
  setVelocityY: (arg0: number) => void;
  getVelocityX: () => number;
  getVelocityY: () => number;
  scrollTo: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4?: boolean,
    arg5?: boolean
  ) => void;
  newList: () => List<T>;
  getList: () => List<T>;
  getSelectBox: () => SelectBox<T>;
  show: (arg0: Stage) => void;
  hide: () => void;
};
export type SelectBox<T> = {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getParent: () => Group | null;
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  newScrollPane: () => SelectBoxScrollPane<T>;
  getBackgroundDrawable: () => any | null;
  getFontColor: () => any;
  drawItem: (
    arg0: any,
    arg1: any,
    arg2: T,
    arg3: number,
    arg4: number,
    arg5: number
  ) => any;
  toString: (arg0?: T) => string;
  onShow: (arg0: Actor, arg1: boolean) => void;
  onHide: (arg0: Actor) => void;
  getStyle: () => SceneSelectStyle;
  setStyle: (arg0: SceneSelectStyle | null) => void;
  getItems: () => any;
  setItems: ((...arg0: T[]) => void) &
    ((arg0: T[]) => void) &
    ((arg0: SelectionArray<T>) => void);
  clearItems: () => void;
  getSelection: () => ArraySelection<T>;
  getSelected: () => T | null;
  setSelected: (arg0: T | null) => void;
  getSelectedIndex: () => number;
  setSelectedIndex: (arg0: number) => void;
  getMaxSelectedPrefWidth: () => number;
  getSelectedPrefWidth: () => boolean;
  setSelectedPrefWidth: (arg0: boolean) => void;
  getList: () => List<T>;
  getScrollPane: () => SelectBoxScrollPane<T>;
  getClickListener: () => ClickListener;
  setAlignment: (arg0: number) => void;
  isOver: () => boolean;
  setDisabled: (arg0: boolean) => void;
  isDisabled: () => boolean;
  setMaxListCount: (arg0: number) => void;
  getMaxListCount: () => number;
  setScrollingDisabled: (arg0: boolean) => void;
  showList: () => void;
  hideList: () => void;
  showScrollPane: () => void;
  hideScrollPane: () => void;
  draw: (arg0: unknown, arg1: number) => void;
};

export interface SceneSelectStyle {
  font: any;
  fontColor: any;
  background: any;
  listStyle: SceneListStyle | null;
  scrollStyle: ScrollStyle | null;
  overFontColor: any;
  disabledFontColor: any;
  backgroundDisabled: any;
  backgroundOver: any;
  backgroundOpen: any;
}

export interface SceneKeyboard {
  show: (arg0: TextField) => void;
  close: () => void;
}

export interface TextField {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  getText: () => string;
  setText: (arg0: string | null) => void;
  appendText: (arg0: string | null) => void;
  setOnlyFontChars: (arg0: boolean) => void;
  getStyle: () => SceneFieldStyle;
  setStyle: (arg0: SceneFieldStyle | null) => void;
  getSelection: () => string;
  setSelection: (arg0: number, arg1: number) => void;
  selectAll: () => void;
  clearSelection: () => void;
  getSelectionStart: () => number;
  getCursorPosition: () => number;
  setCursorPosition: (arg0: number) => void;
  setClipboard: (arg0: SceneClipboard) => void;
  copy: () => void;
  cut: () => void;
  undo: () => void;
  redo: () => void;
  getMaxLength: () => number;
  setMaxLength: (arg0: number) => void;
  getMessageText: () => string | null;
  setMessageText: (arg0: string | null) => void;
  getProgrammaticChangeEvents: () => boolean;
  setProgrammaticChangeEvents: (arg0: boolean) => void;
  getFocusTraversal: () => boolean;
  setFocusTraversal: (arg0: boolean) => void;
  getAlignment: () => number;
  setAlignment: (arg0: number) => void;
  isDisabled: () => boolean;
  setDisabled: (arg0: boolean) => void;
  isPasswordMode: () => boolean;
  setPasswordMode: (arg0: boolean) => void;
  draw: (arg0: unknown, arg1: number) => void;
  setBlinkTime: (arg0: number) => void;
  setPasswordCharacter: (arg0: number | string) => void;
  setKeyboardType: (arg0: unknown) => void;
  setPreventAutoCorrection: (arg0: boolean) => void;
  setAutocompleteOptions: (arg0: string[] | null) => void;
  getDefaultInputListener: () => InputListener;
  setTextFieldListener: (
    arg0: { keyTyped: (arg0: TextField, arg1: number) => void } | null
  ) => void;
  next: (arg0: boolean) => TextField | null;
  getTextFieldFilter: () => SceneFieldFilter | null;
  setTextFieldFilter: (arg0: SceneFieldFilter | null) => void;
  getOnscreenKeyboard: () => SceneKeyboard;
  setOnscreenKeyboard: (arg0: SceneKeyboard) => void;
  text: string;
  cursor: number;
  selectionStart: number;
  hasSelection: boolean;
  writeEnters: boolean;
  glyphLayout: any;
  glyphPositions: any;
  displayText: string;
  fontOffset: number;
  textHeight: number;
  textOffset: number;
  visibleTextStart: number;
  visibleTextEnd: number;
  initialize: () => void;
  createInputListener: () => InputListener;
  letterUnderCursor: (arg0: number) => number;
  isWordCharacter: (arg0: number) => boolean;
  wordUnderCursor: (arg0: number) => number[];
  calculateOffsets: () => void;
  getBackgroundDrawable: () => any | null;
  getTextY: (arg0: any, arg1: any | null) => number;
  drawBackground: (
    arg0: any,
    arg1: unknown,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  drawSelection: (
    arg0: any,
    arg1: unknown,
    arg2: any,
    arg3: number,
    arg4: number
  ) => void;
  drawText: (arg0: unknown, arg1: any, arg2: number, arg3: number) => void;
  drawMessageText: (
    arg0: unknown,
    arg1: any,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  drawCursor: (arg0: any, arg1: unknown, arg2: any, arg3: number, arg4: number) => void;
  updateDisplayText: () => void;
  moveCursor: (arg0: boolean, arg1: boolean) => void;
  continueCursor: (arg0: number, arg1: number) => boolean;
}

export interface SceneFieldStyle {
  font: any;
  fontColor: any;
  focusedFontColor: any;
  disabledFontColor: any;
  background: any;
  focusedBackground: any;
  disabledBackground: any;
  cursor: any;
  selection: any;
  messageFont: any;
  messageFontColor: any;
}

export interface SceneClipboard {
  setContents: (arg0: string) => void;
  getContents: () => string | null;
  hasContents: () => boolean;
}

export interface SceneFieldFilter {
  acceptChar: (arg0: TextField | null, arg1: number | string) => boolean;
}

export interface TextArea {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  getText: () => string;
  setText: (arg0: string | null) => void;
  appendText: (arg0: string | null) => void;
  setOnlyFontChars: (arg0: boolean) => void;
  getStyle: () => SceneFieldStyle;
  setStyle: (arg0: SceneFieldStyle | null) => void;
  getSelection: () => string;
  setSelection: (arg0: number, arg1: number) => void;
  selectAll: () => void;
  clearSelection: () => void;
  getSelectionStart: () => number;
  getCursorPosition: () => number;
  setCursorPosition: (arg0: number) => void;
  setClipboard: (arg0: SceneClipboard) => void;
  copy: () => void;
  cut: () => void;
  undo: () => void;
  redo: () => void;
  getMaxLength: () => number;
  setMaxLength: (arg0: number) => void;
  getMessageText: () => string | null;
  setMessageText: (arg0: string | null) => void;
  getProgrammaticChangeEvents: () => boolean;
  setProgrammaticChangeEvents: (arg0: boolean) => void;
  getFocusTraversal: () => boolean;
  setFocusTraversal: (arg0: boolean) => void;
  getAlignment: () => number;
  setAlignment: (arg0: number) => void;
  isDisabled: () => boolean;
  setDisabled: (arg0: boolean) => void;
  isPasswordMode: () => boolean;
  setPasswordMode: (arg0: boolean) => void;
  draw: (arg0: unknown, arg1: number) => void;
  setBlinkTime: (arg0: number) => void;
  setPasswordCharacter: (arg0: number | string) => void;
  setKeyboardType: (arg0: unknown) => void;
  setPreventAutoCorrection: (arg0: boolean) => void;
  setAutocompleteOptions: (arg0: string[] | null) => void;
  getDefaultInputListener: () => InputListener;
  setTextFieldListener: (
    arg0: { keyTyped: (arg0: TextField, arg1: number) => void } | null
  ) => void;
  next: (arg0: boolean) => TextField | null;
  getTextFieldFilter: () => SceneFieldFilter | null;
  setTextFieldFilter: (arg0: SceneFieldFilter | null) => void;
  getOnscreenKeyboard: () => SceneKeyboard;
  setOnscreenKeyboard: (arg0: SceneKeyboard) => void;
  text: string;
  cursor: number;
  selectionStart: number;
  hasSelection: boolean;
  writeEnters: boolean;
  glyphLayout: any;
  glyphPositions: any;
  displayText: string;
  fontOffset: number;
  textHeight: number;
  textOffset: number;
  visibleTextStart: number;
  visibleTextEnd: number;
  initialize: () => void;
  createInputListener: () => InputListener;
  letterUnderCursor: (arg0: number) => number;
  isWordCharacter: (arg0: number) => boolean;
  wordUnderCursor: (arg0: number) => number[];
  calculateOffsets: () => void;
  getBackgroundDrawable: () => any | null;
  getTextY: (arg0: any, arg1: any | null) => number;
  drawBackground: (
    arg0: any,
    arg1: unknown,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  drawSelection: (
    arg0: any,
    arg1: unknown,
    arg2: any,
    arg3: number,
    arg4: number
  ) => void;
  drawText: (arg0: unknown, arg1: any, arg2: number, arg3: number) => void;
  drawMessageText: (
    arg0: unknown,
    arg1: any,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  drawCursor: (arg0: any, arg1: unknown, arg2: any, arg3: number, arg4: number) => void;
  updateDisplayText: () => void;
  moveCursor: (arg0: boolean, arg1: boolean) => void;
  continueCursor: (arg0: number, arg1: number) => boolean;
  getCursorLine: () => number;
  getFirstLineShowing: () => number;
  getLines: () => number;
  getLinesShowing: () => number;
  newLineAtEnd: () => boolean;
  getCursorX: () => number;
  getCursorY: () => number;
  moveCursorLine: (arg0: number) => void;
  setPrefRows: (arg0: number) => void;
}

export type TextAreaListener = TextFieldClickListener;

export interface TextFieldClickListener {
  handle: (arg0: Event) => boolean;
  touchDown: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  touchUp: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  touchDragged: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  mouseMoved: (arg0: InputEvent, arg1: number, arg2: number) => boolean;
  enter: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  exit: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  scrolled: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  keyDown: (arg0: InputEvent, arg1: number) => boolean;
  keyUp: (arg0: InputEvent, arg1: number) => boolean;
  keyTyped: (arg0: InputEvent, arg1: number | string) => boolean;
  cancel: () => void;
  getButton: () => number;
  setButton: (arg0: number) => void;
  getTapSquareSize: () => number;
  setTapSquareSize: (arg0: number) => void;
  getTouchDownX: () => number;
  getTouchDownY: () => number;
  clicked: (arg0: InputEvent, arg1: number, arg2: number) => void;
  isPressed: () => boolean;
  isOver: (() => boolean) & ((arg0: Actor, arg1: number, arg2: number) => boolean);
  inTapSquare: (() => boolean) & ((arg0: number, arg1: number) => boolean);
  invalidateTapSquare: () => void;
  getPressedButton: () => number;
  getPressedPointer: () => number;
  getTapCount: () => number;
  setTapCount: (arg0: number) => void;
  setTapCountInterval: (arg0: number) => void;
  isVisualPressed: () => boolean;
  setVisualPressed: (arg0: boolean) => void;
  setCursorPosition: (arg0: number, arg1: number) => void;
  goHome: (arg0: boolean) => void;
  goEnd: (arg0: boolean) => void;
  scheduleKeyRepeatTask: (arg0: number) => void;
  checkFocusTraversal: (arg0: number) => boolean;
}

export interface ScenePadStyle {
  background: SceneDrawable | null;
  knob: SceneDrawable | null;
}

export interface Touchpad {
  clear: () => void;
  firstAscendant: (arg0: unknown) => any;
  isTouchFocusListener: () => boolean;
  isTouchFocusTarget: () => boolean;
  drawDebug: (arg0: unknown) => void;
  clipBegin: (() => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => boolean);
  clipEnd: () => void;
  hasKeyboardFocus: () => boolean;
  hasScrollFocus: () => boolean;
  localToScreenCoordinates: <T extends SceneVector>(arg0: T) => T;
  screenToLocalCoordinates: <T extends SceneVector>(arg0: T) => T;
  addListener: (arg0: EventListener | null) => boolean;
  removeListener: (arg0: EventListener | null) => boolean;
  addCaptureListener: (arg0: EventListener | null) => boolean;
  removeCaptureListener: (arg0: EventListener | null) => boolean;
  getListeners: () => any;
  getCaptureListeners: () => any;
  clearListeners: () => void;
  fire: (arg0: Event) => boolean;
  notify: (arg0: Event, arg1: boolean) => boolean;
  addAction: (arg0: SceneAction) => void;
  removeAction: (arg0: SceneAction | null) => void;
  getActions: () => any;
  clearActions: () => void;
  hasActions: () => boolean;
  act: (arg0: number) => void;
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
  getColor: () => any;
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  setParent: (arg0: Group | null) => void;
  positionChanged: () => void;
  sizeChanged: () => void;
  scaleChanged: () => void;
  rotationChanged: () => void;
  drawDebugBounds: (arg0: any) => void;
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
  needsLayout: () => boolean;
  setStyle: (arg0: ScenePadStyle | null) => void;
  getStyle: () => ScenePadStyle;
  draw: (arg0: unknown, arg1: number) => void;
  isTouched: () => boolean;
  getResetOnTouchUp: () => boolean;
  setResetOnTouchUp: (arg0: boolean) => void;
  setDeadzone: (arg0: number) => void;
  getKnobX: () => number;
  getKnobY: () => number;
  getKnobPercentX: () => number;
  getKnobPercentY: () => number;
}

export interface Fixed {
  get: (() => number) & ((arg0: Actor | null) => number);
  toString: () => string;
}

export interface Actions {
  moveTo: ((arg0: number, arg1: number) => MoveToAction) &
    ((arg0: number, arg1: number, arg2: number) => MoveToAction) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: SceneCurve | null
    ) => MoveToAction);
  moveToAligned: ((arg0: number, arg1: number, arg2: number) => MoveToAction) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => MoveToAction) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: SceneCurve | null
    ) => MoveToAction);
  moveBy: ((arg0: number, arg1: number) => MoveByAction) &
    ((arg0: number, arg1: number, arg2: number) => MoveByAction) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: SceneCurve | null
    ) => MoveByAction);
  sizeTo: ((arg0: number, arg1: number) => SizeToAction) &
    ((arg0: number, arg1: number, arg2: number) => SizeToAction) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: SceneCurve | null
    ) => SizeToAction);
  sizeBy: ((arg0: number, arg1: number) => SizeByAction) &
    ((arg0: number, arg1: number, arg2: number) => SizeByAction) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: SceneCurve | null
    ) => SizeByAction);
  scaleTo: ((arg0: number, arg1: number) => ScaleToAction) &
    ((arg0: number, arg1: number, arg2: number) => ScaleToAction) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: SceneCurve | null
    ) => ScaleToAction);
  scaleBy: ((arg0: number, arg1: number) => ScaleByAction) &
    ((arg0: number, arg1: number, arg2: number) => ScaleByAction) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: SceneCurve | null
    ) => ScaleByAction);
  rotateTo: ((arg0: number) => RotateToAction) &
    ((arg0: number, arg1: number) => RotateToAction) &
    ((arg0: number, arg1: number, arg2: SceneCurve | null) => RotateToAction);
  rotateBy: ((arg0: number) => RotateByAction) &
    ((arg0: number, arg1: number) => RotateByAction) &
    ((arg0: number, arg1: number, arg2: SceneCurve | null) => RotateByAction);
  color: ((arg0: SceneColor) => ColorAction) &
    ((arg0: SceneColor, arg1: number) => ColorAction) &
    ((arg0: SceneColor, arg1: number, arg2: SceneCurve | null) => ColorAction);
  alpha: ((arg0: number) => AlphaAction) &
    ((arg0: number, arg1: number) => AlphaAction) &
    ((arg0: number, arg1: number, arg2: SceneCurve | null) => AlphaAction);
  fadeIn: ((arg0: number) => AlphaAction) &
    ((arg0: number, arg1: SceneCurve | null) => AlphaAction);
  fadeOut: ((arg0: number) => AlphaAction) &
    ((arg0: number, arg1: SceneCurve | null) => AlphaAction);
  parallel: ((...arg0: SceneAction[]) => ParallelAction) &
    ((arg0: SceneAction[]) => ParallelAction);
  sequence: ((...arg0: SceneAction[]) => SequenceAction) &
    ((arg0: SceneAction[]) => SequenceAction);
  show: () => VisibleAction;
  hide: () => VisibleAction;
  visible: (arg0: boolean) => VisibleAction;
  touchable: (arg0: SceneEnum) => TouchableAction;
  removeActor: (() => RemoveActorAction) & ((arg0: Actor) => RemoveActorAction);
  addListener: (
    arg0: EventListener,
    arg1: boolean,
    arg2?: Actor | null
  ) => AddListenerAction;
  removeListener: (
    arg0: EventListener,
    arg1: boolean,
    arg2?: Actor | null
  ) => RemoveListenerAction;
  run: (arg0: SceneRunnable | (() => void)) => RunnableAction;
  layout: (arg0: boolean) => LayoutAction;
  repeat: (arg0: number, arg1: SceneAction) => RepeatAction;
  forever: (arg0: SceneAction) => RepeatAction;
  delay: ((arg0: number) => DelayAction) &
    ((arg0: number, arg1: SceneAction) => DelayAction);
  timeScale: (arg0: number, arg1: SceneAction) => TimeScaleAction;
  after: (arg0: SceneAction) => AfterAction;
  addAction: ((arg0: SceneAction) => AddAction) &
    ((arg0: SceneAction, arg1: Actor) => AddAction);
  removeAction: ((arg0: SceneAction) => RemoveAction) &
    ((arg0: SceneAction, arg1: Actor) => RemoveAction);
  targeting: (arg0: Actor, arg1: SceneAction) => SceneAction;
}

export interface MoveToAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  getX: () => number;
  setX: (arg0: number) => void;
  getY: () => number;
  setY: (arg0: number) => void;
  getAlignment: () => number;
  setAlignment: (arg0: number) => void;
  getStartX: () => number;
  getStartY: () => number;
  setStartPosition: (arg0: number, arg1: number) => void;
  setPosition: (arg0: number, arg1: number, arg2?: number) => void;
}

export interface MoveByAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  updateRelative: (arg0: number) => void;
  getAmountX: () => number;
  setAmountX: (arg0: number) => void;
  getAmountY: () => number;
  setAmountY: (arg0: number) => void;
  setAmount: (arg0: number, arg1: number) => void;
}

export interface SizeToAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  getWidth: () => number;
  setWidth: (arg0: number) => void;
  getHeight: () => number;
  setHeight: (arg0: number) => void;
  setSize: (arg0: number, arg1: number) => void;
}

export interface SizeByAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  updateRelative: (arg0: number) => void;
  getAmountWidth: () => number;
  setAmountWidth: (arg0: number) => void;
  getAmountHeight: () => number;
  setAmountHeight: (arg0: number) => void;
  setAmount: (arg0: number, arg1: number) => void;
}

export interface ScaleToAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  getX: () => number;
  setX: (arg0: number) => void;
  getY: () => number;
  setY: (arg0: number) => void;
  setScale: (arg0: number, arg1?: number) => void;
}

export interface ScaleByAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  updateRelative: (arg0: number) => void;
  getAmountX: () => number;
  setAmountX: (arg0: number) => void;
  getAmountY: () => number;
  setAmountY: (arg0: number) => void;
  setAmount: (arg0: number, arg1?: number) => void;
}

export interface RotateToAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  getRotation: () => number;
  setRotation: (arg0: number) => void;
  isUseShortestDirection: () => boolean;
  setUseShortestDirection: (arg0: boolean) => void;
}

export interface RotateByAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  updateRelative: (arg0: number) => void;
  getAmount: () => number;
  setAmount: (arg0: number) => void;
}

export interface ColorAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  getEndColor: () => any;
  setEndColor: (arg0: SceneColor) => void;
  getColor: () => any | null;
  setColor: (arg0: SceneColor | null) => void;
}

export interface AlphaAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  getAlpha: () => number;
  setAlpha: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: SceneColor | null) => void;
}

export interface ParallelAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  getActions: () => any;
  addAction: (arg0: SceneAction) => void;
}

export interface SequenceAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  getActions: () => any;
  addAction: (arg0: SceneAction) => void;
}

export interface VisibleAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
}

export interface TouchableAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  getTouchable: () => SceneEnum | null;
  setTouchable: (arg0: SceneEnum | null) => void;
}

export interface RemoveActorAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
}

export interface AddListenerAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  getCapture: () => boolean;
  setCapture: (arg0: boolean) => void;
  getListener: () => EventListener | null;
  setListener: (arg0: EventListener | null) => void;
}

export interface RemoveListenerAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  getCapture: () => boolean;
  setCapture: (arg0: boolean) => void;
  getListener: () => EventListener | null;
  setListener: (arg0: EventListener | null) => void;
}

export interface SceneRunnable {
  run: () => void;
}

export interface RunnableAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  run: () => void;
  setRunnable: (arg0: SceneRunnable | (() => void) | null) => void;
  getRunnable: () => SceneRunnable | (() => void) | null;
}

export interface LayoutAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  isEnabled: () => boolean;
  setLayoutEnabled: (arg0: boolean) => void;
}

export interface RepeatAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  child: any;
  delegate: (arg0: number) => boolean;
  getAction: () => SceneAction | null;
  setAction: (arg0: SceneAction | null) => void;
  finish: () => void;
  getCount: () => number;
  setCount: (arg0: number) => void;
}

export interface DelayAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  child: any;
  delegate: (arg0: number) => boolean;
  getAction: () => SceneAction | null;
  setAction: (arg0: SceneAction | null) => void;
  finish: () => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
}

export interface TimeScaleAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  child: any;
  delegate: (arg0: number) => boolean;
  getAction: () => SceneAction | null;
  setAction: (arg0: SceneAction | null) => void;
  getScale: () => number;
  setScale: (arg0: number) => void;
}

export interface AfterAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  child: any;
  delegate: (arg0: number) => boolean;
  getAction: () => SceneAction | null;
  setAction: (arg0: SceneAction | null) => void;
}

export interface AddAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  getAction: () => SceneAction | null;
  setAction: (arg0: SceneAction | null) => void;
}

export interface RemoveAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  getAction: () => SceneAction | null;
  setAction: (arg0: SceneAction | null) => void;
}

export type CountdownEventAction<T = any> = {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  handle: (arg0: Event) => boolean;
  setActive: (arg0: boolean) => void;
  isActive: () => boolean;
};

export interface IntAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  getStart: () => number;
  setStart: (arg0: number) => void;
  getEnd: () => number;
  setEnd: (arg0: number) => void;
  getValue: () => number;
  setValue: (arg0: number) => void;
}

export interface FloatAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  getStart: () => number;
  setStart: (arg0: number) => void;
  getEnd: () => number;
  setEnd: (arg0: number) => void;
  getValue: () => number;
  setValue: (arg0: number) => void;
}

export interface DelegateAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  child: any;
  delegate: (arg0: number) => boolean;
  getAction: () => SceneAction | null;
  setAction: (arg0: SceneAction | null) => void;
}

export type EventAction<T = any> = {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  handle: (arg0: any) => boolean;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
};

export interface RelativeTemporalAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
  updateRelative: (arg0: number) => void;
}

export interface TemporalAction {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
}

export interface Action {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
}

export interface TintedDrawable {
  name: string | null;
  color: any;
}

export type DebugRect = any & {};

export interface TouchFocus {
  reset: () => void;
}

export interface FocusListener {
  handle: (arg0: Event) => boolean;
  keyboardFocusChanged: (arg0: FocusEvent, arg1: Actor, arg2: boolean) => void;
  scrollFocusChanged: (arg0: FocusEvent, arg1: Actor, arg2: boolean) => void;
}

export interface FocusEvent {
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
  isFocused: () => boolean;
  setFocused: (arg0: boolean) => void;
  getType: () => SceneEnum | null;
  setType: (arg0: SceneEnum | null) => void;
  getRelatedActor: () => Actor | null;
  setRelatedActor: (arg0: Actor | null) => void;
}

export interface ChangeListener {
  handle: (arg0: Event | null) => boolean;
  changed: (arg0: ChangeEvent, arg1: Actor) => void;
}

export interface ChangeEvent {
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
  getStage: () => Stage | null;
  setStage: (arg0: Stage | null) => void;
}

export interface DragListener {
  handle: (arg0: Event) => boolean;
  touchDown: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  touchUp: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  touchDragged: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  mouseMoved: (arg0: InputEvent, arg1: number, arg2: number) => boolean;
  enter: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  exit: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  scrolled: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  keyDown: (arg0: InputEvent, arg1: number) => boolean;
  keyUp: (arg0: InputEvent, arg1: number) => boolean;
  keyTyped: (arg0: InputEvent, arg1: number | string) => boolean;
  cancel: () => void;
  getButton: () => number;
  setButton: (arg0: number) => void;
  getTapSquareSize: () => number;
  setTapSquareSize: (arg0: number) => void;
  getTouchDownX: () => number;
  getTouchDownY: () => number;
  getDragDistance: () => number;
  isDragging: () => boolean;
  drag: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  dragStart: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  dragStop: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  getDeltaX: () => number;
  getDragStartX: () => number;
  getStageTouchDownX: () => number;
  getDragX: () => number;
  setDragStartX: (arg0: number) => void;
  getDeltaY: () => number;
  getDragStartY: () => number;
  getStageTouchDownY: () => number;
  getDragY: () => number;
  setDragStartY: (arg0: number) => void;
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

export interface SkinTile {
  getMinWidth: () => number;
  getMinHeight: () => number;
  getTopHeight: () => number;
  getBottomHeight: () => number;
  getLeftWidth: () => number;
  getRightWidth: () => number;
  getScale: () => number;
  getAlign: () => number;
  getName: () => string | null;
}

export interface SkinSprite {
  getWidth: () => number;
  getHeight: () => number;
}

export interface SkinRegion {
  getRegionWidth: () => number;
  getRegionHeight: () => number;
  getTexture: () => unknown;
}

export type SelectionItems<T> = {
  size: number;
  add: (arg0: T) => boolean;
  remove: (arg0: T) => boolean;
  contains: (arg0: T) => boolean;
  first: () => T;
  clear: () => void;
  orderedItems: () => SelectionArray<T>;
  iterator: () => SelectionIterator<T>;
};

export interface Layout {
  getMinWidth: () => number;
  getMinHeight: () => number;
  getPrefWidth: () => number;
  getPrefHeight: () => number;
  getMaxWidth: () => number;
  getMaxHeight: () => number;
  layout: () => void;
  setLayoutEnabled: (arg0: boolean) => void;
  setFillParent: (arg0: boolean) => void;
  validate: () => void;
  invalidate: () => void;
  invalidateHierarchy: () => void;
  pack: () => void;
}

export interface ListenerList {
  readonly size: number;
  get: (arg0: number) => EventListener;
  add: (arg0: EventListener) => void;
  removeValue: (arg0: EventListener, arg1: boolean) => boolean;
  clear: () => void;
}

export interface PointerListener {
  handle: (arg0: Event) => boolean;
  touchDown: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  touchUp: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  touchDragged: (arg0: InputEvent, arg1: number, arg2: number, arg3: number) => void;
  mouseMoved: (arg0: InputEvent, arg1: number, arg2: number) => boolean;
  enter: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  exit: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: Actor | null
  ) => void;
  scrolled: (
    arg0: InputEvent,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  keyDown: (arg0: InputEvent, arg1: number) => boolean;
  keyUp: (arg0: InputEvent, arg1: number) => boolean;
  keyTyped: (arg0: InputEvent, arg1: number | string) => boolean;
  cancel: () => void;
  getButton: () => number;
  setButton: (arg0: number) => void;
  getTapSquareSize: () => number;
  setTapSquareSize: (arg0: number) => void;
  getTouchDownX: () => number;
  getTouchDownY: () => number;
}

export type Type = SceneEnum;
export type TextFieldFilter = SceneFieldFilter;
export type UIUtils = object;

export interface DebugColor {
  r: number;
  g: number;
  b: number;
  a: number;
  set: ((arg0: SceneColor) => SceneColor) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => SceneColor);
}

export interface SceneChildren {
  readonly size: number;
  get: (arg0: number) => Actor;
  indexOf: (arg0: Actor, arg1: boolean) => number;
  begin: () => Actor[];
  end: () => void;
}

export interface SceneActionList {
  readonly size: number;
  get: (arg0: number) => SceneAction;
}

export interface SceneTemporal {
  actor: any;
  target: any;
  act: (arg0: number) => boolean;
  restart: () => void;
  reset: () => void;
  setActor: (arg0: Actor | null) => void;
  getActor: () => Actor | null;
  setTarget: (arg0: Actor | null) => void;
  getTarget: () => Actor | null;
  toString: () => string;
  getPool: () => any;
  setPool: (arg0: unknown) => void;
  finish: () => void;
  getDuration: () => number;
  setDuration: (arg0: number) => void;
  getTime: () => number;
  setTime: (arg0: number) => void;
  getInterpolation: () => SceneCurve | null;
  setInterpolation: (arg0: SceneCurve | null) => void;
  isReverse: () => boolean;
  setReverse: (arg0: boolean) => void;
  isComplete: () => boolean;
  begin: () => void;
  end: () => void;
  update: (arg0: number) => void;
}

export interface FinishableAction {
  finish: () => void;
}

export interface TextFieldListener {
  keyTyped: (arg0: any, arg1: number) => void;
}

export interface Disableable {
  isDisabled: () => boolean;
  setDisabled: (arg0: boolean) => void;
}

export interface Cullable {
  setCullingArea: (arg0: any) => void;
}

export interface TableCells {
  readonly size: number;
  get: (arg0: number) => Cell;
  peek: () => Cell;
}

export type DigitsOnlyFilter = SceneFieldFilter;
export type DefaultOnscreenKeyboard = SceneKeyboard;
export type OnscreenKeyboard = SceneKeyboard;
export type NativeOnscreenKeyboard = SceneKeyboard;

export interface LabelGlyphs {
  width: number;
  height: number;
  glyphCount: number;
  runs: SelectionArray<any>;
}

export declare const VerticalGroup: { new (): VerticalGroup };
export declare const HorizontalGroup: { new (): HorizontalGroup };
export declare const Node: {
  new <N = any, V = any, A extends Actor = Actor>(arg0?: A | null): Node<N, V, A>;
};
export declare const Tree: {
  new <N = any, V = any>(arg0: SceneTreeStyle | Skin, arg1?: string): Tree<N, V>;
};
export declare const TextTooltip: {
  new (arg0: string | null, arg1: SceneTooltipStyle | Skin, arg2?: string): TextTooltip;
  new (
    arg0: string | null,
    arg1: TooltipManager,
    arg2: SceneTooltipStyle | Skin,
    arg3?: string
  ): TextTooltip;
};
export declare const Tooltip: {
  new <T extends Actor = Actor>(arg0: T | null, arg1?: TooltipManager): Tooltip<T>;
};
export declare const TooltipManager: {
  new (): TooltipManager;
  getInstance: () => TooltipManager;
};
export declare const ActorGestureListener: {
  new (
    arg0?: number,
    arg1?: number,
    arg2?: number,
    arg3?: number
  ): ActorGestureListener;
};
export declare const DragScrollListener: { new (arg0: ScrollPane): DragScrollListener };
export declare const DragAndDrop: {
  new (): DragAndDrop;
  Source: { new (arg0: Actor | null): Source };
  Target: { new (arg0: Actor | null): Target };
};
export declare const Target: { new (arg0: Actor | null): Target };
export declare const Source: { new (arg0: Actor | null): Source };
export declare const Dialog: {
  new (arg0: string | null, arg1: SceneWindowStyle | Skin, arg2?: string): Dialog;
};
export declare const Window: {
  new (arg0: string | null, arg1: SceneWindowStyle | Skin, arg2?: string): Window;
};
export declare const ArraySelection: {
  new <T>(arg0: SelectionArray<T>): ArraySelection<T>;
};
export declare const Selection: { new <T>(): Selection<T> };
export declare const UIUtils: {
  readonly isMac: boolean;
  readonly isLinux: boolean;
  readonly isWindows: boolean;
  readonly isAndroid: boolean;
  readonly isIos: boolean;
  left: (arg0?: number) => boolean;
  right: (arg0?: number) => boolean;
  middle: (arg0?: number) => boolean;
  alt: (arg0?: number) => boolean;
  shift: (arg0?: number) => boolean;
  ctrl: (arg0?: number) => boolean;
};
export declare const Skin: {
  new (arg0?: unknown): Skin;
  new (arg0: unknown, arg1: unknown): Skin;
};
export declare const SplitPane: {
  new (
    arg0: Actor | null,
    arg1: Actor | null,
    arg2: boolean,
    arg3: PaneStyle | Skin,
    arg4?: string
  ): SplitPane;
};
export declare const ScrollPane: {
  new (arg0: Actor | null, arg1?: ScrollStyle | Skin, arg2?: string): ScrollPane;
};
export declare const Image: {
  new (arg0: Skin, arg1: string): Image;
  new (arg0: ImageTexture | ImagePatch | ImageRegion): Image;
  new (arg0?: SceneDrawable | null, arg1?: ImageScaling, arg2?: number): Image;
};
export declare const Stack: {
  new (...arg0: Actor[]): Stack;
  new (arg0: Actor[]): Stack;
};
export declare const ProgressBar: {
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: SceneBarStyle | Skin,
    arg5?: string
  ): ProgressBar;
};
export declare const Slider: {
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: SceneSliderStyle | Skin,
    arg5?: string
  ): Slider;
};
export declare const Container: {
  new <T = Actor>(): Container<T>;
  new <T = Actor>(arg0: T | null): Container<T>;
};
export declare const WidgetGroup: {
  new (): WidgetGroup;
  new (arg0: Actor[]): WidgetGroup;
  new (...arg0: Actor[]): WidgetGroup;
};
export declare const ParticleEffectActor: {
  new (arg0: any, arg1: boolean): ParticleEffectActor;
  new (arg0: any, arg1: any): ParticleEffectActor;
};
export declare const Widget: { new (): Widget };
export declare const Table: {
  new (arg0?: TableSkin | null): Table;
  backgroundTop: Value;
  backgroundLeft: Value;
  backgroundBottom: Value;
  backgroundRight: Value;
  debugTableColor: any;
  debugCellColor: any;
  debugActorColor: any;
};
export declare const Button: {
  new (): Button;
  new (arg0: Skin, arg1?: string): Button;
  new (arg0: Actor, arg1: Skin, arg2?: string): Button;
  new (arg0: SceneButtonStyle): Button;
  new (arg0: Actor, arg1: SceneButtonStyle): Button;
  new (
    arg0: SceneDrawable | null,
    arg1?: SceneDrawable | null,
    arg2?: SceneDrawable | null
  ): Button;
};
export declare const ImageButton: {
  new (arg0: Skin, arg1?: string): ImageButton;
  new (arg0: SceneImageStyle): ImageButton;
  new (
    arg0: SceneDrawable | null,
    arg1?: SceneDrawable | null,
    arg2?: SceneDrawable | null
  ): ImageButton;
};
export declare const CheckBox: {
  new (arg0: string | null, arg1: Skin | SceneCheckStyle, arg2?: string): CheckBox;
};
export declare const ImageTextButton: {
  new (
    arg0: string | null,
    arg1: Skin | SceneImageTextStyle,
    arg2?: string
  ): ImageTextButton;
};
export declare const TextButton: {
  new (arg0: string | null, arg1: Skin | SceneTextStyle, arg2?: string): TextButton;
};
export declare const Label: {
  new (
    arg0: string | SceneText | null,
    arg1: SceneLabelStyle | Skin,
    arg2?: string,
    arg3?: string | SceneColor
  ): Label;
};
export declare const List: {
  new <T>(arg0: SceneListStyle | Skin, arg1?: string): List<T>;
};
export declare const SelectBoxScrollPane: {
  new <T>(arg0: SelectBox<T>): SelectBoxScrollPane<T>;
};
export declare const SelectBox: {
  new <T>(arg0: SceneSelectStyle | Skin, arg1?: string): SelectBox<T>;
};
export declare const DefaultOnscreenKeyboard: { new (): SceneKeyboard };
export declare const DigitsOnlyFilter: { new (): SceneFieldFilter };
export declare const TextField: {
  new (arg0: string | null, arg1: SceneFieldStyle | Skin, arg2?: string): TextField;
  undoMax: number;
  keyRepeatInitialTime: number;
  keyRepeatTime: number;
  readonly BACKSPACE: number;
  readonly TAB: number;
  readonly NEWLINE: number;
  readonly CARRIAGE_RETURN: number;
  readonly DELETE: number;
  readonly BULLET: number;
  DEFAULT_ONSCREEN_KEYBOARD: SceneKeyboard;
};
export declare const TextFieldListener: {};
export declare const NativeOnscreenKeyboard: { new (): SceneKeyboard };
export declare const OnscreenKeyboard: {};
export declare const TextAreaListener: { new (arg0: TextArea): TextAreaListener };
export declare const TextFieldClickListener: {
  new (arg0: TextField): TextFieldClickListener;
};
export declare const TextArea: {
  new (arg0: string | null, arg1: SceneFieldStyle | Skin, arg2?: string): TextArea;
};
export declare const Touchpad: {
  new (arg0: number, arg1: ScenePadStyle | Skin, arg2?: string): Touchpad;
};
export declare const ButtonGroup: {
  new <T extends Button>(...arg0: T[]): ButtonGroup<T>;
  new <T extends Button>(arg0: T[]): ButtonGroup<T>;
};
export declare const Cell: { new <T = Actor>(): Cell<T>; defaults: () => Cell };
export declare const Fixed: {
  new (arg0: number): Fixed;
  valueOf: (arg0: number) => Fixed;
};
export declare const Value: {
  new (): Value;
  readonly zero: Fixed;
  minWidth: Value;
  minHeight: Value;
  prefWidth: Value;
  prefHeight: Value;
  maxWidth: Value;
  maxHeight: Value;
  percentWidth: ((arg0: number) => Value) & ((arg0: number, arg1: Actor) => Value);
  percentHeight: ((arg0: number) => Value) & ((arg0: number, arg1: Actor) => Value);
};
export declare const Actions: Actions & {
  new (): unknown;
  ACTION_POOLS: any;
  action: (arg0: unknown) => any;
  registerAction: (arg0: unknown, arg1: unknown) => void;
};
export declare const RepeatAction: { new (): RepeatAction; readonly FOREVER: number };
export declare const CountdownEventAction: {
  new <T = any>(arg0: unknown, arg1: number): CountdownEventAction<T>;
};
export declare const LayoutAction: { new (): LayoutAction };
export declare const RunnableAction: { new (): RunnableAction };
export declare const RemoveListenerAction: { new (): RemoveListenerAction };
export declare const AddListenerAction: { new (): AddListenerAction };
export declare const AfterAction: { new (): AfterAction };
export declare const TimeScaleAction: { new (): TimeScaleAction };
export declare const DelayAction: { new (arg0?: number): DelayAction };
export declare const RemoveAction: { new (): RemoveAction };
export declare const AddAction: { new (): AddAction };
export declare const SequenceAction: {
  new (): SequenceAction;
  new (arg0: SceneAction): SequenceAction;
  new (arg0: SceneAction, arg1: SceneAction): SequenceAction;
  new (arg0: SceneAction, arg1: SceneAction, arg2: SceneAction): SequenceAction;
  new (
    arg0: SceneAction,
    arg1: SceneAction,
    arg2: SceneAction,
    arg3: SceneAction
  ): SequenceAction;
  new (
    arg0: SceneAction,
    arg1: SceneAction,
    arg2: SceneAction,
    arg3: SceneAction,
    arg4: SceneAction
  ): SequenceAction;
};
export declare const ParallelAction: {
  new (): ParallelAction;
  new (arg0: SceneAction): ParallelAction;
  new (arg0: SceneAction, arg1: SceneAction): ParallelAction;
  new (arg0: SceneAction, arg1: SceneAction, arg2: SceneAction): ParallelAction;
  new (
    arg0: SceneAction,
    arg1: SceneAction,
    arg2: SceneAction,
    arg3: SceneAction
  ): ParallelAction;
  new (
    arg0: SceneAction,
    arg1: SceneAction,
    arg2: SceneAction,
    arg3: SceneAction,
    arg4: SceneAction
  ): ParallelAction;
};
export declare const RemoveActorAction: { new (): RemoveActorAction };
export declare const TouchableAction: { new (): TouchableAction };
export declare const VisibleAction: { new (): VisibleAction };
export declare const RotateByAction: { new (): RotateByAction };
export declare const ScaleByAction: { new (): ScaleByAction };
export declare const SizeByAction: { new (): SizeByAction };
export declare const MoveByAction: { new (): MoveByAction };
export declare const ColorAction: { new (): ColorAction };
export declare const AlphaAction: { new (): AlphaAction };
export declare const RotateToAction: {
  new (): RotateToAction;
  new (arg0: boolean): RotateToAction;
};
export declare const ScaleToAction: { new (): ScaleToAction };
export declare const SizeToAction: { new (): SizeToAction };
export declare const MoveToAction: { new (): MoveToAction };
export declare const IntAction: {
  new (): IntAction;
  new (arg0: number, arg1: number, arg2?: number, arg3?: SceneCurve | null): IntAction;
};
export declare const FloatAction: {
  new (): FloatAction;
  new (
    arg0: number,
    arg1: number,
    arg2?: number,
    arg3?: SceneCurve | null
  ): FloatAction;
};
export declare const Group: { new (): Group };
export declare const DelegateAction: { new (): DelegateAction };
export declare const EventAction: { new <T = any>(arg0: unknown): EventAction<T> };
export declare const RelativeTemporalAction: { new (): RelativeTemporalAction };
export declare const TemporalAction: {
  new (arg0?: number, arg1?: SceneCurve | null): TemporalAction;
};
export declare const Action: { new (): Action };
export declare const FinishableAction: {};
export declare const TextFieldFilter: {};
export declare const Layout: {};
export declare const Cullable: {};
export declare const Disableable: {};
export declare const Styleable: {};
export declare const EventListener: {};
export declare const TintedDrawable: { new (): TintedDrawable };
export declare const DebugRect: { new (): DebugRect };
export declare const TouchFocus: { new (): TouchFocus };
export declare const FocusListener: { new (): FocusListener };
export declare const ChangeListener: { new (): ChangeListener };
export declare const ChangeEvent: { new (): ChangeEvent };
export declare const Actor: { new (): Actor; POOLS: any };
export declare const Stage: { new (arg0?: any, arg1?: unknown): Stage };
export declare const Payload: { new (): Payload };
export declare const ClickListener: {
  new (arg0?: number): ClickListener;
  visualPressedDuration: number;
};
export declare const DragListener: { new (): DragListener };
export declare const InputListener: { new (): InputListener };
export declare const Type: TypeEnum;
export declare const FocusEvent: {
  new (): FocusEvent;
  readonly Type: {
    readonly keyboard: SceneEnum;
    readonly scroll: SceneEnum;
    values: () => SceneEnum[];
    valueOf: (arg0: string) => SceneEnum;
  };
};
export declare const InputEvent: { new (): InputEvent };
export declare const Event: { new (): Event };
