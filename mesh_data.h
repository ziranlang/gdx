#ifndef GDX_MESH_DATA_H
#define GDX_MESH_DATA_H
#define GDX_MESH_NAME "com.badlogic.gdx.graphics.Mesh"

/* A mesh keeps its vertices, indices and instances in the buffers of vertex_data.h.
 * Bounds and transforms read them through arrays or directly by element. */
static zx_value mesh_vertices(zx_value self) {
  return u_get(u_get(self, "_vertices"), "_view");
}

static zx_value mesh_indices(zx_value self) {
  return u_get(u_get(self, "_indices"), "_view");
}

static zx_value mesh_layout(zx_value self) {
  return u_get(u_get(self, "_vertices"), "_attributes");
}

static int mesh_stride(zx_value self) {
  return (int)u_num(mesh_layout(self), "vertexSize") / 4;
}

static int mesh_index_count(zx_value self) {
  return (int)zxv_as_number(zxv_method0(u_get(self, "_indices"), "getNumIndices"));
}

static int mesh_data_count(zx_value self) {
  return nio_limit(mesh_vertices(self)) / mesh_stride(self);
}

static zx_value mesh_items(zx_value view, int from, int count) {
  zx_value items = zxv_array();
  for (int i = 0; i < count; i++) {
    u_push(items, nio_load(view, from + i));
  }
  return items;
}

static zx_value mesh_item(zx_value data, int index) {
  return nio_is(data) ? nio_load(data, index) : u_at(data, index);
}

static void mesh_data_write(zx_value self, zx_value args, int index, int update) {
  int at = update ? 1 : 0, ranged = gdx_count(args) > at + 1;
  zx_value values = u_at(args, at);
  zx_value start = ranged ? u_at(args, at + 1) : zxv_number(0);
  zx_value count = ranged ? u_at(args, at + 2) : zxv_number(zxv_length(values));
  zx_value data = u_get(self, index ? "_indices" : "_vertices");
  if (update) {
    gdx_invoke(data, "updateVertices", zxv_list(u_at(args, 0), values, start, count));
  } else if (index) {
    zxv_method3(data, "setIndices", values, start, count);
  } else {
    zxv_method3(data, "setVertices", values, start, count);
  }
}

static zx_value mesh_data_read(zx_value self, zx_value args, int index) {
  int n = gdx_count(args), at = index ? (n >= 3 ? n - 2 : 0) : (n >= 3 ? 2 : n - 1);
  zx_value target = u_at(args, at);
  zx_value data = index ? mesh_indices(self) : mesh_vertices(self);
  int from = at ? u_int(args, 0) : 0, count = at == 2 ? u_int(args, 1) : -1;
  int offset = n > at + 1 ? u_int(args, at + 1) : 0,
      room = (int)zxv_length(target) - offset;
  int limit =
      index ? mesh_index_count(self) : mesh_data_count(self) * mesh_stride(self);
  if (index) {
    if (count < 0) {
      count = limit - from;
    }
    if (from < 0 || from >= limit || count > limit - from) {
      gdx_raise("IllegalArgumentException",
                "Invalid range specified, offset: #, count: #, max: #", from, count,
                limit);
    }
  } else {
    if (count == -1) {
      count = limit - from < room ? limit - from : room;
    }
    if (from < 0 || count <= 0 || count > limit - from || offset < 0 || room <= 0) {
      gdx_raise("IndexOutOfBoundsException", NULL, 0, 0, 0);
    }
  }
  if (count > room) {
    gdx_raise("IllegalArgumentException",
              index ? "not enough room in indices array, has # shorts, needs #"
                    : "not enough room in vertices array, has # floats, needs #",
              zxv_length(target), count, 0);
  }
  if (offset < 0) {
    gdx_raise("IndexOutOfBoundsException", NULL, 0, 0, 0);
  }
  for (int i = 0; i < count; i++) {
    zxv_set(target, zxv_number(offset + i), nio_load(data, from + i));
  }
  return index ? zxv_undefined() : target;
}

static zx_value mesh_data_attr(zx_value self, int usage) {
  return zxv_method1(mesh_layout(self), "findByUsage", zxv_number(usage));
}

