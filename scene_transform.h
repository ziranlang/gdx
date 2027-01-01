#ifndef GDX_SCENE_TRANSFORM_H
#define GDX_SCENE_TRANSFORM_H

/* Positions favor top/right on contradictory flags. Origins favor bottom/left. */
static float scene_offset(zx_value self, int align, int vertical, int origin) {
  int near = align & (vertical ? 4 : 8), far = align & (vertical ? 2 : 16);
  float size = vertical ? u_num(self, "_height") : u_num(self, "_width");
  if (near && (origin || !far)) {
    return 0;
  }
  return far ? size : size / 2;
}

enum {
  SC_X,
  SC_Y,
  SC_SET_X,
  SC_SET_Y,
  SC_RIGHT,
  SC_TOP,
  SC_POSITION,
  SC_MOVE,
  SC_SIZE,
  SC_GROW,
  SC_BOUNDS,
  SC_ORIGIN,
  SC_SCALE,
  SC_SCALE_BY,
  SC_ROTATE,
  SC_COLOR
};

static zx_value scene_geometry(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), n = zxv_length(args);
  float a = u_at_number(args, 0), b = n == 1 ? a : u_at_number(args, 1);
  if (op == SC_X || op == SC_Y || op == SC_RIGHT || op == SC_TOP) {
    int y = op == SC_Y || op == SC_TOP;
    float v = y ? u_num(self, "y") : u_num(self, "x");
    if (op == SC_RIGHT || op == SC_TOP) {
      v += scene_offset(self, 18, y, 0);
    } else if (n) {
      v += scene_offset(self, u_int(args, 0), y, 0);
    }
    return zxv_number(v);
  }
  if (op == SC_SET_X || op == SC_SET_Y) {
    if (n > 1) {
      a -= scene_offset(self, u_int(args, 1), op == SC_SET_Y, 0);
    }
    if (op == SC_SET_X) {
      u_number(self, "x", a);
    } else {
      u_number(self, "y", a);
    }
  } else if (op == SC_POSITION || op == SC_MOVE || op == SC_BOUNDS) {
    if (op == SC_POSITION && n == 3) {
      a -= scene_offset(self, u_int(args, 2), 0, 0);
      b -= scene_offset(self, u_int(args, 2), 1, 0);
    } else if (op == SC_MOVE) {
      a += (float)u_num(self, "x");
      b += (float)u_num(self, "y");
    } else if (op == SC_BOUNDS) {
      u_number(self, "_width", (float)u_at_number(args, 2));
      u_number(self, "_height", (float)u_at_number(args, 3));
    }
    u_number(self, "x", a);
    u_number(self, "y", b);
  } else if (op == SC_SIZE || op == SC_GROW) {
    if (op == SC_GROW) {
      a += (float)u_num(self, "_width");
      b += (float)u_num(self, "_height");
    }
    u_number(self, "_width", a);
    u_number(self, "_height", b);
  } else if (op == SC_ORIGIN) {
    if (n == 1) {
      a = scene_offset(self, u_int(args, 0), 0, 1);
      b = scene_offset(self, u_int(args, 0), 1, 1);
    }
    u_number(self, "originX", a);
    u_number(self, "originY", b);
  } else if (op == SC_SCALE || op == SC_SCALE_BY) {
    if (op == SC_SCALE_BY) {
      a += (float)u_num(self, "scaleX");
      b += (float)u_num(self, "scaleY");
    }
    u_number(self, "scaleX", a);
    u_number(self, "scaleY", b);
  } else if (op == SC_ROTATE && a != 0) {
    u_number(self, "rotation", (float)fmod((float)u_num(self, "rotation") + a, 360));
  } else if (op == SC_COLOR) {
    if (u_is_null(u_at(args, 0))) {
      contract_error("NullPointerException");
    }
    zxv_call(u_get(u_get(self, "color"), "set"), args);
  }
  return zxv_undefined();
}

/* Preserve libGDX's float operations and the unit-scale translation fast path.
 * Applying an origin to the latter would lose low bits at large origins. */
