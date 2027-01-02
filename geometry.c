#include "geometry_types.h"
#include "value.h"
#include "type_registry.h"
#include "angles.h"
#include "paths.h"
#include "intersector.h"
#include "float_text.h"
#include "../math/ziran_vector3.h"

enum { SH_CIRCLE, SH_ELLIPSE, SH_GRID2, SH_GRID3 };

enum {
  SH_SET,
  SH_POSITION,
  SH_X,
  SH_Y,
  SH_RADIUS,
  SH_SIZE,
  SH_CONTAINS,
  SH_OVERLAPS,
  SH_AREA,
  SH_CIRCUMFERENCE,
  SH_EQUAL,
  SH_HASH,
  SH_ADD,
  SH_SUB,
  SH_COPY,
  SH_DISTANCE,
  SH_DISTANCE2
};

static zx_value shape_string(zx_value self, zx_value args) {
  int kind = u_num(self, "__gdxShape");
  if (kind == SH_ELLIPSE) {
    return gdx_float_fields(self, gdx_bounds_fields, 4, "[", "]");
  }
  if (kind == SH_CIRCLE) {
    const char *fields[] = {"x", "y", "radius"};
    return gdx_float_fields(self, fields, 3, "", "");
  }
  static const char *const fields[] = {"x", "y", "z"};
  zx_value text = zxv_string("(");
  for (int i = 0; i < (kind == SH_GRID3 ? 3 : 2); ++i) {
    if (i) {
      text = zxv_concat(text, zxv_string(", "));
    }
    text = zxv_concat(text, zxv_to_string(zxv_number(gdx_i32(u_num(self, fields[i])))));
  }
  return zxv_concat(text, zxv_string(")"));
}

static zx_value shape_new(zx_value context, zx_value args);

static ZxMathVec3 shape_point(zx_value args) {
  zx_value first = u_at(args, 0);
  return u_is_object(first)
             ? zx_vec3(u_num(first, "x"), u_num(first, "y"), u_num(first, "z"))
             : zx_vec3(u_at_number(args, 0), u_at_number(args, 1),
                       u_at_number(args, 2));
}

