#ifndef GDX_JSON_LOAD_H
#define GDX_JSON_LOAD_H

/* Json of libGDX 1.14.2 (Apache-2.0): text to objects. */
static zx_value json_load(zx_value self, zx_value token, zx_value element,
                          zx_value data);

static zx_value json_child(zx_value data) {
  return u_get(data, "child");
}

static int json_test_is(zx_value data, const char *name) {
  return zxv_truth(gdx_invoke(data, name, zxv_array()));
}

static void json_no_value(zx_value data, JsonType type) {
  zx_value text = zxv_concat(zxv_string("Unable to convert value to required type: "),
                             gdx_invoke(data, "toString", zxv_array()));
  json_stop(zxv_concat(text, json_join(" (", json_type_name(type), ")")));
}

static zx_value json_new_object(zx_value self, JsonType type) {
  zx_value token = type.token;
  if (type.kind == TY_MAP && !gdx_from_program(token)) {
    return zxv_object();
  }
  return zxv_method1(self, "newInstance", token);
}

static zx_value json_parse_number(JsonType type, zx_value text);

static zx_value json_map_key(zx_value name, const JsonMap *map) {
  int whole = !strcmp(map->name, UTIL "IntMap");
  if (!whole && strcmp(map->name, UTIL "LongMap")) {
    return name;
  }
  JsonType type = {whole ? TY_INT : TY_LONG, zxv_null(), zxv_undefined(), zxv_null(),
                   1};
  zx_value number = json_parse_number(type, name);
  if (u_is_undefined(number)) {
    zxv_throw(zxv_record("name", zxv_string("NumberFormatException"), "message",
                         json_join("For input string: \"", name, "\"")));
  }
  return number;
}

static void json_load_map(zx_value self, zx_value map, zx_value element, zx_value data,
                          const JsonMap *form) {
  zx_value child = json_child(data);
  if (form->element) {
    element = zxv_string(form->element);
  }
  if (form->form == MAP_VALUES) {
    for (child = zxv_method1(data, "getChild", zxv_string("values")); !u_is_null(child);
         child = u_get(child, "next")) {
      zxv_method1(map, "add",
                  form->element ? zxv_method0(child, "asInt")
                                : json_load(self, element, zxv_null(), child));
    }
    return;
  }
  for (; !u_is_null(child); child = u_get(child, "next")) {
    zx_value value = json_load(self, element, zxv_null(), child);
    zxv_method2(map, "put", json_map_key(u_get(child, "name"), form),
                form->element ? gdx_unbox(value) : value);
  }
}

static zx_value json_load_object(zx_value self, JsonType type, zx_value element,
                                 zx_value data) {
  zx_value held = json_row_value(self, "_serializers", type), object, child;
  if (!u_is_null(held)) {
    return gdx_invoke(held, "read", zxv_list(self, data, type.token));
  }
  if (json_scalar_type(type) || json_is_enum(type)) {
    return zxv_method3(self, "readValue", zxv_string("value"), type.token, data);
  }
  object = json_new_object(self, type);
  if (json_serializable(object)) {
    gdx_invoke(object, "read", zxv_list(self, data));
    return object;
  }
  const JsonMap *map = json_map_of(object);
  if (map) {
    json_load_map(self, object, element, data, map);
    return object;
  }
  if (type.kind == TY_MAP || json_is_map(object)) {
    int java = json_is_map(object);
    for (child = json_child(data); !u_is_null(child); child = u_get(child, "next")) {
      zx_value name = u_get(child, "name");
      if (zxv_equal(name, u_get(self, "_typeName"))) {
        continue;
      }
      zx_value held = json_load(self, element, zxv_null(), child);
      if (java) {
        gdx_invoke(object, "put", zxv_list(name, held));
      } else {
        zxv_set(object, name, held);
      }
    }
    return object;
  }
  zxv_method2(self, "readFields", object, data);
  return object;
}

/* A field tells its array class as byte[] or String[], and Java calls it [B. */
static zx_value json_array_class(zx_value token) {
  static const char *const names[] = {"int",   "float", "long", "double",
                                      "short", "byte",  "char", "boolean"};
  int count = zxv_is_string(token) ? zxv_length(token) : 0;
  if (count < 3 || zxv_char_code(token, count - 1) != ']') {
    return token;
  }
  zx_value part = json_array_class(zxv_units(token, 0, count - 2));
  for (int i = 0; i < u_count(names); i++) {
    if (u_is(part, names[i])) {
      return zxv_concat(zxv_string("["), zxv_units(zxv_string("IFJDSBCZ"), i, 1));
    }
  }
  if (zxv_char_code(part, 0) == '[') {
    return zxv_concat(zxv_string("["), part);
  }
  int kind = json_plain_kind(part);
  return zxv_concat(
      zxv_concat(zxv_string("[L"), kind < 0 ? part : json_kind_token(kind)),
      zxv_string(";"));
}

