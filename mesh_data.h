#ifndef GDX_MESH_DATA_H
#define GDX_MESH_DATA_H
#define GDX_MESH_NAME "com.badlogic.gdx.graphics.Mesh"

/* A VertexArray has a fixed capacity, with separate limits for committed
 * floats and indices. Updates preserve the limit established by set. */
static void mesh_data_write(zx_value self, zx_value args, int index, int update) {
  int dst = update ? u_int(args, 0) : 0, at = update ? 1 : 0;
  zx_value values = u_at(args, at);
  int ranged = zxv_length(args) > at + 1, start = ranged ? u_int(args, at + 1) : 0;
  int count = ranged ? u_int(args, at + 2) : zxv_length(values);
  int capacity = index ? u_num(self, "indexCapacity") : u_num(self, "floatCapacity");
  if (start < 0 || count < 0 || count > (int)zxv_length(values) - start || dst < 0 ||
      dst > capacity - count) {
    builder_error("IndexOutOfBoundsException", "Invalid mesh data range");
  }
  zx_value data = u_get(self, index ? "indices" : "vertices");
  for (int i = 0; i < count; i++) {
    double v = u_at_number(values, start + i);
    zxv_set(data, zxv_number(dst + i),
            zxv_number(index ? (double)(int16_t)gdx_i32(v) : (double)(float)v));
  }
  if (!update) {
    u_number(self, index ? "indexCount" : "floatCount", count);
  }
}

static zx_value mesh_data_read(zx_value self, zx_value args, int index) {
  int n = zxv_length(args), at = index ? (n >= 3 ? n - 2 : 0) : (n >= 3 ? 2 : n - 1);
  zx_value target = u_at(args, at), data = u_get(self, index ? "indices" : "vertices");
  int from = at ? u_int(args, 0) : 0, count = at == 2 ? u_int(args, 1) : -1;
  int offset = n > at + 1 ? u_int(args, at + 1) : 0,
      room = (int)zxv_length(target) - offset;
  int limit = u_num(self, index ? "indexCount" : "floatCount");
  if (index) {
    if (count < 0) {
      count = limit - from;
    }
    if (from < 0 || from >= limit || count > limit - from) {
      builder_error("IllegalArgumentException", "Invalid index range");
    }
  } else {
    int stride = u_num(self, "stride");
    limit -= limit % stride;
    if (count == -1) {
      count = limit - from < room ? limit - from : room;
    }
    if (from < 0 || count <= 0 || count > limit - from || offset < 0 || room <= 0) {
      builder_error("IndexOutOfBoundsException", "Invalid vertex range");
    }
  }
  if (offset < 0 || count > room) {
    builder_error("IllegalArgumentException", "Insufficient target capacity");
  }
  for (int i = 0; i < count; i++) {
    zxv_set(target, zxv_number(offset + i), u_at(data, from + i));
  }
  return index ? zxv_undefined() : target;
}

static int mesh_data_count(zx_value self) {
  return (int)u_num(self, "floatCount") / (int)u_num(self, "stride");
}

static zx_value mesh_data_attr(zx_value self, int usage) {
  return zxv_method1(u_get(self, "layout"), "findByUsage", zxv_number(usage));
}

static void mesh_data_point(zx_value data, int pos, int dimensions, zx_value point,
                            zx_value matrix) {
  if (pos < 0 || pos + dimensions > zxv_length(data)) {
    builder_error("IndexOutOfBoundsException", "Invalid vertex index");
  }
  zxv_method3(point, "set", u_at(data, pos),
              dimensions > 1 ? u_at(data, pos + 1) : zxv_number(0),
              dimensions > 2 ? u_at(data, pos + 2) : zxv_number(0));
  if (!u_is_null(matrix)) {
    zxv_method1(point, "mul", matrix);
  }
}

static void mesh_data_transform(zx_value matrix, zx_value data, int stride, int offset,
                                int dim, int start, int count, int uv) {
  if (stride < 1 || offset < 0 || dim < 1 || dim > 3 || offset > stride - dim ||
      start < 0 || count < 1 || count > (int)zxv_length(data) / stride - start) {
    builder_error("IndexOutOfBoundsException", "Invalid mesh transform range");
  }
  zx_value point = uv ? zxv_call0(zxv_import("./gdx.c", "Vector2")) : model_vec3();
  for (int i = start; i < start + count; i++) {
    int pos = i * stride + offset;
    if (uv) {
      zxv_method2(point, "set", u_at(data, pos), u_at(data, pos + 1));
      zxv_method1(point, "mul", matrix);
    } else {
      mesh_data_point(data, pos, dim, point, matrix);
    }
    zxv_set(data, zxv_number(pos), u_get(point, "x"));
    if (dim > 1) {
      zxv_set(data, zxv_number(pos + 1), u_get(point, "y"));
    }
    if (dim > 2) {
      zxv_set(data, zxv_number(pos + 2), u_get(point, "z"));
    }
  }
}

