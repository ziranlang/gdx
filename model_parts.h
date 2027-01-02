#ifndef GDX_MODEL_PARTS_H
#define GDX_MODEL_PARTS_H

/* Mesh metadata and CPU-side render inputs. Vertex and transform fields are
 * allocated once, including when set() replaces the contents of a record. */
static zx_value model_vec3(void) {
  return zxv_call0(zxv_import("./vector3.c", "Vector3"));
}

static zx_value model_matrix(void) {
  return zxv_call0(zxv_import("./math.c", "Matrix4"));
}

static zx_value mesh_set(zx_value self, zx_value args) {
  zx_value other = u_at(args, 0);
  int copy = zxv_length(args) == 1;
  if (copy && u_is_null(other)) {
    record_null();
  }
  static const char *const names[] = {"id", "mesh", "offset", "size", "primitiveType"};
  for (int i = 0; i < 5; i++) {
    u_set(self, names[i], copy ? u_get(other, names[i]) : u_at(args, i));
  }
  if (copy) {
    zxv_method1(u_get(self, "center"), "set", u_get(other, "center"));
    zxv_method1(u_get(self, "halfExtents"), "set", u_get(other, "halfExtents"));
  } else {
    zxv_method0(u_get(self, "center"), "setZero");
    zxv_method0(u_get(self, "halfExtents"), "setZero");
  }
  u_set(self, "radius", copy ? u_get(other, "radius") : zxv_number(-1));
  return self;
}

static zx_value mesh_equals(zx_value self, zx_value args) {
  zx_value other = u_at(args, 0);
  if (!u_is_object(other) || !zxv_truth(u_get(other, "__meshPart"))) {
    return zxv_boolean(0);
  }
  static const char *const keys[] = {"mesh", "primitiveType", "offset", "size"};
  for (int i = 0; i < 4; i++) {
    if (!zxv_equal(u_get(self, keys[i]), u_get(other, keys[i]))) {
      return zxv_boolean(0);
    }
  }
  return zxv_boolean(1);
}

static void mesh_part_bounds(zx_value part, zx_value bounds) {
  zx_value half = u_get(part, "halfExtents");
  zxv_method1(bounds, "getCenter", u_get(part, "center"));
  zxv_method1(bounds, "getDimensions", half);
  zxv_method1(half, "scl", zxv_number(0.5));
  u_set(part, "radius", zxv_method0(half, "len"));
}

static zx_value mesh_part_update(zx_value self, zx_value args) {
  zx_value mesh = u_get(self, "mesh");
  if (u_is_null(mesh)) {
    record_null();
  }
  zx_value bounds = zxv_call0(zxv_import("./vector3.c", "BoundingBox"));
  zxv_method3(mesh, "calculateBoundingBox", bounds, u_get(self, "offset"),
              u_get(self, "size"));
  mesh_part_bounds(self, bounds);
  return zxv_undefined();
}

static zx_value mesh_part_render(zx_value self, zx_value args) {
  zx_value mesh = u_get(self, "mesh"),
           call = zxv_list(u_at(args, 0), u_get(self, "primitiveType"),
                           u_get(self, "offset"), u_get(self, "size"));
  if (u_is_null(mesh)) {
    record_null();
  }
  if (gdx_count(args) > 1) {
    u_push(call, u_at(args, 1));
  }
  return zxv_call_receiver(u_get(mesh, "render"), mesh, call);
}

static zx_value mesh_part_new(zx_value binding, zx_value args) {
  zx_value self =
      zxv_record("__meshPart", zxv_boolean(1), "id", zxv_null(), "mesh", zxv_null(),
                 "center", model_vec3(), "halfExtents", model_vec3());
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_number(methods, "offset", 1);
    gdx_share_number(methods, "size", 1);
    gdx_share_number(methods, "primitiveType", 1);
    gdx_share_number(methods, "radius", 0);
    gdx_share_self(methods, "update", mesh_part_update);
    gdx_share_self(methods, "set", mesh_set);
    gdx_share_self(methods, "render", mesh_part_render);
    gdx_share_self(methods, "equals", mesh_equals);
    gdx_identify(methods, "com.badlogic.gdx.graphics.g3d.model.MeshPart");
  }
  zxv_set_prototype(self, methods);
  zxv_set(self, zxv_string("offset"), gdx_field_number(zxv_number(0), 1));
  zxv_set(self, zxv_string("size"), gdx_field_number(zxv_number(0), 1));
  zxv_set(self, zxv_string("primitiveType"), gdx_field_number(zxv_number(0), 1));
  zxv_set(self, zxv_string("radius"), gdx_field_number(zxv_number(-1), 0));

  if (!u_is_undefined(u_at(args, 0))) {
    mesh_set(self, args);
  }
  return self;
}

