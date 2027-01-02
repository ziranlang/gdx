#ifndef GDX_REFLECTION_H
#define GDX_REFLECTION_H
#include "reflection_kinds.h"
#define REFLECT_NAME "com.badlogic.gdx.utils.reflect."

/* The class of INFO as the program sees it that passed the class FROM. */
static zx_value reflect_seen(zx_value info, zx_value from) {
  return gdx_from_program(from) && u_is_undefined(u_get(info, "program"))
             ? zxv_method1(from, "named", reflect_binary(u_get(info, "name")))
             : u_get(info, "class");
}

static zx_value reflected_class(zx_value token) {
  if (u_is_null(token)) {
    contract_error("NullPointerException");
  }
  zx_value info = gdx_class_info(token);
  if (u_is_undefined(info) && u_is_function(u_get(token, "getName"))) {
    info = reflect_named(zxv_method0(token, "getName"));
    if (gdx_from_program(token) &&
        (u_is_undefined(info) || (zxv_is_string(u_get(token, "members")) &&
                                  u_is_undefined(u_get(info, "program"))))) {
      info = gdx_program_class(token);
    }
  }
  if (u_is_undefined(info)) {
    contract_error("ReflectionException");
  }
  return info;
}

/* Interfaces of classes that programs make very often, so that their objects need not
 * carry the names. */
static const struct {
  const char *type, *interface;
} reflect_interfaces[] = {
    {"com.badlogic.gdx.math.Circle", "com.badlogic.gdx.math.Shape2D"},
    {"com.badlogic.gdx.math.Ellipse", "com.badlogic.gdx.math.Shape2D"},
    {"com.badlogic.gdx.math.Polygon", "com.badlogic.gdx.math.Shape2D"},
    {"com.badlogic.gdx.math.Polyline", "com.badlogic.gdx.math.Shape2D"},
    {"com.badlogic.gdx.math.Rectangle", "com.badlogic.gdx.math.Shape2D"},
    {"com.badlogic.gdx.math.Vector2", "com.badlogic.gdx.math.Vector"},
    {"com.badlogic.gdx.math.Vector3", "com.badlogic.gdx.math.Vector"},
    {"com.badlogic.gdx.math.Vector4", "com.badlogic.gdx.math.Vector"}};

static int reflect_implements(zx_value type, zx_value interface) {
  for (int i = 0; zxv_is_string(type) && i < u_count(reflect_interfaces); i++) {
    if (u_is(type, reflect_interfaces[i].type) &&
        u_is(interface, reflect_interfaces[i].interface)) {
      return 1;
    }
  }
  return 0;
}

static void reflect_fail(const char *text, zx_value name, const char *cause) {
  zxv_throw(zxv_record(
      "name", zxv_string("ReflectionException"), "message",
      zxv_concat(zxv_string(text), name), "cause",
      zxv_record("name", zxv_string(cause), "message", name, "cause", zxv_null())));
}

static zx_value reflect_maker(zx_value info, zx_value types, int declared);

/* What a class object of a Java program answers itself. */
static zx_value reflect_answer(int op, zx_value info, zx_value other) {
  zx_value token = u_get(info, "program");
  if (op == 4) {
    return zxv_method0(token, "getEnumConstants");
  }
  if (op == 5) {
    return zxv_boolean(!u_is_null(other) &&
                       zxv_truth(zxv_method1(token, "isInstance", other)));
  }
  if (!((int)u_num(info, "access") & 1)) {
    reflect_fail("Could not instantiate instance of class: ",
                 reflect_binary(u_get(info, "name")), "IllegalAccessException");
  }
  return zxv_method0(reflect_maker(info, zxv_undefined(), 2), "newInstance");
}

static zx_value reflect_method(zx_value context, zx_value args) {
  zx_value info = reflected_class(u_at(args, 0)), other = u_at(args, 1);
  int flags = u_num(info, "flags"), op = zxv_as_number(context),
      root = u_is(u_get(info, "name"), "java.lang.Object");
  if ((op == 4 || op == 5 || op == 7) && !u_is_undefined(u_get(info, "program"))) {
    return reflect_answer(op, info, other);
  }
  if (op == 5 && root) {
    return zxv_boolean(!u_is_null(other));
  }
  switch (op) {
  case 0:
    return gdx_info_simple(info);
  case 1:
    return zxv_boolean((flags & GDX_ENUM) != 0);
  case 2:
    return zxv_boolean((flags & GDX_MEMBER) != 0);
  case 3:
    return zxv_boolean((flags & GDX_STATIC) != 0);
  case 4:
    return flags & GDX_ENUM ? zxv_method0(u_get(info, "class"), "values") : zxv_null();
  case 5:
    return zxv_boolean(
        (u_is_object(other) || u_is_function(other)) &&
        (zxv_truth(zxv_get(other, gdx_info_marker(info))) ||
         reflect_implements(u_get(other, "__gdxConcreteClass"), u_get(info, "name"))));
  case 6: {
    zx_value cursor = reflected_class(other), from = u_get(cursor, "program");
    if (!u_is_undefined(from)) {
      zx_value parents = u_get(from, "parents");
      return zxv_boolean(zxv_equal(cursor, info) || root ||
                         (zxv_is_array(parents) &&
                          zxv_truth(zxv_method1(parents, "includes",
                                                reflect_binary(u_get(info, "name"))))));
    }
    while (!u_is_undefined(cursor)) {
      if (zxv_equal(cursor, info) ||
          zxv_equal(u_get(cursor, "interfaceName"), u_get(info, "name")) ||
          reflect_implements(u_get(cursor, "name"), u_get(info, "name"))) {
        return zxv_boolean(1);
      }
      zx_value parent = u_get(cursor, "parent");
      if (u_is_null(parent)) {
        break;
      }
      cursor = zxv_get(gdx_class_table(), parent);
    }
    return zxv_boolean(0);
  }
  case 7:
    if (!(flags & GDX_DEFAULT_CTOR)) {
      contract_error("ReflectionException");
    }
    return zxv_method0(info, "class");
  }
  return zxv_undefined();
}

