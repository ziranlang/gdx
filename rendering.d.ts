// Generated from the ZX01 image descriptor table.
export interface ShapeBuilder {}

export interface RenderableProvider {
  getRenderables: (arg0: any, arg1: RenderablePool) => void;
}

export interface RenderablePool {
  obtain: () => any;
}

export interface ShaderColor {
  r: number;
  g: number;
  b: number;
  a: number;
}

export interface ShaderPoint {
  x: number;
  y: number;
  z: number;
}

export interface ModelBuilder {
  begin: () => void;
  end: () => any;
  node: (() => any) & ((arg0: string, arg1: any) => any);
  manage: (arg0: { dispose: () => void }) => void;
  part: ((arg0: any, arg1: any | null) => void) &
    ((arg0: string, arg1: any, arg2: number, arg3: any | null) => any) &
    ((
      arg0: string,
      arg1: any,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: any | null
    ) => any) &
    ((arg0: string, arg1: number, arg2: any | number, arg3: any | null) => any);
  createBox: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: any | null,
    arg4: number
  ) => any) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: any | null,
      arg5: number
    ) => any);
  createCylinder: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: any | null,
    arg5: number,
    arg6?: number,
    arg7?: number
  ) => any) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: any | null,
      arg6: number,
      arg7?: number,
      arg8?: number
    ) => any);
  createCone: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: any | null,
    arg5: number,
    arg6?: number,
    arg7?: number
  ) => any) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: any | null,
      arg6: number,
      arg7?: number,
      arg8?: number
    ) => any);
  createSphere: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: any | null,
    arg6: number,
    arg7?: number,
    arg8?: number,
    arg9?: number,
    arg10?: number
  ) => any) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: any | null,
      arg7: number,
      arg8?: number,
      arg9?: number,
      arg10?: number,
      arg11?: number
    ) => any);
  createCapsule: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: any | null,
    arg4: number
  ) => any) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: any | null,
      arg5: number
    ) => any);
  createRect: ((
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
    arg14: number,
    arg15: any | null,
    arg16: number
  ) => any) &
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
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number,
      arg16: any | null,
      arg17: number
    ) => any);
  createArrow: ((
    arg0: ShaderPoint,
    arg1: ShaderPoint,
    arg2: any | null,
    arg3: number
  ) => any) &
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
      arg10: any | null,
      arg11: number
    ) => any);
  createXYZCoordinates: ((arg0: number, arg1: any | null, arg2: number) => any) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: any | null,
      arg6: number
    ) => any);
  createLineGrid: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: any | null,
    arg5: number
  ) => any;
}

export interface ShapeCache {
  getRenderables: (arg0: any, arg1: RenderablePool) => void;
  begin: (arg0?: number) => any;
  end: () => void;
  getMaterial: () => any;
  getWorldTransform: () => any;
  dispose: () => void;
}

export interface ModelCache {
  getRenderables: (arg0: any, arg1: RenderablePool) => void;
  begin: (arg0?: ShaderCamera | null) => void;
  end: () => void;
  add: (arg0: RenderSource) => void;
  dispose: () => void;
}

export interface ShaderCamera {
  readonly projection: ShaderMatrix;
  readonly view: ShaderMatrix;
  readonly combined: ShaderMatrix;
  readonly position: ShaderPoint;
  readonly direction: ShaderPoint;
  readonly up: ShaderPoint;
  near: number;
  far: number;
}

export interface ShaderMatrix {
  readonly val: number[];
}

export type RenderSource =
  any | RenderableProvider | RenderableList | RenderableProvider[];

export interface RenderableList {
  iterator: () => { hasNext: () => boolean; next: () => any };
}

export interface RenderableSorter {
  sort: (arg0: ShaderCamera | null, arg1: any) => void;
}

export interface MeshPool {
  obtain: (arg0: any, arg1: number, arg2: number) => any;
  flush: () => void;
  dispose: () => void;
}

export interface Sorter {
  sort: (arg0: ShaderCamera | null, arg1: any) => void;
  compare: (arg0: any, arg1: any) => number;
}

export interface SimpleMeshPool {
  obtain: (arg0: any, arg1: number, arg2: number) => any;
  flush: () => void;
  dispose: () => void;
}

