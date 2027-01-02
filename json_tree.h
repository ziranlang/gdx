#ifndef GDX_JSON_TREE_H
#define GDX_JSON_TREE_H
#include "json_scalar.h"

/* JsonValue is an intrusive doubly linked tree. In particular, removing an
 * entry keeps its old links visible, while replacing it clears all three. */
static zx_value json_find(zx_value self, zx_value key, int ignore_case) {
  zx_value child = u_get(self, "child");
  if (zxv_is_number(key)) {
    int index = gdx_i32(zxv_as_number(key));
    if (index == u_num(self, "size") - 1) {
      return u_get(self, "last");
    }
    while (!u_is_null(child) && index > 0) {
      child = u_get(child, "next");
      index--;
    }
  } else {
    while (!u_is_null(child)) {
      zx_value name = u_get(child, "name");
      if (!u_is_null(name) &&
          (ignore_case ? json_same_case(name, key) : zxv_equal(name, key))) {
        break;
      }
      child = u_get(child, "next");
    }
  }
  return child;
}

static void json_unnamed(zx_value value) {
  gdx_raise_with("IllegalStateException", "An object child requires a name: ",
                 gdx_invoke(value, "toString", zxv_array()));
}

static void json_link(zx_value parent, zx_value value, int front) {
  if (json_kind(parent) == JV_OBJECT && u_is_null(u_get(value, "name"))) {
    json_unnamed(value);
  }
  zx_value edge = u_get(parent, front ? "child" : "last");
  u_set(value, "parent", parent);
  u_set(value, "prev", front ? zxv_null() : edge);
  u_set(value, "next", front ? edge : zxv_null());
  if (u_is_null(edge)) {
    u_set(parent, front ? "last" : "child", value);
  } else {
    u_set(edge, front ? "prev" : "next", value);
  }
  u_set(parent, front ? "child" : "last", value);
  u_number(parent, "size", u_num(parent, "size") + 1);
}

static void json_splice(zx_value parent, zx_value child, zx_value replacement) {
  zx_value prev = u_get(child, "prev"), next = u_get(child, "next");
  int remove = u_is_null(replacement);
  if (u_is_null(parent)) {
    json_error(remove ? "IllegalStateException" : "NullPointerException");
  }
  if (zxv_equal(u_get(parent, "last"), child)) {
    u_set(parent, "last", remove ? prev : replacement);
  }
  if (u_is_null(prev)) {
    u_set(parent, "child", remove ? next : replacement);
  } else {
    u_set(prev, "next", remove ? next : replacement);
  }
  if (!u_is_null(next)) {
    u_set(next, "prev", remove ? prev : replacement);
  }
  if (remove) {
    u_number(parent, "size", u_num(parent, "size") - 1);
    return;
  }
  u_set(replacement, "parent", parent);
  u_set(replacement, "next", next);
  u_set(replacement, "prev", prev);
  u_set(child, "next", zxv_null());
  u_set(child, "prev", zxv_null());
  u_set(child, "parent", zxv_null());
}

static zx_value json_iterator_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), entry = u_get(self, "entry");
  int op = u_int(binding, 1);
  if (op == 0) {
    return zxv_boolean(!u_is_null(entry));
  }
  if (op == 1) {
    u_set(self, "current", entry);
    if (u_is_null(entry)) {
      json_error("NoSuchElementException");
    }
    u_set(self, "entry", u_get(entry, "next"));
    return entry;
  }
  if (op == 2) {
    zx_value item = u_get(self, "current");
    if (u_is_null(item)) {
      record_null();
    }
    json_splice(u_get(item, "parent"), item, zxv_null());
    return zxv_undefined();
  }
  return self;
}

static zx_value json_iterator(zx_value self) {
  zx_value iter = zxv_object();
  u_set(iter, "entry", u_is_null(self) ? zxv_null() : u_get(self, "child"));
  u_set(iter, "current", zxv_null());

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {"hasNext", "next", "remove", "iterator"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], json_iterator_method, i, 0);
    }
    gdx_identify(shared, JSON_ITERATOR_NAME);
  }
  zxv_set_prototype(iter, shared);

  return iter;
}

