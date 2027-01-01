#include "long_value.h"
#include "type_registry.h"
#include "value.h"
#include "particle_batches.h"
#define JSON_SERIAL "com.badlogic.gdx.utils.Json.Serializable"
#include "particle_resources.h"
#include "particle_effect_loader.h"

static void zx_module_init(void) {
  zxv_type_source(
      "export type Inputs = object;\n"
      "export type Setters = object;\n"

      "import type { Renderable, Uniform, BlendingAttribute, DepthTestAttribute } from "
      "\"./records.c\";\n"
      "import type { ShaderProgram, AlignMode, ParticleType, OutputType } from "
      "\"./contracts.c\";\n"
      "import type { BaseShader } from \"./rendering.c\";\n"
      "import type { Texture } from \"./game.c\";\n"
      "import type { OnLoaded } from \"./assets.c\";\n"
      "import type { AssetDescriptor, AsynchronousAssetLoader } from \"./assets.c\";\n"
      "import type { Array as GdxArray } from \"./collections.c\";\n"
      "import type { ParticleBatch, ParticleSorter } from \"./particles3d.c\";\n"
      "export interface Config { vertexShader: string | null; fragmentShader: string | "
      "null; ignoreUnimplemented: boolean; defaultCullFace: number; defaultDepthFunc: "
      "number; align: AlignMode; type: ParticleType; }\n"
      "export declare const Config: { new(align?: AlignMode | ParticleType, type?: "
      "ParticleType): Config; new(vertexShader: string | null, fragmentShader: string "
      "| null): Config; };\n"
      "export interface ParticleInputs { readonly cameraRight: Uniform; readonly "
      "cameraInvDirection: Uniform; readonly screenWidth: Uniform; readonly "
      "regionSize: Uniform; }\n"
      "export declare const Inputs: ParticleInputs & { new(): object };\n"
      "export interface ParticleSetter { isGlobal(shader: any, id: number): boolean; "
      "set(shader: any, id: number, renderable: any, attributes: any): void; }\n"
      "export interface ParticleSetters { readonly cameraRight: ParticleSetter; "
      "readonly cameraUp: ParticleSetter; readonly cameraInvDirection: ParticleSetter; "
      "readonly cameraPosition: ParticleSetter; readonly screenWidth: ParticleSetter; "
      "readonly worldViewTrans: ParticleSetter; }\n"
      "export declare const Setters: ParticleSetters & { new(): object };\n"
      "/** Draws the particles of a batch. */\n"
      "export interface ParticleShader extends BaseShader { readonly config: Config; "
      "init(): void; init(program: ShaderProgram, renderable: Renderable | null): "
      "void; canRender(renderable: Renderable): boolean; compareTo(other: "
      "any): number; equals(other: any): boolean; getDefaultCullFace(): number; "
      "setDefaultCullFace(face: number): void; getDefaultDepthFunc(): number; "
      "setDefaultDepthFunc(test: number): void; }\n"
      "export declare const ParticleShader: { new(renderable: Renderable, config?: "
      "Config): ParticleShader; new(renderable: Renderable, config: Config, prefix: "
      "string | ShaderProgram): ParticleShader; new(renderable: Renderable, config: "
      "Config, prefix: string, vertexShader: string, fragmentShader: string): "
      "ParticleShader; getDefaultVertexShader(): string; getDefaultFragmentShader(): "
      "string; createPrefix(renderable: Renderable | null, config: Config): string; "
      "readonly Config: typeof Config; readonly Inputs: typeof Inputs; readonly "
      "Setters: typeof Setters; };\n"
      "/** Assign allocParticlesData and flush to draw particles in another way. */\n"
      "export interface BufferedParticleBatch<T = any> extends ParticleBatch { "
      "ensureCapacity(capacity: number): void; resetCapacity(): void; "
      "setCamera(camera: any): void; getSorter(): ParticleSorter; setSorter(sorter: "
      "ParticleSorter): void; getBufferedCount(): number; allocParticlesData(capacity: "
      "number): void; flush(offsets: number[]): void; renderData: any; sorter: "
      "ParticleSorter; camera: any; }\n"
      "export declare const BufferedParticleBatch: { new<T = any>(type?: any): "
      "BufferedParticleBatch<T> };\n"
      "/** Draws particles as flat images that face the camera. */\n"
      "export interface BillboardParticleBatch extends BufferedParticleBatch { "
      "getAlignMode(): AlignMode; setAlignMode(mode: AlignMode): void; isUseGPU(): "
      "boolean; setUseGpu(use: boolean): void; setVertexData(): void; "
      "setTexture(texture: Texture | null): void; getTexture(): Texture; "
      "getBlendingAttribute(): BlendingAttribute; }\n"
      "export declare const BillboardParticleBatch: { new(capacity?: number): "
      "BillboardParticleBatch; new(mode: AlignMode, useGPU: boolean, capacity: number, "
      "blending?: BlendingAttribute | null, depthTest?: DepthTestAttribute | null): "
      "BillboardParticleBatch; readonly Config: { new(useGPU?: boolean, mode?: "
      "AlignMode): object }; };\n"
      "/** Draws each particle as one point. */\n"
      "export interface PointSpriteParticleBatch extends BufferedParticleBatch { "
      "setTexture(texture: Texture | null): void; getTexture(): Texture; "
      "getBlendingAttribute(): BlendingAttribute; }\n"
      "export declare const PointSpriteParticleBatch: { new(capacity?: number, "
      "config?: Config, blending?: BlendingAttribute | null, depthTest?: "
      "DepthTestAttribute | null): PointSpriteParticleBatch };\n"
      "/** A file that a saved effect uses. */\n"
      "export interface AssetData<T = any> { write(json: any): void; read(json: any, "
      "data: any): void; filename: string | null; type: any; }\n"
      "export declare const AssetData: { new<T = any>(filename?: string | null, type?: "
      "any): AssetData<T> };\n"
      "/** What one part of an effect stored. */\n"
      "export interface SaveData { write(json: any): void; read(json: any, data: any): "
      "void; saveAsset(filename: string, type: any): void; "
      "save(key: string | null, value: unknown): void; loadAsset(): any; load(key: "
      "string): any; }\n"
      "export declare const SaveData: { new(resources?: ResourceData): SaveData };\n"
      "export interface Configurable<T = any> { save(manager: any, resources: "
      "ResourceData): "
      "void; load(manager: any, resources: ResourceData): void; }\n"
      "export declare const Configurable: object;\n"
      "/** A saved particle effect, with the files that it uses. */\n"
      "export interface ResourceData<T = any> { write(json: any): void; read(json: "
      "any, data: any): void; resource: any; getAssetDescriptors(): "
      "GdxArray<AssetDescriptor>; getAssets(): GdxArray<AssetData>; "
      "createSaveData(key?: string): SaveData; getSaveData(key?: string): SaveData; }\n"
      "export declare const ResourceData: { new<T = any>(resource?: T): "
      "ResourceData<T>; readonly SaveData: typeof SaveData; readonly AssetData: typeof "
      "AssetData; readonly Configurable: typeof Configurable; };\n"
      "/** Loads effects through an AssetManager and saves them to files. */\n"
      "export interface ParticleEffectLoader extends AsynchronousAssetLoader { "
      "save(effect: any, "
      "parameter: ParticleEffectSaveParameter): void; }\n"
      "export declare const ParticleEffectLoader: { new(resolver: any): "
      "ParticleEffectLoader; readonly ParticleEffectLoadParameter: typeof "
      "ParticleEffectLoadParameter; readonly ParticleEffectSaveParameter: typeof "
      "ParticleEffectSaveParameter; };\n"
      "export interface ParticleEffectLoadParameter { loadedCallback: OnLoaded | null; "
      "}\n"
      "export declare const ParticleEffectLoadParameter: { new(batches: any): "
      "ParticleEffectLoadParameter };\n"
      "export interface ParticleEffectSaveParameter { loadedCallback: OnLoaded | null; "
      "}\n"
      "export declare const ParticleEffectSaveParameter: { new(file: any, manager: "
      "any, "
      "batches: any, outputType?: OutputType, prettyPrint?: boolean): "
      "ParticleEffectSaveParameter };\n"
      "");
  zx_value shader = particle_shader_class(), shared = zxv_object();
  u_set(shared, "shaders", shader);
  u_set(shared, "config", zxv_import("./particles3d.c", "Config"));
  zxv_export("ParticleShader", shader);
  zxv_export("Config", u_get(shader, "Config"));
  zxv_export("Inputs", u_get(shader, "Inputs"));
  zxv_export("Setters", u_get(shader, "Setters"));
  zxv_export("BufferedParticleBatch", batch_class(BATCH_BUFFERED, shared));
  zx_value billboard = batch_class(BATCH_BILLBOARD, shared);
  u_set(billboard, "Config", u_get(shared, "config"));
  zxv_export("BillboardParticleBatch", billboard);
  zxv_export("PointSpriteParticleBatch", batch_class(BATCH_POINT, shared));
  zx_value resources = resources_class();
  zxv_export("ResourceData", resources);
  zxv_export("SaveData", u_get(resources, "SaveData"));
  zxv_export("AssetData", u_get(resources, "AssetData"));
  zxv_export("Configurable", u_get(resources, "Configurable"));
  zx_value loader = effect_loader_class();
  zxv_export("ParticleEffectLoader", loader);
  zxv_export("ParticleEffectLoadParameter",
             u_get(loader, "ParticleEffectLoadParameter"));
  zxv_export("ParticleEffectSaveParameter",
             u_get(loader, "ParticleEffectSaveParameter"));
}
