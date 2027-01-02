#ifndef GDX_PREFERENCES_H
#define GDX_PREFERENCES_H
#include "file_handle.h"
#include "float_text.h"
#include "integer_parse.h"
#include "number_parse.h"

/* Preferences of the libGDX 1.14.2 desktop backends (Apache-2.0), kept as strings in
 * the XML file that java.util.Properties writes. Keys are written in insertion order.
 */
#define PREFERENCES_NAME "com.badlogic.gdx.Preferences"
#define PREFERENCES_HEAD                                                               \
  "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<!DOCTYPE properties SYSTEM "           \
  "\"http://java.sun.com/dtd/properties.dtd\">\n<properties>\n"

/* Text with its markup escaped. Characters past the first plane become references. */
static zx_value preferences_escape(zx_value text, int attribute) {
  zx_value out = zxv_string("");
  int count = zxv_length(text), start = 0;
  for (int i = 0; i < count; i++) {
    int unit = zxv_char_code(text, i),
        low = i + 1 < count ? zxv_char_code(text, i + 1) : 0,
        pair = unit >= 0xd800 && unit < 0xdc00 && low >= 0xdc00 && low < 0xe000;
    const char *name = unit == '&'                ? "&amp;"
                       : unit == '<'              ? "&lt;"
                       : unit == '>'              ? "&gt;"
                       : unit == '"' && attribute ? "&quot;"
                                                  : NULL;
    if (!name && !pair) {
      continue;
    }
    out = zxv_concat(out, zxv_units(text, start, i - start));
    if (name) {
      out = zxv_concat(out, zxv_string(name));
    } else {
      double point = 0x10000 + (unit - 0xd800) * 1024.0 + (low - 0xdc00);
      out = zxv_concat(out, zxv_string("&#x"));
      out = zxv_concat(out, zxv_method1(zxv_number(point), "toString", zxv_number(16)));
      out = zxv_concat(out, zxv_string(";"));
      i++;
    }
    start = i + 1;
  }
  return zxv_concat(out, zxv_units(text, start, count - start));
}

static void preferences_bad(void) {
  file_fail("InvalidPropertiesFormatException", zxv_null(), zxv_null());
}

/* Appends one entity or numeric reference and returns the position after it. */
static int preferences_entity(zx_value text, int at, zx_value *out) {
  const char *names[] = {"amp", "lt", "gt", "quot", "apos"}, *values = "&<>\"'";
  int end = at;
  while (end < (int)zxv_length(text) && zxv_char_code(text, end) != ';') {
    end++;
  }
  if (end == (int)zxv_length(text)) {
    preferences_bad();
  }
  zx_value name = zxv_units(text, at, end - at);
  if (zxv_starts_with(name, zxv_string("#"))) {
    int hex = zxv_length(name) > 1 && zxv_char_code(name, 1) == 'x', i = 1 + hex;
    double point = 0;
    if (i >= (int)zxv_length(name)) {
      preferences_bad();
    }
    for (; i < (int)zxv_length(name); i++) {
      int unit = zxv_char_code(name, i), lower = unit | 32,
          digit = unit >= '0' && unit <= '9'            ? unit - '0'
                  : hex && lower >= 'a' && lower <= 'f' ? lower - 'a' + 10
                                                        : -1;
      point = point * (hex ? 16 : 10) + digit;
      if (digit < 0 || point > 0x10ffff) {
        preferences_bad();
      }
    }
    if (point > 65535) {
      point -= 0x10000;
      int high = (int)point / 1024;
      *out = zxv_concat(*out, zxv_char(0xd800 + high));
      point = 0xdc00 + ((int)point - high * 1024);
    }
    *out = zxv_concat(*out, zxv_char((unsigned)point));
    return end + 1;
  }
  for (int i = 0; i < u_count(names); i++) {
    if (u_is(name, names[i])) {
      *out = zxv_concat(*out, zxv_char(values[i]));
      return end + 1;
    }
  }
  /* The document type is not read, so an entity of its own has no text. */
  return end + 1;
}

/* Reads up to an unescaped STOP. A quoted value ends with its quote. */
static zx_value preferences_text(zx_value text, int *from, int stop) {
  zx_value out = zxv_string("");
  int at = *from, count = zxv_length(text), start = at;
  while (at < count && zxv_char_code(text, at) != stop) {
    if (zxv_char_code(text, at) != '&') {
      at++;
      continue;
    }
    out = zxv_concat(out, zxv_units(text, start, at - start));
    at = start = preferences_entity(text, at + 1, &out);
  }
  if (at == count) {
    preferences_bad();
  }
  *from = at;
  return zxv_concat(out, zxv_units(text, start, at - start));
}

