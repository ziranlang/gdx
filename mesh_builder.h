#ifndef GDX_MESH_BUILDER_H
#define GDX_MESH_BUILDER_H
#define BUILDER_PACKAGE "com.badlogic.gdx.graphics.g3d.utils."

/* The builder holds interleaved floats and signed shorts. Offsets in a
 * VertexAttribute are bytes, while all staging operations address floats. */
static void builder_error(const char *name, const char *message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", zxv_string(message)));
}

static zx_value builder_layout(zx_value context, zx_value args) {
  int mask = gdx_i32(u_at_number(args, 0));
  static const int factories[] = {0, 4, 3, 2, 1};
  zx_value attributes = zxv_array();
  for (int i = 0; i < 5; i++) {
    if (mask & (1 << i)) {
      u_push(attributes,
             vertex_static(zxv_number(factories[i]), zxv_list(zxv_number(0))));
    }
  }
  return vertex_layout_new(zxv_null(), attributes);
}

static void builder_clear(zx_value self) {
  zxv_method0(u_get(self, "vertices"), "clear");
  zxv_method0(u_get(self, "indices"), "clear");
  u_set(self, "partValue", zxv_null());
  u_set(self, "parts", zxv_array());
  u_number(self, "start", 0);
  u_number(self, "last", -1);
}

static void builder_defaults(zx_value self) {
  u_set(self, "tint", zxv_null());
  u_set(self, "uvRange", zxv_null());
  u_set(self, "enabled", zxv_boolean(0));
  zxv_method0(u_get(self, "positionMatrix"), "idt");
  zxv_method0(u_get(self, "normalMatrix"), "idt");
}

static void builder_begin(zx_value self, zx_value args) {
  if (!u_is_null(u_get(self, "layout"))) {
    builder_error("RuntimeException", "Call end() first");
  }
  zx_value layout = u_at(args, 0);
  if (zxv_is_number(layout)) {
    layout = builder_layout(zxv_null(), args);
  }
  if (u_is_null(layout)) {
    record_null();
  }
  u_set(self, "layout", layout);
  builder_clear(self);
  int stride = (int)u_num(layout, "vertexSize") / 4;
  u_number(self, "stride", stride);
  zx_value scratch = zxv_array();
  gdx_extend(scratch, stride, zxv_number(0));
  u_set(self, "scratch", scratch);
  static const int usages[] = {1, 8, 2, 4, 16, 128, 256};
  static const char *const keys[] = {"pos", "nor",     "col",     "packed",
                                     "uv",  "tangent", "binormal"};
  for (int i = 0; i < u_count(usages); i++) {
    zx_value a = zxv_method1(layout, "findByUsage", zxv_number(usages[i]));
    if (i == 0 && u_is_null(a)) {
      builder_error("GdxRuntimeException",
                    "Cannot build mesh without position attribute");
    }
    u_number(self, keys[i], u_is_null(a) ? -1 : (int)u_num(a, "offset") / 4);
    if (i == 0 || i == 2) {
      u_number(self, i == 0 ? "posSize" : "colSize",
               u_is_null(a) ? 0 : u_num(a, "numComponents"));
    }
  }
  builder_defaults(self);
  u_number(self, "primitive", zxv_length(args) > 1 ? u_int(args, 1) : -1);
  zxv_method0(u_get(self, "bounds"), "inf");
}

static void builder_end_part(zx_value self) {
  zx_value old = u_get(self, "partValue"), bounds = u_get(self, "bounds");
  if (!u_is_null(old)) {
    mesh_part_bounds(old, bounds);
    u_set(self, "partValue", zxv_null());
    zxv_method0(bounds, "inf");
    int count = u_num(u_get(self, "indices"), "size");
    u_set(old, "offset", u_get(self, "start"));
    u_number(old, "size", count - u_num(self, "start"));
    u_number(self, "start", count);
  }
}