static zx_value renderable_set(zx_value self, zx_value args) {
  zx_value other = u_at(args, 0);
  if (u_is_null(other)) {
    record_null();
  }
  zxv_method1(u_get(self, "worldTransform"), "set", u_get(other, "worldTransform"));
  zxv_method1(u_get(self, "meshPart"), "set", u_get(other, "meshPart"));
  static const char *const refs[] = {"material", "environment", "shader", "bones",
                                     "userData"};
  for (int i = 0; i < u_count(refs); i++) {
    u_set(self, refs[i], u_get(other, refs[i]));
  }
  return self;
}

static zx_value renderable_new(zx_value binding, zx_value args) {
  zx_value self = zxv_record("worldTransform", model_matrix(), "meshPart",
                             mesh_part_new(binding, zxv_array()), "material",
                             zxv_null(), "environment", zxv_null(), "shader",
                             zxv_null(), "bones", zxv_null(), "userData", zxv_null());
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "set", renderable_set);
    gdx_identify(methods, "com.badlogic.gdx.graphics.g3d.Renderable");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value node_part_new(zx_value binding, zx_value args);

static zx_value node_part_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), mesh = u_get(self, "meshPart"),
           material = u_get(self, "material");
  if (u_int(binding, 1)) {
    zx_value out = u_at(args, 0);
    if (u_is_null(out)) {
      record_null();
    }
    u_set(out, "material", material);
    zxv_method1(u_get(out, "meshPart"), "set", mesh);
    u_set(out, "bones", u_get(self, "bones"));
    return out;
  }
  zx_value copy = node_part_new(
      zxv_null(), zxv_list(mesh_part_new(zxv_null(), zxv_list(mesh)), material));
  u_set(copy, "enabled", u_get(self, "enabled"));
  zx_value map = u_get(self, "invBoneBindTransforms");
  if (!u_is_null(map)) {
    zx_value next = zxv_call0(zxv_import("./collections.c", "ArrayMap")),
             bones = zxv_array();
    zxv_method1(next, "putAll", map);
    u_set(copy, "invBoneBindTransforms", next);
    for (int i = 0; i < u_num(next, "size"); i++) {
      u_push(bones, model_matrix());
    }
    u_set(copy, "bones", bones);
  }
  return copy;
}

static zx_value node_part_new(zx_value binding, zx_value args) {
  zx_value self =
      zxv_record("meshPart", u_is_undefined(u_at(args, 0)) ? zxv_null() : u_at(args, 0),
                 "material", u_is_undefined(u_at(args, 1)) ? zxv_null() : u_at(args, 1),
                 "invBoneBindTransforms", zxv_null(), "bones", zxv_null());
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_number(methods, "enabled", 4);
    gdx_share(methods, "copy", node_part_method, 0, 0);
    gdx_share(methods, "setRenderable", node_part_method, 1, 0);
    gdx_identify(methods, "com.badlogic.gdx.graphics.g3d.model.NodePart");
  }
  zxv_set_prototype(self, methods);
  zxv_set(self, zxv_string("enabled"), gdx_field_number(zxv_boolean(1), 4));

  return self;
}

static zx_value model_animation_new(zx_value binding, zx_value args) {
  zx_value self = zxv_record("id", zxv_null(), "nodeAnimations",
                             zxv_call0(zxv_import("./collections.c", "Array")));
  zx_value methods;
  if (gdx_class(self, "model_animation", 0, &methods)) {
    gdx_share_number(methods, "duration", GDX_FLOAT);
    gdx_identify(methods, "com.badlogic.gdx.graphics.g3d.model.Animation");
  }
  u_number(self, "duration", 0);
  return self;
}

