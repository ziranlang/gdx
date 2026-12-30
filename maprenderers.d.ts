// Generated from the ZX01 image descriptor table.
export interface OrthoCachedTiledMapRenderer {
  setView: ((arg0: any) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void);
  render: (arg0?: number[]) => void;
  renderObjects: (arg0: any) => void;
  renderObject: (arg0: any) => void;
  renderTileLayer: (arg0: any) => void;
  renderImageLayer: (arg0: any) => void;
  invalidateCache: () => void;
  isCached: () => boolean;
  setOverCache: (arg0: number) => void;
  setMaxTileSize: (arg0: number, arg1: number) => void;
  setBlending: (arg0: boolean) => void;
  getSpriteCache: () => any;
  dispose: () => void;
}

export interface HexagonalTiledMapRenderer {
  setView: ((arg0: any) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void);
  render: (arg0?: number[]) => void;
  renderObjects: (arg0: any) => void;
  renderObject: (arg0: any) => void;
  renderTileLayer: (arg0: any) => void;
  renderImageLayer: (arg0: any) => void;
  getMap: () => any;
  setMap: (arg0: any | null) => void;
  getUnitScale: () => number;
  getBatch: () => any;
  getViewBounds: () => any;
  renderMapLayer: (arg0: any) => void;
  beginRender: () => void;
  endRender: () => void;
  dispose: () => void;
  getHexSideLength: () => number;
  setHexSideLength: (arg0: number) => void;
  isStaggerAxisX: () => boolean;
  setStaggerAxisX: (arg0: boolean) => void;
  isStaggerIndexEven: () => boolean;
  setStaggerIndexEven: (arg0: boolean) => void;
}

export type BatchRendererClass<T> = {
  new (arg0: any, arg1?: number): T;
  new (arg0: any, arg1: any): T;
  new (arg0: any, arg1: number, arg2: any): T;
};

export interface IsometricStaggeredTiledMapRenderer {
  setView: ((arg0: any) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void);
  render: (arg0?: number[]) => void;
  renderObjects: (arg0: any) => void;
  renderObject: (arg0: any) => void;
  renderTileLayer: (arg0: any) => void;
  renderImageLayer: (arg0: any) => void;
  getMap: () => any;
  setMap: (arg0: any | null) => void;
  getUnitScale: () => number;
  getBatch: () => any;
  getViewBounds: () => any;
  renderMapLayer: (arg0: any) => void;
  beginRender: () => void;
  endRender: () => void;
  dispose: () => void;
}

export interface IsometricTiledMapRenderer {
  setView: ((arg0: any) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void);
  render: (arg0?: number[]) => void;
  renderObjects: (arg0: any) => void;
  renderObject: (arg0: any) => void;
  renderTileLayer: (arg0: any) => void;
  renderImageLayer: (arg0: any) => void;
  getMap: () => any;
  setMap: (arg0: any | null) => void;
  getUnitScale: () => number;
  getBatch: () => any;
  getViewBounds: () => any;
  renderMapLayer: (arg0: any) => void;
  beginRender: () => void;
  endRender: () => void;
  dispose: () => void;
}

export interface OrthogonalTiledMapRenderer {
  setView: ((arg0: any) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void);
  render: (arg0?: number[]) => void;
  renderObjects: (arg0: any) => void;
  renderObject: (arg0: any) => void;
  renderTileLayer: (arg0: any) => void;
  renderImageLayer: (arg0: any) => void;
  getMap: () => any;
  setMap: (arg0: any | null) => void;
  getUnitScale: () => number;
  getBatch: () => any;
  getViewBounds: () => any;
  renderMapLayer: (arg0: any) => void;
  beginRender: () => void;
  endRender: () => void;
  dispose: () => void;
}

export interface BatchTiledMapRenderer {
  setView: ((arg0: any) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void);
  render: (arg0?: number[]) => void;
  renderObjects: (arg0: any) => void;
  renderObject: (arg0: any) => void;
  renderTileLayer: (arg0: any) => void;
  renderImageLayer: (arg0: any) => void;
  getMap: () => any;
  setMap: (arg0: any | null) => void;
  getUnitScale: () => number;
  getBatch: () => any;
  getViewBounds: () => any;
  renderMapLayer: (arg0: any) => void;
  beginRender: () => void;
  endRender: () => void;
  dispose: () => void;
}

export interface MapRenderer {
  setView: ((arg0: any) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void);
  render: (arg0?: number[]) => void;
}

export interface TiledMapRenderer {
  setView: ((arg0: any) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void);
  render: (arg0?: number[]) => void;
  renderObjects: (arg0: any) => void;
  renderObject: (arg0: any) => void;
  renderTileLayer: (arg0: any) => void;
  renderImageLayer: (arg0: any) => void;
}

export declare const OrthoCachedTiledMapRenderer: {
  new (arg0: any, arg1?: number, arg2?: number): OrthoCachedTiledMapRenderer;
};
export declare const HexagonalTiledMapRenderer: BatchRendererClass<HexagonalTiledMapRenderer>;
export declare const IsometricStaggeredTiledMapRenderer: BatchRendererClass<IsometricStaggeredTiledMapRenderer>;
export declare const IsometricTiledMapRenderer: BatchRendererClass<IsometricTiledMapRenderer>;
export declare const OrthogonalTiledMapRenderer: BatchRendererClass<OrthogonalTiledMapRenderer>;
export declare const BatchTiledMapRenderer: BatchRendererClass<BatchTiledMapRenderer>;
export declare const TiledMapRenderer: {};
export declare const MapRenderer: {};
