#ifndef GDX_PARTICLE_SAVING_H
#define GDX_PARTICLE_SAVING_H
#include "saved_field.h"

/* How the parts of an effect are written to a file, from libGDX 1.14.2 (Apache-2.0). */
#define SAVED_VALUES PARTICLES "values."
#define SAVED_SCALED SAVED_VALUES "ScaledNumericValue"
#define SAVED_RANGE SAVED_VALUES "RangedNumericValue"
#define SAVED_EMITTER PARTICLES "emitters.Emitter"
#define SAVED_REGULAR PARTICLES "emitters.RegularEmitter"
#define SAVED_MODIFIER INFLUENCERS "DynamicsModifier"
#define SAVED_CONTROLLER PARTICLES "ParticleController"
#define SAVED_ASPECT INFLUENCERS "RegionInfluencer.AspectTextureRegion"
#define SAVED_COLORS INFLUENCERS "ColorInfluencer.Single"

static const SavedField saved_fields[] = {
    {SAVED_EMITTER, "minParticleCount", "minParticleCount", "int", NULL, SAVED_PLAIN},
    {SAVED_EMITTER, "maxParticleCount", "maxParticleCount", "int", NULL, SAVED_PLAIN},
    {SAVED_REGULAR, "continous", "__continuous", "boolean", NULL, SAVED_PLAIN},
    {SAVED_REGULAR, "emission", "emissionValue", SAVED_SCALED, NULL, 0},
    {SAVED_REGULAR, "delay", "delayValue", SAVED_RANGE, NULL, 0},
    {SAVED_REGULAR, "duration", "durationValue", SAVED_RANGE, NULL, 0},
    {SAVED_REGULAR, "life", "lifeValue", SAVED_SCALED, NULL, 0},
    {SAVED_REGULAR, "lifeOffset", "lifeOffsetValue", SAVED_SCALED, NULL, 0},
    {INFLUENCERS "SimpleInfluencer", "value", "value", SAVED_SCALED, NULL, 0},
    {INFLUENCERS "SpawnInfluencer", "spawnShape", "spawnShapeValue",
     SAVED_VALUES "SpawnShapeValue", NULL, SAVED_OPEN},
    {SAVED_COLORS, "alpha", "alphaValue", SAVED_SCALED, NULL, 0},
    {SAVED_COLORS, "color", "colorValue", SAVED_VALUES "GradientColorValue", NULL, 0},
    {INFLUENCERS "DynamicsInfluencer", "velocities", "velocities", SAVED_LIST,
     SAVED_MODIFIER, SAVED_OPEN | SAVED_ADD},
    {SAVED_MODIFIER, "isGlobal", "isGlobal", "boolean", NULL, SAVED_PLAIN},
    {SAVED_MODIFIER ".Strength", "strengthValue", "strengthValue", SAVED_SCALED, NULL,
     0},
    {SAVED_MODIFIER ".Angular", "thetaValue", "thetaValue", SAVED_SCALED, NULL, 0},
    {SAVED_MODIFIER ".Angular", "phiValue", "phiValue", SAVED_SCALED, NULL, 0},
    {INFLUENCERS "RegionInfluencer", "regions", "regions", SAVED_LIST, SAVED_ASPECT,
     SAVED_OPEN | SAVED_ADD | SAVED_CLEAR},
    {SAVED_CONTROLLER, "name", "name", "String", NULL, 0},
    {SAVED_CONTROLLER, "emitter", "emitter", SAVED_EMITTER, NULL, SAVED_OPEN},
    {SAVED_CONTROLLER, "influencers", "influencers", SAVED_LIST,
     INFLUENCERS "Influencer", SAVED_OPEN | SAVED_ADD},
    {SAVED_CONTROLLER, "renderer", "renderer", RENDERERS "ParticleControllerRenderer",
     NULL, SAVED_OPEN}};
#include "saved_fields.h"

static void region_save(zx_value self, zx_value manager, zx_value data) {
  zx_value name = u_get(self, "atlasName"), key = zxv_string("atlasAssetData"), out;
  if (u_is_null(name)) {
    return;
  }
  out = zxv_method1(pc_present(data), "getSaveData", key);
  if (u_is_null(out)) {
    out = zxv_method1(data, "createSaveData", key);
  }
  zxv_method2(out, "saveAsset", name, zxv_import("./contracts.c", "TextureAtlas"));
}

