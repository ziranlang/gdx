#ifndef GDX_SHADER_PROGRAM_H
#define GDX_SHADER_PROGRAM_H
#define SHADER_NAME "com.badlogic.gdx.graphics.glutils.ShaderProgram"

/* Programs always address the currently installed GL20 service. The class
 * stores managed programs by application identity, not by driver identity. */
static zx_value shader_service(const char *key) {
  return u_get(zxv_import("./services.c", "services"), key);
}

static zx_value shader_gl(const char *method, zx_value args) {
  zx_value driver = shader_service("gl20");
  if (u_is_null(driver) || u_is_undefined(driver)) {
    contract_error("NullPointerException");
  }
  return zxv_call_receiver(u_get(driver, method), driver, args);
}

static void shader_throw(const char *name, zx_value message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message));
}

/* GL20 query destinations have one integer slot. Active symbol queries
 * return their length and GL type through the same absolute put operation. */
static zx_value shader_store(zx_value self, zx_value args) {
  int n = zxv_length(args);
  if (n == 2 && u_int(args, 0) != 0) {
    contract_error("IndexOutOfBoundsException");
  }
  u_set(self, "value", u_at(args, n - 1));
  return self;
}

static zx_value shader_slot(void) {
  zx_value out = zxv_record("value", zxv_number(0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "put", shader_store);
  }
  zxv_set_prototype(out, methods);

  return out;
}

static int shader_query(zx_value handle, int key, int shader) {
  zx_value out = shader_slot();
  shader_gl(shader ? "glGetShaderiv" : "glGetProgramiv",
            zxv_list(handle, zxv_number(key), out));
  return gdx_i32(u_num(out, "value"));
}

static zx_value shader_compile_stage(zx_value self, int vertex) {
  zx_value handle =
      shader_gl("glCreateShader", zxv_list(zxv_number(vertex ? 35633 : 35632)));
  if (zxv_as_number(handle) == 0) {
    return zxv_number(-1);
  }
  shader_gl("glShaderSource",
            zxv_list(handle, u_get(self, vertex ? "vertex" : "fragment")));
  shader_gl("glCompileShader", zxv_list(handle));
  if (!shader_query(handle, 35713, 1)) {
    zx_value start = zxv_string(vertex ? "Vertex shader\n" : "Fragment shader:\n");
    zx_value log = shader_gl("glGetShaderInfoLog", zxv_list(handle));
    u_set(self, "log", zxv_concat(u_get(self, "log"), zxv_concat(start, log)));
    return zxv_number(-1);
  }
  return handle;
}

static void shader_compile(zx_value self) {
  zx_value vs = shader_compile_stage(self, 1), fs = shader_compile_stage(self, 0);
  u_set(self, "vs", vs);
  u_set(self, "fs", fs);
  u_set(self, "compiled", zxv_boolean(0));
  if (zxv_as_number(vs) == -1 || zxv_as_number(fs) == -1) {
    return;
  }
  zx_value program = shader_gl("glCreateProgram", zxv_array());
  u_number(self, "handle", -1);
  if (!zxv_as_number(program)) {
    return;
  }
  shader_gl("glAttachShader", zxv_list(program, vs));
  shader_gl("glAttachShader", zxv_list(program, fs));
  shader_gl("glLinkProgram", zxv_list(program));
  if (!shader_query(program, 35714, 0)) {
    u_set(self, "log", shader_gl("glGetProgramInfoLog", zxv_list(program)));
    return;
  }
  u_set(self, "handle", program);
  u_set(self, "compiled", zxv_boolean(1));
}

static zx_value shader_location(zx_value self, int uniform, zx_value name) {
  return shader_gl(uniform ? "glGetUniformLocation" : "glGetAttribLocation",
                   zxv_list(u_get(self, "handle"), name));
}

static void shader_scan(zx_value self, int uniform) {
  zx_value program = u_get(self, "handle"), names = zxv_array();
  zx_value table = u_get(self, uniform ? "uniforms" : "attributes");
  int n = shader_query(program, uniform ? 35718 : 35721, 0);
  zx_value size = shader_slot(), type = shader_slot();
  for (int i = 0; i < n; i++) {
    u_number(size, "value", 1);
    zx_value name = shader_gl(uniform ? "glGetActiveUniform" : "glGetActiveAttrib",
                              zxv_list(program, zxv_number(i), size, type));
    zx_value entry =
        zxv_record("location", shader_location(self, uniform, name), "size",
                   u_get(size, "value"), "type", u_get(type, "value"));
    zxv_set(table, name, entry);
    u_push(names, name);
  }
  u_set(self, uniform ? "uniformNames" : "attributeNames", names);
}

