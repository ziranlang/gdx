#ifndef GDX_JSON_READER_H
#define GDX_JSON_READER_H
#include "json_source.h"
#include "number_parse.h"

/* libGDX 1.14.2 JsonReader (Apache-2.0): JSON with comments, optional quotes and
 * optional commas, read into a JsonValue tree. A program can assign the
 * protected callbacks of a subclass, but cannot call the original ones. */
#define JSON_READER_NAME "com.badlogic.gdx.utils.JsonReader"
#define JSON_BASE_NAME "com.badlogic.gdx.utils.BaseJsonReader"

enum { JSON_IN_OBJECT = 5, JSON_IN_ARRAY = 23 };

static zx_value json_unescape(zx_value self, zx_value args) {
  zx_value text = u_at(args, 0);
  int n = zxv_length(text), used = 0;
  unsigned short *units = malloc((n + 1) * sizeof *units);
  if (!units) {
    json_error("OutOfMemoryError");
  }
  for (int i = 0; i < n;) {
    int unit = zxv_char_code(text, i++);
    if (unit == '\\') {
      if (i == n) {
        break;
      }
      unit = zxv_char_code(text, i++);
      if (unit == 'u') {
        /* Integer.parseInt also takes a sign. */
        int sign = i < n ? (int)zxv_char_code(text, i) : 0, value = 0,
            valid = i + 4 <= n;
        for (int k = sign == '+' || sign == '-'; valid && k < 4; k++) {
          int digit = json_hex(zxv_char_code(text, i + k));
          valid = digit >= 0;
          value = value * 16 + digit;
        }
        if (!valid || (sign == '-' && value)) {
          free(units);
          json_error("IllegalArgumentException");
        }
        unit = value;
        i += 4;
      } else {
        int plain = json_escape(unit);
        if (!plain) {
          free(units);
          json_bad_escape(unit);
        }
        unit = plain;
      }
    }
    units[used++] = (unsigned short)unit;
  }
  zx_value result = used ? zxv_units_from(units, used) : zxv_string("");
  free(units);
  return result;
}

static void json_reader_add(zx_value self, zx_value name, zx_value child) {
  zx_value current = u_get(self, "__current");
  u_set(child, "name", name);
  if (u_is_null(current)) {
    u_set(self, "__current", child);
    u_set(self, "__root", child);
  } else if (json_kind(current) <= JV_ARRAY) {
    json_link(current, child, 0);
  } else {
    u_set(self, "__root", current);
  }
}

enum { READ_OBJECT, READ_ARRAY, READ_POP, READ_STRING, READ_NUMBER, READ_BOOL };

static void json_reader_event(zx_value self, int op, zx_value args) {
  const char *names[] = {"startObject", "startArray", "pop",
                         "string",      "number",     "bool"};
  if (u_is_function(u_get(self, names[op]))) {
    gdx_invoke(self, names[op], args);
    return;
  }
  zx_value elements = u_get(self, "__elements"), name = u_at(args, 0);
  if (op == READ_POP) {
    if (!zxv_length(elements)) {
      json_error("IllegalStateException");
    }
    u_set(self, "__root", zxv_method0(elements, "pop"));
    int depth = zxv_length(elements);
    u_set(self, "__current", depth ? u_at(elements, depth - 1) : zxv_null());
    return;
  }
  if (op <= READ_ARRAY) {
    zx_value types = zxv_import("./contracts.c", "ValueType");
    zx_value value = json_new(
        zxv_null(), zxv_list(u_get(types, op == READ_OBJECT ? "object" : "array")));
    if (!u_is_null(u_get(self, "__current"))) {
      json_reader_add(self, name, value);
    }
    u_push(elements, value);
    u_set(self, "__current", value);
    return;
  }
  zx_value value = op == READ_NUMBER
                       ? json_new(zxv_null(), zxv_list(u_at(args, 1), u_at(args, 2)))
                       : json_new(zxv_null(), zxv_list(u_at(args, 1)));
  if (op == READ_NUMBER) {
    /* The spelling decides: 1.0 is a double, and a long can exceed 2^53. */
    json_set_kind(value, zxv_truth(u_get(self, "__double")) ? JV_DOUBLE : JV_LONG);
  }
  json_reader_add(self, name, value);
}

