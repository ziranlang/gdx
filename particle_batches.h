#ifndef GDX_PARTICLE_BATCHES_H
#define GDX_PARTICLE_BATCHES_H
#include <math.h>
#include "particle_shader.h"

/* Batches that draw particles as camera-facing squares or as point sprites. */
#define BATCHES PARTICLES "batches."
#define SIZE_USAGE (1 << 9)
#define MESH_PARTICLES (32767 / 4)

typedef enum { BATCH_BUFFERED, BATCH_BILLBOARD, BATCH_POINT } ParticleBatchKind;

enum {
  BATCH_BEGIN,
  BATCH_DRAW,
  BATCH_END,
  BATCH_ENSURE,
  BATCH_RESET,
  BATCH_CAMERA,
  BATCH_GET_SORTER,
  BATCH_SET_SORTER,
  BATCH_COUNT,
  BATCH_ALLOC,
  BATCH_FLUSH,
  BATCH_COLLECT,
  BATCH_SET_TEXTURE,
  BATCH_GET_TEXTURE,
  BATCH_BLENDING,
  BATCH_SAVE,
  BATCH_LOAD,
  BATCH_ALIGN,
  BATCH_SET_ALIGN,
  BATCH_GPU,
  BATCH_SET_GPU,
  BATCH_LAYOUT
};

static const char *batch_methods[] = {"begin",
                                      "draw",
                                      "end",
                                      "ensureCapacity",
                                      "resetCapacity",
                                      "setCamera",
                                      "getSorter",
                                      "setSorter",
                                      "getBufferedCount",
                                      "allocParticlesData",
                                      "flush",
                                      "getRenderables",
                                      "setTexture",
                                      "getTexture",
                                      "getBlendingAttribute",
                                      "save",
                                      "load",
                                      "getAlignMode",
                                      "setAlignMode",
                                      "isUseGPU",
                                      "setUseGpu",
                                      "setVertexData"};

static zx_value batch_layout(int kind, int gpu) {
  zx_value attribute = zxv_import("./records.c", "VertexAttribute"),
           place = zxv_method0(attribute, "Position"),
           color = zxv_call3(attribute, zxv_number(2), zxv_number(4),
                             zxv_string("a_color")),
           list = zxv_list(place);
  if (kind == BATCH_POINT) {
    u_push(list, color);
    u_push(list,
           zxv_call3(attribute, zxv_number(16), zxv_number(4), zxv_string("a_region")));
    u_push(list, zxv_call3(attribute, zxv_number(SIZE_USAGE), zxv_number(3),
                           zxv_string("a_sizeAndRotation")));
  } else {
    u_push(list, zxv_method1(attribute, "TexCoords", zxv_number(0)));
    u_push(list, color);
    if (gpu) {
      u_push(list, zxv_call3(attribute, zxv_number(SIZE_USAGE), zxv_number(4),
                             zxv_string("a_sizeAndRotation")));
    }
  }
  return zxv_call(zxv_import("./records.c", "VertexAttributes"), list);
}

static zx_value batch_numbers(int count) {
  zx_value out = zxv_array();
  for (int i = 0; i < count; i++) {
    u_push(out, zxv_number(0));
  }
  return out;
}

static zx_value batch_material(zx_value self) {
  zx_value kind = zxv_import("./records.c", "TextureAttribute");
  return zxv_call3(zxv_import("./records.c", "Material"),
                   u_get(self, "blendingAttribute"), u_get(self, "depthTestAttribute"),
                   zxv_method1(kind, "createDiffuse", u_get(self, "texture")));
}

static zx_value batch_renderable(zx_value self, int primitive) {
  zx_value out = zxv_call0(zxv_import("./records.c", "Renderable")),
           part = u_get(out, "meshPart");
  u_number(part, "primitiveType", primitive);
  u_number(part, "offset", 0);
  u_set(out, "material", batch_material(self));
  return out;
}