static zx_value shader_lookup(zx_value self, int uniform, zx_value name, int pedantic) {
  if (zxv_is_number(name)) {
    return name;
  }
  zx_value table = u_get(self, uniform ? "uniforms" : "attributes"),
           entry = zxv_get(table, name);
  if (!u_is_undefined(entry)) {
    return u_get(entry, "location");
  }
  zx_value location = shader_location(self, uniform, name);
  if (zxv_as_number(location) == -1 && uniform && pedantic) {
    if (!zxv_truth(u_get(self, "compiled"))) {
      shader_throw(
          "IllegalStateException",
          zxv_concat(zxv_string("An attempted fetch uniform from uncompiled shader \n"),
                     u_get(self, "log")));
    }
    shader_throw("IllegalArgumentException",
                 zxv_concat(zxv_concat(zxv_string("No uniform with name '"), name),
                            zxv_string("' in shader")));
  }
  zxv_set(
      table, name,
      zxv_record("location", location, "size", zxv_number(0), "type", zxv_number(0)));
  return location;
}

static zx_value shader_info(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op < 8) {
    zx_value entry =
        zxv_get(u_get(self, op < 4 ? "attributes" : "uniforms"), u_at(args, 0));
    int query = op % 4;
    if (query == 0) {
      return zxv_boolean(!u_is_undefined(entry));
    }
    if (u_is_undefined(entry)) {
      return zxv_number(query == 1 ? -1 : 0);
    }
    return u_get(entry, query == 1 ? "location" : query == 2 ? "type" : "size");
  }
  if (op == 8) {
    return shader_lookup(self, 1, u_at(args, 0), zxv_truth(u_at(args, 1)));
  }
  if (op == 9 && zxv_truth(u_get(self, "compiled"))) {
    u_set(self, "log",
          shader_gl("glGetProgramInfoLog", zxv_list(u_get(self, "handle"))));
  }
  static const char *const fields[] = {"log",         "compiled", "handle",
                                       "vertex",      "fragment", "attributeNames",
                                       "uniformNames"};
  return u_get(self, fields[op - 9]);
}

static void shader_remove(zx_value list, int index) {
  for (int i = index + 1; i < zxv_length(list); i++) {
    zxv_set(list, zxv_number(i - 1), u_at(list, i));
  }
  zxv_method0(list, "pop");
}

static zx_value shader_group(zx_value type, zx_value app, int create) {
  zx_value groups = u_get(type, "_groups");
  for (int i = 0; i < zxv_length(groups); i++) {
    zx_value group = u_at(groups, i);
    if (zxv_equal(u_get(group, "app"), app)) {
      return u_get(group, "programs");
    }
  }
  if (!create) {
    return zxv_null();
  }
  zx_value values = zxv_array();
  u_push(groups, zxv_record("app", app, "programs", values));
  return values;
}

static zx_value shader_managed(zx_value binding, zx_value args) {
  zx_value type = u_at(binding, 0), groups = u_get(type, "_groups");
  int op = u_int(binding, 1);
  if (op == 0) {
    zx_value values = shader_group(type, shader_service("app"), 0);
    if (u_is_null(values)) {
      contract_error("NullPointerException");
    }
    return zxv_number(zxv_length(values));
  }
  if (op == 1) {
    zx_value text = zxv_string("Managed shaders/app: { ");
    for (int i = 0; i < zxv_length(groups); i++) {
      zx_value count = zxv_number(zxv_length(u_get(u_at(groups, i), "programs")));
      text = zxv_concat(zxv_concat(text, zxv_to_string(count)), zxv_string(" "));
    }
    return zxv_concat(text, zxv_string("}"));
  }
  zx_value app = u_at(args, 0);
  for (int i = 0; i < zxv_length(groups); i++) {
    if (!zxv_equal(u_get(u_at(groups, i), "app"), app)) {
      continue;
    }
    if (op == 2) {
      shader_remove(groups, i);
    } else if (!u_is_null(shader_service("gl20"))) {
      zx_value programs = u_get(u_at(groups, i), "programs");
      for (int j = 0; j < zxv_length(programs); j++) {
        shader_compile(u_at(programs, j));
      }
    }
    break;
  }
  return zxv_undefined();
}

