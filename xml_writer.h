#ifndef GDX_XML_WRITER_H
#define GDX_XML_WRITER_H
#include "json_source.h"

/* libGDX 1.14.2 XmlWriter (Apache-2.0). Text and attribute values go out as they are,
 * without escaping. */
#define XML_WRITER_NAME "com.badlogic.gdx.utils.XmlWriter"

enum {
  XML_OUT_ELEMENT,
  XML_OUT_ATTRIBUTE,
  XML_OUT_TEXT,
  XML_OUT_POP,
  XML_OUT_CLOSE,
  XML_OUT_WRITE,
  XML_OUT_FLUSH,
  XML_OUT_APPEND
};

static void xml_put(zx_value self, zx_value text) {
  gdx_invoke(u_get(self, "__writer"), "write", zxv_list(text));
}

static void xml_indent(zx_value self) {
  double count = u_num(self, "indent") + !u_is_null(u_get(self, "__element"));
  for (double i = 0; i < count; i++) {
    xml_put(self, zxv_string("\t"));
  }
}

static int xml_start_content(zx_value self) {
  zx_value element = u_get(self, "__element");
  if (u_is_null(element)) {
    return 0;
  }
  u_number(self, "indent", u_num(self, "indent") + 1);
  u_push(u_get(self, "__stack"), element);
  u_set(self, "__element", zxv_null());
  xml_put(self, zxv_string(">"));
  return 1;
}

static zx_value xml_shown(zx_value value) {
  if (u_is_null(value) || u_is_undefined(value)) {
    return zxv_string("null");
  }
  return u_is_object(value) && u_is_function(u_get(value, "toString"))
             ? gdx_invoke(value, "toString", zxv_array())
             : zxv_to_string(value);
}

static void xml_put_text(zx_value self, zx_value value) {
  xml_start_content(self);
  zx_value text = xml_shown(value);
  int wide = zxv_length(text) > 64;
  u_set(self, "__indentNext", zxv_boolean(wide));
  if (wide) {
    xml_put(self, zxv_string("\n"));
    xml_indent(self);
  }
  xml_put(self, text);
  if (wide) {
    xml_put(self, zxv_string("\n"));
  }
}

static void xml_pop(zx_value self) {
  zx_value stack = u_get(self, "__stack");
  if (!u_is_null(u_get(self, "__element"))) {
    xml_put(self, zxv_string("/>\n"));
    u_set(self, "__element", zxv_null());
  } else {
    double indent = u_num(self, "indent") - 1;
    u_number(self, "indent", indent > 0 ? indent : 0);
    if (zxv_truth(u_get(self, "__indentNext"))) {
      xml_indent(self);
    }
    xml_put(self, zxv_string("</"));
    if (!zxv_length(stack)) {
      json_fail("IllegalStateException", zxv_string("Array is empty."), zxv_null());
    }
    xml_put(self, zxv_method0(stack, "pop"));
    xml_put(self, zxv_string(">\n"));
  }
  u_set(self, "__indentNext", zxv_boolean(1));
}

static zx_value xml_out(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), name = u_at(args, 0), value = u_at(args, 1);
  switch (u_int(binding, 1)) {
  case XML_OUT_ELEMENT:
    if (xml_start_content(self)) {
      xml_put(self, zxv_string("\n"));
    }
    xml_indent(self);
    xml_put(self, zxv_string("<"));
    xml_put(self, name);
    u_set(self, "__element", name);
    if (zxv_length(args) > 1 && !u_is_undefined(value)) {
      xml_put_text(self, value);
      xml_pop(self);
    }
    return self;
  case XML_OUT_ATTRIBUTE:
    if (u_is_null(u_get(self, "__element"))) {
      json_error("IllegalStateException");
    }
    xml_put(self, zxv_string(" "));
    xml_put(self, name);
    xml_put(self, zxv_string("=\""));
    xml_put(self, xml_shown(value));
    xml_put(self, zxv_string("\""));
    return self;
  case XML_OUT_TEXT:
    xml_put_text(self, name);
    return self;
  case XML_OUT_POP:
    xml_pop(self);
    return self;
  case XML_OUT_CLOSE:
    while (zxv_length(u_get(self, "__stack"))) {
      xml_pop(self);
    }
    gdx_invoke(u_get(self, "__writer"), "close", zxv_array());
    break;
  case XML_OUT_WRITE:
    xml_start_content(self);
    gdx_invoke(u_get(self, "__writer"), "write", args);
    break;
  case XML_OUT_FLUSH:
    gdx_invoke(u_get(self, "__writer"), "flush", zxv_array());
    break;
  case XML_OUT_APPEND: {
    zx_value text = zxv_array();
    u_push(text, appended_text(args));
    xml_start_content(self);
    gdx_invoke(u_get(self, "__writer"), "write", text);
    return self;
  }
  }
  return zxv_undefined();
}

static zx_value xml_writer_new(zx_value context, zx_value args) {
  zx_value self =
      zxv_record("indent", zxv_number(0), "__writer", u_at(args, 0), "__stack",
                 zxv_array(), "__element", zxv_null(), "__indentNext", zxv_boolean(0));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"element", "attribute", "text",  "pop",
                                        "close",   "write",     "flush", "append"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], xml_out, i, 0);
    }
    gdx_identify(methods, XML_WRITER_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
