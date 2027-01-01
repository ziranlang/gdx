// Generated from the ZX01 image descriptor table.
export interface Viewport {
  update: (arg0: number, arg1: number, arg2?: boolean) => void;
  apply: (arg0?: boolean) => void;
  project: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  unproject: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  getPickRay: (arg0: number, arg1: number) => Ray;
  calculateScissors: (arg0: Matrix4, arg1: Rectangle, arg2: Rectangle) => void;
  toScreenCoordinates: (arg0: Vector2, arg1: Matrix4) => Vector2;
  setWorldSize: (arg0: number, arg1: number) => void;
  setScreenPosition: (arg0: number, arg1: number) => void;
  setScreenSize: (arg0: number, arg1: number) => void;
  setScreenBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  getCamera: () => Camera;
  setCamera: (arg0: Camera) => void;
  getScreenX: () => number;
  setScreenX: (arg0: number) => void;
  getScreenY: () => number;
  setScreenY: (arg0: number) => void;
  getScreenWidth: () => number;
  setScreenWidth: (arg0: number) => void;
  getScreenHeight: () => number;
  setScreenHeight: (arg0: number) => void;
  getWorldWidth: () => number;
  setWorldWidth: (arg0: number) => void;
  getWorldHeight: () => number;
  setWorldHeight: (arg0: number) => void;
  getLeftGutterWidth: () => number;
  getRightGutterX: () => number;
  getRightGutterWidth: () => number;
  getBottomGutterHeight: () => number;
  getTopGutterY: () => number;
  getTopGutterHeight: () => number;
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
  setToRandomDirection: () => Vector2;
  toString: () => string;
  fromString: (arg0: string) => Vector2;
  idt: (arg0: Vector2 | null) => boolean;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  interpolate: (
    arg0: Vector2,
    arg1: number,
    arg2: { apply: (arg0: number) => number }
  ) => Vector2;
  mul: (arg0: { val: number[] }) => Vector2;
}

export interface Vector3 {
  x: number;
  y: number;
  z: number;
  set: (arg0: number, arg1: number, arg2: number) => Vector3;
}

export interface Ray {
  readonly origin: Vector3;
  readonly direction: Vector3;
}

export interface Matrix4 {
  readonly val: number[];
}

export interface Rectangle {
  x: number;
  y: number;
  width: number;
  height: number;
}