export interface TightMeshPool {
  obtain: (arg0: any, arg1: number, arg2: number) => any;
  flush: () => void;
  dispose: () => void;
}

export interface RenderContext {
  readonly textureBinder: TextureBinder;
  begin: () => void;
  end: () => void;
  setDepthMask: (arg0: boolean) => void;
  setDepthTest: (arg0: number, arg1?: number, arg2?: number) => void;
  setBlending: ((arg0: boolean, arg1: number, arg2: number) => void) &
    ((arg0: boolean, arg1: number, arg2: number, arg3: number, arg4: number) => void);
  setCullFace: (arg0: number) => void;
}

export interface TextureBinder {
  begin: () => void;
  end: () => void;
  bind: (arg0: any | BoundTexture) => number;
  getBindCount: () => number;
  getReuseCount: () => number;
  resetCounts: () => void;
}

export interface BoundTexture {
  readonly glTarget: number;
  bind: (arg0?: number) => void;
}

export interface ShaderProvider {
  getShader: (arg0: any) => any;
  dispose: () => void;
}

export interface ModelBatch {
  begin: (arg0: ShaderCamera) => void;
  setCamera: (arg0: ShaderCamera) => void;
  getCamera: () => any | null;
  ownsRenderContext: () => boolean;
  getRenderContext: () => RenderContext;
  getShaderProvider: () => ShaderProvider;
  getRenderableSorter: () => RenderableSorter;
  flush: () => void;
  end: () => void;
  render: ((arg0: RenderSource) => void) &
    ((arg0: RenderSource, arg1: any | Shader | null) => void) &
    ((arg0: RenderSource, arg1: any | null, arg2: Shader | null) => void);
  dispose: () => void;
}

export interface Shader {
  init: () => void;
  compareTo: (arg0: any) => number;
  canRender: (arg0: any) => boolean;
  begin: (arg0: ShaderCamera, arg1: RenderContext) => void;
  render: (arg0: any) => void;
  end: () => void;
  dispose: () => void;
}

export interface SourceFile {
  readString: () => string;
}

export interface DefaultRenderableSorter {
  sort: (arg0: ShaderCamera | null, arg1: any) => void;
  compare: (arg0: any, arg1: any) => number;
}

export type Config = any & { depthBufferOnly: boolean; defaultAlphaTest: number };

export interface DepthShaderProvider {
  getShader: (arg0: any) => any;
  dispose: () => void;
  readonly shaders: any;
  createShader: (arg0: any) => any;
  readonly config: Config;
}

export interface DefaultShaderProvider {
  getShader: (arg0: any) => any;
  dispose: () => void;
  readonly shaders: any;
  createShader: (arg0: any) => any;
  readonly config: any;
}

export interface BaseShaderProvider {
  getShader: (arg0: any) => any;
  dispose: () => void;
  readonly shaders: any;
  createShader: (arg0: any) => any;
}

