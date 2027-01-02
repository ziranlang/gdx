#include <stdio.h>
#include "long_value.h"
#include "type_registry.h"
#include "value.h"

static zx_value services, frame_type;

#include "frame_buffer.h"
#include "screen_utils.h"
#include "shadow_light.h"

#define PROVIDER_NAME "com.badlogic.gdx.graphics.g3d.utils.TextureProvider"

/* How a model loader gets the textures that a model names. */
static zx_value provider_load(zx_value self, zx_value args) {
  zx_value name = u_at(args, 0), manager = u_get(self, "assetManager");
  zx_value kind = zxv_import("./game.c", "Texture");
  if (!u_is_undefined(manager)) {
    return zxv_method2(manager, "get", name, kind);
  }
  zx_value file = zxv_method1(u_get(services, "files"), "internal", name);
  zx_value texture = zxv_call2(kind, file, u_get(self, "_mips"));
  zxv_method2(texture, "setFilter", u_get(self, "_min"), u_get(self, "_mag"));
  zxv_method2(texture, "setWrap", u_get(self, "_u"), u_get(self, "_v"));
  return texture;
}

static zx_value provider_new(zx_value assets, zx_value args) {
  zx_value self = zxv_object();
  if (zxv_truth(assets)) {
    u_set(self, "assetManager", u_at(args, 0));
  } else {
    int given = gdx_count(args) > 0;
    zx_value linear = u_get(zxv_import("./contracts.c", "TextureFilter"), "Linear"),
             repeat = u_get(zxv_import("./contracts.c", "TextureWrap"), "Repeat");
    u_set(self, "_min", given ? u_at(args, 0) : linear);
    u_set(self, "_mag", given ? u_at(args, 1) : linear);
    u_set(self, "_u", given ? u_at(args, 2) : repeat);
    u_set(self, "_v", given ? u_at(args, 3) : repeat);
    u_set(self, "_mips", given ? u_at(args, 4) : zxv_boolean(0));
  }
  zx_value methods;
  if (gdx_class(self, "provider", 0, &methods)) {
    gdx_share_self(methods, "load", provider_load);
    gdx_implement(methods, PROVIDER_NAME);
  }

  return gdx_identify(self, zxv_truth(assets) ? PROVIDER_NAME ".AssetTextureProvider"
                                              : PROVIDER_NAME ".FileTextureProvider");
}