static zx_value shader_use(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op < 2) {
    shader_gl("glUseProgram", zxv_list(u_get(self, "handle")));
  } else if (op == 3) {
    shader_gl("glUseProgram", zxv_list(zxv_number(0)));
    shader_gl("glDeleteShader", zxv_list(u_get(self, "vs")));
    shader_gl("glDeleteShader", zxv_list(u_get(self, "fs")));
    shader_gl("glDeleteProgram", zxv_list(u_get(self, "handle")));
    zx_value group = shader_group(u_get(self, "_class"), shader_service("app"), 0);
    if (!u_is_null(group)) {
      for (int i = 0; i < zxv_length(group); i++) {
        if (zxv_equal(self, u_at(group, i))) {
          shader_remove(group, i);
          break;
        }
      }
    }
  }
  return zxv_undefined();
}

static zx_value shader_attribute(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), key = u_at(args, 0);
  int op = u_int(binding, 1);
  zx_value location = shader_lookup(self, 0, key, 0);
  if (zxv_is_string(key) && zxv_as_number(location) == -1 && op != 3) {
    return zxv_undefined();
  }
  static const char *const calls[] = {"glEnableVertexAttribArray",
                                      "glDisableVertexAttribArray",
                                      "glVertexAttribPointer", "glVertexAttrib4f"};
  zx_value call = zxv_list(location);
  for (int i = 1; i < zxv_length(args); i++) {
    u_push(call, u_at(args, i));
  }
  shader_gl(calls[op], call);
  return zxv_undefined();
}

static void shader_scalars(zx_value location, int integer, zx_value args) {
  zx_value values = zxv_list(location), first = u_at(args, 1);
  if (u_is_object(first)) {
    static const char *const xyzw[] = {"x", "y", "z", "w"}, *const rgba[] = {"r", "g",
                                                                             "b", "a"};
    int color = !u_is_undefined(u_get(first, "r"));
    for (int i = 0; i < 4; i++) {
      zx_value value = u_get(first, color ? rgba[i] : xyzw[i]);
      if (u_is_undefined(value)) {
        break;
      }
      u_push(values, value);
    }
  } else {
    for (int i = 1; i < zxv_length(args) && !u_is_undefined(u_at(args, i)); i++) {
      double value = u_at_number(args, i);
      u_push(values, zxv_number(integer ? gdx_i32(value) : (double)(float)value));
    }
  }
  static const char *const ints[] = {"glUniform1i", "glUniform2i", "glUniform3i",
                                     "glUniform4i"};
  static const char *const floats[] = {"glUniform1f", "glUniform2f", "glUniform3f",
                                       "glUniform4f"};
  int n = zxv_length(values) - 1;
  if (n < 1 || n > 4) {
    contract_error("IllegalArgumentException");
  }
  shader_gl(integer ? ints[n - 1] : floats[n - 1], values);
}

static zx_value shader_uniform(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), type = u_get(self, "_class"), data = u_at(args, 1);
  zx_value location =
      shader_lookup(self, 1, u_at(args, 0), zxv_truth(u_get(type, "pedantic")));
  int op = u_int(binding, 1);
  if (op < 2) {
    shader_scalars(location, op == 0, args);
  } else if (op < 10) {
    static const char *const arrays[] = {"glUniform1iv", "glUniform2iv", "glUniform3iv",
                                         "glUniform4iv", "glUniform1fv", "glUniform2fv",
                                         "glUniform3fv", "glUniform4fv"};
    int width = 1 + (op - 2) % 4;
    shader_gl(arrays[op - 2], zxv_list(location, zxv_number(u_int(args, 3) / width),
                                       data, u_at(args, 2)));
  } else if (op == 10) {
    zx_value values = u_get(data, "val"),
             transpose = zxv_boolean(zxv_truth(u_at(args, 2)));
    shader_gl(zxv_length(values) == 9 ? "glUniformMatrix3fv" : "glUniformMatrix4fv",
              zxv_list(location, zxv_number(1), transpose, values, zxv_number(0)));
  } else if (u_is_object(data) && u_is_function(u_get(data, "position"))) {
    zxv_method1(data, "position", zxv_number(0));
    shader_gl(op == 12 ? "glUniformMatrix3fv" : "glUniformMatrix4fv",
              zxv_list(location, u_at(args, 2), u_at(args, 3), data));
  } else {
    shader_gl("glUniformMatrix4fv", zxv_list(location, zxv_number(u_int(args, 3) / 16),
                                             zxv_boolean(0), data, u_at(args, 2)));
  }
  return zxv_undefined();
}

