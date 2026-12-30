#ifndef GDX_MODEL_JSON_H
#define GDX_MODEL_JSON_H
#include "asset_manager.h"

/* The .g3dj and .g3db model files. Follows G3dModelLoader from libGDX 1.14.2
 * (Apache-2.0). */
#define EACH_JSON(item, list)                                                          \
  for (zx_value item = u_get(list, "child"); !u_is_null(item);                         \
       item = u_get(item, "next"))

static void model_wrong(const char *before, zx_value name, const char *after) {
  file_fail("GdxRuntimeException",
            zxv_concat(zxv_string(before), zxv_concat(name, zxv_string(after))),
            zxv_null());
}

static zx_value model_record(const char *name) {
  return zxv_call0(
      u_get(zxv_get(gdx_class_table(),
                    zxv_concat(zxv_string("com.badlogic.gdx.graphics.g3d.model.data."),
                               zxv_string(name))),
            "class"));
}

static zx_value json_child(zx_value json, const char *name) {
  return zxv_method1(json, "get", zxv_string(name));
}

static zx_value json_word(zx_value json, const char *name, zx_value missing) {
  return zxv_method2(json, "getString", zxv_string(name), missing);
}

/* The first numbers of a list; a list of another length has no value. */
static zx_value json_numbers(zx_value list, int count, zx_value kind) {
  zx_value numbers = zxv_array();
  for (int i = 0; i < count; i++) {
    u_push(numbers, zxv_method1(list, "getFloat", zxv_number(i)));
  }
  return zxv_call(kind, numbers);
}

static void model_add_all(zx_value list, zx_value json) {
  zxv_method1(list, "ensureCapacity", u_get(json, "size"));
}

static zx_value model_attributes(zx_value json) {
  static const char *names[] = {"POSITION",    "NORMAL",  "COLOR",
                                "COLORPACKED", "TANGENT", "BINORMAL"};
  static const char *makers[] = {"Position",    "Normal",  "ColorUnpacked",
                                 "ColorPacked", "Tangent", "Binormal"};
  zx_value out = zxv_array(), kind = zxv_import("./records.c", "VertexAttribute");
  int units = 0, weights = 0;
  EACH_JSON(value, json) {
    zx_value name = zxv_method0(value, "asString");
    int found = 0;
    for (int i = 0; i < u_count(names); i++) {
      if (u_is(name, names[i])) {
        u_push(out, gdx_invoke(kind, makers[i], zxv_array()));
        found = 1;
      }
    }
    if (found) {
      continue;
    }
    if (zxv_truth(zxv_method1(name, "startsWith", zxv_string("TEXCOORD")))) {
      u_push(out, zxv_method1(kind, "TexCoords", zxv_number(units++)));
    } else if (zxv_truth(zxv_method1(name, "startsWith", zxv_string("BLENDWEIGHT")))) {
      u_push(out, zxv_method1(kind, "BoneWeight", zxv_number(weights++)));
    } else {
      model_wrong("Unknown vertex attribute '", name,
                  "', should be one of position, normal, uv, tangent or binormal");
    }
  }
  return out;
}

static int model_primitive(zx_value type) {
  static const struct {
    const char *name;
    int mode;
  } modes[] = {{"TRIANGLES", 4},
               {"LINES", 1},
               {"POINTS", 0},
               {"TRIANGLE_STRIP", 5},
               {"LINE_STRIP", 3}};

  for (int i = 0; i < u_count(modes); i++) {
    if (u_is(type, modes[i].name)) {
      return modes[i].mode;
    }
  }
  model_wrong("Unknown primitive type '", type,
              "', should be one of triangle, trianglestrip, line, linestrip or point");
  return 0;
}

static zx_value model_mesh_parts(zx_value json) {
  zx_value out = zxv_array();
  EACH_JSON(value, json) {
    zx_value part = model_record("ModelMeshPart"),
             id = json_word(value, "id", zxv_null()), type;
    if (u_is_null(id)) {
      model_wrong("Not id given for mesh part", zxv_string(""), "");
    }
    for (int i = 0; i < zxv_length(out); i++) {
      if (zxv_equal(u_get(u_at(out, i), "id"), id)) {
        model_wrong("Mesh part with id '", id, "' already in defined");
      }
    }
    u_set(part, "id", id);
    type = json_word(value, "type", zxv_null());
    if (u_is_null(type)) {
      model_wrong("No primitive type given for mesh part '", id, "'");
    }
    u_number(part, "primitiveType", model_primitive(type));
    u_set(part, "indices",
          zxv_method0(zxv_method1(value, "require", zxv_string("indices")),
                      "asShortArray"));
    u_push(out, part);
  }
  return out;
}

