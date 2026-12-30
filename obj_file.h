#ifndef GDX_OBJ_FILE_H
#define GDX_OBJ_FILE_H
#include "model_json.h"

/* Wavefront .obj and .mtl files. Follows ObjLoader from libGDX 1.14.2 (Apache-2.0). */
static void obj_bounds(int index, int size) {
  char text[80];
  snprintf(text, sizeof text, "Index %d out of bounds for length %d", index, size);
  file_fail("ArrayIndexOutOfBoundsException", zxv_string(text), zxv_null());
}

static int obj_space(int c) {
  return c == ' ' || (c >= '\t' && c <= '\r');
}

/* The words of a line. An indented line starts with an empty word, and a line of
 * spaces has no words. */
static zx_value obj_words(zx_value line) {
  zx_value out = zxv_array();
  int n = zxv_length(line), start = 0, blank = 1;
  for (int i = 0; i <= n; i++) {
    int space = i < n && obj_space(zxv_char_code(line, i));
    blank = blank && (i == n || space);
    if (!space && i < n) {
      continue;
    }
    if (i > start || (i < n && !start)) {
      u_push(out, zxv_units(line, start, i - start));
    }
    while (i < n && obj_space(zxv_char_code(line, i))) {
      i++;
    }
    start = i;
    i -= i < n;
  }
  if (blank) {
    return n ? zxv_array() : zxv_list(line);
  }
  return out;
}

static zx_value obj_word(zx_value words, int i) {
  if (i >= zxv_length(words)) {
    obj_bounds(i, zxv_length(words));
  }
  return u_at(words, i);
}

static void obj_number_error(zx_value text) {
  file_fail("NumberFormatException",
            zxv_length(text) ? zxv_concat(zxv_string("For input string: \""),
                                          zxv_concat(text, zxv_string("\"")))
                             : zxv_string("empty String"),
            zxv_null());
}

static zx_value obj_real(zx_value words, int i) {
  zx_value text = obj_word(words, i);
  double value;
  if (!gdx_parse_real(text, 0, zxv_length(text), 1, &value)) {
    obj_number_error(text);
  }
  return zxv_number((float)value);
}

/* The parts of a corner such as 1/2/3, without the empty ones at its end. */
static zx_value obj_corner(zx_value text) {
  zx_value parts = zxv_method1(text, "split", zxv_string("/"));
  int n = zxv_length(parts);
  while (n && !zxv_length(u_at(parts, n - 1))) {
    n--;
  }
  return n || !zxv_length(text)
             ? zxv_method2(parts, "slice", zxv_number(0), zxv_number(n ? n : 1))
             : zxv_array();
}

static zx_value obj_index(zx_value text, int size) {
  int n = zxv_length(text), at = 0, digits = 0;
  if (!n) {
    return zxv_number(0);
  }
  int sign = zxv_char_code(text, 0);
  int64_t value = 0;
  for (at = sign == '-' || sign == '+'; at < n; at++, digits++) {
    int c = zxv_char_code(text, at) - '0';
    value = value * 10 + c;
    if (c < 0 || c > 9 || value > 2147483648LL - (sign != '-')) {
      obj_number_error(text);
    }
  }
  if (!digits) {
    obj_number_error(text);
  }
  value = sign == '-' ? -value : value;
  return zxv_number((int)(value < 0 ? size + value : value - 1));
}

static zx_value obj_group(zx_value groups, zx_value name) {
  for (int i = 0; i < zxv_length(groups); i++) {
    if (zxv_equal(u_get(u_at(groups, i), "name"), name)) {
      return u_at(groups, i);
    }
  }
  zx_value group = zxv_record("name", name, "material", zxv_string("default"), "faces",
                              zxv_array(), "count", zxv_number(0), "normals",
                              zxv_boolean(0), "uvs", zxv_boolean(0));
  u_push(groups, group);
  return group;
}

