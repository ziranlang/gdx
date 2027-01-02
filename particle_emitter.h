#ifndef GDX_PARTICLE_EMITTER_H
#define GDX_PARTICLE_EMITTER_H
#include "particle_values.h"
#include "particle_text.h"

#define EMITTER_CLASS "com.badlogic.gdx.graphics.g2d.ParticleEmitter"

static const char *const particle_classes[] = {EMITTER_CLASS ".ParticleValue",
                                               EMITTER_CLASS ".NumericValue",
                                               EMITTER_CLASS ".RangedNumericValue",
                                               EMITTER_CLASS ".ScaledNumericValue",
                                               EMITTER_CLASS
                                               ".IndependentScaledNumericValue",
                                               EMITTER_CLASS ".GradientColorValue",
                                               EMITTER_CLASS ".SpawnShapeValue"};

static zx_value particle_value(int kind, zx_value scratch) {
  zx_value self = particle_curve_value(kind, scratch, 0),
           data = u_get(self, "__particleValue"), methods;
  if (gdx_class(self, "emitter_value", 0, &methods)) {
    int range = kind == PV_SCALED || kind == PV_INDEPENDENT;
    gdx_share_self(methods, "save", particle_value_save);
    gdx_share_self(methods, "load", particle_value_load);
    gdx_identify(methods, particle_classes[PV_BASE]);
    for (int i = PV_RANGE; range && i < kind; i++) {
      gdx_identify(methods, particle_classes[i]);
    }
    gdx_identify(methods, particle_classes[kind]);
  }
  if (kind == PV_SHAPE) {
    u_set(data, "shape", u_get(zxv_import("./contracts.c", "SpawnShape"), "point"));
    u_set(data, "side", u_get(zxv_import("./contracts.c", "SpawnEllipseSide"), "both"));
  }
  return self;
}

static zx_value particle_value_new(zx_value binding, zx_value args) {
  return particle_value(u_int(binding, 1), u_at(binding, 0));
}

static zx_value particle_class(zx_value scratch, int kind) {
  int parent = kind == PV_SCALED || kind == PV_INDEPENDENT ? kind - 1 : PV_BASE;
  return gdx_register(u_bind(particle_value_new, scratch, kind, 0),
                      particle_classes[kind],
                      GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
                      kind == PV_BASE ? 0 : particle_classes[parent]);
}

/* Configuration of a 2D emitter. particle_motion.h simulates and draws it. */
typedef struct {
  const char *getter;
  int kind;
  int always;
  int transforms;
} ParticleChannel;

enum { SIZE_X = 1, SIZE_Y = 2, MOTION = 4, FLIP_Y = 8, OFFSET = 16 };

static const ParticleChannel particle_channels[] = {
    {"getXScale", PV_SCALED, 1, SIZE_X},
    {"getSpawnWidth", PV_SCALED, 1, SIZE_X},
    {"getXOffsetValue", PV_SCALED, 0, SIZE_X | OFFSET},
    {"getYScale", PV_SCALED, 0, SIZE_Y},
    {"getSpawnHeight", PV_SCALED, 1, SIZE_Y},
    {"getYOffsetValue", PV_SCALED, 0, SIZE_Y | OFFSET | FLIP_Y},
    {"getVelocity", PV_SCALED, 0, MOTION},
    {"getWind", PV_SCALED, 0, MOTION | FLIP_Y},
    {"getGravity", PV_SCALED, 0, MOTION | FLIP_Y},
    {"getAngle", PV_SCALED, 0, FLIP_Y},
    {"getRotation", PV_SCALED, 0, FLIP_Y},
    {"getDelay", PV_RANGE, 0, 0},
    {"getDuration", PV_RANGE, 1, 0},
    {"getLife", PV_INDEPENDENT, 1, 0},
    {"getLifeOffset", PV_INDEPENDENT, 0, 0},
    {"getEmission", PV_SCALED, 1, 0},
    {"getTint", PV_GRADIENT, 1, 0},
    {"getTransparency", PV_SCALED, 1, 0},
    {"getSpawnShape", PV_SHAPE, 1, 0}};

enum {
  EM_ATTACHED,
  EM_CONTINUOUS,
  EM_ALIGNED,
  EM_ADDITIVE,
  EM_CLEAN,
  EM_BEHIND,
  EM_PREMULT,
  EM_MIN,
  EM_MAX,
  EM_NAME,
  EM_MODE,
  EM_PATHS,
  EM_X,
  EM_Y,
  EM_ALLOWED
};