static zx_value json_load_list(zx_value self, JsonType type, zx_value element,
                               zx_value data) {
  zx_value child = json_child(data), out;
  int queue = json_type_is(type, UTIL "Queue");
  if (type.kind == TY_ANY || type.kind == TY_OBJECT) {
    out = zxv_call0(zxv_import("./collections.c", "Array"));
  } else if (queue || json_type_is(type, UTIL "Array")) {
    out = json_new_object(self, type);
  } else if (gdx_from_program(type.token) && json_is_collection(type)) {
    zx_value made = type.token;
    if (!u_is_function(u_get(made, "create"))) {
      made = json_ask("find", zxv_string("java.util.ArrayList")); /* An interface. */
    }
    out = json_new_object(self, json_type(made));
  } else if (type.kind == TY_ARRAY || type.kind == TY_LIST) {
    out = zxv_array();
    element = u_is_null(element) ? type.part : element;
    for (; !u_is_null(child); child = u_get(child, "next")) {
      zx_value item = json_load(self, element, zxv_null(), child);
      u_push(out, json_type(element).primitive ? gdx_unbox(item) : item);
    }
    return type.kind == TY_ARRAY ? gdx_typed_array(json_array_class(type.token), out)
                                 : out;
  } else {
    json_no_value(data, type);
    return zxv_null();
  }
  for (; !u_is_null(child); child = u_get(child, "next")) {
    gdx_invoke(out, queue ? "addLast" : "add",
               zxv_list(json_load(self, element, zxv_null(), child)));
  }
  return out;
}

static zx_value json_load_number(JsonType type, zx_value data) {
  static const struct {
    JsonKind kind;
    const char *read;
  } reads[] = {{TY_ANY, "asFloat"},     {TY_FLOAT, "asFloat"},
               {TY_INT, "asInt"},       {TY_LONG, "asLong"},
               {TY_DOUBLE, "asDouble"}, {TY_NUMBER, "asDouble"},
               {TY_STRING, "asString"}, {TY_SHORT, "asShort"},
               {TY_BYTE, "asByte"},     {TY_CHAR, "asChar"}};

  for (int i = 0; i < u_count(reads); i++) {
    if (reads[i].kind == type.kind) {
      return gdx_invoke(data, reads[i].read, zxv_array());
    }
  }
  return zxv_undefined();
}

/* Integer.valueOf and the other parsers take the whole text or nothing. */
static zx_value json_parse_number(JsonType type, zx_value text) {
  uint64_t bits = 0;
  if (type.kind == TY_LONG) {
    return gdx_parse_long(text, &bits) ? gdx_long_value(bits) : zxv_undefined();
  }
  double value = 0, limit = type.kind == TY_INT     ? 2147483648.0
                            : type.kind == TY_SHORT ? 32768
                                                    : 128;
  int whole = type.kind == TY_INT || type.kind == TY_SHORT || type.kind == TY_BYTE,
      count = zxv_length(text);
  for (int i = 0; whole && i < count; i++) {
    int c = zxv_char_code(text, i);
    if (!((c >= '0' && c <= '9') || (!i && count > 1 && (c == '-' || c == '+')))) {
      return zxv_undefined();
    }
  }
  if (!count || !gdx_parse_real(text, 0, count, 0, &value) ||
      (whole && (value >= limit || value < -limit))) {
    return zxv_undefined();
  }
  return zxv_number(type.kind == TY_FLOAT ? (float)value : value);
}

static zx_value json_load_text(zx_value self, JsonType type, zx_value text,
                               zx_value data) {
  zx_value out = zxv_undefined();
  if (type.kind == TY_ANY || type.kind == TY_STRING) {
    return text;
  }
  if (type.kind == TY_BOOL) {
    return zxv_boolean(u_is(zxv_method0(text, "toLowerCase"), "true"));
  }
  if (type.kind == TY_CHAR) {
    return zxv_number(zxv_char_code(text, 0));
  }
  if (json_scalar_type(type)) {
    out = json_parse_number(type, text);
  } else if (type.kind == TY_CLASS && json_is_enum(type)) {
    zx_value values = json_enum_values(type);
    for (int i = 0; i < zxv_length(values); i++) {
      if (zxv_equal(json_enum_text(self, u_at(values, i)), text)) {
        return u_at(values, i);
      }
    }
  }
  if (u_is_undefined(out)) {
    json_no_value(data, type);
  }
  return out;
}

