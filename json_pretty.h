#ifndef GDX_JSON_PRETTY_H
#define GDX_JSON_PRETTY_H

/* A flat container is eligible for a single line. Its limit counts the
 * opening delimiter and separators, but excludes the closing delimiter. Written
 * to a stream (COLUMNS < 0), a flat object with up to six entries takes one line. */
static zx_value json_indent(zx_value text, int depth) {
  for (int i = 0; i < depth; i++) {
    text = zxv_concat(text, zxv_string("\t"));
  }
  return text;
}

static zx_value json_pretty_node(zx_value node, zx_value output, int depth, int columns,
                                 int wrapNumbers) {
  int kind = json_kind(node);
  if (kind >= JV_STRING) {
    if (kind == JV_STRING && u_is_null(output)) {
      record_null();
    }
    if (kind == JV_DOUBLE) {
      double number = u_num(node, "doubleValue");
      zx_value text = zxv_to_string(zxv_number(number));
      if (number == trunc(number) && fabs(number) < 10000000) {
        return zxv_concat(text, zxv_string(".0"));
      }
      return text;
    }
    return json_render(node, output, 1);
  }
  int object = kind == JV_OBJECT, multiline = 0, wrap = object || wrapNumbers;
  zx_value first = u_get(node, "child");
  if (u_is_null(first)) {
    return zxv_string(object ? "{}" : "[]");
  }
  if (object && u_is_null(output)) {
    record_null();
  }
  for (zx_value child = first; !u_is_null(child); child = u_get(child, "next")) {
    int childKind = json_kind(child);
    if (childKind < JV_STRING) {
      multiline = 1;
    }
    if (childKind != JV_LONG && childKind != JV_DOUBLE) {
      wrap = 1;
    }
  }
  if (columns < 0) {
    wrap = 0;
    multiline |= object && u_num(node, "size") > 6;
  }
  int minimal =
      zxv_equal(output, u_get(zxv_import("./contracts.c", "OutputType"), "minimal"));
  for (;;) {
    zx_value text =
        zxv_string(object ? (multiline ? "{\n" : "{ ") : (multiline ? "[\n" : "[ "));
    int retry = 0;
    for (zx_value child = first; !u_is_null(child); child = u_get(child, "next")) {
      if (multiline) {
        text = json_indent(text, depth);
      }
      if (object) {
        text = zxv_concat(text, zxv_method1(output, "quoteName", u_get(child, "name")));
        text = zxv_concat(text, zxv_string(": "));
      }
      text = zxv_concat(
          text, json_pretty_node(child, output, depth + 1, columns, wrapNumbers));
      if ((!multiline || !minimal) && !u_is_null(u_get(child, "next"))) {
        text = zxv_concat(text, zxv_string(","));
      }
      text = zxv_concat(text, zxv_string(multiline ? "\n" : " "));
      if (wrap && !multiline && zxv_length(text) > columns) {
        retry = 1;
        break;
      }
    }
    if (retry) {
      multiline = 1;
      continue;
    }
    if (multiline) {
      text = json_indent(text, depth - 1);
    }
    return zxv_concat(text, zxv_string(object ? "}" : "]"));
  }
}

static zx_value json_pretty(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0);
  if (u_is_object(u_at(args, 1))) {
    zxv_method1(u_at(args, 1), "write", json_pretty_node(self, first, 0, -1, 0));
    return zxv_undefined();
  }
  if (zxv_length(args) == 2) {
    return json_pretty_node(self, first, 0, u_int(args, 1), 0);
  }
  if (u_is_null(first)) {
    record_null();
  }
  return json_pretty_node(self, u_get(first, "outputType"), 0,
                          u_num(first, "singleLineColumns"),
                          zxv_truth(u_get(first, "wrapNumericArrays")));
}

static zx_value json_description(zx_value self, zx_value args) {
  zx_value name = u_get(self, "name");
  zx_value value =
      json_kind(self) >= JV_STRING
          ? json_convert(self, J_STRING, zxv_null())
          : json_pretty_node(
                self, u_get(zxv_import("./contracts.c", "OutputType"), "minimal"), 0, 0,
                0);
  if (u_is_null(name)) {
    return value;
  }
  return zxv_concat(zxv_concat(name, zxv_string(": ")),
                    u_is_null(value) ? zxv_string("null") : value);
}
#endif
