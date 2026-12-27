#include "vector_values.h"
#include "matrix_values.h"
#include "../math/ziran_vector.h"

/* Ziran's geometry works in doubles. Round at the libGDX float boundary. */
static ZpVec coords(zx_value v) {
  return (ZpVec){(float)u_num(v, "x"), (float)u_num(v, "y")};
}

static float vector2_float_dot(ZpVec a, ZpVec b) {
  return vector_float_dot(zx_vec3(a.x, a.y, 0), zx_vec3(b.x, b.y, 0));
}

static ZpVec pair(zx_value args) {
  zx_value first = u_at(args, 0);
  if (u_is_object(first)) {
    return coords(first);
  }
  return (ZpVec){(float)u_at_number(args, 0), (float)u_at_number(args, 1)};
}

static zx_value position(zx_value self, ZpVec p) {
  u_number(self, "x", (float)p.x);
  u_number(self, "y", (float)p.y);
  return self;
}

enum {
  SET,
  COPY,
  ADD,
  SUB,
  SCALE,
  NORMALIZE,
  LENGTH,
  SQUARED,
  DISTANCE,
  DISTANCE2,
  DOT,
  CROSS,
  IS_ZERO,
  ZERO,
  LERP,
  INTERPOLATE,
  RADIANS,
  DEGREES,
  MUL_ADD,
  LIMIT,
  LIMIT2,
  CLAMP,
  SET_LENGTH,
  SET_LENGTH2,
  ANGLE,
  ANGLE_DEG,
  ANGLE_RAD,
  SET_ANGLE,
  SET_ANGLE_RAD,
  AROUND_DEG,
  AROUND_RAD,
  ROTATE90,
  EPSILON_EQUALS,
  IS_UNIT,
  ON_LINE,
  COLLINEAR,
  OPPOSITE_COLLINEAR,
  PERPENDICULAR,
  SAME_DIRECTION,
  OPPOSITE_DIRECTION
};

static zx_value vector(ZpVec p);