static zx_value json_named_type(zx_value self, zx_value name) {
  zx_value type = zxv_method1(self, "getClass", name);
  if (!u_is_null(type)) {
    return type;
  }
  type = json_type_named(name);
  if (u_is_undefined(type)) {
    zxv_throw(
        zxv_record("name", zxv_string("SerializationException"), "message",
                   zxv_string(""), "cause",
                   zxv_record("name", zxv_string("ReflectionException"), "message",
                              zxv_concat(zxv_string("Class not found: "), name))));
  }
  return type;
}

static zx_value json_plain_call(zx_value type, zx_value args) {
  return u_is_function(type) ? zxv_call0(type) : zxv_null();
}

/* An array, a text or a number in place of an object still goes to read(). */
static int json_type_serial(zx_value self, JsonType type) {
  zx_value sample = json_prototype(self, type);
  if (u_is_null(sample) && !u_is_undefined(type.info)) {
    sample = zxv_protect(zxv_bind(json_plain_call, u_get(type.info, "class")));
    sample = zxv_truth(u_at(sample, 0)) ? u_at(sample, 1) : zxv_null();
  }
  return !u_is_null(sample) && json_serializable(sample);
}

/* A number as Json gives it to a Java program: an object of its class. */
static zx_value json_boxed(JsonKind kind, zx_value value) {
  return zxv_is_number(value) || gdx_is_long(value)
             ? gdx_boxed(zxv_string(json_names[kind == TY_ANY ? TY_FLOAT : kind]),
                         value)
             : value;
}

static zx_value json_load(zx_value self, zx_value token, zx_value element,
                          zx_value data) {
  zx_value tag = u_get(self, "_typeName"), name = zxv_null(), object, held;
  if (u_is_null(data) || u_is_undefined(data)) {
    return zxv_null();
  }
  element = u_is_undefined(element) ? zxv_null() : element;
  JsonType type = json_type(token);
  held = u_get(self, "_lookup");
  if (!u_is_undefined(held) && type.kind != TY_STRING &&
      json_test_is(data, "isString")) {
    return zxv_call2(held, zxv_method0(data, "asString"), type.token);
  }
  if (json_test_is(data, "isObject")) {
    if (!u_is_null(tag)) {
      name = zxv_method2(data, "getString", tag, zxv_null());
    }
    if (!u_is_null(name)) {
      type = json_type(json_named_type(self, name));
    }
    if (type.kind == TY_ANY) {
      held = u_get(self, "_default");
      return u_is_null(held)
                 ? data
                 : gdx_invoke(held, "read", zxv_list(self, data, zxv_null()));
    }
    if (u_is_null(tag) || !json_is_collection(type)) {
      return json_load_object(self, type, element, data);
    }
    data = zxv_method1(data, "get", zxv_string("items"));
    if (u_is_null(data)) {
      json_stop(json_join("Unable to convert object to collection: null (",
                          json_type_name(type), ")"));
    }
  }
  if (type.kind != TY_ANY) {
    held = json_row_value(self, "_serializers", type);
    if (!u_is_null(held)) {
      return gdx_invoke(held, "read", zxv_list(self, data, type.token));
    }
    if (type.kind == TY_CLASS && !json_is_enum(type) && json_type_serial(self, type)) {
      object = json_new_object(self, type);
      gdx_invoke(object, "read", zxv_list(self, data));
      return object;
    }
  }
  if (json_test_is(data, "isArray")) {
    return json_load_list(self, type, element, data);
  }
  if (json_test_is(data, "isNumber")) {
    object = json_load_number(type, data);
    if (!u_is_undefined(object)) {
      return json_boxed(type.kind, object);
    }
  } else if (json_test_is(data, "isBoolean")) {
    if (type.kind == TY_ANY || type.kind == TY_BOOL) {
      return zxv_method0(data, "asBoolean");
    }
  } else if (!json_test_is(data, "isString")) {
    return zxv_null();
  }
  zx_value text = zxv_method0(data, "asString");
  if (!json_test_is(data, "isString")) {
    data = zxv_call1(zxv_import("./records.c", "JsonValue"), text);
  }
  return json_boxed(type.kind, json_load_text(self, type, text, data));
}

