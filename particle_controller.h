#ifndef GDX_PARTICLE_CONTROLLER_H
#define GDX_PARTICLE_CONTROLLER_H

static zx_value component_hook(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), kind = u_int(binding, 2);
  if (op == PC_COPY) {
    if (kind == K_COLOR_RANDOM || kind == K_FINALIZER || kind == K_CHILDREN) {
      return component_new(zxv_number(kind), zxv_array());
    }
    return component_new(zxv_number(kind),
                         zxv_list(kind > K_RENDERER ? u_get(self, "batch") : self));
  }
  if (op >= PC_SAVE && op <= PC_READ) {
    component_keep(self, kind, op, args);
    return zxv_undefined();
  }
  if (op == PC_SET) {
    zx_value first = u_at(args, 0);
    if (kind == K_REGULAR || kind == K_EMITTER) {
      if (u_is_object(first) && component_is(first, component_names[K_EMITTER])) {
        emitter_load(self, first);
        return zxv_undefined();
      }
    }
    if (kind == K_COLOR_SINGLE && u_is_object(first) &&
        component_is(first, component_names[K_COLOR_SINGLE])) {
      zxv_method1(u_get(self, "colorValue"), "load", u_get(first, "colorValue"));
      zxv_method1(u_get(self, "alphaValue"), "load", u_get(first, "alphaValue"));
      return zxv_undefined();
    }
    u_set(self, "controller", first);
  }
  if (kind == K_EMITTER || kind == K_REGULAR) {
    return emitter_hook(self, kind, op, args);
  }
  if (kind == K_SIMPLE || kind == K_SCALE) {
    return size_hook(self, kind, op, args);
  }
  if (kind == K_SPAWN) {
    return spawn_hook(self, op, args);
  }
  if (kind >= K_COLOR && kind <= K_COLOR_SINGLE) {
    return color_hook(self, kind, op, args);
  }
  if (kind == K_DYNAMICS) {
    return dynamics_hook(self, op, args);
  }
  if (kind >= K_MODIFIER && kind <= K_TANGENT) {
    return modifier_hook(self, kind, op, args);
  }
  if (kind >= K_REGION && kind <= K_REGION_ANIMATED) {
    return region_hook(self, kind, op, args);
  }
  if (kind >= K_MODEL && kind <= K_MODEL_RANDOM) {
    return model_hook(self, kind, op, args);
  }
  if (kind >= K_CHILD && kind <= K_CHILD_RANDOM) {
    return child_hook(self, kind, op, args);
  }
  if (kind == K_FINALIZER) {
    return finalizer_hook(self, op);
  }
  if (kind >= K_RENDERER) {
    return renderer_hook(self, kind, op, args);
  }
  return zxv_undefined();
}

static void component_values(zx_value self, int kind, zx_value first) {
  static const char *const fields[] = {"strengthValue", "thetaValue", "phiValue"};
  int count = kind >= K_ANGULAR ? 3 : kind >= K_STRENGTH ? 1 : 0;
  int copied = u_is_object(first);
  u_set(self, "isGlobal", copied ? u_get(first, "isGlobal") : zxv_boolean(0));
  for (int i = 0; i < count; i++) {
    zx_value value = pc_value("ScaledNumericValue");
    if (copied) {
      zxv_method1(value, "load", u_get(first, fields[i]));
    }
    u_set(self, fields[i], value);
  }
}

