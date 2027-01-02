#ifndef GDX_MODEL_BUILD_H
#define GDX_MODEL_BUILD_H
#include "texture_load.h"

/* Meshes, materials, nodes and animations of a loaded model file. Follows Model from
 * libGDX 1.14.2 (Apache-2.0). */
#define MODEL_GRAPHICS "com.badlogic.gdx.graphics."
#define MODEL_ATTRIBUTES MODEL_GRAPHICS "g3d.attributes."
#define MODEL_SRC_ALPHA 0x302
#define MODEL_ONE_MINUS_SRC_ALPHA 0x303

static zx_value model_kind(const char *name) {
  return u_get(zxv_get(gdx_class_table(), zxv_string(name)), "class");
}

static void model_convert_mesh(zx_value self, zx_value source) {
  zx_value parts = u_get(source, "parts"), vertices = u_get(source, "vertices");
  int indices = 0, offset = 0;
  for (int i = 0; i < zxv_length(parts); i++) {
    indices += zxv_length(u_get(u_at(parts, i), "indices"));
  }
  zx_value layout = zxv_call(model_kind(MODEL_GRAPHICS "VertexAttributes"),
                             u_get(source, "attributes"));
  int count = zxv_length(vertices) / ((int)u_num(layout, "vertexSize") / 4);
  zx_value mesh = zxv_call(
      model_kind(MODEL_GRAPHICS "Mesh"),
      zxv_list(zxv_boolean(1), zxv_number(count), zxv_number(indices), layout));
  zxv_method1(u_get(self, "meshes"), "add", mesh);
  zxv_method1(u_get(self, "managed"), "add", mesh);
  gdx_invoke(zxv_import("./buffers.c", "BufferUtils"), "copy",
             zxv_list(vertices, zxv_method1(mesh, "getVerticesBuffer", zxv_boolean(1)),
                      zxv_number(zxv_length(vertices)), zxv_number(0)));
  zx_value into = zxv_method1(mesh, "getIndicesBuffer", zxv_boolean(1));
  zxv_method0(into, "clear");
  for (int i = 0; i < zxv_length(parts); i++) {
    zx_value part = u_at(parts, i), out = mesh_part_new(zxv_null(), zxv_array()),
             numbers = u_get(part, "indices");
    int size = indices ? zxv_length(numbers) : count;
    u_set(out, "id", u_get(part, "id"));
    u_set(out, "primitiveType", u_get(part, "primitiveType"));
    u_number(out, "offset", offset);
    u_number(out, "size", size);
    u_set(out, "mesh", mesh);
    if (indices) {
      zxv_method1(into, "put", numbers);
    }
    offset += size;
    zxv_method1(u_get(self, "meshParts"), "add", out);
  }
  zxv_method1(into, "position", zxv_number(0));
  zx_value all = u_get(self, "meshParts");
  for (int i = 0; i < u_num(all, "size"); i++) {
    zxv_method0(u_at(u_get(all, "items"), i), "update");
  }
}

/* Without a provider, a model reads its images from files, smooth and repeated. */
static zx_value model_texture(zx_value provider, zx_value name) {
  if (!u_is_undefined(provider)) {
    if (u_is_null(provider)) {
      record_null();
    }
    return zxv_method1(provider, "load", name);
  }
  zx_value files = u_get(zxv_import("./services.c", "services"), "files"),
           texture = load_texture(zxv_method1(files, "internal", name)),
           filter = u_get(zxv_import("./contracts.c", "TextureFilter"), "Linear"),
           wrap = u_get(zxv_import("./contracts.c", "TextureWrap"), "Repeat");
  zxv_method2(texture, "setFilter", filter, filter);
  zxv_method2(texture, "setWrap", wrap, wrap);
  return texture;
}

/* The attribute that shows a texture for each use that a model file can name. */
static const char *model_texture_use(int use) {
  switch (use) {
  case 2:
    return "Diffuse";
  case 3:
    return "Emissive";
  case 4:
    return "Ambient";
  case 5:
    return "Specular";
  case 7:
    return "Normal";
  case 8:
    return "Bump";
  case 10:
    return "Reflection";
  default:
    return NULL;
  }
}

static double model_uv(zx_value pair, const char *axis, double missing) {
  return u_is_null(pair) ? missing : u_num(pair, axis);
}

