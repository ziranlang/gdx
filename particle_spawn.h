#ifndef GDX_PARTICLE_SPAWN_H
#define GDX_PARTICLE_SPAWN_H
#include "particle_values.h"

/* The order and type of the random draws are observable through MathUtils.random.
 * Match the libGDX 1.14.2 primitive spawn shapes (Apache-2.0). */
enum { SPAWN_POINT, SPAWN_LINE, SPAWN_RECT, SPAWN_CYLINDER, SPAWN_ELLIPSE };

static const char *spawn_sizes[] = {"spawnWidthValue", "spawnHeightValue",
                                    "spawnDepthValue"};
static const char *spawn_offsets[] = {"xOffsetValue", "yOffsetValue", "zOffsetValue"};
static const char *spawn_axes[] = {"x", "y", "z"};

#define SPATIAL_VALUES "com.badlogic.gdx.graphics.g3d.particles.values."

static zx_value spatial_value(int kind, zx_value scratch) {
  zx_value self = particle_curve_value(kind, scratch, 1);
  gdx_implement(self, SPATIAL_VALUES "ParticleValue");
  if (kind == PV_SCALED) {
    gdx_implement(self, SPATIAL_VALUES "RangedNumericValue");
  }
  return gdx_identify(self, kind == PV_SCALED     ? SPATIAL_VALUES "ScaledNumericValue"
                            : kind == PV_RANGE    ? SPATIAL_VALUES "RangedNumericValue"
                            : kind == PV_NUMERIC  ? SPATIAL_VALUES "NumericValue"
                            : kind == PV_GRADIENT ? SPATIAL_VALUES "GradientColorValue"
                                                  : SPATIAL_VALUES "ParticleValue");
}

static zx_value spatial_value_new(zx_value binding, zx_value args) {
  zx_value self = spatial_value(u_int(binding, 1), u_at(binding, 0));
  if (!u_is_undefined(u_at(args, 0))) {
    zxv_method1(self, "load", u_at(args, 0));
  }
  return self;
}

static int spawn_int(zx_value random, int bound) {
  return (int)zxv_as_number(zxv_method1(random, "nextInt", zxv_number(bound)));
}

static float spawn_signed(zx_value random, float span, int edge) {
  if (edge) {
    return (spawn_int(random, 2) ? span : -span) / 2;
  }
  return gdx_draw(random) * span - span / 2;
}

static ZxMathVec3 spawn_box(zx_value random, float width, float height, float depth,
                            int edge) {
  float size[] = {width, height, depth};
  float result[3];
  // X and Z faces choose Y first. Y faces choose X first.
  int order[] = {0, 1, 2};
  if (edge) {
    int face = spawn_int(random, 3);
    order[0] = face == 0 ? 0 : face == 1 ? 2 : 1;
    order[1] = face == 2 ? 0 : 1;
    order[2] = face == 1 ? 0 : 2;
  }
  for (int i = 0; i < 3; i++) {
    int axis = order[i];
    result[axis] =
        spawn_signed(random, size[axis], edge && (i == 0 || result[order[0]] == 0));
  }
  return zx_vec3(result[0], result[1], result[2]);
}

static ZxMathVec3 spawn_cylinder(zx_value random, float width, float height,
                                 float depth, int edge) {
  float y = spawn_signed(random, height, 0);
  float rx = (edge ? width : gdx_draw(random) * width) / 2;
  float rz = (edge ? depth : gdx_draw(random) * depth) / 2;
  float angle;
  if (!rx) {
    angle = spawn_int(random, 2) ? 90 : -90;
  } else if (!rz) {
    angle = spawn_int(random, 2) ? 180 : 0;
  } else {
    angle = gdx_draw(random) * 360;
  }
  return zx_vec3(rx * gdx_sin(angle, 1, 1), y, rz * gdx_sin(angle, 1, 0));
}

static ZxMathVec3 spawn_ellipse(zx_value random, float rx, float ry, float rz, int edge,
                                zx_value side) {
  int half = u_is_null(side) ? 0 : u_num(side, "__ordinal");
  float t = gdx_draw(random) * (half == 1 ? GDX_PI : half == 2 ? -GDX_PI : 2 * GDX_PI);
  float c = gdx_sin(t, 0, 1), s = gdx_sin(t, 0, 0);
  if (edge) {
    if (!rx) {
      return zx_vec3(0, ry * s, rz * c);
    }
    if (!ry) {
      return zx_vec3(rx * c, 0, rz * s);
    }
    if (!rz) {
      return zx_vec3(rx * c, ry * s, 0);
    }
  } else {
    rx *= gdx_draw(random);
    ry *= gdx_draw(random);
    rz *= gdx_draw(random);
  }
  float z = gdx_draw(random) * 2 - 1;
  float r = (float)sqrt(1 - z * z);
  return zx_vec3(rx * r * c, ry * r * s, rz * z);
}

