#ifndef GDX_VERTEX_DATA_H
#define GDX_VERTEX_DATA_H
#include "nio_buffer.h"

/* The vertex, instance and index buffers behind a Mesh, from libGDX core 1.14.2
 * (Apache-2.0). Each one addresses the graphics services installed at the call. */
#define GLUTILS_NAME "com.badlogic.gdx.graphics.glutils."

enum { DATA_ARRAY, DATA_OBJECT, DATA_SUB, DATA_VAO, DATA_KINDS };

static zx_value data_service(const char *key) {
  return u_get(zxv_import("./services.c", "services"), key);
}

static zx_value data_gl(const char *service, const char *method, zx_value args) {
  zx_value driver = data_service(service);
  if (u_is_null(driver) || u_is_undefined(driver)) {
    nio_error("NullPointerException",
              zxv_concat(zxv_string(service), zxv_string(" is null")));
  }
  return zxv_call_receiver(u_get(driver, method), driver, args);
}

static zx_value data_buffers(const char *method, zx_value argument) {
  zx_value utils = zxv_import("./buffers.c", "BufferUtils");
  return gdx_invoke(utils, method, zxv_list(argument));
}

static void data_bind_buffer(zx_value self, zx_value handle) {
  data_gl("gl20", "glBindBuffer", zxv_list(u_get(self, "_target"), handle));
}

static void data_upload(zx_value self, zx_value data) {
  zx_value size = zxv_number(nio_limit(u_get(self, "_bytes")));
  data_gl("gl20", "glBufferData",
          zxv_list(u_get(self, "_target"), size, data, u_get(self, "_usage")));
}

static void data_replace(zx_value self) {
  zx_value bytes = u_get(self, "_bytes");
  data_gl("gl20", "glBufferSubData",
          zxv_list(u_get(self, "_target"), zxv_number(0), zxv_number(nio_limit(bytes)),
                   bytes));
}

static int data_flag(zx_value self, const char *name) {
  return zxv_truth(u_get(self, name));
}

/* A buffer object of the full capacity whose contents follow later. */
static void data_reserve(zx_value self) {
  zx_value handle = data_gl("gl20", "glGenBuffer", zxv_array());
  data_bind_buffer(self, handle);
  zx_value size = u_get(u_get(self, "_bytes"), "_capacity");
  data_gl("gl20", "glBufferData",
          zxv_list(u_get(self, "_target"), size, zxv_null(), u_get(self, "_usage")));
  data_bind_buffer(self, zxv_number(0));
  u_set(self, "_handle", handle);
}

static void data_vertex_array(zx_value self) {
  zx_value slot = data_buffers("newIntBuffer", zxv_number(1));
  data_gl("gl30", "glGenVertexArrays", zxv_list(zxv_number(1), slot));
  u_set(self, "_array", nio_load(slot, 0));
}

static void data_renew(zx_value self) {
  int kind = u_num(self, "_form");
  if (kind == DATA_ARRAY) {
    return;
  }
  if (kind == DATA_SUB) {
    data_reserve(self);
  } else {
    u_set(self, "_handle",
          data_gl(kind == DATA_VAO ? "gl30" : "gl20", "glGenBuffer", zxv_array()));
    if (kind == DATA_VAO) {
      data_vertex_array(self);
    }
  }
  u_set(self, "_dirty", zxv_boolean(1));
}

static void data_dispose(zx_value self) {
  int kind = u_num(self, "_form");
  if (kind != DATA_ARRAY) {
    const char *service = kind == DATA_VAO ? "gl30" : "gl20";
    data_gl(service, "glBindBuffer", zxv_list(u_get(self, "_target"), zxv_number(0)));
    data_gl(service, "glDeleteBuffer", zxv_list(u_get(self, "_handle")));
    u_number(self, "_handle", 0);
  }
  if (data_flag(self, "_owned")) {
    data_buffers("disposeUnsafeByteBuffer", u_get(self, "_bytes"));
  }
  if (kind == DATA_VAO && u_num(self, "_array") != -1) {
    zx_value slot = data_buffers("newIntBuffer", zxv_number(1));
    nio_store(slot, 0, u_get(self, "_array"));
    data_gl("gl30", "glDeleteVertexArrays", zxv_list(zxv_number(1), slot));
    u_number(self, "_array", -1);
  }
}