export interface DepthShader {
  program: any;
  context: RenderContext;
  camera: any;
  canRender: (arg0: any) => boolean;
  compareTo: (arg0: any) => number;
  register: ((arg0: string | any) => number) &
    ((arg0: string | any, arg1: any | Setter | null) => number) &
    ((arg0: string, arg1: any | null, arg2: Setter | null) => number);
  getUniformID: (arg0: string) => number;
  getUniformAlias: (arg0: number) => string;
  init: (() => void) & ((arg0: any, arg1: any | null) => void);
  begin: (arg0: ShaderCamera, arg1: RenderContext) => void;
  render: (arg0: any, arg1?: any | any | null) => void;
  end: () => void;
  dispose: () => void;
  has: (arg0: number) => boolean;
  loc: (arg0: number) => number;
  set: ((
    arg0: number,
    arg1: number,
    arg2?: number,
    arg3?: number,
    arg4?: number
  ) => boolean) &
    ((
      arg0: number,
      arg1: ShaderMatrix | { x: number; y: number } | ShaderColor | any | BoundTexture
    ) => boolean);
  readonly u_projTrans: number;
  readonly u_viewTrans: number;
  readonly u_projViewTrans: number;
  readonly u_cameraPosition: number;
  readonly u_cameraDirection: number;
  readonly u_cameraUp: number;
  readonly u_cameraNearFar: number;
  readonly u_time: number;
  readonly u_worldTrans: number;
  readonly u_viewWorldTrans: number;
  readonly u_projViewWorldTrans: number;
  readonly u_normalMatrix: number;
  readonly u_bones: number;
  readonly u_shininess: number;
  readonly u_opacity: number;
  readonly u_diffuseColor: number;
  readonly u_diffuseTexture: number;
  readonly u_diffuseUVTransform: number;
  readonly u_specularColor: number;
  readonly u_specularTexture: number;
  readonly u_specularUVTransform: number;
  readonly u_emissiveColor: number;
  readonly u_emissiveTexture: number;
  readonly u_emissiveUVTransform: number;
  readonly u_reflectionColor: number;
  readonly u_reflectionTexture: number;
  readonly u_reflectionUVTransform: number;
  readonly u_normalTexture: number;
  readonly u_normalUVTransform: number;
  readonly u_ambientTexture: number;
  readonly u_ambientUVTransform: number;
  readonly u_alphaTest: number;
  getDefaultCullFace: () => number;
  setDefaultCullFace: (arg0: number) => void;
  getDefaultDepthFunc: () => number;
  setDefaultDepthFunc: (arg0: number) => void;
  equals: (arg0: unknown) => boolean;
  readonly u_dirLights0color: number;
  readonly u_dirLights0direction: number;
  readonly u_dirLights1color: number;
  readonly u_pointLights0color: number;
  readonly u_pointLights0position: number;
  readonly u_pointLights0intensity: number;
  readonly u_pointLights1color: number;
  readonly u_spotLights0color: number;
  readonly u_spotLights0position: number;
  readonly u_spotLights0intensity: number;
  readonly u_spotLights0direction: number;
  readonly u_spotLights0cutoffAngle: number;
  readonly u_spotLights0exponent: number;
  readonly u_spotLights1color: number;
  readonly u_fogColor: number;
  readonly u_shadowMapProjViewTrans: number;
  readonly u_shadowTexture: number;
  readonly u_shadowPCFOffset: number;
  readonly u_dirLights: number;
  readonly u_ambientCubemap: number;
  readonly u_environmentCubemap: number;
  dirLightsLoc: number;
  dirLightsSize: number;
  dirLightsColorOffset: number;
  dirLightsDirectionOffset: number;
  pointLightsLoc: number;
  pointLightsSize: number;
  pointLightsColorOffset: number;
  pointLightsPositionOffset: number;
  pointLightsIntensityOffset: number;
  spotLightsLoc: number;
  spotLightsSize: number;
  spotLightsColorOffset: number;
  spotLightsDirectionOffset: number;
  spotLightsPositionOffset: number;
  spotLightsIntensityOffset: number;
  spotLightsCutoffAngleOffset: number;
  spotLightsExponentOffset: number;
  readonly lighting: boolean;
  readonly environmentCubemap: boolean;
  readonly shadowMap: boolean;
  readonly attributesMask: number;
  readonly config: any;
  readonly ambientCubemap: any;
  readonly directionalLights: any[];
  readonly pointLights: any[];
  readonly spotLights: any[];
  bindMaterial: (arg0: any) => void;
  bindLights: (arg0: any, arg1: any) => void;
  readonly numBones: number;
}

export interface Setter {
  isGlobal: (arg0: BaseShader, arg1: number) => boolean;
  set: (
    arg0: BaseShader,
    arg1: number,
    arg2: any | null,
    arg3: any | any | null
  ) => void;
}

export interface BaseShader {
  program: any;
  context: RenderContext;
  camera: any;
  canRender: (arg0: any) => boolean;
  compareTo: (arg0: any) => number;
  register: ((arg0: string | any) => number) &
    ((arg0: string | any, arg1: any | Setter | null) => number) &
    ((arg0: string, arg1: any | null, arg2: Setter | null) => number);
  getUniformID: (arg0: string) => number;
  getUniformAlias: (arg0: number) => string;
  init: (() => void) & ((arg0: any, arg1: any | null) => void);
  begin: (arg0: ShaderCamera, arg1: RenderContext) => void;
  render: (arg0: any, arg1?: any | any | null) => void;
  end: () => void;
  dispose: () => void;
  has: (arg0: number) => boolean;
  loc: (arg0: number) => number;
  set: ((
    arg0: number,
    arg1: number,
    arg2?: number,
    arg3?: number,
    arg4?: number
  ) => boolean) &
    ((
      arg0: number,
      arg1: ShaderMatrix | { x: number; y: number } | ShaderColor | any | BoundTexture
    ) => boolean);
}

