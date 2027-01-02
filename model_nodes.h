#ifndef GDX_MODEL_NODES_H
#define GDX_MODEL_NODES_H

static zx_value model_list(int capacity) {
  return zxv_call1(zxv_import("./collections.c", "Array"), zxv_number(capacity));
}

static zx_value model_find(zx_value nodes, zx_value id, int recursive, int ignore) {
  if (u_is_null(nodes)) {
    record_null();
  }
  for (int i = 0; i < u_num(nodes, "size"); i++) {
    zx_value item = u_at(u_get(nodes, "items"), i);
    if (u_is_null(item) || u_is_null(u_get(item, "id"))) {
      record_null();
    }
    zx_value name = u_get(item, "id");
    if (ignore ? json_same_case(name, id) : zxv_equal(name, id)) {
      return item;
    }
  }
  if (recursive) {
    for (int i = 0; i < u_num(nodes, "size"); i++) {
      zx_value item = u_at(u_get(nodes, "items"), i);
      zx_value match = model_find(u_get(item, "children"), id, 1, ignore);
      if (!u_is_null(match)) {
        return match;
      }
    }
  }
  return zxv_null();
}

static zx_value node_find(zx_value binding, zx_value args) {
  return model_find(u_at(args, 0), u_at(args, 1), zxv_truth(u_at(args, 2)),
                    zxv_truth(u_at(args, 3)));
}

static int node_remove(zx_value node, zx_value child) {
  if (!zxv_truth(
          zxv_method2(u_get(node, "children"), "removeValue", child, zxv_boolean(1)))) {
    return 0;
  }
  u_set(child, "parent", zxv_null());
  return 1;
}

static int node_insert(zx_value node, int index, zx_value child) {
  if (u_is_null(node) || u_is_null(child)) {
    record_null();
  }
  for (zx_value p = node; !u_is_null(p); p = u_get(p, "parent")) {
    if (zxv_equal(p, child)) {
      gdx_raise("GdxRuntimeException", "Cannot add a parent as a child", 0, 0, 0);
    }
  }
  zx_value parent = u_get(child, "parent"), list = u_get(node, "children");
  if (!u_is_null(parent) && !node_remove(parent, child)) {
    gdx_raise("GdxRuntimeException", "Could not remove child from its current parent",
              0, 0, 0);
  }
  if (index < 0 || index >= u_num(list, "size")) {
    index = u_num(list, "size");
  }
  zxv_method2(list, "insert", zxv_number(index), child);
  u_set(child, "parent", node);
  return index;
}

static zx_value node_local(zx_value self) {
  zx_value m = u_get(self, "localTransform");
  if (!zxv_truth(u_get(self, "isAnimated"))) {
    zxv_method3(m, "set", u_get(self, "translation"), u_get(self, "rotation"),
                u_get(self, "scale"));
  }
  return m;
}

static zx_value node_global(zx_value self) {
  zx_value m = u_get(self, "globalTransform"), local = u_get(self, "localTransform"),
           parent = u_get(self, "parent");
  if (zxv_truth(u_get(self, "inheritTransform")) && !u_is_null(parent)) {
    zxv_method1(m, "set", u_get(parent, "globalTransform"));
    zxv_method1(m, "mul", local);
  } else {
    zxv_method1(m, "set", local);
  }
  return m;
}

static void node_transform(zx_value self, int recurse, int bones) {
  if (bones) {
    zx_value parts = u_get(self, "parts");
    for (int i = 0; i < u_num(parts, "size"); i++) {
      zx_value part = u_at(u_get(parts, "items"), i),
               map = u_get(part, "invBoneBindTransforms"),
               targets = u_get(part, "bones");
      if (u_is_null(map) || u_is_null(targets) ||
          u_num(map, "size") != zxv_length(targets)) {
        continue;
      }
      for (int k = 0; k < zxv_length(targets); k++) {
        zx_value m = u_at(targets, k), node = u_at(u_get(map, "keys"), k);
        if (u_is_null(m) || u_is_null(node)) {
          record_null();
        }
        zxv_method1(m, "set", u_get(node, "globalTransform"));
        zxv_method1(m, "mul", u_at(u_get(map, "values"), k));
      }
    }
  } else {
    node_local(self);
    node_global(self);
  }
  if (recurse) {
    zx_value list = u_get(self, "children");
    for (int i = 0; i < u_num(list, "size"); i++) {
      node_transform(u_at(u_get(list, "items"), i), 1, bones);
    }
  }
}

