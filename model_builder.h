#ifndef GDX_MODEL_BUILDER_H
#define GDX_MODEL_BUILDER_H

/* ModelBuilder puts parts under nodes. Parts with one layout share a builder
 * until it is half full, and all meshes are made at the end. */
enum { MB_BEGIN, MB_END, MB_NODE, MB_MANAGE, MB_PART };

static zx_value build_model(zx_value self) {
  zx_value model = u_get(self, "_model");
  if (u_is_null(model)) {
    draw_fail("Call begin() first");
  }
  return model;
}

static void build_begin(zx_value self) {
  if (!u_is_null(u_get(self, "_model"))) {
    draw_fail("Call end() first");
  }
  u_set(self, "_node", zxv_null());
  u_set(self, "_model", zxv_call0(zxv_import("./records.c", "Model")));
  u_set(self, "_builders", zxv_array());
}

static zx_value build_meshes(zx_value self, zx_value layout) {
  zx_value list = u_get(self, "_builders");
  for (int i = 0; i < zxv_length(list); i++) {
    zx_value builder = u_at(list, i), own = zxv_method0(builder, "getAttributes");
    if (zxv_truth(zxv_method1(own, "equals", layout)) &&
        zxv_as_number(zxv_method0(builder, "lastIndex")) < 32768) {
      return builder;
    }
  }
  zx_value builder = zxv_call0(zxv_import("./records.c", "MeshBuilder"));
  zxv_method1(builder, "begin", layout);
  u_push(list, builder);
  return builder;
}

static void model_references(zx_value model, zx_value node) {
  zx_value parts = u_get(node, "parts"), children = zxv_method0(node, "getChildren"),
           same = zxv_boolean(1), known = u_get(model, "meshParts"),
           materials = u_get(model, "materials"), meshes = u_get(model, "meshes");
  for (int i = 0; i < u_num(parts, "size"); i++) {
    zx_value item = draw_item(parts, i), part = u_get(item, "meshPart"),
             material = u_get(item, "material");
    if (!zxv_truth(zxv_method2(materials, "contains", material, same))) {
      zxv_method1(materials, "add", material);
    }
    if (zxv_truth(zxv_method2(known, "contains", part, same))) {
      continue;
    }
    zxv_method1(known, "add", part);
    zx_value mesh = u_get(draw_need(part), "mesh");
    if (!zxv_truth(zxv_method2(meshes, "contains", mesh, same))) {
      zxv_method1(meshes, "add", mesh);
    }
    zxv_method1(model, "manageDisposable", mesh);
  }
  for (int i = 0; i < zxv_as_number(zxv_method0(node, "getChildCount")); i++) {
    model_references(model, zxv_method1(node, "getChild", zxv_number(i)));
  }
}

static zx_value model_rebuild(zx_value context, zx_value args) {
  zx_value model = draw_need(u_at(args, 0)), nodes = u_get(model, "nodes");
  zxv_method0(u_get(model, "materials"), "clear");
  zxv_method0(u_get(model, "meshes"), "clear");
  zxv_method0(u_get(model, "meshParts"), "clear");
  for (int i = 0; i < u_num(nodes, "size"); i++) {
    model_references(model, draw_item(nodes, i));
  }
  return zxv_undefined();
}

static zx_value build_end(zx_value self) {
  zx_value model = build_model(self), list = u_get(self, "_builders");
  u_set(self, "_node", zxv_null());
  u_set(self, "_model", zxv_null());
  for (int i = 0; i < zxv_length(list); i++) {
    zxv_method0(u_at(list, i), "end");
  }
  u_set(self, "_builders", zxv_array());
  model_rebuild(zxv_null(), zxv_list(model));
  return model;
}