/* A face with more than three corners becomes a fan around its first corner. */
static void obj_face(zx_value self, zx_value group, zx_value words) {
  zx_value faces = u_get(group, "faces");
  int positions = zxv_length(u_get(self, "_places")),
      normals = zxv_length(u_get(self, "_normals")),
      uvs = zxv_length(u_get(self, "_uvs"));
  for (int i = 1; i < zxv_length(words) - 2; i++) {
    for (int k = 0; k < 3; k++) {
      zx_value parts = obj_corner(u_at(words, k ? i + k : 1));
      int n = zxv_length(parts);
      if (!n) {
        obj_bounds(0, 0);
      }
      u_push(faces, obj_index(u_at(parts, 0), positions));
      if (n > 2) {
        if (!k && i == 1) {
          u_set(group, "normals", zxv_boolean(1));
        }
        u_push(faces, obj_index(u_at(parts, 2), normals));
      }
      if (n > 1 && zxv_length(u_at(parts, 1))) {
        if (!k && i == 1) {
          u_set(group, "uvs", zxv_boolean(1));
        }
        u_push(faces, obj_index(u_at(parts, 1), uvs));
      }
    }
    u_number(group, "count", u_num(group, "count") + 1);
  }
}

/* What a material file says about one material; build makes it, and newmtl resets it.
 */
static zx_value mtl_plain(zx_value name) {
  zx_value white = u_get(zxv_import("./color.c", "Color"), "WHITE");
  return zxv_record("id", name, "ambient", zxv_null(), "diffuse", white, "specular",
                    white, "opacity", zxv_number(1), "shininess", zxv_number(0), "maps",
                    zxv_object());
}

static zx_value mtl_build(zx_value from) {
  static const struct {
    const char *key;
    int usage;
  } maps[] = {{"map_d", 9}, {"map_ka", 4}, {"map_kd", 2}, {"map_ks", 5}, {"map_ns", 6}};

  static const char *colors[] = {"ambient", "diffuse", "specular"};
  zx_value out = model_record("ModelMaterial"), all = zxv_null();
  u_set(out, "id", u_get(from, "id"));
  for (int i = 0; i < u_count(colors); i++) {
    zx_value color = u_get(from, colors[i]);
    if (!u_is_null(color)) {
      u_set(out, colors[i], zxv_call1(zxv_import("./color.c", "Color"), color));
    }
  }
  u_set(out, "opacity", u_get(from, "opacity"));
  u_set(out, "shininess", u_get(from, "shininess"));
  for (int i = 0; i < u_count(maps); i++) {
    zx_value name = u_get(u_get(from, "maps"), maps[i].key);
    if (u_is_undefined(name)) {
      continue;
    }
    zx_value texture = model_record("ModelTexture");
    u_number(texture, "usage", maps[i].usage);
    u_set(texture, "fileName", name);
    all = u_is_null(all) ? asset_list() : all;
    zxv_method1(all, "add", texture);
  }
  if (!u_is_null(all)) {
    u_set(out, "textures", all);
  }
  return out;
}

static zx_value mtl_color(zx_value words) {
  zx_value numbers =
      zxv_list(obj_real(words, 1), obj_real(words, 2), obj_real(words, 3));
  u_push(numbers, zxv_length(words) > 4 ? obj_real(words, 4) : zxv_number(1));
  return zxv_call(zxv_import("./color.c", "Color"), numbers);
}

static zx_value obj_name(zx_value words) {
  return zxv_method2(u_at(words, 1), "replaceAll", zxv_string("."), zxv_string("_"));
}

static void mtl_read(zx_value materials, zx_value file) {
  if (file_absent(file) || !zxv_truth(zxv_method0(file, "exists"))) {
    return;
  }
  zx_value reader = zxv_method1(file, "reader", zxv_number(4096)), line,
           now = mtl_plain(zxv_string("default"));
  while (!u_is_null(line = zxv_method0(reader, "readLine"))) {
    if (zxv_length(line) && zxv_char_code(line, 0) == '\t') {
      line = message_trim(line);
    }
    zx_value words = obj_words(line), first = obj_word(words, 0), key;
    if (!zxv_length(first) || zxv_char_code(first, 0) == '#') {
      continue;
    }
    key = zxv_method0(first, "toLowerCase");
    if (u_is(key, "newmtl")) {
      u_push(materials, mtl_build(now));
      now = mtl_plain(zxv_length(words) > 1 ? obj_name(words) : zxv_string("default"));
    } else if (u_is(key, "ka")) {
      u_set(now, "ambient", mtl_color(words));
    } else if (u_is(key, "kd")) {
      u_set(now, "diffuse", mtl_color(words));
    } else if (u_is(key, "ks")) {
      u_set(now, "specular", mtl_color(words));
    } else if (u_is(key, "tr") || u_is(key, "d")) {
      u_set(now, "opacity", obj_real(words, 1));
    } else if (u_is(key, "ns")) {
      u_set(now, "shininess", obj_real(words, 1));
    } else if (u_is(key, "map_d") || u_is(key, "map_ka") || u_is(key, "map_kd") ||
               u_is(key, "map_ks") || u_is(key, "map_ns")) {
      zx_value image =
          zxv_method1(zxv_method0(file, "parent"), "child", obj_word(words, 1));
      zxv_set(u_get(now, "maps"), key, zxv_method0(image, "path"));
    }
  }
  zxv_method0(reader, "close");
  u_push(materials, mtl_build(now));
}