/* Long.parseLong, whose value is rounded to a double. */
static int json_long(zx_value text, double *out) {
  const char *limit = "9223372036854775807";
  int n = zxv_length(text), first = n ? (int)zxv_char_code(text, 0) : 0;
  int i = first == '-' || first == '+', order = 0;
  if (i == n) {
    return 0;
  }
  for (int k = i; k < n; k++) {
    int digit = zxv_char_code(text, k);
    if (digit < '0' || digit > '9') {
      return 0;
    }
  }
  while (i < n - 1 && zxv_char_code(text, i) == '0') {
    i++;
  }
  if (n - i > 19) {
    return 0;
  }
  for (int k = 0; n - i == 19 && !order && k < 19; k++) {
    order = (int)zxv_char_code(text, i + k) - limit[k];
  }
  int last = n - i == 19 ? (int)zxv_char_code(text, n - 1) : 0;
  if (order > 0 && !(first == '-' && order == 1 && last == '8')) {
    return 0;
  }
  return gdx_parse_real(text, 0, n, 0, out);
}

/* 0 for text, 1 for a long and 2 for a double. */
static int json_number_kind(zx_value data, int start, int end) {
  int kind = 1;
  for (int i = start; i < end; i++) {
    int unit = u_at_number(data, i);
    if (unit == '.' || unit == 'e' || unit == 'E') {
      kind = 2;
    } else if (unit != '-' && unit != '+' && (unit < '0' || unit > '9')) {
      return 0;
    }
  }
  return kind;
}

typedef struct {
  int at, end, start, escaped, naming, bare;
} JsonScan;

static void json_reader_text(zx_value self, zx_value run, zx_value data,
                             JsonScan *scan) {
  zx_value value = json_slice(data, scan->start, scan->at - scan->start);
  if (scan->escaped) {
    value = u_is_function(u_get(self, "unescape"))
                ? gdx_invoke(self, "unescape", zxv_list(value))
                : json_unescape(self, zxv_list(value));
  }
  if (scan->naming) {
    scan->naming = 0;
    u_set(run, "name", value);
    return;
  }
  zx_value name = u_get(run, "name");
  u_set(run, "name", zxv_null());
  if (scan->bare) {
    int truth = u_is(value, "true");
    if (truth || u_is(value, "false")) {
      json_reader_event(self, READ_BOOL, zxv_list(name, zxv_boolean(truth)));
      return;
    }
    if (u_is(value, "null")) {
      json_reader_event(self, READ_STRING, zxv_list(name, zxv_null()));
      return;
    }
    int kind = json_number_kind(data, scan->start, scan->at);
    double number = 0;
    if (kind == 2 ? gdx_parse_real(value, 0, zxv_length(value), 0, &number)
                  : kind == 1 && json_long(value, &number)) {
      u_set(self, "__double", zxv_boolean(kind == 2));
      json_reader_event(self, READ_NUMBER, zxv_list(name, zxv_number(number), value));
      return;
    }
  }
  json_reader_event(self, READ_STRING, zxv_list(name, value));
}

static int json_stopped(zx_value self) {
  return zxv_truth(u_get(self, "__stopped"));
}

