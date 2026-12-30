// Generated from the ZX01 image descriptor table.
export interface SpriteCache {
  renderCalls: number;
  totalRenderCalls: number;
  beginCache: (arg0?: number) => void;
  endCache: () => number;
  clear: () => void;
  add: ((arg0: any) => void) &
    ((arg0: any, arg1: number, arg2: number) => void) &
    ((arg0: any, arg1: number[], arg2: number, arg3: number) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: any,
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
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: boolean,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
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
      arg14: boolean,
      arg15: boolean
    ) => void);
  begin: () => void;
  end: () => void;
  draw: ((arg0: number) => void) & ((arg0: number, arg1: number, arg2: number) => void);
  dispose: () => void;
  isDrawing: () => boolean;
  setColor: ((arg0: { r: number; g: number; b: number; a: number }) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getColor: () => any;
  setPackedColor: (arg0: number) => void;
  getPackedColor: () => number;
  getProjectionMatrix: () => any;
  getTransformMatrix: () => any;
  setProjectionMatrix: (arg0: unknown) => void;
  setTransformMatrix: (arg0: unknown) => void;
  setShader: (arg0: any) => void;
  getCustomShader: () => any;
}

export interface PolygonSpriteBatch {
  begin: () => void;
  end: () => void;
  flush: () => void;
  dispose: () => void;
  isDrawing: () => boolean;
  setColor: ((arg0: { r: number; g: number; b: number; a: number }) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getColor: () => any;
  setPackedColor: (arg0: number) => void;
  getPackedColor: () => number;
  enableBlending: () => void;
  disableBlending: () => void;
  isBlendingEnabled: () => boolean;
  setBlendFunction: (arg0: number, arg1: number) => void;
  setBlendFunctionSeparate: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  getBlendSrcFunc: () => number;
  getBlendDstFunc: () => number;
  getBlendSrcFuncAlpha: () => number;
  getBlendDstFuncAlpha: () => number;
  getProjectionMatrix: () => any;
  getTransformMatrix: () => any;
  setProjectionMatrix: (arg0: unknown) => void;
  setTransformMatrix: (arg0: unknown) => void;
  setShader: (arg0: any) => void;
  getShader: () => any;
  draw: ((arg0: any, arg1: number, arg2: number) => void) &
    ((arg0: any, arg1: number[], arg2: number, arg3: number) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: unknown) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: any,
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
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: boolean,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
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
      arg14: boolean,
      arg15: boolean
    ) => void) &
    ((
      arg0: any,
      arg1: number[],
      arg2: number,
      arg3: number,
      arg4: number[],
      arg5: number,
      arg6: number
    ) => void);
  renderCalls: number;
  totalRenderCalls: number;
  maxTrianglesInBatch: number;
}

export interface CpuSpriteBatch {
  draw: ((arg0: any, arg1: number, arg2: number) => void) &
    ((arg0: any, arg1: number[], arg2: number, arg3: number) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: unknown) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: any,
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
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: boolean,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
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
      arg14: boolean,
      arg15: boolean
    ) => void);
  begin: () => void;
  end: () => void;
  flush: () => void;
  dispose: () => void;
  isDrawing: () => boolean;
  setColor: ((arg0: { r: number; g: number; b: number; a: number }) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getColor: () => any;
  setPackedColor: (arg0: number) => void;
  getPackedColor: () => number;
  enableBlending: () => void;
  disableBlending: () => void;
  isBlendingEnabled: () => boolean;
  setBlendFunction: (arg0: number, arg1: number) => void;
  setBlendFunctionSeparate: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  getBlendSrcFunc: () => number;
  getBlendDstFunc: () => number;
  getBlendSrcFuncAlpha: () => number;
  getBlendDstFuncAlpha: () => number;
  getProjectionMatrix: () => any;
  getTransformMatrix: () => any;
  setProjectionMatrix: (arg0: unknown) => void;
  setTransformMatrix: (arg0: unknown) => void;
  setShader: (arg0: any) => void;
  getShader: () => any;
  renderCalls: number;
  totalRenderCalls: number;
  maxSpritesInBatch: number;
  flushAndSyncTransformMatrix: () => void;
}