static void model_read_meshes(zx_value model, zx_value json) {
  zx_value meshes = json_child(json, "meshes"), list = u_get(model, "meshes");
  if (u_is_null(meshes)) {
    return;
  }
  model_add_all(list, meshes);
  EACH_JSON(value, meshes) {
    zx_value mesh = model_record("ModelMesh");
    u_set(mesh, "id", json_word(value, "id", zxv_string("")));
    u_set(mesh, "attributes",
          model_attributes(zxv_method1(value, "require", zxv_string("attributes"))));
    u_set(mesh, "vertices",
          zxv_method0(zxv_method1(value, "require", zxv_string("vertices")),
                      "asFloatArray"));
    u_set(mesh, "parts",
          model_mesh_parts(zxv_method1(value, "require", zxv_string("parts"))));
    zxv_method1(list, "add", mesh);
  }
}

static int model_texture_usage(zx_value type) {
  static const char *names[] = {"NONE",         "DIFFUSE",   "EMISSIVE", "AMBIENT",
                                "SPECULAR",     "SHININESS", "NORMAL",   "BUMP",
                                "TRANSPARENCY", "REFLECTION"};
  zx_value name = zxv_method0(type, "toUpperCase");
  for (int i = 0; i < u_count(names); i++) {
    if (u_is(name, names[i])) {
      return i + 1;
    }
  }
  return 0;
}

static zx_value model_vector2(zx_value json, double missing) {
  zx_value kind = zxv_import("./gdx.c", "Vector2");
  if (u_is_null(json)) {
    return zxv_call2(kind, zxv_number(missing), zxv_number(missing));
  }
  if (u_num(json, "size") != 2) {
    model_wrong("Expected Vector2 values <> than two.", zxv_string(""), "");
  }
  return json_numbers(json, 2, kind);
}

static zx_value model_read_texture(zx_value value, zx_value folder) {
  zx_value out = model_record("ModelTexture"), id = json_word(value, "id", zxv_null()),
           name, type;
  if (u_is_null(id)) {
    model_wrong("Texture has no id.", zxv_string(""), "");
  }
  u_set(out, "id", id);
  name = json_word(value, "filename", zxv_null());
  if (u_is_null(name)) {
    model_wrong("Texture needs filename.", zxv_string(""), "");
  }
  int bare =
      !zxv_length(folder) || zxv_char_code(folder, zxv_length(folder) - 1) == '/';
  u_set(out, "fileName",
        zxv_concat(folder, zxv_concat(zxv_string(bare ? "" : "/"), name)));
  u_set(out, "uvTranslation", model_vector2(json_child(value, "uvTranslation"), 0));
  u_set(out, "uvScaling", model_vector2(json_child(value, "uvScaling"), 1));
  type = json_word(value, "type", zxv_null());
  if (u_is_null(type)) {
    model_wrong("Texture needs type.", zxv_string(""), "");
  }
  u_number(out, "usage", model_texture_usage(type));
  return out;
}

static void model_read_materials(zx_value model, zx_value json, zx_value folder) {
  static const char *colors[] = {"diffuse", "ambient", "emissive", "specular",
                                 "reflection"};
  zx_value materials = json_child(json, "materials"), list = u_get(model, "materials");
  if (u_is_null(materials)) {
    return;
  }
  model_add_all(list, materials);
  EACH_JSON(value, materials) {
    zx_value out = model_record("ModelMaterial"),
             id = json_word(value, "id", zxv_null());
    if (u_is_null(id)) {
      model_wrong("Material needs an id.", zxv_string(""), "");
    }
    u_set(out, "id", id);
    for (int i = 0; i < u_count(colors); i++) {
      zx_value color = json_child(value, colors[i]);
      if (u_is_null(color)) {
        continue;
      }
      if (u_num(color, "size") < 3) {
        model_wrong("Expected Color values <> than three.", zxv_string(""), "");
      }
      zx_value made = json_numbers(color, 3, zxv_import("./color.c", "Color"));
      u_number(made, "a", 1);
      u_set(out, colors[i], made);
    }
    u_set(out, "shininess",
          zxv_method2(value, "getFloat", zxv_string("shininess"), zxv_number(0)));
    u_set(out, "opacity",
          zxv_method2(value, "getFloat", zxv_string("opacity"), zxv_number(1)));
    zx_value textures = json_child(value, "textures");
    if (!u_is_null(textures) && !u_is_null(u_get(textures, "child"))) {
      zx_value all = asset_list();
      EACH_JSON(texture, textures) {
        zxv_method1(all, "add", model_read_texture(texture, folder));
      }
      u_set(out, "textures", all);
    }
    zxv_method1(list, "add", out);
  }
}

