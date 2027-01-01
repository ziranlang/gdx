// Generated from the ZX01 image descriptor table.
export interface ParticleEffectSaveParameter {
  loadedCallback: any | null;
}

export interface ParticleEffectLoadParameter {
  loadedCallback: any | null;
}

export type ParticleEffectLoader = any & {
  save: (arg0: any, arg1: ParticleEffectSaveParameter) => void;
};
export type AssetData<T = any> = {
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  filename: string | null;
  type: any;
};

export interface SaveData {
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  saveAsset: (arg0: string, arg1: any) => void;
  save: (arg0: string | null, arg1: unknown) => void;
  loadAsset: () => any;
  load: (arg0: string) => any;
}

export type ResourceData<T = any> = {
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  resource: any;
  getAssetDescriptors: () => any;
  getAssets: () => any;
  createSaveData: (arg0?: string) => SaveData;
  getSaveData: (arg0?: string) => SaveData;
};

export interface Config {
  vertexShader: string | null;
  fragmentShader: string | null;
  ignoreUnimplemented: boolean;
  defaultCullFace: number;
  defaultDepthFunc: number;
  align: any;
  type: any;
}

export type PointSpriteParticleBatch = BufferedParticleBatch & {
  setTexture: (arg0: any | null) => void;
  getTexture: () => any;
  getBlendingAttribute: () => any;
};
export type BufferedParticleBatch<T = any> = any & {
  ensureCapacity: (arg0: number) => void;
  resetCapacity: () => void;
  setCamera: (arg0: any) => void;
  getSorter: () => any;
  setSorter: (arg0: any) => void;
  getBufferedCount: () => number;
  allocParticlesData: (arg0: number) => void;
  flush: (arg0: number[]) => void;
  renderData: any;
  sorter: any;
  camera: any;
};
export type BillboardParticleBatch = BufferedParticleBatch & {
  getAlignMode: () => any;
  setAlignMode: (arg0: any) => void;
  isUseGPU: () => boolean;
  setUseGpu: (arg0: boolean) => void;
  setVertexData: () => void;
  setTexture: (arg0: any | null) => void;
  getTexture: () => any;
  getBlendingAttribute: () => any;
};

export interface ParticleSetters {
  readonly cameraRight: ParticleSetter;
  readonly cameraUp: ParticleSetter;
  readonly cameraInvDirection: ParticleSetter;
  readonly cameraPosition: ParticleSetter;
  readonly screenWidth: ParticleSetter;
  readonly worldViewTrans: ParticleSetter;
}

export interface ParticleSetter {
  isGlobal: (arg0: any, arg1: number) => boolean;
  set: (arg0: any, arg1: number, arg2: any, arg3: any) => void;
}

export interface ParticleInputs {
  readonly cameraRight: any;
  readonly cameraInvDirection: any;
  readonly screenWidth: any;
  readonly regionSize: any;
}

export type ParticleShader = any & {
  readonly config: Config;
  init: (() => void) & ((arg0: any, arg1: any | null) => void);
  canRender: (arg0: any) => boolean;
  compareTo: (arg0: any) => number;
  equals: (arg0: any) => boolean;
  getDefaultCullFace: () => number;
  setDefaultCullFace: (arg0: number) => void;
  getDefaultDepthFunc: () => number;
  setDefaultDepthFunc: (arg0: number) => void;
};
export type Inputs = object;
export type Setters = object;
export type Configurable<T = any> = {
  save: (arg0: any, arg1: ResourceData) => void;
  load: (arg0: any, arg1: ResourceData) => void;
};
export declare const ParticleEffectSaveParameter: {
  new (
    arg0: any,
    arg1: any,
    arg2: any,
    arg3?: any,
    arg4?: boolean
  ): ParticleEffectSaveParameter;
};
export declare const ParticleEffectLoadParameter: {
  new (arg0: any): ParticleEffectLoadParameter;
};
export declare const ParticleEffectLoader: {
  new (arg0: any): ParticleEffectLoader;
  readonly ParticleEffectLoadParameter: any;
  readonly ParticleEffectSaveParameter: any;
};
export declare const Configurable: object;
export declare const AssetData: {
  new <T = any>(arg0?: string | null, arg1?: any): AssetData<T>;
};
export declare const SaveData: { new (arg0?: ResourceData): SaveData };
export declare const ResourceData: {
  new <T = any>(arg0?: T): ResourceData<T>;
  readonly SaveData: any;
  readonly AssetData: any;
  readonly Configurable: any;
};
export declare const PointSpriteParticleBatch: {
  new (
    arg0?: number,
    arg1?: Config,
    arg2?: any | null,
    arg3?: any | null
  ): PointSpriteParticleBatch;
};
export declare const BillboardParticleBatch: {
  new (arg0?: number): BillboardParticleBatch;
  new (
    arg0: any,
    arg1: boolean,
    arg2: number,
    arg3?: any | null,
    arg4?: any | null
  ): BillboardParticleBatch;
  readonly Config: { new (arg0?: boolean, arg1?: any): object };
};
export declare const BufferedParticleBatch: {
  new <T = any>(arg0?: any): BufferedParticleBatch<T>;
};
export declare const Setters: ParticleSetters & { new (): object };
export declare const Inputs: ParticleInputs & { new (): object };
export declare const Config: {
  new (arg0?: any | any, arg1?: any): Config;
  new (arg0: string | null, arg1: string | null): Config;
};
export declare const ParticleShader: {
  new (arg0: any, arg1?: Config): ParticleShader;
  new (arg0: any, arg1: Config, arg2: string | any): ParticleShader;
  new (
    arg0: any,
    arg1: Config,
    arg2: string,
    arg3: string,
    arg4: string
  ): ParticleShader;
  getDefaultVertexShader: () => string;
  getDefaultFragmentShader: () => string;
  createPrefix: (arg0: any | null, arg1: Config) => string;
  readonly Config: any;
  readonly Inputs: any;
  readonly Setters: any;
};