static zx_value spawn_aux(zx_value self, zx_value args) {
  zx_value random = u_get(zxv_import("./math.c", "MathUtils"), "random");
  zx_value low = u_get(self, "low"), diff = u_get(self, "diff");
  float size[3];
  for (int i = 0; i < 3; i++) {
    float scale = zxv_as_number(
        zxv_method1(u_get(self, spawn_sizes[i]), "getScale", u_at(args, 1)));
    size[i] = (float)u_at_number(low, i) + (float)u_at_number(diff, i) * scale;
  }
  float w = size[0], h = size[1], d = size[2];
  int edge = zxv_truth(u_get(self, "edges"));
  ZxMathVec3 result;
  switch ((int)u_num(self, "shapeKind")) {
  case SPAWN_LINE:
    result = zx_vec3_scale(zx_vec3(w, h, d), gdx_draw(random));
    break;
  case SPAWN_RECT:
    result = spawn_box(random, w, h, d, edge);
    break;
  case SPAWN_CYLINDER:
    result = spawn_cylinder(random, w, h, d, edge);
    break;
  case SPAWN_ELLIPSE:
    result = spawn_ellipse(random, w / 2, h / 2, d / 2, edge, u_get(self, "side"));
    break;
  default:
    result = zx_vec3(w, h, d);
    break;
  }
  v3_store(u_at(args, 0), result);
  return zxv_undefined();
}

static zx_value spawn_position(zx_value self, zx_value args) {
  zx_value out = u_at(args, 0);
  zxv_method2(self, "spawnAux", out, u_at(args, 1));
  for (int i = 0; i < 3; i++) {
    zx_value offset = u_get(self, spawn_offsets[i]);
    if (zxv_truth(u_get(offset, "active"))) {
      float change = zxv_as_number(zxv_method0(offset, "newLowValue"));
      u_number(out, spawn_axes[i], (float)u_num(out, spawn_axes[i]) + change);
    }
  }
  return out;
}

static zx_value spawn_new(zx_value kind, zx_value args);

enum {
  SPAWN_START,
  SPAWN_LOAD,
  SPAWN_COPY,
  SPAWN_ACTIVE,
  SPAWN_DIMENSIONS,
  SPAWN_GET,
  SPAWN_SET_EDGE,
  SPAWN_SET_SIDE
};

static zx_value spawn_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == SPAWN_COPY) {
    return spawn_new(u_get(self, "shapeBinding"), zxv_list(self));
  }
  if (op == SPAWN_GET) {
    int index = u_int(binding, 2);
    return u_get(self, index < 3 ? spawn_sizes[index] : index == 3 ? "edges" : "side");
  }
  if (op == SPAWN_SET_EDGE || op == SPAWN_SET_SIDE) {
    u_set(self, op == SPAWN_SET_EDGE ? "edges" : "side", first);
    return zxv_undefined();
  }
  if (op == SPAWN_LOAD) {
    if (zxv_length(args) == 2) {
      return zxv_undefined();
    }
    if (u_is_null(first)) {
      particle_null();
    }
    u_set(self, "active", u_get(first, "active"));
    u_set(self, "edges", u_get(first, "edges"));
    if (u_num(self, "shapeKind") == SPAWN_ELLIPSE) {
      u_set(self, "side", u_get(first, "side"));
    }
  }
  if (op == SPAWN_ACTIVE) {
    u_set(self, "active", first);
  }
  for (int i = 0; i < 3; i++) {
    zx_value size = u_get(self, spawn_sizes[i]);
    if (op == SPAWN_LOAD) {
      zxv_method1(u_get(self, spawn_offsets[i]), "load",
                  u_get(first, spawn_offsets[i]));
      zxv_method1(size, "load", u_get(first, spawn_sizes[i]));
    } else if (op == SPAWN_ACTIVE) {
      zxv_method1(size, "setActive", zxv_boolean(1));
    } else if (op == SPAWN_DIMENSIONS) {
      zxv_method1(size, "setHigh", u_at(args, i));
    } else if (op == SPAWN_START) {
      float low = zxv_as_number(zxv_method0(size, "newLowValue"));
      float diff = zxv_as_number(zxv_method0(size, "newHighValue"));
      if (!zxv_truth(zxv_method0(size, "isRelative"))) {
        diff -= low;
      }
      zxv_set(u_get(self, "low"), zxv_number(i), zxv_number(low));
      zxv_set(u_get(self, "diff"), zxv_number(i), zxv_number(diff));
    }
  }
  return zxv_undefined();
}

