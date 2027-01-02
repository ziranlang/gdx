#ifndef GDX_MODEL_LOADERS_H
#define GDX_MODEL_LOADERS_H
#include "obj_file.h"

/* Loaders of 3D models. An app loads another format by giving a ModelLoader its own
 * loadModelData. */
#define MODEL_LOADER ASSET_LOADERS "ModelLoader"
#define JSON_MODEL_LOADER "com.badlogic.gdx.graphics.g3d.loader.G3dModelLoader"
#define OBJ_MODEL_LOADER "com.badlogic.gdx.graphics.g3d.loader.ObjLoader"
#define KIND_MODEL "com.badlogic.gdx.graphics.g3d.Model"

typedef enum { MODEL_ANY, MODEL_JSON, MODEL_OBJ } ModelLoaderKind;

enum { MODEL_DATA, MODEL_LOAD, MODEL_NEEDS, MODEL_ASYNC, MODEL_SYNC, MODEL_PARSE };

static zx_value model_params(int kind, zx_value flip) {
  return kind == MODEL_OBJ
             ? zxv_call1(zxv_import("./records.c", "ObjLoaderParameters"), flip)
             : zxv_call0(zxv_import("./records.c", "ModelParameters"));
}

static int model_flip(zx_value params) {
  return !file_absent(params) && zxv_truth(u_get(params, "flipV"));
}

/* loadModel(file), loadModel(file, provider, parameters) and the forms with one of the
 * two; an ObjLoader also takes whether to flip its images. */
static zx_value model_load(zx_value self, int kind, zx_value args) {
  int count = gdx_count(args);
  zx_value second = u_at(args, 1), third = u_at(args, 2), provider = zxv_undefined(),
           params = zxv_null();
  if (count > 2) {
    provider = second;
    params = third;
  } else if (u_is_object(second) && u_is_function(u_get(second, "load"))) {
    provider = second;
  } else if (count > 1 && kind == MODEL_OBJ && !u_is_object(second) &&
             !u_is_null(second)) {
    params = model_params(kind, second);
  } else if (count > 1) {
    params = second;
  }
  zx_value data = gdx_invoke(self, "loadModelData", zxv_list(u_at(args, 0), params));
  if (u_is_null(data)) {
    return data;
  }
  return zxv_call2(zxv_import("./records.c", "Model"), data, provider);
}

static zx_value model_needs(zx_value self, zx_value args) {
  zx_value params = u_at(args, 2), needs = asset_list(), data, materials;
  data = gdx_invoke(self, "loadModelData", zxv_list(u_at(args, 1), params));
  if (u_is_null(data)) {
    return needs;
  }
  u_push(u_get(self, "_items"), zxv_list(u_at(args, 0), data));
  zx_value look =
      u_get(file_absent(params) ? u_get(self, "_default") : params, "textureParameter");
  materials = u_get(data, "materials");
  for (int i = 0; i < u_num(materials, "size"); i++) {
    zx_value textures = u_get(u_at(u_get(materials, "items"), i), "textures");
    for (int k = 0; !u_is_null(textures) && k < u_num(textures, "size"); k++) {
      zxv_method1(needs, "add",
                  asset_describe(u_get(u_at(u_get(textures, "items"), k), "fileName"),
                                 KIND_TEXTURE, look));
    }
  }
  return needs;
}

static zx_value model_from_manager(zx_value manager, zx_value args) {
  return manager_get(manager, zxv_list(u_at(args, 0), loader_token(KIND_TEXTURE)));
}

/* The manager owns the textures, so the model must not dispose them. */
static zx_value model_finish(zx_value self, zx_value manager, zx_value name) {
  zx_value items = u_get(self, "_items"), left = zxv_array(), data = zxv_null();
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value item = u_at(items, i);
    if (zxv_equal(u_at(item, 0), name)) {
      data = u_at(item, 1);
      i++;
      if (i < zxv_length(items)) {
        u_push(left, u_at(items, i));
      }
    } else {
      u_push(left, item);
    }
  }
  u_set(self, "_items", left);
  if (u_is_null(data)) {
    return data;
  }
  zx_value provider = zxv_record("load", zxv_bind(model_from_manager, manager)),
           model = zxv_call2(zxv_import("./records.c", "Model"), data, provider),
           owned = zxv_method0(model, "getManagedDisposables");
  for (int i = u_num(owned, "size") - 1; i >= 0; i--) {
    zx_value marker = gdx_marker(zxv_string(KIND_TEXTURE));
    if (zxv_truth(zxv_get(u_at(u_get(owned, "items"), i), marker))) {
      zxv_method1(owned, "removeIndex", zxv_number(i));
    }
  }
  return model;
}