static zx_value batch_mesh(int vertices, int indices, zx_value layout) {
  return zxv_call(
      zxv_import("./records.c", "Mesh"),
      zxv_list(zxv_boolean(0), zxv_number(vertices), zxv_number(indices), layout));
}

static zx_value billboard_make(zx_value self) {
  zx_value out = batch_renderable(self, 4),
           mesh = batch_mesh(MESH_PARTICLES * 4, MESH_PARTICLES * 6,
                             u_get(self, "_layout"));
  u_set(u_get(out, "meshPart"), "mesh", mesh);
  zxv_method1(mesh, "setIndices", u_get(self, "_indices"));
  u_set(out, "shader", u_get(self, "_shader"));
  return out;
}

static zx_value billboard_take(zx_value self) {
  zx_value held = u_get(self, "_free");
  return zxv_length(held) ? zxv_method0(held, "pop") : billboard_make(self);
}

/* What the last frame drew can be used again. */
static void billboard_return(zx_value self) {
  zx_value used = u_get(self, "_used"), held = u_get(self, "_free");
  for (int i = 0; i < zxv_length(used); i++) {
    u_push(held, u_at(used, i));
  }
  u_set(self, "_used", zxv_array());
}

static void billboard_reserve(zx_value self, int capacity) {
  int meshes = capacity / MESH_PARTICLES;
  while (zxv_length(u_get(self, "_free")) < meshes) {
    u_push(u_get(self, "_free"), billboard_make(self));
  }
}

static void billboard_reset(zx_value self) {
  zxv_method0(self, "setVertexData");
  billboard_return(self);
  zx_value held = u_get(self, "_free");
  for (int i = zxv_length(held) - 1; i >= 0; i--) {
    zxv_method0(u_get(u_get(u_at(held, i), "meshPart"), "mesh"), "dispose");
  }
  u_set(self, "_free", zxv_array());
  zx_value first = billboard_make(self), shader;
  if (zxv_truth(u_get(self, "useGPU"))) {
    zx_value config = particle_config_new(zxv_null(), zxv_list(u_get(self, "mode")));
    shader = zxv_call2(u_get(self, "_shaders"), first, config);
  } else {
    shader = zxv_call1(zxv_import("./rendering.c", "DefaultShader"), first);
  }
  zxv_method0(shader, "init");
  u_set(self, "_shader", shader);
  u_set(first, "shader", shader);
  u_push(u_get(self, "_free"), first);
  zxv_method0(self, "resetCapacity");
}

static zx_value billboard_indices(void) {
  static const int corners[] = {0, 1, 2, 2, 3, 0};
  zx_value out = zxv_array();
  for (int i = 0; i < MESH_PARTICLES * 6; i++) {
    u_push(out, zxv_number(i / 6 * 4 + corners[i % 6]));
  }
  return out;
}

typedef struct {
  float x, y, z;
} Spot;

static Spot spot_read(zx_value value) {
  return (Spot){u_num(value, "x"), u_num(value, "y"), u_num(value, "z")};
}