export interface Camera {
  viewportWidth: number;
  viewportHeight: number;
  readonly position: Vector3;
  readonly direction: Vector3;
  readonly up: Vector3;
  readonly combined: Matrix4;
  readonly invProjectionView: Matrix4;
  update: (arg0?: boolean) => void;
  project: (
    arg0: Vector3,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => Vector3;
  unproject: (
    arg0: Vector3,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => Vector3;
  getPickRay: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => Ray;
}

export interface SpriteBatch {
  begin: () => void;
  draw: (
    arg0: ImageTexture,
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

export interface ImageTexture {
  getWidth: () => number;
  getHeight: () => number;
  dispose: () => void;
}

export interface Element {
  getName: () => string;
  getParent: () => Element | null;
  getChildren: () => GdxArray<Element> | null;
  getChild: (arg0: number) => Element;
  getChildCount: () => number;
  addChild: (arg0: Element) => void;
  removeChild: (arg0: number | Element) => void;
  replaceChild: (arg0: Element, arg1: Element) => void;
  remove: () => void;
  getChildByName: (arg0: string) => Element | null;
  getChildByNameRecursive: (arg0: string) => Element | null;
  hasChild: (arg0: string) => boolean;
  hasChildRecursive: (arg0: string) => boolean;
  getChildrenByName: (arg0: string) => GdxArray<Element>;
  getChildrenByNameRecursively: (arg0: string) => GdxArray<Element>;
  getText: () => string | null;
  setText: (arg0: string | null) => void;
  getAttributes: () => ElementAttributes | null;
  hasAttribute: (arg0: string) => boolean;
  setAttribute: (arg0: string, arg1: string) => void;
  getAttribute: ((arg0: string, arg1?: string) => string) &
    ((arg0: string, arg1: string | null) => string | null);
  get: ((arg0: string, arg1?: string) => string) &
    ((arg0: string, arg1: string | null) => string | null);
  getBoolean: (arg0: string, arg1?: boolean) => boolean;
  getBooleanAttribute: (arg0: string, arg1?: boolean) => boolean;
  getFloat: (arg0: string, arg1?: number) => number;
  getFloatAttribute: (arg0: string, arg1?: number) => number;
  getInt: (arg0: string, arg1?: number) => number;
  getIntAttribute: (arg0: string, arg1?: number) => number;
  toString: (arg0?: string) => string;
}

export interface ElementAttributes {
  size: number;
  get: (arg0: string) => string | null;
  put: (arg0: string, arg1: string) => string | null;
  containsKey: (arg0: string) => boolean;
  remove: (arg0: string) => string | null;
  clear: () => void;
}

export type GdxArray<T = unknown> = {
  items: T[];
  size: number;
  ordered: boolean;
  add: (arg0: T | null, arg1?: T | null, arg2?: T | null, arg3?: T | null) => void;
  addAll: (arg0: GdxArray<T> | T[], arg1?: number, arg2?: number) => void;
  get: (arg0: number) => T;
  set: (arg0: number, arg1: T) => void;
  insert: (arg0: number, arg1: T) => void;
  insertRange: (arg0: number, arg1: number) => void;
  swap: (arg0: number, arg1: number) => void;
  contains: (arg0: T | null, arg1: boolean) => boolean;
  indexOf: (arg0: T | null, arg1: boolean) => number;
  lastIndexOf: (arg0: T | null, arg1: boolean) => number;
  removeValue: (arg0: T | null, arg1: boolean) => boolean;
  removeIndex: (arg0: number) => T;
  removeRange: (arg0: number, arg1: number) => void;
  removeAll: (arg0: GdxArray<T>, arg1: boolean) => boolean;
  pop: () => T;
  peek: () => T;
  first: () => T;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: () => void;
  shrink: () => T[];
  ensureCapacity: (arg0: number) => T[];
  setSize: (arg0: number) => T[];
  reverse: () => void;
  truncate: (arg0: number) => void;
  toArray: () => T[];
  equals: (arg0: unknown) => boolean;
  equalsIdentity: (arg0: unknown) => boolean;
  hashCode: () => number;
  sort: (arg0?: unknown) => void;
  containsAll: (arg0: GdxArray<T>, arg1: boolean) => boolean;
  containsAny: (arg0: GdxArray<T>, arg1: boolean) => boolean;
  replaceFirst: (arg0: T | null, arg1: boolean, arg2: T) => boolean;
  replaceAll: (arg0: T | null, arg1: boolean, arg2: T) => number;
};

export interface Texture {
  getWidth: () => number;
  getHeight: () => number;
  dispose: () => void;
  readonly glTarget: number;
  bind: (arg0?: number) => void;
  getDepth: () => number;
  isManaged: () => boolean;
  getTextureObjectHandle: () => number;
  getMinFilter: () => TextureParameter;
  getMagFilter: () => TextureParameter;
  getUWrap: () => TextureParameter;
  getVWrap: () => TextureParameter;
  setFilter: (arg0: TextureParameter, arg1: TextureParameter) => void;
  unsafeSetFilter: (
    arg0: TextureParameter | null,
    arg1: TextureParameter | null,
    arg2?: boolean
  ) => void;
  setWrap: (arg0: TextureParameter, arg1: TextureParameter) => void;
  unsafeSetWrap: (
    arg0: TextureParameter | null,
    arg1: TextureParameter | null,
    arg2?: boolean
  ) => void;
  getAnisotropicFilter: () => number;
  setAnisotropicFilter: (arg0: number) => number;
  unsafeSetAnisotropicFilter: (arg0: number, arg1?: boolean) => number;
  load: (arg0: TextureData) => void;
  getTextureData: () => TextureData;
  draw: (arg0: any, arg1: number, arg2: number) => void;
  toString: () => string;
}

export interface TextureParameter {
  name: () => string;
  ordinal: () => number;
  getGLEnum: () => number;
}

export type TextureData = any;

export interface Application {
  log: (arg0: string, arg1: string, arg2?: unknown) => void;
  error: (arg0: string, arg1: string, arg2?: unknown) => void;
  debug: (arg0: string, arg1: string, arg2?: unknown) => void;
  getType: () => any;
  getVersion: () => number;
  getJavaHeap: () => number;
  getNativeHeap: () => number;
  getApplicationListener: () => ApplicationListener;
  getGraphics: () => Graphics;
  getInput: () => Input;
  getClipboard: () => Clipboard;
  getFiles: () => any;
  getPreferences: (arg0: string) => any;
  postRunnable: (arg0: Runnable | (() => void)) => void;
  exit: () => void;
  addLifecycleListener: (arg0: LifecycleListener) => void;
  removeLifecycleListener: (arg0: LifecycleListener) => void;
  setLogLevel: (arg0: number) => void;
  getLogLevel: () => number;
  setApplicationLogger: (arg0: ApplicationLogger) => void;
  getApplicationLogger: () => ApplicationLogger;
  getAudio: () => any;
  getNet: () => any;
}

export interface ApplicationListener {
  create: () => void;
  resize: (arg0: number, arg1: number) => void;
  render: () => void;
  pause: () => void;
  resume: () => void;
  dispose: () => void;
}

export interface Graphics {
  supportsExtension: (arg0: string) => boolean;
  getWidth: () => number;
  getHeight: () => number;
  getDeltaTime: () => number;
  getBackBufferWidth: () => number;
  getBackBufferHeight: () => number;
  getBackBufferScale: () => number;
  getRawDeltaTime: () => number;
  getGL20: () => GL20Calls | null;
  getGL30: () => GL30Calls | null;
  getGL31: () => GL31Calls | null;
  getGL32: () => GL32Calls | null;
  setGL20: (arg0: GL20Calls | null) => void;
  setGL30: (arg0: GL30Calls | null) => void;
  setGL31: (arg0: GL31Calls | null) => void;
  setGL32: (arg0: GL32Calls | null) => void;
  isGL30Available: () => boolean;
  isGL31Available: () => boolean;
  isGL32Available: () => boolean;
  getSafeInsetLeft: () => number;
  getSafeInsetTop: () => number;
  getSafeInsetBottom: () => number;
  getSafeInsetRight: () => number;
  getFrameId: () => number;
  getFramesPerSecond: () => number;
  getType: () => any;
  getGLVersion: () => any;
  getPpiX: () => number;
  getPpiY: () => number;
  getPpcX: () => number;
  getPpcY: () => number;
  getDensity: () => number;
  supportsDisplayModeChange: () => boolean;
  getPrimaryMonitor: () => any;
  getMonitor: () => any;
  getMonitors: () => any;
  getDisplayModes: (arg0?: any) => any;
  getDisplayMode: (arg0?: any) => any;
  setFullscreenMode: (arg0: any) => boolean;
  setWindowedMode: (arg0: number, arg1: number) => boolean;
  setTitle: (arg0: string) => void;
  setUndecorated: (arg0: boolean) => void;
  setResizable: (arg0: boolean) => void;
  setVSync: (arg0: boolean) => void;
  setForegroundFPS: (arg0: number) => void;
  getBufferFormat: () => any;
  setContinuousRendering: (arg0: boolean) => void;
  isContinuousRendering: () => boolean;
  requestRendering: () => void;
  isFullscreen: () => boolean;
  newCursor: (arg0: any, arg1: number, arg2: number) => any;
  setCursor: (arg0: any) => void;
  setSystemCursor: (arg0: any) => void;
}

export interface GL20Calls {
  glActiveTexture: (arg0: number) => void;
  glAttachShader: (arg0: number, arg1: number) => void;
  glBindAttribLocation: (arg0: number, arg1: number, arg2: string) => void;
  glBindBuffer: (arg0: number, arg1: number) => void;
  glBindFramebuffer: (arg0: number, arg1: number) => void;
  glBindRenderbuffer: (arg0: number, arg1: number) => void;
  glBindTexture: (arg0: number, arg1: number) => void;
  glBlendColor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glBlendEquation: (arg0: number) => void;
  glBlendEquationSeparate: (arg0: number, arg1: number) => void;
  glBlendFunc: (arg0: number, arg1: number) => void;
  glBlendFuncSeparate: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glBufferData: (arg0: number, arg1: number, arg2: unknown, arg3: number) => void;
  glBufferSubData: (arg0: number, arg1: number, arg2: number, arg3: unknown) => void;
  glCheckFramebufferStatus: (arg0: number) => number;
  glClear: (arg0: number) => void;
  glClearColor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glClearDepthf: (arg0: number) => void;
  glClearStencil: (arg0: number) => void;
  glColorMask: (arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean) => void;
  glCompileShader: (arg0: number) => void;
  glCompressedTexImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: unknown
  ) => void;
  glCompressedTexSubImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void;
  glCopyTexImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => void;
  glCopyTexSubImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => void;
  glCreateProgram: () => number;
  glCreateShader: (arg0: number) => number;
  glCullFace: (arg0: number) => void;
  glDeleteBuffer: (arg0: number) => void;
  glDeleteBuffers: (arg0: number, arg1: unknown) => void;
  glDeleteFramebuffer: (arg0: number) => void;
  glDeleteFramebuffers: (arg0: number, arg1: unknown) => void;
  glDeleteProgram: (arg0: number) => void;
  glDeleteRenderbuffer: (arg0: number) => void;
  glDeleteRenderbuffers: (arg0: number, arg1: unknown) => void;
  glDeleteShader: (arg0: number) => void;
  glDeleteTexture: (arg0: number) => void;
  glDeleteTextures: (arg0: number, arg1: unknown) => void;
  glDepthFunc: (arg0: number) => void;
  glDepthMask: (arg0: boolean) => void;
  glDepthRangef: (arg0: number, arg1: number) => void;
  glDetachShader: (arg0: number, arg1: number) => void;
  glDisable: (arg0: number) => void;
  glDisableVertexAttribArray: (arg0: number) => void;
  glDrawArrays: (arg0: number, arg1: number, arg2: number) => void;
  glDrawElements: ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: unknown) => void);
  glEnable: (arg0: number) => void;
  glEnableVertexAttribArray: (arg0: number) => void;
  glFinish: () => void;
  glFlush: () => void;
  glFramebufferRenderbuffer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glFramebufferTexture2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glFrontFace: (arg0: number) => void;
  glGenBuffer: () => number;
  glGenBuffers: (arg0: number, arg1: unknown) => void;
  glGenFramebuffer: () => number;
  glGenFramebuffers: (arg0: number, arg1: unknown) => void;
  glGenRenderbuffer: () => number;
  glGenRenderbuffers: (arg0: number, arg1: unknown) => void;
  glGenTexture: () => number;
  glGenTextures: (arg0: number, arg1: unknown) => void;
  glGenerateMipmap: (arg0: number) => void;
  glGetActiveAttrib: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => string;
  glGetActiveUniform: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => string;
  glGetAttachedShaders: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => void;
  glGetAttribLocation: (arg0: number, arg1: string) => number;
  glGetBooleanv: (arg0: number, arg1: unknown) => void;
  glGetBufferParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetError: () => number;
  glGetFloatv: (arg0: number, arg1: unknown) => void;
  glGetFramebufferAttachmentParameteriv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glGetIntegerv: (arg0: number, arg1: unknown) => void;
  glGetProgramInfoLog: (arg0: number) => string;
  glGetProgramiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetRenderbufferParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetShaderInfoLog: (arg0: number) => string;
  glGetShaderPrecisionFormat: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => void;
  glGetShaderiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetString: (arg0: number) => string;
  glGetTexParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetTexParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetUniformLocation: (arg0: number, arg1: string) => number;
  glGetUniformfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetUniformiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribPointerv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glHint: (arg0: number, arg1: number) => void;
  glIsBuffer: (arg0: number) => boolean;
  glIsEnabled: (arg0: number) => boolean;
  glIsFramebuffer: (arg0: number) => boolean;
  glIsProgram: (arg0: number) => boolean;
  glIsRenderbuffer: (arg0: number) => boolean;
  glIsShader: (arg0: number) => boolean;
  glIsTexture: (arg0: number) => boolean;
  glLineWidth: (arg0: number) => void;
  glLinkProgram: (arg0: number) => void;
  glPixelStorei: (arg0: number, arg1: number) => void;
  glPolygonOffset: (arg0: number, arg1: number) => void;
  glReadPixels: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: unknown
  ) => void;
  glReleaseShaderCompiler: () => void;
  glRenderbufferStorage: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glSampleCoverage: (arg0: number, arg1: boolean) => void;
  glScissor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glShaderBinary: (
    arg0: number,
    arg1: unknown,
    arg2: number,
    arg3: unknown,
    arg4: number
  ) => void;
  glShaderSource: (arg0: number, arg1: string) => void;
  glStencilFunc: (arg0: number, arg1: number, arg2: number) => void;
  glStencilFuncSeparate: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glStencilMask: (arg0: number) => void;
  glStencilMaskSeparate: (arg0: number, arg1: number) => void;
  glStencilOp: (arg0: number, arg1: number, arg2: number) => void;
  glStencilOpSeparate: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glTexImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void;
  glTexParameterf: (arg0: number, arg1: number, arg2: number) => void;
  glTexParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glTexParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glTexParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glTexSubImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void;
  glUniform1f: (arg0: number, arg1: number) => void;
  glUniform1fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform1i: (arg0: number, arg1: number) => void;
  glUniform1iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform2f: (arg0: number, arg1: number, arg2: number) => void;
  glUniform2fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform2i: (arg0: number, arg1: number, arg2: number) => void;
  glUniform2iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform3f: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glUniform3fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform3i: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glUniform3iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform4f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glUniform4fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform4i: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glUniform4iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniformMatrix2fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUniformMatrix3fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUniformMatrix4fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUseProgram: (arg0: number) => void;
  glValidateProgram: (arg0: number) => void;
  glVertexAttrib1f: (arg0: number, arg1: number) => void;
  glVertexAttrib1fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib2f: (arg0: number, arg1: number, arg2: number) => void;
  glVertexAttrib2fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib3f: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glVertexAttrib3fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib4f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glVertexAttrib4fv: (arg0: number, arg1: unknown) => void;
  glVertexAttribPointer: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: number,
    arg5: number
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: boolean,
      arg4: number,
      arg5: unknown
    ) => void);
  glViewport: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
}

