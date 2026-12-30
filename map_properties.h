#ifndef GDX_MAP_PROPERTIES_H
#define GDX_MAP_PROPERTIES_H
#include "map_templates.h"

/* Properties, and the classes of a Tiled project that give them their defaults. */
static zx_value map_properties_new(void) {
  return zxv_call0(zxv_import("./contracts.c", "MapProperties"));
}

static void map_put(zx_value properties, zx_value name, zx_value value) {
  zxv_method2(properties, "put", name, value);
}

static void map_put_named(zx_value properties, const char *name, zx_value value) {
  map_put(properties, zxv_string(name), value);
}

static zx_value map_cast(zx_value name, zx_value value, zx_value type) {
  if (file_absent(type) || u_is(type, "string") || u_is(type, "file")) {
    return value;
  }
  if (u_is(type, "int")) {
    return zxv_number(map_int(value));
  }
  if (u_is(type, "float")) {
    return zxv_number(map_real(value));
  }
  if (u_is(type, "bool")) {
    return zxv_boolean(json_same_case(value, zxv_string("true")));
  }
  if (u_is(type, "color")) {
    return map_color_value(value);
  }
  zx_value text = zxv_concat(zxv_to_string(name), zxv_string(", given : "));
  map_fail("Wrong type given for property ", zxv_concat(text, type),
           ", supported : string, file, bool, int, float, color");
  return zxv_null();
}

static zx_value map_parse_id(zx_value value, zx_value args) {
  return zxv_number(map_int(value));
}

/* An object may come later in the file, so it is looked up at the end. */
static void map_put_object(zx_value self, zx_value properties, zx_value name,
                           zx_value value) {
  zx_value id = zxv_protect(zxv_bind(map_parse_id, value));
  if (!zxv_truth(u_at(id, 0))) {
    file_fail("GdxRuntimeException",
              zxv_concat(zxv_string("Error parsing property [\" + name + \"] of type "
                                    "\"object\" with value: ["),
                         zxv_concat(zxv_to_string(value), zxv_string("]"))),
              u_at(id, 1));
  }
  zxv_append(map_need(u_get(self, "_later")), zxv_list(properties, name, u_at(id, 1)));
}

static void map_project(zx_value self, zx_value path) {
  zx_value classes = zxv_object();
  u_set(self, "_classes", classes);
  if (file_absent(path) || !zxv_length(zxv_method0(path, "trim"))) {
    return;
  }
  zx_value file = gdx_invoke(self, "resolve", zxv_list(path)),
           reader = zxv_call0(zxv_import("./records.c", "JsonReader")),
           types = node_child(zxv_method1(reader, "parse", file), "propertyTypes");
  if (u_is_null(types)) {
    return;
  }
  zx_value all = node_items(types, NULL);
  for (int i = 0; i < zxv_length(all); i++) {
    zx_value type = u_at(all, i);
    if (!u_is(node_text(type, "type", zxv_undefined()), "class")) {
      continue;
    }
    zx_value name = node_text(type, "name", zxv_undefined()),
             items = node_items(node_child(type, "members"), NULL),
             members = zxv_array();
    for (int k = 0; k < zxv_length(items); k++) {
      zx_value item = u_at(items, k);
      zxv_append(members,
                 zxv_record("name", node_text(item, "name", zxv_undefined()), "type",
                            node_text(item, "type", zxv_undefined()), "kind",
                            node_text(item, "propertyType", zxv_null()), "value",
                            node_child(item, "value")));
    }
    if (zxv_length(members)) {
      zxv_set(classes, name, members);
    }
  }
}

static void map_class_values(zx_value self, zx_value name, zx_value properties,
                             zx_value given);

/* One member of a class: given by the map, or else its default. */
static void map_member(zx_value self, zx_value properties, zx_value member,
                       zx_value given) {
  zx_value name = u_get(member, "name"), type = u_get(member, "type");
  zx_value source = u_is_null(given) ? u_get(member, "value") : given;
  if (u_is(type, "class")) {
    zx_value nested = map_properties_new(), kind = u_get(member, "kind");
    map_put_named(nested, "type", kind);
    map_put(properties, name, nested);
    map_class_values(self, kind, nested, source);
    return;
  }
  zx_value value = node_is_json(map_need(source))
                       ? zxv_method0(source, "asString")
                       : zxv_method2(source, "getAttribute", zxv_string("value"),
                                     zxv_method0(source, "getText"));
  if (u_is(type, "object")) {
    map_put_object(self, properties, name, value);
  } else {
    map_put(properties, name, map_cast(name, value, type));
  }
}

