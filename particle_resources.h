#ifndef GDX_PARTICLE_RESOURCES_H
#define GDX_PARTICLE_RESOURCES_H

/* What a saved particle effect needs: the files it uses, and the settings that each
 * part stored, read back in the order in which they were written. */
#define RESOURCES PARTICLES "ResourceData"

enum { SAVED_ASSET, SAVED_PUT, SAVED_NEXT, SAVED_GET };

static zx_value asset_data_io(zx_value binding, zx_value args);

static zx_value asset_data_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("filename", zxv_null(), "type", zxv_null());
  if (gdx_count(args)) {
    u_set(self, "filename", u_at(args, 0));
    u_set(self, "type", u_at(args, 1));
  }
  zx_value methods;
  if (gdx_class(self, "asset_data", 0, &methods)) {
    gdx_share(methods, "write", asset_data_io, 0, 0);
    gdx_share(methods, "read", asset_data_io, 1, 0);
    gdx_implement(methods, JSON_SERIAL);
    gdx_identify(methods, RESOURCES ".AssetData");
  }

  return self;
}

/* A nested class follows its owner with a "$" in a file, as Class.getName has it. */
static zx_value asset_class_name(zx_value type) {
  zx_value info = gdx_class_info(px_need(type)), name, out = zxv_string("");
  if (u_is_undefined(info)) {
    return u_is_function(u_get(type, "getName")) ? zxv_method0(type, "getName")
                                                 : u_get(type, "name");
  }
  name = u_get(info, "name");
  for (int i = 0, inner = 0; i < zxv_length(name); i++) {
    int c = zxv_char_code(name, i), capital = c >= 'A' && c <= 'Z';
    if (i && capital && zxv_char_code(name, i - 1) == '.') {
      inner = 1;
    }
    out = zxv_concat(out, c == '.' && inner ? zxv_string("$") : zxv_units(name, i, 1));
  }
  return out;
}

static zx_value asset_class(zx_value name) {
  zx_value key = zxv_string("");
  for (int i = 0; i < zxv_length(px_need(name)); i++) {
    key = zxv_concat(key, zxv_char_code(name, i) == '$' ? zxv_string(".")
                                                        : zxv_units(name, i, 1));
  }
  zx_value info = zxv_get(gdx_class_table(), key);
  if (u_is_undefined(info) || u_is_undefined(u_get(info, "class"))) {
    px_fail("GdxRuntimeException", zxv_concat(zxv_string("Class not found: "), name));
  }
  return u_get(info, "class");
}

static zx_value saved_read(zx_value json, const char *key, zx_value type, zx_value part,
                           zx_value data) {
  return gdx_invoke(json, "readValue", zxv_list(zxv_string(key), type, part, data));
}

static void saved_write(zx_value json, const char *key, zx_value value, zx_value type,
                        zx_value part) {
  gdx_invoke(json, "writeValue", zxv_list(zxv_string(key), value, type, part));
}

static zx_value asset_data_io(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), json = u_at(args, 0), text = zxv_string("String");
  if (!u_int(binding, 1)) {
    saved_write(json, "filename", u_get(self, "filename"), text, zxv_null());
    saved_write(json, "type", asset_class_name(u_get(self, "type")), text, zxv_null());
    return zxv_undefined();
  }
  u_set(self, "filename",
        saved_read(json, "filename", text, zxv_null(), u_at(args, 1)));
  u_set(self, "type",
        asset_class(saved_read(json, "type", text, zxv_null(), u_at(args, 1))));
  return zxv_undefined();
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

