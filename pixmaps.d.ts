// Generated from the ZX01 image descriptor table.
export interface GLVersion {
  getType: () => GLVersionType;
  getMajorVersion: () => number;
  getMinorVersion: () => number;
  getReleaseVersion: () => number;
  getVersionString: () => string | null;
  getVendorString: () => string | null;
  getRendererString: () => string | null;
  isVersionEqualToOrHigher: (arg0: number, arg1: number) => boolean;
  getDebugVersionString: () => string;
}

export interface GLVersionType {
  name: () => string;
  ordinal: () => number;
  toString: () => string;
  equals: (arg0: any) => boolean;
  compareTo: (arg0: GLVersionType) => number;
}

export interface CustomTexture3DData {
  isPrepared: () => boolean;
  prepare: () => void;
  getWidth: () => number;
  getHeight: () => number;
  getDepth: () => number;
  getInternalFormat: () => number;
  getGLType: () => number;
  useMipMaps: () => boolean;
  consume3DData: () => void;
  isManaged: () => boolean;
  getGLFormat: () => number;
  getMipMapLevel: () => number;
  getPixels: () => any;
}

export interface FileTextureArrayData {
  isPrepared: () => boolean;
  prepare: () => void;
  consumeTextureArrayData: () => void;
  getWidth: () => number;
  getHeight: () => number;
  getDepth: () => number;
  isManaged: () => boolean;
  getInternalFormat: () => number;
  getGLType: () => number;
}

export interface TextureData {
  isPrepared: () => boolean;
  prepare: () => void;
  consumePixmap: () => Pixmap;
  disposePixmap: () => boolean;
  consumeCustomData: (arg0: number) => void;
  getWidth: () => number;
  getHeight: () => number;
  getFormat: () => any;
  useMipMaps: () => boolean;
  isManaged: () => boolean;
  getType: () => any;
}

