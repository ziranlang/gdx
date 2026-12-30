// Generated from the ZX01 image descriptor table.
export interface I18NBundleParameter {
  loadedCallback: any;
  readonly locale: any;
  readonly encoding: string;
}

export interface MusicParameter {
  loadedCallback: any;
}

export interface SoundParameter {
  loadedCallback: any;
}

export interface PixmapParameter {
  loadedCallback: any;
}

export type ObjLoader = ModelLoader<any> & {
  loadModel: ((arg0: any, arg1: TextureSource, arg2?: any | null) => any) &
    ((arg0: any, arg1?: any | boolean | null) => any);
};

export interface TextureSource {
  load: (arg0: string) => any;
}

export type ModelLoader<P = any> = AsynchronousAssetLoader<any> & {
  loadModelData: (arg0: any, arg1?: P | null) => any;
  loadModel: ((arg0: any, arg1: TextureSource, arg2?: P | null) => any) &
    ((arg0: any, arg1?: P | null) => any);
};
export type AsynchronousAssetLoader<T = any> = {
  resolve: (arg0: string) => any;
  getDependencies: (arg0: string, arg1: any, arg2: any) => any;
  loadAsync: (arg0: AssetManager, arg1: string, arg2: any, arg3: any) => void;
  loadSync: (arg0: AssetManager, arg1: string, arg2: any, arg3: any) => T;
  unloadAsync: (arg0: AssetManager, arg1: string, arg2: any, arg3: any) => void;
};

export interface AssetManager {
  load: ((arg0: string, arg1: any, arg2?: any) => void) &
    ((arg0: AssetDescriptor) => void);
  update: (arg0?: number) => boolean;
  isFinished: () => boolean;
  finishLoading: () => void;
  finishLoadingAsset: (arg0: string | AssetDescriptor) => any;
  get: ((arg0: string, arg1?: boolean) => any) &
    (<T = any>(arg0: string, arg1: AssetClass<T>, arg2?: boolean) => T) &
    ((arg0: string, arg1: unknown, arg2?: boolean) => any) &
    (<T = any>(arg0: AssetDescriptor<T>) => T);
  getAll: <T>(arg0: any, arg1: any) => any;
  contains: (arg0: string, arg1?: any) => boolean;
  isLoaded: (arg0: string | AssetDescriptor, arg1?: any) => boolean;
  unload: (arg0: string) => void;
  containsAsset: (arg0: any) => boolean;
  getAssetFileName: (arg0: any) => string | null;
  getLoader: (arg0: any, arg1?: string) => AssetLoader;
  setLoader: ((arg0: any, arg1: AssetLoader) => void) &
    ((arg0: any, arg1: string | null, arg2: AssetLoader) => void);
  getLoadedAssets: () => number;
  getQueuedAssets: () => number;
  getProgress: () => number;
  setErrorListener: (arg0: any) => void;
  getLogger: () => any;
  setLogger: (arg0: any) => void;
  getReferenceCount: (arg0: string) => number;
  setReferenceCount: (arg0: string, arg1: number) => void;
  getDiagnostics: () => string;
  getAssetNames: () => any;
  getDependencies: (arg0: string) => any;
  getAssetType: (arg0: string) => any;
  getFileHandleResolver: () => any;
  clear: () => void;
  dispose: () => void;
}

export interface AssetLoader {
  resolve: (arg0: string) => any;
  getDependencies: (arg0: string, arg1: any, arg2: any) => any;
}

export type AssetDescriptor<T = any> = {
  readonly fileName: string;
  readonly type: any;
  readonly params: any;
  file: any | null;
  toString: () => string;
};
export type AssetClass<T> = { new (...arg0: any[]): T };
export type G3dModelLoader = ModelLoader & { parseModel: (arg0: any) => any };

export interface PolygonRegionLoader {
  resolve: (arg0: string) => any;
  getDependencies: (arg0: string, arg1: any, arg2: any) => any;
  load: ((arg0: AssetManager, arg1: string, arg2: any, arg3: any) => any) &
    ((arg0: any, arg1: any) => any);
}

