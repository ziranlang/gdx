#ifndef GDX_PARTICLE_SHADER_H
#define GDX_PARTICLE_SHADER_H
#include "particle_sources.h"

/* ParticleShader draws the particles of a batch as flat images or as points. */
#define PARTICLES "com.badlogic.gdx.graphics.g3d.particles."
#define PARTICLE_SHADER PARTICLES "ParticleShader"
#define SHADER_BASE_NAME "com.badlogic.gdx.graphics.g3d.shaders.BaseShader"

enum {
  EYE_RIGHT,
  EYE_UP,
  EYE_BACK,
  EYE_PLACE,
  EYE_SCREEN,
  EYE_VIEW,
};

static const char *eye_setters[] = {"cameraRight",        "cameraUp",
                                    "cameraInvDirection", "cameraPosition",
                                    "screenWidth",        "worldViewTrans"};

static void px_fail(const char *name, zx_value message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message));
}

static zx_value px_need(zx_value value) {
  if (u_is_null(value) || u_is_undefined(value)) {
    px_fail("NullPointerException", zxv_null());
  }
  return value;
}

static zx_value px_service(const char *name) {
  return px_need(u_get(zxv_import("./services.c", "services"), name));
}

static zx_value particle_holder(zx_value name, zx_value args) {
  zx_value self = zxv_object();
  zxv_set(self, gdx_marker(name), zxv_boolean(1));
  return self;
}

static zx_value eye_set(zx_value context, zx_value args) {
  zx_value shader = u_at(args, 0), id = u_at(args, 1), camera = u_get(shader, "camera"),
           out;
  int op = zxv_as_number(context);
  if (op == EYE_PLACE) {
    return zxv_method2(shader, "set", id, u_get(camera, "position"));
  }
  if (op == EYE_SCREEN) {
    return zxv_method2(shader, "set", id,
                       zxv_method0(px_service("graphics"), "getWidth"));
  }
  if (op == EYE_VIEW) {
    out = zxv_call1(zxv_import("./math.c", "Matrix4"), u_get(camera, "view"));
    return zxv_method2(
        shader, "set", id,
        zxv_method1(out, "mul", u_get(px_need(u_at(args, 2)), "worldTransform")));
  }
  zx_value ahead = u_get(camera, "direction");
  out = zxv_call0(zxv_import("./vector3.c", "Vector3"));
  if (op == EYE_BACK) {
    zxv_method3(out, "set", zxv_number(-u_num(ahead, "x")),
                zxv_number(-u_num(ahead, "y")), zxv_number(-u_num(ahead, "z")));
  } else {
    zxv_method1(out, "set", op == EYE_UP ? u_get(camera, "up") : ahead);
    if (op == EYE_RIGHT) {
      zxv_method1(out, "crs", u_get(camera, "up"));
    }
  }
  return zxv_method2(shader, "set", id, zxv_method0(out, "nor"));
}

static zx_value particle_setters(void) {
  zx_value out = zxv_bind(particle_holder, zxv_string(PARTICLE_SHADER ".Setters"));
  for (int i = 0; i < u_count(eye_setters); i++) {
    zx_value setter =
        zxv_call0(i == EYE_VIEW ? zxv_import("./rendering.c", "LocalSetter")
                                : zxv_import("./rendering.c", "GlobalSetter"));
    u_set(setter, "set", zxv_bind(eye_set, zxv_number(i)));
    u_set(out, eye_setters[i], setter);
  }
  return out;
}

static zx_value particle_inputs(void) {
  static const char *names[] = {"cameraRight", "cameraInvDirection", "screenWidth",
                                "regionSize"};
  zx_value out = zxv_bind(particle_holder, zxv_string(PARTICLE_SHADER ".Inputs"));
  for (int i = 0; i < u_count(names); i++) {
    zx_value alias = zxv_concat(zxv_string("u_"), zxv_string(names[i]));
    u_set(out, names[i], zxv_call1(zxv_import("./records.c", "Uniform"), alias));
  }
  return out;
}