static void node_bounds(zx_value self, zx_value out, int transform) {
  zx_value parts = u_get(self, "parts"), list = u_get(self, "children");
  for (int i = 0; i < u_num(parts, "size"); i++) {
    zx_value part = u_at(u_get(parts, "items"), i);
    if (!zxv_truth(u_get(part, "enabled"))) {
      continue;
    }
    zx_value range = u_get(part, "meshPart");
    if (u_is_null(range) || u_is_null(u_get(range, "mesh"))) {
      record_null();
    }
    zx_value args = zxv_list(out, u_get(range, "offset"), u_get(range, "size"));
    if (transform) {
      u_push(args, u_get(self, "globalTransform"));
    }
    gdx_invoke(u_get(range, "mesh"), "extendBoundingBox", args);
  }
  for (int i = 0; i < u_num(list, "size"); i++) {
    node_bounds(u_at(u_get(list, "items"), i), out, 1);
  }
}

static zx_value model_node_new(zx_value binding, zx_value args);

static zx_value node_copy(zx_value self) {
  zx_value copy = model_node_new(zxv_null(), zxv_array());
  static const char *const keys[] = {
      "id",       "isAnimated", "inheritTransform", "translation",
      "rotation", "scale",      "localTransform",   "globalTransform"};
  for (int i = 0; i < u_count(keys); i++) {
    if (i < 3) {
      u_set(copy, keys[i], u_get(self, keys[i]));
    } else {
      zxv_method1(u_get(copy, keys[i]), "set", u_get(self, keys[i]));
    }
  }
  zx_value parts = u_get(self, "parts"), children = u_get(self, "children");
  for (int i = 0; i < u_num(parts, "size"); i++) {
    zxv_method1(u_get(copy, "parts"), "add",
                zxv_method0(u_at(u_get(parts, "items"), i), "copy"));
  }
  for (int i = 0; i < u_num(children, "size"); i++) {
    node_insert(copy, -1, node_copy(u_at(u_get(children, "items"), i)));
  }
  return copy;
}

enum {
  N_LOCAL,
  N_WORLD,
  N_TRANSFORM,
  N_BONES,
  N_CALC,
  N_EXTEND,
  N_ATTACH,
  N_DETACH,
  N_HAS,
  N_COUNT,
  N_CHILD,
  N_ADD,
  N_ADDS,
  N_INSERT,
  N_INSERTS,
  N_REMOVE,
  N_CHILDREN,
  N_PARENT,
  N_ATTACHED,
  N_COPY
};

static zx_value model_node_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           list = u_get(self, "children"), parent = u_get(self, "parent");
  int op = u_int(binding, 1);
  if (op == N_LOCAL) {
    return node_local(self);
  }
  if (op == N_WORLD) {
    return node_global(self);
  }
  if (op == N_COPY) {
    return node_copy(self);
  }
  if (op == N_CALC || op == N_EXTEND) {
    if (op == N_CALC) {
      if (u_is_null(first)) {
        record_null();
      }
      zxv_method0(first, "inf");
    }
    node_bounds(self, first, zxv_length(args) == 1 || zxv_truth(u_at(args, 1)));
    return first;
  }
  if (op == N_HAS) {
    return zxv_boolean(u_num(list, "size") > 0);
  }
  if (op == N_COUNT) {
    return u_get(list, "size");
  }
  if (op == N_CHILDREN) {
    return list;
  }
  if (op == N_PARENT) {
    return parent;
  }
  if (op == N_ATTACHED) {
    return zxv_boolean(!u_is_null(parent));
  }
  if (op == N_CHILD) {
    return zxv_length(args) == 1 ? zxv_method1(list, "get", first)
                                 : model_find(list, first, zxv_truth(u_at(args, 1)),
                                              zxv_truth(u_at(args, 2)));
  }
  if (op == N_REMOVE) {
    return zxv_boolean(node_remove(self, first));
  }
  if (op == N_ADD || op == N_INSERT) {
    return zxv_number(node_insert(self, op == N_ADD ? -1 : u_int(args, 0),
                                  u_at(args, op == N_INSERT)));
  }
  if (op == N_ADDS || op == N_INSERTS) {
    int index = op == N_ADDS ? -1 : u_int(args, 0);
    if (index < 0 || index > u_num(list, "size")) {
      index = u_num(list, "size");
    }
    zx_value source = u_at(args, op == N_INSERTS);
    if (u_is_null(source)) {
      record_null();
    }
    zx_value it = zxv_method0(source, "iterator");
    int at = index;
    while (zxv_truth(zxv_method0(it, "hasNext"))) {
      node_insert(self, at++, zxv_method0(it, "next"));
    }
    return zxv_number(index);
  }
  if (op == N_ATTACH) {
    node_insert(first, -1, self);
  } else if (op == N_DETACH) {
    if (!u_is_null(parent)) {
      node_remove(parent, self);
    }
    u_set(self, "parent", zxv_null());
  } else {
    node_transform(self, zxv_truth(first), op == N_BONES);
  }
  return zxv_undefined();
}

