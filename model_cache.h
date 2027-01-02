#ifndef GDX_MODEL_CACHE_H
#define GDX_MODEL_CACHE_H

/* ModelCache joins the parts of many models into few meshes, and ShapeCache
 * draws the shapes that a MeshPartBuilder collects. */
static zx_value pool_mesh(zx_value self, zx_value layout, int vertices, int indices) {
  int tight = zxv_truth(u_get(self, "_tight"));
  zx_value spare = u_get(self, "_free");
  for (int i = 0; i < zxv_length(spare); i++) {
    zx_value mesh = u_at(spare, i);
    int v = zxv_as_number(zxv_method0(mesh, "getMaxVertices")),
        n = zxv_as_number(zxv_method0(mesh, "getMaxIndices"));
    if (zxv_truth(
            zxv_method1(zxv_method0(mesh, "getVertexAttributes"), "equals", layout)) &&
        (tight ? v == vertices && n == indices : v >= vertices && n >= indices)) {
      zxv_method2(spare, "splice", zxv_number(i), zxv_number(1));
      u_push(u_get(self, "_used"), mesh);
      return mesh;
    }
  }
  if (!tight) {
    vertices = 65536;
    double size = 1;
    while (size < indices) {
      size *= 2;
    }
    indices = size > vertices ? (int)size : vertices;
  }
  zx_value mesh = zxv_call(
      zxv_import("./records.c", "Mesh"),
      zxv_list(zxv_boolean(tight), zxv_number(vertices), zxv_number(indices), layout));
  u_push(u_get(self, "_used"), mesh);
  return mesh;
}

static zx_value mesh_pool_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), used = u_get(self, "_used"),
           spare = u_get(self, "_free");
  int op = u_int(binding, 1);
  if (op == 1) {
    return pool_mesh(self, u_at(args, 0), u_int(args, 1), u_int(args, 2));
  }
  for (int i = 0; i < zxv_length(used); i++) {
    if (op) {
      zxv_method0(u_at(used, i), "dispose");
    } else {
      u_push(spare, u_at(used, i));
    }
  }
  for (int i = 0; op && i < zxv_length(spare); i++) {
    zxv_method0(u_at(spare, i), "dispose");
  }
  u_set(self, "_used", zxv_array());
  if (op) {
    u_set(self, "_free", zxv_array());
  }
  return zxv_undefined();
}

static zx_value mesh_pool_new(zx_value tight, zx_value args) {
  zx_value self =
      zxv_record("_tight", tight, "_free", zxv_array(), "_used", zxv_array());
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share(methods, "flush", mesh_pool_method, 0, 0);
    gdx_share(methods, "obtain", mesh_pool_method, 1, 0);
    gdx_share(methods, "dispose", mesh_pool_method, 2, 0);
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_implement(methods, G3D "ModelCache.MeshPool");
  }
  zxv_set_prototype(self, methods);

  return gdx_identify(self, zxv_truth(tight) ? G3D "ModelCache.TightMeshPool"
                                             : G3D "ModelCache.SimpleMeshPool");
}

static zx_value cache_part_make(zx_value context, zx_value args) {
  return zxv_call0(zxv_import("./records.c", "MeshPart"));
}

static zx_value cache_renderable(zx_value self, zx_value material, zx_value primitive) {
  zx_value item = zxv_method0(u_get(self, "_pool"), "obtain"), none = zxv_null(),
           part = u_get(item, "meshPart"), zero = zxv_number(0);
  static const char *const keys[] = {"bones", "environment", "shader", "userData"};
  for (int i = 0; i < u_count(keys); i++) {
    u_set(item, keys[i], none);
  }
  u_set(item, "material", material);
  u_set(part, "mesh", none);
  u_set(part, "offset", zero);
  u_set(part, "size", zero);
  u_set(part, "primitiveType", primitive);
  zxv_method3(u_get(part, "center"), "set", zero, zero, zero);
  zxv_method3(u_get(part, "halfExtents"), "set", zero, zero, zero);
  u_number(part, "radius", -1);
  zxv_method0(u_get(item, "worldTransform"), "idt");
  return item;
}

static zx_value cache_part(zx_value self, zx_value primitive) {
  return zxv_method3(u_get(self, "_builder"), "part", zxv_string(""), primitive,
                     zxv_method0(u_get(self, "_parts"), "obtain"));
}

/* Ends the mesh of the parts from a given one on. */
static void cache_finish(zx_value self, zx_value layout, int first) {
  zx_value builder = u_get(self, "_builder"), made = u_get(self, "_renderables");
  zx_value mesh = gdx_invoke(u_get(self, "_meshes"), "obtain",
                             zxv_list(layout, zxv_method0(builder, "getNumVertices"),
                                      zxv_method0(builder, "getNumIndices")));
  mesh = zxv_method1(builder, "end", mesh);
  for (int i = first; i < u_num(made, "size"); i++) {
    u_set(u_get(draw_item(made, i), "meshPart"), "mesh", mesh);
  }
}

