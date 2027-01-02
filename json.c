#include <math.h>
#include <string.h>
#include "value.h"
#include "type_registry.h"
#include "float_text.h"
#include "number_parse.h"
#include "integer_parse.h"
#define JSON_NAME "com.badlogic.gdx.utils.Json"
#include "json_class.h"
#include "json_write.h"
#include "json_load.h"

/* Json writes objects as text and reads them back. The fields of an object are the
 * values that it holds, in the order in which it got them. */
enum {
  JS_ADD_TAG,
  JS_GET_CLASS,
  JS_GET_TAG,
  JS_SET_SERIALIZER,
  JS_GET_SERIALIZER,
  JS_ELEMENT,
  JS_DEPRECATED,
  JS_SORT,
  JS_TO_JSON,
  JS_SET_WRITER,
  JS_WRITE_FIELDS,
  JS_WRITE_FIELD,
  JS_WRITE_VALUE,
  JS_OBJECT_START,
  JS_END,
  JS_ARRAY_START,
  JS_WRITE_TYPE,
  JS_FROM_JSON,
  JS_READ_FIELD,
  JS_READ_FIELDS,
  JS_IGNORE_UNKNOWN,
  JS_READ_VALUE,
  JS_COPY,
  JS_NEW,
  JS_PRETTY
};

typedef struct {
  const char *set, *get, *field;
} JsonOption;

static const JsonOption json_options[] = {
    {"setIgnoreUnknownFields", "getIgnoreUnknownFields", "_ignoreUnknown"},
    {"setIgnoreDeprecated", NULL, "_ignoreDeprecated"},
    {"setReadDeprecated", NULL, "_readDeprecated"},
    {"setOutputType", NULL, "_outputType"},
    {"setQuoteLongValues", NULL, "_quoteLong"},
    {"setEnumNames", NULL, "_enumNames"},
    {"setTypeName", NULL, "_typeName"},
    {"setDefaultSerializer", NULL, "_default"},
    {"setUsePrototypes", NULL, "_usePrototypes"},
    {"setSortFields", NULL, "_sortFields"},
    {"setReader", "getReader", "_reader"},
    {NULL, "getWriter", "_writer"}};

static zx_value json_option(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), field = u_at(binding, 1);
  if (zxv_truth(u_at(binding, 2))) {
    zxv_set(self, field, u_at(args, 0));
    return zxv_undefined();
  }
  return zxv_get(self, field);
}

static int json_is_token(zx_value value) {
  return !u_is_null(value) && !zxv_is_string(value) &&
         (u_is_function(value) ||
          (u_is_object(value) && (!u_is_undefined(u_get(value, "__gdxClass")) ||
                                  (u_is_function(u_get(value, "getName")) &&
                                   u_is_function(u_get(value, "isPrimitive"))))));
}

static zx_value json_text_sink(zx_value list, zx_value args) {
  u_push(list, zxv_to_string(u_at(args, 0)));
  return zxv_undefined();
}

static zx_value json_no_op(zx_value context, zx_value args) {
  return zxv_undefined();
}

static void json_stop_cause(zx_value message, zx_value cause) {
  zxv_throw(zxv_record("name", zxv_string("SerializationException"), "message", message,
                       "cause", cause));
}

static zx_value json_write_body(zx_value list, zx_value args) {
  json_write(u_at(list, 0), u_at(list, 1), u_at(list, 2), u_at(list, 3));
  return zxv_undefined();
}

static void json_to_writer(zx_value self, zx_value value, zx_value known,
                           zx_value element, zx_value sink) {
  zxv_method1(self, "setWriter", sink);
  zx_value done =
      zxv_protect(zxv_bind(json_write_body, zxv_list(self, value, known, element)));
  zxv_protect(u_get(u_get(self, "_writer"), "close"));
  u_set(self, "_writer", zxv_null());
  if (!zxv_truth(u_at(done, 0))) {
    zxv_throw(u_at(done, 1));
  }
}

static zx_value json_file_body(zx_value list, zx_value args) {
  json_to_writer(
      u_at(list, 0), u_at(list, 1), u_at(list, 2), u_at(list, 3),
      zxv_method2(u_at(list, 4), "writer", zxv_boolean(0), zxv_string("UTF-8")));
  return zxv_undefined();
}

