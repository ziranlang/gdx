#ifndef GDX_IMMEDIATE_MODE_H
#define GDX_IMMEDIATE_MODE_H
#define GLUTILS "com.badlogic.gdx.graphics.glutils."

/* ImmediateModeRenderer20 collects packed vertices and draws them through the
 * installed GL20 service. The buffer keeps its values between batches, as the
 * reused array does in libGDX. */
enum {
  IMM_BEGIN,
  IMM_COLOR,
  IMM_TEXTURE,
  IMM_NORMAL,
  IMM_VERTEX,
  IMM_FLUSH,
  IMM_END,
  IMM_SET_SHADER,
  IMM_SHADER,
  IMM_VERTICES,
  IMM_LIMIT,
  IMM_DISPOSE
};

static void shape_error(const char *name, zx_value message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message));
}

static zx_value imm_gl(const char *method, zx_value args) {
  zx_value driver = u_get(zxv_import("./services.c", "services"), "gl20");
  if (u_is_null(driver) || u_is_undefined(driver)) {
    shape_error("NullPointerException", zxv_string("Gdx.gl20 is null"));
  }
  return zxv_call_receiver(u_get(driver, method), driver, args);
}

static void imm_store(zx_value self, int index, double value) {
  zx_value data = u_get(self, "data");
  if (index < 0 || index >= u_num(self, "limit") * u_num(self, "size")) {
    shape_error(
        "ArrayIndexOutOfBoundsException",
        zxv_concat(zxv_string("Vertex index "), zxv_to_string(zxv_number(index))));
  }
  while (zxv_length(data) <= index) {
    u_push(data, zxv_number(0));
  }
  zxv_set(data, zxv_number(index), zxv_number((float)value));
}

static void imm_color(zx_value self, double bits) {
  imm_store(self, u_num(self, "used") + u_num(self, "colorAt"), bits);
}

static void imm_vertex(zx_value self, float x, float y, float z) {
  int at = u_num(self, "used");
  imm_store(self, at, x);
  imm_store(self, at + 1, y);
  imm_store(self, at + 2, z);
  /* Attributes nobody set are zero until a batch writes them. */
  while (zxv_length(u_get(self, "data")) < at + u_num(self, "size")) {
    u_push(u_get(self, "data"), zxv_number(0));
  }
  u_number(self, "coords", 0);
  u_number(self, "used", at + u_num(self, "size"));
  u_number(self, "count", u_num(self, "count") + 1);
}

static void imm_attributes(zx_value self, zx_value shader, int bind) {
  zx_value list = u_get(self, "attributes");
  zx_value stride = zxv_number(u_num(self, "size") * 4);
  for (int i = 0; i < zxv_length(list); i++) {
    zx_value item = u_at(list, i), name = u_at(item, 0);
    if (!bind) {
      zxv_method1(shader, "disableVertexAttribute", name);
      continue;
    }
    zx_value location = zxv_method1(shader, "getAttributeLocation", name);
    if (zxv_as_number(location) < 0) {
      continue;
    }
    zxv_method1(shader, "enableVertexAttribute", location);
    zxv_call(u_get(shader, "setVertexAttribute"),
             zxv_list(location, u_at(item, 1), u_at(item, 2), u_at(item, 3), stride,
                      u_at(item, 4)));
  }
}

static void imm_flush(zx_value self) {
  int used = u_num(self, "used"), count = u_num(self, "count");
  if (!count) {
    return;
  }
  zx_value shader = u_get(self, "shader"), data = u_get(self, "data"),
           target = zxv_number(34962), values = zxv_array();
  if (u_is_null(shader)) {
    shape_error("NullPointerException", zxv_string("shader is null"));
  }
  zxv_method0(shader, "bind");
  zxv_method2(shader, "setUniformMatrix", zxv_string("u_projModelView"),
              u_get(self, "matrix"));
  for (int i = 0; i < u_num(self, "textures"); i++) {
    zxv_method2(shader, "setUniformi",
                zxv_concat(zxv_string("u_sampler"), zxv_to_string(zxv_number(i))),
                zxv_number(i));
  }
  for (int i = 0; i < used; i++) {
    u_push(values, u_at(data, i));
  }
  imm_gl("glBindBuffer", zxv_list(target, u_get(self, "vertexBuffer")));
  imm_gl("glBufferData",
         zxv_list(target, zxv_number(used * 4), values, zxv_number(35048)));
  imm_attributes(self, shader, 1);
  imm_gl("glDrawArrays",
         zxv_list(u_get(self, "type"), zxv_number(0), zxv_number(count)));
  imm_attributes(self, shader, 0);
  imm_gl("glBindBuffer", zxv_list(target, zxv_number(0)));
  u_number(self, "coords", 0);
  u_number(self, "used", 0);
  u_number(self, "count", 0);
}

