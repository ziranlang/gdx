#ifndef GDX_JSON_PATTERN_H
#define GDX_JSON_PATTERN_H
#include "json_skimmer.h"

/* libGDX 1.14.2 PatternParser (Apache-2.0). A pattern is a list of nodes, one per
 * level of the document; a node holds the names that it accepts there. */
enum {
  MATCH_FOUND = 1,
  MATCH_PROCESS = 2,
  MATCH_CAPTURE = 4,
  MATCH_ARRAY = 8,
  MATCH_KEYS = 16,
  MATCH_SINGLE = 32
};

#define JSON_NEVER 2147483647

static int json_flag(zx_value object, const char *name) {
  return zxv_truth(u_get(object, name));
}

static zx_value json_match_new(zx_value name, int flags, int any, int deep) {
  return zxv_record("name", name, "flags", zxv_number(flags), "any",
                    zxv_boolean(any || deep), "deep", zxv_boolean(deep));
}

static zx_value json_level_new(zx_value matches, int each, zx_value back) {
  int deep = 0, pop = 0;
  for (int i = 0; i < (int)zxv_length(matches); i++) {
    zx_value match = u_at(matches, i);
    deep |= json_flag(match, "deep");
    pop |= ((int)u_num(match, "flags") & MATCH_PROCESS) != 0;
  }
  return zxv_record("matches", matches, "each", zxv_boolean(each), "pops",
                    zxv_boolean(pop), "deep", zxv_boolean(deep), "nextDeep",
                    zxv_boolean(0), "prev", zxv_null(), "next", zxv_null(), "back",
                    back, "pop", zxv_number(0), "dead", zxv_number(JSON_NEVER));
}

static zx_value json_empty_object(void) {
  return json_new(zxv_null(),
                  zxv_list(u_get(zxv_import("./contracts.c", "ValueType"), "object")));
}

static zx_value json_pattern_record(zx_value root, zx_value processor, int total,
                                    int at) {
  return zxv_record("root", root, "current", root, "processor", processor, "total",
                    zxv_number(total), "at", zxv_boolean(at), "capture",
                    json_empty_object(), "captured", zxv_number(0), "all",
                    zxv_boolean(0), "fromRoot", zxv_boolean(0), "stack", zxv_array());
}

/* Decides which captures stand alone, and when a pattern has all of them. */
static zx_value json_pattern_new(zx_value self, zx_value root, zx_value processor) {
  int multi = 0, at = 0, stoppable = 1, captures = 0;
  zx_value last = zxv_null();
  for (zx_value level = root; !u_is_null(level); level = u_get(level, "next")) {
    zx_value matches = u_get(level, "matches");
    for (int i = 0; i < (int)zxv_length(matches); i++) {
      zx_value match = u_at(matches, i);
      int flags = u_num(match, "flags"), process = (flags & MATCH_PROCESS) != 0;
      if ((flags & MATCH_ARRAY) || (json_flag(match, "any") && process)) {
        stoppable = 0;
      }
      if (flags & (MATCH_CAPTURE | MATCH_KEYS)) {
        if (u_is_null(last)) {
          last = match;
        } else {
          multi = 1;
        }
        captures += (flags & MATCH_CAPTURE) != 0;
      }
      if (process) {
        at = 1;
        if (!multi && !u_is_null(last)) {
          u_number(last, "flags", (int)u_num(last, "flags") | MATCH_SINGLE);
        }
        multi = 0;
        last = zxv_null();
      }
    }
  }
  if (!multi && !u_is_null(last)) {
    u_number(last, "flags", (int)u_num(last, "flags") | MATCH_SINGLE);
  }
  if (stoppable) {
    u_number(self, "__total", u_num(self, "__total") + captures);
  } else {
    u_set(self, "__stoppable", zxv_boolean(0));
  }
  if (at || !stoppable) {
    captures = JSON_NEVER;
  } else {
    u_number(self, "__ends", u_num(self, "__ends") + 1);
  }
  return json_pattern_record(root, processor, captures, at);
}

typedef struct {
  int start, end, capture;
  int escaped, quoted, brackets, at, keys, star, deep;
  int each, captures;
} PatternScan;

static void json_pattern_error(const char *text) {
  json_fail("IllegalArgumentException", zxv_string(text), zxv_null());
}