static zx_value json_to_json(zx_value self, zx_value args) {
  int count = gdx_count(args);
  zx_value value = u_at(args, 0), last = count > 1 ? u_at(args, count - 1) : zxv_null();
  int file = u_is_object(last) && u_is_function(u_get(last, "writer")),
      sink = !file && u_is_object(last) && !json_is_token(last),
      given = count - file - sink;
  zx_value known = given > 1 ? u_at(args, 1) : json_type_of(value).token,
           element = given > 2 ? u_at(args, 2) : zxv_null();
  if (file) {
    zx_value done = zxv_protect(
        zxv_bind(json_file_body, zxv_list(self, value, known, element, last)));
    if (!zxv_truth(u_at(done, 0))) {
      json_stop_cause(
          json_join("Error writing file: ", zxv_method0(last, "toString"), ""),
          u_at(done, 1));
    }
    return zxv_undefined();
  }
  if (sink) {
    json_to_writer(self, value, known, element, last);
    return zxv_undefined();
  }
  zx_value parts = zxv_array(),
           text = zxv_record("write", zxv_bind(json_text_sink, parts), "flush",
                             zxv_bind(json_no_op, zxv_null()), "close",
                             zxv_bind(json_no_op, zxv_null()));
  json_to_writer(self, value, known, element, text);
  return zxv_method1(parts, "join", zxv_string(""));
}

static void json_set_writer(zx_value self, zx_value writer) {
  if (!json_value_is(writer, UTIL "JsonWriter")) {
    writer = zxv_call1(zxv_import("./records.c", "JsonWriter"), writer);
  }
  u_set(self, "_writer", writer);
  zxv_method1(writer, "setOutputType", u_get(self, "_outputType"));
  zxv_method1(writer, "setQuoteLongValues", u_get(self, "_quoteLong"));
}

static void json_write_call(zx_value self, zx_value args) {
  int count = zxv_length(args), at = 0;
  zx_value first = u_at(args, 0), known, element;
  if (count > 1 && zxv_is_string(first) && !json_is_token(u_at(args, 1))) {
    json_name(self, first);
    at = 1;
  }
  known = count > at + 1 ? u_at(args, at + 1) : json_type_of(u_at(args, at)).token;
  element = count > at + 2 ? u_at(args, at + 2) : zxv_null();
  json_write(self, u_at(args, at), known, element);
}

static zx_value json_parse_body(zx_value list, zx_value args) {
  zx_value self = u_at(list, 0);
  return json_load(self, u_at(list, 1), u_at(list, 2),
                   zxv_method1(u_get(self, "_reader"), "parse", u_at(list, 3)));
}

static zx_value json_from(zx_value self, zx_value args) {
  int count = zxv_length(args), part = count > 3 &&
                                       zxv_is_number(u_at(args, count - 1)) &&
                                       zxv_is_number(u_at(args, count - 2));
  int at = part ? count - 3 : count - 1;
  zx_value source = u_at(args, at), type = u_at(args, 0),
           element = at > 1 ? u_at(args, 1) : zxv_null();
  if (part) {
    return json_load(self, type, element,
                     zxv_method3(u_get(self, "_reader"), "parse", source,
                                 u_at(args, at + 1), u_at(args, at + 2)));
  }
  zx_value call = zxv_bind(json_parse_body, zxv_list(self, type, element, source));
  if (!u_is_object(source) || !u_is_function(u_get(source, "reader"))) {
    return zxv_call0(call);
  }
  zx_value done = zxv_protect(call);
  if (!zxv_truth(u_at(done, 0))) {
    json_stop_cause(
        json_join("Error reading file: ", zxv_method0(source, "toString"), ""),
        u_at(done, 1));
  }
  return u_at(done, 1);
}

static zx_value json_read_call(zx_value self, zx_value args) {
  int count = zxv_length(args);
  zx_value first = u_at(args, 0), data = u_at(args, count - 1), type = first,
           element = zxv_null(), other = zxv_null();
  if (count > 2 && zxv_is_string(first)) {
    type = u_at(args, 1);
    data = zxv_method1(data, "get", first);
    if (count == 4 && (json_is_token(u_at(args, 2)) || u_is_null(u_at(args, 2)))) {
      element = u_at(args, 2);
    } else if (count == 4) {
      other = u_at(args, 2);
    } else if (count > 4) {
      element = u_at(args, 2);
      other = u_at(args, 3);
    }
  } else {
    element = count > 2 ? u_at(args, 1) : element;
    other = count > 3 ? u_at(args, 2) : other;
  }
  return u_is_null(data) ? other : json_load(self, type, element, data);
}