static zx_value mtl_named(zx_value materials, zx_value name) {
  for (int i = 0; i < zxv_length(materials); i++) {
    if (zxv_equal(u_get(u_at(materials, i), "id"), name)) {
      return u_at(materials, i);
    }
  }
  zx_value out = model_record("ModelMaterial"),
           color = zxv_import("./color.c", "Color");
  u_set(out, "id", name);
  u_set(out, "diffuse", zxv_call1(color, u_get(color, "WHITE")));
  u_push(materials, out);
  return out;
}

/* Copies the numbers of the next corner; reports what a broken file asks for. */
static void obj_copy(zx_value out, int size, zx_value faces, int *at, zx_value from,
                     int count) {
  if (*at >= zxv_length(faces)) {
    char text[80];
    snprintf(text, sizeof text, "index can't be >= size: %d >= %d", *at,
             zxv_length(faces));
    file_fail("IndexOutOfBoundsException", zxv_string(text), zxv_null());
  }
  int index =
      (int)((uint32_t)(int)zxv_as_number(u_at(faces, (*at)++)) * (uint32_t)count);
  for (int i = 0; i < count; i++, index++) {
    if (index >= zxv_length(from)) {
      char text[80];
      snprintf(text, sizeof text, "index can't be >= size: %d >= %d", index,
               zxv_length(from));
      file_fail("IndexOutOfBoundsException", zxv_string(text), zxv_null());
    }
    if (index < 0) {
      obj_bounds(index, zxv_length(from));
    }
    if (zxv_length(out) >= size) {
      obj_bounds(size, size);
    }
    u_push(out, u_at(from, index));
  }
}

static void obj_model_group(zx_value self, zx_value model, zx_value group, int id,
                            zx_value materials) {
  zx_value faces = u_get(group, "faces"), vertices = zxv_array(), indices = zxv_array(),
           kind = zxv_import("./records.c", "VertexAttribute"), layout,
           vector = zxv_import("./vector3.c", "Vector3"), name = u_get(group, "name");
  int normals = zxv_truth(u_get(group, "normals")),
      uvs = zxv_truth(u_get(group, "uvs")), corners = (int)u_num(group, "count") * 3,
      at = 0, size = corners * (3 + (normals ? 3 : 0) + (uvs ? 2 : 0));
  while (at < zxv_length(faces)) {
    obj_copy(vertices, size, faces, &at, u_get(self, "_places"), 3);
    if (normals) {
      obj_copy(vertices, size, faces, &at, u_get(self, "_normals"), 3);
    }
    if (uvs) {
      obj_copy(vertices, size, faces, &at, u_get(self, "_uvs"), 2);
    }
  }
  while (zxv_length(vertices) < size) {
    u_push(vertices, zxv_number(0));
  }
  /* Too many corners for short indices are drawn without them. */
  for (int i = 0; corners < 32767 && i < corners; i++) {
    u_push(indices, zxv_number(i));
  }
  layout = zxv_list(zxv_method0(kind, "Position"));
  if (normals) {
    u_push(layout, zxv_method0(kind, "Normal"));
  }
  if (uvs) {
    u_push(layout, zxv_method1(kind, "TexCoords", zxv_number(0)));
  }
  zx_value names[3];
  const char *kinds[] = {"node", "mesh", "part"};
  for (int i = 0; i < 3; i++) {
    char text[32];
    snprintf(text, sizeof text, "%s%d", kinds[i], id);
    names[i] = u_is(name, "default") ? zxv_string(text) : name;
  }
  zx_value node = model_record("ModelNode"), use = model_record("ModelNodePart"),
           part = model_record("ModelMeshPart"), mesh = model_record("ModelMesh");
  u_set(node, "id", names[0]);
  u_set(node, "meshId", names[1]);
  u_set(node, "scale", zxv_call3(vector, zxv_number(1), zxv_number(1), zxv_number(1)));
  u_set(node, "translation", zxv_call0(vector));
  u_set(node, "rotation", zxv_call0(zxv_import("./math.c", "Quaternion")));
  u_set(use, "meshPartId", names[2]);
  u_set(use, "materialId", u_get(group, "material"));
  u_set(node, "parts", zxv_list(use));
  u_set(part, "id", names[2]);
  u_set(part, "indices", indices);
  u_number(part, "primitiveType", 4);
  u_set(mesh, "id", names[1]);
  u_set(mesh, "attributes", layout);
  u_set(mesh, "vertices", vertices);
  u_set(mesh, "parts", zxv_list(part));
  zxv_method1(u_get(model, "nodes"), "add", node);
  zxv_method1(u_get(model, "meshes"), "add", mesh);
  zxv_method1(u_get(model, "materials"), "add",
              mtl_named(materials, u_get(group, "material")));
}

