#ifndef GDX_PARTICLE_RESOURCES_H
#define GDX_PARTICLE_RESOURCES_H

/* What a saved particle effect needs: the files it uses, and the settings that each
 * part stored, read back in the order in which they were written. */
#define RESOURCES PARTICLES "ResourceData"

enum { SAVED_ASSET, SAVED_PUT, SAVED_NEXT, SAVED_GET };

static zx_value asset_data_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("filename", zxv_null(), "type", zxv_null());
  if (gdx_count(args)) {
    u_set(self, "filename", u_at(args, 0));
    u_set(self, "type", u_at(args, 1));
  }
  gdx_implement(self, JSON_SERIAL);
  return gdx_identify(self, RESOURCES ".AssetData");
}

static zx_value asset_descriptor(zx_value data) {
  return zxv_call2(zxv_import("./assets.c", "AssetDescriptor"), u_get(data, "filename"),
                   u_get(data, "type"));
}

static int asset_find(zx_value shared, zx_value name, zx_value type) {
  zx_value items = u_get(shared, "items");
  int count = u_num(shared, "size");
  for (int i = 0; i < count; i++) {
    zx_value held = u_at(items, i);
    if (zxv_equal(u_get(held, "filename"), name) &&
        zxv_equal(u_get(held, "type"), type)) {
      return i;
    }
  }
  return -1;
}

static zx_value saved_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), list = u_get(self, "assets"),
           shared;
  int at;
  switch (u_int(binding, 1)) {
  case SAVED_ASSET:
    shared = u_get(px_need(u_get(self, "resources")), "sharedAssets");
    at = asset_find(shared, first, u_at(args, 1));
    if (at < 0) {
      at = u_num(shared, "size");
      zxv_method1(shared, "add", asset_data_new(zxv_null(), args));
    }
    zxv_method1(list, "add", zxv_number(at));
    break;
  case SAVED_PUT:
    zxv_method2(u_get(self, "data"), "put", first, u_at(args, 1));
    break;
  case SAVED_NEXT:
    at = u_num(self, "_next");
    if (at == u_num(list, "size")) {
      return zxv_null();
    }
    u_number(self, "_next", at + 1);
    shared = u_get(px_need(u_get(self, "resources")), "sharedAssets");
    return asset_descriptor(
        zxv_method1(shared, "get", zxv_method1(list, "get", zxv_number(at))));
  case SAVED_GET:
    return zxv_method1(u_get(self, "data"), "get", first);
  }
  return zxv_undefined();
}

static zx_value save_data_new(zx_value context, zx_value args) {
  static const char *names[] = {"saveAsset", "save", "loadAsset", "load"};
  zx_value self = zxv_record(
      "data", zxv_call0(zxv_import("./collections.c", "ObjectMap")), "assets",
      zxv_call0(zxv_import("./arrays.c", "IntArray")), "_next", zxv_number(0),
      "resources", gdx_count(args) ? u_at(args, 0) : zxv_null());
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(saved_call, self, i, 0));
  }
  gdx_implement(self, JSON_SERIAL);
  return gdx_identify(self, RESOURCES ".SaveData");
}

enum { KEPT_DESCRIPTORS, KEPT_ASSETS, KEPT_CREATE, KEPT_GET };

static zx_value resources_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           shared = u_get(self, "sharedAssets"), unique = u_get(self, "_unique"), out;
  int named = gdx_count(args) > 0, next;
  switch (u_int(binding, 1)) {
  case KEPT_DESCRIPTORS:
    out = zxv_call0(zxv_import("./collections.c", "Array"));
    for (int i = 0; i < u_num(shared, "size"); i++) {
      zxv_method1(out, "add", asset_descriptor(u_at(u_get(shared, "items"), i)));
    }
    return out;
  case KEPT_ASSETS:
    return shared;
  case KEPT_CREATE:
    out = save_data_new(zxv_null(), zxv_list(self));
    if (!named) {
      zxv_method1(u_get(self, "_data"), "add", out);
      return out;
    }
    if (zxv_truth(zxv_method1(unique, "containsKey", first))) {
      px_fail("RuntimeException",
              zxv_string("Key already used, data must be unique, use a different key"));
    }
    zxv_method2(unique, "put", first, out);
    return out;
  case KEPT_GET:
    if (named) {
      return zxv_method1(unique, "get", first);
    }
    next = u_num(self, "_next");
    u_number(self, "_next", next + 1);
    return zxv_method1(u_get(self, "_data"), "get", zxv_number(next));
  }
  return zxv_undefined();
}

static zx_value resources_new(zx_value context, zx_value args) {
  static const char *names[] = {"getAssetDescriptors", "getAssets", "createSaveData",
                                "getSaveData"};
  zx_value list = zxv_import("./collections.c", "Array"),
           self = zxv_record("resource", gdx_count(args) ? u_at(args, 0) : zxv_null(),
                             "sharedAssets", zxv_call0(list), "_data", zxv_call0(list),
                             "_unique",
                             zxv_call0(zxv_import("./collections.c", "ObjectMap")),
                             "_next", zxv_number(0));
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(resources_call, self, i, 0));
  }
  gdx_implement(self, JSON_SERIAL);
  return gdx_identify(self, RESOURCES);
}

static zx_value resources_class(void) {
  const int member = GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR;
  zx_value type = zxv_bind(resources_new, zxv_null());
  u_set(type, "SaveData",
        gdx_register(zxv_bind(save_data_new, zxv_null()), RESOURCES ".SaveData", member,
                     JSON_SERIAL));
  u_set(type, "AssetData",
        gdx_register(zxv_bind(asset_data_new, zxv_null()), RESOURCES ".AssetData",
                     member, JSON_SERIAL));
  u_set(type, "Configurable",
        gdx_register(zxv_object(), RESOURCES ".Configurable", GDX_MEMBER | GDX_STATIC,
                     NULL));
  return gdx_register(type, RESOURCES, GDX_DEFAULT_CTOR, JSON_SERIAL);
}
#endif