static Spot spot_cross(Spot a, Spot b) {
  return (Spot){a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

static Spot spot_scale(Spot a, float size) {
  return (Spot){a.x * size, a.y * size, a.z * size};
}

static Spot spot_unit(Spot a) {
  float size = a.x * a.x + a.y * a.y + a.z * a.z;
  return size == 0 || size == 1 ? a : spot_scale(a, 1.f / (float)sqrt(size));
}

static Spot spot_turn(Spot v, Spot axis, float c, float s) {
  float o = 1.f - c;
  float xx = o * axis.x * axis.x + c, xy = o * axis.x * axis.y - axis.z * s,
        xz = o * axis.z * axis.x + axis.y * s, yx = o * axis.x * axis.y + axis.z * s,
        yy = o * axis.y * axis.y + c, yz = o * axis.y * axis.z - axis.x * s,
        zx = o * axis.z * axis.x - axis.y * s, zy = o * axis.y * axis.z + axis.x * s,
        zz = o * axis.z * axis.z + c;
  return (Spot){v.x * xx + v.y * xy + v.z * xz, v.x * yx + v.y * yy + v.z * yz,
                v.x * zx + v.y * zy + v.z * zz};
}

/* The numbers of one particle, read from the channels of its controller. */
typedef struct {
  float place[3], region[6], color[4], turn[2], scale;
} Speck;

static void speck_read(zx_value data, const char *channel, int index, float *out,
                       int count) {
  zx_value from = px_need(u_get(data, channel)), numbers = u_get(from, "data");
  int at = index * (int)u_num(from, "strideSize");
  for (int i = 0; i < count; i++) {
    out[i] = u_at_number(numbers, at + i);
  }
}

static Speck speck_at(zx_value data, int index) {
  Speck out;
  speck_read(data, "scaleChannel", index, &out.scale, 1);
  speck_read(data, "positionChannel", index, out.place, 3);
  speck_read(data, "regionChannel", index, out.region, 6);
  speck_read(data, "colorChannel", index, out.color, 4);
  speck_read(data, "rotationChannel", index, out.turn, 2);
  return out;
}

static void batch_put(zx_value vertices, int *at, const float *values, int count) {
  for (int i = 0; i < count; i++) {
    zxv_set(vertices, zxv_number((*at)++), zxv_number(values[i]));
  }
}

typedef struct {
  int gpu, screen;
  Spot eye, up, look, right;
} Facing;

/* Corners go from the bottom left to the bottom right, and back along the top. */
static void billboard_put(zx_value vertices, int at, const Speck *p,
                          const Facing *face) {
  static const int side[] = {-1, 1, 1, -1}, height[] = {-1, -1, 1, 1};
  float width = p->region[4] * p->scale, tall = p->region[5] * p->scale;
  Spot place = {p->place[0], p->place[1], p->place[2]}, look = face->look,
       right = face->right, up = face->up;
  if (!face->gpu) {
    if (!face->screen) {
      look = spot_unit(
          (Spot){face->eye.x - place.x, face->eye.y - place.y, face->eye.z - place.z});
      right = spot_unit(spot_cross(face->up, look));
      up = spot_cross(look, right);
    }
    right = spot_scale(right, width);
    up = spot_scale(up, tall);
  }
  for (int i = 0; i < 4; i++) {
    float uv[] = {p->region[side[i] < 0 ? 0 : 2], p->region[height[i] < 0 ? 3 : 1]};
    if (face->gpu) {
      float size[] = {side[i] * width, height[i] * tall, p->turn[0], p->turn[1]};
      batch_put(vertices, &at, p->place, 3);
      batch_put(vertices, &at, uv, 2);
      batch_put(vertices, &at, p->color, 4);
      batch_put(vertices, &at, size, 4);
      continue;
    }
    Spot v = {side[i] * right.x + height[i] * up.x,
              side[i] * right.y + height[i] * up.y,
              side[i] * right.z + height[i] * up.z};
    if (p->turn[0] != 1) {
      v = spot_turn(v, look, p->turn[0], p->turn[1]);
    }
    float corner[] = {v.x + place.x, v.y + place.y, v.z + place.z};
    batch_put(vertices, &at, corner, 3);
    batch_put(vertices, &at, uv, 2);
    batch_put(vertices, &at, p->color, 4);
  }
}

static void billboard_flush(zx_value self, zx_value offsets) {
  zx_value modes = zxv_import("./contracts.c", "AlignMode"),
           vertices = u_get(self, "_vertices"), list = u_get(self, "renderData");
  Facing face = {.gpu = zxv_truth(u_get(self, "useGPU"))};
  int size = u_num(self, "_size"), index = 0, count = (int)u_num(self, "_count") * 4,
      drawn = face.gpu || zxv_equal(u_get(self, "mode"), u_get(modes, "Screen")) ||
              zxv_equal(u_get(self, "mode"), u_get(modes, "ViewPoint"));
  if (!face.gpu && drawn) {
    zx_value camera = px_need(u_get(self, "camera"));
    face.screen = zxv_equal(u_get(self, "mode"), u_get(modes, "Screen"));
    face.up = spot_read(u_get(camera, "up"));
    face.eye = spot_read(u_get(camera, "position"));
    face.look = spot_scale(spot_read(u_get(camera, "direction")), -1);
    face.right = spot_unit(spot_cross(face.up, face.look));
  }
  for (int i = 0; drawn && i < u_num(list, "size"); i++) {
    zx_value data = u_at(u_get(list, "items"), i);
    int all = u_num(u_get(u_get(data, "controller"), "particles"), "size");
    for (int k = 0; k < all; k++, index++) {
      Speck speck = speck_at(data, k);
      billboard_put(vertices, u_int(offsets, index) * size * 4, &speck, &face);
    }
  }
  for (int from = 0, add; from < count; from += add) {
    add = count - from < MESH_PARTICLES * 4 ? count - from : MESH_PARTICLES * 4;
    zx_value next = billboard_take(self), part = u_get(next, "meshPart");
    u_number(part, "size", add / 4 * 6);
    zxv_method3(u_get(part, "mesh"), "setVertices", vertices, zxv_number(size * from),
                zxv_number(size * add));
    zxv_method0(part, "update");
    u_push(u_get(self, "_used"), next);
  }
}

static void point_flush(zx_value self, zx_value offsets) {
  zx_value vertices = u_get(self, "_vertices"), list = u_get(self, "renderData"),
           part = u_get(u_get(self, "renderable"), "meshPart");
  int size = u_num(self, "_size"), index = 0;
  for (int i = 0; i < u_num(list, "size"); i++) {
    zx_value data = u_at(u_get(list, "items"), i);
    int all = u_num(u_get(u_get(data, "controller"), "particles"), "size");
    for (int k = 0; k < all; k++, index++) {
      Speck p = speck_at(data, k);
      int at = u_int(offsets, index) * size;
      float turn[] = {p.scale, p.turn[0], p.turn[1]};
      batch_put(vertices, &at, p.place, 3);
      batch_put(vertices, &at, p.color, 4);
      batch_put(vertices, &at, p.region, 4);
      batch_put(vertices, &at, turn, 3);
    }
  }
  u_set(part, "size", u_get(self, "_count"));
  zxv_method3(u_get(part, "mesh"), "setVertices", vertices, zxv_number(0),
              zxv_number(u_num(self, "_count") * size));
  zxv_method0(part, "update");
}

static void batch_allocate(zx_value self, int kind, int capacity) {
  if (kind == BATCH_BUFFERED) {
    px_fail("AbstractMethodError", zxv_string("allocParticlesData"));
  }
  int size = u_num(self, "_size");
  if (kind == BATCH_BILLBOARD) {
    u_set(self, "_vertices", batch_numbers(size * 4 * capacity));
    billboard_reserve(self, capacity);
    return;
  }
  zx_value part = u_get(u_get(self, "renderable"), "meshPart");
  u_set(self, "_vertices", batch_numbers(size * capacity));
  if (!u_is_null(u_get(part, "mesh"))) {
    zxv_method0(u_get(part, "mesh"), "dispose");
  }
  u_set(part, "mesh", batch_mesh(capacity, 0, u_get(self, "_layout")));
}

static zx_value batch_diffuse(zx_value renderable) {
  zx_value kind = u_get(zxv_import("./records.c", "TextureAttribute"), "Diffuse");
  return u_get(zxv_method1(u_get(renderable, "material"), "get", kind),
               "textureDescription");
}

static void batch_set_texture(zx_value self, int kind, zx_value texture) {
  if (kind == BATCH_POINT) {
    u_set(batch_diffuse(u_get(self, "renderable")), "texture", texture);
    return;
  }
  billboard_return(self);
  for (int i = 0; i < zxv_length(u_get(self, "_free")); i++) {
    u_set(batch_diffuse(u_at(u_get(self, "_free"), i)), "texture", texture);
  }
  u_set(self, "_free", zxv_array());
  u_set(self, "texture", texture);
}

static void batch_collect(zx_value self, int kind, zx_value out, zx_value pool) {
  zx_value used = u_get(self, "_used");
  if (kind == BATCH_POINT) {
    used =
        u_num(self, "_count") > 0 ? zxv_list(u_get(self, "renderable")) : zxv_array();
  }
  for (int i = 0; i < zxv_length(used); i++) {
    zxv_method1(out, "add",
                zxv_method1(zxv_method0(pool, "obtain"), "set", u_at(used, i)));
  }
}

static void batch_save(zx_value self, int kind, zx_value manager, zx_value data) {
  zx_value name =
               zxv_string(kind == BATCH_POINT ? "pointSpriteBatch" : "billboardBatch"),
           out = zxv_method1(data, "createSaveData", name);
  if (kind == BATCH_BILLBOARD) {
    zx_value config =
        zxv_call2(u_get(self, "_config"), u_get(self, "useGPU"), u_get(self, "mode"));
    zxv_method2(out, "save", zxv_string("cfg"), config);
  }
  zx_value texture = zxv_method0(self, "getTexture");
  zxv_method2(out, "saveAsset", zxv_method1(manager, "getAssetFileName", texture),
              zxv_import("./game.c", "Texture"));
}

static void batch_load(zx_value self, int kind, zx_value manager, zx_value data) {
  zx_value name =
               zxv_string(kind == BATCH_POINT ? "pointSpriteBatch" : "billboardBatch"),
           from = zxv_method1(data, "getSaveData", name);
  if (u_is_null(from)) {
    return;
  }
  zxv_method1(self, "setTexture",
              zxv_method1(manager, "get", zxv_method0(from, "loadAsset")));
  if (kind == BATCH_BILLBOARD) {
    zx_value config = zxv_method1(from, "load", zxv_string("cfg"));
    zxv_method1(self, "setUseGpu", u_get(px_need(config), "useGPU"));
    zxv_method1(self, "setAlignMode", u_get(config, "mode"));
  }
}

static void billboard_change(zx_value self, const char *field, zx_value value,
                             int always) {
  if (zxv_equal(u_get(self, field), value)) {
    return;
  }
  u_set(self, field, value);
  if (always || zxv_truth(u_get(self, "useGPU"))) {
    billboard_reset(self);
    billboard_reserve(self, 0);
  }
}

static zx_value batch_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), list, sorter;
  int op = u_int(binding, 1), kind = u_int(binding, 2);
  switch (op) {
  case BATCH_BEGIN:
    zxv_method0(u_get(self, "renderData"), "clear");
    u_number(self, "_count", 0);
    if (kind == BATCH_BILLBOARD) {
      billboard_return(self);
    }
    break;
  case BATCH_DRAW: {
    zx_value controller = px_need(u_get(px_need(first), "controller"));
    double size = u_num(px_need(u_get(controller, "particles")), "size");
    if (size > 0) {
      zxv_method1(u_get(self, "renderData"), "add", first);
      u_number(self, "_count", u_num(self, "_count") + size);
    }
    break;
  }
  case BATCH_END:
    if (u_num(self, "_count") > 0) {
      zxv_method1(self, "ensureCapacity", u_get(self, "_count"));
      list = zxv_method1(u_get(self, "sorter"), "sort", u_get(self, "renderData"));
      zxv_method1(self, "flush", list);
    }
    break;
  case BATCH_ENSURE:
    if (u_num(self, "_capacity") < zxv_as_number(first)) {
      zxv_method1(u_get(self, "sorter"), "ensureCapacity", first);
      zxv_method1(self, "allocParticlesData", first);
      u_set(self, "_capacity", first);
    }
    break;
  case BATCH_RESET:
    u_number(self, "_capacity", 0);
    u_number(self, "_count", 0);
    break;
  case BATCH_CAMERA:
    u_set(self, "camera", first);
    zxv_method1(u_get(self, "sorter"), "setCamera", first);
    break;
  case BATCH_GET_SORTER:
    return u_get(self, "sorter");
  case BATCH_SET_SORTER:
    sorter = first;
    u_set(self, "sorter", sorter);
    zxv_method1(px_need(sorter), "setCamera", u_get(self, "camera"));
    zxv_method1(sorter, "ensureCapacity", u_get(self, "_capacity"));
    break;
  case BATCH_COUNT:
    return u_get(self, "_count");
  case BATCH_ALLOC:
    batch_allocate(self, kind, zxv_as_number(first));
    break;
  case BATCH_FLUSH:
    if (kind == BATCH_BUFFERED) {
      px_fail("AbstractMethodError", zxv_string("flush"));
    }
    if (kind == BATCH_POINT) {
      point_flush(self, first);
    } else {
      billboard_flush(self, first);
    }
    break;
  case BATCH_COLLECT:
    batch_collect(self, kind, first, u_at(args, 1));
    break;
  case BATCH_SET_TEXTURE:
    batch_set_texture(self, kind, first);
    break;
  case BATCH_GET_TEXTURE:
    return kind == BATCH_POINT
               ? u_get(batch_diffuse(u_get(self, "renderable")), "texture")
               : u_get(self, "texture");
  case BATCH_BLENDING:
    return u_get(self, "blendingAttribute");
  case BATCH_SAVE:
    batch_save(self, kind, first, u_at(args, 1));
    break;
  case BATCH_LOAD:
    batch_load(self, kind, first, u_at(args, 1));
    break;
  case BATCH_ALIGN:
    return u_get(self, "mode");
  case BATCH_SET_ALIGN:
    billboard_change(self, "mode", first, 0);
    break;
  case BATCH_GPU:
    return u_get(self, "useGPU");
  case BATCH_SET_GPU:
    billboard_change(self, "useGPU", first, 1);
    break;
  case BATCH_LAYOUT:
    u_set(self, "_layout",
          u_get(self, zxv_truth(u_get(self, "useGPU")) ? "_gpu" : "_cpu"));
    u_number(self, "_size", u_num(u_get(self, "_layout"), "vertexSize") / 4);
    break;
  }
  return zxv_undefined();
}

