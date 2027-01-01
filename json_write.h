#ifndef GDX_JSON_WRITE_H
#define GDX_JSON_WRITE_H

/* Json of libGDX 1.14.2 (Apache-2.0): objects to text. */
#define UTIL "com.badlogic.gdx.utils."

static zx_value json_place(zx_value field, JsonType type) {
  return zxv_concat(field, json_join(" (", json_type_name(type), ")"));
}

/* Adds a place to the message of a failure, and wraps any other failure. */
static zx_value json_add_place(zx_value error, zx_value place) {
  zx_value name = u_is_object(error) ? u_get(error, "name") : zxv_null();
  if (!zxv_is_string(name) || !u_is(name, "SerializationException")) {
    error = zxv_record("name", zxv_string("SerializationException"), "message",
                       zxv_string(""), "cause", error);
  }
  zx_value text = u_get(error, "message");
  if (u_is_undefined(u_get(error, "_traced"))) {
    u_set(error, "_traced", zxv_boolean(1));
    text = zxv_concat(text, zxv_string(zxv_length(text) ? "\nSerialization trace:"
                                                        : "Serialization trace:"));
  }
  u_set(error, "message", zxv_concat(text, zxv_concat(zxv_string("\n"), place)));
  return error;
}

/* Calls CALL; a failure says which FIELD of TYPE it came from. */
static zx_value json_guard(zx_value call, zx_value child, zx_value field,
                           JsonType type) {
  zx_value done = zxv_protect(call), error = u_at(done, 1);
  if (zxv_truth(u_at(done, 0))) {
    return error;
  }
  zx_value name = u_is_object(error) ? u_get(error, "name") : zxv_null();
  if (!u_is_null(child) &&
      !(zxv_is_string(name) && u_is(name, "SerializationException"))) {
    error = json_add_place(error, zxv_method0(child, "trace"));
  }
  zxv_throw(json_add_place(error, json_place(field, type)));
  return zxv_null();
}

/* A small table with a class as its key. */
static zx_value json_row(zx_value self, const char *table, JsonType type, int make) {
  zx_value rows = u_get(self, table), key = type.token;
  for (int i = 0; i < zxv_length(rows); i++) {
    zx_value row = u_at(rows, i);
    if (json_same_type(json_type(u_get(row, "type")), type)) {
      return row;
    }
  }
  if (!make) {
    return zxv_null();
  }
  if (type.kind == TY_CLASS && !u_is_undefined(type.info)) {
    key = u_get(type.info, "class");
  }
  zx_value row = zxv_record("type", key);
  u_push(rows, row);
  return row;
}

static zx_value json_row_value(zx_value self, const char *table, JsonType type) {
  zx_value row = json_row(self, table, type, 0);
  return u_is_null(row) ? row : u_get(row, "value");
}

static zx_value json_make_call(zx_value token, zx_value args) {
  return json_make(json_type(token));
}

/* The object that a class starts as, which gives the types of its fields and the
 * values that need no writing. */
static zx_value json_prototype(zx_value self, JsonType type) {
  zx_value row = json_row(self, "_prototypes", type, 1);
  if (u_is_undefined(u_get(row, "value"))) {
    zx_value made = zxv_protect(zxv_bind(json_make_call, type.token));
    u_set(row, "value", zxv_truth(u_at(made, 0)) ? u_at(made, 1) : zxv_null());
  }
  return u_get(row, "value");
}

/* What the app said about a field: its element type, and if it is deprecated. */
static zx_value json_notes(zx_value self, JsonType type, zx_value field, int make) {
  zx_value row = json_row(self, "_notes", type, make), notes;
  if (u_is_null(row)) {
    return row;
  }
  if (u_is_undefined(u_get(row, "fields"))) {
    u_set(row, "fields", zxv_object());
  }
  notes = zxv_get(u_get(row, "fields"), field);
  if (u_is_undefined(notes) || u_is_function(notes)) {
    if (!make) {
      return zxv_null();
    }
    notes = zxv_record("element", zxv_null(), "deprecated", zxv_boolean(0));
    zxv_set(u_get(row, "fields"), field, notes);
  }
  return notes;
}

