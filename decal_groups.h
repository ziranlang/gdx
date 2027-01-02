#ifndef GDX_DECAL_GROUPS_H
#define GDX_DECAL_GROUPS_H

/* What a decal batch does before and after each group of decals. */
enum {
  GROUP_DECIDE,
  GROUP_BEFORE,
  GROUP_AFTER,
  GROUP_START,
  GROUP_END,
  GROUP_SHADER,
  GROUP_GET_CAMERA,
  GROUP_SET_CAMERA,
  GROUP_DISPOSE
};

static const char *group_methods[] = {"decideGroup",  "beforeGroup", "afterGroup",
                                      "beforeGroups", "afterGroups", "getGroupShader",
                                      "getCamera",    "setCamera",   "dispose"};

static zx_value group_far_first(zx_value self, zx_value args) {
  zx_value eye = u_get(decal_need(u_get(self, "_camera")), "position");
  float near = zxv_as_number(
            zxv_method1(eye, "dst", zxv_method0(u_at(args, 0), "getPosition"))),
        far = zxv_as_number(
            zxv_method1(eye, "dst", zxv_method0(u_at(args, 1), "getPosition")));
  return zxv_number((far > near) - (far < near));
}

static zx_value group_low_first(zx_value self, zx_value args) {
  float a = zxv_as_number(zxv_method0(u_at(args, 0), "getZ")),
        b = zxv_as_number(zxv_method0(u_at(args, 1), "getZ"));
  return zxv_number(a == b ? 0 : a - b < 0 ? -1 : 1);
}

/* Puts decals with the same material next to each other. */
static void group_materials(zx_value contents) {
  zx_value groups = zxv_call0(zxv_import("./collections.c", "ObjectMap"));
  for (int i = 0; i < decal_size(contents); i++) {
    zx_value decal = decal_item(contents, i),
             material = zxv_method0(decal, "getMaterial");
    zx_value list = zxv_method1(groups, "get", material);
    if (u_is_null(list) || u_is_undefined(list)) {
      list = decal_list();
      zxv_method2(groups, "put", material, list);
    }
    zxv_method1(list, "add", decal);
  }
  zxv_method0(contents, "clear");
  zx_value lists = zxv_method0(zxv_method0(groups, "values"), "toArray");
  for (int i = 0; i < decal_size(lists); i++) {
    zxv_method1(contents, "addAll", decal_item(lists, i));
  }
}

static void group_begin(zx_value self, int blend, zx_value contents) {
  zx_value sorter = u_get(self, "_sorter");
  int camera = !u_is_undefined(u_get(self, "_shader"));
  if (!blend) {
    if (camera) {
      group_materials(contents);
    }
    return;
  }
  zx_value compare = u_is_function(sorter) ? zxv_record("compare", sorter) : sorter;
  if (!camera) {
    zxv_method1(contents, "sort", compare);
  }
  decal_gl1("glEnable", 3042);
  decal_gl("glDepthMask", zxv_list(zxv_boolean(0)));
  if (camera) {
    zxv_method1(contents, "sort", compare);
  }
}

static void group_finish(int camera) {
  if (camera) {
    decal_gl1("glDisable", 3042);
  }
  decal_gl("glDepthMask", zxv_list(zxv_boolean(1)));
  if (!camera) {
    decal_gl1("glDisable", 3042);
  }
}

static zx_value group_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), shader = u_get(self, "_shader");
  int camera = !u_is_undefined(shader), blend = u_int(args, 0) == 1;
  int target = camera ? 2929 : 3553;
  switch (u_int(binding, 1)) {
  case GROUP_DECIDE:
    return zxv_number(
        !zxv_truth(zxv_method0(zxv_method0(u_at(args, 0), "getMaterial"), "isOpaque")));
  case GROUP_BEFORE:
    group_begin(self, blend, u_at(args, 1));
    break;
  case GROUP_AFTER:
    if (blend) {
      group_finish(camera);
    }
    break;
  case GROUP_START:
    decal_gl1("glEnable", target);
    if (camera) {
      zxv_method0(shader, "bind");
      zxv_method2(shader, "setUniformMatrix", zxv_string("u_projectionViewMatrix"),
                  u_get(decal_need(u_get(self, "_camera")), "combined"));
      zxv_method2(shader, "setUniformi", zxv_string("u_texture"), zxv_number(0));
    }
    break;
  case GROUP_END:
    decal_gl1("glDisable", target);
    break;
  case GROUP_SHADER:
    return camera ? shader : zxv_null();
  case GROUP_GET_CAMERA:
    return u_get(self, "_camera");
  case GROUP_SET_CAMERA:
    u_set(self, "_camera", u_at(args, 0));
    break;
  case GROUP_DISPOSE:
    zxv_method0(shader, "dispose");
    break;
  }
  return zxv_undefined();
}

