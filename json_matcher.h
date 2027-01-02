#ifndef GDX_JSON_MATCHER_H
#define GDX_JSON_MATCHER_H
#include "json_pattern.h"

/* libGDX 1.14.2 JsonMatcher (Apache-2.0): captures parts of a document while it is
 * skimmed, and stops as soon as every pattern has what it wants. */
#define JSON_MATCHER_NAME "com.badlogic.gdx.utils.JsonMatcher"
#define JSON_PROCESSOR_NAME "com.badlogic.gdx.utils.JsonMatcher.Processor"

static zx_value json_patterns(zx_value self) {
  return u_get(self, "__patterns");
}

static zx_value json_type_value(int object) {
  zx_value types = zxv_import("./contracts.c", "ValueType");
  return u_get(types, object ? "object" : "array");
}

static void json_matcher_active(zx_value self, int parsing) {
  if (parsing ? !u_is_null(u_get(self, "__data"))
              : u_is_null(u_get(self, "__processing"))) {
    json_error("IllegalStateException");
  }
}

static void json_clear_capture(zx_value pattern) {
  zx_value capture = u_get(pattern, "capture");
  u_number(pattern, "captured", 0);
  u_set(capture, "name", zxv_null());
  u_set(capture, "child", zxv_null());
  u_set(capture, "last", zxv_null());
  u_number(capture, "size", 0);
  json_set_kind(capture, JV_OBJECT);
}

static void json_pattern_reset(zx_value pattern) {
  zx_value root = u_get(pattern, "root");
  for (zx_value level = root; !u_is_null(level); level = u_get(level, "next")) {
    u_number(level, "dead", JSON_NEVER);
  }
  json_clear_capture(pattern);
  u_set(pattern, "all", u_get(pattern, "fromRoot"));
  u_set(pattern, "stack", zxv_array());
  u_set(pattern, "current", root);
}

static zx_value json_add_pattern(zx_value self, zx_value args) {
  zx_value text = u_at(args, 0), processor = u_at(args, 1), pattern;
  json_matcher_active(self, 1);
  if (u_is_null(text)) {
    record_null();
  }
  if (u_is_undefined(processor)) {
    processor = zxv_null();
  }
  if (zxv_length(text)) {
    pattern = json_pattern_parse(self, text, processor);
  } else {
    pattern = json_pattern_record(json_level_new(zxv_array(), 0, zxv_null()), processor,
                                  JSON_NEVER, 0);
    u_set(pattern, "all", zxv_boolean(1));
    u_set(pattern, "fromRoot", zxv_boolean(1));
    u_number(self, "__ends", u_num(self, "__ends") + 1);
  }
  /* A parse without patterns keeps the list it started with. */
  zx_value patterns = zxv_method0(json_patterns(self), "slice");
  u_push(patterns, pattern);
  u_set(self, "__patterns", patterns);
  return zxv_number(zxv_length(patterns) - 1);
}

static void json_capture_root(zx_value self) {
  u_set(self, "__original", json_patterns(self));
  if (zxv_length(json_patterns(self))) {
    return;
  }
  if (u_is_null(u_get(self, "__everything"))) {
    json_add_pattern(self, zxv_list(zxv_string("")));
    u_set(self, "__everything", json_patterns(self));
  } else {
    u_set(self, "__patterns", u_get(self, "__everything"));
  }
}

static zx_value json_token_name(zx_value name) {
  return u_is_null(name) ? name : json_token_string(name, zxv_array());
}

static void json_capture_value(zx_value pattern, int flags, zx_value name,
                               zx_value value) {
  zx_value capture = u_get(pattern, "capture"), key = json_token_name(name);
  if (flags & MATCH_SINGLE) {
    u_set(capture, "name", key);
    if (flags & MATCH_ARRAY) {
      if (u_num(pattern, "captured") == 0) {
        json_set_kind(capture, JV_ARRAY);
      }
      zxv_method1(capture, "addChild", value);
    } else {
      zxv_method1(capture, "set", value);
    }
    return;
  }
  if (u_is_null(key)) {
    key = zxv_string("");
  }
  if (!(flags & MATCH_ARRAY)) {
    zxv_method2(capture, "setChild", key, value);
    return;
  }
  zx_value array = json_find(capture, key, 0);
  if (u_is_null(array)) {
    array = json_new(zxv_null(), zxv_list(json_type_value(0)));
    zxv_method2(capture, "addChild", key, array);
  }
  zxv_method1(array, "addChild", value);
  u_set(value, "parent", array);
}

