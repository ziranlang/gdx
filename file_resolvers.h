#ifndef GDX_FILE_RESOLVERS_H
#define GDX_FILE_RESOLVERS_H
#include "file_handle.h"

/* The resolvers of com.badlogic.gdx.assets.loaders from libGDX 1.14.2 (Apache-2.0). */
#define LOADERS_NAME "com.badlogic.gdx.assets.loaders."
#define RESOLVER_NAME LOADERS_NAME "FileHandleResolver"
#define RESOLUTION_NAME LOADERS_NAME "resolvers.ResolutionFileResolver"
static const char *resolver_kinds[] = {"Classpath", "Internal", "External", "Absolute",
                                       "Local"};

static zx_value resolver_service(const char *name) {
  zx_value value = u_get(zxv_import("./services.c", "services"), name);
  if (file_absent(value)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  return value;
}

static zx_value resolver_ask(zx_value resolver, zx_value name) {
  if (file_absent(resolver)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  return u_is_function(resolver) ? zxv_call1(resolver, name)
                                 : gdx_invoke(resolver, "resolve", zxv_list(name));
}

static zx_value resolver_typed(zx_value kind, zx_value args) {
  static const char *const methods[] = {"classpath", "internal", "external", "absolute",
                                        "local"};
  return gdx_invoke(resolver_service("files"), methods[(int)zxv_as_number(kind)], args);
}

static zx_value resolver_typed_new(zx_value kind, zx_value args) {
  zx_value self = zxv_record("resolve", zxv_bind(resolver_typed, kind));
  zx_value name = zxv_concat(zxv_string(LOADERS_NAME "resolvers."),
                             zxv_string(resolver_kinds[(int)zxv_as_number(kind)]));
  zxv_set(self, gdx_marker(zxv_concat(name, zxv_string("FileHandleResolver"))),
          zxv_boolean(1));
  gdx_implement(self, RESOLVER_NAME);
  return self;
}

static zx_value resolver_class(int kind) {
  static const char *const names[] = {
      LOADERS_NAME "resolvers.ClasspathFileHandleResolver",
      LOADERS_NAME "resolvers.InternalFileHandleResolver",
      LOADERS_NAME "resolvers.ExternalFileHandleResolver",
      LOADERS_NAME "resolvers.AbsoluteFileHandleResolver",
      LOADERS_NAME "resolvers.LocalFileHandleResolver"};
  return gdx_register(zxv_bind(resolver_typed_new, zxv_number(kind)), names[kind],
                      GDX_DEFAULT_CTOR, NULL);
}

enum { PREFIX_RESOLVE, PREFIX_BASE, PREFIX_SET_BASE, PREFIX_TEXT, PREFIX_SET_TEXT };

static zx_value resolver_prefix(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case PREFIX_RESOLVE:
    return resolver_ask(
        u_get(self, "__base"),
        zxv_concat(zxv_to_string(u_get(self, "__prefix")), zxv_to_string(first)));
  case PREFIX_BASE:
    return u_get(self, "__base");
  case PREFIX_TEXT:
    return u_get(self, "__prefix");
  case PREFIX_SET_BASE:
    u_set(self, "__base", first);
    break;
  case PREFIX_SET_TEXT:
    u_set(self, "__prefix", first);
  }
  return zxv_undefined();
}

static zx_value resolver_prefix_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("__base", u_at(args, 0), "__prefix", u_at(args, 1));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"resolve", "getBaseResolver", "setBaseResolver",
                                        "getPrefix", "setPrefix"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], resolver_prefix, i, 0);
    }
    gdx_implement(methods, RESOLVER_NAME);
    gdx_identify(methods, LOADERS_NAME "resolvers.PrefixFileHandleResolver");
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* The largest resolution that the back buffer holds. The first is the default. */
static zx_value resolution_choose(zx_value context, zx_value args) {
  zx_value list = zxv_is_array(u_at(args, 0)) ? u_at(args, 0) : args,
           graphics = resolver_service("graphics");
  double width = zxv_as_number(gdx_invoke(graphics, "getBackBufferWidth", zxv_array())),
         height =
             zxv_as_number(gdx_invoke(graphics, "getBackBufferHeight", zxv_array()));
  if (!zxv_length(list)) {
    file_fail("ArrayIndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  int portrait = width < height;
  double narrow = portrait ? width : height, tall = portrait ? height : width;
  zx_value best = u_at(list, 0);
  for (int i = 0; i < (int)zxv_length(list); i++) {
    zx_value other = u_at(list, i);
    double x = u_num(other, "portraitWidth"), y = u_num(other, "portraitHeight");
    if (narrow >= x && x >= u_num(best, "portraitWidth") && tall >= y &&
        y >= u_num(best, "portraitHeight")) {
      best = other;
    }
  }
  return best;
}

static zx_value resolution_resolve(zx_value self, zx_value args) {
  zx_value name = u_at(args, 0), base = u_get(self, "baseResolver"),
           best = resolution_choose(zxv_null(), zxv_list(u_get(self, "descriptors"))),
           original = file_handle_new(zxv_null(), args),
           parent = zxv_method0(original, "parent"), text = zxv_string("");
  if (zxv_length(zxv_method0(parent, "name"))) {
    text = zxv_concat(zxv_method0(parent, "path"), zxv_string("/"));
  }
  text = zxv_concat(text, zxv_concat(u_get(best, "folder"), zxv_string("/")));
  zx_value handle = resolver_ask(base, zxv_concat(text, zxv_method0(original, "name")));
  return zxv_truth(gdx_invoke(handle, "exists", zxv_array()))
             ? handle
             : resolver_ask(base, name);
}

static zx_value resolution_resolver_new(zx_value context, zx_value args) {
  zx_value list = zxv_is_array(u_at(args, 1))
                      ? u_at(args, 1)
                      : zxv_method1(args, "slice", zxv_number(1));
  if (!zxv_length(list)) {
    file_fail("IllegalArgumentException",
              zxv_string("At least one Resolution needs to be supplied."), zxv_null());
  }
  zx_value self = zxv_record("baseResolver", u_at(args, 0), "descriptors", list);
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "resolve", resolution_resolve);
    gdx_implement(methods, RESOLVER_NAME);
    gdx_identify(methods, RESOLUTION_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