static zx_value json_reader_run(zx_value run, zx_value args) {
  zx_value self = u_get(run, "self"), data = u_get(run, "data"), stack = zxv_array();
  JsonScan scan = {0, 0, 0, 0, 0, 0};
  int state = 1, done = 0;
  scan.at = u_num(run, "at");
  scan.end = u_num(run, "end");
  while (!done && state) {
    int todo;
    if (scan.at == scan.end) {
      todo = state_end(&reader_table, state);
      done = 1;
    } else {
      todo = state_step(&reader_table, &state, json_unit(run, data, scan.at));
    }
    for (int left = reader_actions[todo++]; left; left--) {
      u_number(run, "at", scan.at);
      switch (reader_actions[todo++]) {
      case 0:
        scan.naming = 1;
        break;
      case 1:
        json_reader_text(self, run, data, &scan);
        if (json_stopped(self)) {
          return zxv_undefined();
        }
        scan.bare = 0;
        scan.start = scan.at;
        break;
      case 2:
      case 4: {
        int object = reader_actions[todo - 1] == 2;
        json_reader_event(self, object ? READ_OBJECT : READ_ARRAY,
                          zxv_list(u_get(run, "name")));
        if (json_stopped(self)) {
          return zxv_undefined();
        }
        u_set(run, "name", zxv_null());
        u_push(stack, zxv_number(state));
        state = object ? JSON_IN_OBJECT : JSON_IN_ARRAY;
        break;
      }
      case 3:
      case 5:
        json_reader_event(self, READ_POP, zxv_array());
        if (json_stopped(self)) {
          return zxv_undefined();
        }
        if (!zxv_length(stack)) {
          json_error("ArrayIndexOutOfBoundsException");
        }
        state = zxv_as_number(zxv_method0(stack, "pop"));
        break;
      case 6:
        scan.at = json_comment(run, data, scan.at, scan.end);
        break;
      case 7:
        scan.start = scan.at;
        scan.escaped = 0;
        scan.bare = 1;
        scan.at = json_bare(run, data, scan.at, scan.end, scan.naming, &scan.escaped);
        do {
          scan.at--;
        } while (json_space(json_unit(run, data, scan.at)));
        break;
      case 8:
        scan.start = ++scan.at;
        scan.escaped = 0;
        scan.at = json_quoted(run, data, scan.at, scan.end, &scan.escaped) - 1;
        break;
      }
    }
    if (!done && state) {
      scan.at++;
    }
    u_number(run, "at", scan.at);
  }
  return zxv_undefined();
}

static zx_value json_reader_parse(zx_value self, zx_value args) {
  zx_value loaded = json_from_file(self, args);
  if (!u_is_null(loaded)) {
    return u_at(loaded, 0);
  }
  zx_value source = json_source(args), data = u_at(source, 0);
  int end = u_int(source, 2);
  zx_value run = zxv_record("self", self, "data", data, "at", u_at(source, 1), "end",
                            u_at(source, 2), "name", zxv_null());
  u_set(self, "__stopped", zxv_boolean(0));
  zx_value result = zxv_protect(zxv_bind(json_reader_run, run)),
           error = u_at(result, 1), root = u_get(self, "__root"),
           elements = u_get(self, "__elements");
  int failed = !zxv_truth(u_at(result, 0)), at = u_num(run, "at"),
      open = zxv_length(elements);
  u_set(self, "__root", zxv_null());
  u_set(self, "__current", zxv_null());
  if (json_stopped(self)) {
    return root;
  }
  if (at < end) {
    json_near(data, at, end, failed ? error : zxv_null());
  }
  if (open) {
    int object = json_kind(u_at(elements, open - 1)) == JV_OBJECT;
    u_set(self, "__elements", zxv_array());
    json_fail("SerializationException",
              zxv_string(object ? "Error parsing JSON, unmatched brace."
                                : "Error parsing JSON, unmatched bracket."),
              zxv_null());
  }
  if (failed) {
    json_broken(data, error);
  }
  return root;
}

static zx_value json_stop(zx_value self, zx_value args) {
  u_set(self, "__stopped", zxv_boolean(1));
  return zxv_undefined();
}

static zx_value json_is_stopped(zx_value self, zx_value args) {
  return u_get(self, "__stopped");
}

static zx_value json_reader_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("__elements", zxv_array(), "__root", zxv_null(),
                             "__current", zxv_null(), "__stopped", zxv_boolean(0));
  u_set(self, "parse", zxv_bind(json_reader_parse, self));
  u_set(self, "stop", zxv_bind(json_stop, self));
  u_set(self, "isStopped", zxv_bind(json_is_stopped, self));
  gdx_implement(self, JSON_BASE_NAME);
  return gdx_identify(self, JSON_READER_NAME);
}
#endif