export interface GL30Calls {
  glActiveTexture: (arg0: number) => void;
  glAttachShader: (arg0: number, arg1: number) => void;
  glBindAttribLocation: (arg0: number, arg1: number, arg2: string) => void;
  glBindBuffer: (arg0: number, arg1: number) => void;
  glBindFramebuffer: (arg0: number, arg1: number) => void;
  glBindRenderbuffer: (arg0: number, arg1: number) => void;
  glBindTexture: (arg0: number, arg1: number) => void;
  glBlendColor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glBlendEquation: (arg0: number) => void;
  glBlendEquationSeparate: (arg0: number, arg1: number) => void;
  glBlendFunc: (arg0: number, arg1: number) => void;
  glBlendFuncSeparate: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glBufferData: (arg0: number, arg1: number, arg2: unknown, arg3: number) => void;
  glBufferSubData: (arg0: number, arg1: number, arg2: number, arg3: unknown) => void;
  glCheckFramebufferStatus: (arg0: number) => number;
  glClear: (arg0: number) => void;
  glClearColor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glClearDepthf: (arg0: number) => void;
  glClearStencil: (arg0: number) => void;
  glColorMask: (arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean) => void;
  glCompileShader: (arg0: number) => void;
  glCompressedTexImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: unknown
  ) => void;
  glCompressedTexSubImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void;
  glCopyTexImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => void;
  glCopyTexSubImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => void;
  glCreateProgram: () => number;
  glCreateShader: (arg0: number) => number;
  glCullFace: (arg0: number) => void;
  glDeleteBuffer: (arg0: number) => void;
  glDeleteBuffers: (arg0: number, arg1: unknown) => void;
  glDeleteFramebuffer: (arg0: number) => void;
  glDeleteFramebuffers: (arg0: number, arg1: unknown) => void;
  glDeleteProgram: (arg0: number) => void;
  glDeleteRenderbuffer: (arg0: number) => void;
  glDeleteRenderbuffers: (arg0: number, arg1: unknown) => void;
  glDeleteShader: (arg0: number) => void;
  glDeleteTexture: (arg0: number) => void;
  glDeleteTextures: (arg0: number, arg1: unknown) => void;
  glDepthFunc: (arg0: number) => void;
  glDepthMask: (arg0: boolean) => void;
  glDepthRangef: (arg0: number, arg1: number) => void;
  glDetachShader: (arg0: number, arg1: number) => void;
  glDisable: (arg0: number) => void;
  glDisableVertexAttribArray: (arg0: number) => void;
  glDrawArrays: (arg0: number, arg1: number, arg2: number) => void;
  glDrawElements: ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: unknown) => void);
  glEnable: (arg0: number) => void;
  glEnableVertexAttribArray: (arg0: number) => void;
  glFinish: () => void;
  glFlush: () => void;
  glFramebufferRenderbuffer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glFramebufferTexture2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glFrontFace: (arg0: number) => void;
  glGenBuffer: () => number;
  glGenBuffers: (arg0: number, arg1: unknown) => void;
  glGenFramebuffer: () => number;
  glGenFramebuffers: (arg0: number, arg1: unknown) => void;
  glGenRenderbuffer: () => number;
  glGenRenderbuffers: (arg0: number, arg1: unknown) => void;
  glGenTexture: () => number;
  glGenTextures: (arg0: number, arg1: unknown) => void;
  glGenerateMipmap: (arg0: number) => void;
  glGetActiveAttrib: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => string;
  glGetActiveUniform: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => string;
  glGetAttachedShaders: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => void;
  glGetAttribLocation: (arg0: number, arg1: string) => number;
  glGetBooleanv: (arg0: number, arg1: unknown) => void;
  glGetBufferParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetError: () => number;
  glGetFloatv: (arg0: number, arg1: unknown) => void;
  glGetFramebufferAttachmentParameteriv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glGetIntegerv: (arg0: number, arg1: unknown) => void;
  glGetProgramInfoLog: (arg0: number) => string;
  glGetProgramiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetRenderbufferParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetShaderInfoLog: (arg0: number) => string;
  glGetShaderPrecisionFormat: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => void;
  glGetShaderiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetString: (arg0: number) => string;
  glGetTexParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetTexParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetUniformLocation: (arg0: number, arg1: string) => number;
  glGetUniformfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetUniformiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribPointerv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glHint: (arg0: number, arg1: number) => void;
  glIsBuffer: (arg0: number) => boolean;
  glIsEnabled: (arg0: number) => boolean;
  glIsFramebuffer: (arg0: number) => boolean;
  glIsProgram: (arg0: number) => boolean;
  glIsRenderbuffer: (arg0: number) => boolean;
  glIsShader: (arg0: number) => boolean;
  glIsTexture: (arg0: number) => boolean;
  glLineWidth: (arg0: number) => void;
  glLinkProgram: (arg0: number) => void;
  glPixelStorei: (arg0: number, arg1: number) => void;
  glPolygonOffset: (arg0: number, arg1: number) => void;
  glReadPixels: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: unknown
  ) => void;
  glReleaseShaderCompiler: () => void;
  glRenderbufferStorage: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glSampleCoverage: (arg0: number, arg1: boolean) => void;
  glScissor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glShaderBinary: (
    arg0: number,
    arg1: unknown,
    arg2: number,
    arg3: unknown,
    arg4: number
  ) => void;
  glShaderSource: (arg0: number, arg1: string) => void;
  glStencilFunc: (arg0: number, arg1: number, arg2: number) => void;
  glStencilFuncSeparate: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glStencilMask: (arg0: number) => void;
  glStencilMaskSeparate: (arg0: number, arg1: number) => void;
  glStencilOp: (arg0: number, arg1: number, arg2: number) => void;
  glStencilOpSeparate: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glTexParameterf: (arg0: number, arg1: number, arg2: number) => void;
  glTexParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glTexParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glTexParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniform1f: (arg0: number, arg1: number) => void;
  glUniform1fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform1i: (arg0: number, arg1: number) => void;
  glUniform1iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform2f: (arg0: number, arg1: number, arg2: number) => void;
  glUniform2fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform2i: (arg0: number, arg1: number, arg2: number) => void;
  glUniform2iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform3f: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glUniform3fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform3i: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glUniform3iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform4f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glUniform4fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform4i: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glUniform4iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniformMatrix2fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUniformMatrix3fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUniformMatrix4fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUseProgram: (arg0: number) => void;
  glValidateProgram: (arg0: number) => void;
  glVertexAttrib1f: (arg0: number, arg1: number) => void;
  glVertexAttrib1fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib2f: (arg0: number, arg1: number, arg2: number) => void;
  glVertexAttrib2fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib3f: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glVertexAttrib3fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib4f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glVertexAttrib4fv: (arg0: number, arg1: unknown) => void;
  glVertexAttribPointer: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: number,
    arg5: number
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: boolean,
      arg4: number,
      arg5: unknown
    ) => void);
  glViewport: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glBeginQuery: (arg0: number, arg1: number) => void;
  glBeginTransformFeedback: (arg0: number) => void;
  glBindBufferBase: (arg0: number, arg1: number, arg2: number) => void;
  glBindBufferRange: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glBindSampler: (arg0: number, arg1: number) => void;
  glBindTransformFeedback: (arg0: number, arg1: number) => void;
  glBindVertexArray: (arg0: number) => void;
  glBlitFramebuffer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number
  ) => void;
  glClearBufferfi: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glClearBufferfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glClearBufferiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glClearBufferuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glCopyBufferSubData: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glCopyTexSubImage3D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number
  ) => void;
  glDeleteQueries: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDeleteSamplers: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDeleteTransformFeedbacks: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDeleteVertexArrays: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDrawArraysInstanced: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glDrawBuffers: (arg0: number, arg1: unknown) => void;
  glDrawElementsInstanced: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glDrawRangeElements: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: unknown
    ) => void);
  glEndQuery: (arg0: number) => void;
  glEndTransformFeedback: () => void;
  glFlushMappedBufferRange: (arg0: number, arg1: number, arg2: number) => void;
  glFramebufferTextureLayer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glGenQueries: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGenSamplers: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGenTransformFeedbacks: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGenVertexArrays: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGetActiveUniformBlockName: ((arg0: number, arg1: number) => string) &
    ((arg0: number, arg1: number, arg2: unknown, arg3: unknown) => void);
  glGetActiveUniformBlockiv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glGetActiveUniformsiv: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: number,
    arg4: unknown
  ) => void;
  glGetBufferParameteri64v: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetBufferPointerv: (arg0: number, arg1: number) => unknown;
  glGetFragDataLocation: (arg0: number, arg1: string) => number;
  glGetInteger64v: (arg0: number, arg1: unknown) => void;
  glGetQueryObjectuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetQueryiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetSamplerParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetSamplerParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetStringi: (arg0: number, arg1: number) => string;
  glGetUniformBlockIndex: (arg0: number, arg1: string) => number;
  glGetUniformIndices: (arg0: number, arg1: string[], arg2: unknown) => void;
  glGetUniformuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribIiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribIuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glInvalidateFramebuffer: (arg0: number, arg1: number, arg2: unknown) => void;
  glInvalidateSubFramebuffer: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number
  ) => void;
  glIsQuery: (arg0: number) => boolean;
  glIsSampler: (arg0: number) => boolean;
  glIsTransformFeedback: (arg0: number) => boolean;
  glIsVertexArray: (arg0: number) => boolean;
  glMapBufferRange: (arg0: number, arg1: number, arg2: number, arg3: number) => unknown;
  glPauseTransformFeedback: () => void;
  glProgramParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glReadBuffer: (arg0: number) => void;
  glRenderbufferStorageMultisample: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glResumeTransformFeedback: () => void;
  glSamplerParameterf: (arg0: number, arg1: number, arg2: number) => void;
  glSamplerParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glSamplerParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glSamplerParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glTexImage2D: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void);
  glTexSubImage2D: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void);
  glTexImage3D: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number
  ) => void) &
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
      arg9: unknown
    ) => void);
  glTexSubImage3D: ((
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
    arg10: number
  ) => void) &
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
      arg10: unknown
    ) => void);
  glTransformFeedbackVaryings: (arg0: number, arg1: string[], arg2: number) => void;
  glUniform1uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniform3uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniform4uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniformBlockBinding: (arg0: number, arg1: number, arg2: number) => void;
  glUniformMatrix2x3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix2x4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix3x2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix3x4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix4x2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix4x3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUnmapBuffer: (arg0: number) => boolean;
  glVertexAttribDivisor: (arg0: number, arg1: number) => void;
  glVertexAttribI4i: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glVertexAttribI4ui: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glVertexAttribIPointer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
}

