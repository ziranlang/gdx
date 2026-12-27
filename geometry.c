#include "value.h"
#include "angles.h"
#include "paths.h"
#include "float_text.h"
#include "../math/ziran_vector.h"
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
  const char *fields[] = {"x", "y", "z"};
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
    return zxv_boolean(kind != SH_GRID3 || u_num(self, "z") == u_num(first, "z"));
  }
  if (op == SH_HASH) {
    const char *circle[] = {"radius", "x", "y"},
               *ellipse[] = {"height", "width", "x", "y"}, *grid[] = {"x", "y", "z"};
    const char **keys = kind == SH_CIRCLE    ? circle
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
    const char *keys[] = {"x", "y", "z"};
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
    float distance = (float)zp_dot((ZpVec){dx, dy}, (ZpVec){dx, dy});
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

static zx_value shape_new(zx_value context, zx_value args) {
  int kind = zxv_as_number(context);
  zx_value self = zxv_object(), first = u_at(args, 0), second = u_at(args, 1);
  ZxMathVec3 point = shape_point(args);
  u_number(self, "__gdxShape", kind);
  u_set(self, "toString", zxv_bind(shape_string, self));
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
        radius = (float)zp_length((ZpVec){(float)point.x - (float)u_num(second, "x"),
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
  const char *names[] = {"set",     "setPosition", "setX",     "setY", "setRadius",
                         "setSize", "contains",    "overlaps", "area", "circumference",
                         "equals",  "hashCode",    "add",      "sub",  "cpy",
                         "dst",     "dst2"};
  for (int i = 0; i <= SH_DISTANCE2; i++) {
    int supported = kind >= SH_GRID2
                        ? (i == SH_SET || i == SH_EQUAL || i == SH_HASH || i >= SH_ADD)
                        : i <= SH_HASH && (kind == SH_CIRCLE ? i != SH_SIZE
                                                             : i != SH_X && i != SH_Y &&
                                                                   i != SH_RADIUS &&
                                                                   i != SH_OVERLAPS);
    if (supported) {
      u_set(self, names[i], u_bind(shape_method, self, i, kind));
    }
  }
  return self;
}

static void zx_module_init(void) {
  zxv_type_source(
      "export interface Path<T> {valueAt(out:T,t:number):T; "
      "derivativeAt(out:T,t:number):T; approximate(v:T):number; "
      "locate(v:T):number; approxLength(samples:number):number;} interface "
      "CurvePoints<T> "
      "{size:number;items:T[];get(index:number):T;first():T;peek():T;add(item:T):void;"
      "clear():void;} "
      "export interface Bezier<T> extends Path<T> { "
      "points:CurvePoints<T>;set(...points:T[]):this;set(points:T[]):this;set(points:T["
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
      "degree:number;knots:CurvePoints<T>;set(points:T[],degree:number,continuous:"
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
      "}; "
      "interface Vector2 { x: number; y: number; set(value: Vector2 | number, "
      "y?: number): Vector2; cpy(): Vector2; add(value: Vector2 | number, y?: "
      "number): Vector2; sub(value: Vector2 | number, y?: number): Vector2; "
      "scl(value: Vector2 | number, y?: number): Vector2; nor(): Vector2; "
      "len(): number; len2(): number; dst(value: Vector2 | number, y?: "
      "number): number; dst2(value: Vector2 | number, y?: number): number; "
      "dot(value: Vector2 | number, y?: number): number; crs(value: Vector2 | "
      "number, y?: number): number; isZero(margin?: number): boolean; "
      "setZero(): Vector2; lerp(target: Vector2, alpha: number): Vector2; "
      "rotateRad(radians: number): Vector2; rotateDeg(degrees: number): "
      "Vector2; mulAdd(value: Vector2, scalar: number | Vector2): Vector2; "
      "limit(length: number): Vector2; limit2(lengthSquared: number): "
      "Vector2; clamp(min: number, max: number): Vector2; setLength(length: "
      "number): Vector2; setLength2(lengthSquared: number): Vector2; "
      "angle(reference?: Vector2): number; angleDeg(reference?: Vector2): "
      "number; angleRad(reference?: Vector2): number; setAngle(degrees: "
      "number): Vector2; setAngleDeg(degrees: number): Vector2; "
      "setAngleRad(radians: number): Vector2; rotate(degrees: number): "
      "Vector2; rotateAround(reference: Vector2, degrees: number): Vector2; "
      "rotateAroundDeg(reference: Vector2, degrees: number): Vector2; "
      "rotateAroundRad(reference: Vector2, radians: number): Vector2; "
      "rotate90(direction: number): Vector2; epsilonEquals( value: Vector2 | "
      "number | null, yOrEpsilon?: number, epsilon?: number ): boolean; "
      "isUnit(margin?: number): boolean; isOnLine(other: Vector2, epsilon?: "
      "number): boolean; isCollinear(other: Vector2, epsilon?: number): "
      "boolean; isCollinearOpposite(other: Vector2, epsilon?: number): "
      "boolean; isPerpendicular(other: Vector2, epsilon?: number): boolean; "
      "hasSameDirection(other: Vector2): boolean; hasOppositeDirection(other: "
      "Vector2): boolean; } export interface Circle { toString(): string; x: number; "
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
      "number): GridPoint3; };");
  zxv_export("Bezier", path_type(PATH_BEZIER));
  zxv_export("CatmullRomSpline", path_type(PATH_CATMULL));
  zxv_export("BSpline", path_type(PATH_BSPLINE));
  zxv_export("Circle", zxv_bind(shape_new, zxv_number(SH_CIRCLE)));
  zxv_export("Ellipse", zxv_bind(shape_new, zxv_number(SH_ELLIPSE)));
  zxv_export("GridPoint2", zxv_bind(shape_new, zxv_number(SH_GRID2)));
  zxv_export("GridPoint3", zxv_bind(shape_new, zxv_number(SH_GRID3)));
}