static void json_pattern_match(zx_value data, zx_value matches, PatternScan *scan) {
  zx_value name = json_slice(data, scan->start, scan->end - scan->start);
  if (scan->quoted) {
    name = zxv_units(name, 1, zxv_length(name) - 2);
  }
  if (scan->escaped) {
    name = zxv_method1(zxv_method1(name, "split", zxv_string("''")), "join",
                       zxv_string("'"));
  }
  int flags = MATCH_FOUND;
  if (scan->at || scan->each) {
    flags |= MATCH_PROCESS;
  }
  if (scan->capture >= 0) {
    flags |= MATCH_CAPTURE;
    flags |= scan->brackets ? MATCH_ARRAY : 0;
    flags |= scan->each ? MATCH_SINGLE : 0;
  }
  if (scan->keys) {
    flags |= MATCH_KEYS;
  }
  u_push(matches, json_match_new(name, flags, scan->star, scan->deep));
  if (scan->deep && (flags & MATCH_PROCESS)) {
    scan->each = 1;
  }
  scan->escaped = scan->quoted = scan->brackets = scan->at = scan->keys = scan->star =
      scan->deep = 0;
}

/* Links a level behind PREV. A first level hangs below the unnamed root. */
static zx_value json_pattern_level(zx_value matches, int each, zx_value back,
                                   zx_value prev) {
  zx_value level = json_level_new(matches, each, back);
  if (u_is_null(prev)) {
    if (json_flag(level, "deep")) {
      return level;
    }
    prev = json_level_new(zxv_list(json_match_new(zxv_string("."), 0, 0, 0)), 0,
                          zxv_null());
  }
  u_set(prev, "next", level);
  u_set(prev, "nextDeep", u_get(level, "deep"));
  u_set(level, "prev", prev);
  return level;
}

static zx_value json_pattern_run(zx_value context, zx_value args) {
  zx_value self = u_at(context, 0), data = u_at(context, 1), matches = zxv_array();
  zx_value root = zxv_null(), prev = zxv_null(), back = zxv_null();
  PatternScan scan = {0, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  int at = 0, end = zxv_length(data), state = 1, done = 0;
  while (!done && state) {
    int todo;
    if (at == end) {
      todo = state_end(&pattern_table, state);
      done = 1;
    } else {
      todo = state_step(&pattern_table, &state, u_at_number(data, at));
    }
    for (int left = pattern_actions[todo++]; left; left--) {
      switch (pattern_actions[todo++]) {
      case 0:
        scan.start = at;
        break;
      case 1:
        scan.end = at;
        break;
      case 2:
        scan.escaped = 1;
        break;
      case 3:
        scan.quoted = 1;
        break;
      case 4:
        json_pattern_match(data, matches, &scan);
        break;
      case 5:
        scan.brackets = 1;
        if (scan.capture < 0) {
          json_pattern_error("[] must be within a capture.");
        }
        break;
      case 6:
        scan.at = 1;
        break;
      case 7:
        scan.star = scan.keys = scan.captures = 1;
        break;
      case 8:
        scan.star = 1;
        break;
      case 9:
        scan.deep = 1;
        break;
      case 10:
        scan.capture = zxv_length(matches);
        break;
      case 11:
        scan.capture = -1;
        scan.captures = 1;
        break;
      case 12:
        for (int i = scan.capture; i < (int)zxv_length(matches); i++) {
          zx_value match = u_at(matches, i);
          u_number(match, "flags", (int)u_num(match, "flags") | MATCH_PROCESS);
        }
        break;
      case 13: {
        zx_value level = json_pattern_level(matches, scan.each, back, prev);
        if (json_flag(level, "deep")) {
          if (zxv_length(matches) > 1) {
            json_pattern_error("** cannot have other matches at the same level.");
          }
          back = level;
        }
        matches = zxv_array();
        if (u_is_null(root)) {
          zx_value above = u_get(level, "prev");
          root = u_is_null(above) ? level : above;
        }
        prev = level;
        break;
      }
      }
    }
    if (!done && state) {
      at++;
    }
  }
  if (at < end) {
    int start = at > 32 ? at - 32 : 0, rest = end - at < 64 ? end - at : 64;
    zx_value text = zxv_concat(zxv_string("Error parsing pattern near: "),
                               json_slice(data, start, at - start));
    json_fail(
        "IllegalArgumentException",
        zxv_concat(zxv_concat(text, zxv_string("ERROR")), json_slice(data, at, rest)),
        zxv_null());
  }
  if (!scan.captures) {
    json_pattern_error("A capture is required.");
  }
  return json_pattern_new(self, root, u_at(context, 2));
}

static zx_value json_pattern_parse(zx_value self, zx_value text, zx_value processor) {
  zx_value result = zxv_protect(
      zxv_bind(json_pattern_run, zxv_list(self, json_units(text), processor)));
  if (!zxv_truth(u_at(result, 0))) {
    json_fail("IllegalArgumentException",
              zxv_concat(zxv_string("Error parsing pattern: "), text), u_at(result, 1));
  }
  return u_at(result, 1);
}
#endif
