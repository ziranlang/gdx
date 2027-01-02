#ifndef GDX_PROPERTIES_TEXT_H
#define GDX_PROPERTIES_TEXT_H
#include "charset_text.h"

/* PropertiesUtils from libGDX 1.14.2 (Apache-2.0): the text format of
 * java.util.Properties, between an ObjectMap and a reader or writer. */
#define PROPERTIES_NAME "com.badlogic.gdx.utils.PropertiesUtils"

enum {
  PROPERTIES_LOOK,
  PROPERTIES_SLASH,
  PROPERTIES_UNICODE,
  PROPERTIES_CONTINUE,
  PROPERTIES_KEY_DONE,
  PROPERTIES_IGNORE
};

static void properties_illegal(const char *text) {
  file_fail("IllegalArgumentException", zxv_string(text), zxv_null());
}

static void properties_put(zx_value map, zx_value text, int split, zx_value end) {
  zx_value at = zxv_number(split);
  gdx_invoke(
      map, "put",
      zxv_list(zxv_method2(text, "slice", zxv_number(0), at),
               zxv_concat(zxv_method2(text, "slice", at, zxv_number(zxv_length(text))),
                          end)));
}

static int properties_next(zx_value reader) {
  return zxv_as_number(gdx_invoke(reader, "read", zxv_array()));
}

static int properties_digit(int unit) {
  return unit >= '0' && unit <= '9'   ? unit - '0'
         : unit >= 'a' && unit <= 'f' ? unit - 'a' + 10
         : unit >= 'A' && unit <= 'F' ? unit - 'A' + 10
                                      : -1;
}

static zx_value properties_load(zx_value map, zx_value reader) {
  int mode = PROPERTIES_LOOK, code = 0, digits = 0, split = -1, fresh = 1, unit;
  zx_value text = zxv_string(""), none = zxv_string("");
  while ((unit = properties_next(reader)) >= 0) {
    if (mode == PROPERTIES_UNICODE) {
      int digit = properties_digit(unit);
      if (digit < 0) {
        properties_illegal("Invalid Unicode sequence: illegal character");
      }
      code = code * 16 + digit;
      if (++digits == 4) {
        mode = PROPERTIES_LOOK;
        text = zxv_concat(text, zxv_char(code));
      }
      continue;
    }
    if (mode == PROPERTIES_SLASH) {
      mode = PROPERTIES_LOOK;
      switch (unit) {
      case '\r':
        mode = PROPERTIES_CONTINUE;
        continue;
      case '\n':
        mode = PROPERTIES_IGNORE;
        continue;
      case 'b':
        unit = '\b';
        break;
      case 'f':
        unit = '\f';
        break;
      case 'n':
        unit = '\n';
        break;
      case 'r':
        unit = '\r';
        break;
      case 't':
        unit = '\t';
        break;
      case 'u':
        mode = PROPERTIES_UNICODE;
        code = digits = 0;
        continue;
      }
    } else {
      int used = zxv_length(text);
      if ((unit == '#' || unit == '!') && fresh) {
        do {
          unit = properties_next(reader);
        } while (unit >= 0 && unit != '\r' && unit != '\n');
        continue;
      }
      if (unit == '\n' && mode == PROPERTIES_CONTINUE) {
        mode = PROPERTIES_IGNORE;
        continue;
      }
      if (unit == '\n' || unit == '\r') {
        mode = PROPERTIES_LOOK;
        fresh = 1;
        if (used || !split) {
          properties_put(map, text, split < 0 ? used : split, none);
        }
        split = -1;
        text = none;
        continue;
      }
      if (unit == '\\') {
        split = mode == PROPERTIES_KEY_DONE ? used : split;
        mode = PROPERTIES_SLASH;
        continue;
      }
      if ((unit == ':' || unit == '=') && split < 0) {
        mode = PROPERTIES_LOOK;
        split = used;
        continue;
      }
      if (unit == ' ' || unit == '\t' || unit == '\f') {
        mode = mode == PROPERTIES_CONTINUE ? PROPERTIES_IGNORE : mode;
        if (!used || used == split || mode == PROPERTIES_IGNORE) {
          continue;
        }
        if (split < 0) {
          mode = PROPERTIES_KEY_DONE;
          continue;
        }
      }
      if (mode == PROPERTIES_IGNORE || mode == PROPERTIES_CONTINUE) {
        mode = PROPERTIES_LOOK;
      }
    }
    fresh = 0;
    if (mode == PROPERTIES_KEY_DONE) {
      split = zxv_length(text);
      mode = PROPERTIES_LOOK;
    }
    text = zxv_concat(text, zxv_char(unit));
  }
  if (mode == PROPERTIES_UNICODE) {
    properties_illegal("Invalid Unicode sequence: expected format \\uxxxx");
  }
  int used = zxv_length(text);
  split = split < 0 && used ? used : split;
  if (split >= 0) {
    properties_put(map, text, split, mode == PROPERTIES_SLASH ? zxv_char(0) : none);
  }
  return zxv_undefined();
}