static zx_value batch_option(zx_value given, zx_value made) {
  return u_is_null(given) || u_is_undefined(given) ? made : given;
}

static void point_start(zx_value self, zx_value args, zx_value shared) {
  if (!zxv_truth(u_get(shared, "points"))) {
    zx_value gl = px_service("gl"),
             kinds = zxv_import("./contracts.c", "ApplicationType"),
             type = zxv_method0(px_service("app"), "getType");
    zxv_method1(gl, "glEnable", zxv_number(0x8642));
    if (zxv_equal(type, u_get(kinds, "Desktop"))) {
      zxv_method1(gl, "glEnable", zxv_number(0x8861));
    }
    u_set(shared, "points", zxv_boolean(1));
  }
  int count = gdx_count(args);
  zx_value config =
               count > 1
                   ? u_at(args, 1)
                   : particle_config_new(
                         zxv_null(),
                         zxv_list(u_get(zxv_import("./contracts.c", "ParticleType"),
                                        "Point"))),
           out;
  out = batch_renderable(self, 0);
  u_set(self, "renderable", out);
  zxv_method1(self, "ensureCapacity", count ? u_at(args, 0) : zxv_number(1000));
  u_set(out, "shader", zxv_call2(u_get(self, "_shaders"), out, config));
  zxv_method0(u_get(out, "shader"), "init");
}

