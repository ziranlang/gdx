#ifndef GDX_JSON_CLASS_H
#define GDX_JSON_CLASS_H
#include "long_value.h"

/* The type of a value or a class token, for reading and writing JSON. A token is a
 * class of this package, a class of the app, a Java class literal, or the name of a
 * plain type such as "int". */
typedef enum {
  TY_ANY,
  TY_STRING,
  TY_INT,
  TY_FLOAT,
  TY_LONG,
  TY_DOUBLE,
  TY_SHORT,
  TY_BYTE,
  TY_CHAR,
  TY_BOOL,
  TY_NUMBER,
  TY_OBJECT,
  TY_LIST,
  TY_MAP,
  TY_ENUM,
  TY_ARRAY,
  TY_CLASS
} JsonKind;

typedef struct {
  JsonKind kind;
  zx_value token, info, part;
  int primitive; /* "int" and not "Integer" */
} JsonType;

typedef struct {
  const char *name;
  JsonKind kind;
} JsonPlain;

static const JsonPlain json_plain[] = {
    {"String", TY_STRING},  {"CharSequence", TY_STRING}, {"int", TY_INT},
    {"Integer", TY_INT},    {"float", TY_FLOAT},         {"Float", TY_FLOAT},
    {"long", TY_LONG},      {"Long", TY_LONG},           {"double", TY_DOUBLE},
    {"Double", TY_DOUBLE},  {"short", TY_SHORT},         {"Short", TY_SHORT},
    {"byte", TY_BYTE},      {"Byte", TY_BYTE},           {"char", TY_CHAR},
    {"Character", TY_CHAR}, {"boolean", TY_BOOL},        {"Boolean", TY_BOOL},
    {"Number", TY_NUMBER},  {"Object", TY_OBJECT},       {"Collection", TY_LIST},
    {"List", TY_LIST},      {"ArrayList", TY_LIST},      {"Map", TY_MAP},
    {"HashMap", TY_MAP},    {"Enum", TY_ENUM},           {"Array", TY_ARRAY}};

static const char *json_names[] = {"null",
                                   "java.lang.String",
                                   "java.lang.Integer",
                                   "java.lang.Float",
                                   "java.lang.Long",
                                   "java.lang.Double",
                                   "java.lang.Short",
                                   "java.lang.Byte",
                                   "java.lang.Character",
                                   "java.lang.Boolean",
                                   "java.lang.Double",
                                   "java.lang.Object",
                                   "java.util.ArrayList",
                                   "java.util.HashMap",
                                   "java.lang.Enum",
                                   "[Ljava.lang.Object;"};

static void json_stop(zx_value message) {
  zxv_throw(
      zxv_record("name", zxv_string("SerializationException"), "message", message));
}

static zx_value json_join(const char *before, zx_value middle, const char *after) {
  return zxv_concat(zxv_concat(zxv_string(before), middle), zxv_string(after));
}

static int json_plain_kind(zx_value name) {
  int start = 0, count = zxv_length(name);
  if (count > 5 && u_is(zxv_units(name, 0, 5), "java.")) {
    for (int i = 0; i < count; i++) {
      if (zxv_char_code(name, i) == '.') {
        start = i + 1;
      }
    }
    name = zxv_units(name, start, count - start);
  }
  for (int i = 0; i < u_count(json_plain); i++) {
    if (u_is(name, json_plain[i].name)) {
      return json_plain[i].kind;
    }
  }
  return -1;
}

static zx_value json_table(zx_value name) {
  return zxv_get(gdx_class_table(), name);
}

static JsonType json_type(zx_value token);

/* Only the names of primitive types start with a small letter. */
static int json_primitive(zx_value name, int kind) {
  return kind >= TY_INT && kind <= TY_BOOL && zxv_char_code(name, 0) >= 'a' &&
         !u_is(zxv_units(name, 0, 5), "java.");
}