static void scene_transform(zx_value actor, zx_value point, int inverse) {
  float x = u_num(point, "x"), y = u_num(point, "y");
  float tx = u_num(actor, "x"), ty = u_num(actor, "y");
  float sx = u_num(actor, "scaleX"), sy = u_num(actor, "scaleY");
  float ox = u_num(actor, "originX"), oy = u_num(actor, "originY");
  float angle = u_num(actor, "rotation");
  if (angle == 0 && sx == 1 && sy == 1) {
    x += inverse ? -tx : tx;
    y += inverse ? -ty : ty;
  } else {
    float a = inverse ? x - tx - ox : (x - ox) * sx;
    float b = inverse ? y - ty - oy : (y - oy) * sy;
    x = a;
    y = b;
    if (angle != 0) {
      float radians = (inverse ? angle : -angle) * (3.14159265358979323846f / 180);
      float c = cos(radians), s = sin(radians);
      x = a * c + b * s;
      y = b * c - a * s;
    }
    x = inverse ? x / sx + ox : x + ox + tx;
    y = inverse ? y / sy + oy : y + oy + ty;
  }
  u_number(point, "x", x);
  u_number(point, "y", y);
}

static void scene_not_related(const char *text, zx_value actor) {
  gdx_raise_with("IllegalArgumentException", text,
                 u_is_null(actor) ? actor : gdx_invoke(actor, "toString", zxv_array()));
}

static void scene_descend(zx_value ancestor, zx_value actor, zx_value point) {
  zx_value parent = u_get(actor, "parent");
  if (!zxv_equal(parent, ancestor)) {
    if (u_is_null(parent)) {
      scene_not_related("Actor is not a descendant: ", actor);
    } else {
      scene_descend(ancestor, parent, point);
    }
  }
  scene_transform(actor, point, 1);
}

enum {
  SC_PARENT_LOCAL,
  SC_LOCAL_PARENT,
  SC_STAGE_LOCAL,
  SC_LOCAL_STAGE,
  SC_ASCEND,
  SC_TRANSFER,
  SC_DESCEND
};

static zx_value scene_coordinates(zx_value binding, zx_value args) {
  zx_value actor = u_at(binding, 0), other = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op >= SC_ASCEND) {
    other = scene_actor_ref(other);
  }
  zx_value point = op >= SC_ASCEND ? u_at(args, 1) : other;
  if (op == SC_LOCAL_PARENT || op == SC_PARENT_LOCAL) {
    scene_transform(actor, point, op == SC_PARENT_LOCAL);
  } else if (op == SC_STAGE_LOCAL) {
    scene_descend(zxv_null(), actor, point);
  } else if (op == SC_DESCEND) {
    scene_descend(actor, other, point);
  } else {
    zx_value end = op == SC_ASCEND ? other : zxv_null();
    do {
      scene_transform(actor, point, 0);
      actor = u_get(actor, "parent");
      if (zxv_equal(actor, end)) {
        break;
      }
      if (u_is_null(actor)) {
        scene_not_related("Actor is not an ascendant: ", end);
        break;
      }
    } while (1);
    if (op == SC_TRANSFER) {
      scene_descend(zxv_null(), other, point);
    }
  }
  return point;
}

static void scene_geometry_init(zx_value self) {
  const char *keys[] = {"_width",   "_height", "originX", "originY",
                        "rotation", "scaleX",  "scaleY"};
  const char *getters[] = {"getWidth",    "getHeight", "getOriginX", "getOriginY",
                           "getRotation", "getScaleX", "getScaleY"};
  const char *setters[] = {"setWidth",    "setHeight", "setOriginX", "setOriginY",
                           "setRotation", "setScaleX", "setScaleY"};
  for (int i = 0; i < 7; i++) {
    u_number(self, keys[i], i >= 5 ? 1 : 0);
    scene_property(self, keys[i], getters[i], setters[i], 0);
  }
  u_number(self, "x", 0);
  u_number(self, "y", 0);
  zx_value one = zxv_number(1);
  u_set(self, "color",
        zxv_call(zxv_import("./color.c", "Color"), zxv_list(one, one, one, one)));
  scene_read(self, "color", "getColor");
  const char *methods[] = {"getX",     "getY",    "setX",        "setY",
                           "getRight", "getTop",  "setPosition", "moveBy",
                           "setSize",  "sizeBy",  "setBounds",   "setOrigin",
                           "setScale", "scaleBy", "rotateBy",    "setColor"};
  for (int i = 0; i < 16; i++) {
    u_set(self, methods[i], u_bind(scene_geometry, self, i, 0));
  }
  const char *coords[] = {"parentToLocalCoordinates",    "localToParentCoordinates",
                          "stageToLocalCoordinates",     "localToStageCoordinates",
                          "localToAscendantCoordinates", "localToActorCoordinates"};
  for (int i = 0; i < 6; i++) {
    u_set(self, coords[i], u_bind(scene_coordinates, self, i, 0));
  }
}
#endif