/* A field that starts as null does not say its type: the text decides. */
static zx_value json_load_type(zx_value object, zx_value field, zx_value child) {
  zx_value now = zxv_get(object, field);
  JsonType type = json_type_of(now);
  zx_value known = json_declares(json_type_of(object), field, 0);
  if (!u_is_null(known)) {
    return known;
  }
  int own = u_is_undefined(u_get(object, "__gdxConcreteClass")) &&
            u_is_undefined(u_get(object, "$javaClass"));
  if (zxv_is_number(now) || (type.kind == TY_ANY && json_test_is(child, "isNumber"))) {
    return zxv_string(own ? "double" : "float");
  }
  if (type.kind == TY_ARRAY && zxv_length(now) && zxv_is_number(u_at(now, 0))) {
    return zxv_string(own ? "double[]" : "float[]");
  }
  return type.token;
}

static zx_value json_load_body(zx_value list, zx_value args) {
  zx_value self = u_at(list, 0), object = u_at(list, 1), field = u_at(list, 2),
           child = u_at(list, 4), type = json_load_type(object, field, child),
           tag = u_get(self, "_typeName"),
           value = json_load(self, type, u_at(list, 3), child);
  if (gdx_is_long(value) && !u_is_null(tag) && json_test_is(child, "isObject") &&
      json_type(type).kind == TY_OBJECT) {
    value = gdx_boxed(zxv_method2(child, "getString", tag, zxv_null()), value);
  }
  zxv_set(object, field, json_type(type).primitive ? gdx_unbox(value) : value);
  return zxv_undefined();
}

static void json_load_field(zx_value self, zx_value object, zx_value field,
                            zx_value element, zx_value child) {
  JsonType type = json_type_of(object);
  if (u_is_null(element) || u_is_undefined(element)) {
    element = json_element(self, type, field);
  }
  json_guard(zxv_bind(json_load_body, zxv_list(self, object, field, element, child)),
             child, field, type);
}

static zx_value json_underscored(zx_value name) {
  zx_value out = zxv_string("");
  for (int i = 0; i < zxv_length(name); i++) {
    out = zxv_concat(out, zxv_char_code(name, i) == ' ' ? zxv_string("_")
                                                        : zxv_units(name, i, 1));
  }
  return out;
}

/* Reads CHILD into the field of a hash table that has its name. */
static int json_load_row(zx_value self, zx_value rows, zx_value child) {
  for (int i = 0; zxv_is_array(rows) && i < zxv_length(rows); i++) {
    zx_value row = u_at(rows, i);
    if (zxv_equal(u_at(row, 0), u_get(child, "name"))) {
      zx_value value = json_load(self, u_at(row, 1), zxv_null(), child);
      zxv_set(row, zxv_number(2),
              json_type(u_at(row, 1)).primitive ? gdx_unbox(value) : value);
      return 1;
    }
  }
  return 0;
}

static void json_load_fields(zx_value self, zx_value object, zx_value data) {
  JsonType type = json_type_of(object);
  zx_value rows = json_table_rows(object);
  int drop = zxv_truth(u_get(self, "_ignoreDeprecated")) &&
             !zxv_truth(u_get(self, "_readDeprecated"));
  for (zx_value child = json_child(data); !u_is_null(child);
       child = u_get(child, "next")) {
    zx_value name = u_get(child, "name"),
             field = json_stored(object, json_underscored(name));
    if (json_load_row(self, rows, child)) {
      continue;
    }
    if (!json_is_field(object, field)) {
      if (zxv_equal(name, u_get(self, "_typeName")) ||
          zxv_truth(u_get(self, "_ignoreUnknown")) ||
          zxv_truth(zxv_method2(self, "ignoreUnknownField", object, child))) {
        continue;
      }
      zx_value error = zxv_record(
          "name", zxv_string("SerializationException"), "message",
          zxv_concat(zxv_string("Field not found: "), json_place(name, type)));
      zxv_throw(json_add_place(error, zxv_method0(child, "trace")));
    }
    if (!drop || !json_ignored(self, type, field)) {
      json_load_field(self, object, field, zxv_null(), child);
    }
  }
  if (!u_is_undefined(rows)) {
    zxv_method2(zxv_import("./services.c", "services"), "tableRead", object, rows);
  }
}
#endif
