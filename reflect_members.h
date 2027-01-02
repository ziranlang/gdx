#ifndef GDX_REFLECT_MEMBERS_H
#define GDX_REFLECT_MEMBERS_H
#include "member_metadata.h"

/* Descriptors hold kind, name, type, Java modifiers, argument types and
 * annotation names. Resolve class tokens lazily to avoid module cycles. */
static zx_value member_token(zx_value name, zx_value from) {
  zx_value info = reflect_named(name), known = gdx_from_program(from)
                                                   ? zxv_method1(from, "find", name)
                                                   : zxv_null();
  if (!u_is_null(known)) {
    return known;
  }
  if (gdx_from_program(from)) {
    return zxv_method1(from, "named",
                       reflect_is_array(name) ? name : reflect_binary(name));
  }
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

static zx_value member_types(zx_value text, zx_value from) {
  zx_value out = zxv_array();
  if (zxv_length(text)) {
    zx_value parts = zxv_method1(text, "split", zxv_string(","));
    for (int i = 0; i < zxv_length(parts); i++) {
      zx_value name = u_at(parts, i);
      u_push(out, zxv_length(name) ? member_token(name, from) : zxv_null());
    }
  }
  return out;
}

/* The annotations of a program's class say what its source says. ROW names the class
 * that has them, and their number there. */
static zx_value annotation_values(zx_value row, zx_value type, zx_value from) {
  zx_value place = u_at(row, 8);
  if (!gdx_from_program(from) || !zxv_is_string(place) || !zxv_length(place)) {
    return zxv_undefined();
  }
  zx_value parts = zxv_method1(place, "split", zxv_string("#"));
  zx_value owner = zxv_method1(from, "find", u_at(parts, 0));
  zx_value notes =
      u_is_null(owner) ? owner : zxv_method1(owner, "noted", u_at(parts, 1));
  return u_is_null(notes) ? zxv_undefined()
                          : zxv_get(notes, zxv_method0(type, "getName"));
}

static zx_value annotation_call(zx_value binding, zx_value args) {
  zx_value token = u_at(binding, 0), values = u_at(binding, 1);
  if (!gdx_count(args)) {
    return token;
  }
  if (!zxv_equal(reflected_class(u_at(args, 0)), reflected_class(token))) {
    return zxv_null();
  }
  if (u_is_undefined(values)) {
    values = zxv_object();
  }
  u_set(values, "annotationType", zxv_bind(reflect_same, token));
  return values;
}

static zx_value member_annotations(zx_value row, zx_value requested, int present,
                                   zx_value from) {
  zx_value types = member_types(u_at(row, 5), from), out = zxv_array();
  int all = u_is_undefined(requested);
  for (int i = 0; i < zxv_length(types); i++) {
    zx_value type = u_at(types, i);
    if (!all && !zxv_equal(reflected_class(type), reflected_class(requested))) {
      continue;
    }
    if (present) {
      return zxv_boolean(1);
    }
    zx_value annotated = zxv_array();
    u_push(annotated, type);
    u_push(annotated, annotation_values(row, type, from));
    zx_value item = zxv_record("getAnnotationType", zxv_bind(reflect_same, type),
                               "getAnnotation", zxv_bind(annotation_call, annotated));
    gdx_identify(item, REFLECT_NAME "Annotation");
    if (!all) {
      return item;
    }
    u_push(out, item);
  }
  return present ? zxv_boolean(0) : all ? out : zxv_null();
}

static zx_value member_rows(zx_value info, int needed);

/* All annotations of a class of a program. Those of its superclass that are inherited
 * come first. An own one takes the place of the inherited one of its type. */
static zx_value class_annotations(zx_value token) {
  zx_value rows = member_rows(reflected_class(token), 0), base = u_get(token, "parent"),
           out = zxv_array();
  zx_value parent = zxv_is_string(base) ? member_token(base, token) : zxv_null();
  if (gdx_from_program(parent)) {
    zx_value seen = class_annotations(parent);
    for (int i = 0; i < zxv_length(seen); i++) {
      zx_value type = zxv_method0(u_at(seen, i), "getAnnotationType"),
               kind = member_rows(reflected_class(type), 0);
      if (!u_is_undefined(kind) && u_is(u_at(u_at(kind, 0), 2), "inherited")) {
        u_push(out, u_at(seen, i));
      }
    }
  }
  zx_value own = member_annotations(u_at(rows, 0), zxv_undefined(), 0, token);
  for (int i = 0; i < zxv_length(own); i++) {
    zx_value type = zxv_method0(u_at(own, i), "getAnnotationType");
    int at = 0;
    while (at < zxv_length(out) &&
           !zxv_equal(zxv_method0(u_at(out, at), "getAnnotationType"), type)) {
      at++;
    }
    zxv_set(out, zxv_number(at), u_at(own, i));
  }
  return out;
}

/* VALUE as a field or a parameter of the type NAME holds it. */
static zx_value member_value(zx_value value, zx_value name) {
  int plain = reflect_plain(name);
  return plain >= 0 && plain < REFLECT_PRIMITIVES ? gdx_unbox(value) : value;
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
           owner = u_get(self, "owner"), name = u_at(row, 1), first = u_at(args, 0),
           from = u_get(self, "from");
  int op = u_int(binding, 1);
  int flags = u_int(row, 3);
  switch (op) {
  case RM_NAME:
    return name;
  case RM_CLASS:
    return reflect_seen(reflected_class(owner), from);
  case RM_ACCESS:
    return u_get(self, "accessible");
  case RM_SET_ACCESS:
    u_set(self, "accessible", first);
    return zxv_undefined();
  case RM_ANNOTATIONS:
  case RM_ANNOTATION:
  case RM_PRESENT:
    return member_annotations(row, first, op == RM_PRESENT, from);
  case RM_DEFAULT:
    return zxv_boolean(!(flags & 7));
  case RM_TYPE:
    return member_token(u_at(row, 2), from);
  case RM_PARAMS:
    return member_types(u_at(row, 4), from);
  case RM_ELEMENT: {
    zx_value types = member_types(u_at(row, 4), from);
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
  zx_value info = reflected_class(owner), program = u_get(info, "program"),
           slot = u_at(row, 7), class = reflect_binary(u_get(info, "name"));
  int own = !u_is_undefined(program), field = op == RM_GET || op == RM_SET;
  if (!(own ? flags & (int)u_num(info, "access") & 1 : flags & 1) &&
      !zxv_truth(u_get(self, "accessible"))) {
    reflect_fail(op == RM_NEW ? "Could not instantiate instance of class: "
                 : field      ? "Illegal access to field: "
                              : "Illegal access to method: ",
                 op == RM_NEW ? class : name, "IllegalAccessException");
  }
  zx_value receiver = flags & 8 ? own ? zxv_method0(program, "value") : owner : first;
  if (op != RM_NEW && !(flags & 8)) {
    if (u_is_null(first)) {
      contract_error("NullPointerException");
    }
    if (own ? !zxv_truth(zxv_method1(program, "isInstance", first))
            : !u_is_object(first) ||
                  !zxv_truth(zxv_get(first, gdx_info_marker(info)))) {
      reflect_fail(op == RM_GET   ? "Object is not an instance of "
                   : op == RM_SET ? "Argument not valid for field: "
                                  : "Illegal argument(s) supplied to method: ",
                   op == RM_GET ? zxv_to_string(owner) : name,
                   "IllegalArgumentException");
    }
  }
  name = u_is_undefined(slot) || !zxv_length(slot) ? name : slot;
  if (op == RM_SET) {
    if (flags & 16) {
      reflect_fail("Illegal access to field: ", u_at(row, 1), "IllegalAccessException");
    }
    zx_value given = member_value(u_at(args, 1), u_at(row, 2));
    int plain = reflect_plain(u_at(row, 2));
    if (plain >= 0 && plain < REFLECT_PRIMITIVES &&
        (plain ? !zxv_is_number(given)
               : !zxv_equal(given, zxv_boolean(zxv_truth(given))))) {
      reflect_fail("Argument not valid for field: ", u_at(row, 1),
                   "IllegalArgumentException");
    }
    zxv_set(receiver, name, given);
    return zxv_undefined();
  }
  zx_value value = op == RM_NEW ? owner : zxv_get(receiver, name);
  if (u_is_undefined(value)) {
    reflect_fail("Unavailable member: ", name, "IllegalAccessException");
  }
  if (op == RM_GET) {
    return gdx_boxed(u_at(row, 2), value);
  }
  zx_value values = member_arguments(args, op == RM_NEW ? 0 : 1);
  if (zxv_length(values) != zxv_length(member_types(u_at(row, 4), owner))) {
    reflect_fail(op == RM_NEW
                     ? "Illegal argument(s) supplied to constructor for class: "
                     : "Illegal argument(s) supplied to method: ",
                 op == RM_NEW ? class : u_at(row, 1), "IllegalArgumentException");
  }
  zx_value types = zxv_method1(u_at(row, 4), "split", zxv_string(",")),
           plain = zxv_array();
  for (int i = 0; i < zxv_length(values); i++) {
    u_push(plain, member_value(u_at(values, i), u_at(types, i)));
  }
  values = plain;
  if (op != RM_NEW) {
    return gdx_boxed(u_at(row, 2), zxv_call_receiver(value, receiver, values));
  }
  if (own && !u_is_function(u_get(program, "build"))) {
    reflect_fail("Could not instantiate instance of class: ", class,
                 "InstantiationException");
  }
  return own ? zxv_method2(program, "build", slot, values) : zxv_call(owner, values);
}

static zx_value member_wrap(zx_value owner, zx_value row, zx_value from) {
  int field = u_is(u_at(row, 0), "F"), ctor = u_is(u_at(row, 0), "C");
  zx_value self = zxv_record("row", row, "owner", owner, "accessible", zxv_boolean(0),
                             "from", from);
  static const char *const names[] = {"getName",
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
  static const int masks[] = {1, 2, 4, 8, 16, 4096};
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
  zx_value methods;
  if (gdx_class(self, "member_wrap", field, &methods)) {
    if (field) {
      gdx_share(methods, "getElementType", member_call, RM_ELEMENT, 0);
      gdx_share(methods, "isVolatile", member_call, RM_STATIC, 64);
      gdx_share(methods, "get", member_call, RM_GET, 0);
      gdx_share(methods, "set", member_call, RM_SET, 0);
    } else {
      gdx_share(methods, "getParameterTypes", member_call, RM_PARAMS, 0);
    }
  }
  if (field) {
  } else {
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

static zx_value member_lines(zx_value text) {
  zx_value lines = zxv_method1(text, "split", zxv_string("\n")), rows = zxv_array();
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
  return rows;
}

static int overridden(zx_value rows, zx_value row) {
  for (int i = 1; u_is(u_at(row, 0), "M") && i < zxv_length(rows); i++) {
    zx_value other = u_at(rows, i);
    if (u_is(u_at(other, 0), "M") && zxv_equal(u_at(other, 1), u_at(row, 1)) &&
        zxv_equal(u_at(other, 4), u_at(row, 4))) {
      return 1;
    }
  }
  return 0;
}

/* The public members of the supertypes follow the own ones of a class of a program. */
static zx_value program_rows(zx_value info) {
  zx_value token = u_get(info, "program"), text = u_get(token, "members");
  if (!zxv_is_string(text)) {
    return zxv_undefined();
  }
  zx_value rows = member_lines(text), first = u_at(rows, 0),
           parents = member_types(u_at(first, 4), token), base = u_get(token, "parent");
  if (zxv_is_string(base)) {
    zxv_method1(parents, "unshift", member_token(base, token));
  }
  u_set(info, "members", rows);
  for (int i = 0; i < zxv_length(parents); i++) {
    zx_value parent = reflected_class(u_at(parents, i)), from = member_rows(parent, 0);
    if (u_is_undefined(from)) {
      u_set(info, "unknown", u_get(parent, "name"));
      continue;
    }
    for (int k = 1; k < zxv_length(from); k++) {
      zx_value row = u_at(from, k);
      if (u_is(u_at(row, 0), "C") || !(u_int(row, 3) & 1) || overridden(rows, row)) {
        continue;
      }
      row = zxv_method1(row, "slice", zxv_number(0));
      if (zxv_length(row) < 7 || !zxv_length(u_at(row, 6))) {
        zxv_set(row, zxv_number(6), reflect_binary(u_get(parent, "name")));
      }
      u_push(rows, row);
    }
  }
  return rows;
}

static const char object_members[] =
    "T|||1||\nM|getClass|java.lang.Class|17|||\nM|hashCode|int|1|||\n"
    "M|equals|boolean|1|java.lang.Object||\nM|toString|java.lang.String|1|||\n"
    "M|notify|void|17|||\nM|notifyAll|void|17|||\nM|wait|void|17|||\n"
    "M|wait|void|17|long||\nM|wait|void|17|long,int||\n";

static zx_value member_rows(zx_value info, int needed) {
  zx_value rows = u_get(info, "members");
  if (!u_is_undefined(rows)) {
    return rows;
  }
  if (!u_is_undefined(u_get(info, "program"))) {
    rows = program_rows(info);
  }
  if (u_is(u_get(info, "name"), "java.lang.Object")) {
    rows = member_lines(zxv_string(object_members));
    u_set(info, "members", rows);
  }
  for (int i = 0; u_is_undefined(rows) && i < u_count(reflect_metadata); i++) {
    if (u_is(u_get(info, "name"), reflect_metadata[i].name)) {
      rows = member_lines(zxv_string(reflect_metadata[i].members));
      u_set(info, "members", rows);
    }
  }
  if (needed && u_is_undefined(rows)) {
    reflect_fail("No member metadata for class: ", u_get(info, "name"),
                 "ClassNotFoundException");
  }
  return rows;
}

static int same_types(zx_value row, zx_value given, zx_value owner) {
  zx_value types = member_types(u_at(row, 4), owner);
  int same = zxv_length(types) == (zxv_is_array(given) ? zxv_length(given) : 0);
  for (int j = 0; same && j < zxv_length(types); j++) {
    same = zxv_equal(reflected_class(u_at(types, j)), reflected_class(u_at(given, j)));
  }
  return same;
}

/* DECLARED is 2 for the constructor without parameters that newInstance() calls. */
static zx_value program_maker(zx_value info, zx_value types, int declared) {
  zx_value rows = member_rows(info, 1), owner = u_get(info, "class");
  for (int i = 1; i < zxv_length(rows); i++) {
    zx_value row = u_at(rows, i);
    if (u_is(u_at(row, 0), "C") && (declared || (u_int(row, 3) & 1)) &&
        same_types(row, types, owner)) {
      return member_wrap(owner, row, owner);
    }
  }
  reflect_fail(declared == 2 ? "Could not instantiate instance of class: "
                             : "Constructor not found for class: ",
               reflect_binary(u_get(info, "name")),
               declared == 2 ? "InstantiationException" : "NoSuchMethodException");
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
  zx_value info = reflected_class(u_at(args, 0)), rows = member_rows(info, 1),
           owner = u_get(info, "class"), from = u_at(args, 0), type = u_at(rows, 0),
           name = u_at(args, 1);
  if (op == R_INTERFACES) {
    return member_types(u_at(type, 4), from);
  }
  int inherits = op == R_ANNOTATIONS || op == R_ANNOTATION || op == R_PRESENT;
  if (inherits && gdx_from_program(from)) {
    zx_value all = class_annotations(from);
    for (int i = 0; op != R_ANNOTATIONS && i < zxv_length(all); i++) {
      zx_value kind = zxv_method0(u_at(all, i), "getAnnotationType");
      if (zxv_equal(reflected_class(kind), reflected_class(name))) {
        return op == R_PRESENT ? zxv_boolean(1) : u_at(all, i);
      }
    }
    return op == R_ANNOTATIONS ? all : op == R_PRESENT ? zxv_boolean(0) : zxv_null();
  }
  if (op <= R_PRESENT) {
    return member_annotations(type, name, op == R_PRESENT, from);
  }
  int single = op == R_FIELD || op == R_DECL_FIELD || op >= R_METHOD;
  int declared = op == R_DECL_FIELD || op == R_DECL_FIELDS || op == R_DECL_METHOD ||
                 op == R_DECL_METHODS;
  const char *kind = op == R_CTORS ? "C" : op < R_METHODS ? "F" : "M";
  zx_value out = zxv_array();
  for (int i = 1; i < zxv_length(rows); i++) {
    zx_value row = u_at(rows, i);
    int inherited = zxv_length(row) > 6 && zxv_length(u_at(row, 6));
    if ((declared && inherited) || !u_is(u_at(row, 0), kind) ||
        (!declared && !(u_int(row, 3) & 1))) {
      continue;
    }
    if (single) {
      if (!zxv_equal(name, u_at(row, 1))) {
        continue;
      }
      if (op >= R_METHOD && !same_types(row, member_arguments(args, 2), from)) {
        continue;
      }
      return member_wrap(inherited ? member_token(u_at(row, 6), from) : owner, row,
                         from);
    }
    u_push(out, member_wrap(inherited ? member_token(u_at(row, 6), from) : owner, row,
                            from));
  }
  zx_value unknown = u_get(info, "unknown");
  if (op != R_CTORS && !declared && !u_is_undefined(unknown)) {
    reflect_fail("No member metadata for class: ", unknown, "ClassNotFoundException");
  }
  if (single) {
    reflect_fail(op >= R_METHOD ? "Method not found: " : "Field not found: ",
                 zxv_concat(name, zxv_concat(zxv_string(", for class: "),
                                             reflect_binary(u_get(info, "name")))),
                 op >= R_METHOD ? "NoSuchMethodException" : "NoSuchFieldException");
  }
  return out;
}

static void bind_members(zx_value api) {
  static const char *const names[] = {"getInterfaces",          "getAnnotations",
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