static zx_value json_iterator_new(zx_value context, zx_value args) {
  return json_iterator(u_at(args, 0));
}

static zx_value json_trace(zx_value self) {
  zx_value parent = u_get(self, "parent");
  if (u_is_null(parent)) {
    return zxv_string(json_kind(self) == JV_ARRAY    ? "[]"
                      : json_kind(self) == JV_OBJECT ? "{}"
                                                     : "");
  }
  zx_value text = json_trace(parent);
  if (json_kind(parent) == JV_ARRAY) {
    int index = 0;
    text = zxv_concat(text, zxv_string("["));
    for (zx_value v = u_get(parent, "child"); !u_is_null(v); v = u_get(v, "next")) {
      if (zxv_equal(v, self)) {
        text = zxv_concat(text, zxv_to_string(zxv_number(index)));
        break;
      }
      index++;
    }
    return zxv_concat(text, zxv_string("]"));
  }
  zx_value name = u_get(self, "name");
  if (u_is_null(name)) {
    record_null();
  }
  text = zxv_concat(text, zxv_string("."));
  if (zxv_as_number(zxv_method1(name, "indexOf", zxv_string("."))) < 0) {
    return zxv_concat(text, name);
  }
  text = zxv_concat(text, zxv_string("\""));
  for (int i = 0; i < zxv_length(name); i++) {
    if (zxv_char_code(name, i) == '"') {
      text = zxv_concat(text, zxv_string("\\"));
    }
    text = zxv_concat(text, zxv_units(name, i, 1));
  }
  return zxv_concat(text, zxv_string("\""));
}

static zx_value json_render(zx_value self, zx_value output, int nested) {
  int kind = json_kind(self);
  if (kind >= JV_STRING) {
    if (!nested) {
      return json_convert(self, J_STRING, zxv_null());
    }
    if (kind == JV_STRING) {
      return zxv_method1(output, "quoteValue", u_get(self, "stringValue"));
    }
    if (kind == JV_NULL) {
      return zxv_string("null");
    }
    if (kind == JV_LONG) {
      return zxv_to_string(u_get(self, "longValue"));
    }
    if (kind == JV_DOUBLE) {
      double value = u_num(self, "doubleValue");
      return value == trunc(value) && fabs(value) < 9223372036854775807.0
                 ? zxv_to_string(gdx_long_value((uint64_t)(int64_t)value))
                 : gdx_double_text(value);
    }
    return json_convert(self, J_STRING, zxv_null());
  }
  zx_value text = zxv_string(kind == JV_ARRAY ? "[" : "{");
  for (zx_value v = u_get(self, "child"); !u_is_null(v); v = u_get(v, "next")) {
    if (kind == JV_OBJECT) {
      text = zxv_concat(text, zxv_method1(output, "quoteName", u_get(v, "name")));
      text = zxv_concat(text, zxv_string(":"));
    }
    text = zxv_concat(text, json_render(v, output, 1));
    if (!u_is_null(u_get(v, "next"))) {
      text = zxv_concat(text, zxv_string(","));
    }
  }
  return zxv_concat(text, zxv_string(kind == JV_ARRAY ? "]" : "}"));
}

#include "json_pretty.h"

enum {
  JT_GET,
  JT_IGNORE,
  JT_REQUIRE,
  JT_HAS,
  JT_CHILD,
  JT_HAS_CHILD,
  JT_ITER,
  JT_REMOVE,
  JT_REPLACE,
  JT_SET_CHILD,
  JT_ADD,
  JT_FIRST,
  JT_NAME,
  JT_NEXT,
  JT_PREV,
  JT_SET,
  JT_NULL,
  JT_TYPE,
  JT_SET_TYPE,
  JT_NAME_EQUAL,
  JT_EQUAL,
  JT_EMPTY,
  JT_NOT_EMPTY,
  JT_TRACE,
  JT_JSON
};

