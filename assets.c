#include <stdio.h>
#include <string.h>
#include "value.h"
#include "type_registry.h"
#include "charset_text.h"
#include "message_text.h"
#include "asset_loaders.h"
#include "model_loaders.h"

/* Loading files in the background of a game, one after another and once each. */
static zx_value manager_new(zx_value context, zx_value args) {
  zx_value resolver = u_at(args, 0), wanted = u_at(args, 1);
  if (u_is_undefined(resolver)) {
    resolver = zxv_call0(zxv_import("./files.c", "InternalFileHandleResolver"));
  }
  zx_value self = zxv_object();
  u_set(self, "_resolver", resolver);
  u_set(self, "_assets", zxv_new_map(zxv_undefined()));
  u_set(self, "_groups", zxv_array());
  u_set(self, "_loaders", zxv_new_map(zxv_undefined()));
  u_set(self, "_types", asset_map());
  u_set(self, "_needs", asset_map());
  u_set(self, "_queue", zxv_array());
  u_set(self, "_tasks", zxv_array());
  u_set(self, "_heard", zxv_null());
  u_set(self, "_log",
        zxv_call2(zxv_import("./contracts.c", "Logger"), zxv_string("AssetManager"),
                  zxv_number(0)));
  u_set(self, "_executor", async_new(zxv_null(), zxv_list(zxv_number(1))));
  u_number(self, "_loaded", 0);
  u_number(self, "_toLoad", 0);
  u_number(self, "_peak", 0);

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    const struct {
      const char *name;
      int op;
    } methods[] = {{"load", MANAGER_LOAD},
                   {"get", MANAGER_GET},
                   {"getAll", MANAGER_GET_ALL},
                   {"contains", MANAGER_CONTAINS},
                   {"unload", MANAGER_UNLOAD},
                   {"containsAsset", MANAGER_CONTAINS_ASSET},
                   {"getAssetFileName", MANAGER_FILE_NAME},
                   {"isLoaded", MANAGER_IS_LOADED},
                   {"getLoader", MANAGER_GET_LOADER},
                   {"setLoader", MANAGER_SET_LOADER},
                   {"update", MANAGER_UPDATE},
                   {"isFinished", MANAGER_FINISHED},
                   {"finishLoading", MANAGER_FINISH},
                   {"finishLoadingAsset", MANAGER_FINISH_ASSET},
                   {"getLoadedAssets", MANAGER_LOADED_COUNT},
                   {"getQueuedAssets", MANAGER_QUEUED_COUNT},
                   {"getProgress", MANAGER_PROGRESS},
                   {"setErrorListener", MANAGER_LISTENER},
                   {"dispose", MANAGER_DISPOSE},
                   {"clear", MANAGER_CLEAR},
                   {"getLogger", MANAGER_LOGGER},
                   {"setLogger", MANAGER_SET_LOGGER},
                   {"getReferenceCount", MANAGER_REFERENCES},
                   {"setReferenceCount", MANAGER_SET_REFERENCES},
                   {"getDiagnostics", MANAGER_DIAGNOSTICS},
                   {"getAssetNames", MANAGER_NAMES},
                   {"getDependencies", MANAGER_DEPENDENCIES},
                   {"getAssetType", MANAGER_TYPE},
                   {"getFileHandleResolver", MANAGER_RESOLVER}};

    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i].name, manager_call, methods[i].op, 0);
    }
    gdx_implement(shared, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(shared, MANAGER_NAME);
  }
  zxv_set_prototype(self, shared);

  if (u_is_undefined(wanted) || zxv_truth(wanted)) {
    loader_defaults(self, resolver);
  }

  return self;
}

/* Parameters that hold no more than what to call after loading. */
static zx_value parameters_new(zx_value name, zx_value args) {
  zx_value self = zxv_record("loadedCallback", zxv_null()), first = u_at(args, 0),
           second = u_at(args, 1);
  if (u_is(name, "I18NBundleLoader.I18NBundleParameter")) {
    u_set(self, "locale", u_is_undefined(first) ? zxv_null() : first);
    u_set(self, "encoding", u_is_undefined(second) ? zxv_null() : second);
  }
  gdx_implement(self, PARAMETERS_NAME);
  zx_value full = zxv_length(name) ? zxv_concat(zxv_string(ASSET_LOADERS), name)
                                   : zxv_string(PARAMETERS_NAME);
  zxv_set(self, gdx_marker(full), zxv_boolean(1));
  u_set(self, "__gdxConcreteClass", full);
  return self;
}

