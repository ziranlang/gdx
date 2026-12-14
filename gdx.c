#include "../ui/components.h"
#include "../math/ziran_vector.h"

/* Ziran's geometry works in doubles. Round at the libGDX float boundary. */
static ZpVec coords(zx_value v) {
  return (ZpVec){(float)u_num(v, "x"), (float)u_num(v, "y")};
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
  RADIANS,
  DEGREES,
  MUL_ADD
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
    return zxv_number((float)zp_dot(a, b));
  case CROSS:
    return zxv_number((float)zp_cross(a, b));
  case IS_ZERO:
    return zxv_boolean(a.x == 0 && a.y == 0);
  case ZERO:
    return position(self, (ZpVec){0, 0});
  case LERP: {
    float t = u_at_number(args, 1);
    return position(self, zp_add(zp_mul(a, 1.0f - t), zp_mul(b, t)));
  }
  case MUL_ADD:
    return position(self, zp_add(a, zp_mul(b, (float)u_at_number(args, 1))));
  case DEGREES:
    b.x = (float)(b.x * (float)(M_PI / 180));
    break;
  }
  return position(self, zp_rotate(a, b.x));
}

static zx_value vector(ZpVec p) {
  const char *names[] = {"set",       "cpy",       "add",    "sub",     "scl",
                         "nor",       "len",       "len2",   "dst",     "dst2",
                         "dot",       "crs",       "isZero", "setZero", "lerp",
                         "rotateRad", "rotateDeg", "mulAdd"};
  zx_value self = position(zxv_object(), p);
  for (int i = 0; i <= MUL_ADD; ++i) {
    u_set(self, names[i], u_bind(vector_method, self, i, 0));
  }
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
  case CONTAINS:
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
      "set",       "setPosition", "setSize",   "setCenter", "getCenter", "contains",
      "overlaps",  "area",        "perimeter", "getX",      "getY",      "getWidth",
      "getHeight", "setX",        "setY",      "setWidth",  "setHeight"};
  zx_value self = zxv_object();
  for (int i = 0; i <= SET_H; ++i) {
    u_set(self, names[i], u_bind(rect_method, self, i, 0));
  }
  return zxv_call(u_get(self, "set"), args);
}

static void zx_module_init(void) {
  zxv_types("./gdx.types.d.ts");
  zxv_export("Vector2", zxv_bind(new_vector, zxv_undefined()),
             "{ new (x?: number | Vector2, y?: number): Vector2 }");
  zxv_export("Rectangle", zxv_bind(new_rectangle, zxv_undefined()),
             "{ new (x?: number | Rectangle, y?: number, width?: number, height?: "
             "number): Rectangle }");
}