static void component_make(zx_value self, int kind, zx_value args) {
  zx_value first = u_at(args, 0);
  int given = gdx_count(args);
  if (given && u_is_null(first) && kind < K_RENDERER) {
    px_throw("NullPointerException", zxv_null());
  }
  if (kind == K_EMITTER || kind == K_REGULAR) {
    emitter_make(self, kind, args);
  } else if (kind == K_SIMPLE || kind == K_SCALE) {
    zx_value value = pc_value("ScaledNumericValue");
    zxv_method1(value, "setHigh", zxv_number(1));
    u_set(self, "value", value);
    if (given) {
      zxv_method1(value, "load", u_get(first, "value"));
    }
  } else if (kind == K_SPAWN) {
    zx_value shape =
        !given ? zxv_call0(zxv_import("./contracts.c", "PointSpawnShapeValue"))
        : component_is(first, component_names[K_SPAWN])
            ? zxv_method0(u_get(first, "spawnShapeValue"), "copy")
            : first;
    u_set(self, "spawnShapeValue", shape);
  } else if (kind == K_COLOR_SINGLE) {
    u_set(self, "colorValue", pc_value("GradientColorValue"));
    u_set(self, "alphaValue", pc_value("ScaledNumericValue"));
    zxv_method1(u_get(self, "alphaValue"), "setHigh", zxv_number(1));
    if (given) {
      zxv_method1(self, "set", first);
    }
  } else if (kind == K_DYNAMICS) {
    zx_value parts =
        given && !zxv_is_array(first) && component_is(first, component_names[kind])
            ? u_get(first, "velocities")
            : pc_list(pc_spread(args));
    u_set(self, "velocities", pc_list(pc_copies(parts)));
  } else if (kind >= K_MODIFIER && kind <= K_TANGENT) {
    component_values(self, kind, first);
  } else if (kind >= K_REGION && kind <= K_REGION_ANIMATED) {
    region_make(self, args);
  } else if ((kind >= K_MODEL && kind <= K_MODEL_RANDOM) ||
             (kind >= K_CHILD && kind <= K_CHILD_RANDOM)) {
    const char *field = kind < K_CHILD ? "models" : "templates";
    int base = kind < K_CHILD ? K_MODEL : K_CHILD;
    zx_value items = pc_spread(args);
    if (given && !zxv_is_array(first) && component_is(first, component_names[base])) {
      zx_value from = u_get(first, field);
      /* A copy of child controllers takes the free places of the list as well. */
      int count = zxv_length(u_get(from, "items"));
      items = zxv_array();
      for (int i = 0; i < (base == K_MODEL ? (int)u_num(from, "size") : count); i++) {
        u_push(items, pc_item(from, i));
      }
    }
    u_set(self, field,
          given ? pc_list(items)
                : zxv_call2(zxv_import("./collections.c", "Array"), zxv_boolean(1),
                            zxv_number(1)));
    u_set(self, "__pool", zxv_array());
  } else if (kind >= K_RENDERER) {
    renderer_make(self, kind, args);
  }
}

static int component_abstract(int kind) {
  return kind == K_COMPONENT || kind == K_EMITTER || kind == K_INFLUENCER ||
         kind == K_SIMPLE || kind == K_COLOR || kind == K_MODIFIER ||
         kind == K_STRENGTH || kind == K_ANGULAR || kind == K_REGION ||
         kind == K_MODEL || kind == K_CHILD || kind == K_RENDERER;
}

static zx_value component_new(zx_value number, zx_value args) {
  static const char *const hooks[] = {"activateParticles",
                                      "killParticles",
                                      "update",
                                      "init",
                                      "start",
                                      "end",
                                      "dispose",
                                      "allocateChannels",
                                      "save",
                                      "load",
                                      "write",
                                      "read",
                                      "set",
                                      "copy"};
  int kind = zxv_as_number(number);
  zx_value self = zxv_record("controller", zxv_null());
  int base = component_abstract(kind);
  for (int i = 0; i < u_count(hooks) - base; i++) {
    u_set(self, hooks[i], u_bind(component_hook, self, i, kind));
  }
  gdx_implement(self, "com.badlogic.gdx.utils.Disposable");
  gdx_implement(self, CONFIGURABLE);
  gdx_implement(self, "com.badlogic.gdx.utils.Json.Serializable");
  for (int up = component_parents[kind]; up >= 0; up = component_parents[up]) {
    gdx_implement(self, component_names[up]);
  }
  gdx_identify(self, component_names[kind]);
  component_make(self, kind, args);
  return self;
}

static zx_value component_class(int kind) {
  int parent = component_parents[kind], nested = 0;
  const char *name = component_names[kind];
  /* A capital after an earlier capital part names a nested class. */
  for (int i = 1, capital = 0; name[i]; i++) {
    if (name[i - 1] == '.' && name[i] >= 'A' && name[i] <= 'Z') {
      nested = capital;
      capital = 1;
    }
  }
  return gdx_register(zxv_bind(component_new, zxv_number(kind)), name,
                      (component_abstract(kind) ? 0 : GDX_DEFAULT_CTOR) |
                          (nested ? GDX_MEMBER | GDX_STATIC : 0),
                      parent < 0 ? NULL : component_names[parent]);
}

