#ifndef GDX_XML_ELEMENT_H
#define GDX_XML_ELEMENT_H
#include "json_scalar.h"

/* Element keeps its live libGDX collections nullable until the first write. */
static zx_value xml_match(zx_value self, zx_value name, int recursive,
                          zx_value matches) {
  zx_value children = u_get(self, "children");
  int n = u_is_null(children) ? 0 : u_num(children, "size");
  for (int i = 0; i < n; i++) {
    zx_value child = zxv_method1(children, "get", zxv_number(i));
    if (zxv_equal(u_get(child, "name"), name)) {
      if (u_is_null(matches)) {
        return child;
      }
      zxv_method1(matches, "add", child);
    }
    if (recursive) {
      zx_value found = xml_match(child, name, 1, matches);
      if (!u_is_null(found)) {
        return found;
      }
    }
  }
  return zxv_null();
}

static zx_value xml_read(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), name = u_at(args, 0),
           attrs = u_get(self, "attributes");
  zx_value text = u_is_null(attrs) ? zxv_null() : zxv_method1(attrs, "get", name);
  if (u_is_null(text) && !u_int(binding, 2)) {
    zx_value child = xml_match(self, name, 0, zxv_null());
    if (!u_is_null(child)) {
      text = u_get(child, "text");
    }
  }
  if (u_is_null(text)) {
    if (zxv_length(args) > 1) {
      return u_at(args, 1);
    }
    zx_value text = zxv_concat(zxv_concat(zxv_string("Element "), u_get(self, "name")),
                               u_int(binding, 2)
                                   ? zxv_string(" doesn't have attribute: ")
                                   : zxv_string(" doesn't have attribute or child: "));
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                         zxv_concat(text, zxv_to_string(name))));
  }
  int type = u_int(binding, 1);
  if (type == J_INT) {
    return zxv_number(json_integer(text, J_INT));
  }
  if (type == J_BOOLEAN) {
    return zxv_boolean(json_same_case(text, zxv_string("true")));
  }
  if (type == J_FLOAT) {
    double value;
    if (!gdx_parse_real(text, 0, zxv_length(text), 1, &value)) {
      json_error("NumberFormatException");
    }
    return zxv_number(value);
  }
  return text;
}

static void xml_write(zx_value self, zx_value indent, zx_value parts) {
  zx_value name = zxv_to_string(u_get(self, "name")), attrs = u_get(self, "attributes"),
           children = u_get(self, "children"), text = u_get(self, "text");
  u_push(parts, indent);
  u_push(parts, zxv_string("<"));
  u_push(parts, name);
  if (!u_is_null(attrs)) {
    zx_value entries = zxv_method0(attrs, "entries");
    while (zxv_truth(zxv_method0(entries, "hasNext"))) {
      zx_value entry = zxv_method0(entries, "next");
      u_push(parts, zxv_string(" "));
      u_push(parts, u_get(entry, "key"));
      u_push(parts, zxv_string("=\""));
      u_push(parts, zxv_to_string(u_get(entry, "value")));
      u_push(parts, zxv_string("\""));
    }
  }
  int has_text = !u_is_null(text) && zxv_length(text) > 0;
  if (u_is_null(children) && !has_text) {
    u_push(parts, zxv_string("/>"));
    return;
  }
  u_push(parts, zxv_string(">\n"));
  zx_value inner = zxv_concat(indent, zxv_string("\t"));
  if (has_text) {
    u_push(parts, inner);
    u_push(parts, text);
    u_push(parts, zxv_string("\n"));
  }
  int n = u_is_null(children) ? 0 : u_num(children, "size");
  for (int i = 0; i < n; i++) {
    xml_write(zxv_method1(children, "get", zxv_number(i)), inner, parts);
    u_push(parts, zxv_string("\n"));
  }
  u_push(parts, indent);
  u_push(parts, zxv_string("</"));
  u_push(parts, name);
  u_push(parts, zxv_string(">"));
}

enum {
  XE_NAME,
  XE_ATTRIBUTES,
  XE_HAS,
  XE_ATTR,
  XE_COUNT,
  XE_CHILDREN,
  XE_CHILD,
  XE_ADD,
  XE_TEXT,
  XE_SET_TEXT,
  XE_REMOVE_CHILD,
  XE_REMOVE,
  XE_REPLACE,
  XE_PARENT,
  XE_FORMAT,
  XE_FIND,
  XE_EXISTS,
  XE_ALL,
  XE_DEEP_FIND,
  XE_DEEP_EXISTS,
  XE_DEEP_ALL
};

