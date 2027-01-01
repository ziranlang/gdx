#include "../ui/components.h"
#include "type_registry.h"
#include "angles.h"

/* libGDX 1.14.2 shape drawing over GL20 (Apache-2.0). */
#include "immediate_mode.h"
#include "shape_renderer.h"

static void zx_module_init(void) {
  zxv_type_source(
      "interface ShapeColor {r:number;g:number;b:number;a:number;} interface ShapeXY "
      "{x:number;y:number;} interface ShapeXYZ {x:number;y:number;z:number;} interface "
      "ShapeKind {ordinal():number;getGlType():number;} "
      "export interface ImmediateModeRenderer {begin(matrix:unknown,type:number):void;"
      "color(color:ShapeColor):void;color(bits:number):void;color(r:number,g:number,b:"
      "number,a:number):void;texCoord(u:number,v:number):void;normal(x:number,y:number,"
      "z:number):void;vertex(x:number,y:number,z:number):void;flush():void;end():void;"
      "getNumVertices():number;getMaxVertices():number;dispose():void;} export declare "
      "const ImmediateModeRenderer:{}; "
      "export interface ImmediateModeRenderer20 extends ImmediateModeRenderer {"
      "setShader(shader:any):void;getShader():any;} export declare const "
      "ImmediateModeRenderer20:{new(normals:boolean,colors:boolean,textures:number):"
      "ImmediateModeRenderer20;new(maxVertices:number,normals:boolean,colors:boolean,"
      "textures:number,shader?:any):ImmediateModeRenderer20;createDefaultShader("
      "normals:"
      "boolean,colors:boolean,textures:number):any}; "
      "export interface ShapeRenderer {setColor(color:ShapeColor):void;setColor(r:"
      "number,g:number,b:number,a:number):void;getColor():any;updateMatrices():void;"
      "setProjectionMatrix(matrix:unknown):void;getProjectionMatrix():any;"
      "setTransformMatrix(matrix:unknown):void;getTransformMatrix():any;identity():"
      "void;"
      "translate(x:number,y:number,z:number):void;rotate(x:number,y:number,z:number,"
      "degrees:number):void;scale(x:number,y:number,z:number):void;setAutoShapeType("
      "enabled:boolean):void;begin(type?:ShapeKind|null):void;set(type:ShapeKind|null):"
      "void;end():void;flush():void;getCurrentType():any;isDrawing():boolean;"
      "getRenderer():ImmediateModeRenderer;dispose():void;point(x:number,y:number,z:"
      "number):void;line(from:ShapeXY,to:ShapeXY):void;line(x:number,y:number,x2:"
      "number,"
      "y2:number):void;line(x:number,y:number,x2:number,y2:number,c1:ShapeColor,c2:"
      "ShapeColor):void;line(x:number,y:number,z:number,x2:number,y2:number,z2:number):"
      "void;line(x:number,y:number,z:number,x2:number,y2:number,z2:number,c1:"
      "ShapeColor,"
      "c2:ShapeColor):void;curve(x1:number,y1:number,cx1:number,cy1:number,cx2:number,"
      "cy2:number,x2:number,y2:number,segments:number):void;triangle(x1:number,y1:"
      "number,x2:number,y2:number,x3:number,y3:number):void;triangle(x1:number,y1:"
      "number,x2:number,y2:number,x3:number,y3:number,c1:ShapeColor,c2:ShapeColor,c3:"
      "ShapeColor):void;rect(x:number,y:number,width:number,height:number):void;rect(x:"
      "number,y:number,width:number,height:number,c1:ShapeColor,c2:ShapeColor,c3:"
      "ShapeColor,c4:ShapeColor):void;rect(x:number,y:number,originX:number,originY:"
      "number,width:number,height:number,scaleX:number,scaleY:number,degrees:number):"
      "void;rect(x:number,y:number,originX:number,originY:number,width:number,height:"
      "number,scaleX:number,scaleY:number,degrees:number,c1:ShapeColor,c2:ShapeColor,"
      "c3:"
      "ShapeColor,c4:ShapeColor):void;rectLine(from:ShapeXY,to:ShapeXY,width:number):"
      "void;rectLine(x1:number,y1:number,x2:number,y2:number,width:number):void;"
      "rectLine(x1:number,y1:number,x2:number,y2:number,width:number,c1:ShapeColor,c2:"
      "ShapeColor):void;box(x:number,y:number,z:number,width:number,height:number,"
      "depth:"
      "number):void;x(point:ShapeXY,size:number):void;x(x:number,y:number,size:number):"
      "void;arc(x:number,y:number,radius:number,start:number,degrees:number,segments?:"
      "number):void;circle(x:number,y:number,radius:number,segments?:number):void;"
      "ellipse(x:number,y:number,width:number,height:number,segments?:number):void;"
      "ellipse(x:number,y:number,width:number,height:number,rotation:number,segments:"
      "number):void;ellipseRotated(x:number,y:number,width:number,height:number,"
      "rotation:number):void;cone(x:number,y:number,z:number,radius:number,height:"
      "number,"
      "segments?:number):void;polygon(vertices:number[],offset?:number,count?:number):"
      "void;polyline(vertices:number[],offset?:number,count?:number):void;} export "
      "declare const "
      "ShapeRenderer:{new(maxVertices?:number,shader?:any):ShapeRenderer};");
  zxv_export("ImmediateModeRenderer",
             gdx_register(zxv_object(), GLUTILS "ImmediateModeRenderer", 0, 0));
  zx_value immediate = zxv_bind(imm_new, zxv_null());
  u_set(immediate, "createDefaultShader", zxv_bind(imm_default_shader, zxv_null()));
  zxv_export("ImmediateModeRenderer20",
             gdx_register(immediate, GLUTILS "ImmediateModeRenderer20", 0, 0));
  zxv_export("ShapeRenderer", gdx_register(zxv_bind(shape_new, zxv_null()), SHAPE_NAME,
                                           GDX_DEFAULT_CTOR, 0));
}