static const char *emitter_getters[] = {"isAttached",
                                        "isContinuous",
                                        "isAligned",
                                        "isAdditive",
                                        "cleansUpBlendFunction",
                                        "isBehind",
                                        "isPremultipliedAlpha",
                                        "getMinParticleCount",
                                        "getMaxParticleCount",
                                        "getName",
                                        "getSpriteMode",
                                        "getImagePaths",
                                        "getX",
                                        "getY",
                                        "getAllowCompletion"};
static const char *emitter_setters[] = {"setAttached",
                                        "setContinuous",
                                        "setAligned",
                                        "setAdditive",
                                        "setCleansUpBlendFunction",
                                        "setBehind",
                                        "setPremultipliedAlpha",
                                        "setMinParticleCount",
                                        "setMaxParticleCount",
                                        "setName",
                                        "setSpriteMode",
                                        "setImagePaths"};

enum {
  EM_GET,
  EM_PUT,
  EM_POSITION,
  EM_ALLOW,
  EM_COMPLETE,
  EM_PERCENT,
  EM_FLIP,
  EM_SIZE,
  EM_MOTION,
  EM_MATCH,
  EM_MATCH_X,
  EM_MATCH_Y,
  EM_MATCH_MOTION
};

#include "particle_motion.h"

static zx_value emitter_config(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           data = u_get(self, "__emitter");
  int op = u_int(binding, 1), field = u_int(binding, 2);
  if (op == EM_GET) {
    return u_get(data, emitter_getters[field]);
  }
  if (op == EM_PUT) {
    if (field == EM_MIN || field == EM_MAX) {
      first = gdx_field_number(first, 1);
    }
    u_set(data, emitter_getters[field], first);
    if (field == EM_MAX) {
      if (zxv_as_number(first) < 0) {
        zxv_throw(zxv_record("name", zxv_string("NegativeArraySizeException")));
      }
      emitter_allocate(data, zxv_as_number(first));
    }
  } else if (op == EM_POSITION) {
    float x = u_at_number(args, 0), y = u_at_number(args, 1);
    zx_value active = zxv_truth(u_get(data, "isAttached")) ? emitter_slots(data)
                                                           : zxv_array(),
             moved[] = {zxv_number(x - (float)u_num(data, "getX")),
                        zxv_number(y - (float)u_num(data, "getY"))};
    for (int i = 0; i < zxv_length(active); i++) {
      if (zxv_truth(u_at(active, i))) {
        zxv_method2(u_at(u_get(data, "particles"), i), "translate", moved[0], moved[1]);
      }
    }
    u_number(data, "getX", x);
    u_number(data, "getY", y);
  } else if (op == EM_ALLOW) {
    u_set(data, "getAllowCompletion", zxv_boolean(1));
    u_set(self, "durationTimer", u_get(self, "duration"));
  } else if (op == EM_COMPLETE) {
    return zxv_boolean((!zxv_truth(u_get(data, "isContinuous")) ||
                        zxv_truth(u_get(data, "getAllowCompletion"))) &&
                       u_num(data, "delayTimer") >= u_num(data, "delay") &&
                       !u_num(data, "activeCount") &&
                       u_num(self, "durationTimer") >= u_num(self, "duration"));
  } else if (op == EM_PERCENT) {
    if (u_num(data, "delayTimer") < u_num(data, "delay")) {
      return zxv_number(0);
    }
    float fraction =
        (float)u_num(self, "durationTimer") / (float)u_num(self, "duration");
    return zxv_number(fraction > 1 ? 1 : fraction);
  }
  return zxv_undefined();
}

static zx_value emitter_transform(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op >= EM_MATCH && u_is_null(first)) {
    record_null();
  }
  /* Each size axis consists of scale, spawn dimension and offset. Motion uses
   * velocity, wind and gravity. Flip reverses only the low range of Y offset. */
  int mask = SIZE_X | SIZE_Y;
  if (op == EM_FLIP) {
    mask = FLIP_Y;
  } else if (op == EM_MOTION || op == EM_MATCH_MOTION) {
    mask = MOTION;
  } else if (op == EM_MATCH_X) {
    mask = SIZE_X;
  } else if (op == EM_MATCH_Y) {
    mask = SIZE_Y;
  }
  for (int i = 0; i < u_count(particle_channels); i++) {
    const ParticleChannel *channel = &particle_channels[i];
    if (!(channel->transforms & mask)) {
      continue;
    }
    const char *key = channel->getter;
    zx_value target = gdx_invoke(self, key, zxv_array());
    if (op == EM_FLIP) {
      particle_scale(u_get(target, "__particleValue"), -1,
                     !(channel->transforms & OFFSET));
    } else if (op >= EM_MATCH) {
      zxv_method1(target, "set", gdx_invoke(first, key, zxv_array()));
    } else {
      zxv_method1(target, "scale",
                  (channel->transforms & SIZE_Y) && zxv_length(args) > 1 ? u_at(args, 1)
                                                                         : first);
    }
  }
  return zxv_undefined();
}