static zx_value model_read_bones(zx_value json) {
  zx_value out = zxv_call0(zxv_import("./collections.c", "ArrayMap"));
  EACH_JSON(bone, json) {
    zx_value id = json_word(bone, "node", zxv_null()),
             place = zxv_call0(zxv_import("./math.c", "Matrix4")), value;
    if (u_is_null(id)) {
      model_wrong("Bone node ID missing", zxv_string(""), "");
    }
    value = json_child(bone, "translation");
    if (!u_is_null(value) && u_num(value, "size") >= 3) {
      zxv_method1(place, "translate",
                  json_numbers(value, 3, zxv_import("./vector3.c", "Vector3")));
    }
    value = json_child(bone, "rotation");
    if (!u_is_null(value) && u_num(value, "size") >= 4) {
      zxv_method1(place, "rotate",
                  json_numbers(value, 4, zxv_import("./math.c", "Quaternion")));
    }
    value = json_child(bone, "scale");
    if (!u_is_null(value) && u_num(value, "size") >= 3) {
      zxv_method3(place, "scale", zxv_method1(value, "getFloat", zxv_number(0)),
                  zxv_method1(value, "getFloat", zxv_number(1)),
                  zxv_method1(value, "getFloat", zxv_number(2)));
    }
    zxv_method2(out, "put", id, place);
  }
  return out;
}

static zx_value model_place(zx_value json, const char *name, int count, zx_value kind,
                            const char *wrong) {
  zx_value value = json_child(json, name);
  if (u_is_null(value)) {
    return value;
  }
  if (u_num(value, "size") != count) {
    model_wrong(wrong, zxv_string(""), "");
  }
  return json_numbers(value, count, kind);
}

static zx_value model_read_node(zx_value json) {
  zx_value out = model_record("ModelNode"), id = json_word(json, "id", zxv_null()),
           vector = zxv_import("./vector3.c", "Vector3"), parts, children;
  if (u_is_null(id)) {
    model_wrong("Node id missing.", zxv_string(""), "");
  }
  u_set(out, "id", id);
  u_set(out, "translation",
        model_place(json, "translation", 3, vector, "Node translation incomplete"));
  u_set(out, "rotation",
        model_place(json, "rotation", 4, zxv_import("./math.c", "Quaternion"),
                    "Node rotation incomplete"));
  u_set(out, "scale", model_place(json, "scale", 3, vector, "Node scale incomplete"));
  zx_value mesh = json_word(json, "mesh", zxv_null());
  if (!u_is_null(mesh)) {
    u_set(out, "meshId", mesh);
  }
  parts = json_child(json, "parts");
  if (!u_is_null(parts)) {
    zx_value all = zxv_array();
    EACH_JSON(value, parts) {
      zx_value part = model_record("ModelNodePart"),
               shape = json_word(value, "meshpartid", zxv_null()),
               material = json_word(value, "materialid", zxv_null());
      if (u_is_null(shape) || u_is_null(material)) {
        model_wrong("Node ", id, " part is missing meshPartId or materialId");
      }
      u_set(part, "materialId", material);
      u_set(part, "meshPartId", shape);
      zx_value bones = json_child(value, "bones");
      if (!u_is_null(bones)) {
        u_set(part, "bones", model_read_bones(bones));
      }
      u_push(all, part);
    }
    u_set(out, "parts", all);
  }
  children = json_child(json, "children");
  if (!u_is_null(children)) {
    zx_value all = zxv_array();
    EACH_JSON(child, children) {
      u_push(all, model_read_node(child));
    }
    u_set(out, "children", all);
  }
  return out;
}