/* Java writes the name of an array class as a bracket and a code or a name. */
static zx_value json_part(zx_value token, zx_value name) {
  static const char *codes = "IFJDSBCZ";
  static const char *names[] = {"int",   "float", "long", "double",
                                "short", "byte",  "char", "boolean"};
  int code = zxv_char_code(name, 1);
  for (int i = 0; codes[i]; i++) {
    if (code == codes[i]) {
      return zxv_string(names[i]);
    }
  }
  return u_is_function(u_get(token, "getComponentType"))
             ? gdx_invoke(token, "getComponentType", zxv_array())
             : zxv_null();
}

/* String, Number, Boolean, Array and Object of TypeScript. */
static zx_value json_native(int kind) {
  zx_value sample = kind == TY_STRING   ? zxv_string("")
                    : kind == TY_NUMBER ? zxv_number(0)
                    : kind == TY_BOOL   ? zxv_boolean(0)
                    : kind == TY_ARRAY  ? zxv_array()
                                        : zxv_object();
  return u_get(sample, "constructor");
}

static JsonType json_type(zx_value token) {
  JsonType out = {TY_ANY, token, zxv_undefined(), zxv_null(), 0};
  zx_value name;
  int kind;
  if (u_is_null(token) || u_is_undefined(token)) {
    out.token = zxv_null();
    return out;
  }
  if (zxv_is_string(token)) {
    int count = zxv_length(token);
    if (count && zxv_char_code(token, 0) == '[') {
      out.kind = TY_ARRAY;
      return out;
    }
    if (count > 2 && zxv_char_code(token, count - 1) == ']') {
      out.kind = TY_ARRAY;
      out.part = zxv_units(token, 0, count - 2);
      return out;
    }
    kind = json_plain_kind(token);
    if (kind >= 0) {
      out.kind = kind;
      out.primitive = json_primitive(token, kind);
      return out;
    }
    out.info = json_table(token);
    out.kind = TY_CLASS;
    out.token = u_is_undefined(out.info) ? token : u_get(out.info, "class");
    return out;
  }
  out.kind = TY_CLASS;
  out.info = gdx_class_info(token);
  if (!u_is_undefined(out.info)) {
    return out;
  }
  int java = u_is_function(u_get(token, "getName"));
  name = java ? gdx_invoke(token, "getName", zxv_array()) : u_get(token, "name");
  if (java && zxv_length(name) && zxv_char_code(name, 0) == '[') {
    out.kind = TY_ARRAY;
    out.part = json_part(token, name);
    return out;
  }
  kind = json_plain_kind(name);
  if (kind >= 0 && (java || zxv_same(token, json_native(kind)))) {
    out.kind = kind;
    out.primitive = java && json_primitive(name, kind);
  } else if (gdx_from_program(token)) {
    out.info = gdx_program_class(token);
  }
  return out;
}

static int json_same_type(JsonType a, JsonType b) {
  if (a.kind != b.kind) {
    return 0;
  }
  if (a.kind == TY_MAP && gdx_from_program(a.token) && gdx_from_program(b.token)) {
    return zxv_equal(zxv_method0(a.token, "getName"), zxv_method0(b.token, "getName"));
  }
  if (a.kind != TY_CLASS) {
    return a.kind != TY_ANY && a.primitive == b.primitive;
  }
  return u_is_undefined(a.info) ? zxv_same(a.token, b.token) : zxv_same(a.info, b.info);
}

static int json_scalar_type(JsonType type) {
  return type.kind >= TY_STRING && type.kind <= TY_NUMBER;
}

/* A number does not say which type the app gave it, so the smallest one that holds it
 * stands for it. */
static JsonKind json_number_kind(double value) {
  if (value == trunc(value) && fabs(value) <= 9007199254740991.0) {
    return fabs(value) <= 2147483647.0 ? TY_INT : TY_LONG;
  }
  return (double)(float)value == value || value != value ? TY_FLOAT : TY_DOUBLE;
}

static zx_value json_kind_token(JsonKind kind) {
  return zxv_string(json_names[kind]);
}

