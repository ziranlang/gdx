#ifndef GDX_PARTICLE_SPAWN_H
#define GDX_PARTICLE_SPAWN_H
#include "random_next.h"
#include "particle_values.h"

#define SPATIAL_VALUES "com.badlogic.gdx.graphics.g3d.particles.values."
#define SPAWN_SIDE SPATIAL_VALUES "PrimitiveSpawnShapeValue.SpawnSide"
#define SPAWN_RANGE SPATIAL_VALUES "RangedNumericValue"
#define SPAWN_SCALED SPATIAL_VALUES "ScaledNumericValue"
#include "saved_field.h"

static const SavedField saved_fields[] = {
    {SPATIAL_VALUES "ParticleValue", "active", "active", "boolean", NULL, SAVED_PLAIN},
    {SPATIAL_VALUES "NumericValue", "value", "value", "float", NULL, SAVED_PLAIN},
    {SPAWN_RANGE, "lowMin", "lowMin", "float", NULL, SAVED_PLAIN},
    {SPAWN_RANGE, "lowMax", "lowMax", "float", NULL, SAVED_PLAIN},
    {SPAWN_SCALED, "highMin", "highMin", "float", NULL, SAVED_PLAIN},
    {SPAWN_SCALED, "highMax", "highMax", "float", NULL, SAVED_PLAIN},
    {SPAWN_SCALED, "relative", "relative", "boolean", NULL, SAVED_PLAIN},
    {SPAWN_SCALED, "scaling", "scaling", "float[]", NULL, 0},
    {SPAWN_SCALED, "timeline", "timeline", "float[]", NULL, 0},
    {SPATIAL_VALUES "GradientColorValue", "colors", "colors", "float[]", NULL, 0},
    {SPATIAL_VALUES "GradientColorValue", "timeline", "timeline", "float[]", NULL, 0},
    {SPATIAL_VALUES "SpawnShapeValue", "xOffsetValue", "xOffsetValue", SPAWN_RANGE,
     NULL, 0},
    {SPATIAL_VALUES "SpawnShapeValue", "yOffsetValue", "yOffsetValue", SPAWN_RANGE,
     NULL, 0},
    {SPATIAL_VALUES "SpawnShapeValue", "zOffsetValue", "zOffsetValue", SPAWN_RANGE,
     NULL, 0},
    {SPATIAL_VALUES "PrimitiveSpawnShapeValue", "spawnWidthValue", "spawnWidthValue",
     SPAWN_SCALED, NULL, 0},
    {SPATIAL_VALUES "PrimitiveSpawnShapeValue", "spawnHeightValue", "spawnHeightValue",
     SPAWN_SCALED, NULL, 0},
    {SPATIAL_VALUES "PrimitiveSpawnShapeValue", "spawnDepthValue", "spawnDepthValue",
     SPAWN_SCALED, NULL, 0},
    {SPATIAL_VALUES "PrimitiveSpawnShapeValue", "edges", "edges", "boolean", NULL,
     SAVED_PLAIN},
    {SPATIAL_VALUES "EllipseSpawnShapeValue", "side", "side", SPAWN_SIDE, NULL, 0}};
#include "saved_fields.h"

/* The order and type of the random draws are observable through MathUtils.random.
 * Match the libGDX 1.14.2 primitive spawn shapes (Apache-2.0). */
enum {
  SPAWN_POINT,
  SPAWN_LINE,
  SPAWN_RECT,
  SPAWN_CYLINDER,
  SPAWN_ELLIPSE,
  SPAWN_PRIMITIVE,
  SPAWN_ANY,
  SPAWN_MESH,
  SPAWN_UNWEIGHTED,
  SPAWN_WEIGHT
};

static const char *spawn_sizes[] = {"spawnWidthValue", "spawnHeightValue",
                                    "spawnDepthValue"};
static const char *spawn_offsets[] = {"xOffsetValue", "yOffsetValue", "zOffsetValue"};
static const char *spawn_axes[] = {"x", "y", "z"};

static zx_value spatial_io(zx_value binding, zx_value args) {
  saved_io(u_at(binding, 0), u_int(binding, 1), args);
  return zxv_undefined();
}

