#include <math.h>
#include <stdio.h>
#include <string.h>
#include "value.h"
#include "type_registry.h"
#include "file_paths.h"
#include "tide_loader.h"

/* Maps made with Tiled or tIDE, and the tiles that move. */
static zx_value map_interface(const char *name, int flags) {
  return gdx_register(zxv_object(), name, flags, NULL);
}

static void zx_module_init(void) {
  zxv_type_source(
      "import type { AssetDescriptor, AssetLoaderParameters, AssetManager, "
      "AsynchronousAssetLoader, SynchronousAssetLoader } from \"./assets.c\";\n"
      "import type { IntArray } from \"./arrays.c\";\n"
      "import type { GdxArray, IntMap, ObjectMap } from \"./collections.c\";\n"
      "import type { BlendMode, MapObject, MapObjects, MapProperties, "
      "StaticTiledMapTile, TextureAtlas, TextureRegion, TiledMap, TiledMapTile, "
      "TiledMapTileSet } from \"./contracts.c\";\n"
      "import type { FileHandle, FileHandleResolver } from \"./files.c\";\n"
      "import type { Texture } from \"./game.c\";\n"
      "import type { Element, JsonValue, Parameters as MapParameters } from "
      "\"./records.c\";\n"
      "/** Finds the picture that a map names. */\n"
      "export interface ImageResolver { getImage(name: string): any; }\n"
      "export declare const ImageResolver: {};\n"
      "export type DirectImageResolver = ImageResolver;\n"
      "export type AssetManagerImageResolver = ImageResolver;\n"
      "export type TextureAtlasImageResolver = ImageResolver;\n"
      "export declare const DirectImageResolver: { new(images: ObjectMap<string, "
      "Texture>): ImageResolver; };\n"
      "export declare const AssetManagerImageResolver: { new(manager: AssetManager): "
      "ImageResolver; };\n"
      "export declare const TextureAtlasImageResolver: { new(atlas: TextureAtlas): "
      "ImageResolver; };\n"
      "export interface AtlasResolver extends ImageResolver { getAtlas(): any; }\n"
      "/** A tile that shows one frame after another. Every animated tile follows one "
      "clock. */\n"
      "export interface AnimatedTiledMapTile extends TiledMapTile { "
      "getCurrentFrameIndex(): number; getCurrentFrame(): any; "
      "getAnimationIntervals(): number[]; setAnimationIntervals(intervals: number[]): "
      "void; getFrameTiles(): any[]; }\n"
      "export declare const AnimatedTiledMapTile: { new(interval: number | IntArray, "
      "frames: GdxArray<any>): AnimatedTiledMapTile; updateAnimationBaseTime(): void; "
      "};\n"
      "export interface BaseTiledMapLoader<P = any> extends "
      "AsynchronousAssetLoader<TiledMap> { "
      "getIdToObject(): any; }\n"
      "export declare const BaseTiledMapLoader: { new<P = any>(resolver: "
      "FileHandleResolver | "
      "null): BaseTiledMapLoader<P>; tiledColorToLibGDXColor(color: string): string; "
      "};\n"
      "export interface BaseTmxMapLoader<P = any> extends BaseTiledMapLoader { "
      "loadTileSet(element: Element, file: FileHandle, images: ImageResolver): "
      "TiledMapTileSet; }\n"
      "export declare const BaseTmxMapLoader: { new<P = any>(resolver: "
      "FileHandleResolver | "
      "null): BaseTmxMapLoader<P>; getTileIds(element: Element, width: number, height: "
      "number): number[]; };\n"
      "export interface BaseTmjMapLoader<P = any> extends BaseTiledMapLoader { "
      "loadTileSet(element: JsonValue, file: FileHandle, images: ImageResolver): "
      "TiledMapTileSet; }\n"
      "export declare const BaseTmjMapLoader: { new<P = any>(resolver: "
      "FileHandleResolver | "
      "null): BaseTmjMapLoader<P>; getTileIds(element: JsonValue, width: number, "
      "height: "
      "number): number[]; };\n"
      "interface MapFiles { load(name: string, params?: MapParameters): TiledMap; }\n"
      "interface TilesetFiles { loadTileset(name: string, params?: MapParameters): "
      "TiledMapTileSet; }\n"
      "/** Loads .tmx files, the XML of Tiled. */\n"
      "export interface TmxMapLoader extends BaseTmxMapLoader, MapFiles, TilesetFiles "
      "{}\n"
      "export declare const TmxMapLoader: { new(resolver?: FileHandleResolver | null): "
      "TmxMapLoader; };\n"
      "/** Loads .tmj files, the JSON of Tiled. */\n"
      "export interface TmjMapLoader extends BaseTmjMapLoader, MapFiles, TilesetFiles "
      "{}\n"
      "export declare const TmjMapLoader: { new(resolver?: FileHandleResolver | null): "
      "TmjMapLoader; };\n"
      "interface AtlasResolvers { readonly DirectAtlasResolver: { new(atlas: "
      "TextureAtlas): AtlasResolver; }; readonly AssetManagerAtlasResolver: { "
      "new(manager: AssetManager, name: string): AtlasResolver; }; }\n"
      "/** Loads a map whose tiles are in the atlas that its 'atlas' property names. "
      "*/\n"
      "export interface AtlasTmxMapLoader extends BaseTmxMapLoader, MapFiles {}\n"
      "export declare const AtlasTmxMapLoader: { new(resolver?: FileHandleResolver | "
      "null): AtlasTmxMapLoader; } & AtlasResolvers;\n"
      "export interface AtlasTmjMapLoader extends BaseTmjMapLoader, MapFiles {}\n"
      "export declare const AtlasTmjMapLoader: { new(resolver?: FileHandleResolver | "
      "null): AtlasTmjMapLoader; } & AtlasResolvers;\n"
      "/** Loads any map of Tiled, with or without an atlas. */\n"
      "export interface TiledMapLoader extends AsynchronousAssetLoader<TiledMap>, "
      "MapFiles {}\n"
      "export declare const TiledMapLoader: { new(resolver?: FileHandleResolver | "
      "null): TiledMapLoader; };\n"
      "/** Loads .tide files. */\n"
      "export interface TideMapLoader extends SynchronousAssetLoader<TiledMap> { "
      "load(name: string): TiledMap; load(manager: AssetManager, name: string, file: "
      "FileHandle, params: any): TiledMap; }\n"
      "export declare const TideMapLoader: { new(resolver?: FileHandleResolver | "
      "null): TideMapLoader; };\n"
      "export interface Parameters extends AssetLoaderParameters {}\n"
      "export declare const Parameters: { new(): Parameters; };\n");
  zxv_export("ImageResolver", map_interface(RESOLVER, 0));
  zxv_export("DirectImageResolver", resolver_class(RESOLVE_TEXTURES));
  zxv_export("AssetManagerImageResolver", resolver_class(RESOLVE_MANAGER));
  zxv_export("TextureAtlasImageResolver", resolver_class(RESOLVE_ATLAS));
  zxv_export("AnimatedTiledMapTile", animated_class());
  zxv_export("BaseTiledMapLoader", map_loader_class(MAPS_BASE));
  zxv_export("BaseTmxMapLoader", map_loader_class(MAPS_BASE_XML));
  zxv_export("BaseTmjMapLoader", map_loader_class(MAPS_BASE_JSON));
  zxv_export("TmxMapLoader", map_loader_class(MAPS_XML));
  zxv_export("TmjMapLoader", map_loader_class(MAPS_JSON));
  zxv_export("AtlasTmxMapLoader", map_loader_class(MAPS_ATLAS_XML));
  zxv_export("AtlasTmjMapLoader", map_loader_class(MAPS_ATLAS_JSON));
  zxv_export("TiledMapLoader", map_loader_class(MAPS_ANY));
  zxv_export("TideMapLoader",
             gdx_register(zxv_bind(tide_new, zxv_null()), TIDE, GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.assets.loaders.SynchronousAssetLoader"));
  zxv_export("Parameters",
             gdx_register(zxv_bind(tide_parameters, zxv_null()), TIDE ".Parameters",
                          GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.assets.AssetLoaderParameters"));
}