/* New contents reach the driver at once while the buffer is bound. */
static void data_changed(zx_value self) {
  int kind = u_num(self, "_form"), instanced = data_flag(self, "_instanced");
  if (kind == DATA_ARRAY || !data_flag(self, "_bound")) {
    return;
  }
  if (kind == DATA_VAO) {
    data_bind_buffer(self, u_get(self, "_handle"));
  }
  if (instanced) {
    data_upload(self, zxv_null());
  }
  if (kind == DATA_SUB) {
    data_replace(self);
  } else {
    data_upload(self, u_get(self, "_bytes"));
  }
  u_set(self, "_dirty", zxv_boolean(0));
}

static void data_flush(zx_value self, int size) {
  zx_value bytes = u_get(self, "_bytes");
  nio_set_limit(bytes, nio_limit(u_get(self, "_view")) * size);
}

static zx_value data_view(zx_value self, zx_value args) {
  if (u_num(self, "_form") != DATA_ARRAY &&
      (!gdx_count(args) || zxv_truth(u_at(args, 0)))) {
    u_set(self, "_dirty", zxv_boolean(1));
  }
  return u_get(self, "_view");
}

/* Every attribute that the shader reads, taken from its name or from a location. */
static void data_attach(zx_value self, zx_value shader, zx_value locations) {
  zx_value attributes = u_get(self, "_attributes"), list = u_get(attributes, "_layout");
  zx_value stride = u_get(attributes, "vertexSize");
  int client = u_num(self, "_form") == DATA_ARRAY;
  int instanced = data_flag(self, "_instanced");
  for (int i = 0; i < zxv_length(list); i++) {
    zx_value item = u_at(list, i), type = u_get(item, "type");
    zx_value offset = u_get(item, "offset");
    int location = u_is_null(locations)
                       ? (int)zxv_as_number(gdx_invoke(shader, "getAttributeLocation",
                                                       zxv_list(u_get(item, "alias"))))
                       : u_int(locations, i);
    if (location < 0) {
      continue;
    }
    if (instanced) {
      location += (int)u_num(item, "unit");
    }
    zx_value place = zxv_number(location);
    gdx_invoke(shader, "enableVertexAttribute", zxv_list(place));
    if (client) {
      int floats = zxv_as_number(type) == 5126, at = zxv_as_number(offset);
      offset = u_get(self, floats ? "_view" : "_bytes");
      nio_set_position(offset, floats ? at / 4 : at);
    }
    gdx_invoke(shader, "setVertexAttribute",
               zxv_list(place, u_get(item, "numComponents"), type,
                        u_get(item, "normalized"), stride, offset));
    if (instanced) {
      data_gl("gl30", "glVertexAttribDivisor", zxv_list(place, zxv_number(1)));
    }
  }
}

static void data_detach(zx_value self, zx_value shader, zx_value locations) {
  zx_value list = u_get(u_get(self, "_attributes"), "_layout");
  int instanced = data_flag(self, "_instanced"), named = u_is_null(locations);
  for (int i = 0; i < zxv_length(list); i++) {
    zx_value item = u_at(list, i);
    if (named && !instanced) {
      gdx_invoke(shader, "disableVertexAttribute", zxv_list(u_get(item, "alias")));
      continue;
    }
    int location = named
                       ? (int)zxv_as_number(gdx_invoke(shader, "getAttributeLocation",
                                                       zxv_list(u_get(item, "alias"))))
                       : u_int(locations, i);
    if (location < 0) {
      continue;
    }
    if (instanced) {
      location += (int)u_num(item, "unit");
    }
    /* libGDX enables the given locations of its sub-data instances here. */
    int keep = !named && instanced && u_num(self, "_form") == DATA_SUB;
    gdx_invoke(shader, keep ? "enableVertexAttribute" : "disableVertexAttribute",
               zxv_list(zxv_number(location)));
  }
}

