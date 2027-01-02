#ifndef GDX_SHADER_BASE_H
#define GDX_SHADER_BASE_H

/* BaseShader keeps a list of uniforms with an optional check and setter for each.
 * Global setters run once in begin(), local ones run for every renderable. */
#define G3D "com.badlogic.gdx.graphics.g3d."
#define SHADERS G3D "shaders."

enum { SHADER_BASE, SHADER_DEFAULT, SHADER_DEPTH };

static void draw_error(const char *name, zx_value message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message));
}

static void draw_fail(const char *message) {
  draw_error("GdxRuntimeException", zxv_string(message));
}

static zx_value draw_need(zx_value value) {
  if (u_is_null(value) || u_is_undefined(value)) {
    draw_error("NullPointerException", zxv_null());
  }
  return value;
}

static zx_value draw_service(const char *key) {
  return draw_need(u_get(zxv_import("./services.c", "services"), key));
}

static zx_value draw_gl(const char *method, zx_value args) {
  return gdx_invoke(draw_service("gl"), method, args);
}

static zx_value draw_item(zx_value list, int index) {
  return u_at(u_get(list, "items"), index);
}

static zx_value draw_array(void) {
  return zxv_call0(zxv_import("./collections.c", "Array"));
}

static zx_value draw_text(zx_value start, const char *more) {
  return zxv_concat(start, zxv_string(more));
}

static zx_value draw_text_number(zx_value start, double number) {
  return zxv_concat(start, zxv_to_string(zxv_number(number)));
}

/* A present mask bit pattern, as the masks of attributes and layouts are Java longs. */
static int mask_has(int64_t mask, int64_t flag) {
  return (mask & flag) == flag;
}

static int64_t draw_mask(zx_value set) {
  return gdx_long(zxv_as_number(gdx_invoke(set, "getMask", zxv_array())));
}

static zx_value attribute_value(zx_value set, zx_value type) {
  return gdx_invoke(set, "get", zxv_list(type));
}

static int attribute_has(zx_value set, zx_value type) {
  return zxv_truth(gdx_invoke(set, "has", zxv_list(type)));
}

/* The environment comes first, so that a material replaces its attributes. */
static void attributes_combine(zx_value set, zx_value renderable) {
  gdx_invoke(set, "clear", zxv_array());
  static const char *const keys[] = {"environment", "material"};
  for (int i = 0; i < 2; i++) {
    zx_value source = u_get(renderable, keys[i]);
    if (!u_is_null(source)) {
      gdx_invoke(set, "set", zxv_list(source));
    }
  }
}

static int uniform_find(zx_value self, zx_value alias) {
  zx_value names = u_get(self, "_uniforms");
  for (int i = 0; i < zxv_length(names); i++) {
    if (zxv_equal(u_at(names, i), alias)) {
      return i;
    }
  }
  return -1;
}

static int uniform_register(zx_value self, zx_value alias, zx_value validator,
                            zx_value setter) {
  if (!u_is_null(u_get(self, "_locations"))) {
    draw_fail("Cannot register an uniform after initialization");
  }
  int at = uniform_find(self, alias);
  if (at < 0) {
    at = zxv_length(u_get(self, "_uniforms"));
    u_push(u_get(self, "_uniforms"), alias);
  }
  zxv_set(u_get(self, "_validators"), zxv_number(at), validator);
  zxv_set(u_get(self, "_setters"), zxv_number(at), setter);
  return at;
}

/* The first argument is a name or a Uniform, which is its own validator. */
static int uniform_add(zx_value self, zx_value args) {
  zx_value first = draw_need(u_at(args, 0)), validator = zxv_null(),
           setter = zxv_null();
  if (u_is_object(first)) {
    validator = first;
    first = u_get(first, "alias");
  }
  for (int i = 1; i < gdx_count(args); i++) {
    zx_value item = u_at(args, i);
    if (u_is_object(item)) {
      if (u_is_function(u_get(item, "validate"))) {
        validator = item;
      } else {
        setter = item;
      }
    }
  }
  return uniform_register(self, first, validator, setter);
}