static zx_value mesh_data_static(zx_value context, zx_value args) {
  int uv = zxv_truth(context), at = uv ? 4 : 5;
  mesh_data_transform(u_at(args, 0), u_at(args, 1), u_int(args, 2), u_int(args, 3),
                      uv ? 2 : u_int(args, 4), u_int(args, at), u_int(args, at + 1),
                      uv);
  return zxv_undefined();
}

static zx_value mesh_data_bounds(zx_value self, zx_value args, int op) {
  int radius = op >= 2, n = zxv_length(args), indices = u_num(self, "indexCount"),
      stride = u_num(self, "stride");
  int ranged = radius ? 0 : n > 1, first = 0, count = mesh_data_count(self);
  zx_value out = zxv_null(), matrix = zxv_null(), point = model_vec3(),
           center = zxv_null();
  if (radius) {
    int xyz = zxv_is_number(u_at(args, 0)), at = xyz ? 3 : 1;
    center = xyz ? model_vec3() : u_at(args, 0);
    if (xyz) {
      zxv_method3(center, "set", u_at(args, 0), u_at(args, 1), u_at(args, 2));
    }
    ranged = 1;
    first = n > at ? u_int(args, at) : 0;
    count = n > at ? u_int(args, at + 1) : indices;
    if (n > at + 2) {
      matrix = u_at(args, at + 2);
    }
  } else {
    out = n ? u_at(args, 0) : zxv_call0(zxv_import("./vector3.c", "BoundingBox"));
    if (!ranged && !count) {
      builder_error("GdxRuntimeException", "No vertices defined");
    }
    if (!op) {
      zxv_method0(out, "inf");
    }
    if (ranged) {
      first = u_int(args, 1);
      count = u_int(args, 2);
      if (n > 3) {
        matrix = u_at(args, 3);
      }
    }
  }
  int limit = radius || (ranged && indices) ? indices : mesh_data_count(self);
  if (first < 0 || count < 1 || count > limit - first) {
    builder_error("GdxRuntimeException",
                  radius ? "Not enough indices" : "Invalid vertex range");
  }
  zx_value attr = mesh_data_attr(self, 1);
  if (u_is_null(attr)) {
    record_null();
  }
  int offset = (int)u_num(attr, "offset") / 4, dim = u_num(attr, "numComponents");
  zx_value data = u_get(self, "vertices"), order = u_get(self, "indices");
  float maximum = 0;
  for (int i = first; i < first + count; i++) {
    int vertex = ranged && indices ? (u_int(order, i) & 65535) : i;
    if (vertex >= mesh_data_count(self)) {
      builder_error("IndexOutOfBoundsException", "Invalid vertex index");
    }
    mesh_data_point(data, vertex * stride + offset, dim, point, matrix);
    if (radius) {
      zxv_method1(point, "sub", center);
      float d = u_value_number(zxv_method0(point, "len2"));
      if (d > maximum) {
        maximum = d;
      }
    } else {
      zxv_method1(out, "ext", point);
    }
  }
  if (radius) {
    return zxv_number(op == 3 ? maximum : (float)sqrt(maximum));
  }
  return n == 1 ? zxv_undefined() : out;
}

static zx_value mesh_data_group(zx_value groups, zx_value app, int create) {
  for (int i = 0; i < zxv_length(groups); i++) {
    zx_value group = u_at(groups, i);
    if (zxv_equal(u_get(group, "app"), app)) {
      return u_get(group, "meshes");
    }
  }
  if (!create) {
    return zxv_null();
  }
  zx_value entries = zxv_array();
  u_push(groups, zxv_record("app", app, "meshes", entries));
  return entries;
}

static zx_value mesh_data_status(zx_value binding, zx_value args) {
  zx_value groups = u_at(binding, 0);
  int clear = u_int(binding, 1);
  zx_value text = zxv_string("Managed meshes/app: { ");
  for (int i = 0; i < zxv_length(groups); i++) {
    zx_value group = u_at(groups, i);
    if (clear) {
      if (zxv_equal(u_get(group, "app"), u_at(args, 0))) {
        zxv_method2(groups, "splice", zxv_number(i), zxv_number(1));
        break;
      }
    } else {
      zx_value count = zxv_number(zxv_length(u_get(group, "meshes")));
      text = zxv_concat(zxv_concat(text, zxv_to_string(count)), zxv_string(" "));
    }
  }
  return clear ? zxv_undefined() : zxv_concat(text, zxv_string("}"));
}