static zx_value build_node(zx_value self, zx_value args) {
  zx_value model = u_get(self, "_model"),
           node = zxv_call0(zxv_import("./records.c", "Node")), source = u_at(args, 1);
  if (gdx_count(args)) {
    u_set(node, "id", u_at(args, 0));
    zxv_method1(node, "addChildren", u_get(draw_need(source), "nodes"));
  }
  model = build_model(self);
  zxv_method1(u_get(model, "nodes"), "add", node);
  u_set(self, "_node", node);
  if (!gdx_count(args)) {
    u_set(node, "id",
          draw_text_number(zxv_string("node"), u_num(u_get(model, "nodes"), "size")));
    return node;
  }
  zx_value managed = draw_list(zxv_method0(source, "getManagedDisposables"));
  for (int i = 0; i < zxv_length(managed); i++) {
    zxv_method1(model, "manageDisposable", u_at(managed, i));
  }
  return node;
}

static void build_attach(zx_value self, zx_value part, zx_value material) {
  if (u_is_null(u_get(self, "_node"))) {
    build_node(self, zxv_array());
  }
  zxv_method1(u_get(u_get(self, "_node"), "parts"), "add",
              zxv_call2(zxv_import("./records.c", "NodePart"), part, material));
}

static zx_value build_part(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0), second = u_at(args, 1);
  int count = zxv_length(args);
  if (count == 2) {
    build_attach(self, first, second);
    return zxv_undefined();
  }
  if (zxv_is_number(second)) {
    zx_value layout = u_at(args, 2);
    if (zxv_is_number(layout)) {
      layout = zxv_method1(zxv_import("./records.c", "MeshBuilder"), "createAttributes",
                           layout);
    }
    zx_value builder = build_meshes(self, layout);
    build_attach(self, zxv_method2(builder, "part", first, second), u_at(args, 3));
    return builder;
  }
  zx_value part = zxv_call0(zxv_import("./records.c", "MeshPart"));
  int ranged = count > 4;
  u_set(part, "id", first);
  u_set(part, "primitiveType", u_at(args, 2));
  u_set(part, "mesh", second);
  u_set(part, "offset", ranged ? u_at(args, 3) : zxv_number(0));
  u_set(part, "size",
        ranged ? u_at(args, 4) : zxv_method0(draw_need(second), "getNumIndices"));
  build_attach(self, part, u_at(args, count - 1));
  return part;
}

static zx_value build_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case MB_BEGIN:
    build_begin(self);
    break;
  case MB_END:
    return build_end(self);
  case MB_NODE:
    return build_node(self, args);
  case MB_MANAGE:
    zxv_method1(build_model(self), "manageDisposable", u_at(args, 0));
    break;
  case MB_PART:
    return build_part(self, args);
  }
  return zxv_undefined();
}

typedef struct {
  const char *method, *id, *shape;
  int numbers, angles;
} ModelShape;

static const ModelShape model_builders[] = {
    {"createBox", "box", "box", 3, 0},
    {"createRect", "rect", "rect", 15, 0},
    {"createCylinder", "cylinder", "cylinder", 4, 2},
    {"createCone", "cone", "cone", 4, 2},
    {"createSphere", "sphere", "sphere", 5, 4},
    {"createCapsule", "capsule", "capsule", 3, 0}};

static zx_value create_start(zx_value self, const char *id, zx_value primitive,
                             zx_value layout, zx_value material) {
  build_begin(self);
  return build_part(self, zxv_list(zxv_string(id), primitive, layout, material));
}

/* The numbers of the shape, an optional primitive type, the material, the vertex
 * usages and optional angles. */
static zx_value build_create(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), shape = zxv_array();
  const ModelShape *kind = &model_builders[u_int(binding, 1)];
  int at = kind->numbers, given = gdx_count(args);
  zx_value primitive = zxv_number(4);
  for (int i = 0; i < at; i++) {
    u_push(shape, u_at(args, i));
  }
  if (zxv_is_number(u_at(args, at))) {
    primitive = u_at(args, at++);
  }
  static const int angles[] = {0, 360, 0, 180};
  for (int i = 0; i < kind->angles; i++) {
    u_push(shape, given > at + 2 ? u_at(args, at + 2 + i) : zxv_number(angles[i]));
  }
  zx_value part =
      create_start(self, kind->id, primitive, u_at(args, at + 1), u_at(args, at));
  gdx_invoke(part, kind->shape, shape);
  return build_end(self);
}