static void model_convert_texture(zx_value self, zx_value material, zx_value source,
                                  zx_value known, zx_value provider) {
  zx_value name = u_get(source, "fileName"), texture = zxv_undefined(),
           kind = model_kind(MODEL_ATTRIBUTES "TextureAttribute");
  for (int i = 0; i < zxv_length(known); i++) {
    if (zxv_equal(u_at(u_at(known, i), 0), name)) {
      texture = u_at(u_at(known, i), 1);
    }
  }
  if (u_is_undefined(texture)) {
    texture = model_texture(provider, name);
    u_push(known, zxv_list(name, texture));
    zxv_method1(u_get(self, "managed"), "add", texture);
  }
  zx_value look =
      zxv_call1(model_kind(MODEL_GRAPHICS "g3d.utils.TextureDescriptor"), texture);
  if (u_is_null(texture)) {
    record_null();
  }
  u_set(look, "minFilter", zxv_method0(texture, "getMinFilter"));
  u_set(look, "magFilter", zxv_method0(texture, "getMagFilter"));
  u_set(look, "uWrap", zxv_method0(texture, "getUWrap"));
  u_set(look, "vWrap", zxv_method0(texture, "getVWrap"));
  const char *use = model_texture_use(u_num(source, "usage"));
  zx_value move = u_get(source, "uvTranslation"), scale = u_get(source, "uvScaling");
  if (use) {
    zx_value made = zxv_call(kind, zxv_list(u_get(kind, use), look,
                                            zxv_number(model_uv(move, "x", 0)),
                                            zxv_number(model_uv(move, "y", 0)),
                                            zxv_number(model_uv(scale, "x", 1)),
                                            zxv_number(model_uv(scale, "y", 1))));
    zxv_method1(material, "set", made);
  }
}

static void model_convert_material(zx_value self, zx_value source, zx_value provider) {
  static const char *colors[][2] = {{"ambient", "Ambient"},
                                    {"diffuse", "Diffuse"},
                                    {"specular", "Specular"},
                                    {"emissive", "Emissive"},
                                    {"reflection", "Reflection"}};
  zx_value out = zxv_call0(model_kind(MODEL_GRAPHICS "g3d.Material")),
           color = model_kind(MODEL_ATTRIBUTES "ColorAttribute"),
           number = model_kind(MODEL_ATTRIBUTES "FloatAttribute"),
           textures = u_get(source, "textures"), known = zxv_array();
  u_set(out, "id", u_get(source, "id"));
  for (int i = 0; i < u_count(colors); i++) {
    zx_value value = u_get(source, colors[i][0]);
    if (!u_is_null(value)) {
      zxv_method1(out, "set", zxv_call2(color, u_get(color, colors[i][1]), value));
    }
  }
  if (u_num(source, "shininess") > 0) {
    zxv_method1(
        out, "set",
        zxv_call2(number, u_get(number, "Shininess"), u_get(source, "shininess")));
  }
  if (u_num(source, "opacity") != 1) {
    zxv_method1(out, "set",
                zxv_call3(model_kind(MODEL_ATTRIBUTES "BlendingAttribute"),
                          zxv_number(MODEL_SRC_ALPHA),
                          zxv_number(MODEL_ONE_MINUS_SRC_ALPHA),
                          u_get(source, "opacity")));
  }
  for (int i = 0; !u_is_null(textures) && i < u_num(textures, "size"); i++) {
    model_convert_texture(self, out, u_at(u_get(textures, "items"), i), known,
                          provider);
  }
  zxv_method1(u_get(self, "materials"), "add", out);
}

/* Parts and materials are named by id, and the name has to match exactly. */
static zx_value model_named(zx_value list, zx_value id) {
  for (int i = 0; !u_is_null(id) && i < u_num(list, "size"); i++) {
    zx_value item = u_at(u_get(list, "items"), i);
    if (zxv_equal(id, u_get(item, "id"))) {
      return item;
    }
  }
  return zxv_null();
}

static zx_value model_convert_node(zx_value self, zx_value source, zx_value bones) {
  zx_value node = model_node_new(zxv_null(), zxv_array());
  static const char *const places[] = {"translation", "rotation", "scale"};
  u_set(node, "id", u_get(source, "id"));
  for (int i = 0; i < u_count(places); i++) {
    if (!u_is_null(u_get(source, places[i]))) {
      zxv_method1(u_get(node, places[i]), "set", u_get(source, places[i]));
    }
  }
  zx_value parts = u_get(source, "parts"), children = u_get(source, "children");
  for (int i = 0; !u_is_null(parts) && i < zxv_length(parts); i++) {
    zx_value part = u_at(parts, i),
             shape = model_named(u_get(self, "meshParts"), u_get(part, "meshPartId")),
             material =
                 model_named(u_get(self, "materials"), u_get(part, "materialId"));
    if (u_is_null(shape) || u_is_null(material)) {
      zxv_throw(zxv_record(
          "name", zxv_string("GdxRuntimeException"), "message",
          zxv_concat(zxv_string("Invalid node: "), zxv_to_string(u_get(node, "id")))));
    }
    zx_value made = node_part_new(zxv_null(), zxv_list(shape, material));
    zxv_method1(u_get(node, "parts"), "add", made);
    if (!u_is_null(u_get(part, "bones"))) {
      u_push(bones, zxv_list(made, u_get(part, "bones")));
    }
  }
  for (int i = 0; !u_is_null(children) && i < zxv_length(children); i++) {
    zxv_method1(node, "addChild", model_convert_node(self, u_at(children, i), bones));
  }
  return node;
}

