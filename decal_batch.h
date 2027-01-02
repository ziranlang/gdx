#ifndef GDX_DECAL_BATCH_H
#define GDX_DECAL_BATCH_H

/* DecalBatch and its groups from libGDX 1.14.2 (Apache-2.0). Fields that start with _
 * belong to this file. */
#define DECALS "com.badlogic.gdx.graphics.g3d.decals."

static zx_value decal_need(zx_value value) {
  if (u_is_null(value) || u_is_undefined(value)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException"), "message",
                         zxv_null(), "cause", zxv_null()));
  }
  return value;
}

static void decal_gl(const char *name, zx_value args) {
  gdx_invoke(decal_need(u_get(services, "gl")), name, args);
}

static void decal_gl1(const char *name, int value) {
  decal_gl(name, zxv_list(zxv_number(value)));
}

static zx_value decal_list(void) {
  return zxv_call0(zxv_import("./collections.c", "Array"));
}

static int decal_size(zx_value list) {
  return (int)u_num(list, "size");
}

static zx_value decal_item(zx_value list, int i) {
  return zxv_method1(list, "get", zxv_number(i));
}

/* Batch */

static void batch_initialize(zx_value self, int size) {
  zx_value types = zxv_import("./contracts.c", "VertexDataType"),
           kind = zxv_import("./records.c", "VertexAttribute"), indices = zxv_array();
  zx_value modern = u_get(services, "gl30");
  int plain = u_is_null(modern) || u_is_undefined(modern);
  u_number(self, "_room", size * 24);
  zx_value mesh = zxv_invoke_values(
      zxv_import("./records.c", "Mesh"),
      zxv_list(
          u_get(types, plain ? "VertexArray" : "VertexBufferObjectWithVAO"),
          zxv_boolean(0), zxv_number(size * 4), zxv_number(size * 6),
          zxv_call3(kind, zxv_number(1), zxv_number(3), zxv_string("a_position")),
          zxv_call3(kind, zxv_number(4), zxv_number(4), zxv_string("a_color")),
          zxv_call3(kind, zxv_number(16), zxv_number(2), zxv_string("a_texCoord0"))));
  static const int corners[] = {0, 2, 1, 1, 2, 3};
  for (int i = 0; i < size * 6; i++) {
    u_push(indices, zxv_number((int16_t)(i / 6 * 4 + corners[i % 6])));
  }
  zxv_method1(mesh, "setIndices", indices);
  u_set(self, "_mesh", mesh);
}

static void batch_add(zx_value self, zx_value decal) {
  zx_value groups = u_get(self, "_groups"), strategy = u_get(self, "_strategy");
  int index = (int)zxv_as_number(
      gdx_invoke(decal_need(strategy), "decideGroup", zxv_list(decal)));
  int at = 0;
  while (at < zxv_length(groups) && u_num(u_at(groups, at), "index") < index) {
    at++;
  }
  if (at == zxv_length(groups) || u_num(u_at(groups, at), "index") != index) {
    zxv_splice(
        groups, at, 0,
        zxv_list(zxv_record("index", zxv_number(index), "decals", decal_list())));
  }
  zxv_method1(u_get(u_at(groups, at), "decals"), "add", decal);
}

static void batch_send(zx_value self, zx_value shader, zx_value vertices) {
  zx_value mesh = u_get(self, "_mesh"), zero = zxv_number(0);
  int n = zxv_length(vertices);
  if (n) {
    zxv_method3(mesh, "setVertices", vertices, zero, zxv_number(n));
    gdx_invoke(mesh, "render",
               zxv_list(shader, zxv_number(4), zero, zxv_number(n / 4)));
  }
}

/* Decals that follow each other with the same material go to the driver together. */
static void batch_draw(zx_value self, zx_value shader, zx_value decals) {
  zx_value last = zxv_null(), vertices = zxv_array();
  for (int i = 0; i < decal_size(decals); i++) {
    zx_value decal = decal_item(decals, i),
             material = zxv_method0(decal, "getMaterial");
    if (u_is_null(last) || !zxv_truth(zxv_method1(last, "equals", material))) {
      batch_send(self, shader, vertices);
      vertices = zxv_array();
      zxv_method0(material, "set");
      last = material;
    }
    zx_value corners = zxv_method0(decal, "getVertices");
    for (int j = 0; j < 24; j++) {
      u_push(vertices, u_at(corners, j));
    }
    if (zxv_length(vertices) == u_num(self, "_room")) {
      batch_send(self, shader, vertices);
      vertices = zxv_array();
    }
  }
  batch_send(self, shader, vertices);
}

static void batch_flush(zx_value self) {
  zx_value groups = u_get(self, "_groups"),
           strategy = decal_need(u_get(self, "_strategy"));
  gdx_invoke(strategy, "beforeGroups", zxv_array());
  for (int i = 0; i < zxv_length(groups); i++) {
    zx_value index = u_get(u_at(groups, i), "index"),
             decals = u_get(u_at(groups, i), "decals");
    gdx_invoke(strategy, "beforeGroup", zxv_list(index, decals));
    batch_draw(self, gdx_invoke(strategy, "getGroupShader", zxv_list(index)), decals);
    gdx_invoke(strategy, "afterGroup", zxv_list(index));
  }
  gdx_invoke(strategy, "afterGroups", zxv_array());
  u_set(self, "_groups", zxv_array());
}

enum {
  BATCH_STRATEGY,
  BATCH_INITIALIZE,
  BATCH_SIZE,
  BATCH_ADD,
  BATCH_FLUSH,
  BATCH_DISPOSE
};

static zx_value batch_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case BATCH_STRATEGY:
    u_set(self, "_strategy", u_at(args, 0));
    break;
  case BATCH_INITIALIZE:
    batch_initialize(self, u_int(args, 0));
    break;
  case BATCH_SIZE:
    return zxv_number(u_num(self, "_room") / 24);
  case BATCH_ADD:
    batch_add(self, u_at(args, 0));
    break;
  case BATCH_FLUSH:
    batch_flush(self);
    break;
  case BATCH_DISPOSE:
    u_set(self, "_groups", zxv_array());
    zxv_method0(decal_need(u_get(self, "_mesh")), "dispose");
    break;
  }
  return zxv_undefined();
}

static zx_value batch_new(zx_value context, zx_value args) {
  int sized = gdx_count(args) > 1;
  zx_value self = zxv_record("_groups", zxv_array(), "_strategy", u_at(args, sized));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "setGroupStrategy", "initialize", "getSize", "add", "flush", "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], batch_call, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, DECALS "DecalBatch");
  }
  zxv_set_prototype(self, methods);

  batch_initialize(self, sized ? u_int(args, 0) : 1000);

  return self;
}
#endif