enum { MAKER_CLASS, MAKER_TYPES, MAKER_ACCESSIBLE, MAKER_SET_ACCESSIBLE, MAKER_NEW };

/* The constructor without parameters. */
static zx_value maker_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), info = u_get(self, "_info");
  switch (u_int(binding, 1)) {
  case MAKER_CLASS:
    return u_get(info, "class");
  case MAKER_TYPES:
    return zxv_array();
  case MAKER_ACCESSIBLE:
    return u_get(self, "_accessible");
  case MAKER_SET_ACCESSIBLE:
    u_set(self, "_accessible", zxv_boolean(zxv_truth(u_at(args, 0))));
    return zxv_undefined();
  }
  if (zxv_truth(u_get(self, "_abstract"))) {
    reflect_fail("Could not instantiate instance of class: ",
                 reflect_binary(u_get(info, "name")), "InstantiationException");
  }
  /* Java passes the arguments as one array. */
  zx_value first = u_at(args, 0);
  if (gdx_count(args) && !(zxv_is_array(first) && !zxv_length(first))) {
    reflect_fail("Illegal argument(s) supplied to constructor for class: ",
                 reflect_binary(u_get(info, "name")), "IllegalArgumentException");
  }
  return zxv_method0(info, "class");
}

static zx_value program_maker(zx_value info, zx_value types, int declared);

/* Classes know whether they have a public constructor without parameters. Others,
 * private ones included, are not recorded. */
static zx_value reflect_maker(zx_value info, zx_value types, int declared) {
  if (!u_is_undefined(u_get(info, "program"))) {
    return program_maker(info, types, declared);
  }

  if (zxv_is_array(types) && zxv_length(types)) {
    reflect_fail("Constructor parameters are unknown for class: ",
                 reflect_binary(u_get(info, "name")), "NoSuchMethodException");
  }
  int abstract = reflect_listed(u_get(info, "name"), reflect_abstract_makers,
                                u_count(reflect_abstract_makers));
  if (!abstract && !((int)u_num(info, "flags") & GDX_DEFAULT_CTOR)) {
    reflect_fail("Constructor not found for class: ",
                 reflect_binary(u_get(info, "name")), "NoSuchMethodException");
  }
  zx_value self = zxv_record("_info", info, "_accessible", zxv_boolean(0), "_abstract",
                             zxv_boolean(abstract));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"getDeclaringClass", "getParameterTypes",
                                        "isAccessible", "setAccessible", "newInstance"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], maker_call, i, 0);
    }
    gdx_identify(methods, REFLECT_NAME "Constructor");
  }
  zxv_set_prototype(self, methods);

  return self;
}

enum {
  KIND_ARRAY,
  KIND_PRIMITIVE,
  KIND_ANNOTATION,
  KIND_INTERFACE,
  KIND_ABSTRACT,
  KIND_COMPONENT,
  KIND_MAKER,
  KIND_DECLARED_MAKER,
  KIND_NAME
};

