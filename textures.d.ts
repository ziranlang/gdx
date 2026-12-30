// Generated from the ZX01 image descriptor table.
export type Texture3D = any & {
  getData: () => any;
  upload: () => void;
  setWrap: (arg0: any, arg1: any, arg2?: any) => void;
  unsafeSetWrap: ((arg0: any | null, arg1: any | null, arg2?: boolean) => void) &
    ((arg0: any | null, arg1: any | null, arg2: any | null, arg3?: boolean) => void);
};
export type TextureArray = any & {};
export type Cubemap = any & { load: (arg0: any) => void; getCubemapData: () => any };
export declare const Texture3D: {
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ): Texture3D;
  new (arg0: any): Texture3D;
  clearAllTextureArrays: (arg0: any) => void;
  invalidateAllTextureArrays: (arg0: any) => void;
  getManagedStatus: () => string;
  getNumManagedTextures3D: () => number;
};
export declare const TextureArray: {
  new (arg0: boolean, arg1: any, ...arg2: any[]): TextureArray;
  new (arg0: boolean, arg1: any, arg2: any[]): TextureArray;
  new (arg0: boolean, ...arg1: any[]): TextureArray;
  new (arg0: boolean, arg1: any[]): TextureArray;
  new (arg0: any): TextureArray;
  new (...arg0: any[]): TextureArray;
  new (arg0: any[]): TextureArray;
  new (...arg0: string[]): TextureArray;
  new (arg0: string[]): TextureArray;
  clearAllTextureArrays: (arg0: any) => void;
  invalidateAllTextureArrays: (arg0: any) => void;
  getManagedStatus: () => string;
  getNumManagedTextureArrays: () => number;
};
export declare const Cubemap: {
  new (arg0: number, arg1: number, arg2: number, arg3: any): Cubemap;
  new (arg0: any): Cubemap;
  new (
    arg0: any,
    arg1: any,
    arg2: any,
    arg3: any,
    arg4: any,
    arg5: any,
    arg6?: boolean
  ): Cubemap;
  new (arg0: any, arg1: any, arg2: any, arg3: any, arg4: any, arg5: any): Cubemap;
  clearAllCubemaps: (arg0: any) => void;
  invalidateAllCubemaps: (arg0: any) => void;
  setAssetManager: (arg0: any) => void;
  getManagedStatus: () => string;
  getNumManagedCubemaps: () => number;
};
