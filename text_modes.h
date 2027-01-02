#ifndef GDX_TEXT_MODES_H
#define GDX_TEXT_MODES_H

/* libGDX 1.14.2 Justify and JsonWriter.OutputType (Apache-2.0). */
static zx_value justify_method(zx_value binding, zx_value args) {
  int mode = u_int(binding, 0), op = u_int(binding, 1);
  if (op == 0) {
    return zxv_boolean(mode != 0 && (!(mode & 1) || u_int(args, 0) == ' '));
  }
  if (op <= 4) {
    return zxv_boolean((mode + 1) / 2 == op - 1);
  }
  return zxv_boolean(mode != 0 && (mode & 1) == (op == 5));
}

static zx_value justify_enum(zx_value names) {
  zx_value type = contract_enum(names), values = u_get(type, "__values");
  static const char *const methods[] = {"matchChar",      "isNone",     "isParagraph",
                                        "isWrappedLines", "isAllLines", "isBySpace",
                                        "isByGlyph"};
  for (int i = 0; i < zxv_length(values); i++) {
    for (int j = 0; j < 7; j++) {
      u_set(u_at(values, i), methods[j], u_bind(justify_method, zxv_number(i), j, 0));
    }
  }
  return type;
}

/* Preserve complete UTF-16 segments, including supplementary characters. */
static zx_value output_escape(zx_value text, int quotes) {
  zx_value parts = zxv_array();
  int start = 0, length = zxv_length(text);
  for (int i = 0; i < length; ++i) {
    int c = zxv_char_code(text, i);
    if (quotes ? c != '"' : (c != '\\' && c != '\r' && c != '\n' && c != '\t')) {
      continue;
    }
    u_push(parts, zxv_method2(text, "slice", zxv_number(start), zxv_number(i)));
    u_push(parts, c == '"'    ? zxv_string("\\\"")
                  : c == '\\' ? zxv_string("\\\\")
                  : c == '\n' ? zxv_string("\\n")
                  : c == '\r' ? zxv_string("\\r")
                              : zxv_string("\\t"));
    start = i + 1;
  }
  if (!start) {
    return text;
  }
  u_push(parts, zxv_method1(text, "slice", zxv_number(start)));
  return zxv_method1(parts, "join", zxv_string(""));
}

static int output_bare(zx_value text, int mode, int name) {
  int n = zxv_length(text);
  if (!n || !mode || (mode == 1 && !name)) {
    return 0;
  }
  if (mode == 1) {
    for (int i = 0; i < n; i++) {
      int c = zxv_char_code(text, i);
      if (!(c == '_' || c == '$' || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (i && c >= '0' && c <= '9'))) {
        return 0;
      }
    }
    return 1;
  }
  int first = zxv_char_code(text, 0);
  if (first == '"' || first == ':' || first == ',' || first == '}' || first == '/' ||
      first == ' ') {
    return 0;
  }
  if (!name && (first == '{' || first == '[' || first == ']' ||
                zxv_char_code(text, n - 1) == ' ' || u_is(text, "true") ||
                u_is(text, "false") || u_is(text, "null"))) {
    return 0;
  }
  for (int i = 1; i < n; ++i) {
    int c = zxv_char_code(text, i);
    if (((c == '/' || c == '*') && zxv_char_code(text, i - 1) == '/') ||
        (name ? c == ':' : (c == '}' || c == ']' || c == ','))) {
      return 0;
    }
  }
  return 1;
}

static zx_value output_quote(zx_value binding, zx_value args) {
  zx_value value = u_at(args, 0);
  int mode = u_int(binding, 0), name = u_int(binding, 1);
  if (u_is_null(value)) {
    if (name) {
      contract_error("NullPointerException");
    }
    return zxv_string("null");
  }
  /* Java quotes a character in every mode. */
  int character = gdx_is_character(value);
  value = gdx_unbox(value);
  if (character) {
    value = zxv_char((unsigned)zxv_as_number(value));
  }
  if (!name && (gdx_is_long(value) || zxv_value_type(value) == ZXV_BOOLEAN)) {
    return zxv_to_string(value);
  }
  zx_value text = u_is_object(value) ? zxv_method0(value, "toString") : value;
  text = output_escape(text, 0);
  if (!character && output_bare(text, mode, name)) {
    return text;
  }
  return zxv_concat(zxv_concat(zxv_string("\""), output_escape(text, 1)),
                    zxv_string("\""));
}

static zx_value output_enum(zx_value names) {
  zx_value type = contract_enum(names), values = u_get(type, "__values");
  for (int i = 0; i < zxv_length(values); ++i) {
    u_set(u_at(values, i), "quoteName", u_bind(output_quote, zxv_number(i), 1, 0));
    u_set(u_at(values, i), "quoteValue", u_bind(output_quote, zxv_number(i), 0, 0));
  }
  return type;
}
#endif
