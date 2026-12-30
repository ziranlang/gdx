// Generated from the ZX01 image descriptor table.
export interface PixmapPackerIO {
  save: (arg0: any, arg1: PixmapPacker, arg2?: any) => void;
}

export interface PixmapPacker {
  sort: (arg0: any) => void;
  pack: ((arg0: any) => PixmapPackerRectangle) &
    ((arg0: string | null, arg1: any) => PixmapPackerRectangle);
  getPages: () => any;
  getRect: (arg0: string) => PixmapPackerRectangle;
  getPage: (arg0: string) => Page;
  getPageIndex: (arg0: string) => number;
  dispose: () => void;
  generateTextureAtlas: (arg0: any, arg1: any, arg2: boolean) => any;
  updateTextureAtlas: (
    arg0: any,
    arg1: any,
    arg2: any,
    arg3: boolean,
    arg4?: boolean
  ) => void;
  updateTextureRegions: (arg0: any, arg1: any, arg2: any, arg3: boolean) => void;
  updatePageTextures: (arg0: any, arg1: any, arg2: boolean) => void;
  getPageWidth: () => number;
  setPageWidth: (arg0: number) => void;
  getPageHeight: () => number;
  setPageHeight: (arg0: number) => void;
  getPageFormat: () => any;
  setPageFormat: (arg0: any) => void;
  getPadding: () => number;
  setPadding: (arg0: number) => void;
  getDuplicateBorder: () => boolean;
  setDuplicateBorder: (arg0: boolean) => void;
  getPackToTexture: () => boolean;
  setPackToTexture: (arg0: boolean) => void;
  getTransparentColor: () => any;
  setTransparentColor: (arg0: any) => void;
}

export interface PixmapPackerRectangle {
  page: Page;
  splits: number[];
  pads: number[];
  offsetX: number;
  offsetY: number;
  originalWidth: number;
  originalHeight: number;
  bounds: any;
  getX: () => number;
  getY: () => number;
  getWidth: () => number;
  getHeight: () => number;
}

export interface Page {
  getPixmap: () => any;
  getRects: () => any;
  getTexture: () => any;
  updateTexture: (arg0: any, arg1: any, arg2: boolean) => boolean;
}

export interface SkylineStrategy {
  sort: (arg0: any) => void;
  pack: (arg0: PixmapPacker, arg1: string | null, arg2: any) => Page;
}

export interface GuillotineStrategy {
  sort: (arg0: any) => void;
  pack: (arg0: PixmapPacker, arg1: string | null, arg2: any) => Page;
}

export interface PackStrategy {
  sort: (arg0: any) => void;
  pack: (arg0: PixmapPacker, arg1: string | null, arg2: any) => Page;
}

export declare const PixmapPackerIO: { new (): PixmapPackerIO };
export declare const SkylineStrategy: { new (): SkylineStrategy };
export declare const GuillotineStrategy: { new (): GuillotineStrategy };
export declare const PackStrategy: object;
export declare const PixmapPackerRectangle: object;
export declare const Page: { new (arg0: PixmapPacker): Page };
export declare const PixmapPacker: {
  new (
    arg0: number,
    arg1: number,
    arg2: any,
    arg3: number,
    arg4: boolean
  ): PixmapPacker;
  new (
    arg0: number,
    arg1: number,
    arg2: any,
    arg3: number,
    arg4: boolean,
    arg5: PackStrategy
  ): PixmapPacker;
  new (
    arg0: number,
    arg1: number,
    arg2: any,
    arg3: number,
    arg4: boolean,
    arg5: boolean,
    arg6: boolean,
    arg7: PackStrategy
  ): PixmapPacker;
};
