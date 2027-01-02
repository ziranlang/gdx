#ifndef GDX_PARTICLE_EFFECT_H
#define GDX_PARTICLE_EFFECT_H

#define EFFECT_CLASS "com.badlogic.gdx.graphics.g2d.ParticleEffect"
#define EFFECT_POOL EFFECT_CLASS "Pool"

/* An effect plays its emitters together and tracks their combined scale. */
enum {
  EF_START,
  EF_UPDATE,
  EF_DRAW,
  EF_ALLOW,
  EF_POSITION,
  EF_SET_FLIP,
  EF_FLIP_Y,
  EF_ALLOCATE,
  EF_CLEANUP,
  EF_RESET,
  EF_COMPLETE,
  EF_DURATION,
  EF_GET,
  EF_FIND,
  EF_SAVE,
  EF_IMAGES,
  EF_DISPOSE,
  EF_BOUNDS,
  EF_SCALE,
  EF_EMITTERS,
  EF_LOAD
};

static const char *const effect_methods[] = {"start",
                                             "update",
                                             "draw",
                                             "allowCompletion",
                                             "setPosition",
                                             "setFlip",
                                             "flipY",
                                             "preAllocateParticles",
                                             "setEmittersCleanUpBlendFunction",
                                             "reset",
                                             "isComplete",
                                             "setDuration",
                                             "getEmitters",
                                             "findEmitter",
                                             "save",
                                             "loadEmitterImages",
                                             "dispose",
                                             "getBoundingBox",
                                             "scaleEffect",
                                             "loadEmitters",
                                             "load"};
static const char *const effect_scales[] = {"xSizeScale", "ySizeScale", "motionScale"};

static zx_value effect_emitter(zx_value list, int index) {
  return zxv_method1(list, "get", zxv_number(index));
}

static zx_value effect_name(zx_value path) {
  path = zxv_replace_all(path, zxv_string("\\"), zxv_string("/"));
  int end = zxv_length(path);
  while (end > 1 && zxv_char_code(path, end - 1) == '/') {
    end--;
  }
  path = zxv_units(path, 0, end);
  return zxv_units_after(path, zxv_find_last(path, zxv_string("/"), end) + 1);
}

/* The atlas name is the file name without its folder and extension. */
static zx_value effect_region(zx_value path, zx_value prefix) {
  zx_value name = effect_name(path);
  double dot = zxv_find_last(name, zxv_string("."), zxv_length(name));
  if (dot >= 0) {
    name = zxv_units(name, 0, dot);
  }
  return u_is_null(prefix) || u_is_undefined(prefix) ? name : zxv_concat(prefix, name);
}

static void effect_images(zx_value emitters, zx_value atlas, zx_value prefix) {
  for (int i = 0; i < u_num(emitters, "size"); i++) {
    zx_value emitter = effect_emitter(emitters, i),
             paths = zxv_method0(emitter, "getImagePaths"),
             sprites = zxv_call0(zxv_import("./collections.c", "Array"));
    if (!u_num(paths, "size")) {
      continue;
    }
    if (u_is_null(atlas)) {
      record_null();
    }
    for (int j = 0; j < u_num(paths, "size"); j++) {
      zx_value name = effect_region(effect_emitter(paths, j), prefix),
               sprite = zxv_method1(atlas, "createSprite", name);
      if (u_is_null(sprite)) {
        particle_error("IllegalArgumentException",
                       zxv_concat(zxv_string("Atlas is missing region: "), name));
      }
      zxv_method1(sprites, "add", sprite);
    }
    zxv_method1(emitter, "setSprites", sprites);
  }
}

#include "effect_files.h"

static void effect_scale(zx_value self, zx_value emitters, float x, float y,
                         float motion) {
  float factors[] = {x, y, motion};
  for (int i = 0; i < 3; i++) {
    u_number(self, effect_scales[i], (float)u_num(self, effect_scales[i]) * factors[i]);
  }
  for (int i = 0; i < u_num(emitters, "size"); i++) {
    zx_value emitter = effect_emitter(emitters, i);
    zxv_method2(emitter, "scaleSize", zxv_number(x), zxv_number(y));
    zxv_method1(emitter, "scaleMotion", zxv_number(motion));
  }
}