static void builder_match_layout(zx_value self, zx_value mesh, int finish) {
  zx_value layout = u_get(self, "layout");
  if (u_is_null(layout)) {
    builder_error("GdxRuntimeException", "Call begin() first");
  }
  if (u_is_null(mesh)) {
    record_null();
  }
  if (!zxv_truth(
          zxv_method1(layout, "equals", zxv_method0(mesh, "getVertexAttributes")))) {
    builder_error("GdxRuntimeException", finish ? "Mesh attributes don't match"
                                                : "Vertex attributes do not match");
  }
}

static void builder_capacity(zx_value capacity, zx_value size, int stride) {
  if (zxv_as_number(capacity) * (stride ? stride : 1) >= zxv_as_number(size)) {
    return;
  }
  zx_value text = zxv_string(stride ? "Mesh can't hold enough vertices: "
                                    : "Mesh can't hold enough indices: ");
  text = zxv_concat(text, zxv_to_string(capacity));
  if (stride) {
    text = zxv_concat(text, zxv_string(" * "));
    text = zxv_concat(text, zxv_to_string(zxv_number(stride)));
  }
  text = zxv_concat(zxv_concat(text, zxv_string(" < ")), zxv_to_string(size));
  zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message", text));
}

static zx_value builder_end(zx_value self, zx_value args) {
  builder_end_part(self);
  zx_value mesh = u_at(args, 0);
  if (u_is_undefined(mesh) && !u_is_null(u_get(self, "layout"))) {
    /* Without a target the builder makes a static mesh of the size that it needs. */
    int size = (int)u_num(u_get(self, "vertices"), "size") / (int)u_num(self, "stride");
    mesh = gdx_invoke(self, "_mesh",
                      zxv_list(zxv_boolean(1), zxv_number(size > 65536 ? 65536 : size),
                               u_get(u_get(self, "indices"), "size"),
                               u_get(self, "layout")));
  }
  builder_match_layout(self, mesh, 1);
  zx_value vertices = u_get(self, "vertices"), indices = u_get(self, "indices"),
           parts = u_get(self, "parts");
  builder_capacity(zxv_method0(mesh, "getMaxVertices"), u_get(vertices, "size"),
                   u_num(self, "stride"));
  builder_capacity(zxv_method0(mesh, "getMaxIndices"), u_get(indices, "size"), 0);
  zxv_method3(mesh, "setVertices", u_get(vertices, "items"), zxv_number(0),
              u_get(vertices, "size"));
  zxv_method3(mesh, "setIndices", u_get(indices, "items"), zxv_number(0),
              u_get(indices, "size"));
  for (int i = 0; i < zxv_length(parts); i++) {
    u_set(u_at(parts, i), "mesh", mesh);
  }
  u_set(self, "parts", zxv_array());
  u_set(self, "layout", zxv_null());
  zxv_method0(vertices, "clear");
  zxv_method0(indices, "clear");
  return mesh;
}

static zx_value builder_part(zx_value self, zx_value args) {
  if (u_is_null(u_get(self, "layout"))) {
    builder_error("RuntimeException", "Call begin() first");
  }
  builder_end_part(self);
  zx_value part =
      zxv_length(args) == 3 ? u_at(args, 2) : mesh_part_new(zxv_null(), zxv_array());
  if (u_is_null(part)) {
    record_null();
  }
  u_set(self, "partValue", part);
  u_push(u_get(self, "parts"), part);
  u_set(part, "id", u_at(args, 0));
  u_set(part, "primitiveType", u_at(args, 1));
  u_set(self, "primitive", u_at(args, 1));
  builder_defaults(self);
  return part;
}

static void builder_copy(zx_value self, zx_value args, int indices) {
  if (u_is_null(u_get(self, "layout"))) {
    builder_error("GdxRuntimeException", "Must be called in between #begin and #end");
  }
  zx_value data = u_get(self, indices ? "indices" : "vertices"), out = u_at(args, 0),
           items = u_get(data, "items");
  int offset = u_int(args, 1), size = u_num(data, "size");
  if (u_is_null(out)) {
    record_null();
  }
  if (offset < 0 || offset > zxv_length(out) - size) {
    builder_error("GdxRuntimeException", "Array too small or offset out of range");
  }
  for (int i = 0; i < size; i++) {
    zxv_set(out, zxv_number(offset + i), u_at(items, i));
  }
}