static zx_value holder_new(zx_value context, zx_value args) {
  return zxv_object();
}

static zx_value holder_class(const char *name) {
  return gdx_register(zxv_bind(holder_new, zxv_null()), name,
                      GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL);
}

static zx_value parameters_class(const char *name, const char *full) {
  return gdx_register(zxv_bind(parameters_new, zxv_string(name)), full,
                      GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, PARAMETERS_NAME);
}

static void zx_module_init(void) {
  zxv_type_source(
      "import type { GdxArray } from \"./collections.c\";\n"
      "import type { Logger, ShaderProgram, TextureAtlas, PolygonRegion, TextureRegion "
      "} from \"./contracts.c\";\n"
      "import type { FileHandle, FileHandleResolver } from \"./files.c\";\n"
      "import type { Texture } from \"./game.c\";\n"
      "import type { Pixmap } from \"./pixmaps.c\";\n"
      "import type { Cubemap } from \"./textures.c\";\n"
      "import type { BitmapFont, ParticleEffect, TextureParameter, CubemapParameter, "
      "BitmapFontParameter, Model, ModelData, ModelParameters, ObjLoaderParameters, "
      "JsonValue, TextureAtlasParameter, ParticleEffectParameter, "
      "ShaderProgramParameter, SkinParameter, PolygonRegionParameters } from "
      "\"./records.c\";\n"
      "import type { Skin } from \"./scene.c\";\n"
      "import type { I18NBundle, Locale } from \"./i18n.c\";\n"
      "/** A class to load. */\n"
      "type AssetClass<T> = new (...values: any[]) => T;\n"
      "type Loaded = ((manager: AssetManager, name: string, type: any) => void) | { "
      "finishedLoading(manager: AssetManager, name: string, type: any): void };\n"
      "export interface LoadedCallback { finishedLoading(manager: AssetManager, name: "
      "string, type: any): void; }\n"
      "export declare const LoadedCallback: {};\n"
      "export type OnLoaded = LoadedCallback | ((manager: AssetManager, name: string, "
      "type: any) => void); export interface AssetLoaderParameters<T = any> { "
      "loadedCallback: OnLoaded | null; }\n"
      "export declare const AssetLoaderParameters: { new<T = any>(): "
      "AssetLoaderParameters<T>; readonly LoadedCallback: {}; };\n"
      "export interface AssetDescriptor<T = any> { readonly fileName: string; readonly "
      "type: any; readonly params: any; file: FileHandle | null; toString(): string; "
      "}\n"
      "export declare const AssetDescriptor: { new<T = any>(file: string | FileHandle, "
      "type: any, params?: any): AssetDescriptor<T>; };\n"
      "export interface AssetErrorListener { error(asset: AssetDescriptor, problem: "
      "any): void; }\n"
      "export declare const AssetErrorListener: {};\n"
      "/** Loads files one after another, a step at each update(). Things that several "
      "assets use are loaded once. */\n"
      "export interface AssetManager { load(name: string, type: any, params?: any): "
      "void; load(asset: AssetDescriptor): void; update(milliseconds?: number): "
      "boolean; isFinished(): boolean; finishLoading(): void; "
      "finishLoadingAsset(asset: string | AssetDescriptor): any; get(name: string, "
      "required?: boolean): any; get<T = any>(name: string, type: AssetClass<T>, "
      "required?: boolean): T; get(name: string, type: unknown, required?: boolean): "
      "any; "
      "get<T = any>(asset: AssetDescriptor<T>): T; getAll<T>(type: any, out: "
      "GdxArray<T>): GdxArray<T>; contains(name: string, type?: any): boolean; "
      "isLoaded(asset: string | AssetDescriptor, type?: any): boolean; unload(name: "
      "string): void; containsAsset(asset: any): boolean; getAssetFileName(asset: "
      "any): string | null; getLoader(type: any, name?: string): AssetLoader; "
      "setLoader(type: any, loader: AssetLoader): void; setLoader(type: any, suffix: "
      "string | null, loader: AssetLoader): void; getLoadedAssets(): number; "
      "getQueuedAssets(): number; getProgress(): number; setErrorListener(listener: "
      "any): void; getLogger(): Logger; setLogger(logger: Logger): void; "
      "getReferenceCount(name: string): number; setReferenceCount(name: string, count: "
      "number): void; getDiagnostics(): string; getAssetNames(): GdxArray<string>; "
      "getDependencies(name: string): GdxArray<string>; getAssetType(name: string): "
      "any; getFileHandleResolver(): FileHandleResolver; clear(): void; dispose(): "
      "void; }\n"
      "export declare const AssetManager: { new(resolver?: FileHandleResolver | null, "
      "defaultLoaders?: boolean): AssetManager; };\n"
      "/** Assign the methods to load assets of another kind. */\n"
      "export interface AssetLoader<T = any, P = any> { resolve(name: string): "
      "FileHandle; "
      "getDependencies(name: string, file: FileHandle, params: any): "
      "GdxArray<AssetDescriptor>; }\n"
      "export interface SynchronousAssetLoader<T = any, P = any> extends "
      "AssetLoader<T, P> { "
      "load(manager: AssetManager, name: string, file: FileHandle, params: any): T; }\n"
      "export interface AsynchronousAssetLoader<T = any, P = any> extends "
      "AssetLoader<T, P> { "
      "loadAsync(manager: AssetManager, name: string, file: FileHandle, params: any): "
      "void; loadSync(manager: AssetManager, name: string, file: FileHandle, params: "
      "any): T; unloadAsync(manager: AssetManager, name: string, file: FileHandle, "
      "params: any): void; }\n"
      "export declare const AssetLoader: { new<T = any, P = any>(resolver: "
      "FileHandleResolver | null): "
      "AssetLoader<T, P> };\n"
      "export declare const SynchronousAssetLoader: { new<T = any, P = any>(resolver: "
      "FileHandleResolver "
      "| null): SynchronousAssetLoader<T, P> };\n"
      "export declare const AsynchronousAssetLoader: { new<T = any, P = any>(resolver: "
      "FileHandleResolver | null): AsynchronousAssetLoader<T, P> };\n"
      "export interface TextureLoader extends AsynchronousAssetLoader<Texture> {}\n"
      "export declare const TextureLoader: { new(resolver: FileHandleResolver | null): "
      "TextureLoader };\n"
      "export interface PixmapLoader extends AsynchronousAssetLoader<Pixmap> {}\n"
      "export declare const PixmapLoader: { new(resolver: FileHandleResolver | null): "
      "PixmapLoader };\n"
      "export interface CubemapLoader extends AsynchronousAssetLoader<Cubemap> {}\n"
      "export declare const CubemapLoader: { new(resolver: FileHandleResolver | null): "
      "CubemapLoader };\n"
      "export interface BitmapFontLoader extends AsynchronousAssetLoader<BitmapFont> "
      "{}\n"
      "export declare const BitmapFontLoader: { new(resolver: FileHandleResolver | "
      "null): BitmapFontLoader };\n"
      "export interface ShaderProgramLoader extends "
      "AsynchronousAssetLoader<ShaderProgram> {}\n"
      "export declare const ShaderProgramLoader: { new(resolver: FileHandleResolver | "
      "null, vertexEnd?: string, fragmentEnd?: string): ShaderProgramLoader };\n"
      "export interface SkinLoader extends AsynchronousAssetLoader<Skin> {}\n"
      "export declare const SkinLoader: { new(resolver: FileHandleResolver | null): "
      "SkinLoader };\n"
      "export interface SoundLoader extends AsynchronousAssetLoader {}\n"
      "export declare const SoundLoader: { new(resolver: FileHandleResolver | null): "
      "SoundLoader };\n"
      "export interface MusicLoader extends AsynchronousAssetLoader {}\n"
      "export declare const MusicLoader: { new(resolver: FileHandleResolver | null): "
      "MusicLoader };\n"
      "export interface I18NBundleLoader extends AsynchronousAssetLoader<I18NBundle> "
      "{}\n"
      "export declare const I18NBundleLoader: { new(resolver: FileHandleResolver | "
      "null): I18NBundleLoader };\n"
      "export interface TextureAtlasLoader extends "
      "SynchronousAssetLoader<TextureAtlas> {}\n"
      "export declare const TextureAtlasLoader: { new(resolver: FileHandleResolver | "
      "null): TextureAtlasLoader };\n"
      "export interface ParticleEffectLoader extends "
      "SynchronousAssetLoader<ParticleEffect> {}\n"
      "export declare const ParticleEffectLoader: { new(resolver: FileHandleResolver | "
      "null): ParticleEffectLoader };\n"
      "export interface PolygonRegionLoader extends AssetLoader { load(manager: "
      "AssetManager, name: string, file: FileHandle, params: any): PolygonRegion; "
      "load(region: TextureRegion, file: FileHandle): PolygonRegion; }\n"
      "export declare const PolygonRegionLoader: { new(resolver?: FileHandleResolver | "
      "null): PolygonRegionLoader };\n"
      "interface TextureSource { load(name: string): any; }\n"
      "/** Loads 3D models. Assign loadModelData to read another format. */\n"
      "export interface ModelLoader<P = ModelParameters> extends "
      "AsynchronousAssetLoader<Model> { loadModelData(file: FileHandle, params?: P | "
      "null): ModelData; "
      "loadModel(file: FileHandle, textures: TextureSource, params?: P | null): Model; "
      "loadModel(file: FileHandle, params?: P | null): Model; }\n"
      "export declare const ModelLoader: { new<P = ModelParameters>(resolver: "
      "FileHandleResolver | null): "
      "ModelLoader<P> };\n"
      "export interface G3dModelLoader extends ModelLoader { parseModel(file: "
      "FileHandle): ModelData; }\n"
      "export declare const G3dModelLoader: { new(reader: { parse(file: any): "
      "JsonValue }, "
      "resolver?: FileHandleResolver | null): G3dModelLoader; readonly VERSION_HI: "
      "number; readonly VERSION_LO: number; };\n"
      "export interface ObjLoader extends ModelLoader<ObjLoaderParameters> { "
      "loadModel(file: FileHandle, textures: TextureSource, params?: "
      "ObjLoaderParameters | null): Model; "
      "loadModel(file: FileHandle, params?: ObjLoaderParameters | boolean | null): "
      "Model; }\n"
      "export declare const ObjLoader: { new(resolver?: FileHandleResolver | null): "
      "ObjLoader; logWarning: boolean; };\n"
      "export type TextureLoaderInfo = object;\n"
      "export type CubemapLoaderInfo = object;\n"
      "export declare const TextureLoaderInfo: { new(): object };\n"
      "export declare const CubemapLoaderInfo: { new(): object };\n"
      "export interface PixmapParameter extends AssetLoaderParameters {}\n"
      "export declare const PixmapParameter: { new(): PixmapParameter };\n"
      "export interface SoundParameter extends AssetLoaderParameters {}\n"
      "export declare const SoundParameter: { new(): SoundParameter };\n"
      "export interface MusicParameter extends AssetLoaderParameters {}\n"
      "export declare const MusicParameter: { new(): MusicParameter };\n"
      "export interface I18NBundleParameter extends AssetLoaderParameters { readonly "
      "locale: any; readonly encoding: string; }\n"
      "export declare const I18NBundleParameter: { new(locale?: Locale | null, "
      "encoding?: string | null): I18NBundleParameter };\n"
      "export interface AsyncResult<T = any> { isDone(): boolean; get(): T; }\n"
      "export declare const AsyncResult: {};\n"
      "export interface AsyncTask<T = any> { call(): T; }\n"
      "export declare const AsyncTask: {};\n"
      "/** Runs each task at once, on the calling thread. */\n"
      "export interface AsyncExecutor { submit(task: any): AsyncResult; dispose(): "
      "void; }\n"
      "export declare const AsyncExecutor: { new(maxConcurrent: number, name?: "
      "string): AsyncExecutor };\n"
      "export interface ThreadUtils {}\n"
      "export declare const ThreadUtils: { new(): ThreadUtils; yield(): void };\n");
  zxv_export("AsyncExecutor", gdx_register(zxv_bind(async_new, zxv_null()),
                                           ASYNC_NAME "AsyncExecutor", 0, NULL));
  zxv_export("AsyncResult",
             gdx_register(zxv_object(), ASYNC_NAME "AsyncResult", 0, NULL));
  zxv_export("AsyncTask", gdx_register(zxv_object(), ASYNC_NAME "AsyncTask", 0, NULL));
  zxv_export("ThreadUtils", async_threads());
  zxv_export("AssetManager", gdx_register(zxv_bind(manager_new, zxv_null()),
                                          MANAGER_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("AssetDescriptor", gdx_register(zxv_bind(descriptor_new, zxv_null()),
                                             DESCRIPTOR_NAME, 0, NULL));
  zxv_export("AssetErrorListener",
             gdx_register(zxv_object(), ASSETS_NAME "AssetErrorListener", 0, NULL));
  zx_value heard = gdx_register(zxv_object(), PARAMETERS_NAME ".LoadedCallback",
                                GDX_MEMBER | GDX_STATIC, NULL),
           parameters = gdx_register(zxv_bind(parameters_new, zxv_string("")),
                                     PARAMETERS_NAME, GDX_DEFAULT_CTOR, NULL);
  u_set(parameters, "LoadedCallback", heard);
  zxv_export("LoadedCallback", heard);
  zxv_export("AssetLoaderParameters", parameters);
  zxv_export("AssetLoader", loader_class(LOAD_ANY));
  zxv_export("SynchronousAssetLoader", loader_class(LOAD_SYNC));
  zxv_export("AsynchronousAssetLoader", loader_class(LOAD_ASYNC));
  zxv_export("TextureLoader", loader_class(LOAD_TEXTURE));
  zxv_export("PixmapLoader", loader_class(LOAD_PIXMAP));
  zxv_export("CubemapLoader", loader_class(LOAD_CUBEMAP));
  zxv_export("BitmapFontLoader", loader_class(LOAD_FONT));
  zxv_export("ShaderProgramLoader", loader_class(LOAD_SHADER));
  zxv_export("SkinLoader", loader_class(LOAD_SKIN));
  zxv_export("SoundLoader", loader_class(LOAD_SOUND));
  zxv_export("MusicLoader", loader_class(LOAD_MUSIC));
  zxv_export("I18NBundleLoader", loader_class(LOAD_BUNDLE));
  zxv_export("TextureAtlasLoader", loader_class(LOAD_ATLAS));
  zxv_export("ParticleEffectLoader", loader_class(LOAD_EFFECT));
  zxv_export("PolygonRegionLoader", loader_class(LOAD_POLYGON));
  zxv_export("ModelLoader", model_loader_class(MODEL_ANY));
  zxv_export("G3dModelLoader", model_loader_class(MODEL_JSON));
  zxv_export("ObjLoader", model_loader_class(MODEL_OBJ));
  zxv_export("TextureLoaderInfo",
             holder_class(ASSET_LOADERS "TextureLoader.TextureLoaderInfo"));
  zxv_export("CubemapLoaderInfo",
             holder_class(ASSET_LOADERS "CubemapLoader.CubemapLoaderInfo"));
  zxv_export("PixmapParameter",
             parameters_class("PixmapLoader.PixmapParameter",
                              ASSET_LOADERS "PixmapLoader.PixmapParameter"));
  zxv_export("SoundParameter",
             parameters_class("SoundLoader.SoundParameter",
                              ASSET_LOADERS "SoundLoader.SoundParameter"));
  zxv_export("MusicParameter",
             parameters_class("MusicLoader.MusicParameter",
                              ASSET_LOADERS "MusicLoader.MusicParameter"));
  zxv_export("I18NBundleParameter",
             parameters_class("I18NBundleLoader.I18NBundleParameter",
                              ASSET_LOADERS "I18NBundleLoader.I18NBundleParameter"));
}