static void json_field_call(zx_value self, int read, zx_value args) {
  int count = zxv_length(args) - read, at = 2;
  zx_value object = u_at(args, 0), field = u_at(args, 1), name = field,
           element = zxv_null();
  if (u_is_object(field)) {
    field = zxv_method0(field, "getName");
  }
  if (count > 2 && zxv_is_string(u_at(args, 2))) {
    name = u_at(args, 2);
    at = 3;
  }
  element = count > at ? u_at(args, at) : element;
  field = json_stored(object, field);
  if (!read) {
    json_write_field(self, object, field, name, element);
    return;
  }
  if (!json_is_field(object, field)) {
    json_stop(zxv_concat(zxv_string("Field not found: "),
                         json_place(field, json_type_of(object))));
  }
  zx_value child = zxv_method1(u_at(args, count), "get", name);
  if (!u_is_null(child)) {
    json_load_field(self, object, field, element, child);
  }
}

static void json_note(zx_value self, zx_value args, const char *key) {
  JsonType type = json_type(u_at(args, 0));
  zx_value field = u_at(args, 1), sample = json_prototype(self, type);
  field = u_is_null(sample) ? field : json_stored(sample, field);
  if (!u_is_null(sample) && !json_is_field(sample, field)) {
    json_stop(zxv_concat(zxv_string("Field not found: "), json_place(field, type)));
  }
  u_set(json_notes(self, type, field, 1), key, u_at(args, 2));
}

static void json_copy(zx_value self, zx_value from, zx_value to) {
  zx_value names = json_fields(self, from);
  for (int i = 0; i < zxv_length(names); i++) {
    zx_value field = u_at(names, i);
    if (!json_is_field(to, field)) {
      json_stop(zxv_concat(zxv_string("To object is missing field: "), field));
    }
    zxv_set(to, field, zxv_get(from, field));
  }
}

static zx_value json_pretty_call(zx_value self, zx_value args) {
  zx_value text = u_at(args, 0), form = u_at(args, 1);
  if (!zxv_is_string(text)) {
    text = zxv_method1(self, "toJson", text);
  }
  zx_value tree = zxv_method1(u_get(self, "_reader"), "parse", text);
  if (u_is_object(form)) {
    return zxv_method1(tree, "prettyPrint", form);
  }
  return zxv_method2(tree, "prettyPrint", u_get(self, "_outputType"),
                     u_is_undefined(form) ? zxv_number(0) : form);
}

static void json_add_tag(zx_value self, zx_value tag, zx_value token) {
  u_set(json_row(self, "_tags", json_type(token), 1), "value", tag);
  zxv_set(u_get(self, "_named"), tag, token);
}

static zx_value json_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), out;
  int count = zxv_length(args);
  switch (u_int(binding, 1)) {
  case JS_ADD_TAG:
    json_add_tag(self, first, u_at(args, 1));
    break;
  case JS_GET_CLASS:
    out = zxv_get(u_get(self, "_named"), first);
    return u_is_undefined(out) ? zxv_null() : out;
  case JS_GET_TAG:
    return json_row_value(self, "_tags", json_type(first));
  case JS_SET_SERIALIZER:
    u_set(json_row(self, "_serializers", json_type(first), 1), "value", u_at(args, 1));
    break;
  case JS_GET_SERIALIZER:
    return json_row_value(self, "_serializers", json_type(first));
  case JS_ELEMENT:
    json_note(self, args, "element");
    break;
  case JS_DEPRECATED:
    json_note(self, args, "deprecated");
    break;
  case JS_SORT:
    if (zxv_truth(u_get(self, "_sortFields"))) {
      zxv_method0(u_at(args, 1), "sort");
    }
    break;
  case JS_TO_JSON:
    return json_to_json(self, args);
  case JS_SET_WRITER:
    json_set_writer(self, first);
    break;
  case JS_WRITE_FIELDS:
    json_write_fields(self, first);
    break;
  case JS_WRITE_FIELD:
    json_field_call(self, 0, args);
    break;
  case JS_WRITE_VALUE:
    json_write_call(self, args);
    break;
  case JS_OBJECT_START:
    if (count == 1 || count == 3) {
      json_name(self, first);
    }
    zxv_method0(json_writer(self), "object");
    if (count > 1 && !json_same_type(json_type(u_at(args, count - 2)),
                                     json_type(u_at(args, count - 1)))) {
      zxv_method1(self, "writeType", u_at(args, count - 2));
    }
    break;
  case JS_END:
    json_shut(self);
    break;
  case JS_ARRAY_START:
    if (count) {
      json_name(self, first);
    }
    zxv_method0(json_writer(self), "array");
    break;
  case JS_WRITE_TYPE:
    if (!u_is_null(u_get(self, "_typeName"))) {
      out = zxv_method1(self, "getTag", first);
      zxv_method2(json_writer(self), "set", u_get(self, "_typeName"),
                  u_is_null(out) ? json_type_name(json_type(first)) : out);
    }
    break;
  case JS_FROM_JSON:
    return json_from(self, args);
  case JS_READ_FIELD:
    json_field_call(self, 1, args);
    break;
  case JS_READ_FIELDS:
    json_load_fields(self, first, u_at(args, 1));
    break;
  case JS_IGNORE_UNKNOWN:
    return zxv_boolean(0);
  case JS_READ_VALUE:
    return json_read_call(self, args);
  case JS_COPY:
    json_copy(self, first, u_at(args, 1));
    break;
  case JS_NEW:
    return json_make(json_type(first));
  case JS_PRETTY:
    return json_pretty_call(self, args);
  }
  return zxv_undefined();
}