export interface GL31Calls {
  glActiveTexture: (arg0: number) => void;
  glAttachShader: (arg0: number, arg1: number) => void;
  glBindAttribLocation: (arg0: number, arg1: number, arg2: string) => void;
  glBindBuffer: (arg0: number, arg1: number) => void;
  glBindFramebuffer: (arg0: number, arg1: number) => void;
  glBindRenderbuffer: (arg0: number, arg1: number) => void;
  glBindTexture: (arg0: number, arg1: number) => void;
  glBlendColor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glBlendEquation: (arg0: number) => void;
  glBlendEquationSeparate: (arg0: number, arg1: number) => void;
  glBlendFunc: (arg0: number, arg1: number) => void;
  glBlendFuncSeparate: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glBufferData: (arg0: number, arg1: number, arg2: unknown, arg3: number) => void;
  glBufferSubData: (arg0: number, arg1: number, arg2: number, arg3: unknown) => void;
  glCheckFramebufferStatus: (arg0: number) => number;
  glClear: (arg0: number) => void;
  glClearColor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glClearDepthf: (arg0: number) => void;
  glClearStencil: (arg0: number) => void;
  glColorMask: (arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean) => void;
  glCompileShader: (arg0: number) => void;
  glCompressedTexImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: unknown
  ) => void;
  glCompressedTexSubImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void;
  glCopyTexImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => void;
  glCopyTexSubImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => void;
  glCreateProgram: () => number;
  glCreateShader: (arg0: number) => number;
  glCullFace: (arg0: number) => void;
  glDeleteBuffer: (arg0: number) => void;
  glDeleteBuffers: (arg0: number, arg1: unknown) => void;
  glDeleteFramebuffer: (arg0: number) => void;
  glDeleteFramebuffers: (arg0: number, arg1: unknown) => void;
  glDeleteProgram: (arg0: number) => void;
  glDeleteRenderbuffer: (arg0: number) => void;
  glDeleteRenderbuffers: (arg0: number, arg1: unknown) => void;
  glDeleteShader: (arg0: number) => void;
  glDeleteTexture: (arg0: number) => void;
  glDeleteTextures: (arg0: number, arg1: unknown) => void;
  glDepthFunc: (arg0: number) => void;
  glDepthMask: (arg0: boolean) => void;
  glDepthRangef: (arg0: number, arg1: number) => void;
  glDetachShader: (arg0: number, arg1: number) => void;
  glDisable: (arg0: number) => void;
  glDisableVertexAttribArray: (arg0: number) => void;
  glDrawArrays: (arg0: number, arg1: number, arg2: number) => void;
  glDrawElements: ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: unknown) => void);
  glEnable: (arg0: number) => void;
  glEnableVertexAttribArray: (arg0: number) => void;
  glFinish: () => void;
  glFlush: () => void;
  glFramebufferRenderbuffer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glFramebufferTexture2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glFrontFace: (arg0: number) => void;
  glGenBuffer: () => number;
  glGenBuffers: (arg0: number, arg1: unknown) => void;
  glGenFramebuffer: () => number;
  glGenFramebuffers: (arg0: number, arg1: unknown) => void;
  glGenRenderbuffer: () => number;
  glGenRenderbuffers: (arg0: number, arg1: unknown) => void;
  glGenTexture: () => number;
  glGenTextures: (arg0: number, arg1: unknown) => void;
  glGenerateMipmap: (arg0: number) => void;
  glGetActiveAttrib: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => string;
  glGetActiveUniform: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => string;
  glGetAttachedShaders: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => void;
  glGetAttribLocation: (arg0: number, arg1: string) => number;
  glGetBooleanv: (arg0: number, arg1: unknown) => void;
  glGetBufferParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetError: () => number;
  glGetFloatv: (arg0: number, arg1: unknown) => void;
  glGetFramebufferAttachmentParameteriv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glGetIntegerv: (arg0: number, arg1: unknown) => void;
  glGetProgramInfoLog: (arg0: number) => string;
  glGetProgramiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetRenderbufferParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetShaderInfoLog: (arg0: number) => string;
  glGetShaderPrecisionFormat: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => void;
  glGetShaderiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetString: (arg0: number) => string;
  glGetTexParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetTexParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetUniformLocation: (arg0: number, arg1: string) => number;
  glGetUniformfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetUniformiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribPointerv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glHint: (arg0: number, arg1: number) => void;
  glIsBuffer: (arg0: number) => boolean;
  glIsEnabled: (arg0: number) => boolean;
  glIsFramebuffer: (arg0: number) => boolean;
  glIsProgram: (arg0: number) => boolean;
  glIsRenderbuffer: (arg0: number) => boolean;
  glIsShader: (arg0: number) => boolean;
  glIsTexture: (arg0: number) => boolean;
  glLineWidth: (arg0: number) => void;
  glLinkProgram: (arg0: number) => void;
  glPixelStorei: (arg0: number, arg1: number) => void;
  glPolygonOffset: (arg0: number, arg1: number) => void;
  glReadPixels: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: unknown
  ) => void;
  glReleaseShaderCompiler: () => void;
  glRenderbufferStorage: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glSampleCoverage: (arg0: number, arg1: boolean) => void;
  glScissor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glShaderBinary: (
    arg0: number,
    arg1: unknown,
    arg2: number,
    arg3: unknown,
    arg4: number
  ) => void;
  glShaderSource: (arg0: number, arg1: string) => void;
  glStencilFunc: (arg0: number, arg1: number, arg2: number) => void;
  glStencilFuncSeparate: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glStencilMask: (arg0: number) => void;
  glStencilMaskSeparate: (arg0: number, arg1: number) => void;
  glStencilOp: (arg0: number, arg1: number, arg2: number) => void;
  glStencilOpSeparate: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glTexParameterf: (arg0: number, arg1: number, arg2: number) => void;
  glTexParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glTexParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glTexParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniform1f: (arg0: number, arg1: number) => void;
  glUniform1fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform1i: (arg0: number, arg1: number) => void;
  glUniform1iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform2f: (arg0: number, arg1: number, arg2: number) => void;
  glUniform2fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform2i: (arg0: number, arg1: number, arg2: number) => void;
  glUniform2iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform3f: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glUniform3fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform3i: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glUniform3iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform4f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glUniform4fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform4i: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glUniform4iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniformMatrix2fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUniformMatrix3fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUniformMatrix4fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUseProgram: (arg0: number) => void;
  glValidateProgram: (arg0: number) => void;
  glVertexAttrib1f: (arg0: number, arg1: number) => void;
  glVertexAttrib1fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib2f: (arg0: number, arg1: number, arg2: number) => void;
  glVertexAttrib2fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib3f: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glVertexAttrib3fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib4f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glVertexAttrib4fv: (arg0: number, arg1: unknown) => void;
  glVertexAttribPointer: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: number,
    arg5: number
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: boolean,
      arg4: number,
      arg5: unknown
    ) => void);
  glViewport: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glBeginQuery: (arg0: number, arg1: number) => void;
  glBeginTransformFeedback: (arg0: number) => void;
  glBindBufferBase: (arg0: number, arg1: number, arg2: number) => void;
  glBindBufferRange: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glBindSampler: (arg0: number, arg1: number) => void;
  glBindTransformFeedback: (arg0: number, arg1: number) => void;
  glBindVertexArray: (arg0: number) => void;
  glBlitFramebuffer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number
  ) => void;
  glClearBufferfi: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glClearBufferfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glClearBufferiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glClearBufferuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glCopyBufferSubData: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glCopyTexSubImage3D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number
  ) => void;
  glDeleteQueries: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDeleteSamplers: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDeleteTransformFeedbacks: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDeleteVertexArrays: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDrawArraysInstanced: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glDrawBuffers: (arg0: number, arg1: unknown) => void;
  glDrawElementsInstanced: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glDrawRangeElements: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: unknown
    ) => void);
  glEndQuery: (arg0: number) => void;
  glEndTransformFeedback: () => void;
  glFlushMappedBufferRange: (arg0: number, arg1: number, arg2: number) => void;
  glFramebufferTextureLayer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glGenQueries: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGenSamplers: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGenTransformFeedbacks: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGenVertexArrays: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGetActiveUniformBlockName: ((arg0: number, arg1: number) => string) &
    ((arg0: number, arg1: number, arg2: unknown, arg3: unknown) => void);
  glGetActiveUniformBlockiv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glGetActiveUniformsiv: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: number,
    arg4: unknown
  ) => void;
  glGetBufferParameteri64v: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetBufferPointerv: (arg0: number, arg1: number) => unknown;
  glGetFragDataLocation: (arg0: number, arg1: string) => number;
  glGetInteger64v: (arg0: number, arg1: unknown) => void;
  glGetQueryObjectuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetQueryiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetSamplerParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetSamplerParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetStringi: (arg0: number, arg1: number) => string;
  glGetUniformBlockIndex: (arg0: number, arg1: string) => number;
  glGetUniformIndices: (arg0: number, arg1: string[], arg2: unknown) => void;
  glGetUniformuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribIiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribIuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glInvalidateFramebuffer: (arg0: number, arg1: number, arg2: unknown) => void;
  glInvalidateSubFramebuffer: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number
  ) => void;
  glIsQuery: (arg0: number) => boolean;
  glIsSampler: (arg0: number) => boolean;
  glIsTransformFeedback: (arg0: number) => boolean;
  glIsVertexArray: (arg0: number) => boolean;
  glMapBufferRange: (arg0: number, arg1: number, arg2: number, arg3: number) => unknown;
  glPauseTransformFeedback: () => void;
  glProgramParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glReadBuffer: (arg0: number) => void;
  glRenderbufferStorageMultisample: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glResumeTransformFeedback: () => void;
  glSamplerParameterf: (arg0: number, arg1: number, arg2: number) => void;
  glSamplerParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glSamplerParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glSamplerParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glTexImage2D: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void);
  glTexSubImage2D: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void);
  glTexImage3D: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number
  ) => void) &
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
      arg9: unknown
    ) => void);
  glTexSubImage3D: ((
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
    arg10: number
  ) => void) &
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
      arg10: unknown
    ) => void);
  glTransformFeedbackVaryings: (arg0: number, arg1: string[], arg2: number) => void;
  glUniform1uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniform3uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniform4uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniformBlockBinding: (arg0: number, arg1: number, arg2: number) => void;
  glUniformMatrix2x3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix2x4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix3x2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix3x4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix4x2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix4x3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUnmapBuffer: (arg0: number) => boolean;
  glVertexAttribDivisor: (arg0: number, arg1: number) => void;
  glVertexAttribI4i: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glVertexAttribI4ui: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glVertexAttribIPointer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glActiveShaderProgram: (arg0: number, arg1: number) => void;
  glBindImageTexture: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: number,
    arg5: number,
    arg6: number
  ) => void;
  glBindProgramPipeline: (arg0: number) => void;
  glBindVertexBuffer: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glCreateShaderProgramv: (arg0: number, arg1: string[]) => number;
  glDeleteProgramPipelines: (arg0: number, arg1: unknown) => void;
  glDispatchCompute: (arg0: number, arg1: number, arg2: number) => void;
  glDispatchComputeIndirect: (arg0: number) => void;
  glDrawArraysIndirect: (arg0: number, arg1: number) => void;
  glDrawElementsIndirect: (arg0: number, arg1: number, arg2: number) => void;
  glFramebufferParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glGenProgramPipelines: (arg0: number, arg1: unknown) => void;
  glGetBooleani_v: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetFramebufferParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetMultisamplefv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetProgramInterfaceiv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glGetProgramPipelineInfoLog: (arg0: number) => string;
  glGetProgramPipelineiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetProgramResourceIndex: (arg0: number, arg1: number, arg2: string) => number;
  glGetProgramResourceLocation: (arg0: number, arg1: number, arg2: string) => number;
  glGetProgramResourceName: (arg0: number, arg1: number, arg2: number) => string;
  glGetProgramResourceiv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown,
    arg4: unknown,
    arg5: unknown
  ) => void;
  glGetTexLevelParameterfv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glGetTexLevelParameteriv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glIsProgramPipeline: (arg0: number) => boolean;
  glMemoryBarrier: (arg0: number) => void;
  glMemoryBarrierByRegion: (arg0: number) => void;
  glProgramUniform1f: (arg0: number, arg1: number, arg2: number) => void;
  glProgramUniform1fv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform1i: (arg0: number, arg1: number, arg2: number) => void;
  glProgramUniform1iv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform1ui: (arg0: number, arg1: number, arg2: number) => void;
  glProgramUniform1uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform2f: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glProgramUniform2fv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform2i: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glProgramUniform2iv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform2ui: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glProgramUniform2uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform3f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glProgramUniform3fv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform3i: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glProgramUniform3iv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform3ui: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glProgramUniform3uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform4f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  glProgramUniform4fv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform4i: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  glProgramUniform4iv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform4ui: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  glProgramUniform4uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniformMatrix2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix2x3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix2x4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix3x2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix3x4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix4x2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix4x3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glSampleMaski: (arg0: number, arg1: number) => void;
  glTexStorage2DMultisample: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: boolean
  ) => void;
  glUseProgramStages: (arg0: number, arg1: number, arg2: number) => void;
  glValidateProgramPipeline: (arg0: number) => void;
  glVertexAttribBinding: (arg0: number, arg1: number) => void;
  glVertexAttribFormat: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: number
  ) => void;
  glVertexAttribIFormat: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glVertexBindingDivisor: (arg0: number, arg1: number) => void;
}