static zx_value mesh_data_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           values = u_get(self, "vertices");
  int op = u_int(binding, 1), stride = u_num(self, "stride"), n = zxv_length(args);
  switch (op) {
  case 0:
    return zxv_number(mesh_data_count(self));
  case 1:
    return u_get(self, "capacity");
  case 2:
    return u_get(self, "indexCount");
  case 3:
    return u_get(self, "indexCapacity");
  case 4:
    return u_get(u_get(self, "layout"), "vertexSize");
  case 5:
    return zxv_boolean(0);
  case 6:
    return u_get(self, "layout");
  case 7:
    return mesh_data_attr(self, u_int(args, 0));
  case 8:
  case 9:
  case 10:
    mesh_data_write(self, args, op == 9, op == 10);
    return self;
  case 11:
  case 12:
    return mesh_data_read(self, args, op == 12);
  case 13:
  case 14:
  case 15:
  case 16:
    return mesh_data_bounds(self, args, op - 13);
  case 17:
  case 18:
  case 19: {
    int uv = op == 19;
    zx_value attr = mesh_data_attr(self, uv ? 16 : 1);
    if (u_is_null(attr)) {
      record_null();
    }
    int offset = (int)u_num(attr, "offset") / 4, dim = u_num(attr, "numComponents");
    if (op == 17) {
      for (int i = 0; i < mesh_data_count(self); i++) {
        for (int k = 0; k < dim && k < 3; k++) {
          int pos = i * stride + offset + k;
          zxv_set(values, zxv_number(pos),
                  zxv_number(
                      (float)(u_at_number(values, pos) * (float)u_at_number(args, k))));
        }
      }
    } else {
      mesh_data_transform(first, values, stride, offset, uv ? 2 : dim,
                          n > 1 ? u_int(args, 1) : 0,
                          n > 1 ? u_int(args, 2) : mesh_data_count(self), uv);
    }
    break;
  }
  case 20: {
    zx_value app = u_get(zxv_import("./services.c", "services"), "app");
    zx_value entries = mesh_data_group(u_get(self, "groups"), app, 0);
    for (int i = 0; !u_is_null(entries) && i < zxv_length(entries); i++) {
      if (zxv_equal(u_at(entries, i), self)) {
        zxv_method2(entries, "splice", zxv_number(i), zxv_number(1));
        break;
      }
    }
    u_set(self, "vertices", zxv_array());
    u_set(self, "indices", zxv_array());
    u_number(self, "indexCount", 0);
    u_number(self, "floatCount", 0);
    break;
  }
  }
  return zxv_undefined();
}

static zx_value mesh_data_new(zx_value groups, zx_value args) {
  zx_value kind = u_at(args, 0), modes = zxv_import("./contracts.c", "VertexDataType");
  if (!zxv_equal(kind, u_get(modes, "VertexArray"))) {
    builder_error("UnsupportedOperationException",
                  "Expected VertexDataType.VertexArray");
  }
  int count = u_int(args, 2), indices = u_int(args, 3);
  zx_value layout = u_at(args, 4);
  if (zxv_is_array(layout) || u_is_undefined(u_get(layout, "vertexSize"))) {
    layout = vertex_layout_new(zxv_null(), zxv_method1(args, "slice", zxv_number(4)));
  }
  int stride = (int)u_num(layout, "vertexSize") / 4;
  if (!stride || count < 0 || indices < 0 || count > 2147483647 / stride) {
    builder_error("IllegalArgumentException", "Invalid vertex array size");
  }
  zx_value self =
      zxv_record("vertices", zxv_array(), "indices", zxv_array(), "layout", layout);
  u_number(self, "capacity", count);
  u_number(self, "stride", stride);
  u_number(self, "floatCapacity", count * stride);
  u_number(self, "indexCapacity", indices);
  u_number(self, "floatCount", 0);
  u_number(self, "indexCount", 0);
  const char *names[] = {"getNumVertices",
                         "getMaxVertices",
                         "getNumIndices",
                         "getMaxIndices",
                         "getVertexSize",
                         "isInstanced",
                         "getVertexAttributes",
                         "getVertexAttribute",
                         "setVertices",
                         "setIndices",
                         "updateVertices",
                         "getVertices",
                         "getIndices",
                         "calculateBoundingBox",
                         "extendBoundingBox",
                         "calculateRadius",
                         "calculateRadiusSquared",
                         "scale",
                         "transform",
                         "transformUV",
                         "dispose"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(mesh_data_method, self, i, 0));
  }
  zx_value app = u_get(zxv_import("./services.c", "services"), "app"),
           entries = mesh_data_group(groups, app, 1);
  u_push(entries, self);
  u_set(self, "groups", groups);
  return gdx_identify(self, GDX_MESH_NAME);
}

static zx_value mesh_data_class(void) {
  zx_value groups = zxv_array(), type = zxv_bind(mesh_data_new, groups);
  u_set(type, "transform", zxv_bind(mesh_data_static, zxv_boolean(0)));
  u_set(type, "transformUV", zxv_bind(mesh_data_static, zxv_boolean(1)));
  u_set(type, "getManagedStatus", u_bind(mesh_data_status, groups, 0, 0));
  u_set(type, "clearAllMeshes", u_bind(mesh_data_status, groups, 1, 0));
  return gdx_register(type, GDX_MESH_NAME, 0, NULL);
}
#endif