static zx_value xml_edit(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), arg = u_at(args, 0), other = u_at(args, 1);
  zx_value children = u_get(self, "children"), attrs = u_get(self, "attributes");
  int op = u_int(binding, 1);
  if (op == XE_NAME) {
    return u_get(self, "name");
  }
  if (op == XE_ATTRIBUTES) {
    return attrs;
  }
  if (op == XE_HAS) {
    return zxv_boolean(!u_is_null(attrs) &&
                       zxv_truth(zxv_method1(attrs, "containsKey", arg)));
  }
  if (op == XE_COUNT) {
    return u_is_null(children) ? zxv_number(0) : u_get(children, "size");
  }
  if (op == XE_CHILDREN) {
    return children;
  }
  if (op == XE_CHILD) {
    if (u_is_null(children)) {
      gdx_raise_with("GdxRuntimeException",
                     "Element has no children: ", u_get(self, "name"));
    }
    return zxv_method1(children, "get", arg);
  }
  if (op == XE_TEXT) {
    return u_get(self, "text");
  }
  if (op == XE_PARENT) {
    return u_get(self, "parent");
  }
  if (op == XE_FORMAT) {
    zx_value parts = zxv_array();
    xml_write(self, zxv_length(args) ? arg : zxv_string(""), parts);
    return zxv_method1(parts, "join", zxv_string(""));
  }
  if (op >= XE_FIND) {
    int deep = op >= XE_DEEP_FIND;
    if (op == XE_ALL || op == XE_DEEP_ALL) {
      zx_value matches = zxv_call0(zxv_import("./collections.c", "Array"));
      xml_match(self, arg, deep, matches);
      return matches;
    }
    zx_value child = xml_match(self, arg, deep, zxv_null());
    return op == XE_EXISTS || op == XE_DEEP_EXISTS ? zxv_boolean(!u_is_null(child))
                                                   : child;
  }
  if (op == XE_ATTR) {
    if (u_is_null(attrs)) {
      attrs = zxv_call1(zxv_import("./collections.c", "ObjectMap"), zxv_number(8));
      u_set(self, "attributes", attrs);
    }
    zxv_method2(attrs, "put", arg, other);
  } else if (op == XE_ADD) {
    if (u_is_null(arg)) {
      gdx_raise("IllegalArgumentException", "element cannot be null.", 0, 0, 0);
    }
    if (u_is_null(children)) {
      children = zxv_call1(zxv_import("./collections.c", "Array"), zxv_number(8));
      u_set(self, "children", children);
    }
    zxv_method1(children, "add", arg);
    u_set(arg, "parent", self);
  } else if (op == XE_SET_TEXT) {
    u_set(self, "text", arg);
  } else if (op == XE_REMOVE) {
    zx_value parent = u_get(self, "parent");
    if (u_is_null(parent)) {
      record_null();
    }
    zxv_method1(parent, "removeChild", self);
    u_set(self, "parent", zxv_null());
  } else if (op == XE_REMOVE_CHILD && !u_is_null(children)) {
    if (zxv_is_number(arg)) {
      arg = zxv_method1(children, "removeIndex", arg);
    } else if (!zxv_truth(zxv_method2(children, "removeValue", arg, zxv_boolean(1)))) {
      return zxv_undefined();
    }
    if (!u_is_null(arg)) {
      u_set(arg, "parent", zxv_null());
    }
  } else if (op == XE_REPLACE) {
    if (u_is_null(arg) || u_is_null(other)) {
      gdx_raise("IllegalArgumentException",
                u_is_null(arg) ? "child cannot be null."
                               : "replacement cannot be null.",
                0, 0, 0);
    }
    if (u_is_null(children)) {
      gdx_raise_with("GdxRuntimeException",
                     "Element has no children: ", u_get(self, "name"));
    }
    if (!zxv_truth(zxv_method3(children, "replaceFirst", arg, zxv_boolean(1), other))) {
      zx_value text =
          zxv_concat(u_get(self, "name"), zxv_string("' does not contain child: "));
      gdx_raise_with("GdxRuntimeException", "Element '",
                     zxv_concat(text, gdx_invoke(arg, "toString", zxv_array())));
    }
    u_set(other, "parent", u_get(arg, "parent"));
    u_set(arg, "parent", zxv_null());
  }
  return zxv_undefined();
}

static zx_value xml_methods(void) {
  static zx_value methods;
  if (!gdx_new_methods(&methods)) {
    return methods;
  }

  static const char *const edits[] = {"getName",
                                      "getAttributes",
                                      "hasAttribute",
                                      "setAttribute",
                                      "getChildCount",
                                      "getChildren",
                                      "getChild",
                                      "addChild",
                                      "getText",
                                      "setText",
                                      "removeChild",
                                      "remove",
                                      "replaceChild",
                                      "getParent",
                                      "toString",
                                      "getChildByName",
                                      "hasChild",
                                      "getChildrenByName",
                                      "getChildByNameRecursive",
                                      "hasChildRecursive",
                                      "getChildrenByNameRecursively"};
  for (int i = 0; i < u_count(edits); i++) {
    gdx_share(methods, edits[i], xml_edit, i, 0);
  }
  static const int types[] = {J_STRING, J_FLOAT, J_INT, J_BOOLEAN};
  static const char *const get[] = {"get", "getFloat", "getInt", "getBoolean"};
  static const char *const attr[] = {"getAttribute", "getFloatAttribute",
                                     "getIntAttribute", "getBooleanAttribute"};
  for (int i = 0; i < u_count(types); i++) {
    gdx_share(methods, get[i], xml_read, types[i], 0);
    gdx_share(methods, attr[i], xml_read, types[i], 1);
  }
  return gdx_identify(methods, "com.badlogic.gdx.utils.XmlReader.Element");
}

static zx_value xml_new(zx_value binding, zx_value args) {
  zx_value none = zxv_null(),
           self = zxv_record("name", u_at(args, 0), "parent", u_at(args, 1), "children",
                             none, "attributes", none, "text", none);
  zxv_set_prototype(self, xml_methods());
  return self;
}
#endif