static zx_value shader_source(zx_value type, zx_value text, int vertex) {
  if (u_is_object(text)) {
    text = gdx_invoke(text, "readString", zxv_array());
  }
  if (u_is_null(text)) {
    shader_throw("IllegalArgumentException",
                 zxv_string(vertex ? "vertex shader must not be null"
                                   : "fragment shader must not be null"));
  }
  zx_value prefix = u_get(type, vertex ? "prependVertexCode" : "prependFragmentCode");
  return u_is_null(prefix) || !zxv_length(prefix) ? text : zxv_concat(prefix, text);
}

static zx_value shader_new(zx_value context, zx_value args) {
  zx_value type = u_get(context, "type"), self = zxv_object();
  u_set(self, "_class", type);
  u_set(self, "vertex", shader_source(type, u_at(args, 0), 1));
  u_set(self, "fragment", shader_source(type, u_at(args, 1), 0));
  u_set(self, "log", zxv_string(""));
  u_number(self, "handle", 0);
  u_set(self, "attributes", zxv_object());
  u_set(self, "uniforms", zxv_object());
  u_set(self, "attributeNames", zxv_null());
  u_set(self, "uniformNames", zxv_null());
  shader_compile(self);
  if (zxv_truth(u_get(self, "compiled"))) {
    shader_scan(self, 0);
    shader_scan(self, 1);
    u_push(shader_group(type, shader_service("app"), 1), self);
  }

  static const char *const attributes[] = {"enableVertexAttribute",
                                           "disableVertexAttribute",
                                           "setVertexAttribute", "setAttributef"};
  static const char *const uniforms[] = {
      "setUniformi",        "setUniformf",   "setUniform1iv",    "setUniform2iv",
      "setUniform3iv",      "setUniform4iv", "setUniform1fv",    "setUniform2fv",
      "setUniform3fv",      "setUniform4fv", "setUniformMatrix", "setUniformMatrix4fv",
      "setUniformMatrix3fv"};
  zx_value methods;
  if (gdx_class(self, "shader", 0, &methods)) {
    static const char *const info[] = {"hasAttribute",
                                       "getAttributeLocation",
                                       "getAttributeType",
                                       "getAttributeSize",
                                       "hasUniform",
                                       "getUniformLocation",
                                       "getUniformType",
                                       "getUniformSize",
                                       "fetchUniformLocation",
                                       "getLog",
                                       "isCompiled",
                                       "getHandle",
                                       "getVertexShaderSource",
                                       "getFragmentShaderSource",
                                       "getAttributes",
                                       "getUniforms"};
    static const char *const usage[] = {"begin", "bind", "end", "dispose"};
    for (int i = 0; i < u_count(info); i++) {
      gdx_share(methods, info[i], shader_info, i, 0);
    }
    for (int i = 0; i < u_count(usage); i++) {
      gdx_share(methods, usage[i], shader_use, i, 0);
    }
    for (int i = 0; i < u_count(attributes); i++) {
      gdx_share(methods, attributes[i], shader_attribute, i, 0);
    }
    for (int i = 0; i < u_count(uniforms); i++) {
      gdx_share(methods, uniforms[i], shader_uniform, i, 0);
    }
    gdx_identify(methods, SHADER_NAME);
  }

  return self;
}

static zx_value shader_constructor(void) {
  zx_value context = zxv_object(), type = zxv_bind(shader_new, context);
  u_set(context, "type", type);
  u_set(type, "_groups", zxv_array());
  u_set(type, "pedantic", zxv_boolean(1));
  u_set(type, "prependVertexCode", zxv_string(""));
  u_set(type, "prependFragmentCode", zxv_string(""));
  static const char *const methods[] = {"getNumManagedShaderPrograms",
                                        "getManagedStatus", "clearAllShaderPrograms",
                                        "invalidateAllShaderPrograms"};
  for (int i = 0; i < u_count(methods); i++) {
    u_set(type, methods[i], u_bind(shader_managed, type, i, 0));
  }
  return gdx_register(type, SHADER_NAME, 0, NULL);
}
#endif