export interface DefaultShader {
  program: any;
  context: RenderContext;
  camera: any;
  canRender: (arg0: any) => boolean;
  compareTo: (arg0: any) => number;
  register: ((arg0: string | any) => number) &
    ((arg0: string | any, arg1: any | Setter | null) => number) &
    ((arg0: string, arg1: any | null, arg2: Setter | null) => number);
  getUniformID: (arg0: string) => number;
  getUniformAlias: (arg0: number) => string;
  init: (() => void) & ((arg0: any, arg1: any | null) => void);
  begin: (arg0: ShaderCamera, arg1: RenderContext) => void;
  render: (arg0: any, arg1?: any | any | null) => void;
  end: () => void;
  dispose: () => void;
  has: (arg0: number) => boolean;
  loc: (arg0: number) => number;
  set: ((
    arg0: number,
    arg1: number,
    arg2?: number,
    arg3?: number,
    arg4?: number
  ) => boolean) &
    ((
      arg0: number,
      arg1: ShaderMatrix | { x: number; y: number } | ShaderColor | any | BoundTexture
    ) => boolean);
  readonly u_projTrans: number;
  readonly u_viewTrans: number;
  readonly u_projViewTrans: number;
  readonly u_cameraPosition: number;
  readonly u_cameraDirection: number;
  readonly u_cameraUp: number;
  readonly u_cameraNearFar: number;
  readonly u_time: number;
  readonly u_worldTrans: number;
  readonly u_viewWorldTrans: number;
  readonly u_projViewWorldTrans: number;
  readonly u_normalMatrix: number;
  readonly u_bones: number;
  readonly u_shininess: number;
  readonly u_opacity: number;
  readonly u_diffuseColor: number;
  readonly u_diffuseTexture: number;
  readonly u_diffuseUVTransform: number;
  readonly u_specularColor: number;
  readonly u_specularTexture: number;
  readonly u_specularUVTransform: number;
  readonly u_emissiveColor: number;
  readonly u_emissiveTexture: number;
  readonly u_emissiveUVTransform: number;
  readonly u_reflectionColor: number;
  readonly u_reflectionTexture: number;
  readonly u_reflectionUVTransform: number;
  readonly u_normalTexture: number;
  readonly u_normalUVTransform: number;
  readonly u_ambientTexture: number;
  readonly u_ambientUVTransform: number;
  readonly u_alphaTest: number;
  getDefaultCullFace: () => number;
  setDefaultCullFace: (arg0: number) => void;
  getDefaultDepthFunc: () => number;
  setDefaultDepthFunc: (arg0: number) => void;
  equals: (arg0: unknown) => boolean;
  readonly u_dirLights0color: number;
  readonly u_dirLights0direction: number;
  readonly u_dirLights1color: number;
  readonly u_pointLights0color: number;
  readonly u_pointLights0position: number;
  readonly u_pointLights0intensity: number;
  readonly u_pointLights1color: number;
  readonly u_spotLights0color: number;
  readonly u_spotLights0position: number;
  readonly u_spotLights0intensity: number;
  readonly u_spotLights0direction: number;
  readonly u_spotLights0cutoffAngle: number;
  readonly u_spotLights0exponent: number;
  readonly u_spotLights1color: number;
  readonly u_fogColor: number;
  readonly u_shadowMapProjViewTrans: number;
  readonly u_shadowTexture: number;
  readonly u_shadowPCFOffset: number;
  readonly u_dirLights: number;
  readonly u_ambientCubemap: number;
  readonly u_environmentCubemap: number;
  dirLightsLoc: number;
  dirLightsSize: number;
  dirLightsColorOffset: number;
  dirLightsDirectionOffset: number;
  pointLightsLoc: number;
  pointLightsSize: number;
  pointLightsColorOffset: number;
  pointLightsPositionOffset: number;
  pointLightsIntensityOffset: number;
  spotLightsLoc: number;
  spotLightsSize: number;
  spotLightsColorOffset: number;
  spotLightsDirectionOffset: number;
  spotLightsPositionOffset: number;
  spotLightsIntensityOffset: number;
  spotLightsCutoffAngleOffset: number;
  spotLightsExponentOffset: number;
  readonly lighting: boolean;
  readonly environmentCubemap: boolean;
  readonly shadowMap: boolean;
  readonly attributesMask: number;
  readonly config: any;
  readonly ambientCubemap: any;
  readonly directionalLights: any[];
  readonly pointLights: any[];
  readonly spotLights: any[];
  bindMaterial: (arg0: any) => void;
  bindLights: (arg0: any, arg1: any) => void;
}