static zx_value particle_config_new(zx_value context, zx_value args) {
  zx_value first = u_at(args, 0), second = u_at(args, 1),
           aligns = zxv_import("./contracts.c", "AlignMode"),
           types = zxv_import("./contracts.c", "ParticleType"),
           self = zxv_record("vertexShader", zxv_null(), "fragmentShader", zxv_null());
  int count = gdx_count(args), kind = zxv_equal(first, u_get(types, "Billboard")) ||
                                      zxv_equal(first, u_get(types, "Point"));
  zx_value methods;
  if (gdx_class(self, "particle_config", 0, &methods)) {
    gdx_share_number(methods, "ignoreUnimplemented", GDX_BOOLEAN);
    gdx_share_number(methods, "defaultCullFace", GDX_INT);
    gdx_share_number(methods, "defaultDepthFunc", GDX_INT);
    gdx_identify(methods, PARTICLE_SHADER ".Config");
  }
  u_set(self, "ignoreUnimplemented", zxv_boolean(1));
  u_number(self, "defaultCullFace", -1);
  u_number(self, "defaultDepthFunc", -1);
  u_set(self, "align", u_get(aligns, "Screen"));
  u_set(self, "type", u_get(types, "Billboard"));
  if (count == 2 && (zxv_is_string(first) || zxv_is_string(second))) {
    u_set(self, "vertexShader", first);
    u_set(self, "fragmentShader", second);
  } else if (count == 1 && kind) {
    u_set(self, "type", first);
  } else if (count) {
    u_set(self, "align", first);
    if (count == 2) {
      u_set(self, "type", second);
    }
  }
  return self;
}

static zx_value particle_source(zx_value vertex, zx_value args) {
  return zxv_string(zxv_truth(vertex) ? particle_vertex_source
                                      : particle_fragment_source);
}

static zx_value particle_prefix(zx_value config) {
  zx_value app = zxv_method0(px_service("app"), "getType"),
           desktop = u_get(zxv_import("./contracts.c", "ApplicationType"), "Desktop"),
           types = zxv_import("./contracts.c", "ParticleType"),
           aligns = zxv_import("./contracts.c", "AlignMode"),
           out = zxv_string(zxv_equal(app, desktop) ? "#version 120\n"
                                                    : "#version 100\n");
  if (zxv_equal(u_get(px_need(config), "type"), u_get(types, "Billboard"))) {
    zx_value align = u_get(config, "align");
    out = zxv_concat(out, zxv_string("#define billboard\n"));
    if (zxv_equal(align, u_get(aligns, "Screen"))) {
      out = zxv_concat(out, zxv_string("#define screenFacing\n"));
    } else if (zxv_equal(align, u_get(aligns, "ViewPoint"))) {
      out = zxv_concat(out, zxv_string("#define viewPointFacing\n"));
    }
  }
  return out;
}

static zx_value particle_prefix_call(zx_value context, zx_value args) {
  return particle_prefix(u_at(args, 1));
}

static int64_t particle_optional(void) {
  zx_value cull = u_get(zxv_import("./records.c", "IntAttribute"), "CullFace"),
           depth = u_get(zxv_import("./records.c", "DepthTestAttribute"), "Type");
  return gdx_long(zxv_as_number(cull)) | gdx_long(zxv_as_number(depth));
}

static int64_t particle_mask(zx_value renderable) {
  zx_value material = px_need(u_get(px_need(renderable), "material"));
  return gdx_long(zxv_as_number(zxv_method0(material, "getMask"))) |
         particle_optional();
}

static zx_value particle_layout_mask(zx_value renderable) {
  zx_value mesh = px_need(u_get(u_get(renderable, "meshPart"), "mesh"));
  return zxv_method0(zxv_method0(mesh, "getVertexAttributes"), "getMask");
}

static zx_value particle_program(zx_value args, zx_value config) {
  zx_value given = u_at(args, 2);
  int count = gdx_count(args);
  if (count == 3 && u_is_object(given)) {
    return given;
  }
  zx_value prefix = count > 2 ? given : particle_prefix(config),
           vertex = count > 3 ? u_at(args, 3) : u_get(config, "vertexShader"),
           fragment = count > 3 ? u_at(args, 4) : u_get(config, "fragmentShader");
  vertex = u_is_null(vertex) ? zxv_string(particle_vertex_source) : vertex;
  fragment = u_is_null(fragment) ? zxv_string(particle_fragment_source) : fragment;
  return zxv_call2(zxv_import("./contracts.c", "ShaderProgram"),
                   zxv_concat(prefix, vertex), zxv_concat(prefix, fragment));
}

