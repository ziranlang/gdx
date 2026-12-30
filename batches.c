#include "../ui/components.h"
#include "type_registry.h"
#include "angles.h"
#include "value.h"

/* libGDX 1.14.2 sprite, polygon and cached batches over GL20 (Apache-2.0). */
#include "gl_vertices.h"
#include "batch_quad.h"
#include "batch_shaders.h"
#include "sprite_batch.h"
#include "sprite_cache.h"
#include "repeated_polygon.h"

static zx_value batch_class(zx_value statics, int kind) {
  return zxv_bind(batch_new, zxv_list(statics, zxv_number(kind)));
}

static void zx_module_init(void) {
  zxv_type_source(
#include "batch_types.h"
      "export interface SpriteBatch extends Batch {renderCalls:number;totalRenderCalls:"
      "number;maxSpritesInBatch:number;} export declare const SpriteBatch:{new(size?:"
      "number,shader?:any):SpriteBatch;createDefaultShader():any;defaultVertexDataType:"
      "any;overrideVertexType:any}; "
      "export interface CpuSpriteBatch extends SpriteBatch {"
      "flushAndSyncTransformMatrix():void;} export declare const CpuSpriteBatch:{new("
      "size?:number,shader?:any):CpuSpriteBatch}; "
      "export interface PolygonSpriteBatch extends PolygonBatch {renderCalls:number;"
      "totalRenderCalls:number;maxTrianglesInBatch:number;} export declare const "
      "PolygonSpriteBatch:{new(size?:number):PolygonSpriteBatch;new(size:number,"
      "shader:any):PolygonSpriteBatch;new(maxVertices:number,maxTriangles:number,"
      "shader:any):PolygonSpriteBatch}; "
      "export interface SpriteCache {renderCalls:number;totalRenderCalls:number;"
      "beginCache(id?:number):void;endCache():number;clear():void;add(sprite:any):void;"
      "add(image:any,x:number,y:number):void;add(image:any,vertices:number[],offset:"
      "number,length:number):void;add(region:any,x:number,y:number,width:number,height:"
      "number):void;add(image:any,x:number,y:number,srcX:number,srcY:number,srcWidth:"
      "number,srcHeight:number):void;add(image:any,x:number,y:number,a:number,b:number,"
      "c:number,d:number,e:number,f:number,g:number):void;add(image:any,x:number,y:"
      "number,width:number,height:number,srcX:number,srcY:number,srcWidth:number,"
      "srcHeight:number,flipX:boolean,flipY:boolean):void;add(image:any,x:number,y:"
      "number,originX:number,originY:number,width:number,height:number,scaleX:number,"
      "scaleY:number,degrees:number,srcX:number,srcY:number,srcWidth:number,srcHeight:"
      "number,flipX:boolean,flipY:boolean):void;begin():void;end():void;draw(id:number)"
      ":"
      "void;draw(id:number,offset:number,length:number):void;dispose():void;isDrawing()"
      ":"
      "boolean;setColor(color:{r:number;g:number;b:number;a:number}):void;setColor(r:"
      "number,g:number,b:number,a:number):void;getColor():any;setPackedColor(bits:"
      "number):void;getPackedColor():number;getProjectionMatrix():any;"
      "getTransformMatrix():any;setProjectionMatrix(matrix:unknown):void;"
      "setTransformMatrix(matrix:unknown):void;setShader(shader:any):void;"
      "getCustomShader():any;} export declare const SpriteCache:{new():SpriteCache;new("
      "size:number,useIndices:boolean):SpriteCache;new(size:number,shader:any,"
      "useIndices:boolean):SpriteCache};\n"
      "/** Fills a polygon with copies of a region. */\n"
      "export interface RepeatablePolygonSprite { x: number; y: number; "
      "setPolygon(region: any, vertices: number[], density?: number): void; "
      "draw(batch: PolygonSpriteBatch): void; setColor(color: any): void; "
      "setPosition(x: number, y: number): void; }\n"
      "export declare const RepeatablePolygonSprite: { new(): "
      "RepeatablePolygonSprite; };\n");
  zxv_export("RepeatablePolygonSprite",
             gdx_register(zxv_bind(repeated_new, zxv_null()), REPEATED_NAME,
                          GDX_DEFAULT_CTOR, NULL));
  zx_value statics = zxv_list(zxv_null(), zxv_number(BATCH_SPRITE));
  zx_value sprite = zxv_bind(batch_new, statics);
  zxv_set(statics, zxv_number(0), sprite);
  u_set(sprite, "defaultVertexDataType",
        u_get(zxv_import("./contracts.c", "VertexDataType"), "VertexBufferObject"));
  u_set(sprite, "overrideVertexType", zxv_null());
  u_set(sprite, "createDefaultShader", zxv_bind(batch_default_shader, zxv_null()));
  zxv_export("SpriteBatch",
             gdx_register(sprite, G2D "SpriteBatch", GDX_DEFAULT_CTOR, 0));
  zxv_export("CpuSpriteBatch",
             gdx_register(batch_class(sprite, BATCH_CPU), G2D "CpuSpriteBatch",
                          GDX_DEFAULT_CTOR, G2D "SpriteBatch"));
  zxv_export("PolygonSpriteBatch",
             gdx_register(batch_class(sprite, BATCH_POLYGON), G2D "PolygonSpriteBatch",
                          GDX_DEFAULT_CTOR, 0));
  zxv_export("SpriteCache", gdx_register(zxv_bind(cache_new, zxv_null()),
                                         G2D "SpriteCache", GDX_DEFAULT_CTOR, 0));
}