static zx_value save_data_io(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), json = u_at(args, 0), list = u_get(self, "assets"),
           whole = zxv_string("int"), map = zxv_import("./collections.c", "ObjectMap"),
           held;
  if (!u_int(binding, 1)) {
    saved_write(json, "data", u_get(self, "data"), map, zxv_null());
    saved_write(json, "indices", zxv_method0(list, "toArray"), zxv_null(), whole);
    return zxv_undefined();
  }
  u_set(self, "data", saved_read(json, "data", map, zxv_null(), u_at(args, 1)));
  held =
      px_need(saved_read(json, "indices", zxv_string("int[]"), whole, u_at(args, 1)));
  for (int i = 0; i < zxv_length(held); i++) {
    zxv_method1(list, "add", u_at(held, i));
  }
  return zxv_undefined();
}

static zx_value save_data_new(zx_value context, zx_value args) {
  zx_value self = zxv_record(
      "data", zxv_call0(zxv_import("./collections.c", "ObjectMap")), "assets",
      zxv_call0(zxv_import("./arrays.c", "IntArray")), "_next", zxv_number(0),
      "resources", gdx_count(args) ? u_at(args, 0) : zxv_null());
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *names[] = {"saveAsset", "save", "loadAsset", "load"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], saved_call, i, 0);
    }
    gdx_share(methods, "write", save_data_io, 0, 0);
    gdx_share(methods, "read", save_data_io, 1, 0);
    gdx_implement(methods, JSON_SERIAL);
    gdx_identify(methods, RESOURCES ".SaveData");
  }
  zxv_set_prototype(self, methods);

  return self;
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

static zx_value resources_class_of(const char *name) {
  return u_get(zxv_get(gdx_class_table(), zxv_string(name)), "class");
}

static zx_value resources_io(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), json = u_at(args, 0), data = u_at(args, 1),
           map = zxv_import("./collections.c", "ObjectMap"),
           list = zxv_import("./collections.c", "Array"),
           saved = resources_class_of(RESOURCES ".SaveData"),
           asset = resources_class_of(RESOURCES ".AssetData"), held, entry;
  if (!u_int(binding, 1)) {
    saved_write(json, "unique", u_get(self, "_unique"), map, zxv_null());
    saved_write(json, "data", u_get(self, "_data"), list, saved);
    saved_write(json, "assets", zxv_method0(u_get(self, "sharedAssets"), "toArray"),
                zxv_null(), asset);
    saved_write(json, "resource", u_get(self, "resource"), zxv_null(), zxv_null());
    return zxv_undefined();
  }
  u_set(self, "_unique", px_need(saved_read(json, "unique", map, zxv_null(), data)));
  held = zxv_method0(u_get(self, "_unique"), "entries");
  while (zxv_truth(zxv_method0(held, "hasNext"))) {
    entry = zxv_method0(held, "next");
    u_set(u_get(entry, "value"), "resources", self);
  }
  held = px_need(saved_read(json, "data", list, saved, data));
  u_set(self, "_data", held);
  for (int i = 0; i < u_num(held, "size"); i++) {
    u_set(u_at(u_get(held, "items"), i), "resources", self);
  }
  zxv_method1(u_get(self, "sharedAssets"), "addAll",
              px_need(saved_read(json, "assets", list, asset, data)));
  u_set(self, "resource", saved_read(json, "resource", zxv_null(), zxv_null(), data));
  return zxv_undefined();
}

static zx_value resources_new(zx_value context, zx_value args) {
  zx_value list = zxv_import("./collections.c", "Array"),
           self = zxv_record("resource", gdx_count(args) ? u_at(args, 0) : zxv_null(),
                             "sharedAssets", zxv_call0(list), "_data", zxv_call0(list),
                             "_unique",
                             zxv_call0(zxv_import("./collections.c", "ObjectMap")),
                             "_next", zxv_number(0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *names[] = {"getAssetDescriptors", "getAssets", "createSaveData",
                                  "getSaveData"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], resources_call, i, 0);
    }
    gdx_share(methods, "write", resources_io, 0, 0);
    gdx_share(methods, "read", resources_io, 1, 0);
    gdx_implement(methods, JSON_SERIAL);
    gdx_identify(methods, RESOURCES);
  }
  zxv_set_prototype(self, methods);

  return self;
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