static int preferences_seek(zx_value text, const char *mark, int at) {
  int found = zxv_find(text, zxv_string(mark), at);
  if (found < 0) {
    preferences_bad();
  }
  return found;
}

static zx_value preferences_parse(zx_value context, zx_value args) {
  zx_value values = u_at(context, 0), text = u_at(context, 1);
  text = zxv_method1(zxv_method1(text, "split", zxv_string("\r\n")), "join",
                     zxv_string("\n"));
  text = zxv_method1(zxv_method1(text, "split", zxv_string("\r")), "join",
                     zxv_string("\n"));
  int at = preferences_seek(text, "<!DOCTYPE", 0);
  at = preferences_seek(text, "<properties", at);
  int end = zxv_find(text, zxv_string("</properties>"), at);
  for (;;) {
    int next = zxv_find(text, zxv_string("<entry"), at);
    if (next < 0 || end < 0) {
      break;
    }
    at = preferences_seek(text, "key", next) + 3;
    while (at < end && zxv_char_code(text, at) != '"' &&
           zxv_char_code(text, at) != '\'') {
      at++;
    }
    int quote = zxv_char_code(text, at++);
    zx_value key = preferences_text(text, &at, quote), value = zxv_string("");
    at = preferences_seek(text, ">", at);
    int empty = zxv_char_code(text, at - 1) == '/';
    for (at++; !empty;) {
      value = zxv_concat(value, preferences_text(text, &at, '<'));
      if (zxv_find(text, zxv_string("<![CDATA["), at) != at) {
        break;
      }
      int close = preferences_seek(text, "]]>", at);
      value = zxv_concat(value, zxv_units(text, at + 9, close - at - 9));
      at = close + 3;
    }
    if (!empty && zxv_find(text, zxv_string("</entry"), at) != at) {
      preferences_bad();
    }
    zxv_method2(values, "set", key, value);
  }
  return zxv_undefined();
}

enum {
  PREFERENCES_BOOLEAN,
  PREFERENCES_INTEGER,
  PREFERENCES_LONG,
  PREFERENCES_FLOAT,
  PREFERENCES_STRING,
  PREFERENCES_GET,
  PREFERENCES_PUT = PREFERENCES_GET + 5,
  PREFERENCES_ALL,
  PREFERENCES_MAP,
  PREFERENCES_CONTAINS,
  PREFERENCES_CLEAR,
  PREFERENCES_FLUSH,
  PREFERENCES_REMOVE
};