static zx_value json_class_call(zx_value self, zx_value args) {
  return json_named_type(self, u_at(args, 0));
}

static zx_value json_new_json(zx_value context, zx_value args) {
  zx_value modes = zxv_import("./contracts.c", "OutputType"),
           self = zxv_record("_ignoreUnknown", zxv_boolean(0), "_ignoreDeprecated",
                             zxv_boolean(0), "_readDeprecated", zxv_boolean(0),
                             "_quoteLong", zxv_boolean(0), "_enumNames", zxv_boolean(1),
                             "_typeName", zxv_string("class"), "_default", zxv_null(),
                             "_usePrototypes", zxv_boolean(1), "_sortFields",
                             zxv_boolean(0), "_writer", zxv_null());
  u_set(self, "_outputType", gdx_count(args) ? u_at(args, 0) : u_get(modes, "minimal"));
  u_set(self, "_reader", zxv_call0(zxv_import("./records.c", "JsonReader")));
  u_set(self, "_named", zxv_object());
  static const char *const tables[] = {"_tags", "_serializers", "_prototypes",
                                       "_notes"};
  for (int i = 0; i < u_count(tables); i++) {
    u_set(self, tables[i], zxv_array());
  }
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *names[] = {
        "addClassTag",     "getClass",         "getTag",
        "setSerializer",   "getSerializer",    "setElementType",
        "setDeprecated",   "sortFields",       "toJson",
        "setWriter",       "writeFields",      "writeField",
        "writeValue",      "writeObjectStart", "writeObjectEnd",
        "writeArrayStart", "writeType",        "fromJson",
        "readField",       "readFields",       "ignoreUnknownField",
        "readValue",       "copyFields",       "newInstance",
        "prettyPrint"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], json_call, i, 0);
    }
    gdx_share_self(methods, "_named_class", json_class_call);
    gdx_share_again(methods, "writeArrayEnd", "writeObjectEnd");
    gdx_identify(methods, JSON_NAME);
  }
  zxv_set_prototype(self, methods);

  for (int i = 0; i < u_count(json_options); i++) {
    const JsonOption *option = &json_options[i];
    zx_value field = zxv_string(option->field);
    if (option->set) {
      u_set(self, option->set,
            zxv_bind(json_option, zxv_list(self, field, zxv_boolean(1))));
    }
    if (option->get) {
      u_set(self, option->get,
            zxv_bind(json_option, zxv_list(self, field, zxv_boolean(0))));
    }
  }
  return self;
}

static zx_value json_reader_only(zx_value context, zx_value args) {
  zx_value self = zxv_record("write", zxv_bind(json_no_op, zxv_null()));
  gdx_implement(self, JSON_NAME ".Serializer");
  return gdx_identify(self, JSON_NAME ".ReadOnlySerializer");
}