static int uniform_loc(zx_value self, int id) {
  if (id < 0) {
    return -1;
  }
  zx_value locations = draw_need(u_get(self, "_locations"));
  return id < zxv_length(locations) ? u_int(locations, id) : -1;
}

/* Returns the location of a uniform that a set() call names. */
static int uniform_slot(zx_value self, int id) {
  zx_value locations = draw_need(u_get(self, "_locations"));
  if (id < 0 || id >= zxv_length(locations)) {
    draw_error("ArrayIndexOutOfBoundsException", zxv_null());
  }
  return u_int(locations, id);
}

static void program_call(zx_value self, const char *name, zx_value args) {
  gdx_invoke(draw_need(u_get(self, "program")), name, args);
}

static int uniform_floats(zx_value self, int id, zx_value values) {
  int location = uniform_slot(self, id);
  if (location < 0) {
    return 0;
  }
  zx_value args = zxv_list(zxv_number(location));
  for (int i = 0; i < zxv_length(values); i++) {
    u_push(args, u_at(values, i));
  }
  program_call(self, "setUniformf", args);
  return 1;
}

static int uniform_int(zx_value self, int id, zx_value value) {
  int location = uniform_slot(self, id);
  if (location >= 0) {
    program_call(self, "setUniformi", zxv_list(zxv_number(location), value));
  }
  return location >= 0;
}

static int uniform_matrix(zx_value self, int id, zx_value value) {
  int location = uniform_slot(self, id);
  if (location >= 0) {
    program_call(self, "setUniformMatrix",
                 zxv_list(zxv_number(location), draw_need(value)));
  }
  return location >= 0;
}

static zx_value texture_unit(zx_value self, zx_value texture) {
  zx_value context = draw_need(u_get(self, "context"));
  return gdx_invoke(draw_need(u_get(context, "textureBinder")), "bind",
                    zxv_list(texture));
}

/* Whole numbers do not say if they were an int or a float in the source, so the
 * type of the active uniform chooses the call: ints, booleans and samplers. */
static int uniform_whole(zx_value self, int id) {
  int type =
      zxv_as_number(gdx_invoke(draw_need(u_get(self, "program")), "getUniformType",
                               zxv_list(u_at(u_get(self, "_uniforms"), id))));
  return (type >= 5120 && type <= 5125) || (type >= 35667 && type <= 35673) ||
         (type >= 35678 && type <= 35682) || (type >= 36289 && type <= 36311);
}

static int uniform_assign(zx_value self, zx_value args) {
  int id = u_int(args, 0), location = uniform_slot(self, id);
  if (location < 0) {
    return 0;
  }
  zx_value first = u_at(args, 1);
  if (zxv_is_number(first)) {
    zx_value values = zxv_list(zxv_number(location));
    for (int i = 1; i < gdx_count(args); i++) {
      u_push(values, u_at(args, i));
    }
    gdx_invoke(u_get(self, "program"),
               uniform_whole(self, id) ? "setUniformi" : "setUniformf", values);
    return 1;
  }
  draw_need(first);
  if (!u_is_undefined(u_get(first, "val"))) {
    return uniform_matrix(self, id, first);
  }
  if (!u_is_undefined(u_get(first, "glTarget")) ||
      !u_is_undefined(u_get(first, "magFilter"))) {
    return uniform_int(self, id, texture_unit(self, first));
  }
  return uniform_floats(self, id, zxv_list(first));
}

static zx_value location_list(zx_value table, zx_value layout) {
  zx_value out = zxv_array();
  int n = zxv_as_number(zxv_method0(layout, "size"));
  for (int i = 0; i < n; i++) {
    zx_value attr = zxv_method1(layout, "get", zxv_number(i)),
             location = zxv_get(table, zxv_to_string(zxv_method0(attr, "getKey")));
    u_push(out, u_is_undefined(location) ? zxv_number(-1) : location);
  }
  return out;
}

