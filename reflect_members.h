#ifndef GDX_REFLECT_MEMBERS_H
#define GDX_REFLECT_MEMBERS_H
#include "member_metadata.h"

/* Descriptors hold kind, name, type, Java modifiers, argument types and
 * annotation names. Resolve class tokens lazily to avoid module cycles. */
static zx_value member_token(zx_value name) {
  zx_value info = reflect_named(name);
  if (!u_is_undefined(info)) {
    return u_get(info, "class");
  }
  zx_value token = zxv_record("getName", zxv_bind(reflect_same, name));
  zx_value simple = zxv_method0(zxv_method1(name, "split", zxv_string(".")), "pop");
  info = zxv_record("name", name, "simple", simple, "class", token, "flags",
                    zxv_number(0), "marker", gdx_marker(name), "parent", zxv_null());
  u_set(token, "__gdxClass", info);
  zxv_set(gdx_class_table(), name, info);
  return token;
}

static zx_value member_types(zx_value text) {
  zx_value out = zxv_array();
  if (zxv_length(text)) {
    zx_value parts = zxv_method1(text, "split", zxv_string(","));
    for (int i = 0; i < zxv_length(parts); i++) {
      zx_value name = u_at(parts, i);
      u_push(out, zxv_length(name) ? member_token(name) : zxv_null());
    }
  }
  return out;
}

static zx_value annotation_call(zx_value token, zx_value args) {
  if (!gdx_count(args)) {
    return token;
  }
  if (!zxv_equal(reflected_class(u_at(args, 0)), reflected_class(token))) {
    return zxv_null();
  }
  return zxv_record("annotationType", zxv_bind(reflect_same, token));
}

static zx_value member_annotations(zx_value row, zx_value requested, int present) {
  zx_value types = member_types(u_at(row, 5)), out = zxv_array();
  int all = u_is_undefined(requested);
  for (int i = 0; i < zxv_length(types); i++) {
    zx_value type = u_at(types, i);
    if (!all && !zxv_equal(reflected_class(type), reflected_class(requested))) {
      continue;
    }
    if (present) {
      return zxv_boolean(1);
    }
    zx_value item = zxv_record("getAnnotationType", zxv_bind(reflect_same, type),
                               "getAnnotation", zxv_bind(annotation_call, type));
    gdx_identify(item, REFLECT_NAME "Annotation");
    if (!all) {
      return item;
    }
    u_push(out, item);
  }
  return present ? zxv_boolean(0) : all ? out : zxv_null();
}

static zx_value member_arguments(zx_value args, int start) {
  if (gdx_count(args) == start + 1 && zxv_is_array(u_at(args, start))) {
    return u_at(args, start);
  }
  return zxv_method1(args, "slice", zxv_number(start));
}

enum {
  RM_NAME,
  RM_CLASS,
  RM_ACCESS,
  RM_SET_ACCESS,
  RM_ANNOTATIONS,
  RM_ANNOTATION,
  RM_PRESENT,
  RM_DEFAULT,
  RM_PUBLIC,
  RM_PRIVATE,
  RM_PROTECTED,
  RM_STATIC,
  RM_FINAL,
  RM_SYNTHETIC,
  RM_TYPE,
  RM_ELEMENT,
  RM_GET,
  RM_SET,
  RM_PARAMS,
  RM_INVOKE,
  RM_NEW
};