static void zx_module_init(void) {
  u_set(zxv_import("./records.c", "HttpRequestBuilder"), "json",
        json_new_json(zxv_null(), zxv_array()));
  zxv_type_source(
      "import type { JsonValue, JsonReader, JsonWriter, JsonStream, "
      "PrettyPrintSettings } from \"./records.c\";\n"
      "import type { OutputType } from \"./contracts.c\";\n"
      "import type { Array as GdxArray } from \"./collections.c\";\n"
      "/** Makes and writes the objects of one class. */\n"
      "export interface Serializer<T = any> { write(json: Json, object: T, knownType: "
      "any): void; read(json: Json, jsonData: any, type: any): T; }\n"
      "export declare const Serializer: object;\n"
      "/** Assign read() to make the objects of a class that is never written. */\n"
      "export interface ReadOnlySerializer<T = any> extends Serializer<T> {}\n"
      "export declare const ReadOnlySerializer: { new<T = any>(): "
      "ReadOnlySerializer<T> };\n"
      "/** An object that writes and reads its own fields. */\n"
      "export interface Serializable { write(json: Json): void; read(json: Json, "
      "jsonData: any): void; }\n"
      "export declare const Serializable: object;\n"
      "/** Writes objects as JSON and reads them back. A type is a class, or String, "
      "Number or Boolean. */\n"
      "export interface Json { setIgnoreUnknownFields(ignore: boolean): void; "
      "getIgnoreUnknownFields(): boolean; "
      "setIgnoreDeprecated(ignore: boolean): void; setReadDeprecated(read: boolean): "
      "void; setOutputType(type: OutputType): void; "
      "setQuoteLongValues(quote: boolean): void; setEnumNames(names: boolean): void; "
      "addClassTag(tag: string, type: any): void; "
      "getClass(tag: string): any; getTag(type: any): any; setTypeName(name: string | "
      "null): void; "
      "setDefaultSerializer(serializer: any): void; setSerializer(type: any, "
      "serializer: any): void; getSerializer(type: any): any; "
      "setUsePrototypes(use: boolean): void; setElementType(type: any, fieldName: "
      "string, elementType: any): void; "
      "setDeprecated(type: any, fieldName: string, deprecated: boolean): void; "
      "setSortFields(sort: boolean): void; "
      "sortFields(type: any, names: GdxArray<string>): void; "
      "toJson(object: any): string; toJson(object: any, knownType: any): string; "
      "toJson(object: any, knownType: any, elementType: any): string; "
      "toJson(object: any, knownType: any, elementType: any, writer: any): void; "
      "setWriter(writer: any): void; getWriter(): JsonWriter; setReader(reader: "
      "JsonReader): void; getReader(): JsonReader; "
      "writeFields(object: any): void; writeField(object: any, name: string, "
      "jsonName?: any, elementType?: any): void; "
      "writeValue(value: any, knownType?: any, elementType?: any): void; "
      "writeValue(name: string, value: any, knownType?: any, elementType?: any): void; "
      "writeObjectStart(name?: any, actualType?: any, knownType?: any): void; "
      "writeObjectEnd(): void; "
      "writeArrayStart(name?: string): void; writeArrayEnd(): void; writeType(type: "
      "any): void; "
      "fromJson(type: any, source: any): any; fromJson(type: any, elementType: any, "
      "source: any): any; "
      "fromJson(type: any, data: any, offset: number, length: number): any; "
      "fromJson(type: any, elementType: any, data: any, offset: number, length: "
      "number): any; "
      "readField(object: any, name: any, jsonData: any): void; readField(object: any, "
      "name: any, jsonName: any, jsonData: any): void; "
      "readField(object: any, name: any, jsonName: string, elementType: any, jsonData: "
      "any): void; "
      "readFields(object: any, jsonMap: any): void; ignoreUnknownField(object: any, "
      "value: any): boolean; "
      "readValue(type: any, jsonData: any): any; readValue(type: any, elementType: "
      "any, jsonData: any): any; "
      "readValue(name: any, type: any, elementType: any, jsonMap: any): any; "
      "readValue(name: string, type: any, elementType: any, defaultValue: any, "
      "jsonMap: any): any; "
      "copyFields(from: any, to: any): void; newInstance(type: any): any; "
      "prettyPrint(object: any): string; prettyPrint(object: any, settings: number | "
      "PrettyPrintSettings): string; }\n"
      "export declare const Json: { new(type?: OutputType): Json; readonly Serializer: "
      "typeof Serializer; "
      "readonly ReadOnlySerializer: typeof ReadOnlySerializer; readonly Serializable: "
      "typeof Serializable; };\n");
  zx_value type = zxv_bind(json_new_json, zxv_null()),
           serializer = gdx_register(zxv_object(), JSON_NAME ".Serializer",
                                     GDX_MEMBER | GDX_STATIC, NULL),
           readonly = gdx_register(zxv_bind(json_reader_only, zxv_null()),
                                   JSON_NAME ".ReadOnlySerializer",
                                   GDX_MEMBER | GDX_STATIC, JSON_NAME ".Serializer"),
           serializable = gdx_register(zxv_object(), JSON_NAME ".Serializable",
                                       GDX_MEMBER | GDX_STATIC, NULL);
  u_set(type, "Serializer", serializer);
  u_set(type, "ReadOnlySerializer", readonly);
  u_set(type, "Serializable", serializable);
  zxv_export("Json", gdx_register(type, JSON_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("Serializer", serializer);
  zxv_export("ReadOnlySerializer", readonly);
  zxv_export("Serializable", serializable);
}