static void builder_reserve(zx_value self, int op, zx_value args) {
  int primitive = u_num(self, "primitive"), stride = u_num(self, "stride"),
      n = u_int(args, 0);
  int count = zxv_length(args) == 2 ? u_int(args, 1) : n;
  if (op == 0 || op == 2 || op == 5 || op == 6) {
    int factor = zxv_length(args) == 1 ? (op == 5 ? 3 : op == 6 ? 4 : 1) : 1;
    zxv_method1(u_get(self, "vertices"), "ensureCapacity",
                zxv_number(gdx_i32((double)n * factor * stride)));
  }
  if (op == 0) {
    return;
  }
  int width = 1;
  if (op == 3 || op == 5) {
    if (primitive != 0 && primitive != 1 && primitive != 4) {
      builder_error("GdxRuntimeException", "Incorrect primtive type");
    }
    width = primitive == 1 ? 6 : 3;
  } else if (op == 4 || op == 6) {
    width = primitive == 0 ? 4 : primitive == 1 ? 8 : 6;
  }
  zxv_method1(u_get(self, "indices"), "ensureCapacity",
              zxv_number(gdx_i32((double)count * width)));
}

static void builder_settings(zx_value self, int op, zx_value args) {
  zx_value first = u_at(args, 0);
  if (op == 0) {
    zx_value color = u_is_null(first) ? zxv_null() : record_color(args);
    if (zxv_length(args) == 4 &&
        zxv_truth(zxv_method1(color, "equals",
                              u_get(zxv_import("./color.c", "Color"), "WHITE")))) {
      color = zxv_null();
    }
    u_set(self, "tint", color);
  } else if (op == 1) {
    zx_value range = zxv_null();
    if (!u_is_null(first)) {
      static const char *const methods[] = {"getU", "getV", "getU2", "getV2"};
      float uv[4];
      int changed = 0;
      for (int i = 0; i < 4; i++) {
        uv[i] = zxv_length(args) == 4
                    ? u_at_number(args, i)
                    : zxv_as_number(zxv_call_receiver(u_get(first, methods[i]), first,
                                                      zxv_array()));
        if (fabs(uv[i] - (i / 2)) > 0.000001f) {
          changed = 1;
        }
      }
      if (changed) {
        range = zxv_list(zxv_number(uv[0]), zxv_number(uv[1]),
                         zxv_number(uv[2] - uv[0]), zxv_number(uv[3] - uv[1]));
      }
    }
    u_set(self, "uvRange", range);
  } else if (op == 2) {
    zx_value pos = u_get(self, "positionMatrix"), normal = u_get(self, "normalMatrix");
    u_set(self, "enabled", zxv_boolean(!u_is_null(first)));
    if (u_is_null(first)) {
      zxv_method0(pos, "idt");
      zxv_method0(normal, "idt");
    } else {
      zxv_method1(pos, "set", first);
      zxv_method1(normal, "set", first);
      zxv_method0(normal, "inv");
      zxv_method0(normal, "transpose");
    }
  } else {
    u_set(self, "enabled", first);
  }
}

static zx_value builder_point(zx_value values, int start, int length) {
  return zxv_call3(zxv_import("./vector3.c", "Vector3"), u_at(values, start),
                   length > 1 ? u_at(values, start + 1) : zxv_number(0),
                   length > 2 ? u_at(values, start + 2) : zxv_number(0));
}

static void builder_vector(zx_value dest, int offset, int size, zx_value vector) {
  if (size > 0) {
    zxv_set(dest, zxv_number(offset), u_get(vector, "x"));
  }
  if (size > 1) {
    zxv_set(dest, zxv_number(offset + 1), u_get(vector, "y"));
  }
  if (size > 2) {
    zxv_set(dest, zxv_number(offset + 2), u_get(vector, "z"));
  }
}