static void imm_begin(zx_value self, zx_value matrix, zx_value type) {
  zxv_method1(u_get(self, "matrix"), "set", matrix);
  u_set(self, "type", type);
}

static void imm_dispose(zx_value self) {
  zx_value shader = u_get(self, "shader");
  if (zxv_truth(u_get(self, "owns")) && !u_is_null(shader)) {
    zxv_method0(shader, "dispose");
  }
  const int targets[] = {34962, 34963};
  const char *buffers[] = {"vertexBuffer", "indexBuffer"};
  for (int i = 0; i < 2; i++) {
    imm_gl("glBindBuffer", zxv_list(zxv_number(targets[i]), zxv_number(0)));
    imm_gl("glDeleteBuffer", zxv_list(u_get(self, buffers[i])));
    u_number(self, buffers[i], 0);
  }
}

static double imm_bits(zx_value args) {
  zx_value first = u_at(args, 0);
  if (u_is_object(first)) {
    return zxv_as_number(zxv_method0(first, "toFloatBits"));
  }
  if (zxv_length(args) < 4 || u_is_undefined(u_at(args, 1))) {
    return zxv_as_number(first);
  }
  return zxv_as_number(
      zxv_call(u_get(zxv_import("./color.c", "Color"), "toFloatBits"), args));
}

static zx_value imm_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), used = u_num(self, "used");
  if (op == IMM_BEGIN) {
    imm_begin(self, u_at(args, 0), zxv_number(u_int(args, 1)));
  } else if (op == IMM_COLOR) {
    imm_color(self, imm_bits(args));
  } else if (op == IMM_TEXTURE) {
    int coords = u_num(self, "coords"), at = used + u_num(self, "textureAt") + coords;
    imm_store(self, at, u_at_number(args, 0));
    imm_store(self, at + 1, u_at_number(args, 1));
    u_number(self, "coords", coords + 2);
  } else if (op == IMM_NORMAL) {
    for (int i = 0; i < 3; i++) {
      imm_store(self, used + u_num(self, "normalAt") + i, u_at_number(args, i));
    }
  } else if (op == IMM_VERTEX) {
    imm_vertex(self, u_at_number(args, 0), u_at_number(args, 1), u_at_number(args, 2));
  } else if (op == IMM_FLUSH || op == IMM_END) {
    imm_flush(self);
  } else if (op == IMM_SET_SHADER) {
    if (zxv_truth(u_get(self, "owns"))) {
      zxv_method0(u_get(self, "shader"), "dispose");
    }
    u_set(self, "shader", u_at(args, 0));
    u_set(self, "owns", zxv_boolean(0));
  } else if (op == IMM_DISPOSE) {
    imm_dispose(self);
  } else {
    return u_get(self, op == IMM_SHADER     ? "shader"
                       : op == IMM_VERTICES ? "count"
                                            : "limit");
  }
  return zxv_undefined();
}

static zx_value imm_text(zx_value text, const char *more) {
  return zxv_concat(text, zxv_string(more));
}

/* Appends "before", the texture number and "after" for each unit. */
static zx_value imm_units(zx_value text, int units, const char *before,
                          const char *middle, const char *after) {
  for (int i = 0; i < units; i++) {
    zx_value unit = zxv_to_string(zxv_number(i));
    text = zxv_concat(imm_text(text, before), unit);
    if (middle) {
      text = zxv_concat(imm_text(text, middle), unit);
    }
    text = imm_text(text, after);
  }
  return text;
}

static zx_value imm_vertex_source(int normals, int colors, int units) {
  zx_value text = zxv_string("attribute vec4 a_position;\n");
  text = imm_text(text, normals ? "attribute vec3 a_normal;\n" : "");
  text = imm_text(text, colors ? "attribute vec4 a_color;\n" : "");
  text = imm_units(text, units, "attribute vec2 a_texCoord", 0, ";\n");
  text = imm_text(text, "uniform mat4 u_projModelView;\n");
  text = imm_text(text, colors ? "varying vec4 v_col;\n" : "");
  text = imm_units(text, units, "varying vec2 v_tex", 0, ";\n");
  text =
      imm_text(text, "void main() {\n   gl_Position = u_projModelView * a_position;\n");
  text = imm_text(text,
                  colors ? "   v_col = a_color;\n   v_col.a *= 255.0 / 254.0;\n" : "");
  text = imm_units(text, units, "   v_tex", " = a_texCoord", ";\n");
  return imm_text(text, "   gl_PointSize = 1.0;\n}\n");
}