static void json_captured(zx_value self, zx_value pattern) {
  if (json_flag(self, "__stoppable")) {
    int count = u_num(self, "__captured") + 1;
    u_number(self, "__captured", count);
    if (count >= u_num(self, "__total")) {
      json_stop(self, zxv_array());
    }
  }
  u_number(pattern, "captured", u_num(pattern, "captured") + 1);
  if (u_num(pattern, "captured") >= u_num(pattern, "total")) {
    zx_value level = u_get(pattern, "current");
    u_number(level, "pop", -1);
    u_number(level, "dead", -1);
  }
}

static void json_capture_start(zx_value pattern, int flags, zx_value name, int object) {
  zx_value type = json_type_value(object), capture;
  if ((flags & (MATCH_SINGLE | MATCH_ARRAY)) == MATCH_SINGLE) {
    capture = u_get(pattern, "capture");
    u_set(capture, "valueType", type);
    u_set(capture, "name", json_token_name(name));
  } else {
    capture = json_new(zxv_null(), zxv_list(type));
    json_capture_value(pattern, flags, name, capture);
  }
  u_push(u_get(pattern, "stack"), capture);
  u_set(pattern, "all", zxv_boolean(1));
}

static void json_capture_inside(zx_value self, zx_value pattern, zx_value name,
                                zx_value value) {
  zx_value stack = u_get(pattern, "stack");
  int depth = zxv_length(stack);
  if (!depth) {
    zxv_method1(u_get(pattern, "capture"), "set", value);
    json_captured(self, pattern);
    return;
  }
  zx_value parent = u_at(stack, depth - 1);
  if (u_is_null(name)) {
    zxv_method1(parent, "addChild", value);
  } else {
    zxv_method2(parent, "setChild", json_token_name(name), value);
  }
}

static void json_process_with(zx_value processor, zx_value capture) {
  if (u_is_function(processor)) {
    zxv_call1(processor, capture);
  } else {
    zxv_method1(processor, "process", capture);
  }
}

/* Any of the three processors may reject the capture before the next sees it. */
static zx_value json_process_run(zx_value context, zx_value args) {
  zx_value self = u_at(context, 0), pattern = u_at(context, 1),
           capture = u_get(pattern, "capture");
  static const char *const owners[] = {"processor", "__processor"};
  for (int i = 0; i < 2; i++) {
    zx_value processor = u_get(i ? self : pattern, owners[i]);
    if (!u_is_null(processor)) {
      json_process_with(processor, capture);
      if (json_flag(self, "__rejected")) {
        return zxv_undefined();
      }
    }
  }
  json_hook(self, "process", zxv_list(capture));
  return zxv_undefined();
}

static void json_process(zx_value self, zx_value pattern, int clear) {
  if (u_num(pattern, "captured") == 0) {
    return;
  }
  u_set(self, "__rejected", zxv_boolean(0));
  u_set(self, "__processing", pattern);
  zx_value result = zxv_protect(zxv_bind(json_process_run, zxv_list(self, pattern)));
  if (clear) {
    json_clear_capture(pattern);
  } else {
    u_set(pattern, "capture", json_empty_object());
  }
  u_set(self, "__processing", zxv_null());
  if (!zxv_truth(u_at(result, 0))) {
    zxv_throw(u_at(result, 1));
  }
}

/* The flags of the first name in LEVEL that accepts NAME. */
static int json_level_match(zx_value level, zx_value name) {
  while (!u_is_null(level)) {
    zx_value matches = u_get(level, "matches");
    for (int i = 0; i < (int)zxv_length(matches); i++) {
      zx_value match = u_at(matches, i);
      if (json_flag(match, "any") ||
          (!u_is_null(name) && json_token_equals(name, u_get(match, "name")))) {
        return u_num(match, "flags");
      }
    }
    level = json_flag(level, "nextDeep") ? u_get(level, "next") : zxv_null();
  }
  return 0;
}