static zx_value json_edit(zx_value binding, zx_value args) {
  zx_value node = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), n = zxv_length(args);
  if (op == JT_ITER) {
    return json_iterator(n ? json_find(node, first, 0) : node);
  }
  if (op == JT_REMOVE && !n) {
    json_splice(u_get(node, "parent"), node, zxv_null());
    return zxv_undefined();
  }
  if (op <= JT_REMOVE) {
    zx_value v = json_find(node, first, op == JT_IGNORE);
    if (op == JT_REQUIRE && u_is_null(v)) {
      json_missing(zxv_is_number(first) ? "Child not found with index: "
                                        : "Child not found with name: ",
                   first);
    }
    if (op == JT_REMOVE && !u_is_null(v)) {
      json_splice(node, v, zxv_null());
    }
    if ((op == JT_CHILD || op == JT_HAS_CHILD) && !u_is_null(v)) {
      v = u_get(v, "child");
    }
    if (op == JT_HAS || op == JT_HAS_CHILD) {
      return zxv_boolean(!u_is_null(v));
    }
    return v;
  }
  if (op == JT_REPLACE) {
    if (u_is_null(first)) {
      record_null();
    }
    json_splice(u_get(node, "parent"), node, first);
  } else if (op <= JT_FIRST) {
    zx_value v = n == 2 ? u_at(args, 1) : first;
    if (n == 2 && u_is_null(first)) {
      gdx_raise("IllegalArgumentException", "name cannot be null.", 0, 0, 0);
    }
    if (u_is_null(v)) {
      record_null();
    }
    if (n == 2) {
      u_set(v, "name", first);
    }
    if (op == JT_SET_CHILD) {
      zx_value name = u_get(v, "name");
      if (u_is_null(name)) {
        json_unnamed(v);
      }
      zx_value current = json_find(node, name, 0);
      if (!u_is_null(current)) {
        json_splice(node, current, v);
        return zxv_undefined();
      }
    }
    json_link(node, v, op == JT_FIRST);
  } else if (op <= JT_PREV) {
    u_set(node, op == JT_NAME ? "name" : op == JT_NEXT ? "next" : "prev", first);
  } else if (op == JT_SET || op == JT_NULL) {
    json_scalar(node, op == JT_NULL ? zxv_null() : first,
                n > 1 ? u_at(args, 1) : zxv_null());
  } else if (op == JT_TYPE) {
    return u_get(node, "valueType");
  } else if (op == JT_SET_TYPE) {
    if (u_is_null(first)) {
      gdx_raise("IllegalArgumentException", "type cannot be null.", 0, 0, 0);
    }
    u_set(node, "valueType", first);
  } else if (op == JT_NAME_EQUAL) {
    return zxv_boolean(zxv_equal(u_get(node, "name"), first));
  } else if (op == JT_EQUAL) {
    return zxv_boolean(zxv_equal(json_convert(node, J_STRING, zxv_null()), first));
  } else if (op == JT_EMPTY) {
    return zxv_boolean(u_num(node, "size") == 0);
  } else if (op == JT_NOT_EMPTY) {
    return zxv_boolean(u_num(node, "size") > 0);
  } else if (op == JT_TRACE) {
    return json_trace(node);
  } else if (op == JT_JSON) {
    if (!u_is_object(u_at(args, 1))) {
      return json_render(node, first, 0);
    }
    zxv_method1(u_at(args, 1), "write", json_render(node, first, 1));
  }
  return zxv_undefined();
}

static zx_value json_read(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int mode = u_int(binding, 1), target = u_int(binding, 2);
  if (mode == 0) {
    return json_convert(self, target, zxv_null());
  }
  if (mode == 1) {
    if (json_kind(self) != JV_ARRAY) {
      gdx_raise_with("IllegalStateException",
                     "Value is not an array: ", json_kind_name(self));
    }
    zx_value array = zxv_array();
    for (zx_value v = u_get(self, "child"); !u_is_null(v); v = u_get(v, "next")) {
      u_push(array, json_convert(v, target, self));
    }
    return array;
  }
  zx_value member = json_find(self, u_at(args, 0), 0);
  if (zxv_length(args) > 1 && (u_is_null(member) || json_kind(member) < JV_STRING ||
                               json_kind(member) == JV_NULL)) {
    return u_at(args, 1);
  }
  if (u_is_null(member)) {
    /* libGDX tells the name of the object, not the index. */
    int indexed = zxv_is_number(u_at(args, 0));
    json_missing(indexed ? "Indexed value not found: " : "Named value not found: ",
                 indexed ? u_get(self, "name") : u_at(args, 0));
  }
  return json_convert(member, target, zxv_null());
}