static void location_scan(zx_value self, zx_value table, zx_value layout) {
  int n = zxv_as_number(zxv_method0(layout, "size"));
  for (int i = 0; i < n; i++) {
    zx_value attr = zxv_method1(layout, "get", zxv_number(i));
    zx_value location = gdx_invoke(u_get(self, "program"), "getAttributeLocation",
                                   zxv_list(u_get(attr, "alias")));
    if (zxv_as_number(location) >= 0) {
      zxv_set(table, zxv_to_string(zxv_method0(attr, "getKey")), location);
    }
  }
}

static zx_value draw_mesh(zx_value renderable) {
  return draw_need(u_get(u_get(renderable, "meshPart"), "mesh"));
}

static void shader_init(zx_value self, zx_value program, zx_value renderable) {
  if (!u_is_null(u_get(self, "_locations"))) {
    draw_fail("Already initialized");
  }
  if (!zxv_truth(gdx_invoke(draw_need(program), "isCompiled", zxv_array()))) {
    draw_error("GdxRuntimeException", gdx_invoke(program, "getLog", zxv_array()));
  }
  u_set(self, "program", program);
  zx_value names = u_get(self, "_uniforms"), checks = u_get(self, "_validators"),
           setters = u_get(self, "_setters"), locations = zxv_array();
  gdx_extend(locations, zxv_length(names), zxv_number(0));
  u_set(self, "_locations", locations);
  for (int i = 0; i < zxv_length(names); i++) {
    zx_value id = zxv_number(i), check = u_at(checks, i), setter = u_at(setters, i);
    double location = -1;
    if (u_is_null(check) ||
        zxv_truth(gdx_invoke(check, "validate", zxv_list(self, id, renderable)))) {
      location = zxv_as_number(gdx_invoke(program, "fetchUniformLocation",
                                          zxv_list(u_at(names, i), zxv_boolean(0))));
      if (location >= 0 && !u_is_null(setter)) {
        int global = zxv_truth(gdx_invoke(setter, "isGlobal", zxv_list(self, id)));
        u_push(u_get(self, global ? "_global" : "_local"), id);
      }
    }
    zxv_set(locations, id, zxv_number(location));
    if (location < 0) {
      zxv_set(checks, id, zxv_null());
      zxv_set(setters, id, zxv_null());
    }
  }
  if (!u_is_null(renderable)) {
    zx_value mesh = draw_mesh(renderable),
             instanced = zxv_method0(mesh, "getInstancedAttributes");
    location_scan(self, u_get(self, "_attributes"),
                  zxv_method0(mesh, "getVertexAttributes"));
    if (!u_is_null(instanced)) {
      location_scan(self, u_get(self, "_instanced"), instanced);
    }
  }
}

static void shader_apply(zx_value self, int global, zx_value renderable,
                         zx_value combined) {
  zx_value ids = u_get(self, global ? "_global" : "_local"),
           setters = u_get(self, "_setters");
  for (int i = 0; i < zxv_length(ids); i++) {
    zx_value setter = zxv_get(setters, u_at(ids, i));
    if (!u_is_null(setter)) {
      gdx_invoke(setter, "set", zxv_list(self, u_at(ids, i), renderable, combined));
    }
  }
}

static void shader_begin(zx_value self, zx_value camera, zx_value context) {
  u_set(self, "camera", camera);
  u_set(self, "context", context);
  program_call(self, "bind", zxv_array());
  u_set(self, "_mesh", zxv_null());
  shader_apply(self, 1, zxv_null(), zxv_null());
}

static void shader_release(zx_value self) {
  zx_value mesh = u_get(self, "_mesh");
  if (!u_is_null(mesh)) {
    zxv_method3(mesh, "unbind", u_get(self, "program"), u_get(self, "_places"),
                u_get(self, "_instancePlaces"));
  }
}

static void shader_render(zx_value self, zx_value renderable, zx_value combined) {
  shader_apply(self, 0, renderable, combined);
  zx_value mesh = draw_mesh(renderable);
  if (!zxv_equal(u_get(self, "_mesh"), mesh)) {
    shader_release(self);
    u_set(self, "_mesh", mesh);
    zx_value instanced = zxv_method0(mesh, "getInstancedAttributes"),
             places = zxv_null();
    u_set(self, "_places",
          location_list(u_get(self, "_attributes"),
                        zxv_method0(mesh, "getVertexAttributes")));
    if (!u_is_null(instanced)) {
      places = location_list(u_get(self, "_instanced"), instanced);
      u_set(self, "_instancePlaces", places);
    }
    zxv_method3(mesh, "bind", u_get(self, "program"), u_get(self, "_places"), places);
  }
  zxv_method2(u_get(renderable, "meshPart"), "render", u_get(self, "program"),
              zxv_boolean(0));
}

