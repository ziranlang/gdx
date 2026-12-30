#ifndef GDX_PARTICLE_COMPONENT_H
#define GDX_PARTICLE_COMPONENT_H
#include "random_values.h"
#define CONFIGURABLE PARTICLES "ResourceData.Configurable"

/* The parts of a 3D particle controller, from libGDX 1.14.2 (Apache-2.0). Every
 * part has the same hooks, and a controller calls them by name. */
enum {
  K_COMPONENT,
  K_EMITTER,
  K_REGULAR,
  K_INFLUENCER,
  K_SIMPLE,
  K_SCALE,
  K_SPAWN,
  K_COLOR,
  K_COLOR_RANDOM,
  K_COLOR_SINGLE,
  K_DYNAMICS,
  K_MODIFIER,
  K_FACE,
  K_STRENGTH,
  K_SPIN,
  K_CENTRIPETAL,
  K_BROWNIAN,
  K_ANGULAR,
  K_TUMBLE,
  K_POLAR,
  K_TANGENT,
  K_REGION,
  K_REGION_SINGLE,
  K_REGION_RANDOM,
  K_REGION_ANIMATED,
  K_MODEL,
  K_MODEL_SINGLE,
  K_MODEL_RANDOM,
  K_CHILD,
  K_CHILD_SINGLE,
  K_CHILD_RANDOM,
  K_FINALIZER,
  K_RENDERER,
  K_BILLBOARD,
  K_POINT,
  K_INSTANCE,
  K_CHILDREN,
  K_COUNT
};

static const int component_parents[] = {
    -1,           K_COMPONENT,  K_EMITTER,   K_COMPONENT,  K_INFLUENCER, K_SIMPLE,
    K_INFLUENCER, K_INFLUENCER, K_COLOR,     K_COLOR,      K_INFLUENCER, K_INFLUENCER,
    K_MODIFIER,   K_MODIFIER,   K_STRENGTH,  K_STRENGTH,   K_STRENGTH,   K_STRENGTH,
    K_ANGULAR,    K_ANGULAR,    K_ANGULAR,   K_INFLUENCER, K_REGION,     K_REGION,
    K_REGION,     K_INFLUENCER, K_MODEL,     K_MODEL,      K_INFLUENCER, K_CHILD,
    K_CHILD,      K_INFLUENCER, K_COMPONENT, K_RENDERER,   K_RENDERER,   K_RENDERER,
    K_RENDERER};

#define INFLUENCERS PARTICLES "influencers."

static const char *const component_names[] = {
    PARTICLES "ParticleControllerComponent",
    PARTICLES "emitters.Emitter",
    PARTICLES "emitters.RegularEmitter",
    INFLUENCERS "Influencer",
    INFLUENCERS "SimpleInfluencer",
    INFLUENCERS "ScaleInfluencer",
    INFLUENCERS "SpawnInfluencer",
    INFLUENCERS "ColorInfluencer",
    INFLUENCERS "ColorInfluencer.Random",
    INFLUENCERS "ColorInfluencer.Single",
    INFLUENCERS "DynamicsInfluencer",
    INFLUENCERS "DynamicsModifier",
    INFLUENCERS "DynamicsModifier.FaceDirection",
    INFLUENCERS "DynamicsModifier.Strength",
    INFLUENCERS "DynamicsModifier.Rotational2D",
    INFLUENCERS "DynamicsModifier.CentripetalAcceleration",
    INFLUENCERS "DynamicsModifier.BrownianAcceleration",
    INFLUENCERS "DynamicsModifier.Angular",
    INFLUENCERS "DynamicsModifier.Rotational3D",
    INFLUENCERS "DynamicsModifier.PolarAcceleration",
    INFLUENCERS "DynamicsModifier.TangentialAcceleration",
    INFLUENCERS "RegionInfluencer",
    INFLUENCERS "RegionInfluencer.Single",
    INFLUENCERS "RegionInfluencer.Random",
    INFLUENCERS "RegionInfluencer.Animated",
    INFLUENCERS "ModelInfluencer",
    INFLUENCERS "ModelInfluencer.Single",
    INFLUENCERS "ModelInfluencer.Random",
    INFLUENCERS "ParticleControllerInfluencer",
    INFLUENCERS "ParticleControllerInfluencer.Single",
    INFLUENCERS "ParticleControllerInfluencer.Random",
    INFLUENCERS "ParticleControllerFinalizerInfluencer",
    RENDERERS "ParticleControllerRenderer",
    RENDERERS "BillboardRenderer",
    RENDERERS "PointSpriteRenderer",
    RENDERERS "ModelInstanceRenderer",
    RENDERERS "ParticleControllerControllerRenderer"};

enum {
  PC_ACTIVATE,
  PC_KILL,
  PC_UPDATE,
  PC_INIT,
  PC_START,
  PC_END,
  PC_DISPOSE,
  PC_ALLOCATE,
  PC_SAVE,
  PC_LOAD,
  PC_WRITE,
  PC_READ,
  PC_SET,
  PC_COPY
};

static zx_value component_new(zx_value kind, zx_value args);

static zx_value pc_present(zx_value value) {
  if (u_is_null(value) || u_is_undefined(value)) {
    px_throw("NullPointerException", zxv_null());
  }
  return value;
}