static zx_value reflect_kind(zx_value context, zx_value args) {
  zx_value token = u_at(args, 0);
  int op = zxv_as_number(context);
  if (op == KIND_NAME) {
    zx_value info = u_is_null(token) ? zxv_null() : reflect_named(token);
    /* A Java program passes a class object, which knows the others by name. */
    zx_value known = gdx_from_program(u_at(args, 1)) && !u_is_null(token)
                         ? zxv_method1(u_at(args, 1), "find", token)
                         : zxv_null();
    if (!u_is_null(known)) {
      return known;
    }
    if (u_is_null(info)) {
      contract_error("NullPointerException");
    }
    /* Class.forName does not know the primitive types. */
    int plain = reflect_plain(token);
    if (u_is_undefined(info) || (plain >= 0 && plain < REFLECT_PRIMITIVES)) {
      reflect_fail("Class not found: ", token, "ClassNotFoundException");
    }
    return reflect_seen(info, u_at(args, 1));
  }
  zx_value info = reflected_class(token), name = u_get(info, "name");
  int plain = reflect_plain(name), array = reflect_is_array(name),
      primitive = plain >= 0 && plain < REFLECT_PRIMITIVES,
      annotation = u_is(name, REFLECT_ANNOTATION) ||
                   u_is(name, "java.lang.Deprecated") ||
                   u_is(name, "java.lang.annotation.Documented") ||
                   u_is(name, "java.lang.annotation.Target"),
      interface = annotation || reflect_listed(name, reflect_interface_names,
                                               u_count(reflect_interface_names));
  zx_value program = u_get(info, "program");
  if (!u_is_undefined(program)) {
    int access = u_num(info, "access");
    annotation = u_is(u_get(program, "form"), "annotation");
    interface = (access & 512) != 0;
    if (op == KIND_ABSTRACT) {
      return zxv_boolean((access & 1024) != 0);
    }
  }
  switch (op) {
  case KIND_ARRAY:
    return zxv_boolean(array);
  case KIND_PRIMITIVE:
    return zxv_boolean(primitive);
  case KIND_ANNOTATION:
    return zxv_boolean(annotation);
  case KIND_INTERFACE:
    return zxv_boolean(interface);
  case KIND_ABSTRACT:
    return zxv_boolean(
        array || primitive || interface ||
        reflect_listed(name, reflect_abstract_names, u_count(reflect_abstract_names)) ||
        reflect_listed(name, reflect_abstract_makers,
                       u_count(reflect_abstract_makers)));
  case KIND_COMPONENT:
    return array ? reflect_seen(reflect_named(reflect_element(name)), token)
                 : zxv_null();
  default: {
    /* The types come as one array from Java and one by one from the others. */
    zx_value types = u_at(args, 1);
    return reflect_maker(info,
                         gdx_count(args) > 1 && !zxv_is_array(types)
                             ? zxv_method1(args, "slice", zxv_number(1))
                             : types,
                         op == KIND_DECLARED_MAKER);
  }
  }
}

static zx_value reflect_plain_new(zx_value name, zx_value args) {
  zx_value self = zxv_object();
  zxv_set(self, gdx_marker(name), zxv_boolean(1));
  return self;
}

static zx_value reflect_static(const char *name) {
  return zxv_bind(reflect_plain_new, zxv_string(name));
}

enum { ELEMENT_NEW, ELEMENT_LENGTH, ELEMENT_GET, ELEMENT_SET };

static zx_value reflect_elements(zx_value context, zx_value args) {
  zx_value array = u_at(args, 0);
  int op = zxv_as_number(context), at = u_int(args, 1);
  if (u_is_null(array)) {
    contract_error("NullPointerException");
  }
  if (op == ELEMENT_NEW) {
    zx_value name = u_get(reflected_class(array), "name"), list = zxv_array(),
             fill = zxv_null();
    int plain = reflect_plain(name);
    if (at < 0) {
      gdx_raise("NegativeArraySizeException", "#", at, 0, 0);
    }
    if (plain >= 0 && plain < REFLECT_PRIMITIVES) {
      fill = plain ? zxv_number(0) : zxv_boolean(0);
    }
    while (at-- > 0) {
      u_push(list, fill);
    }
    return list;
  }
  if (!zxv_is_array(array)) {
    gdx_raise("IllegalArgumentException", "Argument is not an array", 0, 0, 0);
  }
  if (op == ELEMENT_LENGTH) {
    return zxv_number(zxv_length(array));
  }
  if (at < 0 || at >= (int)zxv_length(array)) {
    gdx_no_item(at, zxv_length(array));
  }
  if (op == ELEMENT_GET) {
    return u_at(array, at);
  }
  /* An array of a primitive type has a value in every place. */
  zx_value held = u_at(array, at), given = u_at(args, 2);
  zxv_set(array, zxv_number(at), zxv_is_number(held) ? gdx_unbox(given) : given);
  return zxv_undefined();
}

static zx_value array_reflection(void) {
  static const char *const names[] = {"newInstance", "getLength", "get", "set"};
  zx_value api = reflect_static(REFLECT_NAME "ArrayReflection");
  for (int i = 0; i < u_count(names); i++) {
    u_set(api, names[i], zxv_bind(reflect_elements, zxv_number(i)));
  }
  return api;
}

#include "reflect_members.h"

static zx_value class_reflection(void) {
  zx_value api = reflect_static(REFLECT_NAME "ClassReflection");
  bind_members(api);
  static const char *const methods[] = {"getSimpleName",    "isEnum",
                                        "isMemberClass",    "isStaticClass",
                                        "getEnumConstants", "isInstance",
                                        "isAssignableFrom", "newInstance"},
                           *const kinds[] = {"isArray",        "isPrimitive",
                                             "isAnnotation",   "isInterface",
                                             "isAbstract",     "getComponentType",
                                             "getConstructor", "getDeclaredConstructor",
                                             "forName"};
  for (int i = 0; i < u_count(methods); i++) {
    u_set(api, methods[i], zxv_bind(reflect_method, zxv_number(i)));
  }
  for (int i = 0; i < u_count(kinds); i++) {
    u_set(api, kinds[i], zxv_bind(reflect_kind, zxv_number(i)));
  }
  return api;
}
#endif