static int builder_append(zx_value self, zx_value source, int offset) {
  int stride = u_num(self, "stride"), pos = u_num(self, "pos"),
      size = u_num(self, "posSize");
  if (stride <= 0 || offset < 0 || offset > zxv_length(source) - stride) {
    builder_error("ArrayIndexOutOfBoundsException", "Invalid vertex range");
  }
  zx_value data = u_get(self, "vertices"), items = u_get(data, "items");
  int base = u_num(data, "size"), index = u_num(self, "last") + 1;
  if (base + stride > zxv_length(items)) {
    items = zxv_method1(data, "ensureCapacity", zxv_number(stride));
  }
  for (int i = 0; i < stride; i++) {
    zx_value value = u_at(source, offset + i);
    float number = zxv_value_type(value) == ZXV_NUMBER ? zxv_as_number(value)
                                                       : u_value_number(value);
    zxv_set(items, zxv_number(base + i), zxv_number(number));
  }
  u_number(data, "size", base + stride);
  u_number(self, "last", index);
  if (zxv_truth(u_get(self, "enabled"))) {
    zx_value point = builder_point(items, base + pos, size);
    zxv_method1(point, "mul", u_get(self, "positionMatrix"));
    builder_vector(items, base + pos, size, point);
    static const char *const keys[] = {"nor", "tangent", "binormal"};
    for (int i = 0; i < 3; i++) {
      int at = u_num(self, keys[i]);
      if (at < 0) {
        continue;
      }
      zx_value normal = builder_point(items, base + at, 3);
      zxv_method1(normal, "mul", u_get(self, "normalMatrix"));
      zxv_method0(normal, "nor");
      builder_vector(items, base + at, 3, normal);
    }
  }
  zxv_method3(u_get(self, "bounds"), "ext", u_at(items, base + pos),
              size > 1 ? u_at(items, base + pos + 1) : zxv_number(0),
              size > 2 ? u_at(items, base + pos + 2) : zxv_number(0));
  zx_value tint = u_get(self, "tint"), range = u_get(self, "uvRange");
  int col = u_num(self, "col"), packed = u_num(self, "packed"), uv = u_num(self, "uv");
  if (!u_is_null(tint) && col >= 0) {
    static const char *const fields[] = {"r", "g", "b", "a"};
    for (int i = 0; i < (u_num(self, "colSize") > 3 ? 4 : 3); i++) {
      int at = base + col + i;
      zxv_set(
          items, zxv_number(at),
          zxv_number((float)u_at_number(items, at) * (float)u_num(tint, fields[i])));
    }
  } else if (!u_is_null(tint) && packed >= 0) {
    uint32_t bits = gdx_float_bits(u_at_number(items, base + packed));
    bits |= (uint32_t)((bits >> 24) * (255.0f / 254.0f)) << 24;
    zx_value color = record_color(zxv_array());
    zxv_method2(zxv_import("./color.c", "Color"), "abgr8888ToColor", color,
                zxv_number(gdx_i32(bits)));
    zxv_method1(color, "mul", tint);
    zxv_set(items, zxv_number(base + packed), zxv_method0(color, "toFloatBits"));
  }
  if (uv >= 0 && !u_is_null(range)) {
    for (int i = 0; i < 2; i++) {
      int at = base + uv + i;
      float value = (float)u_at_number(range, i) +
                    (float)u_at_number(range, i + 2) * (float)u_at_number(items, at);
      zxv_set(items, zxv_number(at), zxv_number(value));
    }
  }
  return index;
}

static int builder_vertex(zx_value self, zx_value pos, zx_value nor, zx_value color,
                          zx_value uv) {
  if (u_num(self, "last") >= 65535) {
    builder_error("GdxRuntimeException", "Too many vertices used");
  }
  if (u_is_null(pos)) {
    record_null();
  }
  zx_value v = u_get(self, "scratch");
  builder_vector(v, u_num(self, "pos"), u_num(self, "posSize"), pos);
  int normal = u_num(self, "nor"), col = u_num(self, "col"),
      packed = u_num(self, "packed"), tex = u_num(self, "uv");
  if (normal >= 0) {
    if (u_is_null(nor)) {
      nor = model_vec3();
      zxv_method1(nor, "set", pos);
      zxv_method0(nor, "nor");
    }
    builder_vector(v, normal, 3, nor);
  }
  if (col >= 0 || packed > 0) {
    if (u_is_null(color)) {
      color = u_get(zxv_import("./color.c", "Color"), "WHITE");
    }
    if (col >= 0) {
      zxv_set(v, zxv_number(col), u_get(color, "r"));
      zxv_set(v, zxv_number(col + 1), u_get(color, "g"));
      zxv_set(v, zxv_number(col + 2), u_get(color, "b"));
      if (u_num(self, "colSize") > 3) {
        zxv_set(v, zxv_number(col + 3), u_get(color, "a"));
      }
    } else {
      zxv_set(v, zxv_number(packed), zxv_method0(color, "toFloatBits"));
    }
  }
  if (tex >= 0 && !u_is_null(uv)) {
    builder_vector(v, tex, 2, uv);
  }
  return builder_append(self, v, 0);
}

