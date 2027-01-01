#include <string.h>
#include "value.h"
#include "long_value.h"
#include "type_registry.h"
#include "shader_sources.h"
#include "shader_base.h"
#include "shader_setters.h"
#include "shader_default.h"
#include "render_context.h"
#include "model_batch.h"
#include "model_cache.h"
#include "model_builder.h"
#include "mesh_outline.h"

/* Draws 3D models through the installed GL driver: shaders, the state that they
 * share, batches of models, and builders for models and shapes. */
static void zx_module_init(void) {
  zxv_type_source("export type BaseShapeBuilder = object;\n"
                  "export type FrustumShapeBuilder = object;\n"
                  "export type RenderableShapeBuilder = object;\n"
                  "import type { AmbientCubemap, Camera, DirectionalLight, "
                  "PointLight, SpotLight } from \"./vector3.c\";\n"
                  "import type { Renderable, Attributes, Uniform, Validator, "
                  "Material, MeshPart, MeshPartBuilder, Mesh, Model, Node, "
                  "VertexAttributes, TextureDescriptor, Config as ShaderConfig, "
                  "Environment } from \"./records.c\";\n"
                  "import type { ShaderProgram } from \"./contracts.c\";\n"
                  "import type { Array as GdxArray } from \"./collections.c\";\n"
                  "export interface ShaderMatrix { readonly val: number[]; }\n"
                  "export interface ShaderPoint { x: number; y: number; z: number; }\n"
                  "export interface ShaderCamera { readonly projection: "
                  "ShaderMatrix; readonly view: ShaderMatrix; readonly combined: "
                  "ShaderMatrix; readonly position: ShaderPoint; readonly direction: "
                  "ShaderPoint; readonly up: ShaderPoint; near: number; far: number; "
                  "}\n"
                  "export interface ShaderColor { r: number; g: number; b: number; "
                  "a: number; }\n"
                  "export interface SourceFile { readString(): string; }\n"
                  "export interface RenderablePool { obtain(): Renderable; }\n"
                  "/** A texture that a binder can bind, such as Texture. */\n"
                  "export interface BoundTexture { readonly glTarget: number; "
                  "bind(unit?: number): void; }\n"
                  "export interface TextureBinder { begin(): void; end(): void; "
                  "bind(texture: TextureDescriptor | BoundTexture): number; "
                  "getBindCount(): number; getReuseCount(): number; resetCounts(): "
                  "void; }\n"
                  "export declare const TextureBinder: object;\n"
                  "export interface DefaultTextureBinder extends TextureBinder {}\n"
                  "export declare const DefaultTextureBinder: { new(method: number, "
                  "offset?: number, count?: number): DefaultTextureBinder; readonly "
                  "ROUNDROBIN: 0; readonly LRU: 1; readonly MAX_GLES_UNITS: 32; };\n"
                  "export interface RenderContext { readonly textureBinder: "
                  "TextureBinder; begin(): void; end(): void; setDepthMask(on: "
                  "boolean): void; setDepthTest(test: number, near?: number, far?: "
                  "number): void; setBlending(on: boolean, source: number, target: "
                  "number): void; setBlending(on: boolean, source: number, target: "
                  "number, sourceAlpha: number, targetAlpha: number): void; "
                  "setCullFace(face: number): void; }\n"
                  "export declare const RenderContext: { new(textures: "
                  "TextureBinder): RenderContext; };\n"
                  "export interface Shader { init(): void; compareTo(other: any): "
                  "number; canRender(renderable: Renderable): boolean; begin(camera: "
                  "ShaderCamera, context: RenderContext): void; render(renderable: "
                  "Renderable): void; end(): void; dispose(): void; }\n"
                  "export declare const Shader: object;\n"
                  "export interface Setter { isGlobal(shader: BaseShader, id: "
                  "number): boolean; set(shader: BaseShader, id: number, renderable: "
                  "Renderable | null, attributes: Attributes | Material | null): "
                  "void; }\n"
                  "export declare const Setter: object;\n"
                  "/** Assign set() to the object before you register it. */\n"
                  "export interface GlobalSetter extends Setter {}\n"
                  "export declare const GlobalSetter: { new(): GlobalSetter; };\n"
                  "export interface LocalSetter extends Setter {}\n"
                  "export declare const LocalSetter: { new(): LocalSetter; };\n"
                  "/** Assign init, canRender and compareTo to make a shader of your "
                  "own. */\n"
                  "export interface BaseShader { program: ShaderProgram; context: "
                  "RenderContext; camera: Camera; canRender(renderable: "
                  "Renderable): boolean; compareTo(other: any): number; "
                  "register(alias: string | Uniform): number; register(alias: string "
                  "| Uniform, rule: Validator | Setter | null): number; "
                  "register(alias: string, validator: Validator | null, setter: "
                  "Setter | null): number; getUniformID(alias: string): number; "
                  "getUniformAlias(id: number): string; init(): void; init(program: "
                  "ShaderProgram, renderable: Renderable | null): void; "
                  "begin(camera: ShaderCamera, context: RenderContext): void; "
                  "render(renderable: Renderable, attributes?: Attributes | Material "
                  "| null): void; end(): void; dispose(): void; has(id: number): "
                  "boolean; loc(id: number): number; set(id: number, first: number, "
                  "second?: number, third?: number, fourth?: number): boolean; "
                  "set(id: number, value: ShaderMatrix | { x: number; y: number } | "
                  "ShaderColor | TextureDescriptor | BoundTexture): boolean; }\n"
                  "export declare const BaseShader: { new(): BaseShader; };\n"
                  "export interface Bones extends LocalSetter { readonly bones: "
                  "number[]; }\n"
                  "export declare const Bones: { new(count: number): Bones; };\n"
                  "export interface ACubemap extends LocalSetter { readonly "
                  "dirLightsOffset: number; readonly pointLightsOffset: number; }\n"
                  "export declare const ACubemap: { new(dirLightsOffset: number, "
                  "pointLightsOffset: number): ACubemap; };\n"
                  "export interface Setters {}\n"
                  "export declare const Setters: { new(): Setters; readonly Bones: { "
                  "new(count: number): Bones; }; readonly ACubemap: { "
                  "new(dirLightsOffset: number, pointLightsOffset: number): "
                  "ACubemap; }; readonly projTrans: Setter; readonly viewTrans: "
                  "Setter; readonly projViewTrans: Setter; readonly cameraPosition: "
                  "Setter; readonly cameraDirection: Setter; readonly cameraUp: "
                  "Setter; readonly cameraNearFar: Setter; readonly worldTrans: "
                  "Setter; readonly viewWorldTrans: Setter; readonly "
                  "projViewWorldTrans: Setter; readonly normalMatrix: Setter; "
                  "readonly shininess: Setter; readonly diffuseColor: Setter; "
                  "readonly diffuseTexture: Setter; readonly diffuseUVTransform: "
                  "Setter; readonly specularColor: Setter; readonly specularTexture: "
                  "Setter; readonly specularUVTransform: Setter; readonly "
                  "emissiveColor: Setter; readonly emissiveTexture: Setter; readonly "
                  "emissiveUVTransform: Setter; readonly reflectionColor: Setter; "
                  "readonly reflectionTexture: Setter; readonly "
                  "reflectionUVTransform: Setter; readonly normalTexture: Setter; "
                  "readonly normalUVTransform: Setter; readonly ambientTexture: "
                  "Setter; readonly ambientUVTransform: Setter; readonly "
                  "environmentCubemap: Setter; };\n"
                  "export interface DefaultShader extends BaseShader { readonly "
                  "u_projTrans: number; readonly u_viewTrans: number; readonly "
                  "u_projViewTrans: number; readonly u_cameraPosition: number; "
                  "readonly u_cameraDirection: number; readonly u_cameraUp: number; "
                  "readonly u_cameraNearFar: number; readonly u_time: number; "
                  "readonly u_worldTrans: number; readonly u_viewWorldTrans: number; "
                  "readonly u_projViewWorldTrans: number; readonly u_normalMatrix: "
                  "number; readonly u_bones: number; readonly u_shininess: number; "
                  "readonly u_opacity: number; readonly u_diffuseColor: number; "
                  "readonly u_diffuseTexture: number; readonly u_diffuseUVTransform: "
                  "number; readonly u_specularColor: number; readonly "
                  "u_specularTexture: number; readonly u_specularUVTransform: "
                  "number; readonly u_emissiveColor: number; readonly "
                  "u_emissiveTexture: number; readonly u_emissiveUVTransform: "
                  "number; readonly u_reflectionColor: number; readonly "
                  "u_reflectionTexture: number; readonly u_reflectionUVTransform: "
                  "number; readonly u_normalTexture: number; readonly "
                  "u_normalUVTransform: number; readonly u_ambientTexture: number; "
                  "readonly u_ambientUVTransform: number; readonly u_alphaTest: "
                  "number; getDefaultCullFace(): number; setDefaultCullFace(face: "
                  "number): void; getDefaultDepthFunc(): number; "
                  "setDefaultDepthFunc(test: number): void; equals(other: unknown): "
                  "boolean; "
                  "readonly u_dirLights0color: number; readonly "
                  "u_dirLights0direction: number; readonly u_dirLights1color: "
                  "number; readonly u_pointLights0color: number; readonly "
                  "u_pointLights0position: number; readonly "
                  "u_pointLights0intensity: number; readonly u_pointLights1color: "
                  "number; readonly u_spotLights0color: number; readonly "
                  "u_spotLights0position: number; readonly u_spotLights0intensity: "
                  "number; readonly u_spotLights0direction: number; readonly "
                  "u_spotLights0cutoffAngle: number; readonly "
                  "u_spotLights0exponent: number; readonly u_spotLights1color: "
                  "number; readonly u_fogColor: number; readonly "
                  "u_shadowMapProjViewTrans: number; readonly u_shadowTexture: "
                  "number; readonly u_shadowPCFOffset: number; readonly "
                  "u_dirLights: number; readonly u_ambientCubemap: number; readonly "
                  "u_environmentCubemap: number; dirLightsLoc: number; "
                  "dirLightsSize: number; dirLightsColorOffset: number; "
                  "dirLightsDirectionOffset: number; pointLightsLoc: number; "
                  "pointLightsSize: number; pointLightsColorOffset: number; "
                  "pointLightsPositionOffset: number; pointLightsIntensityOffset: "
                  "number; spotLightsLoc: number; spotLightsSize: number; "
                  "spotLightsColorOffset: number; spotLightsDirectionOffset: "
                  "number; spotLightsPositionOffset: number; "
                  "spotLightsIntensityOffset: number; spotLightsCutoffAngleOffset: "
                  "number; spotLightsExponentOffset: number; readonly lighting: "
                  "boolean; readonly environmentCubemap: boolean; readonly "
                  "shadowMap: boolean; readonly attributesMask: number; readonly "
                  "config: ShaderConfig; readonly ambientCubemap: AmbientCubemap; "
                  "readonly directionalLights: DirectionalLight[]; readonly "
                  "pointLights: PointLight[]; readonly spotLights: SpotLight[]; "
                  "bindMaterial(attributes: Attributes): void; "
                  "bindLights(renderable: Renderable, attributes: Attributes): "
                  "void; }\n"
                  "export declare const DefaultShader: { new(renderable: Renderable, "
                  "config?: ShaderConfig): DefaultShader; new(renderable: "
                  "Renderable, config: ShaderConfig, program: ShaderProgram | "
                  "string): DefaultShader; new(renderable: Renderable, config: "
                  "ShaderConfig, prefix: string, vertexShader: string, "
                  "fragmentShader: string): DefaultShader; createPrefix(renderable: "
                  "Renderable, config: ShaderConfig): string; "
                  "getDefaultVertexShader(): string; getDefaultFragmentShader(): "
                  "string; defaultCullFace: number; defaultDepthFunc: number; };\n"
                  "/** The config of a DepthShader. */\n"
                  "export interface Config extends ShaderConfig { depthBufferOnly: "
                  "boolean; defaultAlphaTest: number; }\n"
                  "export declare const Config: { new(): Config; new(vertexShader: "
                  "string | null, fragmentShader: string | null): Config; };\n"
                  "export interface DepthShader extends DefaultShader { readonly "
                  "numBones: number; }\n"
                  "export declare const DepthShader: { new(renderable: Renderable, "
                  "config?: Config): DepthShader; new(renderable: Renderable, "
                  "config: Config, program: ShaderProgram | string): DepthShader; "
                  "new(renderable: Renderable, config: Config, prefix: string, "
                  "vertexShader: string, fragmentShader: string): DepthShader; "
                  "createPrefix(renderable: Renderable, config: ShaderConfig): string; "
                  "getDefaultVertexShader(): string; getDefaultFragmentShader(): "
                  "string; };\n"
                  "export interface ShaderProvider { getShader(renderable: "
                  "Renderable): any; dispose(): void; }\n"
                  "export declare const ShaderProvider: object;\n"
                  "/** Assign createShader to the object before you use it. */\n"
                  "export interface BaseShaderProvider extends ShaderProvider { "
                  "readonly shaders: GdxArray<any>; "
                  "createShader(renderable: Renderable): any; }\n"
                  "export declare const BaseShaderProvider: { new(): "
                  "BaseShaderProvider; };\n"
                  "export interface DefaultShaderProvider extends BaseShaderProvider "
                  "{ readonly config: ShaderConfig; }\n"
                  "export declare const DefaultShaderProvider: { new(config?: "
                  "ShaderConfig | null): DefaultShaderProvider; new(vertexShader: "
                  "string | SourceFile, fragmentShader: string | SourceFile): "
                  "DefaultShaderProvider; };\n"
                  "export interface DepthShaderProvider extends BaseShaderProvider { "
                  "readonly config: Config; }\n"
                  "export declare const DepthShaderProvider: { new(config?: Config | "
                  "null): DepthShaderProvider; new(vertexShader: string | "
                  "SourceFile, fragmentShader: string | SourceFile): "
                  "DepthShaderProvider; };\n"
                  "export interface RenderableSorter { sort(camera: ShaderCamera | "
                  "null, renderables: GdxArray<Renderable>): void; }\n"
                  "export declare const RenderableSorter: object;\n"
                  "export interface DefaultRenderableSorter extends RenderableSorter "
                  "{ compare(first: Renderable, second: Renderable): number; }\n"
                  "export declare const DefaultRenderableSorter: { new(): "
                  "DefaultRenderableSorter; };\n"
                  "export interface RenderableProvider { getRenderables(renderables: "
                  "GdxArray<Renderable>, pool: RenderablePool): void; }\n"
                  "export declare const RenderableProvider: object;\n"
                  "export interface RenderableList { iterator(): { hasNext(): "
                  "boolean; next(): any; }; }\n"
                  "export type RenderSource = Renderable | RenderableProvider | "
                  "RenderableList | RenderableProvider[];\n"
                  "export interface ModelBatch { begin(camera: ShaderCamera): void; "
                  "setCamera(camera: ShaderCamera): void; getCamera(): Camera "
                  "| null; ownsRenderContext(): boolean; getRenderContext(): "
                  "RenderContext; getShaderProvider(): ShaderProvider; "
                  "getRenderableSorter(): RenderableSorter; flush(): void; end(): "
                  "void; render(source: RenderSource): void; render(source: "
                  "RenderSource, extra: Environment | Shader | null): void; "
                  "render(source: RenderSource, environment: Environment | null, "
                  "shader: Shader | null): void; dispose(): void; }\n"
                  "export declare const ModelBatch: { new(context?: RenderContext | "
                  "ShaderProvider | RenderableSorter | null, second?: ShaderProvider "
                  "| RenderableSorter | null, sorter?: RenderableSorter | null): "
                  "ModelBatch; new(vertexShader: string | SourceFile, "
                  "fragmentShader: string | SourceFile): ModelBatch; };\n"
                  "export interface MeshPool { obtain(layout: VertexAttributes, "
                  "vertexCount: number, indexCount: number): Mesh; flush(): void; "
                  "dispose(): void; }\n"
                  "export declare const MeshPool: object;\n"
                  "export interface SimpleMeshPool extends MeshPool {}\n"
                  "export declare const SimpleMeshPool: { new(): SimpleMeshPool; };\n"
                  "export interface TightMeshPool extends MeshPool {}\n"
                  "export declare const TightMeshPool: { new(): TightMeshPool; };\n"
                  "export interface Sorter extends RenderableSorter { compare(first: "
                  "Renderable, second: Renderable): number; }\n"
                  "export declare const Sorter: { new(): Sorter; };\n"
                  "export interface ModelCache extends RenderableProvider { "
                  "begin(camera?: ShaderCamera | null): void; end(): void; "
                  "add(source: RenderSource): void; dispose(): void; }\n"
                  "export declare const ModelCache: { new(): ModelCache; new(sorter: "
                  "RenderableSorter, meshPool: MeshPool): ModelCache; readonly "
                  "Sorter: { new(): Sorter; }; readonly SimpleMeshPool: { new(): "
                  "SimpleMeshPool; }; readonly TightMeshPool: { new(): "
                  "TightMeshPool; }; };\n"
                  "export interface ShapeCache extends RenderableProvider { "
                  "begin(primitiveType?: number): MeshPartBuilder; end(): void; "
                  "getMaterial(): Material; getWorldTransform(): any; dispose(): "
                  "void; }\n"
                  "export declare const ShapeCache: { new(): ShapeCache; "
                  "new(maxVertices: number, maxIndices: number, layout: "
                  "VertexAttributes, primitiveType: number): ShapeCache; };\n"
                  "export interface ModelBuilder { begin(): void; end(): Model; "
                  "node(): Node; node(id: string, model: Model): Node; manage(item: "
                  "{ dispose(): void }): void; part(part: MeshPart, material: "
                  "Material | null): void; part(id: string, mesh: Mesh, "
                  "primitiveType: number, material: Material | null): MeshPart; "
                  "part(id: string, mesh: Mesh, primitiveType: number, offset: "
                  "number, size: number, material: Material | null): MeshPart; "
                  "part(id: string, primitiveType: number, layout: VertexAttributes "
                  "| number, material: Material | null): MeshPartBuilder; "
                  "createBox(width: number, height: number, depth: number, material: "
                  "Material | null, usages: number): Model; createBox(width: number, "
                  "height: number, depth: number, primitiveType: number, material: "
                  "Material | null, usages: number): Model; createCylinder(width: "
                  "number, height: number, depth: number, divisions: number, "
                  "material: Material | null, usages: number, angleFrom?: number, "
                  "angleTo?: number): Model; createCylinder(width: number, height: "
                  "number, depth: number, divisions: number, primitiveType: number, "
                  "material: Material | null, usages: number, angleFrom?: number, "
                  "angleTo?: number): Model; createCone(width: number, height: "
                  "number, depth: number, divisions: number, material: Material | "
                  "null, usages: number, angleFrom?: number, angleTo?: number): "
                  "Model; createCone(width: number, height: number, depth: number, "
                  "divisions: number, primitiveType: number, material: Material | "
                  "null, usages: number, angleFrom?: number, angleTo?: number): "
                  "Model; createSphere(width: number, height: number, depth: number, "
                  "divisionsU: number, divisionsV: number, material: Material | "
                  "null, usages: number, angleUFrom?: number, angleUTo?: number, "
                  "angleVFrom?: number, angleVTo?: number): Model; "
                  "createSphere(width: number, height: number, depth: number, "
                  "divisionsU: number, divisionsV: number, primitiveType: number, "
                  "material: Material | null, usages: number, angleUFrom?: number, "
                  "angleUTo?: number, angleVFrom?: number, angleVTo?: number): "
                  "Model; createCapsule(radius: number, height: number, divisions: "
                  "number, material: Material | null, usages: number): Model; "
                  "createCapsule(radius: number, height: number, divisions: number, "
                  "primitiveType: number, material: Material | null, usages: "
                  "number): Model; createRect(x00: number, y00: number, z00: number, "
                  "x10: number, y10: number, z10: number, x11: number, y11: number, "
                  "z11: number, x01: number, y01: number, z01: number, normalX: "
                  "number, normalY: number, normalZ: number, material: Material | "
                  "null, usages: number): Model; createRect(x00: number, y00: "
                  "number, z00: number, x10: number, y10: number, z10: number, x11: "
                  "number, y11: number, z11: number, x01: number, y01: number, z01: "
                  "number, normalX: number, normalY: number, normalZ: number, "
                  "primitiveType: number, material: Material | null, usages: "
                  "number): Model; createArrow(from: ShaderPoint, to: ShaderPoint, "
                  "material: Material | null, usages: number): Model; "
                  "createArrow(x1: number, y1: number, z1: number, x2: number, y2: "
                  "number, z2: number, capLength: number, stemThickness: number, "
                  "divisions: number, primitiveType: number, material: Material | "
                  "null, usages: number): Model; createXYZCoordinates(length: "
                  "number, material: Material | null, usages: number): Model; "
                  "createXYZCoordinates(length: number, capLength: number, "
                  "stemThickness: number, divisions: number, primitiveType: number, "
                  "material: Material | null, usages: number): Model; "
                  "createLineGrid(xDivisions: number, zDivisions: number, xSize: "
                  "number, zSize: number, material: Material | null, usages: "
                  "number): Model; }\n"
                  "export declare const ModelBuilder: { new(): ModelBuilder; "
                  "rebuildReferences(model: Model): void; };\n"
                  "export interface ShapeBuilder {}\n"
                  "export declare const BaseShapeBuilder: { new(): ShapeBuilder; };\n"
                  "export declare const FrustumShapeBuilder: { new(): ShapeBuilder; "
                  "build(builder: MeshPartBuilder, camera: any): void; "
                  "build(builder: MeshPartBuilder, camera: any, frustumColor: "
                  "ShaderColor, coneColor: ShaderColor, upColor: ShaderColor, "
                  "targetColor: ShaderColor, crossColor: ShaderColor): void; "
                  "build(builder: MeshPartBuilder, frustum: { readonly planePoints: "
                  "ShaderPoint[] }, frustumColor: ShaderColor, crossColor: "
                  "ShaderColor): void; };\n"
                  "export declare const RenderableShapeBuilder: { new(): "
                  "ShapeBuilder; buildNormals(builder: MeshPartBuilder, source: "
                  "Renderable | RenderableProvider, length: number): void; "
                  "buildNormals(builder: MeshPartBuilder, source: Renderable | "
                  "RenderableProvider, length: number, normalColor: ShaderColor, "
                  "tangentColor: ShaderColor, binormalColor: ShaderColor): void; };\n");
  zx_value shared =
      zxv_record("attributes", zxv_call0(zxv_import("./records.c", "Attributes")));
  zxv_export("TextureBinder",
             gdx_register(zxv_object(), G3D_UTILS "TextureBinder", 0, NULL));
  zx_value binder = zxv_bind(binder_new, zxv_null());
  u_number(binder, "ROUNDROBIN", 0);
  u_number(binder, "LRU", 1);
  u_number(binder, "MAX_GLES_UNITS", 32);
  zxv_export("DefaultTextureBinder",
             gdx_register(binder, G3D_UTILS "DefaultTextureBinder", 0,
                          G3D_UTILS "TextureBinder"));
  zxv_export("RenderContext", gdx_register(zxv_bind(context_new, zxv_null()),
                                           G3D_UTILS "RenderContext", 0, NULL));
  zxv_export("Shader", gdx_register(zxv_object(), G3D "Shader", 0,
                                    "com.badlogic.gdx.utils.Disposable"));
  zxv_export("Setter", gdx_register(zxv_object(), SHADERS "BaseShader.Setter",
                                    GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("GlobalSetter",
             gdx_register(zxv_bind(setter_base, zxv_boolean(1)),
                          SHADERS "BaseShader.GlobalSetter", GDX_MEMBER | GDX_STATIC,
                          SHADERS "BaseShader.Setter"));
  zxv_export("LocalSetter",
             gdx_register(zxv_bind(setter_base, zxv_boolean(0)),
                          SHADERS "BaseShader.LocalSetter", GDX_MEMBER | GDX_STATIC,
                          SHADERS "BaseShader.Setter"));
  zxv_export("BaseShader", gdx_register(zxv_bind(shader_base_new, zxv_null()),
                                        SHADERS "BaseShader", 0, G3D "Shader"));
  zx_value setters = setters_class();
  zx_value bones = gdx_register(
      zxv_bind(setter_bones_new, zxv_null()), SHADERS "DefaultShader.Setters.Bones",
      GDX_MEMBER | GDX_STATIC, SHADERS "BaseShader.LocalSetter");
  zx_value ambient =
      gdx_register(zxv_bind(setter_ambient_new, zxv_null()),
                   SHADERS "DefaultShader.Setters.ACubemap", GDX_MEMBER | GDX_STATIC,
                   SHADERS "BaseShader.LocalSetter");
  u_set(setters, "Bones", bones);
  u_set(setters, "ACubemap", ambient);
  u_set(shared, "setters", setters);
  zxv_export("Bones", bones);
  zxv_export("ACubemap", ambient);
  zxv_export("Setters", setters);
  zxv_export("DefaultShader", default_class(shared, SHADER_DEFAULT));
  zxv_export("DepthShader", default_class(shared, SHADER_DEPTH));
  zxv_export("Config", gdx_register(zxv_bind(depth_config_new, zxv_null()),
                                    SHADERS "DepthShader.Config",
                                    GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR,
                                    SHADERS "DefaultShader.Config"));
  zxv_export("ShaderProvider", gdx_register(zxv_object(), G3D_UTILS "ShaderProvider", 0,
                                            "com.badlogic.gdx.utils.Disposable"));
  zxv_export("BaseShaderProvider", gdx_register(u_bind(provider_new, shared, 0, 0),
                                                G3D_UTILS "BaseShaderProvider", 0,
                                                G3D_UTILS "ShaderProvider"));
  zxv_export("DefaultShaderProvider",
             gdx_register(u_bind(provider_new, shared, 1, 0),
                          G3D_UTILS "DefaultShaderProvider", GDX_DEFAULT_CTOR,
                          G3D_UTILS "BaseShaderProvider"));
  zxv_export("DepthShaderProvider",
             gdx_register(u_bind(provider_new, shared, 2, 0),
                          G3D_UTILS "DepthShaderProvider", GDX_DEFAULT_CTOR,
                          G3D_UTILS "BaseShaderProvider"));
  zxv_export("RenderableSorter",
             gdx_register(zxv_object(), G3D_UTILS "RenderableSorter", 0, NULL));
  zxv_export("DefaultRenderableSorter",
             gdx_register(zxv_bind(sorter_new, zxv_boolean(0)),
                          G3D_UTILS "DefaultRenderableSorter", GDX_DEFAULT_CTOR,
                          G3D_UTILS "RenderableSorter"));
  zxv_export("RenderableProvider",
             gdx_register(zxv_object(), G3D "RenderableProvider", 0, NULL));
  zxv_export("ModelBatch",
             gdx_register(zxv_bind(model_batch_new, shared), G3D "ModelBatch",
                          GDX_DEFAULT_CTOR, "com.badlogic.gdx.utils.Disposable"));
  zxv_export("MeshPool", gdx_register(zxv_object(), G3D "ModelCache.MeshPool",
                                      GDX_MEMBER | GDX_STATIC,
                                      "com.badlogic.gdx.utils.Disposable"));
  zx_value cache = cache_class();
  u_set(cache, "Sorter",
        gdx_register(zxv_bind(sorter_new, zxv_boolean(1)), G3D "ModelCache.Sorter",
                     GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR,
                     G3D_UTILS "RenderableSorter"));
  zxv_export("Sorter", u_get(cache, "Sorter"));
  u_set(cache, "SimpleMeshPool",
        gdx_register(
            zxv_bind(mesh_pool_new, zxv_boolean(0)), G3D "ModelCache.SimpleMeshPool",
            GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, G3D "ModelCache.MeshPool"));
  zxv_export("SimpleMeshPool", u_get(cache, "SimpleMeshPool"));
  u_set(cache, "TightMeshPool",
        gdx_register(
            zxv_bind(mesh_pool_new, zxv_boolean(1)), G3D "ModelCache.TightMeshPool",
            GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, G3D "ModelCache.MeshPool"));
  zxv_export("TightMeshPool", u_get(cache, "TightMeshPool"));
  zxv_export("ModelCache", cache);
  zxv_export("ShapeCache",
             gdx_register(zxv_bind(shape_cache_new, zxv_null()), G3D_UTILS "ShapeCache",
                          GDX_DEFAULT_CTOR, G3D "RenderableProvider"));
  zxv_export("ModelBuilder", model_builder_class());
  zxv_export(
      "BaseShapeBuilder",
      gdx_register(zxv_bind(outline_new, zxv_string(SHAPE_BUILDERS "BaseShapeBuilder")),
                   SHAPE_BUILDERS "BaseShapeBuilder", GDX_DEFAULT_CTOR, NULL));
  zx_value frustum =
      zxv_bind(outline_new, zxv_string(SHAPE_BUILDERS "FrustumShapeBuilder"));
  u_set(frustum, "build", zxv_bind(frustum_build, zxv_null()));
  zxv_export("FrustumShapeBuilder",
             gdx_register(frustum, SHAPE_BUILDERS "FrustumShapeBuilder",
                          GDX_DEFAULT_CTOR, SHAPE_BUILDERS "BaseShapeBuilder"));
  zx_value normals =
      zxv_bind(outline_new, zxv_string(SHAPE_BUILDERS "RenderableShapeBuilder"));
  u_set(normals, "buildNormals",
        zxv_bind(normals_build,
                 zxv_record("indices", zxv_array(), "vertices", zxv_array())));
  zxv_export("RenderableShapeBuilder",
             gdx_register(normals, SHAPE_BUILDERS "RenderableShapeBuilder",
                          GDX_DEFAULT_CTOR, SHAPE_BUILDERS "BaseShapeBuilder"));
}