/* A container that starts below the root. Returns 1 when parsing must stop. */
static int json_push_pattern(zx_value self, zx_value pattern, zx_value name,
                             int object) {
  int depth = u_num(self, "__depth");
  if (json_flag(pattern, "all")) {
    zx_value value = json_new(zxv_null(), zxv_list(json_type_value(object)));
    json_capture_inside(self, pattern, name, value);
    u_push(u_get(pattern, "stack"), value);
    return 0;
  }
  zx_value level = u_get(pattern, "current");
  if (depth > u_num(level, "dead")) {
    return 0;
  }
  zx_value next = u_get(level, "next");
  int flags = json_level_match(next, name);
  if (!flags) {
    if (!json_flag(level, "deep")) {
      if (u_is_null(u_get(level, "back"))) {
        u_number(level, "dead", depth);
      } else {
        u_set(pattern, "current", u_get(level, "back"));
      }
    }
    return 0;
  }
  while (flags) {
    if (flags & MATCH_PROCESS) {
      json_process(self, pattern, 1);
      if (json_stopped(self)) {
        return 1;
      }
    }
    if (flags & MATCH_CAPTURE) {
      if (!(flags & MATCH_KEYS)) {
        json_capture_start(pattern, flags, name, object);
      } else if (u_is_null(name)) {
        record_null();
      } else {
        json_capture_value(pattern, flags, zxv_null(),
                           json_token_value(name, zxv_array()));
        json_captured(self, pattern);
      }
      break;
    }
    u_set(pattern, "current", next);
    u_number(next, "pop", depth);
    zx_value after = u_get(next, "next");
    if (!json_flag(next, "deep") || u_is_null(after)) {
      break;
    }
    flags = json_level_match(after, name);
    next = after;
  }
  return 0;
}

static zx_value json_matcher_push(zx_value self, zx_value args) {
  zx_value name = u_at(args, 0), path = u_get(self, "__path");
  int object = zxv_truth(u_at(args, 1)), depth = u_num(self, "__depth");
  u_push(path, u_is_null(name) ? zxv_number(object ? 0 : 1) : u_get(name, "start"));
  u_push(path, u_is_null(name) ? zxv_number(0) : u_get(name, "length"));
  zx_value patterns = json_patterns(self);
  for (int i = 0; i < (int)zxv_length(patterns); i++) {
    zx_value pattern = u_at(patterns, i);
    if (depth) {
      if (json_push_pattern(self, pattern, name, object)) {
        return zxv_undefined();
      }
    } else if (json_flag(pattern, "fromRoot")) {
      json_capture_start(pattern, MATCH_SINGLE, zxv_null(), object);
    }
  }
  u_number(self, "__depth", depth + 1);
  return zxv_undefined();
}

static zx_value json_matcher_pop(zx_value self, zx_value args) {
  zx_value patterns = json_patterns(self), path = u_get(self, "__path");
  int depth = u_num(self, "__depth") - 1;
  for (int i = 0; i < (int)zxv_length(patterns); i++) {
    zx_value pattern = u_at(patterns, i);
    if (json_flag(pattern, "all")) {
      zx_value stack = u_get(pattern, "stack");
      if (!zxv_length(stack)) {
        json_error("IllegalStateException");
      }
      zxv_method0(stack, "pop");
      if (zxv_length(stack)) {
        continue;
      }
      u_set(pattern, "all", u_get(pattern, "fromRoot"));
      json_captured(self, pattern);
    }
    zx_value level = u_get(pattern, "current");
    for (;;) {
      if (u_num(level, "dead") == depth) {
        u_number(level, "dead", JSON_NEVER);
      }
      int leaves = u_num(level, "pop") == depth;
      if (json_flag(level, "each") || (leaves && json_flag(level, "pops"))) {
        json_process(self, pattern, 1);
        if (json_stopped(self)) {
          return zxv_undefined();
        }
      }
      if (!leaves || u_is_null(u_get(level, "prev"))) {
        break;
      }
      level = u_get(level, "prev");
      u_set(pattern, "current", level);
    }
  }
  u_number(self, "__depth", depth);
  zxv_method0(path, "pop");
  zxv_method0(path, "pop");
  return zxv_undefined();
}

/* A plain value below the root. Returns 1 when parsing must stop. */
static int json_value_pattern(zx_value self, zx_value pattern, zx_value name,
                              zx_value value) {
  zx_value level = u_get(pattern, "current");
  if (u_num(self, "__depth") > u_num(level, "dead")) {
    return 0;
  }
  zx_value next = u_get(level, "next");
  int flags = json_level_match(next, name);
  while (flags) {
    if (flags & MATCH_PROCESS) {
      json_process(self, pattern, 1);
      if (json_stopped(self)) {
        return 1;
      }
    }
    if (flags & MATCH_CAPTURE) {
      int keys = (flags & MATCH_KEYS) != 0;
      if (!keys || !u_is_null(name)) {
        json_capture_value(pattern, flags, keys ? zxv_null() : name,
                           json_token_value(keys ? name : value, zxv_array()));
        json_captured(self, pattern);
      }
      if (flags & MATCH_PROCESS) {
        json_process(self, pattern, 1);
        if (json_stopped(self)) {
          return 1;
        }
      }
      break;
    }
    zx_value after = u_get(next, "next");
    if (!json_flag(next, "deep") || u_is_null(after)) {
      break;
    }
    flags = json_level_match(after, name);
    next = after;
  }
  return 0;
}