static int builder_info(zx_value self, zx_value info) {
  if (u_is_null(info)) {
    record_null();
  }
  return builder_vertex(
      self,
      zxv_truth(u_get(info, "hasPosition")) ? u_get(info, "position") : zxv_null(),
      zxv_truth(u_get(info, "hasNormal")) ? u_get(info, "normal") : zxv_null(),
      zxv_truth(u_get(info, "hasColor")) ? u_get(info, "color") : zxv_null(),
      zxv_truth(u_get(info, "hasUV")) ? u_get(info, "uv") : zxv_null());
}

static zx_value builder_vertices(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0);
  int stride = u_num(self, "stride"), last = u_num(self, "last");
  if (stride <= 0) {
    record_null();
  }
  if (zxv_is_array(first) || zxv_is_number(first)) {
    zx_value values = zxv_is_array(first) ? first : args;
    for (int i = 0; i <= zxv_length(values) - stride; i += stride) {
      last = builder_append(self, values, i);
    }
  } else if (zxv_length(args) == 1) {
    last = builder_info(self, first);
  } else {
    last = builder_vertex(self, first, u_at(args, 1), u_at(args, 2), u_at(args, 3));
  }
  return zxv_number((int16_t)last);
}

static void builder_index(zx_value self, int value) {
  zx_value data = u_get(self, "indices"), items = u_get(data, "items"),
           number = zxv_number((int16_t)value);
  double size = zxv_as_number(u_get(data, "size"));
  if (size < zxv_length(items)) {
    zxv_set(items, zxv_number(size), number);
    u_number(data, "size", size + 1);
  } else {
    zxv_method1(data, "add", number);
  }
}

/* Whole-array appends preserve unused vertices. Ranged appends compact the
 * referenced vertices in order of first use, with unsigned short addresses. */
static void builder_add_mesh(zx_value self, zx_value args) {
  zx_value values = u_at(args, 0), indices = u_at(args, 1);
  int stride = u_num(self, "stride");
  if (stride <= 0) {
    builder_error("ArithmeticException", "/ by zero");
  }
  if (zxv_length(args) == 1 || zxv_length(args) == 3) {
    if (u_is_null(values)) {
      record_null();
    }
    int part = zxv_truth(u_get(values, "__meshPart"));
    if (part && u_num(values, "primitiveType") != u_num(self, "primitive")) {
      builder_error("GdxRuntimeException", "Primitive type doesn't match");
    }
    zx_value mesh = part ? u_get(values, "mesh") : values;
    builder_match_layout(self, mesh, 0);
    int total = zxv_as_number(zxv_method0(mesh, "getNumIndices"));
    int start =
        part ? u_num(values, "offset") : (zxv_length(args) == 3 ? u_int(args, 1) : 0);
    int count =
        part ? u_num(values, "size") : (zxv_length(args) == 3 ? u_int(args, 2) : total);
    if (count <= 0) {
      return;
    }
    if (start < 0 || count > total - start) {
      builder_error("IllegalArgumentException", "Invalid index range");
    }
    zx_value source = u_get(u_get(mesh, "_vertices"), "_view"),
             order = u_get(u_get(mesh, "_indices"), "_view");
    values = zxv_array();
    indices = zxv_array();
    for (int i = 0; i < nio_limit(source); i++) {
      u_push(values, nio_load(source, i));
    }
    for (int i = 0; i < total; i++) {
      u_push(indices, nio_load(order, i));
    }
    args = zxv_list(values, indices, zxv_number(start), zxv_number(count));
  }
  if (u_is_null(values) || u_is_null(indices)) {
    record_null();
  }
  if (zxv_length(args) == 2) {
    int start = u_num(self, "last") + 1;
    for (int i = 0; i < zxv_length(values); i += stride) {
      builder_append(self, values, i);
    }
    for (int i = 0; i < zxv_length(indices); i++) {
      builder_index(self, start + (u_int(indices, i) & 65535));
    }
    return;
  }
  zx_value mapped = zxv_object();
  int start = u_int(args, 2), count = u_int(args, 3);
  for (int i = 0; i < count; i++) {
    if (start < 0 || start + i >= zxv_length(indices)) {
      builder_error("ArrayIndexOutOfBoundsException", "Invalid index range");
    }
    int source = u_int(indices, start + i) & 65535;
    zx_value key = zxv_to_string(zxv_number(source)), dest = zxv_get(mapped, key);
    if (u_is_undefined(dest)) {
      dest = zxv_number(builder_append(self, values, source * stride));
      zxv_set(mapped, key, dest);
    }
    builder_index(self, zxv_as_number(dest));
  }
}

