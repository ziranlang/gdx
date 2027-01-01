// Generated from the ZX01 image descriptor table.
export interface ShapeRenderer {
  setColor: ((arg0: ShapeColor) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getColor: () => any;
  updateMatrices: () => void;
  setProjectionMatrix: (arg0: unknown) => void;
  getProjectionMatrix: () => any;
  setTransformMatrix: (arg0: unknown) => void;
  getTransformMatrix: () => any;
  identity: () => void;
  translate: (arg0: number, arg1: number, arg2: number) => void;
  rotate: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  scale: (arg0: number, arg1: number, arg2: number) => void;
  setAutoShapeType: (arg0: boolean) => void;
  begin: (arg0?: ShapeKind | null) => void;
  set: (arg0: ShapeKind | null) => void;
  end: () => void;
  flush: () => void;
  getCurrentType: () => any;
  isDrawing: () => boolean;
  getRenderer: () => ImmediateModeRenderer;
  dispose: () => void;
  point: (arg0: number, arg1: number, arg2: number) => void;
  line: ((arg0: ShapeXY, arg1: ShapeXY) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: ShapeColor,
      arg5: ShapeColor
    ) => void) &
    ((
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
      arg5: number,
      arg6: ShapeColor,
      arg7: ShapeColor
    ) => void);
  curve: (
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
  triangle: ((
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
      arg5: number,
      arg6: ShapeColor,
      arg7: ShapeColor,
      arg8: ShapeColor
    ) => void);
  rect: ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: ShapeColor,
      arg5: ShapeColor,
      arg6: ShapeColor,
      arg7: ShapeColor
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
      arg9: ShapeColor,
      arg10: ShapeColor,
      arg11: ShapeColor,
      arg12: ShapeColor
    ) => void);
  rectLine: ((arg0: ShapeXY, arg1: ShapeXY, arg2: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number, arg4: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: ShapeColor,
      arg6: ShapeColor
    ) => void);
  box: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  x: ((arg0: ShapeXY, arg1: number) => void) &
    ((arg0: number, arg1: number, arg2: number) => void);
  arc: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5?: number
  ) => void;
  circle: (arg0: number, arg1: number, arg2: number, arg3?: number) => void;
  ellipse: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4?: number
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void);
  ellipseRotated: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  cone: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5?: number
  ) => void;
  polygon: (arg0: number[], arg1?: number, arg2?: number) => void;
  polyline: (arg0: number[], arg1?: number, arg2?: number) => void;
}

export interface ShapeColor {
  r: number;
  g: number;
  b: number;
  a: number;
}

export interface ShapeKind {
  ordinal: () => number;
  getGlType: () => number;
}

export interface ImmediateModeRenderer {
  begin: (arg0: unknown, arg1: number) => void;
  color: ((arg0: ShapeColor) => void) &
    ((arg0: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  texCoord: (arg0: number, arg1: number) => void;
  normal: (arg0: number, arg1: number, arg2: number) => void;
  vertex: (arg0: number, arg1: number, arg2: number) => void;
  flush: () => void;
  end: () => void;
  getNumVertices: () => number;
  getMaxVertices: () => number;
  dispose: () => void;
}

export interface ShapeXY {
  x: number;
  y: number;
}

export interface ImmediateModeRenderer20 {
  begin: (arg0: unknown, arg1: number) => void;
  color: ((arg0: ShapeColor) => void) &
    ((arg0: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  texCoord: (arg0: number, arg1: number) => void;
  normal: (arg0: number, arg1: number, arg2: number) => void;
  vertex: (arg0: number, arg1: number, arg2: number) => void;
  flush: () => void;
  end: () => void;
  getNumVertices: () => number;
  getMaxVertices: () => number;
  dispose: () => void;
  setShader: (arg0: any) => void;
  getShader: () => any;
}

export interface ShapeXYZ {
  x: number;
  y: number;
  z: number;
}

export declare const ShapeRenderer: { new (arg0?: number, arg1?: any): ShapeRenderer };
export declare const ImmediateModeRenderer20: {
  new (arg0: boolean, arg1: boolean, arg2: number): ImmediateModeRenderer20;
  new (
    arg0: number,
    arg1: boolean,
    arg2: boolean,
    arg3: number,
    arg4?: any
  ): ImmediateModeRenderer20;
  createDefaultShader: (arg0: boolean, arg1: boolean, arg2: number) => any;
};
export declare const ImmediateModeRenderer: {};