static zx_value model_frame(zx_value list, zx_value frame, zx_value value) {
  double time = zxv_as_number(
      zxv_method2(frame, "getFloat", zxv_string("keytime"), zxv_number(0)));
  zx_value out = model_record("ModelNodeKeyframe");
  if (u_is_null(list)) {
    list = asset_list();
  }
  u_number(out, "keytime", (float)((float)time / 1000.f));
  if (!u_is_null(value)) {
    u_set(out, "value", value);
  }
  zxv_method1(list, "add", out);
  return list;
}

/* Version 0.1 keeps all changes of a moment together, version 0.2 has a list for each
 * kind of change. */
static void model_read_tracks(zx_value out, zx_value json) {
  static const char *names[] = {"translation", "rotation", "scaling"};
  zx_value moments = json_child(json, "keyframes");
  int together = !u_is_null(moments) && zxv_truth(zxv_method0(moments, "isArray"));
  for (int i = 0; i < u_count(names); i++) {
    int count = i == 1 ? 4 : 3;
    zx_value kind = i == 1 ? zxv_import("./math.c", "Quaternion")
                           : zxv_import("./vector3.c", "Vector3"),
             list = zxv_null(), track = together ? moments : json_child(json, names[i]);
    if (u_is_null(track) || !zxv_truth(zxv_method0(track, "isArray"))) {
      continue;
    }
    if (!together) {
      list = asset_list();
      model_add_all(list, track);
    }
    EACH_JSON(frame, track) {
      zx_value value = json_child(frame, !together ? "value"
                                         : i == 2  ? "scale"
                                                   : names[i]);
      int size = u_is_null(value) ? 0 : (int)u_num(value, "size");
      if (together ? size == count : size >= count) {
        list = model_frame(list, frame, json_numbers(value, count, kind));
      } else if (!together) {
        list = model_frame(list, frame, zxv_null());
      }
    }
    u_set(out, names[i], list);
  }
}

static void model_read_animations(zx_value model, zx_value json) {
  zx_value animations = json_child(json, "animations"),
           list = u_get(model, "animations");
  if (u_is_null(animations)) {
    return;
  }
  model_add_all(list, animations);
  EACH_JSON(value, animations) {
    zx_value nodes = json_child(value, "bones"), out, moves;
    if (u_is_null(nodes)) {
      continue;
    }
    out = model_record("ModelAnimation");
    moves = u_get(out, "nodeAnimations");
    zxv_method1(list, "add", out);
    model_add_all(moves, nodes);
    u_set(out, "id", zxv_method1(value, "getString", zxv_string("id")));
    EACH_JSON(node, nodes) {
      zx_value move = model_record("ModelNodeAnimation");
      zxv_method1(moves, "add", move);
      u_set(move, "nodeId", zxv_method1(node, "getString", zxv_string("boneId")));
      model_read_tracks(move, node);
    }
  }
}

static zx_value model_from_json(zx_value reader, zx_value file) {
  zx_value json = zxv_method1(reader, "parse", file), model = model_record("ModelData"),
           version = zxv_method1(json, "require", zxv_string("version")),
           numbers = u_get(model, "version");
  for (int i = 0; i < 2; i++) {
    zxv_set(numbers, zxv_number(i), zxv_method1(version, "getShort", zxv_number(i)));
  }
  if (zxv_as_number(u_at(numbers, 0)) != 0 || zxv_as_number(u_at(numbers, 1)) != 1) {
    model_wrong("Model version not supported", zxv_string(""), "");
  }
  u_set(model, "id", json_word(json, "id", zxv_string("")));
  model_read_meshes(model, json);
  model_read_materials(model, json, zxv_method0(zxv_method0(file, "parent"), "path"));
  zx_value nodes = json_child(json, "nodes");
  if (!u_is_null(nodes)) {
    model_add_all(u_get(model, "nodes"), nodes);
    EACH_JSON(node, nodes) {
      zxv_method1(u_get(model, "nodes"), "add", model_read_node(node));
    }
  }
  model_read_animations(model, json);
  return model;
}
#endif