static int json_is_map(zx_value value) {
  return u_is_function(u_get(value, "entrySet"));
}

static int json_is_list(zx_value value) {
  return zxv_truth(u_get(value, "[[java:java.util.Collection]]")) ||
         u_is_function(u_get(value, "listIterator"));
}

/* What a hook of a Java program answers about VALUE, or null without one. */
static zx_value json_ask(const char *hook, zx_value value) {
  zx_value ask = u_get(zxv_import("./services.c", "hooks"), hook),
           answer = u_is_function(ask) ? zxv_call1(ask, value) : zxv_null();
  return u_is_undefined(answer) ? zxv_null() : answer;
}

/* Whether TYPE is a class that the program declares. */
static int json_own_class(JsonType type) {
  return !u_is_undefined(type.info) && !u_is_undefined(u_get(type.info, "program"));
}

/* Whether the class object of a Java program is a collection of java.util. */
static int json_is_collection(JsonType type) {
  zx_value parents =
      gdx_from_program(type.token) ? u_get(type.token, "parents") : zxv_null();
  return type.kind == TY_LIST ||
         (zxv_is_array(parents) &&
          zxv_truth(
              zxv_method1(parents, "includes", zxv_string("java.util.Collection"))));
}

static JsonType json_type_of(zx_value value) {
  JsonType out = {TY_ANY, zxv_null(), zxv_undefined(), zxv_null(), 0};
  if (u_is_null(value) || u_is_undefined(value)) {
    return out;
  }
  if (zxv_is_string(value) || zxv_is_number(value) ||
      zxv_value_type(value) == ZXV_BOOLEAN) {
    out.kind = zxv_is_string(value)   ? TY_STRING
               : zxv_is_number(value) ? json_number_kind(zxv_as_number(value))
                                      : TY_BOOL;
    out.token = json_kind_token(out.kind);
    return out;
  }
  zx_value box = gdx_box_class(value);
  if (gdx_is_long(value) || !u_is_undefined(box)) {
    out.kind = u_is_undefined(box) ? TY_LONG : json_plain_kind(box);
    out.token = json_kind_token(out.kind);
    return out;
  }
  if (!u_is_undefined(u_get(value, "__enum"))) {
    return json_type(u_get(value, "__enum"));
  }
  zx_value name = u_get(value, "__gdxConcreteClass"), java = u_get(value, "$javaClass");
  if (zxv_is_string(name)) {
    return json_type(name);
  }
  if (!u_is_object(java) && !zxv_is_array(value)) {
    java = json_ask("classOf", value);
  }
  if (u_is_object(java)) {
    return json_type(java);
  }
  if (zxv_is_array(value) || json_is_list(value) || json_is_map(value)) {
    out.kind = zxv_is_array(value) ? TY_ARRAY : json_is_list(value) ? TY_LIST : TY_MAP;
    out.token = json_kind_token(out.kind);
    return out;
  }
  return json_type(u_get(value, "constructor"));
}

/* The name that Class.getName gives: a nested class follows its owner with a "$". */
static zx_value json_type_name(JsonType type) {
  if (type.kind != TY_CLASS) {
    zx_value name = type.token;
    if (u_is_object(name) && u_is_function(u_get(name, "getName"))) {
      name = gdx_invoke(name, "getName", zxv_array());
    }
    int first = zxv_is_string(name) && zxv_length(name) ? zxv_char_code(name, 0) : 0;
    return (first >= 'a' && first <= 'z') || first == '[' ? name
                                                          : json_kind_token(type.kind);
  }
  if (u_is_undefined(type.info) || json_own_class(type)) {
    return u_is_function(u_get(type.token, "getName"))
               ? gdx_invoke(type.token, "getName", zxv_array())
               : u_get(type.token, "name");
  }
  zx_value name = u_get(type.info, "name"), out = zxv_string("");
  int owner = 0, start = 1;
  for (int i = 0; i < zxv_length(name); i++) {
    int c = zxv_char_code(name, i);
    if (c == '.' && owner) {
      out = zxv_concat(out, zxv_string("$"));
    } else {
      out = zxv_concat(out, zxv_units(name, i, 1));
    }
    owner = owner || (start && c >= 'A' && c <= 'Z');
    start = c == '.';
  }
  return out;
}

