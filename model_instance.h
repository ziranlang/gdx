#ifndef GDX_MODEL_INSTANCE_H
#define GDX_MODEL_INSTANCE_H

/* Instances own their nodes and materials. Reconnect bone references after
 * every selected root has been copied, before calculating world transforms. */
static void instance_connect(zx_value self, zx_value node) {
  zx_value materials = u_get(self, "materials"), parts = u_get(node, "parts"),
           children = u_get(node, "children");
  for (int i = 0; i < u_num(parts, "size"); i++) {
    zx_value part = u_at(u_get(parts, "items"), i),
             map = u_get(part, "invBoneBindTransforms");
    if (!u_is_null(map)) {
      zx_value keys = u_get(map, "keys");
      for (int j = 0; j < u_num(map, "size"); j++) {
        zx_value id = u_get(u_at(keys, j), "id");
        zxv_set(keys, zxv_number(j), model_find(u_get(self, "nodes"), id, 1, 0));
      }
    }
    zx_value material = u_get(part, "material");
    if (u_is_null(material)) {
      record_null();
    }
    int index =
        zxv_as_number(zxv_method2(materials, "indexOf", material, zxv_boolean(0)));
    if (index < 0) {
      material = zxv_method0(material, "copy");
      zxv_method1(materials, "add", material);
    } else {
      material = u_at(u_get(materials, "items"), index);
    }
    u_set(part, "material", material);
  }
  for (int i = 0; i < u_num(children, "size"); i++) {
    instance_connect(self, u_at(u_get(children, "items"), i));
  }
}

static zx_value instance_frames(zx_value source) {
  zx_value frames = model_list(16);
  for (int i = 0; i < u_num(source, "size"); i++) {
    zx_value frame = u_at(u_get(source, "items"), i);
    if (u_is_null(frame)) {
      record_null();
    }
    zx_value next = node_keyframe_new(
        zxv_null(), zxv_list(u_get(frame, "keytime"), u_get(frame, "value")));
    zxv_method1(frames, "add", next);
  }
  return frames;
}

static void instance_animation(zx_value self, zx_value source, int share) {
  if (u_is_null(source)) {
    record_null();
  }
  zx_value copy = model_animation_new(zxv_null(), zxv_array()),
           tracks = u_get(source, "nodeAnimations");
  u_set(copy, "id", u_get(source, "id"));
  u_set(copy, "duration", u_get(source, "duration"));
  static const char *const fields[] = {"translation", "rotation", "scaling"};
  for (int i = 0; i < u_num(tracks, "size"); i++) {
    zx_value track = u_at(u_get(tracks, "items"), i);
    if (u_is_null(track) || u_is_null(u_get(track, "node"))) {
      record_null();
    }
    zx_value node =
        model_find(u_get(self, "nodes"), u_get(u_get(track, "node"), "id"), 1, 0);
    if (u_is_null(node)) {
      continue;
    }
    zx_value next = node_animation_new(zxv_null(), zxv_array());
    u_set(next, "node", node);
    int active = 0;
    for (int k = 0; k < 3; k++) {
      zx_value frames = u_get(track, fields[k]);
      if (!u_is_null(frames)) {
        active = 1;
        u_set(next, fields[k], share ? frames : instance_frames(frames));
      }
    }
    if (active) {
      zxv_method1(u_get(copy, "nodeAnimations"), "add", next);
    }
  }
  if (u_num(u_get(copy, "nodeAnimations"), "size")) {
    zxv_method1(u_get(self, "animations"), "add", copy);
  }
}

static void instance_animations(zx_value self, zx_value source, int share) {
  if (u_is_null(source)) {
    record_null();
  }
  zx_value it = zxv_method0(source, "iterator");
  while (zxv_truth(zxv_method0(it, "hasNext"))) {
    instance_animation(self, zxv_method0(it, "next"), share);
  }
}

static zx_value instance_renderable(zx_value self, zx_value out, zx_value node,
                                    zx_value part) {
  if (u_is_null(part)) {
    record_null();
  }
  zxv_method1(part, "setRenderable", out);
  zx_value world = u_get(out, "worldTransform"), transform = u_get(self, "transform");
  if (u_is_null(transform)) {
    zxv_method0(world, "idt");
  } else {
    zxv_method1(world, "set", transform);
    if (u_is_null(u_get(part, "bones"))) {
      zxv_method1(world, "mul", u_get(node, "globalTransform"));
    }
  }
  u_set(out, "userData", u_get(self, "userData"));
  return out;
}

static void instance_collect(zx_value self, zx_value nodes, zx_value out,
                             zx_value pool) {
  for (int i = 0; i < u_num(nodes, "size"); i++) {
    zx_value node = u_at(u_get(nodes, "items"), i), parts = u_get(node, "parts");
    for (int j = 0; j < u_num(parts, "size"); j++) {
      zx_value part = u_at(u_get(parts, "items"), j);
      if (zxv_truth(u_get(part, "enabled"))) {
        if (u_is_null(pool) || u_is_null(out)) {
          record_null();
        }
        zxv_method1(out, "add",
                    instance_renderable(self, zxv_method0(pool, "obtain"), node, part));
      }
    }
    instance_collect(self, u_get(node, "children"), out, pool);
  }
}

static zx_value instance_new(zx_value state, zx_value args);