static zx_value build_arrow(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0), numbers = zxv_array();
  int at = 9;
  zx_value primitive = zxv_number(4);
  if (zxv_is_number(first)) {
    for (int i = 0; i < 9; i++) {
      u_push(numbers, u_at(args, i));
    }
    primitive = u_at(args, at++);
  } else {
    static const char *const axes[] = {"x", "y", "z"};
    for (int i = 0; i < 6; i++) {
      u_push(numbers, u_get(draw_need(u_at(args, i / 3)), axes[i % 3]));
    }
    u_push(numbers, zxv_number(0.1f));
    u_push(numbers, zxv_number(0.1f));
    u_push(numbers, zxv_number(5));
    at = 2;
  }
  zx_value part =
      create_start(self, "arrow", primitive, u_at(args, at + 1), u_at(args, at));
  gdx_invoke(part, "arrow", numbers);
  return build_end(self);
}

static zx_value build_axes(zx_value self, zx_value args) {
  int full = gdx_count(args) > 3, at = full ? 5 : 1;
  zx_value length = u_at(args, 0), thin = zxv_number(0.1f), zero = zxv_number(0),
           colors = zxv_import("./color.c", "Color");
  build_begin(self);
  build_node(self, zxv_array());
  zx_value part =
      build_part(self, zxv_list(zxv_string("xyz"), full ? u_at(args, 4) : zxv_number(4),
                                u_at(args, at + 1), u_at(args, at)));
  static const char *const names[] = {"RED", "GREEN", "BLUE"};
  for (int i = 0; i < 3; i++) {
    zxv_method1(part, "setColor", u_get(colors, names[i]));
    gdx_invoke(part, "arrow",
               zxv_list(zero, zero, zero, i == 0 ? length : zero,
                        i == 1 ? length : zero, i == 2 ? length : zero,
                        full ? u_at(args, 1) : thin, full ? u_at(args, 2) : thin,
                        full ? u_at(args, 3) : zxv_number(5)));
  }
  return build_end(self);
}

static zx_value build_grid(zx_value self, zx_value args) {
  zx_value part =
      create_start(self, "lines", zxv_number(1), u_at(args, 5), u_at(args, 4));
  float width = u_at_number(args, 2), depth = u_at_number(args, 3);
  float half[] = {u_int(args, 0) * width / 2, u_int(args, 1) * depth / 2};
  for (int axis = 0; axis < 2; axis++) {
    float x1 = -half[0], x2 = axis ? half[0] : -half[0];
    float z1 = axis ? -half[1] : half[1], z2 = -half[1];
    for (int i = 0; i <= u_int(args, axis); i++) {
      gdx_invoke(part, "line",
                 zxv_list(zxv_number(x1), zxv_number(0), zxv_number(z1), zxv_number(x2),
                          zxv_number(0), zxv_number(z2)));
      if (axis) {
        z1 += depth;
        z2 += depth;
      } else {
        x1 += width;
        x2 += width;
      }
    }
  }
  return build_end(self);
}

static zx_value build_new(zx_value context, zx_value args) {
  zx_value self =
      zxv_record("_model", zxv_null(), "_node", zxv_null(), "_builders", zxv_array());

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"begin", "end", "node", "manage", "part"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], build_method, i, 0);
    }
    for (int i = 0; i < u_count(model_builders); i++) {
      gdx_share(methods, model_builders[i].method, build_create, i, 0);
    }
    gdx_share_self(methods, "createArrow", build_arrow);
    gdx_share_self(methods, "createXYZCoordinates", build_axes);
    gdx_share_self(methods, "createLineGrid", build_grid);
    gdx_identify(methods, G3D_UTILS "ModelBuilder");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value model_builder_class(void) {
  zx_value type = zxv_bind(build_new, zxv_null());
  u_set(type, "rebuildReferences", zxv_bind(model_rebuild, zxv_null()));
  return gdx_register(type, G3D_UTILS "ModelBuilder", GDX_DEFAULT_CTOR, NULL);
}
#endif