static zx_value member_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), row = u_get(self, "row"),
           owner = u_get(self, "owner"), name = u_at(row, 1), first = u_at(args, 0);
  int op = u_int(binding, 1);
  int flags = u_int(row, 3);
  switch (op) {
  case RM_NAME:
    return name;
  case RM_CLASS:
    return owner;
  case RM_ACCESS:
    return u_get(self, "accessible");
  case RM_SET_ACCESS:
    u_set(self, "accessible", first);
    return zxv_undefined();
  case RM_ANNOTATIONS:
  case RM_ANNOTATION:
  case RM_PRESENT:
    return member_annotations(row, first, op == RM_PRESENT);
  case RM_DEFAULT:
    return zxv_boolean(!(flags & 7));
  case RM_TYPE:
    return member_token(u_at(row, 2));
  case RM_PARAMS:
    return member_types(u_at(row, 4));
  case RM_ELEMENT: {
    zx_value types = member_types(u_at(row, 4));
    int i = u_int(args, 0);
    return i < 0 || i >= zxv_length(types) ? zxv_null() : u_at(types, i);
  }
  case RM_NEW:
  case RM_INVOKE:
  case RM_GET:
  case RM_SET:
    break;
  default:
    return zxv_boolean((flags & u_int(binding, 2)) != 0);
  }
  if (!(flags & 1) && !zxv_truth(u_get(self, "accessible"))) {
    reflect_fail("Inaccessible member: ", name, "IllegalAccessException");
  }
  zx_value receiver = flags & 8 ? owner : first;
  if (op != RM_NEW && !(flags & 8) &&
      (!u_is_object(first) ||
       !zxv_truth(zxv_get(first, u_get(reflected_class(owner), "marker"))))) {
    reflect_fail("Wrong receiver: ", name, "IllegalArgumentException");
  }
  if (op == RM_SET) {
    if (flags & 16) {
      reflect_fail("Final field: ", name, "IllegalAccessException");
    }
    zxv_set(receiver, name, u_at(args, 1));
    return zxv_undefined();
  }
  zx_value value = op == RM_NEW ? owner : zxv_get(receiver, name);
  if (u_is_undefined(value)) {
    reflect_fail("Unavailable member: ", name, "IllegalAccessException");
  }
  if (op == RM_GET) {
    return value;
  }
  zx_value values = member_arguments(args, op == RM_NEW ? 0 : 1);
  if (zxv_length(values) != zxv_length(member_types(u_at(row, 4)))) {
    reflect_fail("Wrong argument count: ", name, "IllegalArgumentException");
  }
  return op == RM_NEW ? zxv_call(owner, values)
                      : zxv_call_receiver(value, receiver, values);
}

static zx_value member_wrap(zx_value owner, zx_value row) {
  int field = u_is(u_at(row, 0), "F"), ctor = u_is(u_at(row, 0), "C");
  zx_value self = zxv_record("row", row, "owner", owner, "accessible", zxv_boolean(0));
  const char *names[] = {"getName",
                         "getDeclaringClass",
                         "isAccessible",
                         "setAccessible",
                         "getDeclaredAnnotations",
                         "getDeclaredAnnotation",
                         "isAnnotationPresent",
                         "isDefaultAccess",
                         "isPublic",
                         "isPrivate",
                         "isProtected",
                         "isStatic",
                         "isFinal",
                         "isSynthetic"};
  const int masks[] = {1, 2, 4, 8, 16, 4096};
  for (int i = 0; i < u_count(names); i++) {
    if (!ctor || (i >= RM_CLASS && i <= RM_SET_ACCESS)) {
      u_set(self, names[i],
            u_bind(member_call, self, i, i >= RM_PUBLIC ? masks[i - RM_PUBLIC] : 0));
    }
  }
  if (!ctor) {
    u_set(self, field ? "getType" : "getReturnType",
          u_bind(member_call, self, RM_TYPE, 0));
    u_set(self, field ? "isTransient" : "isVarArgs",
          u_bind(member_call, self, RM_STATIC, 128));
  }
  if (field) {
    u_set(self, "getElementType", u_bind(member_call, self, RM_ELEMENT, 0));
    u_set(self, "isVolatile", u_bind(member_call, self, RM_STATIC, 64));
    u_set(self, "get", u_bind(member_call, self, RM_GET, 0));
    u_set(self, "set", u_bind(member_call, self, RM_SET, 0));
  } else {
    u_set(self, "getParameterTypes", u_bind(member_call, self, RM_PARAMS, 0));
    if (ctor) {
      u_set(self, "newInstance", u_bind(member_call, self, RM_NEW, 0));
    } else {
      u_set(self, "invoke", u_bind(member_call, self, RM_INVOKE, 0));
      u_set(self, "isAbstract", u_bind(member_call, self, RM_STATIC, 1024));
      u_set(self, "isNative", u_bind(member_call, self, RM_STATIC, 256));
    }
  }
  return gdx_identify(self, field  ? REFLECT_NAME "Field"
                            : ctor ? REFLECT_NAME "Constructor"
                                   : REFLECT_NAME "Method");
}

