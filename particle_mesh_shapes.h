#ifndef GDX_PARTICLE_MESH_SHAPES_H
#define GDX_PARTICLE_MESH_SHAPES_H

/* Particles that start on the triangles of a mesh, from libGDX 1.14.2 (Apache-2.0).
 * One shape takes every triangle as often, the other weighs them by their area. */
#define MESH_MODEL "com.badlogic.gdx.graphics.g3d.Model"

static zx_value mesh_present(zx_value value) {
  if (u_is_null(value) || u_is_undefined(value)) {
    particle_null();
  }
  return value;
}

static void mesh_save(zx_value self, zx_value manager, zx_value data) {
  zx_value model = u_get(self, "model"), out;
  if (u_is_null(model)) {
    return;
  }
  out = zxv_method0(mesh_present(data), "createSaveData");
  zxv_method2(out, "saveAsset",
              zxv_method1(mesh_present(manager), "getAssetFileName", model),
              saved_type(MESH_MODEL));
  zxv_method2(out, "save", zxv_string("index"),
              zxv_method2(u_get(model, "meshes"), "indexOf", u_get(self, "mesh"),
                          zxv_boolean(1)));
}

static void mesh_load(zx_value self, zx_value manager, zx_value data) {
  zx_value from = zxv_method0(mesh_present(data), "getSaveData"),
           descriptor = zxv_method0(from, "loadAsset");
  if (!u_is_null(descriptor)) {
    zx_value model = zxv_method1(mesh_present(manager), "get", descriptor),
             index = mesh_present(zxv_method1(from, "load", zxv_string("index")));
    gdx_invoke(self, "setMesh",
               zxv_list(zxv_method1(u_get(model, "meshes"), "get", index), model));
  }
}

static zx_value mesh_zeros(int count) {
  zx_value out = zxv_array();
  gdx_extend(out, count, zxv_number(0));
  return out;
}

/* The corners of the triangles: where they start in the vertices of the mesh. */
static void mesh_read(zx_value self, zx_value mesh) {
  int size = zxv_as_number(zxv_method0(mesh, "getVertexSize")) / 4,
      indices = zxv_as_number(zxv_method0(mesh, "getNumIndices")),
      count = zxv_as_number(zxv_method0(mesh, "getNumVertices"));
  zx_value places = zxv_method1(mesh, "getVertexAttribute", zxv_number(1)),
           vertices = mesh_zeros(count * size), order = zxv_null();
  if (indices > 0) {
    order = mesh_zeros(indices);
    zxv_method1(mesh, "getIndices", order);
  }
  zxv_method1(mesh, "getVertices", vertices);
  u_number(self, "__stride", size);
  u_number(self, "__offset", (int)(u_num(places, "offset") / 4));
  u_number(self, "__count", count);
  u_set(self, "__vertices", vertices);
  u_set(self, "__order", order);
}

static zx_value mesh_set(zx_value self, zx_value args) {
  zx_value mesh = mesh_present(u_at(args, 0)), model = u_at(args, 1);
  if (u_is_null(zxv_method1(mesh, "getVertexAttribute", zxv_number(1)))) {
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                         zxv_string("Mesh vertices must have Usage.Position")));
  }
  u_set(self, "model", u_is_undefined(model) ? zxv_null() : model);
  u_set(self, "mesh", mesh);
  if (u_num(self, "shapeKind") == SPAWN_UNWEIGHTED) {
    mesh_read(self, mesh);
  }
  return zxv_undefined();
}

/* Nine numbers: the corners that start at three places. */
static zx_value mesh_corners(zx_value self, const int *at) {
  zx_value vertices = u_get(self, "__vertices"), out = zxv_array();
  for (int k = 0; k < 9; k++) {
    u_push(out, zxv_number(particle_at(vertices, at[k / 3] + k % 3)));
  }
  return out;
}

static zx_value mesh_triangle(zx_value self, int first, int stride) {
  zx_value order = u_get(self, "__order");
  int at[3], offset = u_num(self, "__offset");
  for (int k = 0; k < 3; k++) {
    at[k] = u_is_null(order) ? first + k * stride + offset
                             : (int)particle_at(order, first + k) * stride + offset;
  }
  return mesh_corners(self, at);
}

static zx_value spawn_triangle_pick(zx_value coordinates, zx_value args);

static zx_value mesh_aux(zx_value self, zx_value args) {
  zx_value random = u_get(zxv_import("./math.c", "MathUtils"), "random"), corners;
  if (u_num(self, "shapeKind") == SPAWN_WEIGHT) {
    corners = mesh_present(zxv_method0(u_get(self, "__weights"), "value"));
  } else {
    zx_value order = u_get(self, "__order");
    int stride = u_num(self, "__stride");
    corners = mesh_triangle(
        self,
        u_is_null(order) ? spawn_int(random, (int)u_num(self, "__count") - 2) * stride
                         : spawn_int(random, zxv_length(order) / 3) * 3,
        stride);
  }
  spawn_triangle_pick(corners, zxv_list(u_at(args, 0)));
  return zxv_undefined();
}

static zx_value mesh_weigh(zx_value self, zx_value args) {
  zx_value weights = u_get(self, "__weights");
  zxv_method0(weights, "clear");
  mesh_read(self, mesh_present(u_get(self, "mesh")));
  int stride = u_num(self, "__stride"), ordered = !u_is_null(u_get(self, "__order")),
      count =
          ordered ? zxv_length(u_get(self, "__order")) : (int)u_num(self, "__count");
  for (int i = 0; i < count; i += ordered ? 3 : stride) {
    zx_value corners = mesh_triangle(self, i, stride);
    float x1 = u_at_number(corners, 0), y1 = u_at_number(corners, 1),
          x2 = u_at_number(corners, 3), y2 = u_at_number(corners, 4),
          x3 = u_at_number(corners, 6), y3 = u_at_number(corners, 7);
    float area = (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2)) / 2.0f;
    zxv_method2(weights, "add", corners, zxv_number(area < 0 ? -area : area));
  }
  zxv_method0(weights, "generateNormalized");
  return zxv_undefined();
}

static void mesh_shape(zx_value self, int kind) {
  u_set(self, "mesh", zxv_null());
  u_set(self, "model", zxv_null());
  zx_value methods;
  if (gdx_class(self, "mesh_shape", kind, &methods)) {
    gdx_share_self(methods, "setMesh", mesh_set);
    if (kind != SPAWN_MESH) {
      gdx_share_self(methods, "spawnAux", mesh_aux);
      gdx_implement(methods, SPATIAL_VALUES "MeshSpawnShapeValue");
    }
    if (kind == SPAWN_WEIGHT) {
      gdx_share_self(methods, "calculateWeights", mesh_weigh);
    }
  }

  u_set(self, "__order", zxv_null());
  u_number(self, "__count", 0);
  u_number(self, "__stride", 0);
  if (kind == SPAWN_WEIGHT) {
    u_set(self, "__weights",
          zxv_call0(zxv_import("./math.c", "CumulativeDistribution")));
  }
}
#endif