export interface Setters {}

export interface Bones {
  isGlobal: (arg0: BaseShader, arg1: number) => boolean;
  set: (
    arg0: BaseShader,
    arg1: number,
    arg2: any | null,
    arg3: any | any | null
  ) => void;
  readonly bones: number[];
}

export interface ACubemap {
  isGlobal: (arg0: BaseShader, arg1: number) => boolean;
  set: (
    arg0: BaseShader,
    arg1: number,
    arg2: any | null,
    arg3: any | any | null
  ) => void;
  readonly dirLightsOffset: number;
  readonly pointLightsOffset: number;
}

export interface LocalSetter {
  isGlobal: (arg0: BaseShader, arg1: number) => boolean;
  set: (
    arg0: BaseShader,
    arg1: number,
    arg2: any | null,
    arg3: any | any | null
  ) => void;
}

export interface GlobalSetter {
  isGlobal: (arg0: BaseShader, arg1: number) => boolean;
  set: (
    arg0: BaseShader,
    arg1: number,
    arg2: any | null,
    arg3: any | any | null
  ) => void;
}

export interface DefaultTextureBinder {
  begin: () => void;
  end: () => void;
  bind: (arg0: any | BoundTexture) => number;
  getBindCount: () => number;
  getReuseCount: () => number;
  resetCounts: () => void;
}