static zx_value shape_method(zx_value captured, zx_value args) {
  zx_value self = u_at(captured, 0), first = u_at(args, 0);
  int op = u_int(captured, 1), kind = u_int(captured, 2);
  float x = u_num(self, "x"), y = u_num(self, "y"), r = u_num(self, "radius"),
        w = u_num(self, "width"), h = u_num(self, "height");
  ZxMathVec3 point = shape_point(args);
  if (op == SH_EQUAL) {
    if (!u_is_object(first) || u_is_undefined(u_get(first, "__gdxShape")) ||
        u_num(first, "__gdxShape") != kind) {
      return zxv_boolean(0);
    }
    const char *keys[] = {"x", "y", "radius", "width", "height", "z"};
    int start = 0, end = kind == SH_CIRCLE ? 3 : kind == SH_ELLIPSE ? 5 : 2;
    for (int i = start; i < end; i++) {
      if (kind == SH_ELLIPSE && i == 2) {
        continue;
      }
      if (u_num(self, keys[i]) != u_num(first, keys[i])) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean((kind != SH_GRID3 || u_num(self, "z") == u_num(first, "z")) &&
                       gdx_same_class(self, first));
  }
  if (op == SH_HASH) {
    static const char *const circle[] = {"radius", "x", "y"},
                             *const ellipse[] = {"height", "width", "x", "y"},
                             *const grid[] = {"x", "y", "z"};
    const char *const *keys = kind == SH_CIRCLE    ? circle
                              : kind == SH_ELLIPSE ? ellipse
                                                   : grid;
    uint32_t hash = 1, prime = kind == SH_CIRCLE ? 41 : kind == SH_GRID3 ? 17 : 53;
    int n = kind == SH_ELLIPSE ? 4 : kind == SH_GRID2 ? 2 : 3;
    for (int i = 0; i < n; i++) {
      hash = hash * prime + (kind >= SH_GRID2 ? (uint32_t)gdx_i32(u_num(self, keys[i]))
                                              : gdx_float_bits(u_num(self, keys[i])));
    }
    return zxv_number(gdx_i32(hash));
  }
  if (kind >= SH_GRID2) {
    int n = kind == SH_GRID2 ? 2 : 3;
    static const char *const keys[] = {"x", "y", "z"};
    double input[] = {point.x, point.y, point.z};
    if (op == SH_COPY) {
      return shape_new(zxv_number(kind), zxv_list(self));
    }
    uint32_t squared = 0;
    for (int i = 0; i < n; i++) {
      uint32_t a = (uint32_t)gdx_i32(u_num(self, keys[i])),
               b = (uint32_t)gdx_i32(input[i]);
      if (op == SH_DISTANCE || op == SH_DISTANCE2) {
        uint32_t delta = b - a;
        squared += delta * delta;
      } else {
        u_number(self, keys[i],
                 gdx_i32(op == SH_SET   ? b
                         : op == SH_ADD ? a + b
                                        : a - b));
      }
    }
    if (op == SH_DISTANCE || op == SH_DISTANCE2) {
      float value = gdx_i32(squared);
      return zxv_number(op == SH_DISTANCE ? (float)sqrt(value) : value);
    }
    return self;
  }
  if (op == SH_SET) {
    zx_value value = shape_new(zxv_number(kind), args);
    u_number(self, "x", u_num(value, "x"));
    u_number(self, "y", u_num(value, "y"));
    if (kind == SH_CIRCLE) {
      u_number(self, "radius", u_num(value, "radius"));
    } else {
      u_number(self, "width", u_num(value, "width"));
      u_number(self, "height", u_num(value, "height"));
    }
    return zxv_undefined();
  }
  if (op == SH_POSITION) {
    u_number(self, "x", (float)point.x);
    u_number(self, "y", (float)point.y);
  } else if (op == SH_X) {
    u_number(self, "x", (float)point.x);
  } else if (op == SH_Y) {
    u_number(self, "y", (float)point.x);
  } else if (op == SH_RADIUS) {
    u_number(self, "radius", (float)point.x);
  } else if (op == SH_SIZE) {
    u_number(self, "width", (float)point.x);
    u_number(self, "height", (float)point.y);
  } else if (op == SH_CONTAINS || op == SH_OVERLAPS) {
    float dx = x - (float)point.x, dy = y - (float)point.y;
    float distance = dx * dx + dy * dy;
    if (kind == SH_ELLIPSE) {
      return zxv_boolean(
          dx * dx / (w * .5f * w * .5f) + dy * dy / (h * .5f * h * .5f) <= 1);
    }
    if (u_is_object(first) && !u_is_undefined(u_get(first, "radius"))) {
      float other = u_num(first, "radius"), sum = r + other, difference = r - other;
      return zxv_boolean(op == SH_OVERLAPS
                             ? distance < sum * sum
                             : difference >= 0 &&
                                   !(difference * difference < distance) &&
                                   distance < sum * sum);
    }
    return zxv_boolean(distance <= r * r);
  } else if (op == SH_AREA) {
    float pi = 3.14159265358979323846f;
    return zxv_number(kind == SH_CIRCLE ? r * r * pi : pi * (w * h) / 4);
  } else if (op == SH_CIRCUMFERENCE) {
    float pi = 3.14159265358979323846f;
    if (kind == SH_CIRCLE) {
      return zxv_number(r * (2 * pi));
    }
    float a = w / 2, b = h / 2;
    return zxv_number((float)(a * 3 > b || b * 3 > a
                                  ? pi * (3 * (a + b) - sqrt((3 * a + b) * (a + 3 * b)))
                                  : (2 * pi) * sqrt((a * a + b * b) / 2)));
  }
  return kind == SH_ELLIPSE ? self : zxv_undefined();
}

static void shape_share(zx_value methods, int kind) {
  gdx_share_self(methods, "toString", shape_string);
  static const char *const names[] = {
      "set",      "setPosition", "setX", "setY",          "setRadius", "setSize",
      "contains", "overlaps",    "area", "circumference", "equals",    "hashCode",
      "add",      "sub",         "cpy",  "dst",           "dst2"};
  for (int i = 0; i <= SH_DISTANCE2; i++) {
    int supported = kind >= SH_GRID2
                        ? (i == SH_SET || i == SH_EQUAL || i == SH_HASH || i >= SH_ADD)
                        : i <= SH_HASH && (kind == SH_CIRCLE ? i != SH_SIZE
                                                             : i != SH_X && i != SH_Y &&
                                                                   i != SH_RADIUS &&
                                                                   i != SH_OVERLAPS);
    if (supported) {
      gdx_share(methods, names[i], shape_method, i, kind);
    }
  }
  static const char *const classes[] = {
      "com.badlogic.gdx.math.Circle", "com.badlogic.gdx.math.Ellipse",
      "com.badlogic.gdx.math.GridPoint2", "com.badlogic.gdx.math.GridPoint3"};
  static const char *const fields[] = {"x", "y", "z", "radius", "width", "height"};
  int holds = kind >= SH_GRID2 ? GDX_INT : GDX_FLOAT;
  for (int i = 0; i < u_count(fields); i++) {
    if (i < 2 || (i == 2 && kind == SH_GRID3) || (i == 3 && kind == SH_CIRCLE) ||
        (i > 3 && kind == SH_ELLIPSE)) {
      gdx_share_number(methods, fields[i], holds);
    }
  }
  gdx_identify(methods, classes[kind]);
}

static zx_value shape_new(zx_value context, zx_value args) {
  int kind = zxv_as_number(context);
  zx_value self = zxv_object(), first = u_at(args, 0), second = u_at(args, 1);
  ZxMathVec3 point = shape_point(args);
  u_number(self, "__gdxShape", kind);
  zx_value methods;
  if (gdx_class(self, "shape", kind, &methods)) {
    shape_share(methods, kind);
  }

  /* A conditional mixing int32_t and float rounds large grid coordinates. */
  if (kind >= SH_GRID2) {
    u_number(self, "x", gdx_i32(point.x));
    u_number(self, "y", gdx_i32(point.y));
  } else {
    u_number(self, "x", (float)point.x);
    u_number(self, "y", (float)point.y);
  }
  if (kind == SH_GRID3) {
    u_number(self, "z", gdx_i32(point.z));
  }
  if (kind == SH_CIRCLE) {
    float radius = u_at_number(args, 2);
    if (u_is_object(first)) {
      if (u_is_undefined(second)) {
        radius = u_num(first, "radius");
      } else if (u_is_object(second)) {
        radius = vec2f_length((Vec2f){(float)point.x - (float)u_num(second, "x"),
                                      (float)point.y - (float)u_num(second, "y")});
      } else {
        radius = u_at_number(args, 1);
      }
    }
    u_number(self, "radius", radius);
  } else if (kind == SH_ELLIPSE) {
    float w = u_at_number(args, 2), h = u_at_number(args, 3);
    if (u_is_object(first)) {
      if (u_is_undefined(second)) {
        if (!u_is_undefined(u_get(first, "radius"))) {
          w = h = (float)u_num(first, "radius") * 2;
        } else {
          w = u_num(first, "width");
          h = u_num(first, "height");
        }
      } else if (u_is_object(second)) {
        w = u_num(second, "x");
        h = u_num(second, "y");
      } else {
        w = u_at_number(args, 1);
        h = u_at_number(args, 2);
      }
    }
    u_number(self, "width", w);
    u_number(self, "height", h);
  }
  return self;
}

#include "point_sets.h"
#include "delaunay.h"

static void zx_module_init(void) {
  zxv_type_source(
      "export type Intersector = object;\n"

      "import type { FloatArray } from \"./arrays.c\";\n"
      "import type { IntArray } from \"./arrays.c\";\n"
      "import type { ShortArray } from \"./arrays.c\";\n"
      "import type { GdxArray } from \"./collections.c\";\n"
      "export interface "
      "IntersectionPolygon { getTransformedVertices(): number[]; } export "
      "interface IntersectionPoints { size: number; get(index:number):Vector2; "
      "peek():Vector2; } "
      "interface HitPoint {x:number;y:number;z:number;} "
      "interface HitPlane {normal:HitPoint;d:number;} "
      "interface HitRay {origin:HitPoint;direction:HitPoint;} "
      "interface HitBox {min:HitPoint;max:HitPoint;} "
      "interface HitOrientedBox {getBounds():HitBox;getTransform():{val:number[]};} "
      "interface HitFrustum {planePoints:HitPoint[];} "
      "export interface MinimumTranslationVector {normal:Vector2;depth:number;} "
      "export declare const "
      "MinimumTranslationVector:{new():MinimumTranslationVector;}; "
      "export interface SplitTriangle "
      "{front:number[];back:number[];numFront:number;numBack:number;total:number;"
      "toString():string;} "
      "export declare const SplitTriangle:{new(numAttributes:number):SplitTriangle;}; "
      "interface LinePoints "
      "{size:number;items:GridPoint2[];add(p:GridPoint2):void;get(i:number):GridPoint2;"
      "first():GridPoint2;peek():GridPoint2;clear():void;} "
      "export interface Bresenham2 "
      "{line(a:GridPoint2,b:GridPoint2):GdxArray<GridPoint2>;line(x0:number,y0:number,"
      "x1:number,"
      "y1:number):GdxArray<GridPoint2>;line(x0:number,y0:number,x1:number,y1:number,"
      "pool:{obtain("
      "):GridPoint2},out:LinePoints):GdxArray<GridPoint2>;} "
      "export declare const Bresenham2:{new():Bresenham2;}; "
      "interface PointResult "
      "{items:number[];size:number;get(i:number):number;first():number;peek():number;"
      "clear():void;toArray():number[];toString():string;readonly ordered:boolean;"
      "removeIndex(index:number):number;} "
      "export interface ConvexHull { "
      "computePolygon(p:number[]|FloatPolygon,sorted:boolean):FloatArray; "
      "computePolygon(p:number[],offset:number,count:number,sorted:boolean):"
      "FloatArray; "
      "computeIndices(p:number[]|FloatPolygon,sorted:boolean,yDown:boolean):"
      "IntArray; "
      "computeIndices(p:number[],offset:number,count:number,sorted:boolean,yDown:"
      "boolean):IntArray;} "
      "export declare const ConvexHull:{new():ConvexHull;}; "
      "export interface EarClippingTriangulator "
      "{computeTriangles(p:number[]|FloatPolygon):ShortArray;computeTriangles(p:"
      "number[],offset:number,count:number):ShortArray;} "
      "export declare const EarClippingTriangulator:{new():EarClippingTriangulator;}; "
      "export interface ShewchukExactPredicates { orient2d(ax:number,"
      "ay:number,bx:number,by:number,cx:number,cy:number):number; "
      "orient2dfast(ax:number,ay:number,bx:number,by:number,cx:number,"
      "cy:number):number; orient3d(ax:number,ay:number,az:number,bx:number,"
      "by:number,bz:number,cx:number,cy:number,cz:number,dx:number,dy:number,"
      "dz:number):number; orient3dfast(ax:number,ay:number,az:number,"
      "bx:number,by:number,bz:number,cx:number,cy:number,cz:number,dx:number,"
      "dy:number,dz:number):number; incircle(ax:number,ay:number,bx:number,"
      "by:number,cx:number,cy:number,dx:number,dy:number):number; "
      "incirclefast(ax:number,ay:number,bx:number,by:number,cx:number,"
      "cy:number,dx:number,dy:number):number; insphere(ax:number,ay:number,"
      "az:number,bx:number,by:number,bz:number,cx:number,cy:number,cz:number,"
      "dx:number,dy:number,dz:number,ex:number,ey:number,ez:number):number; "
      "inspherefast(ax:number,ay:number,az:number,bx:number,by:number,"
      "bz:number,cx:number,cy:number,cz:number,dx:number,dy:number,dz:number,"
      "ex:number,ey:number,ez:number):number; }\n"
      "export declare const "
      "ShewchukExactPredicates:{new():ShewchukExactPredicates;};\n"
      "export interface DelaunayTriangulator { "
      "computeTriangles(p:number[]|FloatPolygon,sorted:boolean):ShortArray; "
      "computeTriangles(p:number[],offset:number,count:number,"
      "sorted:boolean):ShortArray; trim(triangles:MeshIndices,"
      "points:number[],hull:number[],offset:number,count:number):void; }\n"
      "interface MeshIndices {items:number[];size:number;"
      "removeIndex(index:number):number;}\n"
      "export declare const DelaunayTriangulator:{new():DelaunayTriangulator;"
      "};\n"
      "interface FloatPolygon {items:number[];size:number;} "
      "interface ClipResult "
      "{getVertices():number[];setVertices(vertices:number[]):void;"
      "resetTransformations():void;} "
      "export declare const Intersector: { "
      "splitTriangle(triangle:number[],plane:HitPlane,split:SplitTriangle):void; "
      "intersectPolygons(a:IntersectionPolygon,b:IntersectionPolygon,out:ClipResult|"
      "null):boolean; "
      "intersectPolygons(a:FloatPolygon,b:FloatPolygon):boolean; "
      "intersectPolygonEdges(a:FloatPolygon,b:FloatPolygon):boolean; "
      "overlapConvexPolygons(a:IntersectionPolygon,b:IntersectionPolygon,mtv?:"
      "MinimumTranslationVector|null):boolean; "
      "overlapConvexPolygons(a:number[],b:number[],mtv:MinimumTranslationVector|null):"
      "boolean; "
      "overlapConvexPolygons(a:number[],offsetA:number,countA:number,b:number[],"
      "offsetB:number,countB:number,mtv:MinimumTranslationVector|null):boolean; "
      "intersectSegmentCircle(a:Vector2,b:Vector2,circle:Circle,mtv:"
      "MinimumTranslationVector|null):boolean; "
      "isPointInTriangle(p:HitPoint,a:HitPoint,b:HitPoint,c:HitPoint):boolean; "
      "intersectSegmentPlane(start:HitPoint,end:HitPoint,plane:HitPlane,out:HitPoint):"
      "boolean; "
      "intersectLinePlane(x:number,y:number,z:number,x2:number,y2:number,z2:number,"
      "plane:HitPlane,out:HitPoint|null):number; "
      "intersectRayPlane(ray:HitRay,plane:HitPlane,out:HitPoint|null):boolean; "
      "intersectPlanes(a:HitPlane,b:HitPlane,c:HitPlane,out:HitPoint):boolean; "
      "intersectBoundsPlaneFast(box:HitBox,plane:HitPlane):boolean; "
      "intersectBoundsPlaneFast(center:HitPoint,halfDimensions:HitPoint,normal:"
      "HitPoint,distance:number):boolean; "
      "intersectRayTriangle(ray:HitRay,a:HitPoint,b:HitPoint,c:HitPoint,out:HitPoint|"
      "null):boolean; "
      "intersectRayTriangles(ray:HitRay,triangles:number[]|HitPoint[],out:HitPoint|"
      "null):boolean; "
      "intersectRayTriangles(ray:HitRay,vertices:number[],indices:number[],stride:"
      "number,out:HitPoint|null):boolean; "
      "intersectRaySphere(ray:HitRay,center:HitPoint,radius:number,out:HitPoint|null):"
      "boolean; "
      "intersectRayBounds(ray:HitRay,box:HitBox,out:HitPoint|null):boolean; "
      "intersectRayBoundsFast(ray:HitRay,box:HitBox):boolean; "
      "intersectRayBoundsFast(ray:HitRay,center:HitPoint,dimensions:HitPoint):boolean; "
      "intersectRayOrientedBounds(ray:HitRay,box:HitBox,transform:{val:number[]},out:"
      "HitPoint|null):boolean; "
      "intersectRayOrientedBounds(ray:HitRay,box:HitOrientedBox,out:HitPoint|null):"
      "boolean; "
      "intersectRayOrientedBoundsFast(ray:HitRay,box:HitBox,transform:{val:number[]}):"
      "boolean; "
      "intersectRayOrientedBoundsFast(ray:HitRay,box:HitOrientedBox):boolean; "
      "intersectFrustumBounds(frustum:HitFrustum,box:HitBox|HitOrientedBox):boolean; "
      "hasOverlap(axes:HitPoint[],a:HitPoint[],b:HitPoint[]):boolean; "
      "pointLineSide(a:Vector2,b:Vector2,point:Vector2):number; "
      "pointLineSide(ax:number,ay:number,bx:number,by:number,px:number,py:number):"
      "number; "
      "isPointInTriangle(p:Vector2,a:Vector2,b:Vector2,c:Vector2):boolean; "
      "isPointInTriangle(px:number,py:number,ax:number,ay:number,bx:number,by:number,"
      "cx:number,cy:number):boolean; "
      "isPointInPolygon(points:IntersectionPoints,point:Vector2):boolean; "
      "isPointInPolygon(points:number[],offset:number,count:number,x:number,y:number):"
      "boolean; "
      "distanceLinePoint(ax:number,ay:number,bx:number,by:number,px:number,py:number):"
      "number; "
      "distanceSegmentPoint(a:Vector2,b:Vector2,point:Vector2):number; "
      "distanceSegmentPoint(ax:number,ay:number,bx:number,by:number,px:number,py:"
      "number):number; "
      "nearestSegmentPoint(a:Vector2,b:Vector2,point:Vector2,out:Vector2):Vector2; "
      "nearestSegmentPoint(ax:number,ay:number,bx:number,by:number,px:number,py:number,"
      "out:Vector2):Vector2; "
      "intersectSegmentCircle(a:Vector2,b:Vector2,center:Vector2,squareRadius:number):"
      "boolean; "
      "intersectLines(a:Vector2,b:Vector2,c:Vector2,d:Vector2,out:Vector2|null):"
      "boolean; "
      "intersectLines(ax:number,ay:number,bx:number,by:number,cx:number,cy:number,dx:"
      "number,dy:number,out:Vector2|null):boolean; "
      "intersectSegments(a:Vector2,b:Vector2,c:Vector2,d:Vector2,out:Vector2|null):"
      "boolean; "
      "intersectSegments(ax:number,ay:number,bx:number,by:number,cx:number,cy:number,"
      "dx:number,dy:number,out:Vector2|null):boolean; "
      "intersectRayRay(a:Vector2,direction1:Vector2,b:Vector2,direction2:Vector2):"
      "number; "
      "intersectSegmentRectangle(a:Vector2,b:Vector2,rect:Rectangle):"
      "boolean; "
      "intersectSegmentRectangle(ax:number,ay:number,bx:number,by:number,rect:"
      "Rectangle):boolean; "
      "intersectLinePolygon(a:Vector2,b:Vector2,polygon:IntersectionPolygon):boolean; "
      "intersectSegmentPolygon(a:Vector2,b:Vector2,polygon:IntersectionPolygon):"
      "boolean; "
      "intersectRectangles(a:Rectangle,b:Rectangle,out:"
      "Rectangle):boolean; "
      "overlaps(a:Circle,b:Circle|Rectangle):boolean; "
      "overlaps(a:Rectangle,b:Rectangle):boolean; }; "
      "export interface Path<T> {valueAt(out:T,t:number):T; "
      "derivativeAt(out:T,t:number):T; approximate(v:T):number; "
      "locate(v:T):number; approxLength(samples:number):number;} interface "
      "CurvePoints<T> "
      "{size:number;items:T[];get(index:number):T;first():T;peek():T;add(item:T):void;"
      "clear():void;} "
      "export interface Bezier<T> extends Path<T> { "
      "points:GdxArray<T>;set(...points:T[]):this;set(points:T[]):this;set(points:T["
      "]|CurvePoints<T>,offset:number,length:number):this; "
      "} export declare const Bezier:{ "
      "new<T>(...points:T[]):Bezier<T>;new<T>(points:T[]):Bezier<T>;new<T>(points:T[]|"
      "CurvePoints<T>,offset:number,length:number):Bezier<T>; "
      "linear<T>(out:T,t:number,p0:T,p1:T,tmp:T):T;linear_derivative<T>(out:T,t:number,"
      "p0:T,p1:T,tmp:T):T; "
      "quadratic<T>(out:T,t:number,p0:T,p1:T,p2:T,tmp:T):T;quadratic_derivative<T>(out:"
      "T,t:number,p0:T,p1:T,p2:T,tmp:T):T; "
      "cubic<T>(out:T,t:number,p0:T,p1:T,p2:T,p3:T,tmp:T):T;cubic_derivative<T>(out:T,"
      "t:number,p0:T,p1:T,p2:T,p3:T,tmp:T):T;}; "
      "interface SplinePath<T> extends Path<T> "
      "{controlPoints:T[];continuous:boolean;spanCount:number; "
      "valueAt(out:T,t:number):T; valueAt(out:T,span:number,u:number):T; "
      "derivativeAt(out:T,t:number):T; "
      "derivativeAt(out:T,span:number,u:number):T; "
      "nearest(v:T):number;nearest(v:T,start:number,count:number):number; "
      "approximate(v:T):number;approximate(v:T,near:number):number;approximate(v:T,"
      "start:number,count:number):number;} "
      "export interface CatmullRomSpline<T> extends SplinePath<T>{ "
      "set(points:T[],continuous:boolean):this; } export interface BSpline<T> "
      "extends SplinePath<T>{ "
      "degree:number;knots:GdxArray<T>;set(points:T[],degree:number,continuous:"
      "boolean):this; "
      "} export declare const BSpline:{ new<T>():BSpline<T>; "
      "new<T>(points:T[],degree:number,continuous:boolean):BSpline<T>; "
      "calculate<T>(out:T,t:number,points:T[],degree:number,continuous:boolean,tmp:T):"
      "T; "
      "calculate<T>(out:T,span:number,u:number,points:T[],degree:number,continuous:"
      "boolean,tmp:T):T; "
      "derivative<T>(out:T,t:number,points:T[],degree:number,continuous:boolean,tmp:T):"
      "T; "
      "derivative<T>(out:T,span:number,u:number,points:T[],degree:number,continuous:"
      "boolean,tmp:T):T; "
      "cubic<T>(out:T,t:number,points:T[],continuous:boolean,tmp:T):T; "
      "cubic<T>(out:T,span:number,u:number,points:T[],continuous:boolean,tmp:T):T; "
      "cubic_derivative<T>(out:T,t:number,points:T[],continuous:boolean,tmp:T):T; "
      "cubic_derivative<T>(out:T,span:number,u:number,points:T[],continuous:boolean,"
      "tmp:T):T; "
      "}; export declare const CatmullRomSpline:{ "
      "new<T>():CatmullRomSpline<T>; "
      "new<T>(points:T[],continuous:boolean):CatmullRomSpline<T>; "
      "calculate<T>(out:T,t:number,points:T[],continuous:boolean,tmp:T):T; "
      "calculate<T>(out:T,span:number,u:number,points:T[],continuous:boolean,tmp:T):T; "
      "derivative<T>(out:T,t:number,points:T[],continuous:boolean,tmp:T):T; "
      "derivative<T>(out:T,span:number,u:number,points:T[],continuous:boolean,tmp:T):T;"
      " "
      "}; " GDX_GEOMETRY_TYPES
      "export interface Circle { toString(): string; x: number; "
      "y: number; "
      "radius: number; set(x: number | Vector2 | Circle, y?: number | "
      "Vector2, radius?: number): void; setPosition(x: number | Vector2, y?: "
      "number): void; setX(x: number): void; setY(y: number): void; "
      "setRadius(radius: number): void; contains(x: number | Vector2 | "
      "Circle, y?: number): boolean; overlaps(circle: Circle): boolean; "
      "area(): number; circumference(): number; equals(other: unknown): "
      "boolean; hashCode(): number; } export interface Ellipse { toString(): string; "
      "x: number; "
      "y: number; width: number; height: number; set( x: number | Vector2 | "
      "Circle | Ellipse, y?: number | Vector2, width?: number, height?: "
      "number ): void; setPosition(x: number | Vector2, y?: number): Ellipse; "
      "setSize(width: number, height: number): Ellipse; contains(x: number | "
      "Vector2, y?: number): boolean; area(): number; circumference(): "
      "number; equals(other: unknown): boolean; hashCode(): number; } export "
      "interface GridPoint2 { toString(): string; x: number; y: number; set(x: number "
      "| "
      "GridPoint2, y?: number): GridPoint2; add(x: number | GridPoint2, y?: "
      "number): GridPoint2; sub(x: number | GridPoint2, y?: number): "
      "GridPoint2; cpy(): GridPoint2; dst(x: number | GridPoint2, y?: "
      "number): number; dst2(x: number | GridPoint2, y?: number): number; "
      "equals(other: unknown): boolean; hashCode(): number; } export "
      "interface GridPoint3 { toString(): string; x: number; y: number; z: number; "
      "set(x: number "
      "| GridPoint3, y?: number, z?: number): GridPoint3; add(x: number | "
      "GridPoint3, y?: number, z?: number): GridPoint3; sub(x: number | "
      "GridPoint3, y?: number, z?: number): GridPoint3; cpy(): GridPoint3; "
      "dst(x: number | GridPoint3, y?: number, z?: number): number; dst2(x: "
      "number | GridPoint3, y?: number, z?: number): number; equals(other: "
      "unknown): boolean; hashCode(): number; } export declare const Circle: "
      "{ new (x?: number | Vector2 | Circle, y?: number | Vector2, radius?: "
      "number): Circle; }; export declare const Ellipse: { new ( x?: number | "
      "Vector2 | Circle | Ellipse, y?: number | Vector2, width?: number, "
      "height?: number ): Ellipse; }; export declare const GridPoint2: { new "
      "(x?: number | GridPoint2, y?: number): GridPoint2; }; export declare "
      "const GridPoint3: { new (x?: number | GridPoint3, y?: number, z?: "
      "number): GridPoint3; };"
      "export declare const Path: {};\n");
  zxv_export("Intersector", gdx_register(intersector_type(),
                                         "com.badlogic.gdx.math.Intersector", 0, NULL));
  zxv_export("MinimumTranslationVector",
             gdx_register(zxv_bind(ix_translation_new, zxv_undefined()),
                          "com.badlogic.gdx.math.Intersector.MinimumTranslationVector",
                          GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL));
  zxv_export("SplitTriangle",
             gdx_register(zxv_bind(ix_split_new, zxv_undefined()),
                          "com.badlogic.gdx.math.Intersector.SplitTriangle",
                          GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("Path", gdx_register(zxv_object(), "com.badlogic.gdx.math.Path", 0, NULL));
  zxv_export("Bezier",
             gdx_register(path_type(PATH_BEZIER), "com.badlogic.gdx.math.Bezier",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("CatmullRomSpline", gdx_register(path_type(PATH_CATMULL),
                                              "com.badlogic.gdx.math.CatmullRomSpline",
                                              GDX_DEFAULT_CTOR, NULL));
  zxv_export("BSpline",
             gdx_register(path_type(PATH_BSPLINE), "com.badlogic.gdx.math.BSpline",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("Circle",
             gdx_register(zxv_bind(shape_new, zxv_number(SH_CIRCLE)),
                          "com.badlogic.gdx.math.Circle", GDX_DEFAULT_CTOR, NULL));
  zxv_export("Ellipse",
             gdx_register(zxv_bind(shape_new, zxv_number(SH_ELLIPSE)),
                          "com.badlogic.gdx.math.Ellipse", GDX_DEFAULT_CTOR, NULL));
  zxv_export("Bresenham2", gdx_register(zxv_bind(grid_line_new, zxv_null()),
                                        GRID_LINE_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("ConvexHull", gdx_register(zxv_bind(hull_new, zxv_null()), HULL_NAME,
                                        GDX_DEFAULT_CTOR, NULL));
  zxv_export("EarClippingTriangulator", gdx_register(zxv_bind(ear_new, zxv_null()),
                                                     EAR_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("ShewchukExactPredicates",
             gdx_register(zxv_bind(exact_new, zxv_null()), EXACT_NAME, GDX_DEFAULT_CTOR,
                          NULL));
  zxv_export("DelaunayTriangulator",
             gdx_register(zxv_bind(mesh_new, zxv_null()), DELAUNAY_NAME,
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("GridPoint2",
             gdx_register(zxv_bind(shape_new, zxv_number(SH_GRID2)),
                          "com.badlogic.gdx.math.GridPoint2", GDX_DEFAULT_CTOR, NULL));
  zxv_export("GridPoint3",
             gdx_register(zxv_bind(shape_new, zxv_number(SH_GRID3)),
                          "com.badlogic.gdx.math.GridPoint3", GDX_DEFAULT_CTOR, NULL));
}