enum {
  SHADER_INIT,
  SHADER_RENDER,
  SHADER_END,
  SHADER_DISPOSE,
  SHADER_CAN,
  SHADER_COMPARE,
  SHADER_EQUALS,
  SHADER_CULL,
  SHADER_SET_CULL,
  SHADER_TEST,
  SHADER_SET_TEST
};

static zx_value particle_default(zx_value config, const char *name, int plain) {
  zx_value value = u_get(config, name);
  return zxv_as_number(value) == -1 ? zxv_number(plain) : value;
}

/* The state of the context for a material; two draws of one material set it once. */
static void particle_material(zx_value self, zx_value renderable) {
  zx_value material = u_get(renderable, "material"), config = u_get(self, "config"),
           context = u_get(self, "context"), test, near = zxv_number(0),
           far = zxv_number(1), write = zxv_boolean(1), each;
  if (zxv_equal(material, u_get(self, "_material"))) {
    return;
  }
  test = particle_default(config, "defaultDepthFunc", 515);
  int64_t blend = gdx_long(zxv_as_number(
              u_get(zxv_import("./records.c", "BlendingAttribute"), "Type"))),
          depth = gdx_long(zxv_as_number(
              u_get(zxv_import("./records.c", "DepthTestAttribute"), "Type")));
  u_set(self, "_material", material);
  each = zxv_method0(material, "iterator");
  while (zxv_truth(zxv_method0(each, "hasNext"))) {
    zx_value item = zxv_method0(each, "next");
    int64_t type = gdx_long(u_num(item, "type"));
    if ((type & blend) == type) {
      zxv_method3(context, "setBlending", zxv_boolean(1), u_get(item, "sourceFunction"),
                  u_get(item, "destFunction"));
    } else if ((type & depth) == depth) {
      test = u_get(item, "depthFunc");
      near = u_get(item, "depthRangeNear");
      far = u_get(item, "depthRangeFar");
      write = u_get(item, "depthMask");
    } else if (!zxv_truth(u_get(config, "ignoreUnimplemented"))) {
      px_fail("GdxRuntimeException",
              zxv_concat(zxv_string("Unknown material attribute: "),
                         zxv_method0(item, "toString")));
    }
  }
  zxv_method1(context, "setCullFace",
              particle_default(config, "defaultCullFace", 1029));
  zxv_method3(context, "setDepthTest", test, near, far);
  zxv_method1(context, "setDepthMask", write);
}

static zx_value particle_shader_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), base = u_get(self, "_base"),
           config = u_get(self, "config"), held;
  switch (u_int(binding, 1)) {
  case SHADER_INIT:
    held = u_get(self, "program");
    u_set(self, "program", zxv_null());
    zxv_method2(base, "init", held, u_get(self, "_renderable"));
    u_set(self, "_renderable", zxv_null());
    break;
  case SHADER_RENDER:
    if (gdx_count(args) > 1) {
      return zxv_method2(base, "render", first, u_at(args, 1));
    }
    held = u_get(zxv_import("./records.c", "BlendingAttribute"), "Type");
    if (!zxv_truth(zxv_method1(u_get(px_need(first), "material"), "has", held))) {
      zxv_method3(u_get(self, "context"), "setBlending", zxv_boolean(0),
                  zxv_number(0x302), zxv_number(0x303));
    }
    particle_material(self, first);
    zxv_method1(base, "render", first);
    break;
  case SHADER_END:
    u_set(self, "_material", zxv_null());
    zxv_method0(base, "end");
    break;
  case SHADER_DISPOSE:
    zxv_method0(px_need(u_get(self, "program")), "dispose");
    zxv_method0(base, "dispose");
    break;
  case SHADER_CAN:
    return zxv_boolean(
        (int64_t)u_num(self, "_mask") == particle_mask(first) &&
        zxv_equal(u_get(self, "_vertexMask"), particle_layout_mask(first)));
  case SHADER_COMPARE:
    return zxv_number(u_is_null(first) ? -1 : 0);
  case SHADER_EQUALS:
    return zxv_boolean(zxv_equal(self, first));
  case SHADER_CULL:
    return particle_default(config, "defaultCullFace", 1029);
  case SHADER_SET_CULL:
    u_set(config, "defaultCullFace", first);
    break;
  case SHADER_TEST:
    return particle_default(config, "defaultDepthFunc", 515);
  case SHADER_SET_TEST:
    u_set(config, "defaultDepthFunc", first);
    break;
  }
  return zxv_undefined();
}