export interface GL32Calls {
  glActiveTexture: (arg0: number) => void;
  glAttachShader: (arg0: number, arg1: number) => void;
  glBindAttribLocation: (arg0: number, arg1: number, arg2: string) => void;
  glBindBuffer: (arg0: number, arg1: number) => void;
  glBindFramebuffer: (arg0: number, arg1: number) => void;
  glBindRenderbuffer: (arg0: number, arg1: number) => void;
  glBindTexture: (arg0: number, arg1: number) => void;
  glBlendColor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glBlendEquation: (arg0: number) => void;
  glBlendEquationSeparate: (arg0: number, arg1: number) => void;
  glBlendFunc: (arg0: number, arg1: number) => void;
  glBlendFuncSeparate: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glBufferData: (arg0: number, arg1: number, arg2: unknown, arg3: number) => void;
  glBufferSubData: (arg0: number, arg1: number, arg2: number, arg3: unknown) => void;
  glCheckFramebufferStatus: (arg0: number) => number;
  glClear: (arg0: number) => void;
  glClearColor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glClearDepthf: (arg0: number) => void;
  glClearStencil: (arg0: number) => void;
  glColorMask: (arg0: boolean, arg1: boolean, arg2: boolean, arg3: boolean) => void;
  glCompileShader: (arg0: number) => void;
  glCompressedTexImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: unknown
  ) => void;
  glCompressedTexSubImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void;
  glCopyTexImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => void;
  glCopyTexSubImage2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => void;
  glCreateProgram: () => number;
  glCreateShader: (arg0: number) => number;
  glCullFace: (arg0: number) => void;
  glDeleteBuffer: (arg0: number) => void;
  glDeleteBuffers: (arg0: number, arg1: unknown) => void;
  glDeleteFramebuffer: (arg0: number) => void;
  glDeleteFramebuffers: (arg0: number, arg1: unknown) => void;
  glDeleteProgram: (arg0: number) => void;
  glDeleteRenderbuffer: (arg0: number) => void;
  glDeleteRenderbuffers: (arg0: number, arg1: unknown) => void;
  glDeleteShader: (arg0: number) => void;
  glDeleteTexture: (arg0: number) => void;
  glDeleteTextures: (arg0: number, arg1: unknown) => void;
  glDepthFunc: (arg0: number) => void;
  glDepthMask: (arg0: boolean) => void;
  glDepthRangef: (arg0: number, arg1: number) => void;
  glDetachShader: (arg0: number, arg1: number) => void;
  glDisable: (arg0: number) => void;
  glDisableVertexAttribArray: (arg0: number) => void;
  glDrawArrays: (arg0: number, arg1: number, arg2: number) => void;
  glDrawElements: ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: unknown) => void);
  glEnable: (arg0: number) => void;
  glEnableVertexAttribArray: (arg0: number) => void;
  glFinish: () => void;
  glFlush: () => void;
  glFramebufferRenderbuffer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glFramebufferTexture2D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glFrontFace: (arg0: number) => void;
  glGenBuffer: () => number;
  glGenBuffers: (arg0: number, arg1: unknown) => void;
  glGenFramebuffer: () => number;
  glGenFramebuffers: (arg0: number, arg1: unknown) => void;
  glGenRenderbuffer: () => number;
  glGenRenderbuffers: (arg0: number, arg1: unknown) => void;
  glGenTexture: () => number;
  glGenTextures: (arg0: number, arg1: unknown) => void;
  glGenerateMipmap: (arg0: number) => void;
  glGetActiveAttrib: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => string;
  glGetActiveUniform: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => string;
  glGetAttachedShaders: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => void;
  glGetAttribLocation: (arg0: number, arg1: string) => number;
  glGetBooleanv: (arg0: number, arg1: unknown) => void;
  glGetBufferParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetError: () => number;
  glGetFloatv: (arg0: number, arg1: unknown) => void;
  glGetFramebufferAttachmentParameteriv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glGetIntegerv: (arg0: number, arg1: unknown) => void;
  glGetProgramInfoLog: (arg0: number) => string;
  glGetProgramiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetRenderbufferParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetShaderInfoLog: (arg0: number) => string;
  glGetShaderPrecisionFormat: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: unknown
  ) => void;
  glGetShaderiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetString: (arg0: number) => string;
  glGetTexParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetTexParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetUniformLocation: (arg0: number, arg1: string) => number;
  glGetUniformfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetUniformiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribPointerv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glHint: (arg0: number, arg1: number) => void;
  glIsBuffer: (arg0: number) => boolean;
  glIsEnabled: (arg0: number) => boolean;
  glIsFramebuffer: (arg0: number) => boolean;
  glIsProgram: (arg0: number) => boolean;
  glIsRenderbuffer: (arg0: number) => boolean;
  glIsShader: (arg0: number) => boolean;
  glIsTexture: (arg0: number) => boolean;
  glLineWidth: (arg0: number) => void;
  glLinkProgram: (arg0: number) => void;
  glPixelStorei: (arg0: number, arg1: number) => void;
  glPolygonOffset: (arg0: number, arg1: number) => void;
  glReadPixels: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: unknown
  ) => void;
  glReleaseShaderCompiler: () => void;
  glRenderbufferStorage: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glSampleCoverage: (arg0: number, arg1: boolean) => void;
  glScissor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glShaderBinary: (
    arg0: number,
    arg1: unknown,
    arg2: number,
    arg3: unknown,
    arg4: number
  ) => void;
  glShaderSource: (arg0: number, arg1: string) => void;
  glStencilFunc: (arg0: number, arg1: number, arg2: number) => void;
  glStencilFuncSeparate: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glStencilMask: (arg0: number) => void;
  glStencilMaskSeparate: (arg0: number, arg1: number) => void;
  glStencilOp: (arg0: number, arg1: number, arg2: number) => void;
  glStencilOpSeparate: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glTexParameterf: (arg0: number, arg1: number, arg2: number) => void;
  glTexParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glTexParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glTexParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniform1f: (arg0: number, arg1: number) => void;
  glUniform1fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform1i: (arg0: number, arg1: number) => void;
  glUniform1iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform2f: (arg0: number, arg1: number, arg2: number) => void;
  glUniform2fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform2i: (arg0: number, arg1: number, arg2: number) => void;
  glUniform2iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform3f: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glUniform3fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform3i: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glUniform3iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform4f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glUniform4fv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniform4i: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glUniform4iv: ((arg0: number, arg1: number, arg2: number[], arg3: number) => void) &
    ((arg0: number, arg1: number, arg2: unknown) => void);
  glUniformMatrix2fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUniformMatrix3fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUniformMatrix4fv: ((
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: number[],
    arg4: number
  ) => void) &
    ((arg0: number, arg1: number, arg2: boolean, arg3: unknown) => void);
  glUseProgram: (arg0: number) => void;
  glValidateProgram: (arg0: number) => void;
  glVertexAttrib1f: (arg0: number, arg1: number) => void;
  glVertexAttrib1fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib2f: (arg0: number, arg1: number, arg2: number) => void;
  glVertexAttrib2fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib3f: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glVertexAttrib3fv: (arg0: number, arg1: unknown) => void;
  glVertexAttrib4f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glVertexAttrib4fv: (arg0: number, arg1: unknown) => void;
  glVertexAttribPointer: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: number,
    arg5: number
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: boolean,
      arg4: number,
      arg5: unknown
    ) => void);
  glViewport: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glBeginQuery: (arg0: number, arg1: number) => void;
  glBeginTransformFeedback: (arg0: number) => void;
  glBindBufferBase: (arg0: number, arg1: number, arg2: number) => void;
  glBindBufferRange: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glBindSampler: (arg0: number, arg1: number) => void;
  glBindTransformFeedback: (arg0: number, arg1: number) => void;
  glBindVertexArray: (arg0: number) => void;
  glBlitFramebuffer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number
  ) => void;
  glClearBufferfi: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glClearBufferfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glClearBufferiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glClearBufferuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glCopyBufferSubData: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glCopyTexSubImage3D: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number
  ) => void;
  glDeleteQueries: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDeleteSamplers: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDeleteTransformFeedbacks: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDeleteVertexArrays: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glDrawArraysInstanced: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glDrawBuffers: (arg0: number, arg1: unknown) => void;
  glDrawElementsInstanced: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glDrawRangeElements: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: unknown
    ) => void);
  glEndQuery: (arg0: number) => void;
  glEndTransformFeedback: () => void;
  glFlushMappedBufferRange: (arg0: number, arg1: number, arg2: number) => void;
  glFramebufferTextureLayer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glGenQueries: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGenSamplers: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGenTransformFeedbacks: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGenVertexArrays: ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: unknown) => void);
  glGetActiveUniformBlockName: ((arg0: number, arg1: number) => string) &
    ((arg0: number, arg1: number, arg2: unknown, arg3: unknown) => void);
  glGetActiveUniformBlockiv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glGetActiveUniformsiv: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: number,
    arg4: unknown
  ) => void;
  glGetBufferParameteri64v: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetBufferPointerv: (arg0: number, arg1: number) => unknown;
  glGetFragDataLocation: (arg0: number, arg1: string) => number;
  glGetInteger64v: (arg0: number, arg1: unknown) => void;
  glGetQueryObjectuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetQueryiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetSamplerParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetSamplerParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetStringi: (arg0: number, arg1: number) => string;
  glGetUniformBlockIndex: (arg0: number, arg1: string) => number;
  glGetUniformIndices: (arg0: number, arg1: string[], arg2: unknown) => void;
  glGetUniformuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribIiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetVertexAttribIuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glInvalidateFramebuffer: (arg0: number, arg1: number, arg2: unknown) => void;
  glInvalidateSubFramebuffer: (
    arg0: number,
    arg1: number,
    arg2: unknown,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number
  ) => void;
  glIsQuery: (arg0: number) => boolean;
  glIsSampler: (arg0: number) => boolean;
  glIsTransformFeedback: (arg0: number) => boolean;
  glIsVertexArray: (arg0: number) => boolean;
  glMapBufferRange: (arg0: number, arg1: number, arg2: number, arg3: number) => unknown;
  glPauseTransformFeedback: () => void;
  glProgramParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glReadBuffer: (arg0: number) => void;
  glRenderbufferStorageMultisample: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glResumeTransformFeedback: () => void;
  glSamplerParameterf: (arg0: number, arg1: number, arg2: number) => void;
  glSamplerParameterfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glSamplerParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glSamplerParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glTexImage2D: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void);
  glTexSubImage2D: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: unknown
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void);
  glTexImage3D: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number
  ) => void) &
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
      arg9: unknown
    ) => void);
  glTexSubImage3D: ((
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
    arg10: number
  ) => void) &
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
      arg10: unknown
    ) => void);
  glTransformFeedbackVaryings: (arg0: number, arg1: string[], arg2: number) => void;
  glUniform1uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniform3uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniform4uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glUniformBlockBinding: (arg0: number, arg1: number, arg2: number) => void;
  glUniformMatrix2x3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix2x4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix3x2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix3x4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix4x2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUniformMatrix4x3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glUnmapBuffer: (arg0: number) => boolean;
  glVertexAttribDivisor: (arg0: number, arg1: number) => void;
  glVertexAttribI4i: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glVertexAttribI4ui: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glVertexAttribIPointer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glActiveShaderProgram: (arg0: number, arg1: number) => void;
  glBindImageTexture: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: number,
    arg5: number,
    arg6: number
  ) => void;
  glBindProgramPipeline: (arg0: number) => void;
  glBindVertexBuffer: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glCreateShaderProgramv: (arg0: number, arg1: string[]) => number;
  glDeleteProgramPipelines: (arg0: number, arg1: unknown) => void;
  glDispatchCompute: (arg0: number, arg1: number, arg2: number) => void;
  glDispatchComputeIndirect: (arg0: number) => void;
  glDrawArraysIndirect: (arg0: number, arg1: number) => void;
  glDrawElementsIndirect: (arg0: number, arg1: number, arg2: number) => void;
  glFramebufferParameteri: (arg0: number, arg1: number, arg2: number) => void;
  glGenProgramPipelines: (arg0: number, arg1: unknown) => void;
  glGetBooleani_v: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetFramebufferParameteriv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetMultisamplefv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetProgramInterfaceiv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glGetProgramPipelineInfoLog: (arg0: number) => string;
  glGetProgramPipelineiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetProgramResourceIndex: (arg0: number, arg1: number, arg2: string) => number;
  glGetProgramResourceLocation: (arg0: number, arg1: number, arg2: string) => number;
  glGetProgramResourceName: (arg0: number, arg1: number, arg2: number) => string;
  glGetProgramResourceiv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown,
    arg4: unknown,
    arg5: unknown
  ) => void;
  glGetTexLevelParameterfv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glGetTexLevelParameteriv: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown
  ) => void;
  glIsProgramPipeline: (arg0: number) => boolean;
  glMemoryBarrier: (arg0: number) => void;
  glMemoryBarrierByRegion: (arg0: number) => void;
  glProgramUniform1f: (arg0: number, arg1: number, arg2: number) => void;
  glProgramUniform1fv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform1i: (arg0: number, arg1: number, arg2: number) => void;
  glProgramUniform1iv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform1ui: (arg0: number, arg1: number, arg2: number) => void;
  glProgramUniform1uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform2f: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glProgramUniform2fv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform2i: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glProgramUniform2iv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform2ui: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glProgramUniform2uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform3f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glProgramUniform3fv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform3i: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glProgramUniform3iv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform3ui: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glProgramUniform3uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform4f: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  glProgramUniform4fv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform4i: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  glProgramUniform4iv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniform4ui: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  glProgramUniform4uiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glProgramUniformMatrix2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix2x3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix2x4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix3x2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix3x4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix4fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix4x2fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glProgramUniformMatrix4x3fv: (
    arg0: number,
    arg1: number,
    arg2: boolean,
    arg3: unknown
  ) => void;
  glSampleMaski: (arg0: number, arg1: number) => void;
  glTexStorage2DMultisample: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: boolean
  ) => void;
  glUseProgramStages: (arg0: number, arg1: number, arg2: number) => void;
  glValidateProgramPipeline: (arg0: number) => void;
  glVertexAttribBinding: (arg0: number, arg1: number) => void;
  glVertexAttribFormat: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: number
  ) => void;
  glVertexAttribIFormat: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glVertexBindingDivisor: (arg0: number, arg1: number) => void;
  glBlendBarrier: () => void;
  glBlendEquationSeparatei: (arg0: number, arg1: number, arg2: number) => void;
  glBlendEquationi: (arg0: number, arg1: number) => void;
  glBlendFuncSeparatei: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glBlendFunci: (arg0: number, arg1: number, arg2: number) => void;
  glColorMaski: (
    arg0: number,
    arg1: boolean,
    arg2: boolean,
    arg3: boolean,
    arg4: boolean
  ) => void;
  glCopyImageSubData: (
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
  ) => void;
  glDebugMessageCallback: (arg0: unknown) => void;
  glDebugMessageControl: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown,
    arg4: boolean
  ) => void;
  glDebugMessageInsert: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: string
  ) => void;
  glDisablei: (arg0: number, arg1: number) => void;
  glDrawElementsBaseVertex: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: unknown,
    arg4: number
  ) => void;
  glDrawElementsInstancedBaseVertex: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: unknown,
      arg4: number,
      arg5: number
    ) => void);
  glDrawRangeElementsBaseVertex: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: unknown,
    arg6: number
  ) => void;
  glEnablei: (arg0: number, arg1: number) => void;
  glFramebufferTexture: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  glGetDebugMessageLog: (
    arg0: number,
    arg1: unknown,
    arg2: unknown,
    arg3: unknown,
    arg4: unknown,
    arg5: unknown,
    arg6: unknown
  ) => number;
  glGetGraphicsResetStatus: () => number;
  glGetObjectLabel: (arg0: number, arg1: number) => string;
  glGetPointerv: (arg0: number) => number;
  glGetSamplerParameterIiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetSamplerParameterIuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetTexParameterIiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetTexParameterIuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetnUniformfv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetnUniformiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glGetnUniformuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glIsEnabledi: (arg0: number, arg1: number) => boolean;
  glMinSampleShading: (arg0: number) => void;
  glObjectLabel: (arg0: number, arg1: number, arg2: string) => void;
  glPatchParameteri: (arg0: number, arg1: number) => void;
  glPopDebugGroup: () => void;
  glPushDebugGroup: (arg0: number, arg1: number, arg2: string) => void;
  glReadnPixels: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: unknown
  ) => void;
  glSamplerParameterIiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glSamplerParameterIuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glTexBuffer: (arg0: number, arg1: number, arg2: number) => void;
  glTexBufferRange: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  glTexParameterIiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glTexParameterIuiv: (arg0: number, arg1: number, arg2: unknown) => void;
  glTexStorage3DMultisample: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: boolean
  ) => void;
}