/* Drawing to textures instead of the screen, and reading the screen back. */
static void zx_module_init(void) {
  zxv_type_source("import type { GdxArray } from \"./collections.c\";\n"
                  "import type { Format, TextureFilter, TextureWrap, CubemapSide, "
                  "TextureRegion } from \"./contracts.c\";\n"
                  "import type { GLTexture, Texture, Application } from \"./game.c\";\n"
                  "import type { Pixmap } from \"./pixmaps.c\";\n"
                  "import type { Cubemap } from \"./textures.c\";\n"
                  "import type { TextureDescriptor } from \"./records.c\";\n"
                  "import type { Matrix4 } from \"./math.c\";\n"
                  "import type { Camera, DirectionalLight, Vector3 } from "
                  "\"./vector3.c\";\n"
                  "interface FrameTextureSpec { internalFormat: number; format: "
                  "number; type: number; isFloat: boolean; isGpuOnly: boolean; "
                  "isDepth: boolean; isStencil: boolean; }\n"
                  "interface FrameRenderSpec { internalFormat: number; }\n"
                  "interface TextBuilder { append(text: any): any; }\n"
                  "/** Lists what a frame buffer draws into. Every add method gives "
                  "the builder back. */\n"
                  "export interface GLFrameBufferBuilder<U = any> { width: number; "
                  "height: number; samples: number; textureAttachmentSpecs: "
                  "GdxArray<FrameTextureSpec>; colorRenderBufferSpecs: "
                  "GdxArray<FrameRenderSpec>; stencilRenderBufferSpec: "
                  "FrameRenderSpec; depthRenderBufferSpec: FrameRenderSpec; "
                  "packedStencilDepthRenderBufferSpec: FrameRenderSpec; "
                  "hasStencilRenderBuffer: boolean; hasDepthRenderBuffer: boolean; "
                  "hasPackedStencilDepthRenderBuffer: boolean; "
                  "addColorTextureAttachment(internalFormat: number, format: number, "
                  "type: number): GLFrameBufferBuilder<U>; "
                  "addBasicColorTextureAttachment(format: Format): "
                  "GLFrameBufferBuilder<U>; addFloatAttachment(internalFormat: "
                  "number, format: number, type: number, gpuOnly: boolean): "
                  "GLFrameBufferBuilder<U>; "
                  "addDepthTextureAttachment(internalFormat: number, type: number): "
                  "GLFrameBufferBuilder<U>; "
                  "addStencilTextureAttachment(internalFormat: number, type: "
                  "number): GLFrameBufferBuilder<U>; "
                  "addDepthRenderBuffer(internalFormat: number): "
                  "GLFrameBufferBuilder<U>; addColorRenderBuffer(internalFormat: "
                  "number): GLFrameBufferBuilder<U>; "
                  "addStencilRenderBuffer(internalFormat: number): "
                  "GLFrameBufferBuilder<U>; "
                  "addStencilDepthPackedRenderBuffer(internalFormat: number): "
                  "GLFrameBufferBuilder<U>; addBasicDepthRenderBuffer(): "
                  "GLFrameBufferBuilder<U>; addBasicStencilRenderBuffer(): "
                  "GLFrameBufferBuilder<U>; "
                  "addBasicStencilDepthPackedRenderBuffer(): "
                  "GLFrameBufferBuilder<U>; build(): U; }\n"
                  "export declare const GLFrameBufferBuilder: object;\n"
                  "export interface GLFrameBuffer<T = any> { "
                  "getColorBufferTexture(): T; getTextureAttachments(): GdxArray<T>; "
                  "dispose(): void; bind(): void; begin(): void; end(): void; end(x: "
                  "number, y: number, width: number, height: number): void; "
                  "transfer(destination: GLFrameBuffer<T>, copyBits?: number): void; "
                  "getFramebufferHandle(): number; getDepthBufferHandle(): number; "
                  "getColorBufferHandle(index: number): number; "
                  "getStencilBufferHandle(): number; getHeight(): number; "
                  "getWidth(): number; }\n"
                  "export declare const GLFrameBuffer: { unbind(): void; "
                  "invalidateAllFrameBuffers(app: Application): void; "
                  "clearAllFrameBuffers(app: Application): void; getManagedStatus(): "
                  "string; getManagedStatus(builder: TextBuilder): TextBuilder; };\n"
                  "export interface FrameBuffer extends GLFrameBuffer<Texture> {}\n"
                  "/** Draw between begin and end, then use getColorBufferTexture as "
                  "an image. */\n"
                  "export declare const FrameBuffer: { new(format: Format, width: "
                  "number, height: number, hasDepth: boolean, hasStencil?: boolean): "
                  "FrameBuffer; unbind(): void; };\n"
                  "export interface FloatFrameBuffer extends FrameBuffer {}\n"
                  "export declare const FloatFrameBuffer: { new(width: number, "
                  "height: number, hasDepth: boolean): FloatFrameBuffer; };\n"
                  "export interface FrameBufferCubemap extends "
                  "GLFrameBuffer<Cubemap> { nextSide(): boolean; getSide(): "
                  "CubemapSide; }\n"
                  "/** After begin, draw once for every nextSide that gives true. */\n"
                  "export declare const FrameBufferCubemap: { new(format: Format, "
                  "width: number, height: number, hasDepth: boolean, hasStencil?: "
                  "boolean): FrameBufferCubemap; };\n"
                  "export interface FrameBufferBuilder extends "
                  "GLFrameBufferBuilder<FrameBuffer> {}\n"
                  "export declare const FrameBufferBuilder: { new(width: number, "
                  "height: number, samples?: number): FrameBufferBuilder; };\n"
                  "export interface FloatFrameBufferBuilder extends "
                  "GLFrameBufferBuilder<FloatFrameBuffer> {}\n"
                  "export declare const FloatFrameBufferBuilder: { new(width: "
                  "number, height: number, samples?: number): "
                  "FloatFrameBufferBuilder; };\n"
                  "export interface FrameBufferCubemapBuilder extends "
                  "GLFrameBufferBuilder<FrameBufferCubemap> {}\n"
                  "export declare const FrameBufferCubemapBuilder: { new(width: "
                  "number, height: number, samples?: number): "
                  "FrameBufferCubemapBuilder; };\n"
                  "interface ScreenColor { readonly r: number; readonly g: number; "
                  "readonly b: number; readonly a: number; }\n"
                  "export interface ScreenUtils {}\n"
                  "export declare const ScreenUtils: { new(): ScreenUtils; "
                  "clear(color: ScreenColor, clearDepth?: boolean): void; clear(r: "
                  "number, g: number, b: number, a: number, clearDepth?: boolean, "
                  "applyAntialiasing?: boolean): void; getFrameBufferTexture(): "
                  "TextureRegion; getFrameBufferTexture(x: number, y: number, width: "
                  "number, height: number): TextureRegion; getFrameBufferPixmap(x: "
                  "number, y: number, width: number, height: number): Pixmap; "
                  "getFrameBufferPixels(flipY: boolean): number[]; "
                  "getFrameBufferPixels(x: number, y: number, width: number, height: "
                  "number, flipY: boolean): number[]; };\n"
                  "export interface TextureProvider { load(fileName: string): "
                  "Texture; }\n"
                  "export declare const TextureProvider: object;\n"
                  "export interface FileTextureProvider extends TextureProvider {}\n"
                  "export declare const FileTextureProvider: { new(): "
                  "FileTextureProvider; new(minFilter: TextureFilter, magFilter: "
                  "TextureFilter, uWrap: TextureWrap, vWrap: TextureWrap, "
                  "useMipMaps: boolean): FileTextureProvider; };\n"
                  "export interface AssetTextureProvider extends TextureProvider { "
                  "readonly assetManager: any; }\n"
                  "export declare const AssetTextureProvider: { new(assetManager: "
                  "any): AssetTextureProvider; };\n"
                  "/** What a shader needs to draw shadows. */\n"
                  "export interface ShadowMap { getProjViewTrans(): Matrix4; "
                  "getDepthMap(): TextureDescriptor; }\n"
                  "export declare const ShadowMap: object;\n"
                  "/** Between begin and end, draw the things that cast shadows. */\n"
                  "export interface DirectionalShadowLight extends DirectionalLight, "
                  "ShadowMap { update(camera: Camera): void; update(center: Vector3, "
                  "forward: Vector3): void; begin(): void; begin(camera: Camera): "
                  "void; begin(center: Vector3, forward: Vector3): void; end(): void; "
                  "getFrameBuffer(): FrameBuffer; getCamera(): Camera; dispose(): "
                  "void; }\n"
                  "export declare const DirectionalShadowLight: { new(shadowMapWidth: "
                  "number, shadowMapHeight: number, shadowViewportWidth: number, "
                  "shadowViewportHeight: number, shadowNear: number, shadowFar: "
                  "number): DirectionalShadowLight; };\n");
  services = zxv_import("./services.c", "services");
  frame_groups = zxv_array();
  int nested = GDX_MEMBER | GDX_STATIC;
  zxv_export(
      "GLFrameBufferBuilder",
      gdx_register(zxv_object(), FRAME_NAME ".GLFrameBufferBuilder", nested, NULL));
  zxv_export("FrameBufferBuilder", builder_class(FRAME_PLAIN));
  zxv_export("FloatFrameBufferBuilder", builder_class(FRAME_FLOAT));
  zxv_export("FrameBufferCubemapBuilder", builder_class(FRAME_CUBE));
  zxv_export("GLFrameBuffer",
             gdx_register(frame_class(FRAME_PLAIN), FRAME_NAME, 0, NULL));
  frame_type =
      gdx_register(frame_class(FRAME_PLAIN), frame_names[FRAME_PLAIN], 0, FRAME_NAME);
  zxv_export("FrameBuffer", frame_type);
  zxv_export("ShadowMap", gdx_register(zxv_object(), ENVIRONMENT "ShadowMap", 0, NULL));
  zxv_export("DirectionalShadowLight",
             gdx_register(zxv_bind(shadow_new, zxv_null()),
                          ENVIRONMENT "DirectionalShadowLight", 0,
                          ENVIRONMENT "DirectionalLight"));
  zxv_export("FloatFrameBuffer",
             gdx_register(frame_class(FRAME_FLOAT), frame_names[FRAME_FLOAT], 0,
                          frame_names[FRAME_PLAIN]));
  zxv_export(
      "FrameBufferCubemap",
      gdx_register(frame_class(FRAME_CUBE), frame_names[FRAME_CUBE], 0, FRAME_NAME));
  zxv_export("ScreenUtils", screen_type());
  zxv_export("TextureProvider", gdx_register(zxv_object(), PROVIDER_NAME, 0, NULL));
  zxv_export("FileTextureProvider",
             gdx_register(zxv_bind(provider_new, zxv_boolean(0)),
                          PROVIDER_NAME ".FileTextureProvider",
                          nested | GDX_DEFAULT_CTOR, PROVIDER_NAME));
  zxv_export("AssetTextureProvider",
             gdx_register(zxv_bind(provider_new, zxv_boolean(1)),
                          PROVIDER_NAME ".AssetTextureProvider", nested,
                          PROVIDER_NAME));
}
