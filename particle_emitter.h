#ifndef GDX_PARTICLE_EMITTER_H
#define GDX_PARTICLE_EMITTER_H
#include "particle_values.h"

static zx_value particle_value(int kind, zx_value scratch) {
  zx_value self = particle_curve_value(kind, scratch, 0);
  if (kind == PV_SHAPE) {
    zx_value data = u_get(self, "__particleValue");
    u_set(data, "shape", u_get(zxv_import("./contracts.c", "SpawnShape"), "point"));
    u_set(data, "side", u_get(zxv_import("./contracts.c", "SpawnEllipseSide"), "both"));
  }
  return self;
}

static zx_value particle_value_new(zx_value binding, zx_value args) {
  return particle_value(u_int(binding, 1), u_at(binding, 0));
}

/* Headless configuration of a 2D emitter. The particle simulation and drawing
 * APIs are separate from these editor operations. */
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
      u_set(data, "allocated", zxv_boolean(1));
    }
  } else if (op == EM_POSITION) {
    if (zxv_truth(u_get(data, "isAttached")) && !zxv_truth(u_get(data, "allocated"))) {
      record_null();
    }
    u_set(data, "getX", gdx_field_number(first, 0));
    u_set(data, "getY", gdx_field_number(u_at(args, 1), 0));
  } else if (op == EM_ALLOW) {
    u_set(data, "getAllowCompletion", zxv_boolean(1));
    u_set(self, "durationTimer", u_get(self, "duration"));
  } else if (op == EM_COMPLETE) {
    return zxv_boolean((!zxv_truth(u_get(data, "isContinuous")) ||
                        zxv_truth(u_get(data, "getAllowCompletion"))) &&
                       u_num(self, "durationTimer") >= u_num(self, "duration"));
  } else if (op == EM_PERCENT) {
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
    zx_value target = zxv_call0(u_get(self, key));
    if (op == EM_FLIP) {
      particle_scale(u_get(target, "__particleValue"), -1,
                     !(channel->transforms & OFFSET));
    } else if (op >= EM_MATCH) {
      zxv_method1(target, "set", zxv_call0(u_get(first, key)));
    } else {
      zxv_method1(target, "scale",
                  (channel->transforms & SIZE_Y) && zxv_length(args) > 1 ? u_at(args, 1)
                                                                         : first);
    }
  }
  return zxv_undefined();
}

static zx_value particle_channel(zx_value value, zx_value args) {
  return value;
}

static zx_value emitter_new(zx_value scratch, zx_value args) {
  zx_value self = zxv_object(), data = zxv_object(), storage = zxv_object(),
           source = u_at(args, 0);
  int copy = zxv_length(args) > 0;
  if (copy && u_is_null(source)) {
    record_null();
  }
  u_set(self, "__emitter", data);
  gdx_number_field(self, storage, "duration", 0, zxv_number(1));
  gdx_number_field(self, storage, "durationTimer", 0, zxv_number(0));
  u_set(data, "allocated", zxv_boolean(copy));
  for (int i = 0; i < u_count(emitter_getters); i++) {
    const char *key = emitter_getters[i];
    zx_value value = zxv_boolean(i == EM_ADDITIVE || i == EM_CLEAN);
    if (copy && i != EM_ALLOWED) {
      value = zxv_call0(u_get(source, key));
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
    u_set(self, key, u_bind(emitter_config, self, EM_GET, i));
    if (i < u_count(emitter_setters)) {
      u_set(self, emitter_setters[i], u_bind(emitter_config, self, EM_PUT, i));
    }
  }
  const char *ops[] = {"setPosition",        "allowCompletion", "isComplete",
                       "getPercentComplete", "flipY",           "scaleSize",
                       "scaleMotion",        "matchSize",       "matchXSize",
                       "matchYSize",         "matchMotion"};
  for (int i = 0; i < u_count(ops); i++) {
    int op = i + EM_POSITION;
    if (op < EM_FLIP) {
      u_set(self, ops[i], u_bind(emitter_config, self, op, 0));
    } else {
      u_set(self, ops[i], u_bind(emitter_transform, self, op, 0));
    }
  }
  for (int i = 0; i < u_count(particle_channels); i++) {
    const ParticleChannel *channel = &particle_channels[i];
    zx_value value = particle_value(channel->kind, scratch);
    if (copy) {
      zx_value src = zxv_call0(u_get(source, channel->getter));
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
    u_set(self, channel->getter, zxv_bind(particle_channel, value));
  }
  return self;
}
#endif
