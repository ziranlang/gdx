#ifndef GDX_SCENE_PARTICLE_H
#define GDX_SCENE_PARTICLE_H

/* An actor that plays a particle effect at its position. The effect advances
 * while drawing, when the position is current. */
enum {
  PA_DRAW,
  PA_ACT,
  PA_START,
  PA_CANCEL,
  PA_ALLOW,
  PA_DISPOSE,
  PA_RUNNING,
  PA_EFFECT,
  PA_RESETS,
  PA_SET_RESETS,
  PA_REMOVES,
  PA_SET_REMOVES
};

static const char *const particle_actor_methods[] = {
    "draw",         "act",          "start",     "cancel",         "allowCompletion",
    "dispose",      "isRunning",    "getEffect", "isResetOnStart", "setResetOnStart",
    "isAutoRemove", "setAutoRemove"};

static zx_value particle_actor_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), effect = u_get(self, "_effect");
  int op = u_int(binding, 1);
  if (op == PA_DRAW) {
    zxv_method2(effect, "setPosition", zxv_method0(self, "getX"),
                zxv_method0(self, "getY"));
    if (u_num(self, "_lastDelta") > 0) {
      zxv_method1(effect, "update", u_get(self, "_lastDelta"));
      u_number(self, "_lastDelta", 0);
    }
    if (zxv_truth(u_get(self, "_running"))) {
      zxv_method1(effect, "draw", u_at(args, 0));
      u_set(self, "_running",
            zxv_boolean(!zxv_truth(zxv_method0(effect, "isComplete"))));
    }
  } else if (op == PA_ACT) {
    zxv_call(u_get(self, "_act"), args);
    u_number(self, "_lastDelta",
             (float)u_num(self, "_lastDelta") + (float)u_at_number(args, 0));
    if (zxv_truth(u_get(self, "_removes")) &&
        zxv_truth(zxv_method0(effect, "isComplete"))) {
      zxv_method0(self, "remove");
    }
  } else if (op == PA_START) {
    u_set(self, "_running", zxv_boolean(1));
    if (zxv_truth(u_get(self, "_resets"))) {
      zxv_method1(effect, "reset", zxv_boolean(0));
    }
    zxv_method0(effect, "start");
  } else if (op == PA_CANCEL) {
    u_set(self, "_running", zxv_boolean(1));
  } else if (op == PA_ALLOW) {
    zxv_method0(effect, "allowCompletion");
  } else if (op == PA_SET_RESETS || op == PA_SET_REMOVES) {
    u_set(self, op == PA_SET_RESETS ? "_resets" : "_removes", u_at(args, 0));
    return self;
  } else if (op == PA_DISPOSE) {
    if (zxv_truth(u_get(self, "_owns"))) {
      zxv_method0(effect, "dispose");
    }
  } else {
    return u_get(self, op == PA_RUNNING  ? "_running"
                       : op == PA_EFFECT ? "_effect"
                       : op == PA_RESETS ? "_resets"
                                         : "_removes");
  }
  return zxv_undefined();
}

/* Each change of the actor's scale multiplies the effect's scale. */
static zx_value particle_actor_scale(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  float x = u_num(self, "scaleX"), y = u_num(self, "scaleY");
  zxv_call(u_at(binding, 1), args);
  if (x != u_num(self, "scaleX") || y != u_num(self, "scaleY")) {
    zx_value tall = u_get(self, "scaleY");
    zxv_method3(u_get(self, "_effect"), "scaleEffect", u_get(self, "scaleX"), tall,
                tall);
  }
  return zxv_undefined();
}

static zx_value particle_actor_new(zx_value binding, zx_value args) {
  zx_value self = scene_actor_new(binding, zxv_array());
  zx_value effect = u_at(args, 0);
  int file =
      u_is_object(effect) && u_is_function(u_get(effect, "nameWithoutExtension"));
  if (file) {
    effect = zxv_call0(zxv_import("./records.c", "ParticleEffect"));
    zxv_method2(effect, "load", u_at(args, 0), u_at(args, 1));
  }
  u_set(self, "_effect", effect);
  u_set(self, "_owns", zxv_boolean(file));
  u_set(self, "_resets", file ? zxv_boolean(0) : u_at(args, 1));
  u_set(self, "_removes", zxv_boolean(0));
  u_set(self, "_running", zxv_boolean(0));
  u_number(self, "_lastDelta", 0);
  u_set(self, "_act", u_get(self, "act"));
  for (int i = 0; i < u_count(particle_actor_methods); i++) {
    u_set(self, particle_actor_methods[i], u_bind(particle_actor_method, self, i, 0));
  }
  const char *scales[] = {"setScale", "setScaleX", "setScaleY", "scaleBy"};
  for (int i = 0; i < 4; i++) {
    u_set(self, scales[i],
          zxv_bind(particle_actor_scale, zxv_list(self, u_get(self, scales[i]))));
  }
  gdx_implement(self, "com.badlogic.gdx.utils.Disposable");
  return gdx_identify(self, SCENE_BASE "ui.ParticleEffectActor");
}
#endif