static zx_value instance_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           state = u_get(self, "__instance"), nodes = u_get(self, "nodes");
  int op = u_int(binding, 1), n = zxv_length(args);
  if (op == 0) {
    return instance_new(state, zxv_list(self));
  }
  if (op == 1 || op == 2) {
    int share = zxv_truth(n == 1 ? u_get(u_get(state, "ctor"), "defaultShareKeyframes")
                                 : u_at(args, 1));
    if (op == 1) {
      instance_animation(self, first, share);
    } else {
      instance_animations(self, first, share);
    }
  } else if (op == 3) {
    zx_value node = n >= 2 ? u_at(args, 1) : zxv_method1(nodes, "get", zxv_number(0));
    zx_value part = n >= 3 ? u_at(args, 2)
                           : zxv_method1(u_get(node, "parts"), "get", zxv_number(0));
    return instance_renderable(self, first, node, part);
  } else {
    instance_collect(self, nodes, first, u_at(args, 1));
  }
  return zxv_undefined();
}

static int instance_selected(zx_value ids, zx_value id) {
  if (u_is_null(ids) || u_is_undefined(ids)) {
    return 1;
  }
  int array = zxv_is_array(ids), n = array ? zxv_length(ids) : u_num(ids, "size");
  zx_value items = array ? ids : u_get(ids, "items");
  for (int i = 0; i < n; i++) {
    if (u_is_null(u_at(items, i))) {
      record_null();
    }
    if (zxv_equal(u_at(items, i), id)) {
      return 1;
    }
  }
  return 0;
}

static zx_value instance_new(zx_value state, zx_value args) {
  zx_value source = u_at(args, 0), second = u_at(args, 1);
  if (u_is_null(source)) {
    record_null();
  }
  int n = zxv_length(args), copy = !u_is_undefined(u_get(source, "__instance"));
  int matrix = n > 1 && (u_is_null(second) || (u_is_object(second) &&
                                               !u_is_undefined(u_get(second, "val"))));
  int at = 1 + matrix;
  zx_value transform = matrix && !u_is_null(second) ? second : model_matrix();
  if (copy && n == 1) {
    if (u_is_null(u_get(source, "transform"))) {
      record_null();
    }
    zxv_method1(transform, "set", u_get(source, "transform"));
  }
  zx_value nodes = model_list(16),
           self = zxv_record("__instance", state, "model",
                             copy ? u_get(source, "model") : source, "transform",
                             transform, "userData", zxv_null(), "nodes", nodes,
                             "animations", model_list(16), "materials", model_list(16));

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const common[] = {"calculateTransforms", "calculateBoundingBox",
                                         "extendBoundingBox",   "getAnimation",
                                         "getMaterial",         "getNode"};
    static const char *const methods[] = {"copy", "copyAnimation", "copyAnimations",
                                          "getRenderable", "getRenderables"};
    for (int i = 0; i < u_count(common); i++) {
      gdx_share(shared, common[i], model_method, i + 3, 0);
    }
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], instance_method, i, 0);
    }
    gdx_implement(shared, "com.badlogic.gdx.graphics.g3d.RenderableProvider");
    gdx_identify(shared, "com.badlogic.gdx.graphics.g3d.ModelInstance");
  }
  zxv_set_prototype(self, shared);

  int share = zxv_truth(u_get(u_get(state, "ctor"), "defaultShareKeyframes"));
  zx_value arg = u_at(args, at);
  if (!copy && zxv_is_string(arg) && n > at + 1 &&
      zxv_value_type(u_at(args, at + 1)) == ZXV_BOOLEAN) {
    int flags = n - at - 1;
    int recursive = flags == 1 ? 0 : flags == 2 ? 1 : zxv_truth(u_at(args, at + 1));
    int parent = flags > 1 && zxv_truth(u_at(args, at + (flags == 2 ? 1 : 2)));
    int merge = zxv_truth(u_at(args, at + (flags < 3 ? flags : 3)));
    if (flags == 4) {
      share = zxv_truth(u_at(args, at + 4));
    }
    zx_value original = model_find(u_get(source, "nodes"), arg, recursive, 0);
    if (u_is_null(original)) {
      record_null();
    }
    zx_value node = node_copy(original);
    zxv_method1(nodes, "add", node);
    if (merge) {
      zxv_method1(transform, "mul",
                  u_get(original, parent ? "globalTransform" : "localTransform"));
      zxv_method0(u_get(node, "translation"), "setZero");
      zxv_method0(u_get(node, "rotation"), "idt");
      zxv_method3(u_get(node, "scale"), "set", zxv_number(1), zxv_number(1),
                  zxv_number(1));
    }
  } else {
    zx_value ids = zxv_null(), originals = u_get(source, "nodes");
    if (copy) {
      if (n == 3) {
        share = zxv_truth(u_at(args, 2));
      }
    } else if (zxv_is_number(arg)) {
      zxv_method3(transform, "setToTranslation", arg, u_at(args, at + 1),
                  u_at(args, at + 2));
    } else if (u_is_object(arg) && !u_is_undefined(u_get(arg, "x"))) {
      zxv_method1(transform, "setToTranslation", arg);
    } else if (zxv_is_string(arg)) {
      ids = zxv_method1(args, "slice", zxv_number(at));
    } else {
      ids = arg;
      if (n > at + 1) {
        share = zxv_truth(u_at(args, at + 1));
      }
    }
    for (int i = 0; i < u_num(originals, "size"); i++) {
      zx_value node = u_at(u_get(originals, "items"), i);
      if (instance_selected(ids, u_get(node, "id"))) {
        zxv_method1(nodes, "add", node_copy(node));
      }
    }
  }
  for (int i = 0; i < u_num(nodes, "size"); i++) {
    instance_connect(self, u_at(u_get(nodes, "items"), i));
  }
  instance_animations(self, u_get(source, "animations"), share);
  zxv_method0(self, "calculateTransforms");

  return self;
}

static zx_value instance_class(void) {
  zx_value state = zxv_object(), ctor = zxv_bind(instance_new, state);
  u_set(state, "ctor", ctor);
  u_set(ctor, "defaultShareKeyframes", zxv_boolean(1));
  return ctor;
}
#endif