static void region_load(zx_value self, zx_value manager, zx_value data) {
  zx_value from = zxv_method1(pc_present(data), "getSaveData",
                              zxv_string("atlasAssetData")),
           regions = u_get(self, "regions"), atlas;
  if (u_is_null(from)) {
    return;
  }
  atlas = zxv_method1(pc_present(manager), "get", zxv_method0(from, "loadAsset"));
  for (int i = 0; i < u_num(regions, "size"); i++) {
    zxv_method1(pc_item(regions, i), "updateUV", atlas);
  }
}

static void model_save(zx_value self, zx_value manager, zx_value data) {
  zx_value out = zxv_method0(pc_present(data), "createSaveData"),
           models = u_get(self, "models");
  for (int i = 0; i < u_num(models, "size"); i++) {
    zxv_method2(
        out, "saveAsset",
        zxv_method1(pc_present(manager), "getAssetFileName", pc_item(models, i)),
        saved_type("com.badlogic.gdx.graphics.g3d.Model"));
  }
}

static void model_load(zx_value self, zx_value manager, zx_value data) {
  zx_value from = zxv_method0(pc_present(data), "getSaveData"), descriptor;
  while (!u_is_null(descriptor = zxv_method0(from, "loadAsset"))) {
    zxv_method1(u_get(self, "models"), "add",
                zxv_method1(pc_present(manager), "get", descriptor));
  }
}

/* Child controllers are kept as places in the effects that own them. */
static void child_save(zx_value self, zx_value manager, zx_value data) {
  zx_value out = zxv_method0(pc_present(data), "createSaveData"),
           type = saved_type(PARTICLES "ParticleEffect"),
           effects =
               zxv_method2(pc_present(manager), "getAll", type, pc_list(zxv_array())),
           left = pc_list(u_get(self, "templates")), all = pc_list(zxv_array());
  for (int i = 0; i < u_num(effects, "size") && u_num(left, "size") > 0; i++) {
    zx_value effect = pc_item(effects, i), places = zxv_null(),
             own = zxv_method0(effect, "getControllers");
    for (int k = 0; k < u_num(left, "size");) {
      zx_value at = zxv_method2(own, "indexOf", pc_item(left, k), zxv_boolean(1));
      if (zxv_as_number(at) < 0) {
        k++;
        continue;
      }
      if (u_is_null(places)) {
        places = zxv_call0(zxv_import("./arrays.c", "IntArray"));
      }
      zxv_method1(left, "removeIndex", zxv_number(k));
      zxv_method1(places, "add", at);
    }
    if (!u_is_null(places)) {
      zxv_method2(out, "saveAsset", zxv_method1(manager, "getAssetFileName", effect),
                  type);
      zxv_method1(all, "add", places);
    }
  }
  zxv_method2(out, "save", zxv_string("indices"), all);
}

static void child_load(zx_value self, zx_value manager, zx_value data) {
  zx_value from = zxv_method0(pc_present(data), "getSaveData"), descriptor,
           all = pc_present(zxv_method1(from, "load", zxv_string("indices")));
  for (int i = 0; !u_is_null(descriptor = zxv_method0(from, "loadAsset")); i++) {
    zx_value effect = zxv_method1(pc_present(manager), "get", descriptor),
             own = zxv_method0(effect, "getControllers"),
             places = zxv_method1(all, "get", zxv_number(i));
    for (int k = 0; k < u_num(places, "size"); k++) {
      zxv_method1(u_get(self, "templates"), "add",
                  zxv_method1(own, "get", zxv_method1(places, "get", zxv_number(k))));
    }
  }
}

/* One of the four hooks that keep a part of an effect. */
static void component_keep(zx_value self, int kind, int op, zx_value args) {
  zx_value manager = u_at(args, 0), data = u_at(args, 1);
  int save = op == PC_SAVE;
  if (op == PC_WRITE || op == PC_READ) {
    saved_io(self, op == PC_READ, args);
  } else if (kind == K_SPAWN) {
    gdx_invoke(u_get(self, "spawnShapeValue"), save ? "save" : "load",
               zxv_list(manager, data));
  } else if (kind >= K_REGION && kind <= K_REGION_ANIMATED) {
    (save ? region_save : region_load)(self, manager, data);
  } else if (kind >= K_MODEL && kind <= K_MODEL_RANDOM) {
    (save ? model_save : model_load)(self, manager, data);
  } else if (kind >= K_CHILD && kind <= K_CHILD_RANDOM) {
    (save ? child_save : child_load)(self, manager, data);
  }
}
#endif
