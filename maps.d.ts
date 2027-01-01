// Generated from the ZX01 image descriptor table.
export type Parameters = any & {};
export type TideMapLoader = any & {
  load: ((arg0: string) => any) &
    ((arg0: any, arg1: string, arg2: any, arg3: any) => any);
};
export type TiledMapLoader = any & { load: (arg0: string, arg1?: any) => any };
export type AtlasTmjMapLoader = BaseTmjMapLoader & {
  load: (arg0: string, arg1?: any) => any;
};

export interface AtlasResolvers {
  readonly DirectAtlasResolver: { new (arg0: any): AtlasResolver };
  readonly AssetManagerAtlasResolver: { new (arg0: any, arg1: string): AtlasResolver };
}

export interface AtlasResolver {
  getImage: (arg0: string) => any;
  getAtlas: () => any;
}

export type BaseTmjMapLoader<P = any> = BaseTiledMapLoader & {
  loadTileSet: (arg0: any, arg1: any, arg2: ImageResolver) => any;
};

export interface ImageResolver {
  getImage: (arg0: string) => any;
}

export type BaseTiledMapLoader<P = any> = any & { getIdToObject: () => any };
export type AtlasTmxMapLoader = BaseTmxMapLoader & {
  load: (arg0: string, arg1?: any) => any;
};
export type BaseTmxMapLoader<P = any> = BaseTiledMapLoader & {
  loadTileSet: (arg0: any, arg1: any, arg2: ImageResolver) => any;
};
export type TmjMapLoader = BaseTmjMapLoader & {
  load: (arg0: string, arg1?: any) => any;
  loadTileset: (arg0: string, arg1?: any) => any;
};
export type TmxMapLoader = BaseTmxMapLoader & {
  load: (arg0: string, arg1?: any) => any;
  loadTileset: (arg0: string, arg1?: any) => any;
};
export type AnimatedTiledMapTile = any & {
  getCurrentFrameIndex: () => number;
  getCurrentFrame: () => any;
  getAnimationIntervals: () => number[];
  setAnimationIntervals: (arg0: number[]) => void;
  getFrameTiles: () => any[];
};
export type DirectImageResolver = ImageResolver;
export type AssetManagerImageResolver = ImageResolver;
export type TextureAtlasImageResolver = ImageResolver;

export interface MapFiles {
  load: (arg0: string, arg1?: any) => any;
}

export interface TilesetFiles {
  loadTileset: (arg0: string, arg1?: any) => any;
}

export declare const Parameters: { new (): Parameters };
export declare const TideMapLoader: { new (arg0?: any | null): TideMapLoader };
export declare const TiledMapLoader: { new (arg0?: any | null): TiledMapLoader };
export declare const AtlasTmjMapLoader: {
  new (arg0?: any | null): AtlasTmjMapLoader;
} & AtlasResolvers;
export declare const AtlasTmxMapLoader: {
  new (arg0?: any | null): AtlasTmxMapLoader;
} & AtlasResolvers;
export declare const TmjMapLoader: { new (arg0?: any | null): TmjMapLoader };
export declare const TmxMapLoader: { new (arg0?: any | null): TmxMapLoader };
export declare const BaseTmjMapLoader: {
  new <P = any>(arg0: any | null): BaseTmjMapLoader<P>;
  getTileIds: (arg0: any, arg1: number, arg2: number) => number[];
};
export declare const BaseTmxMapLoader: {
  new <P = any>(arg0: any | null): BaseTmxMapLoader<P>;
  getTileIds: (arg0: any, arg1: number, arg2: number) => number[];
};
export declare const BaseTiledMapLoader: {
  new <P = any>(arg0: any | null): BaseTiledMapLoader<P>;
  tiledColorToLibGDXColor: (arg0: string) => string;
};
export declare const AnimatedTiledMapTile: {
  new (arg0: number | any, arg1: any): AnimatedTiledMapTile;
  updateAnimationBaseTime: () => void;
};
export declare const TextureAtlasImageResolver: { new (arg0: any): ImageResolver };
export declare const AssetManagerImageResolver: { new (arg0: any): ImageResolver };
export declare const DirectImageResolver: { new (arg0: any): ImageResolver };
export declare const ImageResolver: {};