export interface Clipboard {
  hasContents: () => boolean;
  getContents: () => string | null;
  setContents: (arg0: string | null) => void;
}

export interface Runnable {
  run: () => void;
}

export interface LifecycleListener {
  pause: () => void;
  resume: () => void;
  dispose: () => void;
}

export interface ApplicationLogger {
  log: (arg0: string, arg1: string, arg2?: unknown) => void;
  error: (arg0: string, arg1: string, arg2?: unknown) => void;
  debug: (arg0: string, arg1: string, arg2?: unknown) => void;
}

export interface Input {
  getX: (arg0?: number) => number;
  getY: (arg0?: number) => number;
  isTouched: (arg0?: number) => boolean;
  getDeltaX: (arg0?: number) => number;
  getDeltaY: (arg0?: number) => number;
  getPressure: (arg0?: number) => number;
  getMaxPointers: () => number;
  getAccelerometerX: () => number;
  getAccelerometerY: () => number;
  getAccelerometerZ: () => number;
  getGyroscopeX: () => number;
  getGyroscopeY: () => number;
  getGyroscopeZ: () => number;
  getAzimuth: () => number;
  getPitch: () => number;
  getRoll: () => number;
  getRotationMatrix: (arg0: number[]) => void;
  getRotation: () => number;
  getNativeOrientation: () => any;
  isPeripheralAvailable: (arg0: any) => boolean;
  isButtonJustPressed: (arg0: number) => boolean;
  isKeyJustPressed: (arg0: number) => boolean;
  getTextInput: (
    arg0: any,
    arg1: string,
    arg2: string,
    arg3: string,
    arg4?: any
  ) => void;
  setKeyboardHeightObserver: (arg0: any) => void;
  vibrate: (arg0: any, arg1?: any, arg2?: boolean) => void;
  setCatchKey: (arg0: number, arg1: boolean) => void;
  isCatchKey: (arg0: number) => boolean;
  setInputProcessor: (arg0: any) => void;
  getInputProcessor: () => any;
  setCursorCatched: (arg0: boolean) => void;
  isCursorCatched: () => boolean;
  setCursorPosition: (arg0: number, arg1: number) => void;
  getCurrentEventTime: () => number;
  setOnscreenKeyboardVisible: (arg0: boolean, arg1?: unknown) => void;
  openTextInputField: (arg0: unknown) => void;
  closeTextInputField: (arg0: boolean, arg1?: unknown) => void;
  isTextInputFieldOpened: () => boolean;
  justTouched: () => boolean;
  isKeyPressed: (arg0: number) => boolean;
  isButtonPressed: (arg0: number) => boolean;
}