/* Java keeps an integer in range when it converts a float. */
static int pc_int(float value) {
  if (value != value) {
    return 0;
  }
  return value >= 2147483648.0f    ? 2147483647
         : value <= -2147483648.0f ? -2147483647 - 1
                                   : (int)value;
}

static float pc_at(zx_value data, int i) {
  channel_check(data, i);
  return (float)u_at_number(data, i);
}

static void pc_put(zx_value data, int i, float value) {
  channel_check(data, i);
  zxv_set(data, zxv_number(i), zxv_number(value));
}

static void pc_move(zx_value data, int i, float value) {
  pc_put(data, i, pc_at(data, i) + value);
}

static zx_value pc_particles(zx_value self) {
  return pc_present(u_get(pc_present(u_get(self, "controller")), "particles"));
}

static int pc_size(zx_value self) {
  return u_num(pc_particles(self), "size");
}

static zx_value pc_channel(const char *name) {
  return u_get(zxv_import("./contracts.c", "ParticleChannels"), name);
}

static void pc_add(zx_value self, const char *field, const char *name) {
  u_set(self, field, zxv_method1(pc_particles(self), "addChannel", pc_channel(name)));
}

static void pc_find(zx_value self, const char *field, const char *name) {
  u_set(self, field, zxv_method1(pc_particles(self), "getChannel", pc_channel(name)));
}

/* Channels of one descriptor share it and take a new number for each use. */
static void pc_add_shared(zx_value self, const char *field, const char *name) {
  zx_value channels = pc_present(u_get(u_get(self, "controller"), "particleChannels"));
  u_set(pc_channel(name), "id", zxv_method0(channels, "newId"));
  pc_add(self, field, name);
}

static zx_value pc_data(zx_value self, const char *field) {
  return u_get(pc_present(u_get(self, field)), "data");
}

static int pc_stride(zx_value self, const char *field) {
  return u_num(pc_present(u_get(self, field)), "strideSize");
}

static zx_value pc_list(zx_value items) {
  return zxv_call1(zxv_import("./collections.c", "Array"), items);
}

/* Java passes several values, one array of them, or none. */
static zx_value pc_spread(zx_value args) {
  zx_value first = u_at(args, 0);
  if (gdx_count(args) == 1 && zxv_is_array(first)) {
    return first;
  }
  zx_value items = zxv_array();
  for (int i = 0; i < gdx_count(args); i++) {
    u_push(items, u_at(args, i));
  }
  return items;
}

static zx_value pc_item(zx_value list, int i) {
  return u_at(u_get(list, "items"), i);
}

static zx_value pc_copies(zx_value list) {
  zx_value out = zxv_array();
  for (int i = 0; i < u_num(list, "size"); i++) {
    u_push(out, zxv_method0(pc_present(pc_item(list, i)), "copy"));
  }
  return out;
}

static zx_value pc_value(const char *name) {
  zx_value make = u_is(zxv_string(name), "GradientColorValue")
                      ? zxv_import("./contracts.c", "GradientColorValue")
                  : u_is(zxv_string(name), "RangedNumericValue")
                      ? zxv_import("./contracts.c", "RangedNumericValue")
                      : zxv_import("./contracts.c", "ScaledNumericValue");
  return zxv_call0(make);
}

static int pc_relative(zx_value value) {
  return zxv_truth(zxv_method0(value, "isRelative"));
}

static float pc_low(zx_value value) {
  return zxv_as_number(zxv_method0(value, "newLowValue"));
}

static float pc_high(zx_value value) {
  return zxv_as_number(zxv_method0(value, "newHighValue"));
}

static float pc_scale(zx_value value, float percent) {
  return zxv_as_number(zxv_method1(value, "getScale", zxv_number(percent)));
}

/* A particle keeps the start of a value and its distance to the end. */
static void pc_range(zx_value value, zx_value data, int at, float factor) {
  float start = pc_low(value) * factor, diff = pc_high(value) * factor;
  if (!pc_relative(value)) {
    diff -= start;
  }
  pc_put(data, at, start);
  pc_put(data, at + 1, diff);
}

static float pc_blend(zx_value value, zx_value data, int at, float percent) {
  return pc_at(data, at) + pc_at(data, at + 1) * pc_scale(value, percent);
}

static zx_value pc_vector(void) {
  return zxv_call0(zxv_import("./vector3.c", "Vector3"));
}

static zx_value pc_set3(zx_value vector, float x, float y, float z) {
  return zxv_method3(vector, "set", zxv_number(x), zxv_number(y), zxv_number(z));
}

static zx_value pc_turn(zx_value transform) {
  zx_value turn = zxv_call0(zxv_import("./math.c", "Quaternion"));
  zxv_method2(transform, "getRotation", turn, zxv_boolean(1));
  return turn;
}

static void pc_put_turn(zx_value data, int at, zx_value turn) {
  pc_put(data, at, u_num(turn, "x"));
  pc_put(data, at + 1, u_num(turn, "y"));
  pc_put(data, at + 2, u_num(turn, "z"));
  pc_put(data, at + 3, u_num(turn, "w"));
}

static zx_value pc_random(void) {
  return u_get(zxv_import("./math.c", "MathUtils"), "random");
}

static int component_is(zx_value self, const char *name) {
  return zxv_truth(zxv_get(self, gdx_marker(zxv_string(name))));
}
#endif