static void mesh_data_point(zx_value data, int pos, int dimensions, zx_value point,
                            zx_value matrix) {
  int size = nio_is(data) ? (int)u_num(data, "_capacity") : (int)zxv_length(data);
  if (pos < 0 || pos + dimensions > size) {
    builder_error("IndexOutOfBoundsException", "Invalid vertex index");
  }
  zxv_method3(point, "set", mesh_item(data, pos),
              dimensions > 1 ? mesh_item(data, pos + 1) : zxv_number(0),
              dimensions > 2 ? mesh_item(data, pos + 2) : zxv_number(0));
  if (!u_is_null(matrix)) {
    zxv_method1(point, "mul", matrix);
  }
}

static void mesh_bad_range(int start, int count, int stride, int length) {
  zx_value text =
      gdx_text("start = #, count = #, vertexSize = #, length = ", start, count, stride);
  gdx_raise_with("IndexOutOfBoundsException", "",
                 zxv_concat(text, zxv_to_string(zxv_number(length))));
}

static void mesh_data_transform(zx_value matrix, zx_value data, int stride, int offset,
                                int dim, int start, int count, int uv) {
  if (stride < 1 || offset < 0 || dim < 1 || dim > 3 || offset > stride - dim) {
    gdx_raise("IndexOutOfBoundsException", NULL, 0, 0, 0);
  }
  if (start < 0 || count < 1 || count > (int)zxv_length(data) / stride - start) {
    mesh_bad_range(start, count, stride, zxv_length(data));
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
  int radius = op >= 2, n = zxv_length(args), indices = mesh_index_count(self),
      stride = mesh_stride(self);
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
    gdx_raise("GdxRuntimeException",
              radius ? "Not enough indices"
                     : "Invalid part specified ( offset=#, count=#, max=# )",
              first, count, limit);
  }
  zx_value attr = mesh_data_attr(self, 1);
  if (u_is_null(attr)) {
    record_null();
  }
  int offset = (int)u_num(attr, "offset") / 4, dim = u_num(attr, "numComponents");
  zx_value data = mesh_vertices(self), order = mesh_indices(self);
  float maximum = 0;
  for (int i = first; i < first + count; i++) {
    int vertex =
        ranged && indices ? ((int)zxv_as_number(nio_load(order, i)) & 65535) : i;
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
  int op = u_int(binding, 1);
  if (op == 2) {
    zx_value entries = mesh_data_group(groups, u_at(args, 0), 0);
    for (int i = 0; !u_is_null(entries) && i < zxv_length(entries); i++) {
      zxv_method0(u_get(u_at(entries, i), "_vertices"), "invalidate");
      zxv_method0(u_get(u_at(entries, i), "_indices"), "invalidate");
    }
    return zxv_undefined();
  }
  zx_value text = zxv_string("Managed meshes/app: { ");
  for (int i = 0; i < zxv_length(groups); i++) {
    zx_value group = u_at(groups, i);
    if (op) {
      if (zxv_equal(u_get(group, "app"), u_at(args, 0))) {
        zxv_method2(groups, "splice", zxv_number(i), zxv_number(1));
        break;
      }
    } else {
      zx_value count = zxv_number(zxv_length(u_get(group, "meshes")));
      text = zxv_concat(zxv_concat(text, zxv_to_string(count)), zxv_string(" "));
    }
  }
  return op ? zxv_undefined() : zxv_concat(text, zxv_string("}"));
}

static zx_value mesh_data_new(zx_value groups, zx_value args);

enum {
  MESH_COUNT,
  MESH_CAPACITY,
  MESH_INDEX_COUNT,
  MESH_INDEX_CAPACITY,
  MESH_VERTEX_SIZE,
  MESH_INSTANCED,
  MESH_ATTRIBUTES,
  MESH_ATTRIBUTE,
  MESH_SET,
  MESH_SET_INDICES,
  MESH_UPDATE,
  MESH_GET,
  MESH_GET_INDICES,
  MESH_BOUNDS,
  MESH_EXTEND,
  MESH_RADIUS,
  MESH_RADIUS_SQUARED,
  MESH_SCALE,
  MESH_TRANSFORM,
  MESH_TRANSFORM_UV,
  MESH_DISPOSE,
  MESH_ENABLE_INSTANCES,
  MESH_DISABLE_INSTANCES,
  MESH_SET_INSTANCES,
  MESH_UPDATE_INSTANCES,
  MESH_INSTANCE_ATTRIBUTES,
  MESH_INDEX_DATA,
  MESH_AUTO_BIND,
  MESH_BIND,
  MESH_UNBIND,
  MESH_RENDER,
  MESH_VERTEX_BUFFER,
  MESH_INDEX_BUFFER,
  MESH_COPY
};

static const char *mesh_names[] = {"getNumVertices",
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
                                   "dispose",
                                   "enableInstancedRendering",
                                   "disableInstancedRendering",
                                   "setInstanceData",
                                   "updateInstanceData",
                                   "getInstancedAttributes",
                                   "getIndexData",
                                   "setAutoBind",
                                   "bind",
                                   "unbind",
                                   "render",
                                   "getVerticesBuffer",
                                   "getIndicesBuffer",
                                   "copy"};

static void mesh_change(zx_value self, zx_value args, int op) {
  int uv = op == MESH_TRANSFORM_UV, stride = mesh_stride(self);
  zx_value attr = mesh_data_attr(self, uv ? 16 : 1);
  if (u_is_null(attr)) {
    record_null();
  }
  int offset = (int)u_num(attr, "offset") / 4, dim = u_num(attr, "numComponents");
  int part = op == MESH_TRANSFORM && gdx_count(args) > 1;
  int start = part ? u_int(args, 1) : 0;
  int count = part ? u_int(args, 2) : mesh_data_count(self);
  if (start < 0 || count < 1 || count > mesh_data_count(self) - start) {
    gdx_raise("IndexOutOfBoundsException", NULL, 0, 0, 0);
  }
  zx_value values = mesh_items(mesh_vertices(self), start * stride, count * stride);
  if (op == MESH_SCALE) {
    for (int i = 0; i < count; i++) {
      for (int k = 0; k < dim && k < 3; k++) {
        int pos = i * stride + offset + k;
        zxv_set(values, zxv_number(pos),
                zxv_number(
                    (float)(u_at_number(values, pos) * (float)u_at_number(args, k))));
      }
    }
  } else {
    mesh_data_transform(u_at(args, 0), values, stride, offset, uv ? 2 : dim, 0, count,
                        uv);
  }
  zx_value data = u_get(self, "_vertices");
  zx_value size = zxv_number(zxv_length(values));
  if (op == MESH_TRANSFORM) {
    gdx_invoke(data, "updateVertices",
               zxv_list(zxv_number(start * stride), values, zxv_number(0), size));
  } else {
    zxv_method3(data, "setVertices", values, zxv_number(0), size);
  }
}

static int mesh_live_instances(zx_value self) {
  zx_value data = u_get(self, "_instances");
  return u_is_null(data) ? 0 : (int)zxv_as_number(zxv_method0(data, "getNumInstances"));
}

static void mesh_bind(zx_value self, zx_value args, int bind) {
  zx_value shader = u_at(args, 0), nothing = zxv_null();
  int given = gdx_count(args) > 1;
  zx_value places = given ? u_at(args, 1) : nothing;
  zx_value instances = given ? u_at(args, 2) : nothing;
  zx_value parts[] = {u_get(self, "_vertices"), u_get(self, "_instances")};
  zx_value found[] = {places, instances};
  for (int i = 0; i < 2; i++) {
    if (i && !mesh_live_instances(self)) {
      continue;
    }
    if (bind) {
      zxv_method2(parts[i], "bind", shader, found[i]);
    } else {
      zxv_method2(parts[i], "unbind", shader, found[i]);
    }
  }
  if (mesh_index_count(self) > 0) {
    gdx_invoke(u_get(self, "_indices"), bind ? "bind" : "unbind", zxv_array());
  }
}

static void mesh_render(zx_value self, zx_value args) {
  zx_value shader = u_at(args, 0), type = u_at(args, 1), kind = zxv_number(5123);
  int n = gdx_count(args), offset = n > 2 ? u_int(args, 2) : 0;
  zx_value order = u_get(self, "_indices");
  int capacity = zxv_as_number(zxv_method0(order, "getNumMaxIndices"));
  int indexed = mesh_index_count(self) > 0;
  int count = n > 2          ? u_int(args, 3)
              : capacity > 0 ? mesh_index_count(self)
                             : mesh_data_count(self);
  int automatic = zxv_truth(n > 4 ? u_at(args, 4) : u_get(self, "_automatic"));
  if (!count) {
    return;
  }
  if (automatic) {
    gdx_invoke(self, "bind", zxv_list(shader));
  }
  zx_value amount = zxv_number(count), at = zxv_number(offset);
  int instances = zxv_truth(u_get(self, "_client")) ? 0 : mesh_live_instances(self);
  zx_value live = zxv_number(instances);
  if (indexed && zxv_truth(u_get(self, "_client"))) {
    zx_value view = u_get(order, "_view");
    int held = nio_position(view);
    nio_set_position(view, offset);
    data_gl("gl20", "glDrawElements", zxv_list(type, amount, kind, view));
    nio_set_position(view, held);
  } else if (indexed) {
    if (count + offset > capacity) {
      zx_value text = zxv_concat(
          zxv_string("Mesh attempting to access memory outside of the index buffer "
                     "(count: "),
          zxv_to_string(amount));
      nio_error(
          "GdxRuntimeException",
          zxv_concat(text, nio_range_text(", offset: ", offset, ", max: ", capacity)));
    }
    at = zxv_number(offset * 2);
    if (instances > 0) {
      data_gl("gl30", "glDrawElementsInstanced",
              zxv_list(type, amount, kind, at, live));
    } else {
      data_gl("gl20", "glDrawElements", zxv_list(type, amount, kind, at));
    }
  } else if (instances > 0) {
    data_gl("gl30", "glDrawArraysInstanced", zxv_list(type, at, amount, live));
  } else {
    data_gl("gl20", "glDrawArrays", zxv_list(type, at, amount));
  }
  if (automatic) {
    gdx_invoke(self, "unbind", zxv_list(shader));
  }
}

static void mesh_instances(zx_value self, zx_value args, int op) {
  zx_value data = u_get(self, "_instances");
  if (op == MESH_ENABLE_INSTANCES) {
    if (zxv_truth(u_get(self, "_instanced"))) {
      builder_error("GdxRuntimeException",
                    "Trying to enable InstancedRendering on same Mesh instance twice. "
                    "Use disableInstancedRendering to clean up old InstanceData first");
    }
    u_set(self, "_instanced", zxv_boolean(1));
    u_set(self, "_instances",
          vertex_data_new(DATA_OBJECT, 1, u_at(args, 0), u_at(args, 1),
                          data_layout(args, 2)));
    return;
  }
  if (op == MESH_DISABLE_INSTANCES) {
    if (zxv_truth(u_get(self, "_instanced"))) {
      u_set(self, "_instanced", zxv_boolean(0));
      zxv_method0(data, "dispose");
      u_set(self, "_instances", zxv_null());
    }
    return;
  }
  int update = op == MESH_UPDATE_INSTANCES, n = gdx_count(args);
  if (u_is_null(data)) {
    if (update) {
      record_null();
    }
    builder_error("GdxRuntimeException",
                  "An InstanceBufferObject must be set before setting instance data!");
  }
  zx_value source = u_at(args, update), zero = zxv_number(0);
  if (nio_is(source)) {
    zx_value limit = u_get(source, "_limit");
    if (update) {
      gdx_invoke(data, "updateInstanceData",
                 zxv_list(u_at(args, 0), source, n > 2 ? u_at(args, 2) : zero,
                          n > 2 ? u_at(args, 3) : limit));
    } else {
      zxv_method2(data, "setInstanceData", source, n > 1 ? u_at(args, 1) : limit);
    }
    return;
  }
  zx_value from = n > update + 1 ? u_at(args, update + 1) : zero;
  zx_value count =
      n > update + 1 ? u_at(args, update + 2) : zxv_number(zxv_length(source));
  if (update) {
    gdx_invoke(data, "updateInstanceData",
               zxv_list(u_at(args, 0), source, from, count));
  } else {
    zxv_method3(data, "setInstanceData", source, from, count);
  }
}

/* Copy whole vertices, or the attributes of the given usages. As in libGDX, a kept
 * attribute adds its byte offset to an index of floats. */
static zx_value mesh_copy(zx_value self, zx_value args) {
  int stride = mesh_stride(self), total = mesh_data_count(self), size = stride;
  int count = mesh_index_count(self), unique = zxv_truth(u_at(args, 1));
  zx_value values = mesh_items(mesh_vertices(self), 0, total * stride);
  zx_value usage = u_at(args, 2), kept = zxv_array(), checks = zxv_array();
  if (!total) {
    builder_error("IndexOutOfBoundsException", "Invalid vertex range");
  }
  for (int i = 0; zxv_is_array(usage) && i < zxv_length(usage); i++) {
    zx_value attr = mesh_data_attr(self, u_int(usage, i));
    if (u_is_null(attr)) {
      continue;
    }
    for (int k = 0; k < u_num(attr, "numComponents"); k++) {
      u_push(checks, zxv_number(u_num(attr, "offset") + k));
    }
    u_push(kept, zxv_method0(attr, "copy"));
  }
  if (zxv_length(kept)) {
    size = zxv_length(checks);
  } else {
    for (int i = 0; i < stride; i++) {
      u_push(checks, zxv_number(i));
    }
  }
  zx_value order = zxv_array();
  if (count > 0) {
    order = mesh_items(mesh_indices(self), 0, count);
    if (unique || size != stride) {
      zx_value packed = zxv_array();
      int used = 0;
      for (int i = 0; i < count; i++) {
        int from = u_int(order, i) * stride, found = -1;
        for (int j = 0; unique && j < used && found < 0; j++) {
          int same = 1;
          for (int k = 0; k < size && same; k++) {
            same = u_at_number(packed, j * size + k) ==
                   u_at_number(values, from + u_int(checks, k));
          }
          found = same ? j : -1;
        }
        if (found > 0) {
          zxv_set(order, zxv_number(i), zxv_number(found));
          continue;
        }
        for (int k = 0; k < size; k++) {
          int at = from + u_int(checks, k);
          if (at < 0 || at >= zxv_length(values) ||
              zxv_length(packed) >= zxv_length(values)) {
            builder_error("ArrayIndexOutOfBoundsException", "Invalid vertex index");
          }
          u_push(packed, u_at(values, at));
        }
        zxv_set(order, zxv_number(i), zxv_number((int16_t)used++));
      }
      values = packed;
      total = used;
    }
  }
  zx_value copy = mesh_data_new(u_get(self, "groups"),
                                zxv_list(u_at(args, 0), zxv_number(total),
                                         zxv_number(zxv_length(order)),
                                         zxv_length(kept) ? kept : mesh_layout(self)));
  zxv_method3(copy, "setVertices", values, zxv_number(0), zxv_number(total * size));
  if (count > 0) {
    zxv_method1(copy, "setIndices", order);
  }
  return copy;
}

static void mesh_dispose_data(zx_value self) {
  zx_value entries = mesh_data_group(u_get(self, "groups"), data_service("app"), 0);
  for (int i = 0; !u_is_null(entries) && i < zxv_length(entries); i++) {
    if (zxv_equal(u_at(entries, i), self)) {
      zxv_method2(entries, "splice", zxv_number(i), zxv_number(1));
      break;
    }
  }
  zxv_method0(u_get(self, "_vertices"), "dispose");
  if (!u_is_null(u_get(self, "_instances"))) {
    zxv_method0(u_get(self, "_instances"), "dispose");
  }
  zxv_method0(u_get(self, "_indices"), "dispose");
}

static zx_value mesh_data_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), order = u_get(self, "_indices");
  int op = u_int(binding, 1);
  switch (op) {
  case MESH_COUNT:
    return zxv_method0(u_get(self, "_vertices"), "getNumVertices");
  case MESH_CAPACITY:
    return zxv_method0(u_get(self, "_vertices"), "getNumMaxVertices");
  case MESH_INDEX_COUNT:
    return zxv_method0(order, "getNumIndices");
  case MESH_INDEX_CAPACITY:
    return zxv_method0(order, "getNumMaxIndices");
  case MESH_VERTEX_SIZE:
    return u_get(mesh_layout(self), "vertexSize");
  case MESH_INSTANCED:
    return u_get(self, "_instanced");
  case MESH_ATTRIBUTES:
    return mesh_layout(self);
  case MESH_ATTRIBUTE:
    return mesh_data_attr(self, u_int(args, 0));
  case MESH_SET:
  case MESH_SET_INDICES:
  case MESH_UPDATE:
    mesh_data_write(self, args, op == MESH_SET_INDICES, op == MESH_UPDATE);
    return self;
  case MESH_GET:
  case MESH_GET_INDICES:
    return mesh_data_read(self, args, op == MESH_GET_INDICES);
  case MESH_BOUNDS:
  case MESH_EXTEND:
  case MESH_RADIUS:
  case MESH_RADIUS_SQUARED:
    return mesh_data_bounds(self, args, op - MESH_BOUNDS);
  case MESH_SCALE:
  case MESH_TRANSFORM:
  case MESH_TRANSFORM_UV:
    mesh_change(self, args, op);
    break;
  case MESH_DISPOSE:
    mesh_dispose_data(self);
    break;
  case MESH_ENABLE_INSTANCES:
  case MESH_DISABLE_INSTANCES:
  case MESH_SET_INSTANCES:
  case MESH_UPDATE_INSTANCES:
    mesh_instances(self, args, op);
    return self;
  case MESH_INSTANCE_ATTRIBUTES: {
    zx_value data = u_get(self, "_instances");
    return u_is_null(data) ? data : u_get(data, "_attributes");
  }
  case MESH_INDEX_DATA:
    return order;
  case MESH_AUTO_BIND:
    u_set(self, "_automatic", u_at(args, 0));
    break;
  case MESH_BIND:
  case MESH_UNBIND:
    mesh_bind(self, args, op == MESH_BIND);
    break;
  case MESH_RENDER:
    mesh_render(self, args);
    break;
  case MESH_VERTEX_BUFFER:
    return data_view(u_get(self, "_vertices"), args);
  case MESH_INDEX_BUFFER:
    return data_view(order, args);
  case MESH_COPY:
    return mesh_copy(self, args);
  }
  return zxv_undefined();
}