export interface GLTexture {
  getWidth: () => number;
  getHeight: () => number;
  dispose: () => void;
  readonly glTarget: number;
  bind: (arg0?: number) => void;
  getDepth: () => number;
  isManaged: () => boolean;
  getTextureObjectHandle: () => number;
  getMinFilter: () => TextureParameter;
  getMagFilter: () => TextureParameter;
  getUWrap: () => TextureParameter;
  getVWrap: () => TextureParameter;
  setFilter: (arg0: TextureParameter, arg1: TextureParameter) => void;
  unsafeSetFilter: (
    arg0: TextureParameter | null,
    arg1: TextureParameter | null,
    arg2?: boolean
  ) => void;
  setWrap: (arg0: TextureParameter, arg1: TextureParameter) => void;
  unsafeSetWrap: (
    arg0: TextureParameter | null,
    arg1: TextureParameter | null,
    arg2?: boolean
  ) => void;
  getAnisotropicFilter: () => number;
  setAnisotropicFilter: (arg0: number) => number;
  unsafeSetAnisotropicFilter: (arg0: number, arg1?: boolean) => number;
}

export type GLOnlyTextureData = TextureData & {};

export interface HdpiUtils {}

export interface HdpiMode {
  name: () => string;
  ordinal: () => number;
}

export interface ScreenViewport {
  update: (arg0: number, arg1: number, arg2?: boolean) => void;
  apply: (arg0?: boolean) => void;
  project: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  unproject: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  getPickRay: (arg0: number, arg1: number) => Ray;
  calculateScissors: (arg0: Matrix4, arg1: Rectangle, arg2: Rectangle) => void;
  toScreenCoordinates: (arg0: Vector2, arg1: Matrix4) => Vector2;
  setWorldSize: (arg0: number, arg1: number) => void;
  setScreenPosition: (arg0: number, arg1: number) => void;
  setScreenSize: (arg0: number, arg1: number) => void;
  setScreenBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  getCamera: () => Camera;
  setCamera: (arg0: Camera) => void;
  getScreenX: () => number;
  setScreenX: (arg0: number) => void;
  getScreenY: () => number;
  setScreenY: (arg0: number) => void;
  getScreenWidth: () => number;
  setScreenWidth: (arg0: number) => void;
  getScreenHeight: () => number;
  setScreenHeight: (arg0: number) => void;
  getWorldWidth: () => number;
  setWorldWidth: (arg0: number) => void;
  getWorldHeight: () => number;
  setWorldHeight: (arg0: number) => void;
  getLeftGutterWidth: () => number;
  getRightGutterX: () => number;
  getRightGutterWidth: () => number;
  getBottomGutterHeight: () => number;
  getTopGutterY: () => number;
  getTopGutterHeight: () => number;
  getUnitsPerPixel: () => number;
  setUnitsPerPixel: (arg0: number) => void;
}

export interface ExtendViewport {
  update: (arg0: number, arg1: number, arg2?: boolean) => void;
  apply: (arg0?: boolean) => void;
  project: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  unproject: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  getPickRay: (arg0: number, arg1: number) => Ray;
  calculateScissors: (arg0: Matrix4, arg1: Rectangle, arg2: Rectangle) => void;
  toScreenCoordinates: (arg0: Vector2, arg1: Matrix4) => Vector2;
  setWorldSize: (arg0: number, arg1: number) => void;
  setScreenPosition: (arg0: number, arg1: number) => void;
  setScreenSize: (arg0: number, arg1: number) => void;
  setScreenBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  getCamera: () => Camera;
  setCamera: (arg0: Camera) => void;
  getScreenX: () => number;
  setScreenX: (arg0: number) => void;
  getScreenY: () => number;
  setScreenY: (arg0: number) => void;
  getScreenWidth: () => number;
  setScreenWidth: (arg0: number) => void;
  getScreenHeight: () => number;
  setScreenHeight: (arg0: number) => void;
  getWorldWidth: () => number;
  setWorldWidth: (arg0: number) => void;
  getWorldHeight: () => number;
  setWorldHeight: (arg0: number) => void;
  getLeftGutterWidth: () => number;
  getRightGutterX: () => number;
  getRightGutterWidth: () => number;
  getBottomGutterHeight: () => number;
  getTopGutterY: () => number;
  getTopGutterHeight: () => number;
  setScaling: (arg0: Scaling) => void;
  getMinWorldWidth: () => number;
  setMinWorldWidth: (arg0: number) => void;
  getMinWorldHeight: () => number;
  setMinWorldHeight: (arg0: number) => void;
  getMaxWorldWidth: () => number;
  setMaxWorldWidth: (arg0: number) => void;
  getMaxWorldHeight: () => number;
  setMaxWorldHeight: (arg0: number) => void;
}

export interface Scaling {
  apply: (arg0: number, arg1: number, arg2: number, arg3: number) => Vector2;
}

export interface ScalingViewport {
  update: (arg0: number, arg1: number, arg2?: boolean) => void;
  apply: (arg0?: boolean) => void;
  project: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  unproject: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  getPickRay: (arg0: number, arg1: number) => Ray;
  calculateScissors: (arg0: Matrix4, arg1: Rectangle, arg2: Rectangle) => void;
  toScreenCoordinates: (arg0: Vector2, arg1: Matrix4) => Vector2;
  setWorldSize: (arg0: number, arg1: number) => void;
  setScreenPosition: (arg0: number, arg1: number) => void;
  setScreenSize: (arg0: number, arg1: number) => void;
  setScreenBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  getCamera: () => Camera;
  setCamera: (arg0: Camera) => void;
  getScreenX: () => number;
  setScreenX: (arg0: number) => void;
  getScreenY: () => number;
  setScreenY: (arg0: number) => void;
  getScreenWidth: () => number;
  setScreenWidth: (arg0: number) => void;
  getScreenHeight: () => number;
  setScreenHeight: (arg0: number) => void;
  getWorldWidth: () => number;
  setWorldWidth: (arg0: number) => void;
  getWorldHeight: () => number;
  setWorldHeight: (arg0: number) => void;
  getLeftGutterWidth: () => number;
  getRightGutterX: () => number;
  getRightGutterWidth: () => number;
  getBottomGutterHeight: () => number;
  getTopGutterY: () => number;
  getTopGutterHeight: () => number;
  getScaling: () => Scaling;
  setScaling: (arg0: Scaling) => void;
}

export interface StretchViewport {
  update: (arg0: number, arg1: number, arg2?: boolean) => void;
  apply: (arg0?: boolean) => void;
  project: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  unproject: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  getPickRay: (arg0: number, arg1: number) => Ray;
  calculateScissors: (arg0: Matrix4, arg1: Rectangle, arg2: Rectangle) => void;
  toScreenCoordinates: (arg0: Vector2, arg1: Matrix4) => Vector2;
  setWorldSize: (arg0: number, arg1: number) => void;
  setScreenPosition: (arg0: number, arg1: number) => void;
  setScreenSize: (arg0: number, arg1: number) => void;
  setScreenBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  getCamera: () => Camera;
  setCamera: (arg0: Camera) => void;
  getScreenX: () => number;
  setScreenX: (arg0: number) => void;
  getScreenY: () => number;
  setScreenY: (arg0: number) => void;
  getScreenWidth: () => number;
  setScreenWidth: (arg0: number) => void;
  getScreenHeight: () => number;
  setScreenHeight: (arg0: number) => void;
  getWorldWidth: () => number;
  setWorldWidth: (arg0: number) => void;
  getWorldHeight: () => number;
  setWorldHeight: (arg0: number) => void;
  getLeftGutterWidth: () => number;
  getRightGutterX: () => number;
  getRightGutterWidth: () => number;
  getBottomGutterHeight: () => number;
  getTopGutterY: () => number;
  getTopGutterHeight: () => number;
  getScaling: () => Scaling;
  setScaling: (arg0: Scaling) => void;
}

export interface FillViewport {
  update: (arg0: number, arg1: number, arg2?: boolean) => void;
  apply: (arg0?: boolean) => void;
  project: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  unproject: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  getPickRay: (arg0: number, arg1: number) => Ray;
  calculateScissors: (arg0: Matrix4, arg1: Rectangle, arg2: Rectangle) => void;
  toScreenCoordinates: (arg0: Vector2, arg1: Matrix4) => Vector2;
  setWorldSize: (arg0: number, arg1: number) => void;
  setScreenPosition: (arg0: number, arg1: number) => void;
  setScreenSize: (arg0: number, arg1: number) => void;
  setScreenBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  getCamera: () => Camera;
  setCamera: (arg0: Camera) => void;
  getScreenX: () => number;
  setScreenX: (arg0: number) => void;
  getScreenY: () => number;
  setScreenY: (arg0: number) => void;
  getScreenWidth: () => number;
  setScreenWidth: (arg0: number) => void;
  getScreenHeight: () => number;
  setScreenHeight: (arg0: number) => void;
  getWorldWidth: () => number;
  setWorldWidth: (arg0: number) => void;
  getWorldHeight: () => number;
  setWorldHeight: (arg0: number) => void;
  getLeftGutterWidth: () => number;
  getRightGutterX: () => number;
  getRightGutterWidth: () => number;
  getBottomGutterHeight: () => number;
  getTopGutterY: () => number;
  getTopGutterHeight: () => number;
  getScaling: () => Scaling;
  setScaling: (arg0: Scaling) => void;
}