enum {
  CT_INIT,
  CT_START,
  CT_RESET,
  CT_END,
  CT_ACTIVATE,
  CT_KILL,
  CT_UPDATE,
  CT_DRAW,
  CT_COPY,
  CT_DISPOSE,
  CT_COMPLETE,
  CT_BOUNDS,
  CT_FIND,
  CT_REMOVE,
  CT_REPLACE,
  CT_TRANSFORM,
  CT_ROTATE,
  CT_TRANSLATE,
  CT_MOVE,
  CT_SCALE,
  CT_MUL,
  CT_READ_TRANSFORM,
  CT_WRITE,
  CT_READ,
  CT_SAVE,
  CT_LOAD
};

static zx_value controller_new(zx_value unused, zx_value args);

static void controller_step(zx_value self, float time) {
  u_number(self, "deltaTime", time);
  u_number(self, "deltaTimeSqr", time * time);
}

/* The emitter goes first, except when a controller ends. */
static void controller_each(zx_value self, const char *hook, zx_value args, int last) {
  zx_value parts = u_get(self, "influencers");
  if (!last) {
    gdx_invoke(pc_present(u_get(self, "emitter")), hook, args);
  }
  for (int i = 0; i < u_num(parts, "size"); i++) {
    gdx_invoke(pc_present(pc_item(parts, i)), hook, args);
  }
  if (last) {
    gdx_invoke(pc_present(u_get(self, "emitter")), hook, args);
  }
}

static void controller_init(zx_value self) {
  zx_value renderer = u_get(self, "renderer"), none = zxv_array(),
           emitter = pc_present(u_get(self, "emitter"));
  controller_each(self, "set", zxv_list(self), 0);
  zxv_method1(pc_present(renderer), "set", self);
  if (!u_is_null(u_get(self, "particles"))) {
    zxv_method0(self, "end");
    zxv_method0(pc_present(u_get(self, "particleChannels")), "resetIds");
  }
  u_set(self, "particles",
        parallel_new(zxv_null(), zxv_list(u_get(emitter, "maxParticleCount"))));
  controller_each(self, "allocateChannels", none, 0);
  zxv_method0(renderer, "allocateChannels");
  controller_each(self, "init", none, 0);
  zxv_method0(renderer, "init");
}

static zx_value controller_bounds(zx_value self) {
  zx_value box = u_get(self, "__bounds");
  if (u_is_undefined(box)) {
    box = zxv_call0(zxv_import("./vector3.c", "BoundingBox"));
    u_set(self, "__bounds", box);
  }
  zxv_method0(box, "clr");
  zx_value particles = pc_present(u_get(self, "particles")),
           places =
               pc_present(zxv_method1(particles, "getChannel", pc_channel("Position"))),
           data = u_get(places, "data");
  int stride = u_num(places, "strideSize");
  for (int i = 0, end = stride * (int)u_num(particles, "size"); i < end; i += stride) {
    zxv_method3(box, "ext", u_at(data, i), u_at(data, i + 1), u_at(data, i + 2));
  }
  return box;
}

static int controller_find(zx_value self, zx_value type) {
  zx_value parts = u_get(self, "influencers"), info = gdx_known_class(pc_present(type));
  if (u_is_undefined(info)) {
    return -1;
  }
  for (int i = 0; i < u_num(parts, "size"); i++) {
    if (zxv_truth(zxv_get(pc_item(parts, i), gdx_info_marker(info)))) {
      return i;
    }
  }
  return -1;
}

static void controller_measure(zx_value self) {
  zxv_method1(u_get(self, "transform"), "getScale", u_get(self, "scale"));
}