static zx_value vector_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  ZpVec a = coords(self), b = pair(args);
  switch (op) {
  case SET:
    return position(self, b);
  case COPY:
    return vector(a);
  case ADD:
    return position(self, zp_add(a, b));
  case SUB:
    return position(self, zp_sub(a, b));
  case SCALE:
    if (u_is_undefined(u_at(args, 1)) && zxv_is_number(u_at(args, 0))) {
      return position(self, zp_mul(a, b.x));
    }
    return position(self, (ZpVec){a.x * b.x, a.y * b.y});
  case NORMALIZE:
    if (a.x == 0 && a.y == 0) {
      return self;
    }
    return position(self, zp_mul(a, (float)(1.0 / (float)zp_length(a))));
  case LENGTH:
    return zxv_number((float)zp_length(a));
  case SQUARED:
    return zxv_number((float)zp_dot(a, a));
  case DISTANCE:
    return zxv_number((float)zp_length(zp_sub(a, b)));
  case DISTANCE2: {
    ZpVec delta = zp_sub(a, b);
    return zxv_number((float)zp_dot(delta, delta));
  }
  case DOT:
    return zxv_number((float)vector2_float_dot(a, b));
  case CROSS:
    return zxv_number((float)zp_cross(a, b));
  case IS_ZERO:
    return zxv_boolean(u_is_undefined(u_at(args, 0)) ? a.x == 0 && a.y == 0
                                                     : (float)zp_dot(a, a) < b.x);
  case ZERO:
    return position(self, (ZpVec){0, 0});
  case LERP:
  case INTERPOLATE: {
    float t = u_at_number(args, 1);
    if (op == INTERPOLATE) {
      t = u_value_number(zxv_method1(u_at(args, 2), "apply", zxv_number(t)));
    }
    return position(self, zp_add(zp_mul(a, 1.0f - t), zp_mul(b, t)));
  }
  case MUL_ADD:
    if (u_is_object(u_at(args, 1))) {
      ZpVec c = coords(u_at(args, 1));
      return position(self, zp_add(a, (ZpVec){b.x * c.x, b.y * c.y}));
    }
    return position(self, zp_add(a, zp_mul(b, (float)u_at_number(args, 1))));
  case LIMIT:
  case LIMIT2:
  case CLAMP:
  case SET_LENGTH:
  case SET_LENGTH2: {
    float old = (float)zp_dot(a, a), wanted = b.x;
    if (op == LIMIT || op == SET_LENGTH) {
      wanted *= wanted;
    }
    if (op == CLAMP) {
      float max = b.y * b.y, min = b.x * b.x;
      wanted = old > max ? max : old < min ? min : old;
    }
    if (old == 0 || old == wanted || ((op == LIMIT || op == LIMIT2) && old <= wanted)) {
      return self;
    }
    return position(self, zp_mul(a, (float)sqrt(wanted / old)));
  }
  case ANGLE:
  case ANGLE_DEG:
  case ANGLE_RAD: {
    float radians = (float)atan2(a.y, a.x);
    if (u_is_object(u_at(args, 0))) {
      float cross = (float)zp_cross(b, a), dot = (float)vector2_float_dot(b, a);
      radians = (float)atan2(op == ANGLE ? -cross : cross, dot);
    }
    if (op == ANGLE_RAD) {
      return zxv_number(radians);
    }
    float degrees = radians * (float)(180 / M_PI);
    if (degrees < 0 && !(op == ANGLE && u_is_object(u_at(args, 0)))) {
      degrees += 360;
    }
    return zxv_number(degrees);
  }
  case SET_ANGLE:
  case SET_ANGLE_RAD:
    if (op == SET_ANGLE) {
      b.x = (float)(b.x * (float)(M_PI / 180));
    }
    return position(self, zp_rotate((ZpVec){(float)zp_length(a), 0}, b.x));
  case AROUND_DEG:
  case AROUND_RAD: {
    float radians = (float)u_at_number(args, 1);
    if (op == AROUND_DEG) {
      radians *= (float)(M_PI / 180);
    }
    return position(self, zp_add(zp_rotate(zp_sub(a, b), radians), b));
  }
  case ROTATE90:
    return position(self, b.x >= 0 ? (ZpVec){-a.y, a.x} : (ZpVec){a.y, -a.x});
  case EPSILON_EQUALS: {
    if (u_is_null(u_at(args, 0))) {
      return zxv_boolean(0);
    }
    int index = u_is_object(u_at(args, 0)) ? 1 : 2;
    float epsilon =
        u_is_undefined(u_at(args, index)) ? 0.000001f : (float)u_at_number(args, index);
    return zxv_boolean(
        !(fabs((float)(a.x - b.x)) > epsilon || fabs((float)(a.y - b.y)) > epsilon));
  }
  case IS_UNIT: {
    float margin = u_is_undefined(u_at(args, 0)) ? 0.000000001f : b.x;
    return zxv_boolean(fabs((float)zp_dot(a, a) - 1.0f) < margin);
  }
  case SAME_DIRECTION:
    return zxv_boolean(vector2_float_dot(a, b) > 0);
  case OPPOSITE_DIRECTION:
    return zxv_boolean(vector2_float_dot(a, b) < 0);
  case ON_LINE:
  case COLLINEAR:
  case OPPOSITE_COLLINEAR:
  case PERPENDICULAR: {
    float epsilon =
        u_is_undefined(u_at(args, 1)) ? 0.000001f : (float)u_at_number(args, 1);
    float value =
        (float)(op == PERPENDICULAR ? vector2_float_dot(a, b) : zp_cross(a, b));
    int matches = fabs(value) <= epsilon;
    if (op == COLLINEAR) {
      matches = matches && vector2_float_dot(a, b) > 0;
    }
    if (op == OPPOSITE_COLLINEAR) {
      matches = matches && vector2_float_dot(a, b) < 0;
    }
    return zxv_boolean(matches);
  }
  case DEGREES:
    b.x = (float)(b.x * (float)(M_PI / 180));
    break;
  }
  return position(self, zp_rotate(a, b.x));
}