static int json_ignored(zx_value self, JsonType type, zx_value field) {
  zx_value notes = json_notes(self, type, field, 0);
  return !u_is_null(notes) && zxv_truth(u_get(notes, "deprecated"));
}

/* Fields of this package whose first value does not show the class that Java declares
 * for them or for their items. */
#define JSON_PARTICLES "com.badlogic.gdx.graphics.g3d.particles."

static const struct {
  const char *owner, *field, *type, *element;
} json_declared[] = {{JSON_PARTICLES "ParticleEffect", "controllers", UTIL "Array",
                      JSON_PARTICLES "ParticleController"},
                     {JSON_PARTICLES "batches.BillboardParticleBatch.Config", "mode",
                      JSON_PARTICLES "ParticleShader.AlignMode", NULL}};

#define JSON_SCENE "com.badlogic.gdx.scenes.scene2d."

static int json_ends(zx_value text, const char *end) {
  int count = strlen(end), size = zxv_length(text);
  return size >= count &&
         zxv_equal(zxv_units(text, size - count, count), zxv_string(end));
}

/* What a widget style holds in a field that starts empty. */
static zx_value json_style_type(JsonType type, zx_value field) {
  if (type.kind != TY_CLASS || u_is_undefined(type.info)) {
    return zxv_null();
  }
  zx_value owner = u_get(type.info, "name");
  if (!json_ends(owner, "Style") ||
      zxv_as_number(zxv_method1(owner, "indexOf", zxv_string(JSON_SCENE "ui."))) != 0 ||
      json_ends(field, "OffsetX") || json_ends(field, "OffsetY") ||
      json_ends(field, "Width")) {
    return zxv_null();
  }
  return zxv_string(json_ends(field, "olor") ? "com.badlogic.gdx.graphics.Color"
                    : json_ends(field, "font") || json_ends(field, "Font")
                        ? "com.badlogic.gdx.graphics.g2d.BitmapFont"
                    : u_is(field, "scrollStyle") ? JSON_SCENE
                        "ui.ScrollPane.ScrollPaneStyle"
                    : u_is(field, "listStyle") ? JSON_SCENE "ui.List.ListStyle"
                    : u_is(field, "label")     ? JSON_SCENE "ui.Label.LabelStyle"
                                               : JSON_SCENE "utils.Drawable");
}

static zx_value json_declares(JsonType type, zx_value field, int element) {
  if (type.kind == TY_CLASS && u_is_object(type.token)) {
    /* A Java class literal carries the declared types of its fields. */
    zx_value types = u_get(type.token, element ? "elementTypes" : "fieldTypes");
    zx_value known = u_is_object(types) ? zxv_get(types, field) : zxv_undefined();
    if (zxv_is_string(known) || u_is_object(known)) {
      return known;
    }
  }
  for (int i = 0; i < u_count(json_declared); i++) {
    const char *name = element ? json_declared[i].element : json_declared[i].type;
    if (name && zxv_equal(field, zxv_string(json_declared[i].field)) &&
        json_type_is(type, json_declared[i].owner)) {
      return zxv_string(name);
    }
  }
  return element ? zxv_null() : json_style_type(type, field);
}

static zx_value json_element(zx_value self, JsonType type, zx_value field) {
  zx_value notes = json_notes(self, type, field, 0);
  return u_is_null(notes) ? json_declares(type, field, 1) : u_get(notes, "element");
}

/* Fields of this package that start with an underscore are its own state. */
static int json_is_field(zx_value object, zx_value name) {
  int count = zxv_length(name), first = count ? zxv_char_code(name, 0) : 0;
  zx_value value = zxv_get(object, name);
  if (u_is_function(value) || u_is_undefined(value) || first == '$' || first == '[') {
    return 0;
  }
  return first != '_' || (u_is_undefined(u_get(object, "__gdxConcreteClass")) &&
                          !(count > 1 && zxv_char_code(name, 1) == '_'));
}