static zx_value spawn_init(zx_value self, zx_value args) {
  return zxv_undefined();
}

static zx_value spawn_new(zx_value binding, zx_value args) {
  zx_value kind = u_at(binding, 1);
  zx_value self = spatial_value(PV_BASE, zxv_null());
  u_set(self, "shapeKind", kind);
  u_set(self, "shapeBinding", binding);
  u_set(self, "edges", zxv_boolean(0));
  zx_value zero = zxv_number(0);
  u_set(self, "low", zxv_list(zero, zero, zero));
  u_set(self, "diff", zxv_list(zero, zero, zero));
  const char *getters[] = {"getSpawnWidth", "getSpawnHeight", "getSpawnDepth",
                           "isEdges", "getSide"};
  int ellipse = zxv_as_number(kind) == SPAWN_ELLIPSE;
  for (int i = 0; i < 3; i++) {
    u_set(self, spawn_offsets[i], spatial_value(PV_RANGE, zxv_null()));
    u_set(self, spawn_sizes[i], spatial_value(PV_SCALED, zxv_null()));
  }
  for (int i = 0; i < (ellipse ? 5 : 4); i++) {
    u_set(self, getters[i], u_bind(spawn_method, self, SPAWN_GET, i));
  }
  if (ellipse) {
    u_set(self, "side", u_at(binding, 0));
    u_set(self, "setSide", u_bind(spawn_method, self, SPAWN_SET_SIDE, 0));
  }
  u_set(self, "setEdges", u_bind(spawn_method, self, SPAWN_SET_EDGE, 0));
  u_set(self, "setActive", u_bind(spawn_method, self, SPAWN_ACTIVE, 0));
  u_set(self, "setDimensions", u_bind(spawn_method, self, SPAWN_DIMENSIONS, 0));
  u_set(self, "copy", u_bind(spawn_method, self, SPAWN_COPY, 0));
  u_set(self, "load", u_bind(spawn_method, self, SPAWN_LOAD, 0));
  u_set(self, "init", zxv_bind(spawn_init, self));
  u_set(self, "start", u_bind(spawn_method, self, SPAWN_START, 0));
  u_set(self, "spawnAux", zxv_bind(spawn_aux, self));
  u_set(self, "spawn", zxv_bind(spawn_position, self));
  if (!u_is_undefined(u_at(args, 0))) {
    zxv_method1(self, "load", u_at(args, 0));
  }
  const char *classes[] = {
      "com.badlogic.gdx.graphics.g3d.particles.values.PointSpawnShapeValue",
      "com.badlogic.gdx.graphics.g3d.particles.values.LineSpawnShapeValue",
      "com.badlogic.gdx.graphics.g3d.particles.values.RectangleSpawnShapeValue",
      "com.badlogic.gdx.graphics.g3d.particles.values.CylinderSpawnShapeValue",
      "com.badlogic.gdx.graphics.g3d.particles.values.EllipseSpawnShapeValue"};
  gdx_implement(self, SPATIAL_VALUES "SpawnShapeValue");
  gdx_implement(self,
                "com.badlogic.gdx.graphics.g3d.particles.ResourceData.Configurable");
  gdx_implement(self, SPATIAL_VALUES "PrimitiveSpawnShapeValue");
  return gdx_identify(self, classes[(int)zxv_as_number(kind)]);
}

static zx_value spawn_triangle_pick(zx_value coordinates, zx_value args) {
  int direct = u_is_null(coordinates);
  if (direct) {
    coordinates = args;
  }
  zx_value out = u_at(args, direct ? 9 : 0);
  zx_value random = u_get(zxv_import("./math.c", "MathUtils"), "random");
  float a = gdx_draw(random);
  float b = gdx_draw(random);
  for (int i = 0; i < 3; i++) {
    float base = u_at_number(coordinates, i);
    float first = u_at_number(coordinates, i + 3),
          second = u_at_number(coordinates, i + 6);
    u_number(out, spawn_axes[i], base + a * (first - base) + b * (second - base));
  }
  return out;
}

static zx_value spawn_triangle(zx_value binding, zx_value args) {
  return gdx_identify(zxv_record("pick", zxv_bind(spawn_triangle_pick, args)),
                      SPATIAL_VALUES "MeshSpawnShapeValue.Triangle");
}
#endif
