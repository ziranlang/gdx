#ifndef GDX_PARTICLE_EFFECT_LOADER_H
#define GDX_PARTICLE_EFFECT_LOADER_H

/* Loads and saves the files of 3D particle effects, from libGDX 1.14.2 (Apache-2.0). */
#define EFFECT_LOADER PARTICLES "ParticleEffectLoader"
#define EFFECT_LOAD EFFECT_LOADER ".ParticleEffectLoadParameter"
#define EFFECT_SAVE EFFECT_LOADER ".ParticleEffectSaveParameter"

enum { EFFECT_NEEDS, EFFECT_ASYNC, EFFECT_SYNC, EFFECT_WRITE };

static zx_value effect_files(void) {
  return px_need(u_get(zxv_import("./services.c", "services"), "files"));
}

static zx_value effect_needs(zx_value self, zx_value name, zx_value file,
                             zx_value params) {
  zx_value json = zxv_call0(zxv_import("./json.c", "Json")),
           list = zxv_call0(zxv_import("./collections.c", "Array")),
           data = zxv_method2(json, "fromJson", resources_class_of(RESOURCES), file),
           assets = zxv_method0(px_need(data), "getAssets");
  u_push(u_get(self, "_items"), zxv_list(name, data));
  for (int i = 0; i < u_num(assets, "size"); i++) {
    zx_value asset = u_at(u_get(assets, "items"), i), path = u_get(asset, "filename"),
             type = u_get(asset, "type"),
             found = gdx_invoke(self, "resolve", zxv_list(path)), needed;
    /* A file that is not where the effect says may be beside the effect. */
    if (!zxv_truth(zxv_method0(found, "exists"))) {
      zx_value own = zxv_method0(zxv_method1(effect_files(), "internal", path), "name");
      path =
          zxv_method0(zxv_method1(zxv_method0(file, "parent"), "child", own), "path");
      u_set(asset, "filename", path);
    }
    needed = asset_descriptor(asset);
    if (u_is(u_get(gdx_class_info(type), "name"), PARTICLES "ParticleEffect")) {
      needed =
          zxv_call3(zxv_import("./assets.c", "AssetDescriptor"), path, type, params);
    }
    zxv_method1(list, "add", needed);
  }
  return list;
}

static zx_value effect_finish(zx_value self, zx_value manager, zx_value name,
                              zx_value params) {
  zx_value items = u_get(self, "_items"), left = zxv_array(), data = zxv_null(), effect;
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value item = u_at(items, i);
    if (u_is_null(data) && zxv_equal(u_at(item, 0), name)) {
      data = u_at(item, 1);
    } else {
      u_push(left, item);
    }
  }
  u_set(self, "_items", left);
  effect = px_need(u_get(px_need(data), "resource"));
  zxv_method2(effect, "load", manager, data);
  if (!u_is_null(params) && !u_is_undefined(params)) {
    zx_value batches = u_get(params, "batches");
    for (int i = 0; !u_is_null(batches) && i < u_num(batches, "size"); i++) {
      gdx_invoke(u_at(u_get(batches, "items"), i), "load", zxv_list(manager, data));
    }
    zxv_method1(effect, "setBatch", batches);
  }
  return effect;
}

/* Only the settings of batches that draw a part of the effect are kept. */
static void effect_save(zx_value effect, zx_value params) {
  zx_value data = resources_new(zxv_null(), zxv_list(px_need(effect))),
           manager = u_get(px_need(params), "manager"), json,
           batches = u_get(params, "batches"),
           parts = zxv_method0(effect, "getControllers");
  zxv_method2(effect, "save", manager, data);
  for (int i = 0; !u_is_null(batches) && i < u_num(batches, "size"); i++) {
    zx_value batch = u_at(u_get(batches, "items"), i);
    int fits = 0;
    for (int k = 0; !fits && k < u_num(parts, "size"); k++) {
      zx_value renderer = px_need(u_get(u_at(u_get(parts, "items"), k), "renderer"));
      fits = zxv_truth(gdx_invoke(renderer, "isCompatible", zxv_list(batch)));
    }
    if (fits) {
      gdx_invoke(batch, "save", zxv_list(manager, data));
    }
  }
  json = zxv_call1(zxv_import("./json.c", "Json"), u_get(params, "jsonOutputType"));
  if (zxv_truth(u_get(params, "prettyPrint"))) {
    zxv_method2(px_need(u_get(params, "file")), "writeString",
                zxv_method1(json, "prettyPrint", data), zxv_boolean(0));
  } else {
    zxv_method2(json, "toJson", data, px_need(u_get(params, "file")));
  }
}

static zx_value effect_loader_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  switch (u_int(binding, 1)) {
  case EFFECT_NEEDS:
    return effect_needs(self, first, second, u_at(args, 2));
  case EFFECT_SYNC:
    return effect_finish(self, first, second, u_at(args, 3));
  case EFFECT_WRITE:
    effect_save(first, second);
    break;
  }
  return zxv_undefined();
}

static zx_value effect_loader_new(zx_value context, zx_value args) {
  zx_value self =
      zxv_call1(zxv_import("./assets.c", "AsynchronousAssetLoader"), u_at(args, 0));
  u_set(self, "_items", zxv_array());
  zx_value methods;
  if (gdx_class(self, "effect_loader", 0, &methods)) {
    static const char *names[] = {"getDependencies", "loadAsync", "loadSync", "save"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], effect_loader_call, i, 0);
    }
    gdx_identify(methods, EFFECT_LOADER);
  }

  return self;
}

static zx_value effect_params_new(zx_value save, zx_value args) {
  zx_value self = zxv_call0(zxv_import("./assets.c", "AssetLoaderParameters"));
  if (!zxv_truth(save)) {
    u_set(self, "batches", u_at(args, 0));
    return gdx_identify(self, EFFECT_LOAD);
  }
  int all = gdx_count(args) > 3;
  u_set(self, "file", u_at(args, 0));
  u_set(self, "manager", u_at(args, 1));
  u_set(self, "batches", u_at(args, 2));
  u_set(self, "jsonOutputType",
        all ? u_at(args, 3)
            : u_get(zxv_import("./contracts.c", "OutputType"), "minimal"));
  u_set(self, "prettyPrint", all ? u_at(args, 4) : zxv_boolean(0));
  return gdx_identify(self, EFFECT_SAVE);
}

static zx_value effect_loader_class(void) {
  static const char *const parameters = "com.badlogic.gdx.assets.AssetLoaderParameters";
  zx_value type = zxv_bind(effect_loader_new, zxv_null());
  u_set(type, "ParticleEffectLoadParameter",
        gdx_register(zxv_bind(effect_params_new, zxv_boolean(0)), EFFECT_LOAD,
                     GDX_MEMBER | GDX_STATIC, parameters));
  u_set(type, "ParticleEffectSaveParameter",
        gdx_register(zxv_bind(effect_params_new, zxv_boolean(1)), EFFECT_SAVE,
                     GDX_MEMBER | GDX_STATIC, parameters));
  /* An AssetManager loads effects when this module is part of the app. */
  u_set(zxv_import("./services.c", "services"), "particleEffectLoader", type);
  return gdx_register(type, EFFECT_LOADER, 0,
                      "com.badlogic.gdx.assets.loaders.AsynchronousAssetLoader");
}
#endif
