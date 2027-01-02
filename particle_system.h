#ifndef GDX_PARTICLE_SYSTEM_H
#define GDX_PARTICLE_SYSTEM_H

/* Effects forward their calls to every controller, and systems to every effect. */
enum {
  EF_EACH,
  EF_COMPLETE = 13,
  EF_CONTROLLERS,
  EF_FIND,
  EF_BOUNDS,
  EF_BATCH,
  EF_COPY
};

static zx_value effect_new(zx_value unused, zx_value args);

static zx_value effect_batches(zx_value list, zx_value batches) {
  int count = u_num(pc_present(batches), "size");
  for (int i = 0; i < u_num(list, "size"); i++) {
    zx_value renderer = pc_present(u_get(pc_item(list, i), "renderer"));
    for (int k = 0; k < count; k++) {
      if (zxv_truth(zxv_method1(renderer, "setBatch", pc_item(batches, k)))) {
        break;
      }
    }
  }
  return zxv_undefined();
}

static zx_value effect_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), list = u_get(self, "controllers");
  int op = u_int(binding, 1), count = u_num(list, "size");
  switch (op) {
  case EF_COMPLETE:
    for (int i = 0; i < count; i++) {
      if (!zxv_truth(zxv_method0(pc_item(list, i), "isComplete"))) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  case EF_CONTROLLERS:
    return list;
  case EF_FIND:
    for (int i = 0; i < count; i++) {
      if (zxv_equal(pc_present(u_get(pc_item(list, i), "name")), u_at(args, 0))) {
        return pc_item(list, i);
      }
    }
    return zxv_null();
  case EF_BOUNDS: {
    zx_value box = u_get(self, "__bounds");
    if (u_is_undefined(box)) {
      box = zxv_call0(zxv_import("./vector3.c", "BoundingBox"));
      u_set(self, "__bounds", box);
    }
    zxv_method0(box, "inf");
    for (int i = 0; i < count; i++) {
      zxv_method1(box, "ext", zxv_method0(pc_item(list, i), "getBoundingBox"));
    }
    return box;
  }
  case EF_BATCH:
    return effect_batches(list, u_at(args, 0));
  case EF_COPY:
    return effect_new(zxv_null(), zxv_list(self));
  }
  static const char *const calls[] = {
      "init",   "start",     "end",   "reset",   "update", "draw", "setTransform",
      "rotate", "translate", "scale", "dispose", "save",   "load"};
  zx_value passed = zxv_array();
  for (int i = 0; i < gdx_count(args); i++) {
    u_push(passed, u_at(args, i));
  }
  for (int i = 0; i < count; i++) {
    gdx_invoke(pc_present(pc_item(list, i)), calls[op], passed);
  }
  return zxv_undefined();
}

static zx_value effect_new(zx_value unused, zx_value args) {
  zx_value self = zxv_object(), first = u_at(args, 0), items = pc_spread(args);
  if (gdx_count(args) && u_is_null(first)) {
    px_throw("NullPointerException", zxv_null());
  }
  if (gdx_count(args) == 1 && !zxv_is_array(first) &&
      component_is(first, PARTICLES "ParticleEffect")) {
    items = pc_copies(u_get(first, "controllers"));
  }
  u_set(self, "controllers", pc_list(items));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "init",           "start",          "end",      "reset",      "update",
        "draw",           "setTransform",   "rotate",   "translate",  "scale",
        "dispose",        "save",           "load",     "isComplete", "getControllers",
        "findController", "getBoundingBox", "setBatch", "copy"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], effect_method, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_implement(methods, CONFIGURABLE);
    gdx_identify(methods, PARTICLES "ParticleEffect");
  }
  zxv_set_prototype(self, methods);

  return self;
}

enum {
  SY_ADD,
  SY_REMOVE,
  SY_CLEAR,
  SY_UPDATE,
  SY_UPDATE_DRAW,
  SY_BEGIN,
  SY_DRAW,
  SY_END,
  SY_COLLECT,
  SY_BATCHES
};

static zx_value system_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           effects = u_get(self, "__effects"), batches = u_get(self, "__batches"),
           time = zxv_array();
  int op = u_int(binding, 1);
  if (op == SY_ADD) {
    int effect = !u_is_object(first) || component_is(first, PARTICLES "ParticleEffect");
    zxv_method1(effect ? effects : batches, "add", first);
  } else if (op == SY_REMOVE) {
    zxv_method2(effects, "removeValue", first, zxv_boolean(1));
  } else if (op == SY_CLEAR) {
    zxv_method0(effects, "clear");
  } else if (op == SY_BATCHES) {
    return batches;
  } else if (op == SY_BEGIN || op == SY_END || op == SY_COLLECT) {
    const char *call = op == SY_BEGIN ? "begin"
                       : op == SY_END ? "end"
                                      : "getRenderables";
    for (int i = 0; i < u_num(batches, "size"); i++) {
      gdx_invoke(pc_present(pc_item(batches, i)), call, args);
    }
  } else {
    if (gdx_count(args)) {
      u_push(time, first);
    }
    for (int i = 0; i < u_num(effects, "size"); i++) {
      zx_value effect = pc_present(pc_item(effects, i));
      if (op != SY_DRAW) {
        gdx_invoke(effect, "update", time);
      }
      if (op != SY_UPDATE) {
        zxv_method0(effect, "draw");
      }
    }
  }
  return zxv_undefined();
}

static zx_value system_new(zx_value unused, zx_value args) {
  zx_value self = zxv_object();
  u_set(self, "__effects", pc_list(zxv_array()));
  u_set(self, "__batches", pc_list(zxv_array()));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "add",   "remove", "removeAll", "update",         "updateAndDraw",
        "begin", "draw",   "end",       "getRenderables", "getBatches"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], system_method, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.graphics.g3d.RenderableProvider");
    gdx_identify(methods, PARTICLES "ParticleSystem");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value system_shared(zx_value type, zx_value args) {
  zx_value held = u_get(type, "__instance");
  if (u_is_undefined(held)) {
    held = system_new(zxv_null(), args);
    u_set(type, "__instance", held);
  }
  return held;
}
#endif