static void controller_turn(zx_value self, int op, zx_value args) {
  zx_value transform = u_get(self, "transform"), first = pc_present(u_at(args, 0));
  switch (op) {
  case CT_TRANSFORM:
    if (gdx_count(args) == 1) {
      zxv_method1(transform, "set", first);
      zxv_method1(first, "getScale", u_get(self, "scale"));
    } else {
      zx_value list = zxv_array(), size = u_at(args, 7);
      for (int i = 0; i < 10; i++) {
        u_push(list, i < 8 ? u_at(args, i) : size);
      }
      gdx_invoke(transform, "set", list);
      zxv_method3(u_get(self, "scale"), "set", size, size, size);
    }
    break;
  case CT_ROTATE:
    if (gdx_count(args) == 1) {
      zxv_method1(transform, "rotate", first);
    } else {
      zxv_method2(transform, "rotate", first, u_at(args, 1));
    }
    break;
  case CT_TRANSLATE:
    zxv_method1(transform, "translate", first);
    break;
  case CT_MOVE:
    zxv_method1(transform, "setTranslation", first);
    break;
  case CT_SCALE:
    if (gdx_count(args) == 1) {
      zxv_method3(transform, "scale", u_get(first, "x"), u_get(first, "y"),
                  u_get(first, "z"));
    } else {
      zxv_method3(transform, "scale", first, u_at(args, 1), u_at(args, 2));
    }
    controller_measure(self);
    break;
  case CT_MUL:
    zxv_method1(transform, "mul", first);
    controller_measure(self);
    break;
  case CT_READ_TRANSFORM:
    zxv_method1(first, "set", transform);
    break;
  }
}

static zx_value controller_method(zx_value binding, zx_value args) {
  static const char *const hooks[] = {
      "init", "start", "reset", "end", "activateParticles", "killParticles"};
  zx_value self = u_at(binding, 0), parts = u_get(self, "influencers"),
           none = zxv_array();
  int op = u_int(binding, 1);
  switch (op) {
  case CT_INIT:
    controller_init(self);
    break;
  case CT_RESET:
    zxv_method0(self, "end");
    zxv_method0(self, "start");
    break;
  case CT_START:
  case CT_END:
  case CT_ACTIVATE:
  case CT_KILL:
    controller_each(self, hooks[op], args, op == CT_END);
    break;
  case CT_UPDATE: {
    zx_value time = u_at(args, 0);
    if (!gdx_count(args)) {
      time = zxv_method0(pc_present(u_get(zxv_import("./game.c", "Gdx"), "graphics")),
                         "getDeltaTime");
    }
    controller_step(self, zxv_as_number(time));
    controller_each(self, "update", none, 0);
    break;
  }
  case CT_DRAW:
    if (u_num(pc_present(u_get(self, "particles")), "size") > 0) {
      zxv_method0(pc_present(u_get(self, "renderer")), "update");
    }
    break;
  case CT_COPY: {
    zx_value emitter = zxv_method0(pc_present(u_get(self, "emitter")), "copy"),
             copies = pc_copies(parts), name = pc_present(u_get(self, "name"));
    return controller_new(
        zxv_null(),
        zxv_list(name, emitter,
                 zxv_method0(pc_present(u_get(self, "renderer")), "copy"), copies));
  }
  case CT_DISPOSE:
    controller_each(self, "dispose", none, 0);
    break;
  case CT_COMPLETE:
    return zxv_method0(pc_present(u_get(self, "emitter")), "isComplete");
  case CT_BOUNDS:
    return controller_bounds(self);
  case CT_WRITE:
  case CT_READ:
    saved_io(self, op == CT_READ, args);
    break;
  case CT_SAVE:
  case CT_LOAD: {
    const char *name = op == CT_SAVE ? "save" : "load";
    gdx_invoke(pc_present(u_get(self, "emitter")), name, args);
    for (int i = 0; i < u_num(parts, "size"); i++) {
      gdx_invoke(pc_present(pc_item(parts, i)), name, args);
    }
    gdx_invoke(pc_present(u_get(self, "renderer")), name, args);
    break;
  }
  case CT_FIND: {
    int at = controller_find(self, u_at(args, 0));
    return at < 0 ? zxv_null() : pc_item(parts, at);
  }
  case CT_REMOVE: {
    int at = controller_find(self, u_at(args, 0));
    if (at >= 0) {
      zxv_method1(parts, "removeIndex", zxv_number(at));
    }
    break;
  }
  case CT_REPLACE: {
    int at = controller_find(self, u_at(args, 0));
    if (at >= 0) {
      zxv_method2(parts, "set", zxv_number(at), u_at(args, 1));
    }
    return zxv_boolean(at >= 0);
  }
  default:
    controller_turn(self, op, args);
  }
  return zxv_undefined();
}

