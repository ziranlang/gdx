#ifndef GDX_TYPE_REGISTRY_H
#define GDX_TYPE_REGISTRY_H

/* Java imports and class literals carry the source-qualified name. The same
 * descriptor is attached to the constructor used by other frontends. */
enum { GDX_ENUM = 1, GDX_MEMBER = 2, GDX_STATIC = 4, GDX_DEFAULT_CTOR = 8 };

static zx_value gdx_class_table(void) {
  return zxv_import("./services.c", "classes");
}

#define GDX_POOLABLE "com.badlogic.gdx.utils.Pool.Poolable"

static zx_value gdx_class_info(zx_value token) {
  zx_value info = u_get(token, "__gdxClass");
  if (u_is_undefined(info) && u_is_function(u_get(token, "getName"))) {
    zx_value name = zxv_call_receiver(u_get(token, "getName"), token, zxv_array());
    info = zxv_get(gdx_class_table(), name);
  }
  return info;
}

#include "type_identity.h"
#include "error_text.h"

/* Whether TOKEN is a class object of a Java program. */
static int gdx_from_program(zx_value token) {
  return u_is_object(token) && u_is_function(u_get(token, "accepts"));
}

static zx_value gdx_program_new(zx_value token, zx_value args) {
  return zxv_method0(token, "create");
}

/* A class of a Java program: its class object tells everything about it. CREATE makes
 * an object with the constructor without parameters. */
static zx_value gdx_program_class(zx_value token) {
  zx_value name = zxv_method0(token, "getName"),
           dotted = zxv_method2(name, "replaceAll", zxv_string("$"), zxv_string(".")),
           info = zxv_get(gdx_class_table(), dotted), form = u_get(token, "form");
  if (!u_is_undefined(info) && !u_is_undefined(u_get(info, "program"))) {
    return info;
  }
  if (u_is_undefined(info)) {
    info = zxv_record("name", dotted, "parent", zxv_null());
    zxv_set(gdx_class_table(), dotted, info);
  }
  int access = zxv_as_number(u_get(token, "modifiers")),
      created = u_is_function(u_get(token, "create"));
  access = access < 0 ? 1 : access;
  u_set(info, "marker",
        zxv_concat(zxv_concat(zxv_string("[[java:"), name), zxv_string("]]")));
  u_set(info, "program", token);
  u_set(info, "class", token);
  u_set(info, "create", zxv_bind(gdx_program_new, token));
  u_set(info, "simple", zxv_method0(token, "getSimpleName"));
  u_set(info, "access", zxv_number(access));
  u_set(info, "flags",
        zxv_number((u_is(form, "enum") ? GDX_ENUM : 0) | (access & 8 ? GDX_STATIC : 0) |
                   (zxv_equal(name, dotted) ? 0 : GDX_MEMBER) |
                   (created ? GDX_DEFAULT_CTOR : 0)));
  return info;
}

/* What is known about a class of libGDX or of the program, or undefined. */
static zx_value gdx_known_class(zx_value token) {
  zx_value info = gdx_class_info(token);
  return u_is_undefined(info) && gdx_from_program(token) ? gdx_program_class(token)
                                                         : info;
}

/* The name of the class of an object. */
static zx_value gdx_class_name(zx_value value) {
  zx_value program = u_get(value, "$javaClass");
  return gdx_from_program(program) ? u_get(gdx_program_class(program), "name")
                                   : u_get(value, "__gdxConcreteClass");
}

/* The values of a method with any number of them, which may come as one array. */
static zx_value gdx_items(zx_value args) {
  zx_value first = u_at(args, 0);
  return u_length(args) == 1 && zxv_is_array(first) ? first : args;
}

static zx_value gdx_register(zx_value type, const char *name, int flags,
                             const char *parent) {
  zx_value key = zxv_string(name);
  int start = 0;
  for (int i = 0; name[i]; i++) {
    if (name[i] == '.') {
      start = i + 1;
    }
  }
  zx_value info =
      zxv_record("class", type, "name", key, "simple", zxv_string(name + start),
                 "flags", zxv_number(flags), "marker", gdx_marker(key), "parent",
                 parent ? zxv_string(parent) : zxv_null());
  zxv_set(gdx_class_table(), key, info);
  u_set(type, "__gdxClass", info);
  if (flags & GDX_ENUM) {
    zx_value values = u_get(type, "__values");
    for (int i = 0; i < zxv_length(values); i++) {
      zxv_set(u_at(values, i), u_get(info, "marker"), zxv_boolean(1));
    }
  }
  return type;
}

/* An interface leaves the concrete class of the value alone. */
static void gdx_implement(zx_value value, const char *name) {
  zxv_set(value, gdx_marker(zxv_string(name)), zxv_boolean(1));
}

/* User classes read their own fields, so a callback keeps its receiver. */
static zx_value gdx_invoke(zx_value self, const char *name, zx_value args) {
  return zxv_call_receiver(u_get(self, name), self, args);
}

/* Whether addAll(a, b, c) gets the values themselves, not an array or a collection that
 * holds them. Numbers after a collection name a part of it. */
static int gdx_gives_values(zx_value args) {
  zx_value first = u_at(args, 0), second = u_at(args, 1);
  if (zxv_is_array(first) ||
      (u_is_object(first) && zxv_is_array(u_get(first, "items")))) {
    return !u_is_undefined(second) && !zxv_is_number(second);
  }
  return zxv_length(args) != 1 || !u_is_null(first);
}

#endif
