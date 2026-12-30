// Generated from the ZX01 image descriptor table.
export interface AssetTextureProvider {
  load: (arg0: string) => any;
  readonly assetManager: any;
}

export interface FileTextureProvider {
  load: (arg0: string) => any;
}

export interface ScreenUtils {}

export interface ScreenColor {
  readonly r: number;
  readonly g: number;
  readonly b: number;
  readonly a: number;
}

export type FrameBufferCubemap = GLFrameBuffer<any> & {
  nextSide: () => boolean;
  getSide: () => any;
};
export type GLFrameBuffer<T = any> = {
  getColorBufferTexture: () => T;
  getTextureAttachments: () => any;
  dispose: () => void;
  bind: () => void;
  begin: () => void;
  end: (() => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  transfer: (arg0: GLFrameBuffer<T>, arg1?: number) => void;
  getFramebufferHandle: () => number;
  getDepthBufferHandle: () => number;
  getColorBufferHandle: (arg0: number) => number;
  getStencilBufferHandle: () => number;
  getHeight: () => number;
  getWidth: () => number;
};
export type FloatFrameBuffer = FrameBuffer & {};
export type FrameBuffer = GLFrameBuffer<any> & {};
export type DirectionalShadowLight = any & {
  getProjViewTrans: () => any;
  getDepthMap: () => any;
  update: ((arg0: any) => void) & ((arg0: any, arg1: any) => void);
  begin: (() => void) & ((arg0: any) => void) & ((arg0: any, arg1: any) => void);
  end: () => void;
  getFrameBuffer: () => FrameBuffer;
  getCamera: () => any;
  dispose: () => void;
};

export interface TextBuilder {
  append: (arg0: any) => any;
}

export type FrameBufferCubemapBuilder = GLFrameBufferBuilder<FrameBufferCubemap> & {};
export type GLFrameBufferBuilder<U = any> = {
  width: number;
  height: number;
  samples: number;
  textureAttachmentSpecs: any;
  colorRenderBufferSpecs: any;
  stencilRenderBufferSpec: FrameRenderSpec;
  depthRenderBufferSpec: FrameRenderSpec;
  packedStencilDepthRenderBufferSpec: FrameRenderSpec;
  hasStencilRenderBuffer: boolean;
  hasDepthRenderBuffer: boolean;
  hasPackedStencilDepthRenderBuffer: boolean;
  addColorTextureAttachment: (
    arg0: number,
    arg1: number,
    arg2: number
  ) => GLFrameBufferBuilder<U>;
  addBasicColorTextureAttachment: (arg0: any) => GLFrameBufferBuilder<U>;
  addFloatAttachment: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean
  ) => GLFrameBufferBuilder<U>;
  addDepthTextureAttachment: (arg0: number, arg1: number) => GLFrameBufferBuilder<U>;
  addStencilTextureAttachment: (arg0: number, arg1: number) => GLFrameBufferBuilder<U>;
  addDepthRenderBuffer: (arg0: number) => GLFrameBufferBuilder<U>;
  addColorRenderBuffer: (arg0: number) => GLFrameBufferBuilder<U>;
  addStencilRenderBuffer: (arg0: number) => GLFrameBufferBuilder<U>;
  addStencilDepthPackedRenderBuffer: (arg0: number) => GLFrameBufferBuilder<U>;
  addBasicDepthRenderBuffer: () => GLFrameBufferBuilder<U>;
  addBasicStencilRenderBuffer: () => GLFrameBufferBuilder<U>;
  addBasicStencilDepthPackedRenderBuffer: () => GLFrameBufferBuilder<U>;
  build: () => U;
};

export interface FrameRenderSpec {
  internalFormat: number;
}

export type FloatFrameBufferBuilder = GLFrameBufferBuilder<FloatFrameBuffer> & {};
export type FrameBufferBuilder = GLFrameBufferBuilder<FrameBuffer> & {};

export interface FrameTextureSpec {
  internalFormat: number;
  format: number;
  type: number;
  isFloat: boolean;
  isGpuOnly: boolean;
  isDepth: boolean;
  isStencil: boolean;
}

export interface TextureProvider {
  load: (arg0: string) => any;
}

export interface ShadowMap {
  getProjViewTrans: () => any;
  getDepthMap: () => any;
}

export declare const AssetTextureProvider: { new (arg0: any): AssetTextureProvider };
export declare const FileTextureProvider: {
  new (): FileTextureProvider;
  new (arg0: any, arg1: any, arg2: any, arg3: any, arg4: boolean): FileTextureProvider;
};
export declare const TextureProvider: object;
export declare const ScreenUtils: {
  new (): ScreenUtils;
  clear: ((arg0: ScreenColor, arg1?: boolean) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4?: boolean,
      arg5?: boolean
    ) => void);
  getFrameBufferTexture: (() => any) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => any);
  getFrameBufferPixmap: (arg0: number, arg1: number, arg2: number, arg3: number) => any;
  getFrameBufferPixels: ((arg0: boolean) => number[]) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: boolean
    ) => number[]);
};
export declare const FrameBufferCubemap: {
  new (
    arg0: any,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4?: boolean
  ): FrameBufferCubemap;
};
export declare const FloatFrameBuffer: {
  new (arg0: number, arg1: number, arg2: boolean): FloatFrameBuffer;
};
export declare const DirectionalShadowLight: {
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ): DirectionalShadowLight;
};
export declare const ShadowMap: object;
export declare const FrameBuffer: {
  new (
    arg0: any,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4?: boolean
  ): FrameBuffer;
  unbind: () => void;
};
export declare const GLFrameBuffer: {
  unbind: () => void;
  invalidateAllFrameBuffers: (arg0: any) => void;
  clearAllFrameBuffers: (arg0: any) => void;
  getManagedStatus: (() => string) & ((arg0: TextBuilder) => TextBuilder);
};
export declare const FrameBufferCubemapBuilder: {
  new (arg0: number, arg1: number, arg2?: number): FrameBufferCubemapBuilder;
};
export declare const FloatFrameBufferBuilder: {
  new (arg0: number, arg1: number, arg2?: number): FloatFrameBufferBuilder;
};
export declare const FrameBufferBuilder: {
  new (arg0: number, arg1: number, arg2?: number): FrameBufferBuilder;
};
export declare const GLFrameBufferBuilder: object;