static zx_value json_test(zx_value binding, zx_value args) {
  int type = json_kind(u_at(binding, 0)), op = u_int(binding, 1);
  if (op == 7) {
    return zxv_boolean(type == JV_DOUBLE || type == JV_LONG);
  }
  if (op == 8) {
    return zxv_boolean(type >= JV_STRING);
  }
  return zxv_boolean(type == op);
}

static zx_value json_new(zx_value binding, zx_value args);

/* new JsonValue(double) and new JsonValue(double, String) */
static zx_value json_of_double(zx_value binding, zx_value args) {
  (void)binding;
  zx_value self = json_new(zxv_null(), zxv_list(zxv_null()));
  json_set_double(self, args);
  return self;
}

static zx_value json_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object(), first = u_at(args, 0);
  static const char *const links[] = {"name", "child", "parent",     "last",
                                      "next", "prev",  "stringValue"};
  for (int i = 0; i < u_count(links); i++) {
    u_set(self, links[i], zxv_null());
  }
  u_number(self, "size", 0);
  u_number(self, "longValue", 0);
  u_number(self, "doubleValue", 0);
  json_scalar(self, first, zxv_length(args) == 2 ? u_at(args, 1) : zxv_null());
  if (u_is_object(first) && !u_is_undefined(u_get(first, "valueType"))) {
    u_set(self, "name", u_get(first, "name"));
    for (zx_value child = u_get(first, "child"); !u_is_null(child);
         child = u_get(child, "next")) {
      json_link(self, json_new(binding, zxv_list(child)), 0);
    }
  }
  zx_value methods;
  if (gdx_class(self, "json", 0, &methods)) {
    static const char *const arrays[] = {
        "asStringArray",  "asFloatArray", "asDoubleArray", "asLongArray", "asIntArray",
        "asBooleanArray", "asByteArray",  "asShortArray",  "asCharArray"};
    static const char *const as[] = {"asString", "asFloat", "asDouble",
                                     "asLong",   "asInt",   "asBoolean",
                                     "asByte",   "asShort", "asChar"};
    static const char *const edit[] = {
        "get",          "getIgnoreCase", "require",  "has",     "getChild",
        "hasChild",     "iterator",      "remove",   "replace", "setChild",
        "addChild",     "addChildFirst", "setName",  "setNext", "setPrev",
        "set",          "setNull",       "type",     "setType", "nameEquals",
        "equalsString", "isEmpty",       "notEmpty", "trace",   "toJson"};
    static const char *const get[] = {"getString", "getFloat", "getDouble",
                                      "getLong",   "getInt",   "getBoolean",
                                      "getByte",   "getShort", "getChar"};
    static const char *const tests[] = {"isObject", "isArray",  "isString",
                                        "isDouble", "isLong",   "isBoolean",
                                        "isNull",   "isNumber", "isValue"};
    gdx_share_self(methods, "setDouble", json_set_double);
    gdx_share_self(methods, "prettyPrint", json_pretty);
    gdx_share_self(methods, "toString", json_description);
    for (int i = 0; i < u_count(edit); i++) {
      gdx_share(methods, edit[i], json_edit, i, 0);
    }
    for (int i = 0; i < u_count(tests); i++) {
      gdx_share(methods, tests[i], json_test, i, 0);
    }
    for (int i = 0; i < u_count(as); i++) {
      gdx_share(methods, as[i], json_read, 0, i);
      gdx_share(methods, arrays[i], json_read, 1, i);
      gdx_share(methods, get[i], json_read, 2, i);
    }
    gdx_identify(methods, JSON_VALUE_NAME);
  }

  return self;
}
#endif