static void obj_clear(zx_value self) {
  const char *lists[] = {"_places", "_normals", "_uvs", "_groups"};
  for (int i = 0; i < u_count(lists); i++) {
    u_set(self, lists[i], zxv_array());
  }
}

static void obj_line(zx_value self, zx_value words, zx_value *group, zx_value file,
                     zx_value materials, int flip) {
  zx_value first = u_at(words, 0);
  int n = zxv_length(words), size = zxv_length(first),
      c = zxv_char_code(zxv_method0(first, "toLowerCase"), 0),
      second = size > 1 ? zxv_char_code(first, 1) : 0;

  if (c == 'v') {
    if (size == 1 || second == 'n') {
      zx_value list = u_get(self, size == 1 ? "_places" : "_normals");
      for (int i = 1; i < 4; i++) {
        u_push(list, obj_real(words, i));
      }
    } else if (second == 't') {
      zx_value list = u_get(self, "_uvs");
      u_push(list, obj_real(words, 1));
      float v = zxv_as_number(obj_real(words, 2));
      u_push(list, zxv_number(flip ? 1 - v : v));
    }
  } else if (c == 'f') {
    obj_face(self, *group, words);
  } else if (c == 'o' || c == 'g') {
    *group = obj_group(u_get(self, "_groups"),
                       n > 1 ? u_at(words, 1) : zxv_string("default"));
  } else if (u_is(first, "mtllib")) {
    mtl_read(materials,
             zxv_method1(zxv_method0(file, "parent"), "child", obj_word(words, 1)));
  } else if (u_is(first, "usemtl")) {
    u_set(*group, "material", n == 1 ? zxv_string("default") : obj_name(words));
  }
}

static zx_value model_from_obj(zx_value self, zx_value file, int flip) {
  zx_value groups = u_get(self, "_groups"), materials = zxv_array(), line,
           plain = zxv_array(), group, reader;
  group = obj_group(plain, zxv_string("default"));
  u_push(groups, group);
  reader = zxv_method1(file, "reader", zxv_number(4096));
  while (!u_is_null(line = zxv_method0(reader, "readLine"))) {
    zx_value words = obj_words(line);
    if (!zxv_length(words)) {
      break;
    }
    zx_value first = u_at(words, 0);
    if (zxv_length(first) && zxv_char_code(first, 0) != '#') {
      obj_line(self, words, &group, file, materials, flip);
    }
  }
  zxv_method0(reader, "close");
  zx_value used = zxv_array(), model;
  for (int i = 0; i < zxv_length(groups); i++) {
    if (u_num(u_at(groups, i), "count") > 0) {
      u_push(used, u_at(groups, i));
    }
  }
  u_set(self, "_groups", used);
  if (!zxv_length(used)) {
    return zxv_null();
  }
  model = model_record("ModelData");
  for (int i = 0; i < zxv_length(used); i++) {
    obj_model_group(self, model, u_at(used, i), i + 1, materials);
  }
  obj_clear(self);
  return model;
}
#endif