export interface Pixmap {
  setBlending: (arg0: any) => void;
  setFilter: (arg0: any) => void;
  setColor: ((arg0: number | PixmapColor) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  fill: () => void;
  drawLine: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  drawRectangle: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  drawPixmap: ((arg0: Pixmap, arg1: number, arg2: number) => void) &
    ((
      arg0: Pixmap,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: Pixmap,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void);
  fillRectangle: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  drawCircle: (arg0: number, arg1: number, arg2: number) => void;
  fillCircle: (arg0: number, arg1: number, arg2: number) => void;
  fillTriangle: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  getPixel: (arg0: number, arg1: number) => number;
  getWidth: () => number;
  getHeight: () => number;
  dispose: () => void;
  isDisposed: () => boolean;
  drawPixel: (arg0: number, arg1: number, arg2?: number) => void;
  getGLFormat: () => number;
  getGLInternalFormat: () => number;
  getGLType: () => number;
  getPixels: () => any;
  setPixels: (arg0: any) => void;
  getFormat: () => any;
  getBlending: () => any;
  getFilter: () => any;
}

export interface PixmapColor {
  r: number;
  g: number;
  b: number;
  a: number;
}

export interface ArrayFactory {}

export interface TextureArrayData {
  isPrepared: () => boolean;
  prepare: () => void;
  consumeTextureArrayData: () => void;
  getWidth: () => number;
  getHeight: () => number;
  getDepth: () => number;
  isManaged: () => boolean;
  getInternalFormat: () => number;
  getGLType: () => number;
}

export interface FacedCubemapData {
  isPrepared: () => boolean;
  prepare: () => void;
  consumeCubemapData: () => void;
  getWidth: () => number;
  getHeight: () => number;
  isManaged: () => boolean;
  load: (arg0: any, arg1: any | Pixmap | null) => void;
  isComplete: () => boolean;
  getTextureData: (arg0: any) => TextureData;
}

export interface KTXTextureData {
  isPrepared: () => boolean;
  prepare: () => void;
  consumePixmap: () => Pixmap;
  disposePixmap: () => boolean;
  consumeCustomData: (arg0: number) => void;
  getWidth: () => number;
  getHeight: () => number;
  getFormat: () => any;
  useMipMaps: () => boolean;
  isManaged: () => boolean;
  getType: () => any;
  consumeCubemapData: () => void;
  disposePreparedData: () => void;
  getNumberOfMipMapLevels: () => number;
  getNumberOfFaces: () => number;
  getGlInternalFormat: () => number;
  getData: (arg0: number, arg1: number) => any;
}

export interface ETC1Data {
  readonly width: number;
  readonly height: number;
  readonly compressedData: any;
  readonly dataOffset: number;
  hasPKMHeader: () => boolean;
  write: (arg0: any) => void;
  dispose: () => void;
  toString: () => string;
}

export interface ETC1TextureData {
  isPrepared: () => boolean;
  prepare: () => void;
  consumePixmap: () => Pixmap;
  disposePixmap: () => boolean;
  consumeCustomData: (arg0: number) => void;
  getWidth: () => number;
  getHeight: () => number;
  getFormat: () => any;
  useMipMaps: () => boolean;
  isManaged: () => boolean;
  getType: () => any;
}

export interface ETC1 {}

export interface MipMapTextureData {
  isPrepared: () => boolean;
  prepare: () => void;
  consumePixmap: () => Pixmap;
  disposePixmap: () => boolean;
  consumeCustomData: (arg0: number) => void;
  getWidth: () => number;
  getHeight: () => number;
  getFormat: () => any;
  useMipMaps: () => boolean;
  isManaged: () => boolean;
  getType: () => any;
}

export interface FloatTextureData {
  isPrepared: () => boolean;
  prepare: () => void;
  consumePixmap: () => Pixmap;
  disposePixmap: () => boolean;
  consumeCustomData: (arg0: number) => void;
  getWidth: () => number;
  getHeight: () => number;
  getFormat: () => any;
  useMipMaps: () => boolean;
  isManaged: () => boolean;
  getType: () => any;
  getBuffer: () => any;
}

export interface FileTextureData {
  isPrepared: () => boolean;
  prepare: () => void;
  consumePixmap: () => Pixmap;
  disposePixmap: () => boolean;
  consumeCustomData: (arg0: number) => void;
  getWidth: () => number;
  getHeight: () => number;
  getFormat: () => any;
  useMipMaps: () => boolean;
  isManaged: () => boolean;
  getType: () => any;
  getFileHandle: () => any;
  toString: () => string;
}

export interface PixmapTextureData {
  isPrepared: () => boolean;
  prepare: () => void;
  consumePixmap: () => Pixmap;
  disposePixmap: () => boolean;
  consumeCustomData: (arg0: number) => void;
  getWidth: () => number;
  getHeight: () => number;
  getFormat: () => any;
  useMipMaps: () => boolean;
  isManaged: () => boolean;
  getType: () => any;
}

export interface SourceFactory {}

export interface PixmapIO {}

export interface PNG {
  setFlipY: (arg0: boolean) => void;
  setCompression: (arg0: number) => void;
  write: ((arg0: any, arg1: Pixmap) => void) &
    ((arg0: ByteOutput, arg1: Pixmap) => void);
  dispose: () => void;
}

export interface ByteOutput {
  write: (arg0: number[]) => void;
  flush: () => void;
}

export interface Gdx2DPixmap {
  dispose: () => void;
  clear: (arg0: number) => void;
  setPixel: (arg0: number, arg1: number, arg2: number) => void;
  getPixel: (arg0: number, arg1: number) => number;
  drawLine: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  drawRect: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  drawCircle: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  fillRect: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  fillCircle: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  fillTriangle: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number
  ) => void;
  drawPixmap: ((
    arg0: Gdx2DPixmap,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number
  ) => void) &
    ((
      arg0: Gdx2DPixmap,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void);
  setBlend: (arg0: number) => void;
  setScale: (arg0: number) => void;
  getPixels: () => any;
  getHeight: () => number;
  getWidth: () => number;
  getFormat: () => number;
  getGLInternalFormat: () => number;
  getGLFormat: () => number;
  getGLType: () => number;
  getFormatString: () => string;
}

export interface DownloadPixmapResponseListener {
  downloadComplete: (arg0: Pixmap) => void;
  downloadFailed: (arg0: any) => void;
}

export interface ByteInput {
  read: (arg0: number[]) => number;
}

export type MipMapGenerator = object;
export type Type = GLVersionType;

export interface CubemapData {
  isPrepared: () => boolean;
  prepare: () => void;
  consumeCubemapData: () => void;
  getWidth: () => number;
  getHeight: () => number;
  isManaged: () => boolean;
}

export interface Texture3DData {
  isPrepared: () => boolean;
  prepare: () => void;
  getWidth: () => number;
  getHeight: () => number;
  getDepth: () => number;
  getInternalFormat: () => number;
  getGLType: () => number;
  useMipMaps: () => boolean;
  consume3DData: () => void;
  isManaged: () => boolean;
}

export declare const GLVersion: {
  new (
    arg0: any | null,
    arg1: string | null,
    arg2: string | null,
    arg3: string | null
  ): GLVersion;
  readonly Type: {
    readonly OpenGL: GLVersionType;
    readonly GLES: GLVersionType;
    readonly WebGL: GLVersionType;
    readonly NONE: GLVersionType;
    values: () => GLVersionType[];
    valueOf: (arg0: string) => GLVersionType;
  };
};
export declare const Type: {
  readonly OpenGL: GLVersionType;
  readonly GLES: GLVersionType;
  readonly WebGL: GLVersionType;
  readonly NONE: GLVersionType;
  values: () => GLVersionType[];
  valueOf: (arg0: string) => GLVersionType;
};
export declare const CustomTexture3DData: {
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number
  ): CustomTexture3DData;
};
export declare const Texture3DData: object;
export declare const FileTextureArrayData: {
  new (arg0: any, arg1: boolean, arg2: any[]): FileTextureArrayData;
  new (arg0: any, arg1: boolean, arg2: TextureData[]): FileTextureArrayData;
};
export declare const ArrayFactory: {
  new (): ArrayFactory;
  loadFromFiles: ((arg0: any, arg1: boolean, ...arg2: any[]) => TextureArrayData) &
    ((arg0: any, arg1: boolean, arg2: any[]) => TextureArrayData);
};
export declare const TextureArrayData: {
  readonly Factory: {
    new (): ArrayFactory;
    loadFromFiles: ((arg0: any, arg1: boolean, ...arg2: any[]) => TextureArrayData) &
      ((arg0: any, arg1: boolean, arg2: any[]) => TextureArrayData);
  };
};
export declare const FacedCubemapData: {
  new (arg0: number, arg1: number, arg2: number, arg3: any): FacedCubemapData;
  new (
    arg0: Pixmap | null,
    arg1: Pixmap | null,
    arg2: Pixmap | null,
    arg3: Pixmap | null,
    arg4: Pixmap | null,
    arg5: Pixmap | null,
    arg6?: boolean
  ): FacedCubemapData;
  new (
    arg0: any,
    arg1: any,
    arg2: any,
    arg3: any,
    arg4: any,
    arg5: any,
    arg6?: boolean
  ): FacedCubemapData;
  new (
    arg0: TextureData | null,
    arg1: TextureData | null,
    arg2: TextureData | null,
    arg3: TextureData | null,
    arg4: TextureData | null,
    arg5: TextureData | null
  ): FacedCubemapData;
  new (): FacedCubemapData;
};
export declare const CubemapData: object;
export declare const KTXTextureData: {
  new (arg0: any | null, arg1: boolean): KTXTextureData;
};
export declare const ETC1TextureData: {
  new (arg0: any | ETC1Data, arg1?: boolean): ETC1TextureData;
};
export declare const ETC1: {
  new (): ETC1;
  PKM_HEADER_SIZE: number;
  ETC1_RGB8_OES: number;
  getCompressedDataSize: (arg0: number, arg1: number) => number;
  formatHeader: (arg0: any, arg1: number, arg2: number, arg3: number) => void;
  encodeImage: (arg0: Pixmap) => ETC1Data;
  encodeImagePKM: (arg0: Pixmap) => ETC1Data;
  decodeImage: (arg0: ETC1Data, arg1: any) => Pixmap;
  readonly ETC1Data: {
    new (arg0: number, arg1: number, arg2: any, arg3: number): ETC1Data;
    new (arg0: any): ETC1Data;
  };
};
export declare const ETC1Data: {
  new (arg0: number, arg1: number, arg2: any, arg3: number): ETC1Data;
  new (arg0: any): ETC1Data;
};
export declare const MipMapGenerator: {
  generateMipMap: ((arg0: Pixmap, arg1: number, arg2: number) => void) &
    ((arg0: number, arg1: Pixmap, arg2: number, arg3: number) => void);
  setUseHardwareMipMap: (arg0: boolean) => void;
};
export declare const MipMapTextureData: {
  new (...arg0: TextureData[]): MipMapTextureData;
  new (arg0: TextureData[]): MipMapTextureData;
};
export declare const FloatTextureData: {
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: boolean
  ): FloatTextureData;
};
export declare const FileTextureData: {
  new (
    arg0: any | null,
    arg1: Pixmap | null,
    arg2: any | null,
    arg3: boolean
  ): FileTextureData;
};
export declare const PixmapTextureData: {
  new (
    arg0: Pixmap,
    arg1: any | null,
    arg2: boolean,
    arg3: boolean,
    arg4?: boolean
  ): PixmapTextureData;
};
export declare const SourceFactory: {
  new (): SourceFactory;
  loadFromFile: ((arg0: any | null, arg1: boolean) => TextureData) &
    ((arg0: any | null, arg1: any | null, arg2: boolean) => TextureData);
};
export declare const TextureData: {
  readonly Factory: {
    new (): SourceFactory;
    loadFromFile: ((arg0: any | null, arg1: boolean) => TextureData) &
      ((arg0: any | null, arg1: any | null, arg2: boolean) => TextureData);
  };
};
export declare const PixmapIO: {
  new (): PixmapIO;
  readCIM: (arg0: any) => Pixmap;
  writeCIM: (arg0: any, arg1: Pixmap) => void;
  writePNG: (arg0: any, arg1: Pixmap, arg2?: number, arg3?: boolean) => void;
  readonly PNG: { new (arg0?: number): PNG };
};
export declare const PNG: { new (arg0?: number): PNG };
export declare const DownloadPixmapResponseListener: object;
export declare const Pixmap: {
  new (arg0: number, arg1: number, arg2: any): Pixmap;
  new (arg0: number[], arg1: number, arg2: number): Pixmap;
  new (arg0: any, arg1: number, arg2: number): Pixmap;
  new (arg0: any): Pixmap;
  new (arg0: Gdx2DPixmap): Pixmap;
  createFromFrameBuffer: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => Pixmap;
  downloadFromUrl: (arg0: string, arg1: DownloadPixmapResponseListener) => void;
};
export declare const Gdx2DPixmap: {
  new (arg0: number, arg1: number, arg2: number): Gdx2DPixmap;
  new (arg0: number[], arg1: number, arg2: number, arg3: number): Gdx2DPixmap;
  new (arg0: any, arg1: number, arg2: number, arg3: number): Gdx2DPixmap;
  new (arg0: ByteInput, arg1: number): Gdx2DPixmap;
  new (arg0: any, arg1: number[]): Gdx2DPixmap;
  newPixmap: ((arg0: number, arg1: number, arg2: number) => Gdx2DPixmap) &
    ((arg0: ByteInput, arg1: number) => Gdx2DPixmap);
  getFailureReason: () => string | null;
  toGlFormat: (arg0: number) => number;
  toGlType: (arg0: number) => number;
  readonly GDX2D_FORMAT_ALPHA: number;
  readonly GDX2D_FORMAT_LUMINANCE_ALPHA: number;
  readonly GDX2D_FORMAT_RGB888: number;
  readonly GDX2D_FORMAT_RGBA8888: number;
  readonly GDX2D_FORMAT_RGB565: number;
  readonly GDX2D_FORMAT_RGBA4444: number;
  readonly GDX2D_SCALE_NEAREST: number;
  readonly GDX2D_SCALE_LINEAR: number;
  readonly GDX2D_BLEND_NONE: number;
  readonly GDX2D_BLEND_SRC_OVER: number;
};