static zx_value json_matcher_value(zx_value self, zx_value args) {
  zx_value patterns = json_patterns(self), name = u_at(args, 0), value = u_at(args, 1);
  for (int i = 0; i < (int)zxv_length(patterns); i++) {
    zx_value pattern = u_at(patterns, i);
    if (json_flag(pattern, "all")) {
      json_capture_inside(self, pattern, name, json_token_value(value, zxv_array()));
    } else if (json_value_pattern(self, pattern, name, value)) {
      break;
    }
  }
  return zxv_undefined();
}

static zx_value json_matcher_run(zx_value context, zx_value args) {
  zx_value self = u_at(context, 0), source = u_at(context, 1);
  json_skim(self, u_at(source, 0), u_int(source, 1), u_int(source, 2));
  zx_value patterns = json_patterns(self);
  for (int i = 0; i < (int)zxv_length(patterns); i++) {
    json_process(self, u_at(patterns, i), 0);
  }
  json_hook(self, "parseEnd", zxv_array());
  return zxv_undefined();
}

static zx_value json_matcher_parse(zx_value self, zx_value args) {
  zx_value loaded = json_from_file(self, args);
  if (!u_is_null(loaded)) {
    return u_at(loaded, 0);
  }
  zx_value source = json_source(args);
  json_matcher_active(self, 1);
  json_hook(self, "parseStart", zxv_array());
  json_capture_root(self);
  u_set(self, "__data", u_at(source, 0));
  zx_value result = zxv_protect(zxv_bind(json_matcher_run, zxv_list(self, source))),
           patterns = json_patterns(self);
  for (int i = 0; i < (int)zxv_length(patterns); i++) {
    json_pattern_reset(u_at(patterns, i));
  }
  u_set(self, "__patterns", u_get(self, "__original"));
  u_number(self, "__depth", 0);
  u_number(self, "__captured", 0);
  u_set(self, "__data", zxv_null());
  u_set(self, "__path", zxv_array());
  if (!zxv_truth(u_at(result, 0))) {
    zxv_throw(u_at(result, 1));
  }
  return zxv_undefined();
}

/* The captures without @, which processors see only after the last character. */
static zx_value json_matcher_result(zx_value self) {
  json_capture_root(self);
  int count = u_num(self, "__ends");
  if (!count) {
    json_fail("IllegalStateException",
              zxv_string("Must have at least one pattern without @."), zxv_null());
  }
  zx_value patterns = json_patterns(self),
           list = json_new(zxv_null(), zxv_list(json_type_value(0)));
  for (int i = 0; i < (int)zxv_length(patterns); i++) {
    zx_value pattern = u_at(patterns, i);
    if (json_flag(pattern, "at")) {
      continue;
    }
    if (count == 1) {
      return u_get(pattern, "capture");
    }
    zxv_method1(list, "addChild", u_get(pattern, "capture"));
  }
  return list;
}

static zx_value json_matcher_parse_value(zx_value self, zx_value args) {
  zx_value value = json_matcher_result(self);
  json_matcher_parse(self, args);
  return value;
}

static zx_value json_path_part(zx_value self, int at) {
  zx_value path = u_get(self, "__path");
  int start = u_int(path, at), length = u_int(path, at + 1);
  if (!length) {
    return zxv_string(start ? "[]" : "{}");
  }
  return json_slice(u_get(self, "__data"), start, length);
}

enum {
  MATCH_SET_PROCESSOR,
  MATCH_STOP,
  MATCH_END,
  MATCH_REJECT,
  MATCH_REJECT_ALL,
  MATCH_CLEAR,
  MATCH_CLEAR_ALL,
  MATCH_DEPTH,
  MATCH_PATTERN,
  MATCH_PATH,
  MATCH_PARENT
};