static zx_value spatial_value(int kind, zx_value scratch) {
  zx_value self = particle_curve_value(kind, scratch, 1);
  zx_value methods;
  if (gdx_class(self, "spatial", kind, &methods)) {
    gdx_implement(methods, SPATIAL_VALUES "ParticleValue");
    gdx_implement(methods, SAVED_SERIAL);
    gdx_share(methods, "write", spatial_io, 0, 0);
    gdx_share(methods, "read", spatial_io, 1, 0);
    if (kind == PV_SCALED) {
      gdx_implement(methods, SPATIAL_VALUES "RangedNumericValue");
    }
    gdx_identify(methods, kind == PV_SCALED     ? SPATIAL_VALUES "ScaledNumericValue"
                          : kind == PV_RANGE    ? SPATIAL_VALUES "RangedNumericValue"
                          : kind == PV_NUMERIC  ? SPATIAL_VALUES "NumericValue"
                          : kind == PV_GRADIENT ? SPATIAL_VALUES "GradientColorValue"
                                                : SPATIAL_VALUES "ParticleValue");
  }

  return self;
}

static zx_value spatial_value_new(zx_value binding, zx_value args) {
  zx_value self = spatial_value(u_int(binding, 1), u_at(binding, 0));
  if (!u_is_undefined(u_at(args, 0))) {
    zxv_method1(self, "load", u_at(args, 0));
  }
  return self;
}

static int spawn_int(zx_value random, int bound) {
  return (int)zxv_as_number(gdx_next_int(random, zxv_number(bound)));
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
  SPAWN_SAVE,
  SPAWN_COPY,
  SPAWN_INIT,
  SPAWN_ACTIVE,
  SPAWN_DIMENSIONS,
  SPAWN_GET,
  SPAWN_SET_EDGE,
  SPAWN_SET_SIDE
};

#include "particle_mesh_shapes.h"

static void spawn_load(zx_value self, int kind, zx_value from) {
  if (u_is_null(from)) {
    particle_null();
  }
  u_set(self, "active", u_get(from, "active"));
  for (int i = 0; i < 3; i++) {
    zxv_method1(u_get(self, spawn_offsets[i]), "load", u_get(from, spawn_offsets[i]));
  }
  if (kind == SPAWN_ANY) {
    return;
  }
  if (kind >= SPAWN_MESH) {
    gdx_invoke(self, "setMesh", zxv_list(u_get(from, "mesh"), u_get(from, "model")));
    return;
  }
  u_set(self, "edges", u_get(from, "edges"));
  for (int i = 0; i < 3; i++) {
    zxv_method1(u_get(self, spawn_sizes[i]), "load", u_get(from, spawn_sizes[i]));
  }
  if (kind == SPAWN_ELLIPSE) {
    u_set(self, "side", u_get(from, "side"));
  }
}