/* Overloads of render(): one argument combines the attributes first. */
static void shader_draw(zx_value self, zx_value renderable) {
  zx_value world = u_get(draw_need(renderable), "worldTransform"),
           combined = u_get(self, "_combined");
  if (zxv_as_number(zxv_method0(world, "det3x3")) == 0) {
    return;
  }
  attributes_combine(combined, renderable);
  gdx_invoke(self, "render", zxv_list(renderable, combined));
}

static void shader_dispose(zx_value self) {
  u_set(self, "program", zxv_null());
  static const char *const lists[] = {"_uniforms", "_validators", "_setters", "_local",
                                      "_global"};
  for (int i = 0; i < u_count(lists); i++) {
    u_set(self, lists[i], zxv_array());
  }
  u_set(self, "_locations", zxv_null());
}

enum {
  BASE_REGISTER,
  BASE_ID,
  BASE_ALIAS,
  BASE_INIT,
  BASE_BEGIN,
  BASE_RENDER,
  BASE_END,
  BASE_DISPOSE,
  BASE_HAS,
  BASE_LOC,
  BASE_SET
};

static zx_value shader_base_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case BASE_REGISTER:
    return zxv_number(uniform_add(self, args));
  case BASE_ID:
    return zxv_number(uniform_find(self, first));
  case BASE_ALIAS: {
    zx_value names = u_get(self, "_uniforms");
    int id = u_int(args, 0);
    if (id < 0 || id >= zxv_length(names)) {
      draw_error("IndexOutOfBoundsException", zxv_null());
    }
    return u_at(names, id);
  }
  case BASE_INIT:
    shader_init(self, first, u_at(args, 1));
    break;
  case BASE_BEGIN:
    shader_begin(self, first, u_at(args, 1));
    break;
  case BASE_RENDER:
    if (gdx_count(args) == 1) {
      shader_draw(self, first);
    } else {
      shader_render(self, first, u_at(args, 1));
    }
    break;
  case BASE_END:
    shader_release(self);
    u_set(self, "_mesh", zxv_null());
    break;
  case BASE_DISPOSE:
    shader_dispose(self);
    break;
  case BASE_HAS:
    return zxv_boolean(uniform_loc(self, u_int(args, 0)) >= 0);
  case BASE_LOC:
    return zxv_number(uniform_loc(self, u_int(args, 0)));
  case BASE_SET:
    return zxv_boolean(uniform_assign(self, args));
  }
  return zxv_undefined();
}

/* An app adds init, canRender and compareTo to a BaseShader, or replaces any of
 * the other methods, by assigning them to the object. */
static zx_value shader_base_new(zx_value context, zx_value args) {
  zx_value places = zxv_array();
  gdx_extend(places, 16, zxv_number(0));
  zx_value self =
      zxv_record("program", zxv_null(), "context", zxv_null(), "camera", zxv_null(),
                 "_mesh", zxv_null(), "_locations", zxv_null(), "_combined",
                 zxv_call0(zxv_import("./records.c", "Attributes")), "_attributes",
                 zxv_object(), "_instanced", zxv_object());
  u_set(self, "_places", places);
  u_set(self, "_instancePlaces", places);
  static const char *const lists[] = {"_uniforms", "_validators", "_setters", "_local",
                                      "_global"};
  for (int i = 0; i < u_count(lists); i++) {
    u_set(self, lists[i], zxv_array());
  }

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"register", "getUniformID", "getUniformAlias",
                                        "init",     "begin",        "render",
                                        "end",      "dispose",      "has",
                                        "loc",      "set"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], shader_base_method, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_implement(methods, G3D "Shader");
    gdx_identify(methods, SHADERS "BaseShader");
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