static zx_value node_animation_new(zx_value binding, zx_value args) {
  return gdx_identify(zxv_record("node", zxv_null(), "translation", zxv_null(),
                                 "rotation", zxv_null(), "scaling", zxv_null()),
                      "com.badlogic.gdx.graphics.g3d.model.NodeAnimation");
}

static zx_value node_keyframe_new(zx_value binding, zx_value args) {
  zx_value self = zxv_record("value", u_at(args, 1));
  zx_value methods;
  if (gdx_class(self, "node_keyframe", 0, &methods)) {
    gdx_share_number(methods, "keytime", GDX_FLOAT);
    gdx_identify(methods, "com.badlogic.gdx.graphics.g3d.model.NodeKeyframe");
  }
  u_set(self, "keytime", u_at(args, 0));
  return self;
}

static const char *info_keys[] = {"position", "normal", "color", "uv"};
static const char *info_flags[] = {"hasPosition", "hasNormal", "hasColor", "hasUV"};

static void info_reset(zx_value self) {
  zx_value zero = zxv_number(0), one = zxv_number(1);
  zxv_method0(u_get(self, "position"), "setZero");
  gdx_invoke(u_get(self, "normal"), "set", zxv_list(zero, one, zero));
  gdx_invoke(u_get(self, "color"), "set", zxv_list(one, one, one, one));
  zxv_method0(u_get(self, "uv"), "setZero");
}

static zx_value info_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), other = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op < 4) {
    u_set(self, info_flags[op], zxv_boolean(!u_is_null(other)));
    if (!u_is_null(other)) {
      gdx_invoke(u_get(self, info_keys[op]), "set", args);
    }
    return self;
  }
  if (op == 4) {
    info_reset(self);
    return zxv_undefined();
  }
  int copy = zxv_length(args) == 1 && !u_is_null(other);
  if (op == 5 && !copy) {
    info_reset(self);
  }
  for (int i = 0; i < 4; i++) {
    const char *key = info_keys[i], *flag = info_flags[i];
    zx_value target = u_get(self, key);
    if (op == 6) {
      if (zxv_truth(u_get(self, flag))) {
        if (u_is_null(other)) {
          record_null();
        }
        if (zxv_truth(u_get(other, flag))) {
          zxv_method2(target, "lerp", u_get(other, key), u_at(args, 1));
        }
      }
    } else if (copy) {
      u_set(self, flag, u_get(other, flag));
      zxv_method1(target, "set", u_get(other, key));
    } else {
      zx_value source = zxv_length(args) == 1 ? zxv_null() : u_at(args, i);
      u_set(self, flag, zxv_boolean(!u_is_null(source)));
      if (!u_is_null(source)) {
        zxv_method1(target, "set", source);
      }
    }
  }
  return self;
}

static zx_value vertex_info_new(zx_value binding, zx_value args) {
  zx_value vector = zxv_import("./vector3.c", "Vector3"), zero = zxv_number(0),
           one = zxv_number(1), off = zxv_boolean(0);
  zx_value color =
      zxv_call(zxv_import("./color.c", "Color"), zxv_list(one, one, one, one));
  zx_value self = zxv_record("position", zxv_call0(vector), "normal",
                             zxv_call3(vector, zero, one, zero), "color", color, "uv",
                             zxv_call0(zxv_import("./gdx.c", "Vector2")), "hasPosition",
                             off, "hasNormal", off, "hasColor", off, "hasUV", off);

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {"setPos", "setNor", "setCol", "setUV",
                                          "reset",  "set",    "lerp"};
    for (int i = 0; i < 4; i++) {
      gdx_share_number(shared, info_flags[i], 4);
    }
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], info_method, i, 0);
    }
    gdx_implement(shared, "com.badlogic.gdx.utils.Pool.Poolable");
    gdx_identify(shared,
                 "com.badlogic.gdx.graphics.g3d.utils.MeshPartBuilder.VertexInfo");
  }
  zxv_set_prototype(self, shared);
  return self;
}
#endif