static zx_value json_type_named(zx_value name) {
  zx_value out = zxv_string("");
  int kind = json_plain_kind(name);
  if (kind >= 0) {
    zx_value token =
        kind == TY_LIST || kind == TY_MAP ? json_ask("find", name) : zxv_null();
    return u_is_null(token) ? json_kind_token(kind) : token;
  }
  for (int i = 0; i < zxv_length(name); i++) {
    out = zxv_concat(out, zxv_char_code(name, i) == '$' ? zxv_string(".")
                                                        : zxv_units(name, i, 1));
  }
  zx_value info = json_table(out);
  if (u_is_undefined(info)) {
    zx_value token = json_ask("find", name);
    return u_is_null(token) ? zxv_undefined() : token;
  }
  return u_get(info, "class");
}

static int json_type_is(JsonType type, const char *name) {
  zx_value info = type.info, wanted = zxv_string(name);
  while (type.kind == TY_CLASS && !u_is_undefined(info)) {
    if (zxv_equal(u_get(info, "name"), wanted)) {
      return 1;
    }
    zx_value parent = u_get(info, "parent");
    if (u_is_null(parent)) {
      return 0;
    }
    info = json_table(parent);
  }
  return 0;
}

static int json_is_enum(JsonType type) {
  return type.kind == TY_ENUM || (type.kind == TY_CLASS && !u_is_undefined(type.info) &&
                                  ((int)u_num(type.info, "flags") & GDX_ENUM));
}

static zx_value json_enum_values(JsonType type) {
  return json_own_class(type) ? zxv_method0(type.token, "constants")
                              : zxv_method0(u_get(type.info, "class"), "values");
}

static int json_value_is(zx_value value, const char *name) {
  return u_is_object(value) && zxv_truth(zxv_get(value, gdx_marker(zxv_string(name))));
}

/* A class of the app may leave out "implements" in a language without it. */
static int json_serializable(zx_value value) {
  if (!u_is_object(value)) {
    return 0;
  }
  if (json_value_is(value, JSON_NAME ".Serializable")) {
    return 1;
  }
  return u_is_undefined(u_get(value, "__gdxConcreteClass")) &&
         u_is_function(u_get(value, "write")) && u_is_function(u_get(value, "read"));
}

static zx_value json_make(JsonType type) {
  int flags = u_is_undefined(type.info) ? 0 : (int)u_num(type.info, "flags");
  if (type.kind == TY_ARRAY) {
    json_stop(
        zxv_concat(zxv_string("Encountered JSON object when expected array of type: "),
                   json_type_name(type)));
  }
  if (type.kind == TY_CLASS && json_is_enum(type)) {
    return u_at(json_enum_values(type), 0);
  }
  if ((flags & GDX_DEFAULT_CTOR) && !json_own_class(type)) {
    return zxv_call0(u_get(type.info, "class"));
  }
  if ((type.kind == TY_CLASS || gdx_from_program(type.token)) &&
      u_is_function(u_get(type.token, "create"))) {
    /* A Java class literal knows the constructor without arguments. */
    return zxv_call0(u_get(type.token, "create"));
  }
  if (u_is(json_type_name(type), "java.lang.Object")) {
    return zxv_object();
  }
  if (type.kind == TY_CLASS && u_is_undefined(type.info) &&
      zxv_is_constructor(type.token)) {
    return zxv_construct(type.token, zxv_array(), type.token);
  }
  json_stop(
      zxv_concat(zxv_string("Class cannot be created (missing no-arg constructor): "),
                 json_type_name(type)));
  return zxv_null();
}
#endif