/* reject() and clear() act on one pattern, or on all of them. */
static void json_matcher_drop(zx_value self, int reject, int all, zx_value index) {
  zx_value patterns = json_patterns(self), chosen = u_get(self, "__processing");
  int at = u_is_undefined(index) ? -1 : gdx_i32(zxv_as_number(index));
  json_matcher_active(self, 0);
  if (at >= (int)zxv_length(patterns) || (!u_is_undefined(index) && at < 0)) {
    json_error("ArrayIndexOutOfBoundsException");
  }
  if (at >= 0) {
    chosen = u_at(patterns, at);
  }
  for (int i = 0; i < (int)zxv_length(patterns); i++) {
    zx_value pattern = u_at(patterns, i);
    if (!all && !zxv_equal(pattern, chosen)) {
      continue;
    }
    if (reject) {
      u_number(u_get(pattern, "current"), "dead", u_num(self, "__depth") - 1);
    } else {
      json_clear_capture(pattern);
    }
  }
  if (reject) {
    u_set(self, "__rejected", zxv_boolean(1));
  }
}

static zx_value json_matcher_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  zx_value path = u_get(self, "__path");
  int op = u_int(binding, 1), size = zxv_length(path);
  switch (op) {
  case MATCH_SET_PROCESSOR:
    u_set(self, "__processor", first);
    break;
  case MATCH_STOP:
    u_set(self, "__rejected", zxv_boolean(1));
    json_matcher_drop(self, 0, 1, zxv_undefined());
    return json_stop(self, args);
  case MATCH_END:
    return json_stop(self, args);
  case MATCH_REJECT:
  case MATCH_REJECT_ALL:
    json_matcher_drop(self, 1, op == MATCH_REJECT_ALL, first);
    break;
  case MATCH_CLEAR:
  case MATCH_CLEAR_ALL:
    json_matcher_drop(self, 0, op == MATCH_CLEAR_ALL, first);
    break;
  case MATCH_DEPTH:
    return u_get(self, "__depth");
  case MATCH_PATTERN: {
    zx_value patterns = json_patterns(self), chosen = u_get(self, "__processing");
    for (int i = 0; i < (int)zxv_length(patterns); i++) {
      if (zxv_equal(u_at(patterns, i), chosen)) {
        return zxv_number(i);
      }
    }
    return zxv_number(-1);
  }
  case MATCH_PATH: {
    zx_value text = zxv_string("");
    for (int i = 0; i < size; i += 2) {
      if (i) {
        text = zxv_concat(text, zxv_string("/"));
      }
      text = zxv_concat(text, json_path_part(self, i));
    }
    return text;
  }
  case MATCH_PARENT: {
    int at = size - (u_is_undefined(first) ? 0 : u_int(args, 0) * 2);
    if (at > size) {
      json_error("IndexOutOfBoundsException");
    }
    return at < 2 ? zxv_string("") : json_path_part(self, at - 2);
  }
  }
  return zxv_undefined();
}

static zx_value json_matcher_new(zx_value context, zx_value args) {
  zx_value self = json_skimmer_new(zxv_null(), zxv_array());
  static const char *const lists[] = {"__original", "__everything", "__data",
                                      "__processing", "__processor"};
  for (int i = 0; i < u_count(lists); i++) {
    u_set(self, lists[i], zxv_null());
  }
  static const char *const counts[] = {"__depth", "__captured", "__total", "__ends"};
  for (int i = 0; i < u_count(counts); i++) {
    u_number(self, counts[i], 0);
  }
  u_set(self, "__patterns", zxv_array());
  u_set(self, "__path", zxv_array());
  u_set(self, "__stoppable", zxv_boolean(1));
  u_set(self, "__rejected", zxv_boolean(0));
  zx_value methods;
  if (gdx_class(self, "json_matcher", 0, &methods)) {
    static const char *const names[] = {"setProcessor", "stop",  "end",      "reject",
                                        "rejectAll",    "clear", "clearAll", "depth",
                                        "pattern",      "path",  "parent"};
    gdx_share_self(methods, "push", json_matcher_push);
    gdx_share_self(methods, "pop", json_matcher_pop);
    gdx_share_self(methods, "value", json_matcher_value);
    gdx_share_self(methods, "parse", json_matcher_parse);
    gdx_share_self(methods, "parseValue", json_matcher_parse_value);
    gdx_share_self(methods, "addPattern", json_add_pattern);
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], json_matcher_call, i, 0);
    }
    gdx_identify(methods, JSON_MATCHER_NAME);
  }

  /* Java passes the patterns as one array and other languages as arguments. */
  zx_value patterns = zxv_is_array(u_at(args, 0)) ? u_at(args, 0) : args;
  for (int i = 0; i < (int)zxv_length(patterns); i++) {
    if (!u_is_undefined(u_at(patterns, i))) {
      json_add_pattern(self, zxv_list(u_at(patterns, i)));
    }
  }
  return self;
}
#endif