export interface FitViewport {
  update: (arg0: number, arg1: number, arg2?: boolean) => void;
  apply: (arg0?: boolean) => void;
  project: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  unproject: ((arg0: Vector2) => Vector2) & ((arg0: Vector3) => Vector3);
  getPickRay: (arg0: number, arg1: number) => Ray;
  calculateScissors: (arg0: Matrix4, arg1: Rectangle, arg2: Rectangle) => void;
  toScreenCoordinates: (arg0: Vector2, arg1: Matrix4) => Vector2;
  setWorldSize: (arg0: number, arg1: number) => void;
  setScreenPosition: (arg0: number, arg1: number) => void;
  setScreenSize: (arg0: number, arg1: number) => void;
  setScreenBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  getCamera: () => Camera;
  setCamera: (arg0: Camera) => void;
  getScreenX: () => number;
  setScreenX: (arg0: number) => void;
  getScreenY: () => number;
  setScreenY: (arg0: number) => void;
  getScreenWidth: () => number;
  setScreenWidth: (arg0: number) => void;
  getScreenHeight: () => number;
  setScreenHeight: (arg0: number) => void;
  getWorldWidth: () => number;
  setWorldWidth: (arg0: number) => void;
  getWorldHeight: () => number;
  setWorldHeight: (arg0: number) => void;
  getLeftGutterWidth: () => number;
  getRightGutterX: () => number;
  getRightGutterWidth: () => number;
  getBottomGutterHeight: () => number;
  getTopGutterY: () => number;
  getTopGutterHeight: () => number;
  getScaling: () => Scaling;
  setScaling: (arg0: Scaling) => void;
}

export interface ScreenAdapter {
  show: () => void;
  hide: () => void;
  render: (arg0: number) => void;
  resize: (arg0: number, arg1: number) => void;
  pause: () => void;
  resume: () => void;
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

export interface Timer {
  scheduleTask: (arg0: Task | null, arg1: number, arg2?: number, arg3?: number) => Task;
  postTask: (arg0: Task | null) => Task;
  stop: () => void;
  start: () => void;
  clear: () => void;
  isEmpty: () => boolean;
  delay: (arg0: number) => void;
}

export interface Task {
  run: () => void;
  cancel: () => void;
  isScheduled: () => boolean;
  getExecuteTimeMillis: () => number;
}

export interface GestureAdapter {
  touchDown: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  tap: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  longPress: (arg0: number, arg1: number) => boolean;
  fling: (arg0: number, arg1: number, arg2: number) => boolean;
  pan: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  panStop: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  zoom: (arg0: number, arg1: number) => boolean;
  pinch: (
    arg0: GestureVector,
    arg1: GestureVector,
    arg2: GestureVector,
    arg3: GestureVector
  ) => boolean;
  pinchStop: () => void;
}

export interface GestureVector {
  x: number;
  y: number;
}

export interface GestureListener {
  touchDown: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  tap: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  longPress: (arg0: number, arg1: number) => boolean;
  fling: (arg0: number, arg1: number, arg2: number) => boolean;
  pan: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  panStop: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  zoom: (arg0: number, arg1: number) => boolean;
  pinch: (
    arg0: GestureVector,
    arg1: GestureVector,
    arg2: GestureVector,
    arg3: GestureVector
  ) => boolean;
  pinchStop: () => void;
}

export interface GestureDetector {
  keyDown: (arg0: number) => boolean;
  keyUp: (arg0: number) => boolean;
  keyTyped: (arg0: number) => boolean;
  mouseMoved: (arg0: number, arg1: number) => boolean;
  scrolled: (arg0: number, arg1: number) => boolean;
  touchDown: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchUp: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchDragged: (arg0: number, arg1: number, arg2: number) => boolean;
  touchCancelled: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  cancel: () => void;
  reset: () => void;
  isPanning: () => boolean;
  isLongPressed: (arg0?: number) => boolean;
  invalidateTapSquare: () => void;
  setTapSquareSize: (arg0: number) => void;
  setTapRectangleSize: (arg0: number, arg1: number) => void;
  setTapCountInterval: (arg0: number) => void;
  setLongPressSeconds: (arg0: number) => void;
  setMaxFlingDelay: (arg0: number) => void;
}

export interface ApplicationAdapter {
  create: () => void;
  resize: (arg0: number, arg1: number) => void;
  render: () => void;
  pause: () => void;
  resume: () => void;
  dispose: () => void;
}

export type EnumValue = object;

export interface Host {
  frame: ((arg0: number, arg1: number, arg2: number) => boolean) &
    ((arg0: number, arg1: number, arg2: number, arg3: number, arg4: number) => boolean);
  pointer: (arg0: number, arg1: number, arg2: boolean, arg3?: number) => void;
  key: (arg0: number, arg1: boolean) => void;
  pause: () => void;
  resume: () => void;
  dispose: () => void;
}

export interface GdxNativesLoader {}

export interface PauseableThread {
  start: () => void;
  run: () => void;
  onPause: () => void;
  onResume: () => void;
  isPaused: () => boolean;
  stopThread: () => void;
}

export interface FPSLogger {
  log: () => void;
  setBound: (arg0: number) => void;
}

export interface Services {
  new (): object;
  graphics: Graphics;
  files: any;
  audio: any;
  gl: GL20Calls;
  gl20: GL20Calls;
  gl30: GL30Calls;
  gl31: GL31Calls;
  gl32: GL32Calls;
  app: Application;
  input: Input;
  net: any;
}

export interface TextureToken {
  name: () => string;
  ordinal: () => number;
}

export declare const SpriteBatch: { new (arg0: Viewport): SpriteBatch };
export declare const Texture: {
  new (arg0: number, arg1: number, arg2: any): Texture;
  new (arg0: string): Texture;
  new (arg0: any, arg1?: boolean): Texture;
  new (arg0: any, arg1: any | null, arg2: boolean): Texture;
  new (arg0: TextureData): Texture;
  new (arg0: import("ziran").Resource, arg1: number, arg2: number): ImageTexture;
  clearAllTextures: (arg0: Application) => void;
  invalidateAllTextures: (arg0: Application) => void;
  setAssetManager: (arg0: any) => void;
  getManagedStatus: () => string;
  getNumManagedTextures: () => number;
};
export declare const GLTexture: {
  new (arg0: number, arg1?: number): GLTexture;
  getMaxAnisotropicFilterLevel: () => number;
  uploadImageData: (arg0: number, arg1: TextureData | null, arg2?: number) => void;
};
export declare const GLOnlyTextureData: {
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ): GLOnlyTextureData;
};
export declare const TextureData: object;
export declare const HdpiUtils: {
  new (): HdpiUtils;
  setMode: (arg0: HdpiMode) => void;
  toLogicalX: (arg0: number) => number;
  toLogicalY: (arg0: number) => number;
  toBackBufferX: (arg0: number) => number;
  toBackBufferY: (arg0: number) => number;
  glViewport: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  glScissor: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
};
export declare const ScissorStack: {
  new (): unknown;
  peekScissors: () => Rectangle | null;
  popScissors: () => Rectangle;
  pushScissors: (arg0: Rectangle) => boolean;
  getViewport: () => Rectangle;
  calculateScissors: ((
    arg0: Camera,
    arg1: Matrix4,
    arg2: Rectangle,
    arg3: Rectangle
  ) => void) &
    ((
      arg0: Camera,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: Matrix4,
      arg6: Rectangle,
      arg7: Rectangle
    ) => void);
};
export declare const ScreenViewport: { new (arg0?: Camera): ScreenViewport };
export declare const ExtendViewport: {
  new (arg0: number, arg1: number, arg2?: Camera): ExtendViewport;
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4?: Camera
  ): ExtendViewport;
};
export declare const ScalingViewport: {
  new (arg0: Scaling, arg1: number, arg2: number, arg3?: Camera): ScalingViewport;
};
export declare const StretchViewport: {
  new (arg0: number, arg1: number, arg2?: Camera): StretchViewport;
};
export declare const FillViewport: {
  new (arg0: number, arg1: number, arg2?: Camera): FillViewport;
};
export declare const FitViewport: {
  new (arg0: number, arg1: number, arg2?: Camera): FitViewport;
};
export declare const Viewport: { new (): Viewport };
export declare const ScreenAdapter: { new (): ScreenAdapter };
export declare const Game: { new (): Game };
export declare const ApplicationListener: {};
export declare const Screen: {};
export declare const Timer: {
  new (): Timer;
  instance: () => Timer;
  post: (arg0: Task | null) => Task;
  schedule: (arg0: Task | null, arg1: number, arg2?: number, arg3?: number) => Task;
  Task: { new (): Task };
};
export declare const Task: { new (): Task };
export declare const GestureListener: {};
export declare const GestureAdapter: { new (): GestureAdapter };
export declare const GestureDetector: {
  new (arg0: GestureListener | null): GestureDetector;
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: GestureListener | null
  ): GestureDetector;
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: GestureListener | null
  ): GestureDetector;
};
export declare const ApplicationAdapter: { new (): ApplicationAdapter };

export declare function createApplication(
  arg0: ApplicationListener,
  arg1?: EnumValue
): Host;

export declare const ApplicationLogger: object;
export declare const LifecycleListener: object;
export declare const Graphics: object;
export declare const Clipboard: object;
export declare const GdxNativesLoader: {
  new (): GdxNativesLoader;
  disableNativesLoading: boolean;
  load: () => void;
};
export declare const PauseableThread: {
  new (arg0: Runnable | (() => void)): PauseableThread;
};
export declare const FPSLogger: { new (arg0?: number): FPSLogger };
export declare const Gdx: Services;