static void cache_close(zx_value self, zx_value part) {
  zx_value made = u_get(self, "_renderables"),
           last = u_get(draw_item(made, (int)u_num(made, "size") - 1), "meshPart");
  u_set(last, "offset", u_get(part, "offset"));
  u_set(last, "size", u_get(part, "size"));
}

static void cache_end(zx_value self) {
  if (!zxv_truth(u_get(self, "_building"))) {
    draw_fail("Call begin() prior to calling end()");
  }
  u_set(self, "_building", zxv_boolean(0));
  zx_value items = u_get(self, "_items"), made = u_get(self, "_renderables"),
           builder = u_get(self, "_builder");
  if (!u_num(items, "size")) {
    return;
  }
  gdx_invoke(u_get(self, "_sorter"), "sort", zxv_list(u_get(self, "_camera"), items));
  zx_value first = draw_item(items, 0), layout = draw_layout(first),
           material = u_get(first, "material"),
           primitive = u_get(u_get(first, "meshPart"), "primitiveType");
  int offset = u_num(made, "size");
  zxv_method1(builder, "begin", layout);
  zx_value part = cache_part(self, primitive);
  zxv_method1(made, "add", cache_renderable(self, material, primitive));
  for (int i = 0; i < u_num(items, "size"); i++) {
    zx_value item = draw_item(items, i), source = u_get(item, "meshPart"),
             mesh = u_get(source, "mesh"), next = draw_layout(item),
             kind = u_get(source, "primitiveType"), paint = u_get(item, "material");
    int indexed = zxv_as_number(zxv_method0(mesh, "getNumIndices")) > 0;
    double count = indexed ? zxv_as_number(zxv_method0(mesh, "getNumVertices"))
                           : u_num(source, "size");
    int same = zxv_truth(zxv_method1(next, "equals", layout)) &&
               zxv_as_number(zxv_method0(builder, "getNumVertices")) + count <= 65536;
    if (!same || !zxv_equal(kind, primitive) ||
        !zxv_truth(zxv_method2(paint, "same", material, zxv_boolean(1)))) {
      if (!same) {
        cache_finish(self, layout, offset);
        offset = u_num(made, "size");
        layout = next;
        zxv_method1(builder, "begin", layout);
      }
      zx_value fresh = cache_part(self, kind);
      cache_close(self, part);
      part = fresh;
      material = paint;
      primitive = kind;
      zxv_method1(made, "add", cache_renderable(self, material, primitive));
    }
    zxv_method1(builder, "setVertexTransform", u_get(item, "worldTransform"));
    zxv_method3(builder, "addMesh", mesh, u_get(source, "offset"),
                u_get(source, "size"));
  }
  cache_finish(self, layout, offset);
  cache_close(self, part);
}

enum { CACHE_BEGIN, CACHE_END, CACHE_ADD, CACHE_GET, CACHE_DISPOSE };

static void cache_begin(zx_value self, zx_value camera) {
  if (zxv_truth(u_get(self, "_building"))) {
    draw_fail("Call end() after calling begin()");
  }
  u_set(self, "_building", zxv_boolean(1));
  u_set(self, "_camera", u_is_undefined(camera) ? zxv_null() : camera);
  zxv_method0(u_get(self, "_pool"), "flush");
  zxv_method0(u_get(self, "_renderables"), "clear");
  zxv_method0(u_get(self, "_items"), "clear");
  zxv_method0(u_get(self, "_parts"), "flush");
  gdx_invoke(draw_need(u_get(self, "_meshes")), "flush", zxv_array());
}

static void cache_add(zx_value self, zx_value source) {
  zx_value many = draw_list(draw_need(source));
  if (!u_is_undefined(u_get(source, "worldTransform")) &&
      !u_is_undefined(u_get(source, "meshPart"))) {
    if (!zxv_truth(u_get(self, "_building"))) {
      draw_fail("Can only add items to the ModelCache in between .begin() and .end()");
    }
    zxv_method1(
        u_get(self, u_is_null(u_get(source, "bones")) ? "_items" : "_renderables"),
        "add", source);
    return;
  }
  if (u_is_null(many)) {
    zx_value found = draw_array();
    gdx_invoke(source, "getRenderables", zxv_list(found, u_get(self, "_pool")));
    many = draw_list(found);
  }
  for (int i = 0; i < zxv_length(many); i++) {
    cache_add(self, u_at(many, i));
  }
}