static zx_value vector(ZpVec p) {
  const char *names[] = {"set",
                         "cpy",
                         "add",
                         "sub",
                         "scl",
                         "nor",
                         "len",
                         "len2",
                         "dst",
                         "dst2",
                         "dot",
                         "crs",
                         "isZero",
                         "setZero",
                         "lerp",
                         "interpolate",
                         "rotateRad",
                         "rotateDeg",
                         "mulAdd",
                         "limit",
                         "limit2",
                         "clamp",
                         "setLength",
                         "setLength2",
                         "angle",
                         "angleDeg",
                         "angleRad",
                         "setAngleDeg",
                         "setAngleRad",
                         "rotateAroundDeg",
                         "rotateAroundRad",
                         "rotate90",
                         "epsilonEquals",
                         "isUnit",
                         "isOnLine",
                         "isCollinear",
                         "isCollinearOpposite",
                         "isPerpendicular",
                         "hasSameDirection",
                         "hasOppositeDirection"};
  zx_value self = position(vector_fields(2), p);
  /* Match the nominal class marker emitted for Java source instances. */
  u_set(self, "[[java:com.badlogic.gdx.math.Vector2]]", zxv_boolean(1));
  u_set(self, "mul", u_bind(gdx_matrix_vector, self, 2, 0));
  for (int i = 0; i <= OPPOSITE_DIRECTION; ++i) {
    u_set(self, names[i], u_bind(vector_method, self, i, 0));
  }
  u_set(self, "setAngle", u_get(self, "setAngleDeg"));
  u_set(self, "rotate", u_get(self, "rotateDeg"));
  u_set(self, "rotateAround", u_get(self, "rotateAroundDeg"));
  return self;
}

static zx_value new_vector(zx_value context, zx_value args) {
  return vector(pair(args));
}

enum {
  RECT_SET,
  POSITION,
  SIZE,
  CENTER,
  GET_CENTER,
  CONTAINS,
  OVERLAPS,
  AREA,
  PERIMETER,
  GET_POSITION,
  GET_SIZE,
  ASPECT,
  MERGE,
  FIT_INSIDE,
  FIT_OUTSIDE,
  RECT_HASH,
  RECT_EQUALS,
  GET_X,
  GET_Y,
  GET_W,
  GET_H,
  SET_X,
  SET_Y,
  SET_W,
  SET_H
};