static void billboard_start(zx_value self, zx_value args) {
  int count = gdx_count(args), full = count > 1;
  u_set(self, "_indices", billboard_indices());
  billboard_reset(self);
  zxv_method1(self, "ensureCapacity",
              full    ? u_at(args, 2)
              : count ? u_at(args, 0)
                      : zxv_number(100));
  if (full) {
    zxv_method1(self, "setUseGpu", u_at(args, 1));
    zxv_method1(self, "setAlignMode", u_at(args, 0));
  }
}

static zx_value batch_new(zx_value context, zx_value args) {
  int kind = u_int(context, 0);
  zx_value shared = u_at(context, 1),
           sorter = zxv_call0(
               u_get(zxv_import("./particles3d.c", "ParticleSorter"), "Distance")),
           list = zxv_call2(zxv_import("./collections.c", "Array"), zxv_boolean(0),
                            zxv_number(10)),
           self = zxv_record("renderData", list, "sorter", sorter, "camera", zxv_null(),
                             "_count", zxv_number(0), "_capacity", zxv_number(0));
  int last = kind == BATCH_BUFFERED ? BATCH_FLUSH
             : kind == BATCH_POINT  ? BATCH_LOAD
                                    : BATCH_LAYOUT;
  for (int i = 0; i <= last; i++) {
    u_set(self, batch_methods[i], u_bind(batch_call, self, i, kind));
  }
  gdx_implement(self, BATCHES "ParticleBatch");
  gdx_implement(self, PARTICLES "ResourceData.Configurable");
  gdx_implement(self, "com.badlogic.gdx.graphics.g3d.RenderableProvider");
  gdx_implement(self, BATCHES "BufferedParticleBatch");
  if (kind == BATCH_BUFFERED) {
    return gdx_identify(self, BATCHES "BufferedParticleBatch");
  }
  int from = kind == BATCH_POINT ? 2 : 3;
  u_set(self, "_shaders", u_get(shared, "shaders"));
  u_set(self, "_config", u_get(shared, "config"));
  u_set(self, "texture", zxv_null());
  u_set(self, "blendingAttribute",
        batch_option(u_at(args, from),
                     zxv_call3(zxv_import("./records.c", "BlendingAttribute"),
                               zxv_number(1), zxv_number(0x303), zxv_number(1))));
  u_set(self, "depthTestAttribute",
        batch_option(u_at(args, from + 1),
                     zxv_call2(zxv_import("./records.c", "DepthTestAttribute"),
                               zxv_number(515), zxv_boolean(0))));
  if (kind == BATCH_POINT) {
    u_set(self, "_layout", batch_layout(kind, 0));
    u_number(self, "_size", u_num(u_get(self, "_layout"), "vertexSize") / 4);
    gdx_identify(self, BATCHES "PointSpriteParticleBatch");
    point_start(self, args, shared);
    return self;
  }
  u_set(self, "_free", zxv_array());
  u_set(self, "_used", zxv_array());
  u_set(self, "_gpu", batch_layout(kind, 1));
  u_set(self, "_cpu", batch_layout(kind, 0));
  u_set(self, "_shader", zxv_null());
  u_set(self, "useGPU", zxv_boolean(0));
  u_set(self, "mode", u_get(zxv_import("./contracts.c", "AlignMode"), "Screen"));
  gdx_identify(self, BATCHES "BillboardParticleBatch");
  billboard_start(self, args);
  return self;
}

static zx_value batch_class(int kind, zx_value shared) {
  static const char *names[] = {BATCHES "BufferedParticleBatch",
                                BATCHES "BillboardParticleBatch",
                                BATCHES "PointSpriteParticleBatch"};
  return gdx_register(zxv_bind(batch_new, zxv_list(zxv_number(kind), shared)),
                      names[kind], kind ? GDX_DEFAULT_CTOR : 0,
                      kind ? names[0] : BATCHES "ParticleBatch");
}
#endif