static zx_value cache_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), busy = zxv_truth(u_get(self, "_building"));
  switch (op) {
  case CACHE_BEGIN:
    cache_begin(self, first);
    break;
  case CACHE_END:
    cache_end(self);
    break;
  case CACHE_ADD:
    cache_add(self, first);
    break;
  case CACHE_GET: {
    if (busy) {
      draw_fail("Cannot render a ModelCache in between .begin() and .end()");
    }
    zx_value made = u_get(self, "_renderables");
    for (int i = 0; i < u_num(made, "size"); i++) {
      u_set(draw_item(made, i), "shader", zxv_null());
      u_set(draw_item(made, i), "environment", zxv_null());
    }
    zxv_method1(draw_need(first), "addAll", made);
    break;
  }
  case CACHE_DISPOSE:
    if (busy) {
      draw_fail("Cannot dispose a ModelCache in between .begin() and .end()");
    }
    gdx_invoke(u_get(self, "_meshes"), "dispose", zxv_array());
    break;
  }
  return zxv_undefined();
}

static zx_value cache_new(zx_value context, zx_value args) {
  int given = gdx_count(args) > 0;
  zx_value parts = zxv_call0(zxv_import("./collections.c", "FlushablePool")), self;
  u_set(parts, "newObject", zxv_bind(cache_part_make, zxv_null()));
  self = zxv_record("_renderables", draw_array(), "_items", draw_array(), "_pool",
                    renderable_pool(0), "_parts", parts, "_builder",
                    zxv_call0(zxv_import("./records.c", "MeshBuilder")), "_building",
                    zxv_boolean(0), "_camera", zxv_null());
  u_set(self, "_sorter",
        given ? u_at(args, 0) : sorter_new(zxv_boolean(1), zxv_array()));
  u_set(self, "_meshes",
        given ? u_at(args, 1) : mesh_pool_new(zxv_boolean(0), zxv_array()));

  zx_value methods;
  if (gdx_class(self, "cache", 0, &methods)) {
    static const char *const names[] = {"begin", "end", "add", "getRenderables",
                                        "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], cache_method, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_implement(methods, G3D "RenderableProvider");
    gdx_identify(methods, G3D "ModelCache");
  }

  return self;
}

static zx_value cache_class(void) {
  zx_value type = zxv_bind(cache_new, zxv_null());
  return gdx_register(type, G3D "ModelCache", GDX_DEFAULT_CTOR,
                      G3D "RenderableProvider");
}

enum {
  SHAPES_BEGIN,
  SHAPES_END,
  SHAPES_GET,
  SHAPES_MATERIAL,
  SHAPES_WORLD,
  SHAPES_DISPOSE
};

static zx_value shape_cache_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), item = u_get(self, "_renderable"),
           builder = u_get(self, "_builder"), mesh = u_get(self, "_mesh");
  int busy = zxv_truth(u_get(self, "_building"));
  switch (u_int(binding, 1)) {
  case SHAPES_BEGIN:
    if (busy) {
      draw_fail("Call end() after calling begin()");
    }
    u_set(self, "_building", zxv_boolean(1));
    zxv_method1(builder, "begin", zxv_method0(mesh, "getVertexAttributes"));
    zxv_method3(builder, "part", zxv_string("id"),
                gdx_count(args) ? u_at(args, 0) : zxv_number(1),
                u_get(item, "meshPart"));
    return builder;
  case SHAPES_END:
    if (!busy) {
      draw_fail("Call begin() prior to calling end()");
    }
    u_set(self, "_building", zxv_boolean(0));
    zxv_method1(builder, "end", mesh);
    break;
  case SHAPES_GET:
    zxv_method1(draw_need(u_at(args, 0)), "add", item);
    break;
  case SHAPES_MATERIAL:
    return u_get(item, "material");
  case SHAPES_WORLD:
    return u_get(item, "worldTransform");
  case SHAPES_DISPOSE:
    zxv_method0(mesh, "dispose");
    break;
  }
  return zxv_undefined();
}

static zx_value shape_cache_new(zx_value context, zx_value args) {
  int given = gdx_count(args) > 0;
  zx_value layout = u_at(args, 2), size = zxv_number(5000);
  if (!given) {
    zx_value types = zxv_import("./records.c", "VertexAttribute");
    layout = zxv_call(
        zxv_import("./records.c", "VertexAttributes"),
        zxv_list(zxv_method0(types, "Position"), zxv_method0(types, "ColorPacked")));
  }
  zx_value mesh = zxv_call(zxv_import("./records.c", "Mesh"),
                           zxv_list(zxv_boolean(0), given ? u_at(args, 0) : size,
                                    given ? u_at(args, 1) : size, layout)),
           item = renderable_make(zxv_null(), zxv_null()),
           part = u_get(item, "meshPart");
  u_set(part, "mesh", mesh);
  u_set(part, "primitiveType", given ? u_at(args, 3) : zxv_number(1));
  u_set(item, "material", zxv_call0(zxv_import("./records.c", "Material")));
  zx_value self = zxv_record("_mesh", mesh, "_renderable", item, "_builder",
                             zxv_call0(zxv_import("./records.c", "MeshBuilder")),
                             "_building", zxv_boolean(0));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "begin",  "end", "getRenderables", "getMaterial", "getWorldTransform",
        "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], shape_cache_method, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_implement(methods, G3D "RenderableProvider");
    gdx_identify(methods, G3D_UTILS "ShapeCache");
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