static zx_value rect_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  ZpVec a = coords(self), b = pair(args);
  float w = u_num(self, "width"), h = u_num(self, "height");
  const char *keys[] = {"x", "y", "width", "height"};
  if (op >= SET_X) {
    u_number(self, keys[op - SET_X], (float)u_at_number(args, 0));
    return self;
  }
  if (op >= GET_X) {
    return u_get(self, keys[op - GET_X]);
  }
  switch (op) {
  case RECT_HASH:
  case RECT_EQUALS: {
    if (op == RECT_EQUALS &&
        (!u_is_object(first) || u_is_undefined(u_get(first, "__gdxRectangle")))) {
      return zxv_boolean(0);
    }
    const char *order[] = {"height", "width", "x", "y"};
    uint32_t hash = 1;
    for (int i = 0; i < 4; i++) {
      uint32_t bits = gdx_float_bits(u_num(self, order[i]));
      if (op == RECT_HASH) {
        hash = hash * 31u + bits;
      } else if (bits != gdx_float_bits(u_num(first, order[i]))) {
        return zxv_boolean(0);
      }
    }
    return op == RECT_HASH ? zxv_number(gdx_i32(hash)) : zxv_boolean(1);
  }
  case RECT_SET:
    position(self, b);
    w = u_is_object(first) ? u_num(first, "width") : u_at_number(args, 2);
    h = u_is_object(first) ? u_num(first, "height") : u_at_number(args, 3);
    break;
  case POSITION:
    return position(self, b);
  case SIZE:
    w = b.x;
    h = u_is_undefined(u_at(args, 1)) ? w : b.y;
    break;
  case CENTER:
    return position(self, zp_sub(b, (ZpVec){w / 2, h / 2}));
  case GET_CENTER:
    return position(first, zp_add(a, (ZpVec){w / 2, h / 2}));
  case GET_POSITION:
    return position(first, a);
  case GET_SIZE:
    return position(first, (ZpVec){w, h});
  case ASPECT:
    return zxv_number(h == 0 ? NAN : w / h);
  case MERGE: {
    if (zxv_is_array(first)) {
      /* Defer all writes until the last point, as a null point aborts the merge. */
      float left = a.x, bottom = a.y, right = left + w, top = bottom + h;
      int count = zxv_length(first);
      for (int i = 0; i < count; ++i) {
        zx_value point = u_at(first, i);
        if (u_is_null(point)) {
          zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
        }
        ZpVec v = coords(point);
        left = isnan(v.x) || isnan(left) ? NAN : fmin(left, v.x);
        bottom = isnan(v.y) || isnan(bottom) ? NAN : fmin(bottom, v.y);
        right = isnan(v.x) || isnan(right) ? NAN : fmax(right, v.x);
        top = isnan(v.y) || isnan(top) ? NAN : fmax(top, v.y);
      }
      position(self, (ZpVec){left, bottom});
      w = right - left;
      h = top - bottom;
      break;
    }
    float right = b.x, top = b.y;
    if (u_is_object(first) && zxv_is_number(u_get(first, "width"))) {
      right += (float)u_num(first, "width");
      top += (float)u_num(first, "height");
    }
    float x = fmin(a.x, b.x), y = fmin(a.y, b.y);
    w = fmax(a.x + w, right) - x;
    h = fmax(a.y + h, top) - y;
    position(self, (ZpVec){x, y});
    break;
  }
  case FIT_INSIDE:
  case FIT_OUTSIDE: {
    float rw = u_num(first, "width"), rh = u_num(first, "height");
    float ratio = h == 0 ? NAN : w / h;
    float target = rh == 0 ? NAN : rw / rh;
    if (op == FIT_INSIDE ? ratio < target : ratio > target) {
      w = rh * ratio;
      h = rh;
    } else {
      w = rw;
      h = rw / ratio;
    }
    position(self,
             (ZpVec){(float)(b.x + rw / 2) - w / 2, (float)(b.y + rh / 2) - h / 2});
    break;
  }
  case CONTAINS:
    if (u_is_object(first) && zxv_is_number(u_get(first, "radius"))) {
      float radius = u_num(first, "radius");
      return zxv_boolean(
          (float)(b.x - radius) >= a.x && (float)(b.x + radius) <= (float)(a.x + w) &&
          (float)(b.y - radius) >= a.y && (float)(b.y + radius) <= (float)(a.y + h));
    }
    if (u_is_object(first) && zxv_is_number(u_get(first, "width"))) {
      return zxv_boolean(b.x > a.x && b.y > a.y &&
                         b.x + u_num(first, "width") < a.x + w &&
                         b.y + u_num(first, "height") < a.y + h);
    }
    return zxv_boolean(b.x >= a.x && b.y >= a.y && b.x <= a.x + w && b.y <= a.y + h);
  case OVERLAPS:
    /* libGDX requires strict overlap. Edge contact alone is a miss. */
    return zxv_boolean(a.x < b.x + u_num(first, "width") && a.x + w > b.x &&
                       a.y < b.y + u_num(first, "height") && a.y + h > b.y);
  case AREA:
    return zxv_number(w * h);
  case PERIMETER:
    return zxv_number(2 * (w + h));
  }
  u_number(self, "width", w);
  u_number(self, "height", h);
  return self;
}

static zx_value new_rectangle(zx_value context, zx_value args) {
  const char *names[] = {
      "set",       "setPosition",    "setSize", "setCenter", "getCenter",
      "contains",  "overlaps",       "area",    "perimeter", "getPosition",
      "getSize",   "getAspectRatio", "merge",   "fitInside", "fitOutside",
      "hashCode",  "equals",         "getX",    "getY",      "getWidth",
      "getHeight", "setX",           "setY",    "setWidth",  "setHeight"};
  zx_value self = zxv_object(), storage = zxv_object();
  u_set(self, "__gdxRectangle", zxv_boolean(1));
  const char *fields[] = {"x", "y", "width", "height"};
  for (int i = 0; i < 4; i++) {
    gdx_number_field(self, storage, fields[i], 0, zxv_number(0));
  }
  for (int i = 0; i <= SET_H; ++i) {
    u_set(self, names[i], u_bind(rect_method, self, i, 0));
  }
  u_set(self, "toString", u_bind(vector_string_method, self, 0, 4));
  u_set(self, "fromString", u_bind(vector_string_method, self, 1, 4));
  return zxv_call(u_get(self, "set"), args);
}

#include "geometry_utils.h"

/* Scaling.apply shares one mutable Vector2 across all nine strategies. */
enum {
  SCALE_FIT,
  SCALE_CONTAIN,
  SCALE_FILL,
  SCALE_X,
  SCALE_Y,
  STRETCH,
  STRETCH_X,
  STRETCH_Y,
  SCALE_NONE
};