static zx_value particle_shader_new(zx_value statics, zx_value args) {
  static const struct {
    const char *input, *setter;
    int own;
  } fields[] = {{"viewTrans", "viewTrans", 0},
                {"projViewTrans", "projViewTrans", 0},
                {"projTrans", "projTrans", 0},
                {"screenWidth", "screenWidth", 3},
                {"cameraUp", "cameraUp", 2},
                {"cameraRight", "cameraRight", 3},
                {"cameraInvDirection", "cameraInvDirection", 3},
                {"cameraPosition", "cameraPosition", 2},
                {"diffuseTexture", "diffuseTexture", 0}};

  static const char *names[] = {"init",
                                "render",
                                "end",
                                "dispose",
                                "canRender",
                                "compareTo",
                                "equals",
                                "getDefaultCullFace",
                                "setDefaultCullFace",
                                "getDefaultDepthFunc",
                                "setDefaultDepthFunc"};
  zx_value renderable = px_need(u_at(args, 0)),
           config = gdx_count(args) > 1 ? px_need(u_at(args, 1))
                                        : particle_config_new(zxv_null(), zxv_array()),
           self, base = zxv_object();
  int64_t known = gdx_long(
      zxv_as_number(u_get(zxv_import("./records.c", "BlendingAttribute"), "Type")));
  known |= gdx_long(
      zxv_as_number(u_get(zxv_import("./records.c", "TextureAttribute"), "Diffuse")));
  particle_optional();
  zx_value program = particle_program(args, config);
  self = zxv_call0(zxv_import("./rendering.c", "BaseShader"));
  u_set(self, "config", config);
  u_set(self, "program", program);
  u_set(self, "_renderable", renderable);
  u_set(self, "_material", zxv_null());
  int64_t mask = particle_mask(renderable);
  u_number(self, "_mask", mask);
  u_set(self, "_vertexMask", particle_layout_mask(renderable));
  if (!zxv_truth(u_get(config, "ignoreUnimplemented")) && (known & mask) != mask) {
    zx_value text = zxv_string("Some attributes not implemented yet (");
    px_fail(
        "GdxRuntimeException",
        zxv_concat(zxv_concat(text, zxv_to_string(zxv_number(mask))), zxv_string(")")));
  }
  zx_value inputs[] = {zxv_import("./records.c", "Inputs"), u_get(statics, "Inputs")},
           setters[] = {zxv_import("./rendering.c", "Setters"),
                        u_get(statics, "Setters")};
  for (int i = 0; i < u_count(fields); i++) {
    zxv_method2(self, "register", u_get(inputs[fields[i].own & 1], fields[i].input),
                u_get(setters[fields[i].own >> 1], fields[i].setter));
  }
  for (int i = 0; i < u_count(names); i++) {
    if (i <= SHADER_DISPOSE) {
      u_set(base, names[i], u_get(self, names[i]));
    }
    u_set(self, names[i], u_bind(particle_shader_call, self, i, 0));
  }
  u_set(self, "_base", base);
  return gdx_identify(self, PARTICLE_SHADER);
}

static zx_value particle_shader_class(void) {
  zx_value statics = zxv_object(), type = zxv_bind(particle_shader_new, statics);
  zx_value config = zxv_bind(particle_config_new, zxv_null());
  u_set(statics, "Inputs",
        gdx_register(particle_inputs(), PARTICLE_SHADER ".Inputs",
                     GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL));
  u_set(statics, "Setters",
        gdx_register(particle_setters(), PARTICLE_SHADER ".Setters",
                     GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL));
  u_set(type, "Inputs", u_get(statics, "Inputs"));
  u_set(type, "Setters", u_get(statics, "Setters"));
  u_set(type, "Config",
        gdx_register(config, PARTICLE_SHADER ".Config",
                     GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL));
  u_set(type, "getDefaultVertexShader", zxv_bind(particle_source, zxv_boolean(1)));
  u_set(type, "getDefaultFragmentShader", zxv_bind(particle_source, zxv_boolean(0)));
  u_set(type, "createPrefix", zxv_bind(particle_prefix_call, zxv_null()));
  return gdx_register(type, PARTICLE_SHADER, 0, SHADER_BASE_NAME);
}
#endif