static zx_value model_node_new(zx_value binding, zx_value args) {
  zx_value self = zxv_record("id", zxv_null(), "parent", zxv_null(), "parts",
                             model_list(2), "children", model_list(2));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"calculateLocalTransform",
                                        "calculateWorldTransform",
                                        "calculateTransforms",
                                        "calculateBoneTransforms",
                                        "calculateBoundingBox",
                                        "extendBoundingBox",
                                        "attachTo",
                                        "detach",
                                        "hasChildren",
                                        "getChildCount",
                                        "getChild",
                                        "addChild",
                                        "addChildren",
                                        "insertChild",
                                        "insertChildren",
                                        "removeChild",
                                        "getChildren",
                                        "getParent",
                                        "hasParent",
                                        "copy"};
    gdx_share_number(methods, "isAnimated", 4);
    gdx_share_number(methods, "inheritTransform", 4);
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], model_node_method, i, 0);
    }
    gdx_identify(methods, "com.badlogic.gdx.graphics.g3d.model.Node");
  }
  zxv_set_prototype(self, methods);
  zxv_set(self, zxv_string("isAnimated"), gdx_field_number(zxv_boolean(0), 4));
  zxv_set(self, zxv_string("inheritTransform"), gdx_field_number(zxv_boolean(1), 4));
  u_set(self, "translation", model_vec3());
  u_set(self, "rotation", zxv_call0(zxv_import("./math.c", "Quaternion")));
  zx_value scale = model_vec3(), one = zxv_number(1);
  zxv_method3(scale, "set", one, one, one);
  u_set(self, "scale", scale);
  u_set(self, "localTransform", model_matrix());
  u_set(self, "globalTransform", model_matrix());

  return self;
}

static zx_value model_node_class(void) {
  zx_value ctor = zxv_bind(model_node_new, zxv_null());
  u_set(ctor, "getNode", zxv_bind(node_find, zxv_null()));
  return ctor;
}

static zx_value model_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), nodes = u_get(self, "nodes"), first = u_at(args, 0),
           managed = u_get(self, "managed");
  int op = u_int(binding, 1), n = zxv_length(args);
  if (op == 0) {
    if (!zxv_truth(zxv_method2(managed, "contains", first, zxv_boolean(1)))) {
      zxv_method1(managed, "add", first);
    }
  } else if (op == 1) {
    return managed;
  } else if (op == 2) {
    for (int i = 0; i < u_num(managed, "size"); i++) {
      zx_value item = u_at(u_get(managed, "items"), i);
      if (u_is_null(item)) {
        record_null();
      }
      zxv_method0(item, "dispose");
    }
  } else if (op == 3) {
    for (int pass = 0; pass < 2; pass++) {
      for (int i = 0; i < u_num(nodes, "size"); i++) {
        node_transform(u_at(u_get(nodes, "items"), i), 1, pass);
      }
    }
  } else if (op == 4 || op == 5) {
    if (op == 4) {
      if (u_is_null(first)) {
        record_null();
      }
      zxv_method0(first, "inf");
    }
    for (int i = 0; i < u_num(nodes, "size"); i++) {
      node_bounds(u_at(u_get(nodes, "items"), i), first, 1);
    }
    return first;
  } else if (op == 6 || op == 7) {
    return model_find(u_get(self, op == 6 ? "animations" : "materials"), first, 0,
                      n == 1 ? op == 7 || u_is_undefined(u_get(self, "__instance"))
                             : zxv_truth(u_at(args, 1)));
  } else {
    return model_find(nodes, first, n == 1 || zxv_truth(u_at(args, 1)),
                      zxv_truth(u_at(args, 2)));
  }
  return zxv_undefined();
}

static void model_build(zx_value self, zx_value data, zx_value provider);

static zx_value model_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object();
  static const char *const arrays[] = {"materials", "nodes",     "animations",
                                       "meshes",    "meshParts", "managed"};
  for (int i = 0; i < u_count(arrays); i++) {
    u_set(self, arrays[i], model_list(16));
  }

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {
        "manageDisposable",    "getManagedDisposables", "dispose",
        "calculateTransforms", "calculateBoundingBox",  "extendBoundingBox",
        "getAnimation",        "getMaterial",           "getNode"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], model_method, i, 0);
    }
    gdx_identify(shared, "com.badlogic.gdx.graphics.g3d.Model");
  }
  zxv_set_prototype(self, shared);

  if (gdx_count(args)) {
    model_build(self, u_at(args, 0), u_at(args, 1));
  }
  return self;
}
#endif
