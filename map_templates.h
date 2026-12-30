#ifndef GDX_MAP_TEMPLATES_H
#define GDX_MAP_TEMPLATES_H
#include "map_source.h"

/* Objects made from a template: what the map says wins over the template. */
static zx_value template_element(zx_value name) {
  return zxv_call2(zxv_import("./records.c", "Element"), name, zxv_null());
}

static void template_attributes(zx_value into, zx_value from) {
  zx_value attributes = zxv_method0(from, "getAttributes");
  if (u_is_null(attributes)) {
    return;
  }
  zx_value names = zxv_method0(zxv_method0(attributes, "keys"), "toArray");
  for (int i = 0; i < u_num(names, "size"); i++) {
    zx_value name = zxv_method1(names, "get", zxv_number(i));
    zxv_method2(into, "setAttribute", name, zxv_method1(attributes, "get", name));
  }
}

static zx_value template_copy(zx_value from) {
  zx_value copy = template_element(zxv_method0(from, "getName"));
  template_attributes(copy, from);
  zx_value text = zxv_method0(from, "getText");
  if (!u_is_null(text)) {
    zxv_method1(copy, "setText", text);
  }
  return copy;
}

static zx_value json_node(zx_value value) {
  return zxv_call1(zxv_import("./records.c", "JsonValue"), value);
}

static zx_value json_node_of(const char *type) {
  return json_node(u_get(zxv_import("./contracts.c", "ValueType"), type));
}

/* A child of the same name gives way in place; a new one goes last. */
static void template_put(zx_value into, zx_value name, zx_value child) {
  zxv_method2(into, "setChild", name, child);
}

static zx_value template_properties(zx_value own, zx_value shared) {
  if (u_is_null(shared) || u_is_null(own)) {
    return u_is_null(shared) ? own : shared;
  }
  int json = node_is_json(own);
  zx_value merged =
      json ? json_node_of("array") : template_element(zxv_string("properties"));
  zx_value lists[] = {node_items(shared, "property"), node_items(own, "property")};
  for (int k = 0; k < 2; k++) {
    for (int i = 0; i < zxv_length(lists[k]); i++) {
      zx_value property = u_at(lists[k], i),
               name = node_text(property, "name", zxv_null());
      if (k && u_is_null(name) && json) {
        continue;
      }
      zx_value have = node_items(merged, "property");
      for (int j = 0; k && j < zxv_length(have); j++) {
        zx_value other = u_at(have, j);
        if (zxv_equal(name, node_text(other, "name", zxv_null()))) {
          zxv_method0(other, "remove");
          break;
        }
      }
      zxv_method1(merged, "addChild",
                  json ? json_node(property) : template_copy(property));
    }
  }
  return merged;
}

static zx_value template_merge_json(zx_value own, zx_value shared, int nested) {
  if (u_is_null(shared) || u_is_null(own)) {
    return u_is_null(shared) ? own : shared;
  }
  zx_value merged = json_node_of("object"), items = node_items(shared, NULL);
  for (int i = 0; i < zxv_length(items); i++) {
    zxv_method1(merged, "addChild", json_node(u_at(items, i)));
  }
  items = node_items(own, NULL);
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value child = u_at(items, i), name = u_get(child, "name");
    if (!nested && u_is(name, "properties")) {
      child = template_properties(child, node_child(shared, "properties"));
    } else if (!nested && u_is(name, "text")) {
      child = template_merge_json(child, node_child(shared, "text"), 1);
    } else {
      child = json_node(child);
    }
    template_put(merged, name, child);
  }
  return merged;
}

static zx_value template_merge_xml(zx_value own, zx_value shared) {
  if (u_is_null(shared) || u_is_null(own)) {
    return u_is_null(shared) ? own : shared;
  }
  zx_value merged = template_element(zxv_method0(shared, "getName"));
  template_attributes(merged, shared);
  template_attributes(merged, own);
  zx_value text = zxv_method0(own, "getText");
  if (u_is_null(text) || !zxv_length(text)) {
    text = zxv_method0(shared, "getText");
  }
  if (!u_is_null(text)) {
    zxv_method1(merged, "setText", text);
  }
  zx_value sides[] = {shared, own};
  for (int k = 0; k < 2; k++) {
    zx_value items = node_items(sides[k], NULL);
    for (int i = 0; i < zxv_length(items); i++) {
      zx_value tag = zxv_method0(u_at(items, i), "getName");
      if (!u_is_null(zxv_method1(merged, "getChildByName", tag))) {
        continue;
      }
      zx_value mine = zxv_method1(own, "getChildByName", tag),
               theirs = zxv_method1(shared, "getChildByName", tag);
      zxv_method1(merged, "addChild",
                  u_is(tag, "properties") ? template_properties(mine, theirs)
                                          : template_merge_xml(mine, theirs));
    }
  }
  return merged;
}

static zx_value map_parse(zx_value self, zx_value file) {
  return gdx_invoke(u_get(self, "_reader"), "parse", zxv_list(file));
}

static zx_value map_parse_bound(zx_value binding, zx_value args) {
  return map_parse(u_at(binding, 0), u_at(binding, 1));
}

/* A file that the map names. Its errors say which file it was. */
static zx_value map_parse_part(zx_value self, zx_value file, zx_value name,
                               const char *problem) {
  zx_value tried = zxv_protect(zxv_bind(map_parse_bound, zxv_list(self, file)));
  if (!zxv_truth(u_at(tried, 0))) {
    zx_value error = u_at(tried, 1);
    if (!strcmp(problem, "Error parsing external tileset: ") &&
        !u_is(u_get(error, "name"), "SerializationException")) {
      zxv_throw(error);
    }
    file_fail("GdxRuntimeException", zxv_concat(zxv_string(problem), name), error);
  }
  return u_at(tried, 1);
}

static zx_value map_template(zx_value self, zx_value own, zx_value map_file) {
  zx_value name = node_text(own, "template", zxv_undefined()),
           file = map_relative(map_file, name), cache = u_get(self, "_templates"),
           root = zxv_get(cache, name);
  if (u_is_undefined(root)) {
    root = map_parse_part(self, file, name, "Error parsing template file: ");
    zxv_set(cache, name, root);
  }
  zx_value shared = node_child(root, "object"), tileset = node_child(root, "tileset");
  int add = 0, json = node_is_json(own);
  if (!u_is_null(tileset)) {
    zx_value path = zxv_method0(
        map_relative(file, node_text(tileset, "source", zxv_undefined())), "path");
    zx_value first = zxv_get(u_get(self, "_sheets"), path);
    add = u_is_undefined(first) ? -1 : (int)zxv_as_number(first) - 1;
  }
  if (node_has(map_need(shared), "gid") && !node_has(own, "gid")) {
    zx_value gid = zxv_number(gdx_i32((double)node_need_int(shared, "gid") + add));
    if (json) {
      zxv_method2(own, "addChild", zxv_string("gid"), json_node(gid));
    } else {
      zxv_method2(own, "setAttribute", zxv_string("gid"), zxv_to_string(gid));
    }
  }
  return json ? template_merge_json(own, shared, 0) : template_merge_xml(own, shared);
}
#endif