static zx_value model_loader_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  int op = u_int(binding, 1), kind = u_int(binding, 2);
  switch (op) {
  case MODEL_DATA:
    if (kind == MODEL_ANY) {
      file_fail("AbstractMethodError", zxv_string("loadModelData"), zxv_null());
    }
    if (kind == MODEL_JSON) {
      return gdx_invoke(self, "parseModel", zxv_list(first));
    }
    if (zxv_truth(u_get(u_get(self, "_class"), "logWarning"))) {
      zxv_method2(u_get(zxv_import("./services.c", "services"), "app"), "error",
                  zxv_string("ObjLoader"),
                  zxv_string("Wavefront (OBJ) is not fully supported, consult the "
                             "documentation for more information"));
    }
    return model_from_obj(self, first, model_flip(second));
  case MODEL_LOAD:
    return model_load(self, kind, args);
  case MODEL_NEEDS:
    return model_needs(self, args);
  case MODEL_SYNC:
    return model_finish(self, first, second);
  case MODEL_PARSE:
    if (u_is_null(u_get(self, "_reader"))) {
      file_fail("NullPointerException", zxv_null(), zxv_null());
    }
    return model_from_json(u_get(self, "_reader"), first);
  }
  return zxv_undefined();
}

static const char *model_loader_names[] = {MODEL_LOADER, JSON_MODEL_LOADER,
                                           OBJ_MODEL_LOADER};

static zx_value model_loader_build(zx_value context, zx_value args) {
  int kind = u_int(context, 0);
  zx_value resolver = u_at(args, kind == MODEL_JSON), self;
  self = loader_build(zxv_number(LOAD_ASYNC),
                      zxv_list(u_is_undefined(resolver) ? zxv_null() : resolver));
  u_set(self, "_class", u_at(context, 1));
  u_set(self, "_items", zxv_array());
  u_set(self, "_default", model_params(MODEL_ANY, zxv_undefined()));
  if (kind == MODEL_JSON) {
    u_set(self, "_reader", u_at(args, 0));
  }
  if (kind == MODEL_OBJ) {
    obj_clear(self);
  }
  zx_value shared;
  if (gdx_class(self, "model_loader_build", kind, &shared)) {
    static const char *methods[] = {"loadModelData", "loadModel", "getDependencies",
                                    "loadAsync",     "loadSync",  "parseModel"};
    for (int i = 0; i < u_count(methods); i++) {
      if (i != MODEL_PARSE || kind == MODEL_JSON) {
        gdx_share(shared, methods[i], model_loader_call, i, kind);
      }
    }
    gdx_implement(shared, MODEL_LOADER);
    gdx_identify(shared, model_loader_names[kind]);
  }

  return self;
}

static zx_value model_loader_class(int kind) {
  zx_value fields = zxv_object();
  zx_value type = zxv_bind(model_loader_build, zxv_list(zxv_number(kind), fields));
  if (kind == MODEL_JSON) {
    u_number(type, "VERSION_HI", 0);
    u_number(type, "VERSION_LO", 1);
  } else if (kind == MODEL_OBJ) {
    gdx_number_accessor(type, fields, "logWarning", 4, zxv_boolean(0));
  }
  return gdx_register(type, model_loader_names[kind],
                      kind == MODEL_OBJ ? GDX_DEFAULT_CTOR : 0,
                      kind == MODEL_ANY ? loader_types[LOAD_ASYNC].name : MODEL_LOADER);
}

static zx_value model_loader_make(int kind, zx_value args) {
  return model_loader_build(zxv_list(zxv_number(kind), zxv_object()), args);
}

static void model_loader_defaults(zx_value manager, zx_value resolver) {
  zx_value type = loader_token(KIND_MODEL);
  static const char *ends[] = {".g3dj", ".g3db"};
  for (int i = 0; i < 2; i++) {
    zx_value reader = zxv_call0(i ? zxv_import("./records.c", "UBJsonReader")
                                  : zxv_import("./records.c", "JsonReader"));
    manager_set_loader(
        manager, zxv_list(type, zxv_string(ends[i]),
                          model_loader_make(MODEL_JSON, zxv_list(reader, resolver))));
  }
  manager_set_loader(manager,
                     zxv_list(type, zxv_string(".obj"),
                              model_loader_make(MODEL_OBJ, zxv_list(resolver))));
}
#endif