static zx_value imm_fragment_source(int colors, int units) {
  zx_value text = zxv_string("#ifdef GL_ES\nprecision mediump float;\n#endif\n");
  text = imm_text(text, colors ? "varying vec4 v_col;\n" : "");
  text = imm_units(text, units, "varying vec2 v_tex", ";\nuniform sampler2D u_sampler",
                   ";\n");
  text = imm_text(text, "void main() {\n   gl_FragColor = ");
  text = imm_text(text, colors ? "v_col" : "vec4(1, 1, 1, 1)");
  text = imm_text(text, units ? " * " : "");
  text = imm_units(text, units - 1, " texture2D(u_sampler", ",  v_tex", ") *");
  if (units) {
    zx_value last = zxv_to_string(zxv_number(units - 1));
    text = zxv_concat(imm_text(text, " texture2D(u_sampler"), last);
    text = imm_text(zxv_concat(imm_text(text, ",  v_tex"), last), ")");
  }
  return imm_text(text, ";\n}");
}

static zx_value imm_default_shader(zx_value unused, zx_value args) {
  int normals = zxv_truth(u_at(args, 0)), colors = zxv_truth(u_at(args, 1)),
      units = u_int(args, 2);
  zx_value program = zxv_call2(zxv_import("./contracts.c", "ShaderProgram"),
                               imm_vertex_source(normals, colors, units),
                               imm_fragment_source(colors, units));
  if (!zxv_truth(zxv_method0(program, "isCompiled"))) {
    shape_error("GdxRuntimeException",
                zxv_concat(zxv_string("Error compiling shader: "),
                           zxv_method0(program, "getLog")));
  }
  return program;
}

static void imm_attribute(zx_value self, zx_value name, int count, int type) {
  int size = u_num(self, "size");
  u_push(u_get(self, "attributes"),
         zxv_list(name, zxv_number(count), zxv_number(type), zxv_boolean(type == 5121),
                  zxv_number(size * 4)));
  u_number(self, "size", size + (type == 5121 ? 1 : count));
}

static zx_value imm_new(zx_value unused, zx_value args) {
  int n = zxv_length(args);
  while (n && u_is_undefined(u_at(args, n - 1))) {
    n--;
  }
  int first = n > 3, normals = zxv_truth(u_at(args, first)),
      colors = zxv_truth(u_at(args, first + 1)), units = u_int(args, first + 2);
  zx_value self = zxv_record("limit", zxv_number(first ? u_int(args, 0) : 5000), "used",
                             zxv_number(0), "count", zxv_number(0), "coords",
                             zxv_number(0), "data", zxv_array());
  u_set(self, "owns", zxv_boolean(n < 5));
  u_set(self, "shader",
        n < 5 ? imm_default_shader(zxv_null(),
                                   zxv_list(zxv_boolean(normals), zxv_boolean(colors),
                                            zxv_number(units)))
              : u_at(args, 4));
  u_set(self, "attributes", zxv_array());
  u_number(self, "size", 0);
  u_number(self, "textures", units);
  imm_attribute(self, zxv_string("a_position"), 3, 5126);
  u_number(self, "normalAt", normals ? 3 : 0);
  if (normals) {
    imm_attribute(self, zxv_string("a_normal"), 3, 5126);
  }
  u_number(self, "colorAt", colors ? u_num(self, "size") : 0);
  if (colors) {
    imm_attribute(self, zxv_string("a_color"), 4, 5121);
  }
  u_number(self, "textureAt", units ? u_num(self, "size") : 0);
  for (int i = 0; i < units; i++) {
    imm_attribute(self,
                  zxv_concat(zxv_string("a_texCoord"), zxv_to_string(zxv_number(i))), 2,
                  5126);
  }
  u_set(self, "matrix", zxv_call0(zxv_import("./math.c", "Matrix4")));
  u_number(self, "type", 0);
  u_set(self, "vertexBuffer", imm_gl("glGenBuffer", zxv_array()));
  u_set(self, "indexBuffer", imm_gl("glGenBuffer", zxv_array()));
  const char *names[] = {
      "begin", "color",     "texCoord",  "normal",         "vertex",         "flush",
      "end",   "setShader", "getShader", "getNumVertices", "getMaxVertices", "dispose"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(imm_method, self, i, 0));
  }
  gdx_implement(self, GLUTILS "ImmediateModeRenderer");
  return gdx_identify(self, GLUTILS "ImmediateModeRenderer20");
}
#endif