/* Without a data type the vertices use a vertex array object where GL30 is there. */
static zx_value mesh_data_new(zx_value groups, zx_value args) {
  zx_value kind = u_at(args, 0), modes = zxv_import("./contracts.c", "VertexDataType");
  int typed = u_is_object(kind), form = DATA_ARRAY, order = DATA_OBJECT, at = 1;
  zx_value fixed = u_at(args, typed ? 1 : 0), ordered = fixed;
  if (typed) {
    at = 2;
    static const char *const names[] = {"VertexArray", "VertexBufferObject",
                                        "VertexBufferObjectSubData",
                                        "VertexBufferObjectWithVAO"};
    for (int i = 0; i < DATA_KINDS; i++) {
      if (zxv_equal(kind, u_get(modes, names[i]))) {
        form = i;
      }
    }
    order = form == DATA_VAO ? DATA_SUB : form;
  } else {
    if (u_is_null(kind)) {
      record_null();
    }
    zx_value service = data_service("gl30");
    form = u_is_null(service) || u_is_undefined(service) ? DATA_OBJECT : DATA_VAO;
    if (u_is(zxv_typeof(u_at(args, 1)), "boolean")) {
      ordered = u_at(args, 1);
      at = 2;
    }
  }
  zx_value self = zxv_record("_instances", zxv_null(), "_instanced", zxv_boolean(0),
                             "_automatic", zxv_boolean(1), "_client",
                             zxv_boolean(form == DATA_ARRAY), "groups", groups);
  u_set(self, "_vertices",
        vertex_data_new(form, 0, fixed, u_at(args, at), data_layout(args, at + 2)));
  u_set(self, "_indices", index_data_new(order, ordered, u_at(args, at + 1)));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    for (int i = 0; i < u_count(mesh_names); i++) {
      gdx_share(methods, mesh_names[i], mesh_data_method, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, GDX_MESH_NAME);
  }
  zxv_set_prototype(self, methods);

  u_push(mesh_data_group(groups, data_service("app"), 1), self);

  return self;
}

static zx_value mesh_data_class(void) {
  zx_value groups = zxv_array(), type = zxv_bind(mesh_data_new, groups);
  u_set(type, "transform", zxv_bind(mesh_data_static, zxv_boolean(0)));
  u_set(type, "transformUV", zxv_bind(mesh_data_static, zxv_boolean(1)));
  u_set(type, "getManagedStatus", u_bind(mesh_data_status, groups, 0, 0));
  u_set(type, "clearAllMeshes", u_bind(mesh_data_status, groups, 1, 0));
  u_set(type, "invalidateAllMeshes", u_bind(mesh_data_status, groups, 2, 0));
  return gdx_register(type, GDX_MESH_NAME, 0, NULL);
}
#endif