static zx_value effect_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), emitters = u_get(self, "_emitters"),
           first = u_at(args, 0);
  int op = u_int(binding, 1), n = u_num(emitters, "size"), count = zxv_length(args);
  while (count && u_is_undefined(u_at(args, count - 1))) {
    count--;
  }
  if (op == EF_GET) {
    return emitters;
  }
  if (op == EF_SCALE) {
    float x = u_at_number(args, 0), y = count > 2 ? (float)u_at_number(args, 1) : x;
    effect_scale(self, emitters, x, y, u_at_number(args, count - 1));
    return zxv_undefined();
  }
  if (op == EF_EMITTERS || op == EF_LOAD) {
    effect_read(self, emitters, first);
  }
  if (op == EF_IMAGES || op == EF_LOAD) {
    zx_value images = u_at(args, op == EF_LOAD);
    if (is_file_handle(images)) {
      effect_folder(self, emitters, images);
    } else {
      effect_images(emitters, images, u_at(args, op == EF_LOAD ? 2 : 1));
    }
    return zxv_undefined();
  }
  if (op == EF_DISPOSE) {
    effect_dispose(self, emitters);
  }
  if (op == EF_DISPOSE || op == EF_EMITTERS) {
    return zxv_undefined();
  }
  zx_value box = zxv_undefined();
  if (op == EF_BOUNDS) {
    box = u_get(self, "_bounds");
    if (u_is_null(box)) {
      box = zxv_call0(zxv_import("./vector3.c", "BoundingBox"));
      u_set(self, "_bounds", box);
    }
    zxv_method0(box, "inf");
  }
  for (int i = 0; i < n; i++) {
    zx_value emitter = effect_emitter(emitters, i);
    if (op < EF_CLEANUP) {
      gdx_invoke(emitter, effect_methods[op], args);
    } else if (op == EF_CLEANUP) {
      zxv_method1(emitter, "setCleansUpBlendFunction", first);
    } else if (op == EF_RESET) {
      zxv_method1(emitter, "reset", zxv_boolean(count < 2 || zxv_truth(u_at(args, 1))));
    } else if (op == EF_COMPLETE) {
      if (!zxv_truth(zxv_method0(emitter, "isComplete"))) {
        return zxv_boolean(0);
      }
    } else if (op == EF_DURATION) {
      zxv_method1(emitter, "setContinuous", zxv_boolean(0));
      u_set(emitter, "duration", first);
      u_number(emitter, "durationTimer", 0);
    } else if (op == EF_FIND) {
      zx_value name = zxv_method0(emitter, "getName");
      if (u_is_null(name)) {
        record_null();
      }
      if (zxv_equal(name, first)) {
        return emitter;
      }
    } else if (op == EF_SAVE) {
      if (i) {
        particle_write(first, zxv_string(""));
      }
      zxv_method1(emitter, "save", first);
    } else if (op == EF_BOUNDS) {
      zxv_method1(box, "ext", zxv_method0(emitter, "getBoundingBox"));
    }
  }
  if (op == EF_RESET && (!count || zxv_truth(first))) {
    float x = u_num(self, "xSizeScale"), y = u_num(self, "ySizeScale"),
          motion = u_num(self, "motionScale");
    if (x != 1 || y != 1 || motion != 1) {
      effect_scale(self, emitters, 1 / x, 1 / y, 1 / motion);
      for (int i = 0; i < 3; i++) {
        u_number(self, effect_scales[i], 1);
      }
    }
  }
  return op == EF_COMPLETE ? zxv_boolean(1) : op == EF_FIND ? zxv_null() : box;
}

static zx_value effect_new(zx_value emitter, zx_value args) {
  zx_value self = zxv_object(), source = u_at(args, 0),
           list = zxv_import("./collections.c", "Array"), emitters;
  if (u_is_undefined(source)) {
    emitters = zxv_call1(list, zxv_number(8));
  } else {
    if (u_is_null(source)) {
      record_null();
    }
    zx_value originals = u_get(source, "_emitters");
    emitters = zxv_call0(list);
    for (int i = 0; i < u_num(originals, "size"); i++) {
      zxv_method1(emitters, "add", zxv_call1(emitter, effect_emitter(originals, i)));
    }
  }
  u_set(self, "_emitters", emitters);
  u_set(self, "_bounds", zxv_null());
  u_set(self, "_type", emitter);
  for (int i = 0; i < 3; i++) {
    u_number(self, effect_scales[i], 1);
  }
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    for (int i = 0; i < u_count(effect_methods); i++) {
      gdx_share(methods, effect_methods[i], effect_method, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, EFFECT_CLASS);
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value effect_release(zx_value self, zx_value args) {
  return zxv_method1(u_get(self, "_pool"), "free", self);
}

static zx_value effect_supply(zx_value context, zx_value args) {
  zx_value self =
      effect_new(u_get(context, "emitter"), zxv_list(u_get(context, "effect")));
  u_set(self, "_pool", u_get(context, "pool"));
  zx_value methods;
  if (gdx_class(self, "effect_supply", 0, &methods)) {
    gdx_share_self(methods, "free", effect_release);
    gdx_identify(methods, EFFECT_POOL ".PooledEffect");
  }

  zxv_method0(self, "start");
  return self;
}

/* A returned effect takes the template's exact scale, without rounding twice. */
static zx_value effect_free(zx_value context, zx_value args) {
  zx_value effect = u_at(args, 0), source = u_get(context, "effect");
  gdx_invoke(context, "free", args);
  zxv_method1(effect, "reset", zxv_boolean(0));
  int same = 1;
  for (int i = 0; i < 3; i++) {
    same &= u_num(effect, effect_scales[i]) == u_num(source, effect_scales[i]);
  }
  if (same) {
    return zxv_undefined();
  }
  zx_value emitters = zxv_method0(effect, "getEmitters"),
           templates = zxv_method0(source, "getEmitters");
  for (int i = 0; i < u_num(emitters, "size"); i++) {
    zx_value emitter = effect_emitter(emitters, i),
             original = effect_emitter(templates, i);
    zxv_method1(emitter, "matchSize", original);
    zxv_method1(emitter, "matchMotion", original);
  }
  for (int i = 0; i < 3; i++) {
    u_set(effect, effect_scales[i], u_get(source, effect_scales[i]));
  }
  return zxv_undefined();
}

static zx_value effect_pool_new(zx_value emitter, zx_value args) {
  const char *base = "com.badlogic.gdx.utils.DefaultPool";
  zx_value context = zxv_record("emitter", emitter, "effect", u_at(args, 0)),
           self = zxv_call3(zxv_import("./collections.c", "DefaultPool"),
                            zxv_bind(effect_supply, context), u_at(args, 1),
                            u_at(args, 2));
  u_set(context, "pool", self);
  u_set(context, "free", u_get(self, "free"));
  u_set(self, "free", zxv_bind(effect_free, context));
  zxv_set(self, gdx_marker(zxv_string(base)), zxv_undefined());
  return gdx_identify(self, EFFECT_POOL);
}
#endif