/* A vertex array object remembers its attributes until the locations change. */
static void data_attach_array(zx_value self, zx_value shader, zx_value locations) {
  zx_value list = u_get(u_get(self, "_attributes"), "_layout");
  zx_value known = u_get(self, "_locations"), wanted = zxv_array();
  int count = zxv_length(list), size = zxv_length(known), named = u_is_null(locations);
  int valid = size != 0 && (named || (int)zxv_length(locations) == size);
  for (int i = 0; i < count && (valid || !named); i++) {
    zx_value location = named ? gdx_invoke(shader, "getAttributeLocation",
                                           zxv_list(u_get(u_at(list, i), "alias")))
                              : u_at(locations, i);
    valid = valid && zxv_equal(location, u_at(known, i));
  }
  if (valid) {
    return;
  }
  data_gl("gl20", "glBindBuffer", zxv_list(zxv_number(34962), u_get(self, "_handle")));
  for (int i = 0; i < size && i < count; i++) {
    if (u_at_number(known, i) >= 0) {
      gdx_invoke(shader, "disableVertexAttribute", zxv_list(u_at(known, i)));
    }
  }
  zx_value stride = u_get(u_get(self, "_attributes"), "vertexSize");
  for (int i = 0; i < count; i++) {
    zx_value item = u_at(list, i);
    zx_value location = named ? gdx_invoke(shader, "getAttributeLocation",
                                           zxv_list(u_get(item, "alias")))
                              : u_at(locations, i);
    u_push(wanted, location);
    if (zxv_as_number(location) < 0) {
      continue;
    }
    gdx_invoke(shader, "enableVertexAttribute", zxv_list(location));
    gdx_invoke(shader, "setVertexAttribute",
               zxv_list(location, u_get(item, "numComponents"), u_get(item, "type"),
                        u_get(item, "normalized"), stride, u_get(item, "offset")));
  }
  u_set(self, "_locations", wanted);
}

enum {
  VERTEX_COUNT,
  VERTEX_CAPACITY,
  VERTEX_ATTRIBUTES,
  VERTEX_SET,
  VERTEX_UPDATE,
  VERTEX_BUFFER,
  VERTEX_BIND,
  VERTEX_UNBIND,
  VERTEX_INVALIDATE,
  VERTEX_DISPOSE,
  VERTEX_HANDLE
};

static void vertex_data_write(zx_value self, zx_value args, int update) {
  zx_value bytes = u_get(self, "_bytes"), view = u_get(self, "_view");
  zx_value source = u_at(args, update ? 1 : 0);
  int at = update ? u_int(args, 0) * 4 : 0, form = u_num(self, "_form");
  int from = u_int(args, update ? 2 : 1), count = u_int(args, update ? 3 : 2);
  u_set(self, "_dirty", zxv_boolean(1));
  if (u_is_object(source) && !u_is_undefined(u_get(source, "_storage"))) {
    /* A float buffer sends its elements from its position on. */
    if (!update) {
      count = u_int(args, 1);
      from = nio_position(source);
    } else {
      nio_set_position(source, from * 4);
      from *= 4;
      nio_set_position(bytes, at);
    }
    nio_set_limit(bytes, (update ? at : nio_position(bytes)) + count * 4);
    zx_value items = zxv_array();
    for (int i = 0; i < count; i++) {
      u_push(items, nio_load(source, from + i));
    }
    source = items;
    from = 0;
    if (!update) {
      at = nio_position(bytes);
    }
  } else if (!update) {
    nio_set_limit(bytes, count * 4);
    nio_set_position(bytes, 0);
  } else {
    nio_set_position(bytes, at);
  }
  nio_copy(source, from, bytes, at, count, NIO_FLOAT);
  if (!update) {
    nio_set_position(view, 0);
    nio_set_limit(view, count);
  } else {
    nio_set_position(bytes, 0);
    if (form == DATA_OBJECT || form == DATA_VAO) {
      nio_set_position(view, 0);
    }
  }
  data_changed(self);
}