static zx_value axis_get(zx_value binding, zx_value args) {
  return zxv_get(u_at(binding, 0), u_at(binding, 1));
}

static zx_value axis_set(zx_value binding, zx_value args) {
  zxv_set(u_at(binding, 0), u_at(binding, 1), u_at(args, 0));
  return zxv_undefined();
}

/* The scale of a controller is a vector and a method of the same name. */
static void callable_vector(zx_value method, zx_value vector) {
  zx_value keys = zxv_keys(vector);
  for (int i = 0; i < zxv_length(keys); i++) {
    zx_value key = u_at(keys, i);
    if (u_is(key, "x") || u_is(key, "y") || u_is(key, "z")) {
      zx_value binding = zxv_list(vector, key);
      zxv_define_property(method, key,
                          zxv_record("get", zxv_bind(axis_get, binding), "set",
                                     zxv_bind(axis_set, binding), "enumerable",
                                     zxv_boolean(1), "configurable", zxv_boolean(1)));
    } else {
      zxv_set(method, key, zxv_get(vector, key));
    }
  }
}

static void controller_share(zx_value methods) {
  static const char *const names[] = {"init",
                                      "start",
                                      "reset",
                                      "end",
                                      "activateParticles",
                                      "killParticles",
                                      "update",
                                      "draw",
                                      "copy",
                                      "dispose",
                                      "isComplete",
                                      "getBoundingBox",
                                      "findInfluencer",
                                      "removeInfluencer",
                                      "replaceInfluencer",
                                      "setTransform",
                                      "rotate",
                                      "translate",
                                      "setTranslation",
                                      "scale",
                                      "mul",
                                      "getTransform",
                                      "write",
                                      "read",
                                      "save",
                                      "load"};
  for (int i = 0; i < u_count(names); i++) {
    if (i != CT_SCALE) {
      gdx_share(methods, names[i], controller_method, i, 0);
    }
  }
  gdx_implement(methods, CONFIGURABLE);
  gdx_implement(methods, "com.badlogic.gdx.utils.Json.Serializable");
  gdx_identify(methods, PARTICLES "ParticleController");
}

static zx_value controller_new(zx_value unused, zx_value args) {
  zx_value self = zxv_record("name", zxv_null(), "emitter", zxv_null(), "renderer",
                             zxv_null(), "particles", zxv_null()),
           one = zxv_number(1), parts = zxv_array();
  zx_value methods;
  if (gdx_class(self, "particle_controller", 0, &methods)) {
    controller_share(methods);
  }
  int count = gdx_count(args);
  if (count == 4 && zxv_is_array(u_at(args, 3))) {
    parts = u_at(args, 3);
  } else {
    for (int i = 3; i < count; i++) {
      u_push(parts, u_at(args, i));
    }
  }
  if (count) {
    u_set(self, "name", u_at(args, 0));
    u_set(self, "emitter", u_at(args, 1));
    u_set(self, "renderer", u_at(args, 2));
  }
  u_set(self, "influencers", pc_list(parts));
  u_set(self, "particleChannels",
        count ? zxv_call0(zxv_import("./contracts.c", "ParticleChannels"))
              : zxv_null());
  u_set(self, "transform", zxv_call0(zxv_import("./math.c", "Matrix4")));
  gdx_number_field(self, "deltaTime", 0, zxv_number(0));
  gdx_number_field(self, "deltaTimeSqr", 0, zxv_number(0));
  controller_step(self, 1.0f / 60);
  /* scale is a method and the vector of this object. */
  zx_value scale = u_bind(controller_method, self, CT_SCALE, 0);
  callable_vector(scale,
                  zxv_call3(zxv_import("./vector3.c", "Vector3"), one, one, one));
  u_set(self, "scale", scale);
  return self;
}
#endif