static void preferences_store(zx_value values, int type, zx_value key, zx_value value) {
  if (u_is_null(key) || u_is_null(value)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  zxv_method2(values, "set", key,
              type == PREFERENCES_FLOAT ? gdx_float_text(zxv_as_number(value))
                                        : zxv_to_string(value));
}

static zx_value preferences_read(zx_value values, int type, zx_value args) {
  zx_value text = zxv_method1(values, "get", u_at(args, 0)), other = u_at(args, 1);
  if (u_is_null(u_at(args, 0))) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  if (u_is_undefined(text)) {
    return !u_is_undefined(other)        ? other
           : type == PREFERENCES_BOOLEAN ? zxv_boolean(0)
           : type == PREFERENCES_STRING  ? zxv_string("")
                                         : zxv_number(0);
  }
  if (type == PREFERENCES_BOOLEAN) {
    return zxv_boolean(json_same_case(text, zxv_string("true")));
  }
  if (type == PREFERENCES_FLOAT) {
    double value;
    if (!gdx_parse_real(text, 0, zxv_length(text), 1, &value)) {
      file_fail("NumberFormatException", zxv_null(), zxv_null());
    }
    return zxv_number(value);
  }
  return type == PREFERENCES_STRING ? text
         : type == PREFERENCES_LONG ? json_long_value(text)
                                    : zxv_number(json_integer(text, J_INT));
}

/* A program's number is stored as an integer when it is one. */
static zx_value preferences_put_entry(zx_value values, zx_value args) {
  zx_value value = u_at(args, 0);
  double number = zxv_is_number(value) ? zxv_as_number(value) : 0;
  preferences_store(values,
                    number != floor(number) ? PREFERENCES_FLOAT : PREFERENCES_LONG,
                    u_at(args, 1), value);
  return zxv_undefined();
}

static zx_value preferences_write(zx_value context, zx_value args) {
  zx_value writer = gdx_invoke(u_at(context, 1), "writer",
                               zxv_list(zxv_boolean(0), zxv_string("UTF-8"))),
           keys = zxv_method0(u_at(context, 0), "keys"),
           out = zxv_string(PREFERENCES_HEAD);
  for (;;) {
    zx_value step = zxv_method0(keys, "next");
    if (zxv_truth(u_get(step, "done"))) {
      break;
    }
    zx_value key = u_get(step, "value"),
             value = zxv_method1(u_at(context, 0), "get", key);
    out = zxv_concat(out, zxv_string("<entry key=\""));
    out = zxv_concat(out, zxv_concat(preferences_escape(key, 1), zxv_string("\">")));
    out = zxv_concat(
        out, zxv_concat(preferences_escape(value, 0), zxv_string("</entry>\n")));
  }
  gdx_invoke(writer, "write", zxv_list(zxv_concat(out, zxv_string("</properties>\n"))));
  gdx_invoke(writer, "close", zxv_array());
  return zxv_undefined();
}

static zx_value preferences_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), values = u_get(self, "__values"),
           file = u_get(self, "__file"), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op < PREFERENCES_GET) {
    preferences_store(values, op, first, u_at(args, 1));
    return self;
  }
  if (op < PREFERENCES_PUT) {
    return preferences_read(values, op - PREFERENCES_GET, args);
  }
  switch (op) {
  case PREFERENCES_ALL:
    return zxv_new_map(values);
  case PREFERENCES_MAP:
    zxv_method1(first, "forEach", zxv_bind(preferences_put_entry, values));
    return self;
  case PREFERENCES_CONTAINS:
    return zxv_method1(values, "has", first);
  case PREFERENCES_CLEAR:
    zxv_method0(values, "clear");
    break;
  case PREFERENCES_REMOVE:
    zxv_method1(values, "delete", first);
    break;
  case PREFERENCES_FLUSH: {
    zx_value result = zxv_protect(zxv_bind(preferences_write, zxv_list(values, file)));
    if (!zxv_truth(u_at(result, 0))) {
      file_gdx("Error writing preferences: ", gdx_invoke(file, "toString", zxv_array()),
               u_at(result, 1));
    }
  }
  }
  return zxv_undefined();
}

static zx_value preferences_load(zx_value context, zx_value args) {
  zx_value text =
      gdx_invoke(u_at(context, 1), "readString", zxv_list(zxv_string("UTF-8")));
  return preferences_parse(zxv_list(u_at(context, 0), text), args);
}

static zx_value preferences_new(zx_value context, zx_value args) {
  zx_value file = u_at(args, 0), values = zxv_new_map(zxv_undefined()),
           self = zxv_record("__values", values, "__file", file);
  if (zxv_truth(gdx_invoke(file, "exists", zxv_array()))) {
    zx_value result = zxv_protect(zxv_bind(preferences_load, zxv_list(values, file)));
    /* Upstream also starts empty after a file that it cannot read. */
    if (!zxv_truth(u_at(result, 0))) {
      zxv_method0(values, "clear");
    }
  }

  int ops[] = {PREFERENCES_ALL,   PREFERENCES_MAP,   PREFERENCES_CONTAINS,
               PREFERENCES_CLEAR, PREFERENCES_FLUSH, PREFERENCES_REMOVE};
  zx_value methods;
  if (gdx_class(self, "preferences", 0, &methods)) {
    static const char *const names[] = {
        "putBoolean", "putInteger", "putLong",  "putFloat",  "putString", "getBoolean",
        "getInteger", "getLong",    "getFloat", "getString", "get",       "put",
        "contains",   "clear",      "flush",    "remove"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], preferences_call,
                i < PREFERENCES_PUT ? i : ops[i - PREFERENCES_PUT], 0);
    }
    gdx_identify(methods, PREFERENCES_NAME);
  }

  return self;
}

/* Application.getPreferences(). The desktop backend keeps them in ~/.prefs. */
static zx_value preferences_named(zx_value open, zx_value args) {
  zx_value name = u_at(args, 0), known = zxv_method1(open, "get", name);
  if (u_is_undefined(known)) {
    zx_value path = file_path_join(zxv_string(".prefs"), name);
    known = preferences_new(
        zxv_null(), zxv_list(file_handle(path, file_type_value(FILES_EXTERNAL))));
    zxv_method2(open, "set", name, known);
  }
  return known;
}
#endif