static zx_value vertex_data_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), view = u_get(self, "_view");
  zx_value attributes = u_get(self, "_attributes");
  int op = u_int(binding, 1), form = u_num(self, "_form");
  zx_value shader = u_at(args, 0), locations = u_at(args, 1);
  if (u_is_undefined(locations)) {
    locations = zxv_null();
  }
  switch (op) {
  case VERTEX_COUNT:
    return zxv_number(nio_limit(view) * 4 / (int)u_num(attributes, "vertexSize"));
  case VERTEX_CAPACITY:
    return zxv_number((int)u_num(u_get(self, "_bytes"), "_capacity") /
                      (int)u_num(attributes, "vertexSize"));
  case VERTEX_ATTRIBUTES:
    return attributes;
  case VERTEX_SET:
  case VERTEX_UPDATE:
    vertex_data_write(self, args, op == VERTEX_UPDATE);
    break;
  case VERTEX_BUFFER:
    return data_view(self, args);
  case VERTEX_BIND:
    if (form == DATA_VAO) {
      data_gl("gl30", "glBindVertexArray", zxv_list(u_get(self, "_array")));
      data_attach_array(self, shader, locations);
      if (data_flag(self, "_dirty")) {
        data_bind_buffer(self, u_get(self, "_handle"));
      }
    } else if (form != DATA_ARRAY) {
      data_bind_buffer(self, u_get(self, "_handle"));
    }
    if (form == DATA_ARRAY || data_flag(self, "_dirty")) {
      data_flush(self, 4);
      if (form != DATA_ARRAY) {
        data_upload(self, u_get(self, "_bytes"));
      }
      u_set(self, "_dirty", zxv_boolean(0));
    }
    if (form != DATA_VAO) {
      data_attach(self, shader, locations);
    }
    u_set(self, "_bound", zxv_boolean(1));
    break;
  case VERTEX_UNBIND:
    if (form == DATA_VAO) {
      data_gl("gl30", "glBindVertexArray", zxv_list(zxv_number(0)));
    } else {
      data_detach(self, shader, locations);
      if (form != DATA_ARRAY) {
        data_bind_buffer(self, zxv_number(0));
      }
    }
    u_set(self, "_bound", zxv_boolean(0));
    break;
  case VERTEX_INVALIDATE:
    data_renew(self);
    break;
  case VERTEX_DISPOSE:
    data_dispose(self);
    break;
  case VERTEX_HANDLE:
    return u_get(self, "_handle");
  }
  return zxv_undefined();
}

static zx_value data_new(int form, int target, zx_value usage) {
  return zxv_record("_form", zxv_number(form), "_target", zxv_number(target), "_usage",
                    zxv_number(zxv_truth(usage) ? 35044 : 35048), "_handle",
                    zxv_number(0), "_dirty", zxv_boolean(0), "_bound", zxv_boolean(0));
}

/* The attributes come as one VertexAttributes, an array or separate arguments. */
static zx_value data_layout(zx_value args, int at) {
  zx_value layout = u_at(args, at);
  if (zxv_is_array(layout) || u_is_undefined(u_get(layout, "vertexSize"))) {
    return vertex_layout_new(
        zxv_null(),
        zxv_is_array(layout) ? layout : zxv_method1(args, "slice", zxv_number(at)));
  }
  return layout;
}

static const char *vertex_classes[] = {
    GLUTILS_NAME "VertexArray", GLUTILS_NAME "VertexBufferObject",
    GLUTILS_NAME "VertexBufferObjectSubData", GLUTILS_NAME "VertexBufferObjectWithVAO"};