static void builder_primitive(zx_value self, zx_value args, int corners) {
  int primitive = u_num(self, "primitive"), count = zxv_length(args), ids[4];
  int numbers = zxv_is_number(u_at(args, 0));
  for (int i = 0; i < corners; i++) {
    if (numbers && count == corners) {
      ids[i] = u_int(args, i);
      continue;
    }
    if (!numbers && count == corners &&
        !u_is_undefined(u_get(u_at(args, i), "hasPosition"))) {
      ids[i] = builder_info(self, u_at(args, i));
      continue;
    }
    int colored = count == 2 * corners;
    zx_value pos =
        numbers ? builder_point(args, i * 3, 3) : u_at(args, colored ? 2 * i : i);
    zx_value color = colored ? u_at(args, 2 * i + 1) : zxv_null(), nor = zxv_null(),
             uv = zxv_null();
    if (corners == 4) {
      nor = numbers ? builder_point(args, 12, 3) : u_at(args, 4);
      uv = zxv_record("x", zxv_number(i == 1 || i == 2), "y", zxv_number(i < 2));
    }
    ids[i] = builder_vertex(self, pos, nor, color, uv);
  }
  if ((corners == 2 && primitive != 1) ||
      (primitive != 0 && primitive != 1 && primitive != 4)) {
    builder_error("GdxRuntimeException", "Incorrect primitive type");
  }
  if (primitive == 1 && corners > 2) {
    for (int i = 0; i < corners; i++) {
      builder_index(self, ids[i]);
      builder_index(self, ids[(i + 1) % corners]);
    }
  } else if (primitive == 4 && corners == 4) {
    static const int order[] = {0, 1, 2, 2, 3, 0};
    for (int i = 0; i < 6; i++) {
      builder_index(self, ids[order[i]]);
    }
  } else {
    for (int i = 0; i < corners; i++) {
      builder_index(self, ids[i]);
    }
  }
}

static zx_value builder_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  switch (op) {
  case 0:
    builder_begin(self, args);
    break;
  case 1:
    builder_clear(self);
    break;
  case 2:
    return builder_part(self, args);
  case 3:
    return u_get(self, "layout");
  case 4:
    return u_get(self, "partValue");
  case 5:
    return u_get(self, "primitive");
  case 6:
    return u_get(self, "stride");
  case 7:
    if (!u_num(self, "stride")) {
      builder_error("ArithmeticException", "/ by zero");
    }
    return zxv_number((int)u_num(u_get(self, "vertices"), "size") /
                      (int)u_num(self, "stride"));
  case 8:
    return u_get(u_get(self, "indices"), "size");
  case 9:
    return u_get(self, "last");
  case 10:
  case 11:
    builder_copy(self, args, op == 11);
    break;
  case 12:
    return zxv_method1(u_at(args, 0), "set", u_get(self, "positionMatrix"));
  case 13:
    return u_get(self, "enabled");
  case 14:
    return builder_vertices(self, args);
  case 15:
    for (int i = 0; i < zxv_length(args); i++) {
      builder_index(self, u_int(args, i));
    }
    break;
  case 16:
    builder_add_mesh(self, args);
    break;
  case 17:
  case 18:
  case 19:
    builder_primitive(self, args, op - 15);
    break;
  case 20:
  case 21:
  case 22:
  case 23:
    builder_settings(self, op - 20, args);
    break;
  default:
    builder_reserve(self, op - 24, args);
    break;
  }
  return zxv_undefined();
}