static zx_value spawn_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), kind = u_num(self, "shapeKind");
  switch (op) {
  case SPAWN_COPY:
    return spawn_new(u_get(self, "shapeBinding"), zxv_list(self));
  case SPAWN_GET: {
    int index = u_int(binding, 2);
    return u_get(self, index < 3 ? spawn_sizes[index] : index == 3 ? "edges" : "side");
  }
  case SPAWN_SET_EDGE:
  case SPAWN_SET_SIDE:
    u_set(self, op == SPAWN_SET_EDGE ? "edges" : "side", first);
    return zxv_undefined();
  case SPAWN_SAVE:
    if (kind >= SPAWN_MESH) {
      mesh_save(self, first, u_at(args, 1));
    }
    return zxv_undefined();
  case SPAWN_LOAD:
    if (zxv_length(args) != 2) {
      spawn_load(self, kind, first);
    } else if (kind >= SPAWN_MESH) {
      mesh_load(self, first, u_at(args, 1));
    }
    return zxv_undefined();
  case SPAWN_INIT:
    if (kind == SPAWN_WEIGHT) {
      zxv_method0(self, "calculateWeights");
    }
    return zxv_undefined();
  case SPAWN_ACTIVE:
    u_set(self, "active", first);
    break;
  }
  for (int i = 0; i < 3 && kind < SPAWN_ANY; i++) {
    zx_value size = u_get(self, spawn_sizes[i]);
    if (op == SPAWN_ACTIVE) {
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

static void spawn_primitive(zx_value self, zx_value side, int kind) {
  zx_value zero = zxv_number(0);
  int ellipse = kind == SPAWN_ELLIPSE;
  u_set(self, "edges", zxv_boolean(0));
  u_set(self, "low", zxv_list(zero, zero, zero));
  u_set(self, "diff", zxv_list(zero, zero, zero));
  for (int i = 0; i < 3; i++) {
    u_set(self, spawn_sizes[i], spatial_value(PV_SCALED, zxv_null()));
  }
  zx_value methods;
  if (gdx_class(self, "spawn_primitive", ellipse, &methods)) {
    static const char *getters[] = {"getSpawnWidth", "getSpawnHeight", "getSpawnDepth",
                                    "isEdges", "getSide"};
    for (int i = 0; i < (ellipse ? 5 : 4); i++) {
      gdx_share(methods, getters[i], spawn_method, SPAWN_GET, i);
    }
    gdx_share(methods, "setEdges", spawn_method, SPAWN_SET_EDGE, 0);
    gdx_share(methods, "setDimensions", spawn_method, SPAWN_DIMENSIONS, 0);
    gdx_implement(methods, SPATIAL_VALUES "PrimitiveSpawnShapeValue");
    if (ellipse) {
      gdx_share(methods, "setSide", spawn_method, SPAWN_SET_SIDE, 0);
    }
  }

  if (ellipse) {
    u_set(self, "side", side);
  }
}

static const char *spawn_classes[] = {SPATIAL_VALUES "PointSpawnShapeValue",
                                      SPATIAL_VALUES "LineSpawnShapeValue",
                                      SPATIAL_VALUES "RectangleSpawnShapeValue",
                                      SPATIAL_VALUES "CylinderSpawnShapeValue",
                                      SPATIAL_VALUES "EllipseSpawnShapeValue",
                                      SPATIAL_VALUES "PrimitiveSpawnShapeValue",
                                      SPATIAL_VALUES "SpawnShapeValue",
                                      SPATIAL_VALUES "MeshSpawnShapeValue",
                                      SPATIAL_VALUES "UnweightedMeshSpawnShapeValue",
                                      SPATIAL_VALUES "WeightMeshSpawnShapeValue"};

/* An app gives a plain shape its own spawnAux and copy. */
static zx_value spawn_new(zx_value binding, zx_value args) {
  int kind = u_int(binding, 1), plain = kind >= SPAWN_PRIMITIVE && kind <= SPAWN_MESH;
  zx_value self = spatial_value(PV_BASE, zxv_null());
  u_set(self, "shapeKind", zxv_number(kind));
  u_set(self, "shapeBinding", binding);
  for (int i = 0; i < 3; i++) {
    u_set(self, spawn_offsets[i], spatial_value(PV_RANGE, zxv_null()));
  }
  static const char *names[] = {"start", "load", "save", "copy", "init", "setActive"};
  for (int i = 0; i < u_count(names); i++) {
    if (i != SPAWN_COPY || !plain) {
      u_set(self, names[i], u_bind(spawn_method, self, i, 0));
    }
  }
  zx_value methods;
  if (gdx_class(self, "spawn", kind, &methods)) {
    gdx_share_self(methods, "spawn", spawn_position);
    gdx_implement(methods, SPATIAL_VALUES "SpawnShapeValue");
    gdx_implement(methods,
                  "com.badlogic.gdx.graphics.g3d.particles.ResourceData.Configurable");
    if (kind < SPAWN_PRIMITIVE) {
      gdx_share_self(methods, "spawnAux", spawn_aux);
    }
    gdx_identify(methods, spawn_classes[kind]);
  }

  if (kind < SPAWN_ANY) {
    spawn_primitive(self, u_at(binding, 0), kind);
  }

  if (kind >= SPAWN_MESH) {
    mesh_shape(self, kind);
  }

  if (!plain && !u_is_undefined(u_at(args, 0))) {
    zxv_method1(self, "load", u_at(args, 0));
  }
  return self;
}

static zx_value spawn_class(zx_value side, int kind) {
  int plain = kind >= SPAWN_PRIMITIVE && kind <= SPAWN_MESH;
  const char *parent = kind == SPAWN_ANY         ? SPATIAL_VALUES "ParticleValue"
                       : kind > SPAWN_MESH       ? SPATIAL_VALUES "MeshSpawnShapeValue"
                       : kind >= SPAWN_PRIMITIVE ? SPATIAL_VALUES "SpawnShapeValue"
                                                 : SPATIAL_VALUES
                           "PrimitiveSpawnShapeValue";
  return gdx_register(u_bind(spawn_new, side, kind, 0), spawn_classes[kind],
                      plain ? 0 : GDX_DEFAULT_CTOR, parent);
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