static float scale_ratio(float a, float b) {
  if (b != 0) {
    return a / b;
  }
  if (a == 0 || isnan(a)) {
    return NAN;
  }
  return (gdx_float_bits(a) ^ gdx_float_bits(b)) >> 31 ? -INFINITY : INFINITY;
}

static zx_value scale_size(zx_value binding, zx_value args) {
  zx_value out = u_at(binding, 0);
  int mode = u_int(binding, 1);
  float w = u_at_number(args, 0), h = u_at_number(args, 1);
  float tw = u_at_number(args, 2), th = u_at_number(args, 3);
  if (mode >= STRETCH) {
    return position(out, (ZpVec){mode == STRETCH || mode == STRETCH_X ? tw : w,
                                 mode == STRETCH || mode == STRETCH_Y ? th : h});
  }
  int horizontal = mode == SCALE_X;
  if (mode <= SCALE_FILL) {
    float target = scale_ratio(th, tw), source = scale_ratio(h, w);
    horizontal = mode == SCALE_FILL ? target < source : target > source;
  }
  float scale = horizontal ? scale_ratio(tw, w) : scale_ratio(th, h);
  if (mode == SCALE_CONTAIN && scale > 1) {
    scale = 1;
  }
  return position(out, (ZpVec){w * scale, h * scale});
}

static zx_value scaling_modes(void) {
  zx_value modes = zxv_object(), out = vector((ZpVec){0, 0});
  const char *names[] = {"fit",     "contain",  "fill",     "fillX", "fillY",
                         "stretch", "stretchX", "stretchY", "none"};
  for (int i = 0; i <= SCALE_NONE; i++) {
    u_set(modes, names[i], zxv_record("apply", u_bind(scale_size, out, i, 0)));
  }
  return modes;
}