#include "mesh_shapes.h"

static zx_value builder_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("_mesh", context);
  u_set(self, "layout", zxv_null());
  u_number(self, "primitive", 0);
  u_number(self, "stride", 0);
  u_set(self, "vertices", zxv_call0(zxv_import("./arrays.c", "FloatArray")));
  u_set(self, "indices", zxv_call0(zxv_import("./arrays.c", "ShortArray")));
  u_set(self, "positionMatrix", model_matrix());
  u_set(self, "normalMatrix", zxv_call0(zxv_import("./math.c", "Matrix3")));
  u_set(self, "bounds", zxv_call0(zxv_import("./vector3.c", "BoundingBox")));
  builder_clear(self);
  builder_defaults(self);

  zx_value shared;
  if (gdx_class(self, "builder", 0, &shared)) {
    static const char *const methods[] = {"begin",
                                          "clear",
                                          "part",
                                          "getAttributes",
                                          "getMeshPart",
                                          "getPrimitiveType",
                                          "getFloatsPerVertex",
                                          "getNumVertices",
                                          "getNumIndices",
                                          "lastIndex",
                                          "getVertices",
                                          "getIndices",
                                          "getVertexTransform",
                                          "isVertexTransformationEnabled",
                                          "vertex",
                                          "index",
                                          "addMesh",
                                          "line",
                                          "triangle",
                                          "rect",
                                          "setColor",
                                          "setUVRange",
                                          "setVertexTransform",
                                          "setVertexTransformationEnabled",
                                          "ensureVertices",
                                          "ensureIndices",
                                          "ensureCapacity",
                                          "ensureTriangleIndices",
                                          "ensureRectangleIndices",
                                          "ensureTriangles",
                                          "ensureRectangles"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], builder_method, i, 0);
    }
    gdx_share_self(shared, "end", builder_end);
    gdx_share(shared, "patch", shape_build, SHAPE_PATCH, 0);
    gdx_share(shared, "box", shape_build, SHAPE_BOX, 0);
    gdx_share(shared, "sphere", shape_build, SHAPE_SPHERE, 0);
    gdx_share(shared, "circle", shape_build, SHAPE_ELLIPSE, 0);
    gdx_share(shared, "ellipse", shape_build, SHAPE_ELLIPSE, 0);
    gdx_share(shared, "cylinder", shape_build, SHAPE_CYLINDER, 0);
    gdx_share(shared, "cone", shape_build, SHAPE_CONE, 0);
    gdx_share(shared, "arrow", shape_build, SHAPE_ARROW, 0);
    gdx_share(shared, "capsule", shape_build, SHAPE_CAPSULE, 0);
    gdx_identify(shared, BUILDER_PACKAGE "MeshPartBuilder");
    gdx_identify(shared, BUILDER_PACKAGE "MeshBuilder");
  }

  return self;
}

static zx_value builder_class(zx_value mesh) {
  zx_value type = zxv_bind(builder_new, mesh),
           constants = zxv_import("./contracts.c", "MeshBuilder");
  u_set(type, "MAX_VERTICES", u_get(constants, "MAX_VERTICES"));
  u_set(type, "MAX_INDEX", u_get(constants, "MAX_INDEX"));
  u_set(type, "createAttributes", zxv_bind(builder_layout, zxv_undefined()));
  return gdx_register(type, BUILDER_PACKAGE "MeshBuilder", GDX_DEFAULT_CTOR,
                      BUILDER_PACKAGE "MeshPartBuilder");
}
#endif