/* A Java class that hides a field of a base class stores it as name$Class. */
static zx_value json_java_name(zx_value object, zx_value field) {
  int count = zxv_length(field), end = 1;
  while (end < count && zxv_char_code(field, end) != '$') {
    end++;
  }
  return end < count && !u_is_undefined(u_get(object, "$javaClass"))
             ? zxv_units(field, 0, end)
             : field;
}

static zx_value json_stored(zx_value object, zx_value name) {
  if (u_is_undefined(u_get(object, "$javaClass"))) {
    return name;
  }
  zx_value keys = zxv_keys(object);
  for (int i = zxv_length(keys) - 1; i >= 0; i--) {
    zx_value key = u_at(keys, i);
    if (json_is_field(object, key) && zxv_equal(json_java_name(object, key), name)) {
      return key;
    }
  }
  return name;
}

static zx_value json_fields(zx_value self, zx_value object) {
  zx_value keys = zxv_keys(object), out = zxv_array(),
           list = zxv_call0(zxv_import("./collections.c", "Array"));
  for (int i = 0; i < zxv_length(keys); i++) {
    if (json_is_field(object, u_at(keys, i))) {
      zxv_method1(list, "add", u_at(keys, i));
    }
  }
  zxv_method2(self, "sortFields", json_type_of(object).token, list);
  for (int i = 0; i < u_num(list, "size"); i++) {
    u_push(out, u_at(u_get(list, "items"), i));
  }
  return out;
}

static int json_equal(zx_value a, zx_value b) {
  if (u_is_null(a) || u_is_null(b)) {
    return u_is_null(a) && u_is_null(b);
  }
  if (zxv_equal(a, b)) {
    return 1;
  }
  if (zxv_is_array(a) && zxv_is_array(b)) {
    int same = zxv_length(a) == zxv_length(b);
    for (int i = 0; same && i < zxv_length(a); i++) {
      same = json_equal(u_at(a, i), u_at(b, i));
    }
    return same;
  }
  return u_is_object(a) && u_is_object(b) && u_is_function(u_get(a, "equals")) &&
         zxv_truth(gdx_invoke(a, "equals", zxv_list(b)));
}