static const char group_vertex[] =
    "attribute vec4 a_position;\n"
    "attribute vec4 a_color;\n"
    "attribute vec2 a_texCoord0;\n"
    "uniform mat4 u_projectionViewMatrix;\n"
    "varying vec4 v_color;\n"
    "varying vec2 v_texCoords;\n"
    "\n"
    "void main()\n"
    "{\n"
    "   v_color = a_color;\n"
    "   v_color.a = v_color.a * (255.0/254.0);\n"
    "   v_texCoords = a_texCoord0;\n"
    "   gl_Position =  u_projectionViewMatrix * a_position;\n"
    "}\n";
static const char group_fragment[] =
    "#ifdef GL_ES\n"
    "precision mediump float;\n"
    "#endif\n"
    "varying vec4 v_color;\n"
    "varying vec2 v_texCoords;\n"
    "uniform sampler2D u_texture;\n"
    "void main()\n"
    "{\n"
    "  gl_FragColor = v_color * texture2D(u_texture, v_texCoords);\n"
    "}";

static zx_value group_make(zx_value self, int count, const char *name) {
  zx_value methods;
  if (gdx_class(self, "group", count, &methods)) {
    for (int i = 0; i < count; i++) {
      gdx_share(methods, group_methods[i], group_call, i, 0);
    }
    gdx_implement(methods, DECALS "GroupStrategy");
  }

  return gdx_identify(self, name);
}

static zx_value group_camera_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("_camera", u_at(args, 0));
  zx_value shader = zxv_call2(zxv_import("./contracts.c", "ShaderProgram"),
                              zxv_string(group_vertex), zxv_string(group_fragment));
  if (!zxv_truth(zxv_method0(shader, "isCompiled"))) {
    zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                         zxv_concat(zxv_string("couldn't compile shader: "),
                                    zxv_method0(shader, "getLog")),
                         "cause", zxv_null()));
  }
  u_set(self, "_shader", shader);
  u_set(self, "_sorter",
        gdx_count(args) > 1 ? u_at(args, 1) : zxv_bind(group_far_first, self));
  gdx_implement(self, "com.badlogic.gdx.utils.Disposable");
  return group_make(self, GROUP_DISPOSE + 1, DECALS "CameraGroupStrategy");
}

static zx_value group_simple_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "_sorter", group_low_first);
  }
  zxv_set_prototype(self, methods);

  return group_make(self, GROUP_SHADER + 1, DECALS "SimpleOrthoGroupStrategy");
}

enum { PLUG_BEFORE, PLUG_AFTER, PLUG_IN, PLUG_OUT };

static zx_value plug_call(zx_value binding, zx_value args) {
  zx_value plugs = u_at(binding, 0), group = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case PLUG_BEFORE:
    gdx_invoke(decal_need(zxv_method1(plugs, "get", group)), "beforeGroup",
               zxv_list(u_at(args, 1)));
    break;
  case PLUG_AFTER:
    gdx_invoke(decal_need(zxv_method1(plugs, "get", group)), "afterGroup", zxv_array());
    break;
  case PLUG_IN:
    zxv_method2(plugs, "put", u_at(args, 1), group);
    break;
  case PLUG_OUT:
    return zxv_method1(plugs, "remove", group);
  }
  return zxv_undefined();
}

/* Assign the other methods of GroupStrategy to an object of this class. */
static zx_value plug_new(zx_value context, zx_value args) {
  zx_value self = zxv_object(),
           plugs = zxv_call0(zxv_import("./collections.c", "IntMap"));
  static const char *const names[] = {"beforeGroup", "afterGroup", "plugIn", "unPlug"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(plug_call, plugs, i, 0));
  }
  gdx_implement(self, DECALS "GroupStrategy");
  return gdx_identify(self, DECALS "PluggableGroupStrategy");
}
#endif