/* A value that the emitter keeps under the name of its getter. */
static zx_value particle_channel(zx_value binding, zx_value args) {
  return zxv_get(u_get(u_at(binding, 0), "__channels"), u_at(binding, 1));
}

static void emitter_share(zx_value methods) {
  static const char *const ops[] = {
      "setPosition", "allowCompletion", "isComplete",  "getPercentComplete",
      "flipY",       "scaleSize",       "scaleMotion", "matchSize",
      "matchXSize",  "matchYSize",      "matchMotion"};
  gdx_share_number(methods, "duration", GDX_FLOAT);
  gdx_share_number(methods, "durationTimer", GDX_FLOAT);
  for (int i = 0; i < u_count(emitter_getters); i++) {
    gdx_share(methods, emitter_getters[i], emitter_config, EM_GET, i);
  }
  for (int i = 0; i < u_count(emitter_setters); i++) {
    gdx_share(methods, emitter_setters[i], emitter_config, EM_PUT, i);
  }
  for (int i = 0; i < u_count(ops); i++) {
    int op = i + EM_POSITION;
    if (op < EM_FLIP) {
      gdx_share(methods, ops[i], emitter_config, op, 0);
    } else {
      gdx_share(methods, ops[i], emitter_transform, op, 0);
    }
  }
  for (int i = 0; i < u_count(particle_channels); i++) {
    const char *getter = particle_channels[i].getter;
    gdx_share_with(methods, getter, particle_channel, zxv_list(zxv_string(getter)));
  }
  gdx_identify(methods, EMITTER_CLASS);
}

static zx_value emitter_new(zx_value scratch, zx_value args) {
  zx_value self = zxv_object(), data = zxv_object(), channels = zxv_object(),
           source = u_at(args, 0), methods;
  if (gdx_class(self, "emitter", 0, &methods)) {
    emitter_share(methods);
  }
  int copy = !u_is_undefined(source);
  if (copy && u_is_null(source)) {
    record_null();
  }
  int reads = copy && u_is_undefined(u_get(source, "__emitter"));
  copy = copy && !reads;
  u_set(self, "__emitter", data);
  u_set(self, "__channels", channels);
  u_number(self, "duration", 1);
  u_number(self, "durationTimer", 0);
  for (int i = 0; i < u_count(emitter_getters); i++) {
    const char *key = emitter_getters[i];
    zx_value value = zxv_boolean(i == EM_ADDITIVE || i == EM_CLEAN);
    if (copy && i != EM_ALLOWED) {
      value = gdx_invoke(source, key, zxv_array());
    } else if (i == EM_MIN || i == EM_X || i == EM_Y) {
      value = zxv_number(0);
    } else if (i == EM_MAX) {
      value = zxv_number(4);
    } else if (i == EM_NAME) {
      value = zxv_null();
    } else if (i == EM_MODE) {
      value = u_get(zxv_import("./contracts.c", "SpriteMode"), "single");
    }
    if (i == EM_PATHS) {
      zx_value ctor = zxv_import("./collections.c", "Array");
      if (copy && u_is_null(value)) {
        record_null();
      }
      value = copy ? zxv_call1(ctor, value) : zxv_call0(ctor);
    }
    u_set(data, key, value);
  }
  emitter_motion_init(self, data, copy ? source : zxv_undefined());
  for (int i = 0; i < u_count(particle_channels); i++) {
    const ParticleChannel *channel = &particle_channels[i];
    zx_value value = particle_value(channel->kind, scratch);
    if (copy) {
      zx_value src = gdx_invoke(source, channel->getter, zxv_array());
      /* Offsets are declared RangedNumericValue. The copy constructor invokes
       * that load overload even though their runtime class is scaled. */
      if (channel->transforms & OFFSET) {
        zx_value from = u_get(src, "__particleValue"),
                 to = u_get(value, "__particleValue");
        for (int j = 0; j <= PV_MAX; j++) {
          if (j != PV_VALUE) {
            u_set(to, particle_keys[j], u_get(from, particle_keys[j]));
          }
        }
      } else {
        zxv_method1(value, "load", src);
      }
    } else if (channel->always) {
      zxv_method1(value, "setAlwaysActive", zxv_boolean(1));
    }
    u_set(channels, channel->getter, value);
  }
  if (reads) {
    zxv_method1(self, "load", source);
  }
  return self;
}
#endif