static void zx_module_init(void) {
  zxv_type_source(
      "export interface Scaling { apply(sourceWidth: number, sourceHeight: number, "
      "targetWidth: number, targetHeight: number): Vector2; }\n"
      "export declare const Scaling: { readonly fit: Scaling; readonly contain: "
      "Scaling; readonly fill: Scaling; readonly fillX: Scaling; readonly fillY: "
      "Scaling; readonly stretch: Scaling; readonly stretchX: Scaling; readonly "
      "stretchY: Scaling; readonly none: Scaling; };\n"
      "export interface VertexPath { getVertices(): number[]; "
      "getTransformedVertices(): number[]; getBoundingRectangle(): Rectangle; "
      "contains(point: Vector2): boolean; contains(x: number, y: number): boolean; "
      "dirty(): void; setVertices(vertices: number[]): void; setOrigin(x: number, y: "
      "number): void; setPosition(x: number, y: number): void; translate(x: number, y: "
      "number): void; setRotation(degrees: number): void; rotate(degrees: number): "
      "void; setScale(x: number, y: number): void; scale(amount: number): void; "
      "getX(): number; getY(): number; getOriginX(): number; getOriginY(): number; "
      "getScaleX(): number; getScaleY(): number; getRotation(): number; }\n"
      "export interface Polygon extends VertexPath { area(): number; getVertexCount(): "
      "number; setVertex(index: number, x: number, y: number): void; getVertex(index: "
      "number, out: Vector2): Vector2; getCentroid(out: Vector2): Vector2; "
      "resetTransformations(): void; }\n"
      "export interface Polyline extends VertexPath { getLength(): number; "
      "getScaledLength(): number; calculateLength(): void; calculateScaledLength(): "
      "void; }\n"
      "export declare const Polygon: { new (vertices?: number[]): Polygon; };\n"
      "export declare const Polyline: { new (vertices?: number[]): Polyline; };\n"
      "export declare const GeometryUtils: { polygonArea(vertices: number[], offset: "
      "number, count: number): number; polygonCentroid(vertices: number[], offset: "
      "number, count: number, out: Vector2): Vector2; isClockwise(vertices: number[], "
      "offset: number, count: number): boolean; isCCW(vertices: number[], offset: "
      "number, count: number): boolean; ensureClockwise(vertices: number[]): void; "
      "ensureClockwise(vertices: number[], offset: number, count: number): void; "
      "ensureCCW(vertices: number[]): void; ensureCCW(vertices: number[], offset: "
      "number, count: number): void; reverseVertices(vertices: number[], offset: "
      "number, count: number): void; toBarycoord(p: Vector2, a: Vector2, b: Vector2, "
      "c: Vector2, out: Vector2): Vector2; fromBarycoord(p: Vector2, a: Vector2, b: "
      "Vector2, c: Vector2, out: Vector2): Vector2; fromBarycoord(p: Vector2, a: "
      "number, b: number, c: number): number; barycoordInsideTriangle(p: Vector2): "
      "boolean; lowestPositiveRoot(a: number, b: number, c: number): number; "
      "colinear(x1: number, y1: number, x2: number, y2: number, x3: number, y3: "
      "number): boolean; triangleArea(x1: number, y1: number, x2: number, y2: number, "
      "x3: number, y3: number): number; triangleCircumcenter(x1: number, y1: number, "
      "x2: number, y2: number, x3: number, y3: number, out: Vector2): Vector2; "
      "triangleCircumradius(x1: number, y1: number, x2: number, y2: number, x3: "
      "number, y3: number): number; triangleQuality(x1: number, y1: number, x2: "
      "number, y2: number, x3: number, y3: number): number; triangleCentroid(x1: "
      "number, y1: number, x2: number, y2: number, x3: number, y3: number, out: "
      "Vector2): Vector2; quadrilateralCentroid(x1: number, y1: number, x2: number, "
      "y2: number, x3: number, y3: number, x4: number, y4: number, out: Vector2): "
      "Vector2; };\n"
      "export interface Vector<T> { cpy(): T; len(): number; len2(): number; "
      "set(value:T):T; add(value:T):T; sub(value:T):T; scl(value:number|T):T; "
      "nor():T; dot(value:T):number; dst(value:T):number; dst2(value:T):number; "
      "limit(length:number):T; limit2(length2:number):T; clamp(min:number, "
      "max:number):T; setLength(length:number):T; setLength2(length2:number):T; "
      "lerp(target:T, alpha:number):T; interpolate(target:T, alpha:number, "
      "curve:{apply(a:number):number}):T; setToRandomDirection():T; "
      "isUnit(epsilon?:number):boolean; isZero(epsilon?:number):boolean; "
      "isOnLine(other:T,epsilon?:number):boolean; "
      "isCollinear(other:T,epsilon?:number):boolean; "
      "isCollinearOpposite(other:T,epsilon?:number):boolean; "
      "isPerpendicular(other:T,epsilon?:number):boolean; "
      "hasSameDirection(other:T):boolean;hasOppositeDirection(other:T):boolean;"
      "epsilonEquals(other:T,epsilon:number):boolean;mulAdd(other:T,scalar:number|T):T;"
      "setZero():T; "
      "} "
      "export interface Vector2 { setToRandomDirection(): Vector2; toString(): string; "
      "fromString(text: string): "
      "Vector2; idt(other: Vector2 | null): boolean; equals(other: "
      "unknown): boolean; hashCode(): number; x: number; y: number; set(value: Vector2 "
      "| "
      "number, y?: number): Vector2; cpy(): Vector2; add(value: Vector2 | number, "
      "y?: number): Vector2; sub(value: Vector2 | number, y?: number): Vector2; "
      "scl(value: Vector2 | number, y?: number): Vector2; nor(): Vector2; len(): "
      "number; len2(): number; dst(value: Vector2 | number, y?: number): number; "
      "dst2(value: Vector2 | number, y?: number): number; dot(value: Vector2 | "
      "number, y?: number): number; crs(value: Vector2 | number, y?: number): "
      "number; isZero(margin?: number): boolean; setZero(): Vector2; lerp(target: "
      "Vector2, alpha: number): Vector2; interpolate(target: Vector2, alpha: number, "
      "interpolation: { apply(alpha: number): number }): Vector2; rotateRad(radians: "
      "number): Vector2; "
      "rotateDeg(degrees: number): Vector2; mulAdd(value: Vector2, scalar: number | "
      "Vector2): Vector2; limit(length: number): Vector2; limit2(lengthSquared: "
      "number): Vector2; clamp(min: number, max: number): Vector2; "
      "setLength(length: number): Vector2; setLength2(lengthSquared: number): "
      "Vector2; angle(reference?: Vector2): number; angleDeg(reference?: Vector2): "
      "number; angleRad(reference?: Vector2): number; setAngle(degrees: number): "
      "Vector2; setAngleDeg(degrees: number): Vector2; setAngleRad(radians: "
      "number): Vector2; rotate(degrees: number): Vector2; rotateAround(reference: "
      "Vector2, degrees: number): Vector2; rotateAroundDeg(reference: Vector2, "
      "degrees: number): Vector2; rotateAroundRad(reference: Vector2, radians: "
      "number): Vector2; rotate90(direction: number): Vector2; epsilonEquals( "
      "value: Vector2 | number | null, yOrEpsilon?: number, epsilon?: number ): "
      "boolean; isUnit(margin?: number): boolean; isOnLine(other: Vector2, "
      "epsilon?: number): boolean; isCollinear(other: Vector2, epsilon?: number): "
      "boolean; isCollinearOpposite(other: Vector2, epsilon?: number): boolean; "
      "isPerpendicular(other: Vector2, epsilon?: number): boolean; "
      "hasSameDirection(other: Vector2): boolean; hasOppositeDirection(other: "
      "Vector2): boolean; mul(matrix: {val: number[]}): Vector2; }\n"
      "export interface Rectangle { x: number; y: number; width: number; height: "
      "number; toString(): string; fromString(value: string): Rectangle; set(x: "
      "Rectangle | number, y?: number, width?: number, height?: "
      "number): Rectangle; setPosition(x: Vector2 | number, y?: number): Rectangle; "
      "setSize(width: number, height?: number): Rectangle; setCenter(x: Vector2 | "
      "number, y?: number): Rectangle; getCenter(out: Vector2): Vector2; "
      "equals(other: unknown): boolean; hashCode(): number; "
      "contains(x: Vector2 | Rectangle | {x: number; y: number; radius: number} | "
      "number, y?: number): boolean; "
      "overlaps(other: Rectangle): boolean; area(): number; perimeter(): number; "
      "getPosition(out: Vector2): Vector2; getSize(out: Vector2): Vector2; "
      "getAspectRatio(): number; merge(value: Rectangle | Vector2 | Vector2[] | "
      "number, y?: "
      "number): Rectangle; fitInside(other: Rectangle): Rectangle; "
      "fitOutside(other: Rectangle): Rectangle; getX(): number; getY(): number; "
      "getWidth(): number; getHeight(): number; setX(x: number): Rectangle; setY(y: "
      "number): Rectangle; setWidth(width: number): Rectangle; setHeight(height: "
      "number): Rectangle; }\n"
      "export declare const Vector2: { new (x?: number | Vector2, y?: number): "
      "Vector2; X: Vector2; Y: Vector2; Zero: Vector2; One: Vector2; len(x: number, y: "
      "number): number; len2(x: number, y: number): number; dot(x1: number, y1: "
      "number, x2: number, y2: number): number; dst(x1: number, y1: number, x2: "
      "number, y2: number): number; dst2(x1: number, y1: number, x2: number, y2: "
      "number): number; angleDeg(x: number, y: number): number; angleRad(x: number, y: "
      "number): number; };\n"
      "export declare const Rectangle: { new (x?: number | Rectangle, y?: number, "
      "width?: number, height?: number): Rectangle; readonly tmp: Rectangle; readonly "
      "tmp2: Rectangle; };\n");
  zx_value constructor = zxv_bind(new_vector, zxv_undefined());
  vector_statics(constructor, 2);
  u_set(constructor, "X", vector((ZpVec){1, 0}));
  u_set(constructor, "Y", vector((ZpVec){0, 1}));
  u_set(constructor, "Zero", vector((ZpVec){0, 0}));
  u_set(constructor, "One", vector((ZpVec){1, 1}));
  zxv_export("Vector2", constructor);
  zxv_export("Scaling", scaling_modes());
  zx_value rectangle = zxv_bind(new_rectangle, zxv_undefined());
  u_set(rectangle, "tmp", new_rectangle(zxv_undefined(), zxv_array()));
  u_set(rectangle, "tmp2", new_rectangle(zxv_undefined(), zxv_array()));
  zxv_export("Rectangle", rectangle);
  zxv_export("Polygon", zxv_bind(poly_new, zxv_boolean(0)));
  zxv_export("Polyline", zxv_bind(poly_new, zxv_boolean(1)));
  zxv_export("GeometryUtils", geometry_utilities());
}