static zx_value member_rows(zx_value info) {
  zx_value rows = u_get(info, "members");
  if (!u_is_undefined(rows)) {
    return rows;
  }
  for (int i = 0; i < u_count(reflect_metadata); i++) {
    if (!u_is(u_get(info, "name"), reflect_metadata[i].name)) {
      continue;
    }
    zx_value lines =
        zxv_method1(zxv_string(reflect_metadata[i].members), "split", zxv_string("\n"));
    rows = zxv_array();
    for (int j = 0; j + 1 < zxv_length(lines); j++) {
      zx_value row = zxv_method1(u_at(lines, j), "split", zxv_string("|"));
      zx_value digits = u_at(row, 3);
      int flags = 0;
      for (int k = 0; k < zxv_length(digits); k++) {
        flags = 10 * flags + zxv_char_code(digits, k) - '0';
      }
      zxv_set(row, zxv_number(3), zxv_number(flags));
      u_push(rows, row);
    }
    u_set(info, "members", rows);
    return rows;
  }
  reflect_fail("No member metadata for class: ", u_get(info, "name"),
               "ClassNotFoundException");
  return zxv_undefined();
}

enum {
  R_INTERFACES,
  R_ANNOTATIONS,
  R_DECL_ANNOTATIONS,
  R_ANNOTATION,
  R_DECL_ANNOTATION,
  R_PRESENT,
  R_CTORS,
  R_FIELDS,
  R_DECL_FIELDS,
  R_FIELD,
  R_DECL_FIELD,
  R_METHODS,
  R_DECL_METHODS,
  R_METHOD,
  R_DECL_METHOD
};

static zx_value reflect_members(zx_value binding, zx_value args) {
  int op = zxv_as_number(binding);
  zx_value info = reflected_class(u_at(args, 0)), rows = member_rows(info),
           type = u_at(rows, 0), name = u_at(args, 1);
  if (op == R_INTERFACES) {
    return member_types(u_at(type, 4));
  }
  if (op <= R_PRESENT) {
    return member_annotations(type, name, op == R_PRESENT);
  }
  int single = op == R_FIELD || op == R_DECL_FIELD || op >= R_METHOD;
  int declared = op == R_DECL_FIELD || op == R_DECL_FIELDS || op == R_DECL_METHOD ||
                 op == R_DECL_METHODS;
  const char *kind = op == R_CTORS ? "C" : op < R_METHODS ? "F" : "M";
  zx_value out = zxv_array();
  for (int i = 1; i < zxv_length(rows); i++) {
    zx_value row = u_at(rows, i);
    int inherited = zxv_length(row) > 6;
    if ((declared && inherited) || !u_is(u_at(row, 0), kind) ||
        (!declared && !(u_int(row, 3) & 1))) {
      continue;
    }
    if (single) {
      if (!zxv_equal(name, u_at(row, 1))) {
        continue;
      }
      if (op >= R_METHOD) {
        zx_value types = member_types(u_at(row, 4)), params = member_arguments(args, 2);
        if (zxv_length(types) != zxv_length(params)) {
          continue;
        }
        int same = 1;
        for (int j = 0; j < zxv_length(types); j++) {
          same &= zxv_equal(reflected_class(u_at(types, j)),
                            reflected_class(u_at(params, j)));
        }
        if (!same) {
          continue;
        }
      }
      return member_wrap(inherited ? member_token(u_at(row, 6)) : u_get(info, "class"),
                         row);
    }
    u_push(out,
           member_wrap(inherited ? member_token(u_at(row, 6)) : u_get(info, "class"),
                       row));
  }
  if (single) {
    reflect_fail("Member not found: ", name,
                 op >= R_METHOD ? "NoSuchMethodException" : "NoSuchFieldException");
  }
  return out;
}

static void bind_members(zx_value api) {
  const char *names[] = {"getInterfaces",          "getAnnotations",
                         "getDeclaredAnnotations", "getAnnotation",
                         "getDeclaredAnnotation",  "isAnnotationPresent",
                         "getConstructors",        "getFields",
                         "getDeclaredFields",      "getField",
                         "getDeclaredField",       "getMethods",
                         "getDeclaredMethods",     "getMethod",
                         "getDeclaredMethod"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(api, names[i], zxv_bind(reflect_members, zxv_number(i)));
  }
}
#endif
