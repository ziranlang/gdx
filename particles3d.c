#include "value.h"
#include "type_registry.h"
#include "parallel_array.h"
#include "particle_sorter.h"
#include "particle_component.h"
#include "regular_emitter.h"
#include "particle_influencers.h"
#include "particle_dynamics.h"
#include "particle_renderers.h"
#include "particle_saving.h"
#include "particle_controller.h"
#include "particle_system.h"

/* How a BillboardParticleBatch was set up, for a saved effect. */
static zx_value billboard_config_new(zx_value context, zx_value args) {
  int given = gdx_count(args) > 0;
  zx_value self = zxv_record("useGPU", given ? u_at(args, 0) : zxv_boolean(0), "mode",
                             given ? u_at(args, 1) : zxv_null());
  return gdx_identify(self, BATCHES "BillboardParticleBatch.Config");
}

static void zx_module_init(void) {
  zxv_type_source(
      "import type { Vector3, BoundingBox } from \"./vector3.c\";\n"
      "import type { Matrix4, Quaternion } from \"./math.c\";\n"
      "import type { Array as GdxArray } from \"./collections.c\";\n"
      "import type { ScaledNumericValue, RangedNumericValue, GradientColorValue, "
      "SpawnShapeValue, ParticleChannels, EmissionMode } from \"./contracts.c\";\n"
      "/** What a channel holds: \"float\" or \"int\" numbers, or objects of a class. "
      "*/\n"
      "export interface ArrayMaker { get(size: number): unknown[]; }\n"
      "export interface ChannelDescriptor { id: number; type: unknown; arraySupplier: "
      "ArrayMaker | ((size: number) => unknown[]) | null; count: number; }\n"
      "export interface Channel { id: number; strideSize: number; data: any[]; "
      "add(index: number, ...values: unknown[]): void; swap(first: number, second: "
      "number): void; setCapacity(capacity: number): void; }\n"
      "export interface FloatChannel extends Channel {}\n"
      "export interface IntChannel extends Channel {}\n"
      "export interface ObjectChannel extends Channel {}\n"
      "export interface ChannelInitializer { init(channel: any): void; }\n"
      "export interface ParallelArray { capacity: number; size: number; "
      "addChannel(descriptor: { id: number; count: number }): Channel; "
      "addChannel(descriptor: { id: number; count: number }, initializer: "
      "ChannelInitializer | null): Channel; getChannel(descriptor: { id: number }): "
      "Channel | null; removeArray(id: number): void; addElement(...values: "
      "unknown[]): void; removeElement(index: number): void; clear(): void; "
      "setCapacity(capacity: number): void; }\n"
      "export declare const ParallelArray: { new(capacity: number): ParallelArray; "
      "readonly Channel: {}; readonly ChannelInitializer: {}; readonly "
      "ChannelDescriptor: { new(id: number, type: unknown, count: number): "
      "ChannelDescriptor }; readonly FloatChannel: { new(array: ParallelArray, id: "
      "number, strideSize: number, size: number): FloatChannel }; readonly IntChannel: "
      "{ new(array: ParallelArray, id: number, strideSize: number, size: number): "
      "IntChannel }; readonly ObjectChannel: { new(array: ParallelArray, id: number, "
      "strideSize: number, size: number, supplier: unknown): ObjectChannel }; };\n"
      "export interface ParticleControllerRenderData { controller: any; "
      "positionChannel: any; }\n"
      "export declare const ParticleControllerRenderData: {};\n"
      "export interface BillboardControllerRenderData extends "
      "ParticleControllerRenderData { regionChannel: any; colorChannel: any; "
      "scaleChannel: any; rotationChannel: any; }\n"
      "export declare const BillboardControllerRenderData: { new(): "
      "BillboardControllerRenderData; };\n"
      "export interface PointSpriteControllerRenderData extends "
      "ParticleControllerRenderData { regionChannel: any; colorChannel: any; "
      "scaleChannel: any; rotationChannel: any; }\n"
      "export declare const PointSpriteControllerRenderData: { new(): "
      "PointSpriteControllerRenderData; };\n"
      "export interface ModelInstanceControllerRenderData extends "
      "ParticleControllerRenderData { modelInstanceChannel: any; colorChannel: any; "
      "scaleChannel: any; rotationChannel: any; }\n"
      "export declare const ModelInstanceControllerRenderData: { new(): "
      "ModelInstanceControllerRenderData; };\n"
      "export interface ParticleSorter { setCamera(camera: unknown): void; "
      "ensureCapacity(capacity: number): void; sort(renderData: unknown): number[]; }\n"
      "export interface DistanceSorter extends ParticleSorter { qsort(first: number, "
      "last: number): void; }\n"
      "export declare const ParticleSorter: { readonly None: { new(): ParticleSorter "
      "}; readonly Distance: { new(): DistanceSorter }; };\n",
      "export interface ParticleControllerComponent { copy(): "
      "ParticleControllerComponent; controller: any; "
      "activateParticles(startIndex: number, count: number): void; "
      "killParticles(startIndex: number, count: number): void; update(): void; init(): "
      "void; start(): void; end(): void; dispose(): void; allocateChannels(): void; "
      "set(controller: any): void; save(manager: unknown, data: unknown): void; "
      "load(manager: unknown, data: unknown): void; write(json: unknown): void; "
      "read(json: unknown, data: unknown): void; }\n"
      "export declare const ParticleControllerComponent: { new(): "
      "ParticleControllerComponent };\n"
      "export interface Emitter extends ParticleControllerComponent { "
      "minParticleCount: number; maxParticleCount: number; percent: number; "
      "isComplete(): boolean; getMinParticleCount(): number; "
      "setMinParticleCount(count: number): void; getMaxParticleCount(): number; "
      "setMaxParticleCount(count: number): void; setParticleCount(least: number, most: "
      "number): void; }\n"
      "export declare const Emitter: { new(other?: Emitter): Emitter;  };\n"
      "export interface RegularEmitter extends Emitter { delayValue: "
      "RangedNumericValue; durationValue: RangedNumericValue; lifeOffsetValue: "
      "ScaledNumericValue; lifeValue: ScaledNumericValue; emissionValue: "
      "ScaledNumericValue; getLife(): ScaledNumericValue; getEmission(): "
      "ScaledNumericValue; getDuration(): RangedNumericValue; getDelay(): "
      "RangedNumericValue; getLifeOffset(): ScaledNumericValue; isContinuous(): "
      "boolean; setContinuous(continuous: boolean): void; getEmissionMode(): "
      "EmissionMode; setEmissionMode(mode: EmissionMode): void; getPercentComplete(): "
      "number; copy(): RegularEmitter; }\n"
      "export declare const RegularEmitter: { new(other?: RegularEmitter): "
      "RegularEmitter;  };\n"
      "export interface Influencer extends ParticleControllerComponent {}\n"
      "export declare const Influencer: { new(): Influencer };\n"
      "export interface SimpleInfluencer extends Influencer { value: "
      "ScaledNumericValue; }\n"
      "export declare const SimpleInfluencer: { new(other?: SimpleInfluencer): "
      "SimpleInfluencer;  };\n"
      "export interface ScaleInfluencer extends SimpleInfluencer { copy(): "
      "ScaleInfluencer; }\n"
      "export declare const ScaleInfluencer: { new(other?: ScaleInfluencer): "
      "ScaleInfluencer;  };\n"
      "export interface SpawnInfluencer extends Influencer { spawnShapeValue: "
      "SpawnShapeValue; copy(): SpawnInfluencer; }\n"
      "export declare const SpawnInfluencer: { new(source?: SpawnShapeValue | "
      "SpawnInfluencer): SpawnInfluencer;  };\n"
      "export interface RandomColors extends Influencer { copy(): RandomColors; }\n"
      "export interface SingleColors extends Influencer { alphaValue: "
      "ScaledNumericValue; colorValue: GradientColorValue; copy(): SingleColors; }\n"
      "export type ColorInfluencer = Influencer;\n"
      "export declare const ColorInfluencer: { new(): Influencer; readonly Random: { "
      "new(): RandomColors }; readonly Single: { new(other?: SingleColors): "
      "SingleColors }; };\n"
      "export interface DynamicsModifier extends Influencer { isGlobal: boolean; }\n"
      "export interface ModifierCopy extends DynamicsModifier { copy(): ModifierCopy; "
      "}\n"
      "export interface Strength extends DynamicsModifier { strengthValue: "
      "ScaledNumericValue; }\n"
      "export interface StrengthCopy extends Strength { copy(): StrengthCopy; }\n"
      "export interface Angular extends Strength { thetaValue: ScaledNumericValue; "
      "phiValue: ScaledNumericValue; }\n"
      "export interface AngularCopy extends Angular { copy(): AngularCopy; }\n"
      "export declare const DynamicsModifier: { new(other?: DynamicsModifier): "
      "DynamicsModifier; readonly FaceDirection: { new(other?: ModifierCopy): "
      "ModifierCopy }; readonly Strength: { new(other?: Strength): Strength }; "
      "readonly Angular: { new(other?: Angular): Angular }; readonly Rotational2D: { "
      "new(other?: StrengthCopy): StrengthCopy }; readonly CentripetalAcceleration: { "
      "new(other?: StrengthCopy): StrengthCopy }; readonly BrownianAcceleration: { "
      "new(other?: StrengthCopy): StrengthCopy }; readonly Rotational3D: { new(other?: "
      "AngularCopy): AngularCopy }; readonly PolarAcceleration: { new(other?: "
      "AngularCopy): AngularCopy }; readonly TangentialAcceleration: { new(other?: "
      "AngularCopy): AngularCopy }; };\n"
      "export interface DynamicsInfluencer extends Influencer { velocities: "
      "GdxArray<DynamicsModifier>; copy(): DynamicsInfluencer; }\n"
      "export declare const DynamicsInfluencer: { new(other: DynamicsInfluencer): "
      "DynamicsInfluencer; new(velocities: DynamicsModifier[]): DynamicsInfluencer; "
      "new(...velocities: DynamicsModifier[]): DynamicsInfluencer;  };\n"
      "export interface AspectTextureRegion { u: number; v: number; u2: number; v2: "
      "number; halfInvAspectRatio: number; imageName: string | null; set(region: "
      "unknown): void; updateUV(atlas: unknown): void; }\n"
      "export interface RegionInfluencer extends Influencer { regions: "
      "GdxArray<AspectTextureRegion>; atlasName: string | null; setAtlasName(name: "
      "string | null): void; add(...regions: unknown[]): void; clear(): void; }\n"
      "export interface RegionCopy extends RegionInfluencer { copy(): RegionCopy; }\n"
      "export declare const RegionInfluencer: { new(...source: unknown[]): "
      "RegionInfluencer; readonly Single: { new(source?: unknown): RegionCopy }; "
      "readonly Random: { new(source?: unknown): RegionCopy }; readonly Animated: { "
      "new(source?: unknown): RegionCopy }; readonly AspectTextureRegion: { "
      "new(source?: unknown): AspectTextureRegion }; };\n"
      "export interface ModelInfluencer extends Influencer { models: GdxArray<any>; }\n"
      "export interface ModelCopy extends ModelInfluencer { copy(): ModelCopy; }\n"
      "export declare const ModelInfluencer: { new(...source: unknown[]): "
      "ModelInfluencer; readonly Single: { new(...source: unknown[]): ModelCopy }; "
      "readonly Random: { new(...source: unknown[]): ModelCopy }; };\n"
      "export interface ParticleControllerInfluencer extends Influencer { templates: "
      "GdxArray<ParticleController>; }\n"
      "export interface ControllerCopy extends ParticleControllerInfluencer { copy(): "
      "ControllerCopy; }\n"
      "export declare const ParticleControllerInfluencer: { new(...source: unknown[]): "
      "ParticleControllerInfluencer; readonly Single: { new(...source: unknown[]): "
      "ControllerCopy }; readonly Random: { new(...source: unknown[]): ControllerCopy "
      "}; };\n"
      "export interface ParticleControllerFinalizerInfluencer extends Influencer { "
      "copy(): ParticleControllerFinalizerInfluencer; }\n"
      "export declare const ParticleControllerFinalizerInfluencer: { new(): "
      "ParticleControllerFinalizerInfluencer;  };\n"
      "export interface ParticleBatch<T = any> { begin(): void; draw(data: any): void; "
      "end(): "
      "void; save(manager: unknown, data: unknown): void; load(manager: unknown, data: "
      "unknown): void; getRenderables(renderables: any, pool: any): void; }\n"
      "export declare const ParticleBatch: {};\n"
      "export interface ModelInstanceParticleBatch extends ParticleBatch { "
      "getBufferedCount(): number; }\n"
      "export declare const ModelInstanceParticleBatch: { new(): "
      "ModelInstanceParticleBatch;  };\n"
      "export interface Config { useGPU: boolean; mode: any; }\n"
      "export declare const Config: { new(useGPU?: boolean, mode?: unknown): Config "
      "};\n"
      "export interface ParticleControllerRenderer<D = any, T = any> extends "
      "ParticleControllerComponent "
      "{ batch: any; renderData: any; setBatch(batch: unknown): boolean; "
      "isCompatible(batch: unknown): boolean; }\n"
      "export declare const ParticleControllerRenderer: {   };\n"
      "export interface BillboardRenderer extends ParticleControllerRenderer { copy(): "
      "BillboardRenderer; }\n"
      "export declare const BillboardRenderer: { new(batch?: unknown): "
      "BillboardRenderer;  };\n"
      "export interface PointSpriteRenderer extends ParticleControllerRenderer { "
      "copy(): PointSpriteRenderer; }\n"
      "export declare const PointSpriteRenderer: { new(batch?: unknown): "
      "PointSpriteRenderer;  };\n"
      "export interface ModelInstanceRenderer extends ParticleControllerRenderer { "
      "copy(): ModelInstanceRenderer; }\n"
      "export declare const ModelInstanceRenderer: { new(batch?: unknown): "
      "ModelInstanceRenderer;  };\n"
      "export interface ParticleControllerControllerRenderer extends "
      "ParticleControllerRenderer { copy(): ParticleControllerControllerRenderer; }\n"
      "export declare const ParticleControllerControllerRenderer: { new(): "
      "ParticleControllerControllerRenderer;  };\n"
      "export interface ParticleController { name: string | null; emitter: any; "
      "influencers: GdxArray<any>; renderer: any; particles: any; particleChannels: "
      "ParticleChannels | null; transform: Matrix4; scale: Vector3 & ((x: number | "
      "Vector3, y?: number, z?: number) => void); deltaTime: number; deltaTimeSqr: "
      "number; setTransform(transform: Matrix4): void; setTransform(x: number, y: "
      "number, z: number, qx: number, qy: number, qz: number, qw: number, scale: "
      "number): void; rotate(rotation: Quaternion): void; rotate(axis: Vector3, angle: "
      "number): void; translate(translation: Vector3): void; "
      "setTranslation(translation: Vector3): void; mul(transform: Matrix4): void; "
      "getTransform(out: Matrix4): void; isComplete(): boolean; init(): void; start(): "
      "void; reset(): void; end(): void; activateParticles(startIndex: number, count: "
      "number): void; killParticles(startIndex: number, count: number): void; "
      "update(deltaTime?: number): void; draw(): void; copy(): ParticleController; "
      "dispose(): void; write(json: any): void; read(json: any, data: any): void; "
      "save(manager: any, data: any): void; load(manager: any, data: any): void; "
      "getBoundingBox(): BoundingBox; findInfluencer(type: unknown): "
      "any; removeInfluencer(type: unknown): void; replaceInfluencer(type: unknown, "
      "influencer: unknown): boolean; }\n"
      "export declare const ParticleController: { new(): ParticleController; new(name: "
      "string | null, emitter: unknown, renderer: unknown, influencers: unknown[]): "
      "ParticleController; new(name: string | null, emitter: unknown, renderer: "
      "unknown, ...influencers: unknown[]): ParticleController;  };\n"
      "export interface ParticleEffect { init(): void; start(): void; end(): void; "
      "reset(): void; update(deltaTime?: number): void; draw(): void; isComplete(): "
      "boolean; setTransform(transform: Matrix4): void; rotate(rotation: Quaternion): "
      "void; rotate(axis: Vector3, angle: number): void; translate(translation: "
      "Vector3): void; scale(x: number, y: number, z: number): void; scale(scale: "
      "Vector3): void; getControllers(): GdxArray<ParticleController>; "
      "findController(name: string | null): ParticleController | null; dispose(): "
      "void; getBoundingBox(): BoundingBox; setBatch(batches: any): void; copy(): "
      "ParticleEffect; save(manager: any, data: any): void; load(manager: any, data: "
      "any): void; }\n"
      "export declare const ParticleEffect: { new(effect: ParticleEffect): "
      "ParticleEffect; new(controllers: ParticleController[]): ParticleEffect; "
      "new(...controllers: ParticleController[]): ParticleEffect;  };\n"
      "export interface ParticleSystem { add(item: ParticleEffect | ParticleBatch): "
      "void; remove(effect: ParticleEffect): void; removeAll(): void; "
      "update(deltaTime?: number): void; updateAndDraw(deltaTime?: number): void; "
      "begin(): void; draw(): void; end(): void; getRenderables(renderables: any, "
      "pool: any): void; getBatches(): GdxArray<any>; }\n"
      "export declare const ParticleSystem: { new(): ParticleSystem; get(): "
      "ParticleSystem;  };\n");
  zxv_export("ParallelArray", parallel_class());
  zxv_export("ParticleSorter", sorter_class());
  zxv_export("ParticleControllerRenderData",
             render_data_class(0, RENDERERS "ParticleControllerRenderData"));
  zxv_export("BillboardControllerRenderData",
             render_data_class(1, RENDERERS "BillboardControllerRenderData"));
  zxv_export("PointSpriteControllerRenderData",
             render_data_class(2, RENDERERS "PointSpriteControllerRenderData"));
  zxv_export("ModelInstanceControllerRenderData",
             render_data_class(3, RENDERERS "ModelInstanceControllerRenderData"));
  zxv_export("ParticleControllerComponent", component_class(K_COMPONENT));
  zxv_export("Emitter", component_class(K_EMITTER));
  zxv_export("RegularEmitter", component_class(K_REGULAR));
  zxv_export("Influencer", component_class(K_INFLUENCER));
  zxv_export("SimpleInfluencer", component_class(K_SIMPLE));
  zxv_export("ScaleInfluencer", component_class(K_SCALE));
  zxv_export("SpawnInfluencer", component_class(K_SPAWN));
  zxv_export("DynamicsInfluencer", component_class(K_DYNAMICS));
  zxv_export("ParticleControllerFinalizerInfluencer", component_class(K_FINALIZER));
  zxv_export("ParticleControllerRenderer", component_class(K_RENDERER));
  zxv_export("BillboardRenderer", component_class(K_BILLBOARD));
  zxv_export("PointSpriteRenderer", component_class(K_POINT));
  zxv_export("ModelInstanceRenderer", component_class(K_INSTANCE));
  zxv_export("ParticleControllerControllerRenderer", component_class(K_CHILDREN));
  zx_value color = component_class(K_COLOR);
  u_set(color, "Random", component_class(K_COLOR_RANDOM));
  u_set(color, "Single", component_class(K_COLOR_SINGLE));
  zxv_export("ColorInfluencer", color);
  zx_value dynamics = component_class(K_MODIFIER);
  u_set(dynamics, "FaceDirection", component_class(K_FACE));
  u_set(dynamics, "Strength", component_class(K_STRENGTH));
  u_set(dynamics, "Angular", component_class(K_ANGULAR));
  u_set(dynamics, "Rotational2D", component_class(K_SPIN));
  u_set(dynamics, "CentripetalAcceleration", component_class(K_CENTRIPETAL));
  u_set(dynamics, "BrownianAcceleration", component_class(K_BROWNIAN));
  u_set(dynamics, "Rotational3D", component_class(K_TUMBLE));
  u_set(dynamics, "PolarAcceleration", component_class(K_POLAR));
  u_set(dynamics, "TangentialAcceleration", component_class(K_TANGENT));
  zxv_export("DynamicsModifier", dynamics);
  zx_value region = component_class(K_REGION);
  u_set(region, "Single", component_class(K_REGION_SINGLE));
  u_set(region, "Random", component_class(K_REGION_RANDOM));
  u_set(region, "Animated", component_class(K_REGION_ANIMATED));
  u_set(region, "AspectTextureRegion",
        gdx_register(zxv_bind(aspect_new, zxv_null()),
                     INFLUENCERS "RegionInfluencer.AspectTextureRegion",
                     GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL));
  zxv_export("RegionInfluencer", region);
  zx_value model = component_class(K_MODEL);
  u_set(model, "Single", component_class(K_MODEL_SINGLE));
  u_set(model, "Random", component_class(K_MODEL_RANDOM));
  zxv_export("ModelInfluencer", model);
  zx_value particlecontroller = component_class(K_CHILD);
  u_set(particlecontroller, "Single", component_class(K_CHILD_SINGLE));
  u_set(particlecontroller, "Random", component_class(K_CHILD_RANDOM));
  zxv_export("ParticleControllerInfluencer", particlecontroller);
  zxv_export("ParticleBatch",
             gdx_register(zxv_object(), BATCHES "ParticleBatch", 0,
                          "com.badlogic.gdx.graphics.g3d.RenderableProvider"));
  zxv_export("ModelInstanceParticleBatch",
             gdx_register(zxv_bind(model_batch_new, zxv_null()),
                          BATCHES "ModelInstanceParticleBatch", GDX_DEFAULT_CTOR,
                          NULL));
  zxv_export("Config", gdx_register(zxv_bind(billboard_config_new, zxv_null()),
                                    BATCHES "BillboardParticleBatch.Config",
                                    GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL));
  zxv_export("ParticleController",
             gdx_register(zxv_bind(controller_new, zxv_null()),
                          PARTICLES "ParticleController", GDX_DEFAULT_CTOR, NULL));
  zxv_export("ParticleEffect",
             gdx_register(zxv_bind(effect_new, zxv_null()), PARTICLES "ParticleEffect",
                          GDX_DEFAULT_CTOR, NULL));
  zx_value system = gdx_register(zxv_bind(system_new, zxv_null()),
                                 PARTICLES "ParticleSystem", GDX_DEFAULT_CTOR, NULL);
  u_set(system, "get", zxv_bind(system_shared, system));
  zxv_export("ParticleSystem", system);
}