static zx_value properties_escape(zx_value text, int key) {
  zx_value out = zxv_string("");
  for (int i = 0, n = zxv_length(text); i < n; i++) {
    int unit = zxv_char_code(text, i);
    int letter = unit == '\n'   ? 'n'
                 : unit == '\r' ? 'r'
                 : unit == '\t' ? 't'
                 : unit == '\f' ? 'f'
                                : unit;
    if (letter != unit || unit == '\\' || unit == '=' || unit == ':' || unit == '#' ||
        unit == '!' || (unit == ' ' && (!i || key))) {
      out = zxv_concat(out, zxv_string("\\"));
    }
    out = zxv_concat(out, zxv_char(letter));
  }
  return out;
}

static void properties_write(zx_value writer, zx_value text) {
  gdx_invoke(writer, "write", zxv_list(text));
}

static void properties_comment(zx_value writer, zx_value comment) {
  zx_value out = zxv_string("#");
  for (int i = 0, n = zxv_length(comment); i < n; i++) {
    int unit = zxv_char_code(comment, i);
    if (unit > 255) {
      const char *hex = "0123456789abcdef";
      out = zxv_concat(out, zxv_string("\\u"));
      for (int shift = 12; shift >= 0; shift -= 4) {
        out = zxv_concat(out, zxv_char(hex[(unit >> shift) & 15]));
      }
    } else if (unit == '\n' || unit == '\r') {
      i += unit == '\r' && i + 1 < n && zxv_char_code(comment, i + 1) == '\n';
      int next = i + 1 < n ? (int)zxv_char_code(comment, i + 1) : 0;
      out = zxv_concat(out, zxv_string(next == '#' || next == '!' ? "\n" : "\n#"));
    } else {
      out = zxv_concat(out, zxv_char(unit));
    }
  }
  properties_write(writer, zxv_concat(out, zxv_string("\n")));
}

static zx_value properties_two(int value) {
  zx_value text = zxv_to_string(zxv_number(value));
  return value < 10 ? zxv_concat(zxv_string("0"), text) : text;
}

/* java.util.Date.toString(), always in UTC. */
static zx_value properties_date(void) {
  static const char *const days[] = {"Thu", "Fri", "Sat", "Sun", "Mon", "Tue", "Wed"},
                           *const months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                              "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  double now = floor(
      zxv_as_number(zxv_method0(zxv_import("./math.c", "TimeUtils"), "millis")) / 1000);
  int day = (int)floor(now / 86400), second = (int)(now - day * 86400.0);
  int shifted = day + 719468, era = shifted / 146097, rest = shifted % 146097;
  int year = (rest - rest / 1460 + rest / 36524 - rest / 146096) / 365;
  int of_year = rest - (365 * year + year / 4 - year / 100);
  int month = (5 * of_year + 2) / 153, date = of_year - (153 * month + 2) / 5 + 1;
  year += era * 400 + (month > 9);
  month = (month + 2) % 12;
  zx_value parts[] = {zxv_string(days[day % 7]),
                      zxv_string(" "),
                      zxv_string(months[month]),
                      zxv_string(" "),
                      properties_two(date),
                      zxv_string(" "),
                      properties_two(second / 3600),
                      zxv_string(":"),
                      properties_two(second / 60 % 60),
                      zxv_string(":"),
                      properties_two(second % 60),
                      zxv_string(" UTC "),
                      zxv_to_string(zxv_number(year))};
  zx_value text = parts[0];
  for (int i = 1; i < u_count(parts); i++) {
    text = zxv_concat(text, parts[i]);
  }
  return text;
}

static zx_value properties_call(zx_value op, zx_value args) {
  zx_value map = u_at(args, 0), target = u_at(args, 1), comment = u_at(args, 2);
  int store = zxv_as_number(op);
  if (file_absent(map) || file_absent(target)) {
    file_fail("NullPointerException",
              store ? zxv_null()
                    : zxv_string(file_absent(map) ? "properties cannot be null"
                                                  : "reader cannot be null"),
              zxv_null());
  }
  if (!store) {
    return properties_load(map, target);
  }
  if (!file_absent(comment)) {
    properties_comment(target, comment);
  }
  properties_write(target, zxv_concat(zxv_string("#"),
                                      zxv_concat(properties_date(), zxv_string("\n"))));
  zx_value entries = gdx_invoke(map, "entries", zxv_array());
  while (zxv_truth(gdx_invoke(entries, "hasNext", zxv_array()))) {
    zx_value entry = gdx_invoke(entries, "next", zxv_array());
    zx_value line = zxv_concat(
        properties_escape(u_get(entry, "key"), 1),
        zxv_concat(zxv_string("="), properties_escape(u_get(entry, "value"), 0)));
    properties_write(target, zxv_concat(zxv_string("\n"), line));
  }
  gdx_invoke(target, "flush", zxv_array());
  return zxv_undefined();
}

static zx_value properties_class(void) {
  zx_value type = gdx_register(zxv_object(), PROPERTIES_NAME, 0, NULL);
  u_set(type, "load", zxv_bind(properties_call, zxv_number(0)));
  u_set(type, "store", zxv_bind(properties_call, zxv_number(1)));
  return type;
}
#endif