static zx_value vertex_data_new(int form, int instanced, zx_value usage, zx_value size,
                                zx_value layout) {
  if (instanced && form == DATA_OBJECT && u_is_null(data_service("gl30"))) {
    nio_error("GdxRuntimeException",
              zxv_string("InstanceBufferObject requires a device running with GLES 3.0 "
                         "compatibilty"));
  }
  zx_value self = data_new(form, 34962, usage);
  u_set(self, "_attributes", layout);
  u_set(self, "_instanced", zxv_boolean(instanced));
  if (form == DATA_OBJECT) {
    u_set(self, "_handle", data_gl("gl20", "glGenBuffer", zxv_array()));
  }
  int shared = !zxv_is_number(size);
  zx_value bytes = size;
  if (!shared) {
    int length = (int)u_num(layout, "vertexSize") * (int)zxv_as_number(size);
    bytes = data_buffers(form == DATA_SUB ? "newByteBuffer" : "newUnsafeByteBuffer",
                         zxv_number(length));
  }
  u_set(self, "_owned", zxv_boolean(!shared && form != DATA_SUB));
  u_set(self, "_bytes", bytes);
  u_set(self, "_view", zxv_method0(bytes, "asFloatBuffer"));
  if (form == DATA_SUB) {
    data_reserve(self);
  }
  nio_flip(u_get(self, "_view"));
  nio_flip(bytes);
  if (form == DATA_VAO) {
    u_set(self, "_handle", data_gl("gl20", "glGenBuffer", zxv_array()));
    u_set(self, "_locations", zxv_array());
    data_vertex_array(self);
  }

  zx_value methods;
  if (gdx_class(self, "vertex_data", 2 * form + instanced, &methods)) {
    const char *names[] = {instanced ? "getNumInstances" : "getNumVertices",
                           instanced ? "getNumMaxInstances" : "getNumMaxVertices",
                           "getAttributes",
                           instanced ? "setInstanceData" : "setVertices",
                           instanced ? "updateInstanceData" : "updateVertices",
                           "getBuffer",
                           "bind",
                           "unbind",
                           "invalidate",
                           "dispose",
                           "getBufferHandle"};
    for (int i = 0; i < VERTEX_HANDLE + (form == DATA_SUB); i++) {
      gdx_share(methods, names[i], vertex_data_method, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, vertex_classes[form]);
    gdx_implement(methods,
                  instanced ? GLUTILS_NAME "InstanceData" : GLUTILS_NAME "VertexData");
    if (instanced) {
      gdx_identify(methods, form == DATA_SUB ? GLUTILS_NAME
                                "InstanceBufferObjectSubData"
                                             : GLUTILS_NAME "InstanceBufferObject");
    }
  }

  return self;
}

static zx_value vertex_data_make(zx_value binding, zx_value args) {
  int form = u_int(binding, 1), first = form == DATA_ARRAY ? 0 : 1;
  return vertex_data_new(form, u_int(binding, 2), u_at(args, 0), u_at(args, first),
                         data_layout(args, first + 1));
}

enum {
  INDEX_COUNT,
  INDEX_CAPACITY,
  INDEX_SET,
  INDEX_UPDATE,
  INDEX_BUFFER,
  INDEX_BIND,
  INDEX_UNBIND,
  INDEX_INVALIDATE,
  INDEX_DISPOSE
};

static void index_data_write(zx_value self, zx_value args, int update) {
  zx_value bytes = u_get(self, "_bytes"), view = u_get(self, "_view");
  zx_value source = u_at(args, update ? 1 : 0);
  int form = u_num(self, "_form");
  u_set(self, "_dirty", zxv_boolean(1));
  if (update) {
    int at = u_int(args, 0) * 2, count = u_int(args, 3);
    nio_set_position(bytes, at);
    nio_set_limit(bytes, at + count * 2);
    nio_copy(source, u_int(args, 2), bytes, at, count, NIO_SHORT);
    nio_set_position(bytes, 0);
    if (form != DATA_ARRAY) {
      nio_set_position(view, 0);
    }
  } else {
    zxv_method0(view, "clear");
    if (u_is_function(u_get(source, "remaining"))) {
      zx_value held = gdx_invoke(source, "position", zxv_array());
      if (form == DATA_ARRAY) {
        nio_set_limit(view,
                      (int)zxv_as_number(gdx_invoke(source, "remaining", zxv_array())));
      }
      zxv_method1(view, "put", source);
      gdx_invoke(source, "position", zxv_list(held));
    } else {
      zxv_method3(view, "put", source, u_at(args, 1), u_at(args, 2));
    }
    nio_flip(view);
    nio_set_position(bytes, 0);
    nio_set_limit(bytes, nio_limit(view) * 2);
  }
  data_changed(self);
}

static zx_value index_data_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), view = u_get(self, "_view");
  int op = u_int(binding, 1), form = u_num(self, "_form");
  switch (op) {
  case INDEX_COUNT:
    return zxv_number(data_flag(self, "_empty") ? 0 : nio_limit(view));
  case INDEX_CAPACITY:
    return data_flag(self, "_empty") ? zxv_number(0) : u_get(view, "_capacity");
  case INDEX_SET:
  case INDEX_UPDATE:
    index_data_write(self, args, op == INDEX_UPDATE);
    break;
  case INDEX_BUFFER:
    return data_view(self, args);
  case INDEX_BIND:
    if (form == DATA_ARRAY) {
      break;
    }
    if (!u_num(self, "_handle")) {
      nio_error("GdxRuntimeException",
                zxv_string(form == DATA_SUB ? "IndexBufferObject cannot be used after "
                                              "it has been disposed."
                                            : "No buffer allocated!"));
    }
    data_bind_buffer(self, u_get(self, "_handle"));
    if (data_flag(self, "_dirty")) {
      data_flush(self, 2);
      if (form == DATA_SUB) {
        data_replace(self);
      } else {
        data_upload(self, u_get(self, "_bytes"));
      }
      u_set(self, "_dirty", zxv_boolean(0));
    }
    u_set(self, "_bound", zxv_boolean(1));
    break;
  case INDEX_UNBIND:
    if (form != DATA_ARRAY) {
      data_bind_buffer(self, zxv_number(0));
      u_set(self, "_bound", zxv_boolean(0));
    }
    break;
  case INDEX_INVALIDATE:
    data_renew(self);
    break;
  case INDEX_DISPOSE:
    data_dispose(self);
    break;
  }
  return zxv_undefined();
}

