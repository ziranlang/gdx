#include <math.h>
#include <string.h>
#include "value.h"
#include "type_registry.h"
#include "charset_text.h"
#include "map_source.h"
#include "map_views.h"

/* Draws the maps that ziran/gdx/maps loads. */
static void zx_module_init(void) {
  zxv_type_source(
      "import type { SpriteCache } from \"./batches.c\";\n"
      "import type { MapLayer, MapObject, TiledMap, TiledMapImageLayer, "
      "TiledMapTileLayer } from \"./contracts.c\";\n"
      "import type { Rectangle } from \"./gdx.c\";\n"
      "import type { Matrix4 } from \"./math.c\";\n"
      "import type { OrthographicCamera } from \"./vector3.c\";\n"
      "export interface MapRenderer { setView(camera: OrthographicCamera): void; "
      "setView(projection: Matrix4, x: number, y: number, width: number, height: "
      "number): void; render(layers?: number[]): void; }\n"
      "export declare const MapRenderer: {};\n"
      "/** Assign renderObject to draw the objects of a map. */\n"
      "export interface TiledMapRenderer extends MapRenderer { renderObjects(layer: "
      "MapLayer): void; renderObject(object: MapObject): void; renderTileLayer(layer: "
      "TiledMapTileLayer): void; renderImageLayer(layer: TiledMapImageLayer): void; }\n"
      "export declare const TiledMapRenderer: {};\n"
      "export interface BatchTiledMapRenderer extends TiledMapRenderer { getMap(): "
      "TiledMap; setMap(map: TiledMap | null): void; getUnitScale(): number; "
      "getBatch(): any; "
      "getViewBounds(): Rectangle; renderMapLayer(layer: MapLayer): void; "
      "beginRender(): void; endRender(): void; dispose(): void; }\n"
      "interface BatchRendererClass<T> { new(map: TiledMap, unitScale?: number): T; "
      "new(map: TiledMap, batch: any): T; new(map: TiledMap, unitScale: number, batch: "
      "any): T; }\n"
      "/** Has no tiles of its own: assign renderTileLayer. */\n"
      "export declare const BatchTiledMapRenderer: "
      "BatchRendererClass<BatchTiledMapRenderer>;\n"
      "export interface OrthogonalTiledMapRenderer extends BatchTiledMapRenderer {}\n"
      "export declare const OrthogonalTiledMapRenderer: "
      "BatchRendererClass<OrthogonalTiledMapRenderer>;\n"
      "export interface IsometricTiledMapRenderer extends BatchTiledMapRenderer {}\n"
      "export declare const IsometricTiledMapRenderer: "
      "BatchRendererClass<IsometricTiledMapRenderer>;\n"
      "export interface IsometricStaggeredTiledMapRenderer extends "
      "BatchTiledMapRenderer {}\n"
      "export declare const IsometricStaggeredTiledMapRenderer: "
      "BatchRendererClass<IsometricStaggeredTiledMapRenderer>;\n"
      "export interface HexagonalTiledMapRenderer extends BatchTiledMapRenderer { "
      "getHexSideLength(): number; setHexSideLength(length: number): void; "
      "isStaggerAxisX(): boolean; setStaggerAxisX(across: boolean): void; "
      "isStaggerIndexEven(): boolean; setStaggerIndexEven(even: boolean): void; }\n"
      "export declare const HexagonalTiledMapRenderer: "
      "BatchRendererClass<HexagonalTiledMapRenderer>;\n"
      "/** Keeps the tiles around the view on the graphics card. */\n"
      "export interface OrthoCachedTiledMapRenderer extends TiledMapRenderer { "
      "invalidateCache(): void; isCached(): boolean; setOverCache(part: number): void; "
      "setMaxTileSize(width: number, height: number): void; setBlending(blending: "
      "boolean): void; getSpriteCache(): SpriteCache; dispose(): void; }\n"
      "export declare const OrthoCachedTiledMapRenderer: { new(map: TiledMap, "
      "unitScale?: number, cacheSize?: number): OrthoCachedTiledMapRenderer; };\n");
  zxv_export("MapRenderer",
             gdx_register(zxv_object(), MAP_PACKAGE "MapRenderer", 0, NULL));
  zxv_export("TiledMapRenderer",
             gdx_register(zxv_object(), MAP_PACKAGE "tiled.TiledMapRenderer", 0,
                          MAP_PACKAGE "MapRenderer"));
  zxv_export("BatchTiledMapRenderer", view_class(DRAW_BATCH));
  zxv_export("OrthogonalTiledMapRenderer", view_class(DRAW_ORTHOGONAL));
  zxv_export("IsometricTiledMapRenderer", view_class(DRAW_ISOMETRIC));
  zxv_export("IsometricStaggeredTiledMapRenderer", view_class(DRAW_STAGGERED));
  zxv_export("HexagonalTiledMapRenderer", view_class(DRAW_HEXAGONAL));
  zxv_export("OrthoCachedTiledMapRenderer", view_class(DRAW_CACHED));
}