export type ParticleEffectLoader = SynchronousAssetLoader<any> & {};
export type SynchronousAssetLoader<T = any> = {
  resolve: (arg0: string) => any;
  getDependencies: (arg0: string, arg1: any, arg2: any) => any;
  load: (arg0: AssetManager, arg1: string, arg2: any, arg3: any) => T;
};
export type TextureAtlasLoader = SynchronousAssetLoader<any> & {};
export type I18NBundleLoader = AsynchronousAssetLoader<any> & {};
export type MusicLoader = AsynchronousAssetLoader & {};
export type SoundLoader = AsynchronousAssetLoader & {};
export type SkinLoader = AsynchronousAssetLoader<any> & {};
export type ShaderProgramLoader = AsynchronousAssetLoader<any> & {};
export type BitmapFontLoader = AsynchronousAssetLoader<any> & {};
export type CubemapLoader = AsynchronousAssetLoader<any> & {};
export type PixmapLoader = AsynchronousAssetLoader<any> & {};
export type TextureLoader = AsynchronousAssetLoader<any> & {};

export interface AssetLoaderParameters {
  loadedCallback: any;
}

export interface ThreadUtils {}

export interface AsyncExecutor {
  submit: (arg0: any) => AsyncResult;
  dispose: () => void;
}

export type AsyncResult<T = any> = { isDone: () => boolean; get: () => T };
export type Loaded =
  | ((arg0: AssetManager, arg1: string, arg2: any) => void)
  | { finishedLoading: (arg0: AssetManager, arg1: string, arg2: any) => void };

export interface LoadedCallback {
  finishedLoading: (arg0: AssetManager, arg1: string, arg2: any) => void;
}

export interface AssetErrorListener {
  error: (arg0: AssetDescriptor, arg1: any) => void;
}

export type AsyncTask<T = any> = { call: () => T };
export declare const I18NBundleParameter: {
  new (arg0?: any | null, arg1?: string | null): I18NBundleParameter;
};
export declare const MusicParameter: { new (): MusicParameter };
export declare const SoundParameter: { new (): SoundParameter };
export declare const PixmapParameter: { new (): PixmapParameter };
export declare const CubemapLoaderInfo: { new (): object };
export declare const TextureLoaderInfo: { new (): object };
export declare const ObjLoader: {
  new (arg0?: any | null): ObjLoader;
  logWarning: boolean;
};
export declare const G3dModelLoader: {
  new (arg0: { parse: (arg0: any) => any }, arg1?: any | null): G3dModelLoader;
  readonly VERSION_HI: number;
  readonly VERSION_LO: number;
};
export declare const ModelLoader: { new <P = any>(arg0: any | null): ModelLoader<P> };
export declare const PolygonRegionLoader: {
  new (arg0?: any | null): PolygonRegionLoader;
};
export declare const ParticleEffectLoader: {
  new (arg0: any | null): ParticleEffectLoader;
};
export declare const TextureAtlasLoader: { new (arg0: any | null): TextureAtlasLoader };
export declare const I18NBundleLoader: { new (arg0: any | null): I18NBundleLoader };
export declare const MusicLoader: { new (arg0: any | null): MusicLoader };
export declare const SoundLoader: { new (arg0: any | null): SoundLoader };
export declare const SkinLoader: { new (arg0: any | null): SkinLoader };
export declare const ShaderProgramLoader: {
  new (arg0: any | null, arg1?: string, arg2?: string): ShaderProgramLoader;
};
export declare const BitmapFontLoader: { new (arg0: any | null): BitmapFontLoader };
export declare const CubemapLoader: { new (arg0: any | null): CubemapLoader };
export declare const PixmapLoader: { new (arg0: any | null): PixmapLoader };
export declare const TextureLoader: { new (arg0: any | null): TextureLoader };
export declare const AsynchronousAssetLoader: {
  new (arg0: any | null): AsynchronousAssetLoader;
};
export declare const SynchronousAssetLoader: {
  new (arg0: any | null): SynchronousAssetLoader;
};
export declare const AssetLoader: { new (arg0: any | null): AssetLoader };
export declare const AssetLoaderParameters: {
  new <T = any>(): AssetLoaderParameters;
  readonly LoadedCallback: {};
};
export declare const LoadedCallback: {};
export declare const AssetErrorListener: {};
export declare const AssetDescriptor: {
  new <T = any>(arg0: string | any, arg1: any, arg2?: any): AssetDescriptor<T>;
};
export declare const AssetManager: {
  new (arg0?: any | null, arg1?: boolean): AssetManager;
};
export declare const ThreadUtils: { new (): ThreadUtils; yield: () => void };
export declare const AsyncTask: {};
export declare const AsyncResult: {};
export declare const AsyncExecutor: {
  new (arg0: number, arg1?: string): AsyncExecutor;
};