export interface SpriteBatch {
  draw: ((arg0: any, arg1: number, arg2: number) => void) &
    ((arg0: any, arg1: number[], arg2: number, arg3: number) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: unknown) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: any,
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
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: boolean,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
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
      arg14: boolean,
      arg15: boolean
    ) => void);
  begin: () => void;
  end: () => void;
  flush: () => void;
  dispose: () => void;
  isDrawing: () => boolean;
  setColor: ((arg0: { r: number; g: number; b: number; a: number }) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getColor: () => any;
  setPackedColor: (arg0: number) => void;
  getPackedColor: () => number;
  enableBlending: () => void;
  disableBlending: () => void;
  isBlendingEnabled: () => boolean;
  setBlendFunction: (arg0: number, arg1: number) => void;
  setBlendFunctionSeparate: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  getBlendSrcFunc: () => number;
  getBlendDstFunc: () => number;
  getBlendSrcFuncAlpha: () => number;
  getBlendDstFuncAlpha: () => number;
  getProjectionMatrix: () => any;
  getTransformMatrix: () => any;
  setProjectionMatrix: (arg0: unknown) => void;
  setTransformMatrix: (arg0: unknown) => void;
  setShader: (arg0: any) => void;
  getShader: () => any;
  renderCalls: number;
  totalRenderCalls: number;
  maxSpritesInBatch: number;
}

export interface RepeatablePolygonSprite {
  x: number;
  y: number;
  setPolygon: (arg0: any, arg1: number[], arg2?: number) => void;
  draw: (arg0: PolygonSpriteBatch) => void;
  setColor: (arg0: any) => void;
  setPosition: (arg0: number, arg1: number) => void;
}

export interface Batch {
  draw: ((arg0: any, arg1: number, arg2: number) => void) &
    ((arg0: any, arg1: number[], arg2: number, arg3: number) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: unknown) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: any,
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
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: boolean,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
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
      arg14: boolean,
      arg15: boolean
    ) => void);
  begin: () => void;
  end: () => void;
  flush: () => void;
  dispose: () => void;
  isDrawing: () => boolean;
  setColor: ((arg0: { r: number; g: number; b: number; a: number }) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getColor: () => any;
  setPackedColor: (arg0: number) => void;
  getPackedColor: () => number;
  enableBlending: () => void;
  disableBlending: () => void;
  isBlendingEnabled: () => boolean;
  setBlendFunction: (arg0: number, arg1: number) => void;
  setBlendFunctionSeparate: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  getBlendSrcFunc: () => number;
  getBlendDstFunc: () => number;
  getBlendSrcFuncAlpha: () => number;
  getBlendDstFuncAlpha: () => number;
  getProjectionMatrix: () => any;
  getTransformMatrix: () => any;
  setProjectionMatrix: (arg0: unknown) => void;
  setTransformMatrix: (arg0: unknown) => void;
  setShader: (arg0: any) => void;
  getShader: () => any;
}

export interface PolygonBatch {
  begin: () => void;
  end: () => void;
  flush: () => void;
  dispose: () => void;
  isDrawing: () => boolean;
  setColor: ((arg0: { r: number; g: number; b: number; a: number }) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getColor: () => any;
  setPackedColor: (arg0: number) => void;
  getPackedColor: () => number;
  enableBlending: () => void;
  disableBlending: () => void;
  isBlendingEnabled: () => boolean;
  setBlendFunction: (arg0: number, arg1: number) => void;
  setBlendFunctionSeparate: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  getBlendSrcFunc: () => number;
  getBlendDstFunc: () => number;
  getBlendSrcFuncAlpha: () => number;
  getBlendDstFuncAlpha: () => number;
  getProjectionMatrix: () => any;
  getTransformMatrix: () => any;
  setProjectionMatrix: (arg0: unknown) => void;
  setTransformMatrix: (arg0: unknown) => void;
  setShader: (arg0: any) => void;
  getShader: () => any;
  draw: ((arg0: any, arg1: number, arg2: number) => void) &
    ((arg0: any, arg1: number[], arg2: number, arg3: number) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: unknown) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: any,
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
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: boolean,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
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
      arg14: boolean,
      arg15: boolean
    ) => void) &
    ((
      arg0: any,
      arg1: number[],
      arg2: number,
      arg3: number,
      arg4: number[],
      arg5: number,
      arg6: number
    ) => void);
}

export declare const SpriteCache: {
  new (): SpriteCache;
  new (arg0: number, arg1: boolean): SpriteCache;
  new (arg0: number, arg1: any, arg2: boolean): SpriteCache;
};
export declare const PolygonSpriteBatch: {
  new (arg0?: number): PolygonSpriteBatch;
  new (arg0: number, arg1: any): PolygonSpriteBatch;
  new (arg0: number, arg1: number, arg2: any): PolygonSpriteBatch;
};
export declare const CpuSpriteBatch: {
  new (arg0?: number, arg1?: any): CpuSpriteBatch;
};
export declare const SpriteBatch: {
  new (arg0?: number, arg1?: any): SpriteBatch;
  createDefaultShader: () => any;
  defaultVertexDataType: any;
  overrideVertexType: any;
};
export declare const RepeatablePolygonSprite: { new (): RepeatablePolygonSprite };