static zx_value map_given(zx_value from, zx_value name) {
  if (file_absent(from)) {
    return zxv_null();
  }
  if (node_is_json(from)) {
    return zxv_method1(from, "get", name);
  }
  zx_value all =
      zxv_method1(from, "getChildrenByNameRecursively", zxv_string("property"));
  for (int i = 0; i < u_num(all, "size"); i++) {
    zx_value property = zxv_method1(all, "get", zxv_number(i));
    if (zxv_equal(name, node_text(property, "name", zxv_undefined()))) {
      return property;
    }
  }
  return zxv_null();
}

static void map_class_values(zx_value self, zx_value name, zx_value properties,
                             zx_value given) {
  zx_value classes = u_get(self, "_classes");
  if (u_is_null(classes)) {
    map_fail("No class information loaded to support class properties. Did you set the "
             "'projectFilePath' parameter?",
             zxv_string(""), "");
  }
  if (!zxv_length(zxv_keys(classes))) {
    map_fail(
        "No class information available. Did you set the correct Tiled project path "
        "in the 'projectFilePath' parameter?",
        zxv_string(""), "");
  }
  zx_value members = file_absent(name) ? zxv_undefined() : zxv_get(classes, name);
  if (u_is_undefined(members)) {
    map_fail("There is no class with name '", name, "' in given Tiled project file.");
  }
  for (int i = 0; i < zxv_length(members); i++) {
    zx_value member = u_at(members, i);
    map_member(self, properties, member, map_given(given, u_get(member, "name")));
  }
}

static void map_class_defaults(zx_value self, zx_value name, zx_value properties) {
  zx_value classes = u_get(self, "_classes");
  if (u_is_null(classes)) {
    zxv_method2(
        u_get(zxv_import("./services.c", "services"), "app"), "log",
        zxv_string("TiledMapLoader"),
        zxv_string("WARN: There is at least one property of type class or an "
                   "object with a class defined. Use the 'projectFilePath' "
                   "parameter to correctly load the default values of a class."));
    u_set(self, "_classes", zxv_object());
    return;
  }
  zx_value members = u_is_null(name) ? zxv_undefined() : zxv_get(classes, name);
  if (u_is_undefined(members)) {
    return;
  }
  for (int i = 0; i < zxv_length(members); i++) {
    zx_value member = u_at(members, i);
    if (!zxv_truth(zxv_method1(properties, "containsKey", u_get(member, "name")))) {
      map_member(self, properties, member, zxv_null());
    }
  }
}

static void map_read_properties(zx_value self, zx_value properties, zx_value element) {
  if (u_is_null(element)) {
    return;
  }
  int json = node_is_json(element);
  if (json && !u_is(u_get(element, "name"), "properties")) {
    return;
  }
  zx_value items = node_items(element, "property");
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value item = u_at(items, i), name = node_text(item, "name", zxv_null()),
             type = node_text(item, "type", zxv_null()),
             value = json ? node_text(item, "value", zxv_null())
                          : node_text(item, "value", zxv_method0(item, "getText"));
    if (json && u_is_null(value) && !u_is(type, "class")) {
      value = zxv_method0(item, "asString");
    }
    if (json) {
      map_need(type);
    }
    if (u_is(type, "object")) {
      map_put_object(self, properties, name, value);
    } else if (u_is(type, "class")) {
      zx_value nested = map_properties_new(),
               kind = node_text(item, "propertytype", zxv_undefined());
      map_put_named(nested, "type", kind);
      map_put(properties, name, nested);
      map_class_values(self, kind, nested,
                       node_child(item, json ? "value" : "properties"));
    } else {
      map_put(properties, name, map_cast(name, value, type));
    }
  }
}
#endif