static zx_value index_data_new(int form, zx_value usage, zx_value size) {
  zx_value self = data_new(form, 34963, usage), bytes = size;
  int shared = !zxv_is_number(size), empty = 0;
  if (shared) {
    empty = nio_limit(size) == 0;
  } else {
    int count = zxv_as_number(size);
    empty = count == 0 && form != DATA_SUB;
    bytes = data_buffers(form == DATA_SUB ? "newByteBuffer" : "newUnsafeByteBuffer",
                         zxv_number((empty ? 1 : count) * 2));
  }
  u_set(self, "_empty", zxv_boolean(empty));
  u_set(self, "_owned", zxv_boolean(!shared && form != DATA_SUB));
  u_set(self, "_bytes", bytes);
  u_set(self, "_view", zxv_method0(bytes, "asShortBuffer"));
  if (!shared) {
    nio_flip(u_get(self, "_view"));
    nio_flip(bytes);
  }
  data_renew(self);

  zx_value methods;
  if (gdx_class(self, "index_data", 0, &methods)) {
    static const char *const names[] = {
        "getNumIndices", "getNumMaxIndices", "setIndices", "updateIndices", "getBuffer",
        "bind",          "unbind",           "invalidate", "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], index_data_method, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_implement(methods, GLUTILS_NAME "IndexData");
  }

  return gdx_identify(self, form == DATA_ARRAY ? GLUTILS_NAME "IndexArray"
                            : form == DATA_SUB ? GLUTILS_NAME "IndexBufferObjectSubData"
                                               : GLUTILS_NAME "IndexBufferObject");
}

/* A buffer object is static unless its first argument says otherwise. */
static zx_value index_data_make(zx_value binding, zx_value args) {
  int form = u_int(binding, 1), usage = form != DATA_ARRAY && gdx_count(args) > 1;
  return index_data_new(form, usage ? u_at(args, 0) : zxv_boolean(1),
                        u_at(args, usage ? 1 : 0));
}

static zx_value vertex_data_class(int form, int instanced, const char *name) {
  zx_value type = u_bind(vertex_data_make, zxv_null(), form, instanced);
  return gdx_register(type, name, 0,
                      instanced ? GLUTILS_NAME "InstanceData"
                                : GLUTILS_NAME "VertexData");
}

static zx_value index_data_class(int form, const char *name) {
  return gdx_register(u_bind(index_data_make, zxv_null(), form, 0), name, 0,
                      GLUTILS_NAME "IndexData");
}

static zx_value data_interface(const char *name) {
  return gdx_register(zxv_object(), name, 0, "com.badlogic.gdx.utils.Disposable");
}
#endif