/* A bone can be any node, so bones are looked up after all nodes exist. */
static void model_convert_bones(zx_value self, zx_value bones) {
  for (int i = 0; i < zxv_length(bones); i++) {
    zx_value from = u_at(u_at(bones, i), 1),
             map = zxv_call0(zxv_import("./collections.c", "ArrayMap"));
    u_set(u_at(u_at(bones, i), 0), "invBoneBindTransforms", map);
    for (int k = 0; k < u_num(from, "size"); k++) {
      zx_value node =
                   model_find(u_get(self, "nodes"), u_at(u_get(from, "keys"), k), 1, 0),
               place = zxv_call1(zxv_import("./math.c", "Matrix4"),
                                 u_at(u_get(from, "values"), k));
      zxv_method2(map, "put", node, zxv_method0(place, "inv"));
    }
  }
}

static zx_value model_convert_frames(zx_value frames, zx_value fallback, zx_value kind,
                                     zx_value animation) {
  if (u_is_null(frames)) {
    return frames;
  }
  zx_value out = model_list(16);
  zxv_method1(out, "ensureCapacity", u_get(frames, "size"));
  for (int i = 0; i < u_num(frames, "size"); i++) {
    zx_value frame = u_at(u_get(frames, "items"), i), value = u_get(frame, "value");
    if (u_num(frame, "keytime") > u_num(animation, "duration")) {
      u_set(animation, "duration", u_get(frame, "keytime"));
    }
    value = zxv_call1(kind, u_is_null(value) ? fallback : value);
    zxv_method1(out, "add",
                zxv_call2(model_kind(MODEL_GRAPHICS "g3d.model.NodeKeyframe"),
                          u_get(frame, "keytime"), value));
  }
  return out;
}

static void model_convert_animation(zx_value self, zx_value source) {
  static const char *tracks[][2] = {
      {"translation", "translation"}, {"rotation", "rotation"}, {"scaling", "scale"}};
  zx_value out = model_animation_new(zxv_null(), zxv_array()),
           list = u_get(source, "nodeAnimations"), made = u_get(out, "nodeAnimations");
  u_set(out, "id", u_get(source, "id"));
  for (int i = 0; i < u_num(list, "size"); i++) {
    zx_value from = u_at(u_get(list, "items"), i),
             node = model_find(u_get(self, "nodes"), u_get(from, "nodeId"), 1, 0);
    if (u_is_null(node)) {
      continue;
    }
    zx_value moves = zxv_call0(model_kind(MODEL_GRAPHICS "g3d.model.NodeAnimation"));
    int frames = 0;
    u_set(moves, "node", node);
    for (int t = 0; t < u_count(tracks); t++) {
      zx_value kind = t == 1 ? zxv_import("./math.c", "Quaternion")
                             : zxv_import("./vector3.c", "Vector3"),
               track = model_convert_frames(u_get(from, tracks[t][0]),
                                            u_get(node, tracks[t][1]), kind, out);
      u_set(moves, tracks[t][0], track);
      frames += u_is_null(track) ? 0 : (int)u_num(track, "size");
    }
    if (frames) {
      zxv_method1(made, "add", moves);
    }
  }
  if (u_num(made, "size") > 0) {
    zxv_method1(u_get(self, "animations"), "add", out);
  }
}

static void model_build(zx_value self, zx_value data, zx_value provider) {
  if (u_is_null(data)) {
    record_null();
  }
  static const char *const lists[] = {"meshes", "materials", "nodes", "animations"};
  zx_value bones = zxv_array();
  for (int kind = 0; kind < u_count(lists); kind++) {
    zx_value list = u_get(data, lists[kind]);
    for (int i = 0; i < u_num(list, "size"); i++) {
      zx_value item = u_at(u_get(list, "items"), i);
      if (kind == 0) {
        model_convert_mesh(self, item);
      } else if (kind == 1) {
        model_convert_material(self, item, provider);
      } else if (kind == 2) {
        zxv_method1(u_get(self, "nodes"), "add", model_convert_node(self, item, bones));
      } else {
        model_convert_animation(self, item);
      }
    }
    if (kind == 2) {
      model_convert_bones(self, bones);
    }
  }
  zxv_method0(self, "calculateTransforms");
}
#endif