export type BaseShapeBuilder = object;
export type FrustumShapeBuilder = object;
export type RenderableShapeBuilder = object;
export declare const RenderableShapeBuilder: {
  new (): ShapeBuilder;
  buildNormals: ((arg0: any, arg1: any | RenderableProvider, arg2: number) => void) &
    ((
      arg0: any,
      arg1: any | RenderableProvider,
      arg2: number,
      arg3: ShaderColor,
      arg4: ShaderColor,
      arg5: ShaderColor
    ) => void);
};
export declare const FrustumShapeBuilder: {
  new (): ShapeBuilder;
  build: ((arg0: any, arg1: any) => void) &
    ((
      arg0: any,
      arg1: any,
      arg2: ShaderColor,
      arg3: ShaderColor,
      arg4: ShaderColor,
      arg5: ShaderColor,
      arg6: ShaderColor
    ) => void) &
    ((
      arg0: any,
      arg1: { readonly planePoints: ShaderPoint[] },
      arg2: ShaderColor,
      arg3: ShaderColor
    ) => void);
};
export declare const BaseShapeBuilder: { new (): ShapeBuilder };
export declare const ModelBuilder: {
  new (): ModelBuilder;
  rebuildReferences: (arg0: any) => void;
};
export declare const ShapeCache: {
  new (): ShapeCache;
  new (arg0: number, arg1: number, arg2: any, arg3: number): ShapeCache;
};
export declare const ModelCache: {
  new (): ModelCache;
  new (arg0: RenderableSorter, arg1: MeshPool): ModelCache;
  readonly Sorter: { new (): Sorter };
  readonly SimpleMeshPool: { new (): SimpleMeshPool };
  readonly TightMeshPool: { new (): TightMeshPool };
};
export declare const TightMeshPool: { new (): TightMeshPool };
export declare const SimpleMeshPool: { new (): SimpleMeshPool };
export declare const Sorter: { new (): Sorter };
export declare const MeshPool: object;
export declare const ModelBatch: {
  new (
    arg0?: RenderContext | ShaderProvider | RenderableSorter | null,
    arg1?: ShaderProvider | RenderableSorter | null,
    arg2?: RenderableSorter | null
  ): ModelBatch;
  new (arg0: string | SourceFile, arg1: string | SourceFile): ModelBatch;
};
export declare const RenderableProvider: object;
export declare const DefaultRenderableSorter: { new (): DefaultRenderableSorter };
export declare const RenderableSorter: object;
export declare const DepthShaderProvider: {
  new (arg0?: Config | null): DepthShaderProvider;
  new (arg0: string | SourceFile, arg1: string | SourceFile): DepthShaderProvider;
};
export declare const DefaultShaderProvider: {
  new (arg0?: any | null): DefaultShaderProvider;
  new (arg0: string | SourceFile, arg1: string | SourceFile): DefaultShaderProvider;
};
export declare const BaseShaderProvider: { new (): BaseShaderProvider };
export declare const ShaderProvider: object;
export declare const Config: {
  new (): Config;
  new (arg0: string | null, arg1: string | null): Config;
};
export declare const DepthShader: {
  new (arg0: any, arg1?: Config): DepthShader;
  new (arg0: any, arg1: Config, arg2: any | string): DepthShader;
  new (arg0: any, arg1: Config, arg2: string, arg3: string, arg4: string): DepthShader;
  createPrefix: (arg0: any, arg1: any) => string;
  getDefaultVertexShader: () => string;
  getDefaultFragmentShader: () => string;
};
export declare const DefaultShader: {
  new (arg0: any, arg1?: any): DefaultShader;
  new (arg0: any, arg1: any, arg2: any | string): DefaultShader;
  new (arg0: any, arg1: any, arg2: string, arg3: string, arg4: string): DefaultShader;
  createPrefix: (arg0: any, arg1: any) => string;
  getDefaultVertexShader: () => string;
  getDefaultFragmentShader: () => string;
  defaultCullFace: number;
  defaultDepthFunc: number;
};
export declare const Setters: {
  new (): Setters;
  readonly Bones: { new (arg0: number): Bones };
  readonly ACubemap: { new (arg0: number, arg1: number): ACubemap };
  readonly projTrans: Setter;
  readonly viewTrans: Setter;
  readonly projViewTrans: Setter;
  readonly cameraPosition: Setter;
  readonly cameraDirection: Setter;
  readonly cameraUp: Setter;
  readonly cameraNearFar: Setter;
  readonly worldTrans: Setter;
  readonly viewWorldTrans: Setter;
  readonly projViewWorldTrans: Setter;
  readonly normalMatrix: Setter;
  readonly shininess: Setter;
  readonly diffuseColor: Setter;
  readonly diffuseTexture: Setter;
  readonly diffuseUVTransform: Setter;
  readonly specularColor: Setter;
  readonly specularTexture: Setter;
  readonly specularUVTransform: Setter;
  readonly emissiveColor: Setter;
  readonly emissiveTexture: Setter;
  readonly emissiveUVTransform: Setter;
  readonly reflectionColor: Setter;
  readonly reflectionTexture: Setter;
  readonly reflectionUVTransform: Setter;
  readonly normalTexture: Setter;
  readonly normalUVTransform: Setter;
  readonly ambientTexture: Setter;
  readonly ambientUVTransform: Setter;
  readonly environmentCubemap: Setter;
};
export declare const ACubemap: { new (arg0: number, arg1: number): ACubemap };
export declare const Bones: { new (arg0: number): Bones };
export declare const BaseShader: { new (): BaseShader };
export declare const LocalSetter: { new (): LocalSetter };
export declare const GlobalSetter: { new (): GlobalSetter };
export declare const Setter: object;
export declare const Shader: object;
export declare const RenderContext: { new (arg0: TextureBinder): RenderContext };
export declare const DefaultTextureBinder: {
  new (arg0: number, arg1?: number, arg2?: number): DefaultTextureBinder;
  readonly ROUNDROBIN: 0;
  readonly LRU: 1;
  readonly MAX_GLES_UNITS: 32;
};
export declare const TextureBinder: object;