static zx_value json_writer(zx_value self) {
  zx_value writer = u_get(self, "_writer");
  if (u_is_null(writer)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  return writer;
}

static int json_enum_value(zx_value value) {
  return u_is_object(value) && (!u_is_undefined(u_get(value, "__enum")) ||
                                !u_is_undefined(u_get(value, "$ordinal")));
}

static zx_value json_enum_text(zx_value self, zx_value value) {
  return gdx_invoke(value, zxv_truth(u_get(self, "_enumNames")) ? "name" : "toString",
                    zxv_array());
}

static zx_value json_key_text(zx_value self, zx_value value) {
  if (json_enum_value(value)) {
    return json_enum_text(self, value);
  }
  if (u_is_object(value) && u_is_function(u_get(value, "toString"))) {
    return gdx_invoke(value, "toString", zxv_array());
  }
  return zxv_to_string(value);
}

static void json_open(zx_value self, JsonType actual, JsonType known) {
  zxv_method0(json_writer(self), "object");
  if (!json_same_type(actual, known)) {
    zxv_method1(self, "writeType", actual.token);
  }
}

static void json_shut(zx_value self) {
  zxv_method0(json_writer(self), "pop");
}

static void json_write(zx_value self, zx_value value, zx_value known, zx_value element);

static void json_name(zx_value self, zx_value name) {
  zxv_method1(json_writer(self), "name", name);
}

static zx_value json_next(zx_value each) {
  zx_value more = u_get(each, "hasNext");
  if (!u_is_function(more)) {
    return zxv_truth(more) ? gdx_invoke(each, "next", zxv_array()) : zxv_undefined();
  }
  return zxv_truth(gdx_invoke(each, "hasNext", zxv_array()))
             ? gdx_invoke(each, "next", zxv_array())
             : zxv_undefined();
}

static void json_write_items(zx_value self, zx_value each, zx_value element) {
  zx_value item;
  zxv_method0(json_writer(self), "array");
  while (!u_is_undefined(item = json_next(each))) {
    json_write(self, item, element, zxv_null());
  }
  json_shut(self);
}

static void json_write_list(zx_value self, zx_value value, JsonType actual,
                            zx_value known, zx_value element, const char *name) {
  JsonType wanted = json_type(known);
  if (wanted.kind != TY_ANY && !json_same_type(wanted, actual) &&
      !u_is(gdx_info_simple(actual.info), name)) {
    zx_value text = zxv_string(u_is(zxv_string(name), "Array") ? "Serialization of an "
                                                               : "Serialization of a ");
    text = zxv_concat(text, json_join(name, zxv_string(""),
                                      " other than the known type is not "
                                      "supported.\nKnown type: class "));
    text = zxv_concat(text, json_type_name(wanted));
    json_stop(zxv_concat(
        text, json_join("\nActual type: class ", json_type_name(actual), "")));
  }
  zxv_method0(json_writer(self), "array");
  for (int i = 0; i < u_num(value, "size"); i++) {
    json_write(self, zxv_method1(value, "get", zxv_number(i)), element, zxv_null());
  }
  json_shut(self);
}

typedef enum { MAP_PAIRS, MAP_SLOTS, MAP_VALUES } JsonMapForm;

typedef struct {
  const char *name, *element;
  JsonMapForm form;
} JsonMap;

static const JsonMap json_maps[] = {{UTIL "ObjectMap", NULL, MAP_PAIRS},
                                    {UTIL "ObjectIntMap", "int", MAP_PAIRS},
                                    {UTIL "ObjectFloatMap", "float", MAP_PAIRS},
                                    {UTIL "ObjectSet", NULL, MAP_VALUES},
                                    {UTIL "IntMap", NULL, MAP_PAIRS},
                                    {UTIL "LongMap", NULL, MAP_PAIRS},
                                    {UTIL "IntSet", "int", MAP_VALUES},
                                    {UTIL "ArrayMap", NULL, MAP_SLOTS}};

static const JsonMap *json_map_of(zx_value value) {
  for (int i = 0; i < u_count(json_maps); i++) {
    if (json_value_is(value, json_maps[i].name)) {
      return &json_maps[i];
    }
  }
  return NULL;
}

static zx_value json_side(zx_value entry, const char *name, const char *method) {
  return u_is_function(u_get(entry, method)) ? gdx_invoke(entry, method, zxv_array())
                                             : u_get(entry, name);
}

static void json_write_map(zx_value self, zx_value value, JsonType actual,
                           zx_value known, zx_value element, const JsonMap *map) {
  zx_value each, entry;
  if (u_is_null(known)) {
    known = zxv_string(map ? map->name : "HashMap");
  }
  json_open(self, actual, json_type(known));
  if (map && map->element) {
    element = zxv_string(map->element);
  }
  if (map && map->form == MAP_VALUES) {
    json_name(self, zxv_string("values"));
    json_write_items(self, gdx_invoke(value, "iterator", zxv_array()), element);
  } else if (map && map->form == MAP_SLOTS) {
    for (int i = 0; i < u_num(value, "size"); i++) {
      zx_value at = zxv_number(i);
      json_name(self, json_key_text(self, zxv_method1(value, "getKeyAt", at)));
      json_write(self, zxv_method1(value, "getValueAt", at), element, zxv_null());
    }
  } else {
    each = gdx_invoke(value, map ? "entries" : "entrySet", zxv_array());
    if (!map) {
      each = gdx_invoke(each, "iterator", zxv_array());
    }
    while (!u_is_undefined(entry = json_next(each))) {
      json_name(self, json_key_text(self, json_side(entry, "key", "getKey")));
      json_write(self, json_side(entry, "value", "getValue"), element, zxv_null());
    }
  }
  json_shut(self);
}

/* A plain array has no element type here: plain values stand alone, and any other
 * object says its class unless the element type is given. */
static void json_write_array(zx_value self, zx_value value, zx_value part) {
  zxv_method0(json_writer(self), "array");
  for (int i = 0; i < zxv_length(value); i++) {
    zx_value item = u_at(value, i);
    JsonType type = json_type_of(item);
    json_write(self, item,
               u_is_null(part) && json_scalar_type(type) ? type.token : part,
               zxv_null());
  }
  json_shut(self);
}

static void json_write_enum(zx_value self, zx_value value, JsonType actual,
                            zx_value known) {
  zx_value text = json_enum_text(self, value);
  if (u_is_null(u_get(self, "_typeName")) || json_same_type(json_type(known), actual)) {
    zxv_method1(json_writer(self), "value", text);
    return;
  }
  json_open(self, actual, json_type(zxv_null()));
  json_name(self, zxv_string("value"));
  zxv_method1(json_writer(self), "value", text);
  json_shut(self);
}

static void json_write_object(zx_value self, zx_value value, JsonType actual,
                              zx_value known, zx_value element) {
  zx_value held = json_row_value(self, "_serializers", actual);
  const JsonMap *map = json_map_of(value);
  if (json_serializable(value)) {
    json_open(self, actual, json_type(known));
    gdx_invoke(value, "write", zxv_list(self));
    json_shut(self);
  } else if (!u_is_null(held)) {
    gdx_invoke(held, "write", zxv_list(self, value, known));
  } else if (json_value_is(value, UTIL "Array")) {
    json_write_list(self, value, actual, known, element, "Array");
  } else if (json_value_is(value, UTIL "Queue")) {
    json_write_list(self, value, actual, known, element, "Queue");
  } else if (zxv_is_array(value)) {
    json_write_array(self, value, u_is_null(element) ? json_type(known).part : element);
  } else if (json_is_list(value)) {
    zx_value each = gdx_invoke(value, "iterator", zxv_array());
    if (actual.kind != TY_LIST && !u_is_null(u_get(self, "_typeName")) &&
        !json_same_type(json_type(known), actual)) {
      json_open(self, actual, json_type(known));
      json_name(self, zxv_string("items"));
      json_write_items(self, each, element);
      json_shut(self);
    } else {
      json_write_items(self, each, element);
    }
  } else if (map || json_is_map(value)) {
    json_write_map(self, value, actual, known, element, map);
  } else if (json_enum_value(value)) {
    json_write_enum(self, value, actual, known);
  } else {
    json_open(self, actual, json_type(known));
    zxv_method1(self, "writeFields", value);
    json_shut(self);
  }
}

/* A float is written with the digits that Java gives it. */
static void json_write_plain(zx_value writer, zx_value value, JsonKind kind) {
  zx_value box = gdx_box_class(value);
  int character = gdx_is_character(value);
  if (kind == TY_CHAR && zxv_is_number(value)) {
    value = zxv_record("$box", zxv_string("Character"), "v", value);
    character = 1;
  }
  if (character ||
      (!u_is_undefined(box) && (u_is(box, "Double") || u_is(box, "Float")))) {
    zxv_method1(writer, "value", value);
    return;
  }
  value = gdx_unbox(value);
  double number = zxv_is_number(value) ? zxv_as_number(value) : 0;
  if (number != trunc(number) && json_number_kind(number) == TY_FLOAT) {
    zxv_method1(writer, "json", gdx_float_text((float)number));
  } else {
    zxv_method1(writer, "value", value);
  }
}

static void json_write(zx_value self, zx_value value, zx_value known,
                       zx_value element) {
  zx_value writer = json_writer(self);
  if (u_is_null(value) || u_is_undefined(value)) {
    zxv_method1(writer, "value", zxv_null());
    return;
  }
  known = u_is_undefined(known) ? zxv_null() : known;
  element = u_is_undefined(element) ? zxv_null() : element;
  JsonType declared = json_type(known);
  if (json_scalar_type(declared)) {
    json_write_plain(writer, value, declared.kind);
    return;
  }
  JsonType actual = json_type_of(value);
  if (json_scalar_type(actual)) {
    json_open(self, actual, json_type(zxv_null()));
    json_name(self, zxv_string("value"));
    json_write(self, value, actual.token, zxv_null());
    json_shut(self);
    return;
  }
  json_write_object(self, value, actual, known, element);
}

/* The type that a field was declared with, as far as its values show it. */
static zx_value json_field_type(zx_value start, zx_value value) {
  JsonType now = json_type_of(value), first = json_type_of(start);
  if (json_scalar_type(now) || (first.kind != TY_ANY && json_same_type(first, now))) {
    return now.token;
  }
  return zxv_null();
}

static zx_value json_field_body(zx_value list, zx_value args) {
  zx_value self = u_at(list, 0), value = zxv_get(u_at(list, 1), u_at(list, 2));
  json_name(self, u_at(list, 3));
  zx_value known = json_declares(json_type_of(u_at(list, 1)), u_at(list, 2), 0);
  json_write(self, value,
             u_is_null(known) ? json_field_type(u_at(list, 5), value) : known,
             u_at(list, 4));
  return zxv_undefined();
}

static void json_write_field(zx_value self, zx_value object, zx_value field,
                             zx_value name, zx_value element) {
  JsonType type = json_type_of(object);
  zx_value first = json_prototype(self, type), start = zxv_null();
  if (!json_is_field(object, field)) {
    json_stop(zxv_concat(zxv_string("Field not found: "), json_place(field, type)));
  }
  if (u_is_null(element) || u_is_undefined(element)) {
    element = json_element(self, type, field);
  }
  if (!u_is_null(first)) {
    start = zxv_get(first, field);
  }
  json_guard(
      zxv_bind(json_field_body, zxv_list(self, object, field, name, element, start)),
      zxv_null(), field, type);
}

/* The fields of an IntIntMap, IntFloatMap, ObjectLongMap or LongSet, which Json knows
 * only as objects with a hash table. Undefined for anything else. */
static zx_value json_table_rows(zx_value object) {
  if (u_is_undefined(u_get(object, "__gdxMapKind")) &&
      u_is_undefined(u_get(object, "__gdxSetKind"))) {
    return zxv_undefined();
  }
  zx_value services = zxv_import("./services.c", "services");
  return zxv_method1(services, "tableRows", object);
}

static void json_write_table(zx_value self, zx_value rows, zx_value first) {
  zx_value start = u_is_object(first) ? json_table_rows(first) : zxv_undefined();
  for (int i = 0; i < zxv_length(rows); i++) {
    zx_value row = u_at(rows, i), value = u_at(row, 2);
    if (u_is_undefined(start) || !json_equal(value, u_at(u_at(start, i), 2))) {
      json_name(self, u_at(row, 0));
      json_write(self, value, u_at(row, 1), zxv_null());
    }
  }
}

static void json_write_fields(zx_value self, zx_value object) {
  JsonType type = json_type_of(object);
  zx_value names = json_fields(self, object), first = json_prototype(self, type),
           rows = json_table_rows(object);
  int skip = zxv_truth(u_get(self, "_usePrototypes")) && !u_is_null(first),
      drop = zxv_truth(u_get(self, "_ignoreDeprecated"));
  if (!u_is_undefined(rows)) {
    json_write_table(self, rows, skip ? first : zxv_null());
    return;
  }
  for (int i = 0; i < zxv_length(names); i++) {
    zx_value field = u_at(names, i);
    if ((drop && json_ignored(self, type, field)) ||
        (skip && json_equal(zxv_get(object, field), zxv_get(first, field)))) {
      continue;
    }
    json_write_field(self, object, field, json_java_name(object, field), zxv_null());
  }
}
#endif
