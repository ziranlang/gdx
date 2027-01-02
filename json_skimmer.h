#ifndef GDX_JSON_SKIMMER_H
#define GDX_JSON_SKIMMER_H
#include "json_reader.h"

/* libGDX 1.14.2 JsonSkimmer (Apache-2.0): the same input reported as events. The
 * two tokens are reused, so a callback copies what it keeps. */
#define JSON_SKIMMER_NAME "com.badlogic.gdx.utils.JsonSkimmer"
#define JSON_TOKEN_NAME "com.badlogic.gdx.utils.JsonSkimmer.JsonToken"

enum { SKIM_IN_OBJECT = 4, SKIM_IN_ARRAY = 20 };

enum { TOKEN_NULL, TOKEN_TRUE, TOKEN_FALSE, TOKEN_OTHER };

/* JsonSkimmer does nothing in its own callbacks. */
static void json_hook(zx_value self, const char *name, zx_value args) {
  if (u_is_function(u_get(self, name))) {
    gdx_invoke(self, name, args);
  }
}

static void json_token_type(zx_value token, int type) {
  static const char *const names[] = {"nullValue", "trueValue", "falseValue", "other"};
  u_set(token, "type", u_get(zxv_import("./contracts.c", "TokenType"), names[type]));
}

static int json_token_kind(zx_value token) {
  return zxv_as_number(zxv_method0(u_get(token, "type"), "ordinal"));
}

static void json_token_escape_error(const char *text) {
  json_fail("SerializationException", zxv_string(text), zxv_null());
}

static zx_value json_token_unescape(zx_value data, int start, int count) {
  zx_value units = zxv_array();
  for (int i = start, end = start + count; i < end;) {
    int unit = u_at_number(data, i++);
    if (unit == '\\') {
      if (i == end) {
        json_token_escape_error("Illegal escape sequence: \\");
      }
      unit = u_at_number(data, i++);
      if (unit == 'u') {
        if (i + 4 > end) {
          json_token_escape_error("Illegal escape sequence: \\u");
        }
        unit = 0;
        for (int k = 0; k < 4; k++) {
          int digit = json_hex(u_at_number(data, i++));
          if (digit < 0) {
            json_error("IllegalArgumentException");
          }
          unit = unit * 16 + digit;
        }
      } else {
        int plain = json_escape(unit);
        if (!plain) {
          json_bad_escape(unit);
        }
        unit = plain;
      }
    }
    u_push(units, zxv_number(unit));
  }
  return json_slice(units, 0, zxv_length(units));
}

static zx_value json_token_string(zx_value token, zx_value args) {
  if (json_token_kind(token) == TOKEN_NULL) {
    return zxv_string("null");
  }
  zx_value data = u_get(token, "chars");
  int start = u_num(token, "start"), count = u_num(token, "length");
  return zxv_truth(u_get(token, "unescape")) ? json_token_unescape(data, start, count)
                                             : json_slice(data, start, count);
}

static int json_token_equals(zx_value token, zx_value text) {
  if (u_is_null(text)) {
    return 0;
  }
  if (zxv_truth(u_get(token, "unescape"))) {
    return zxv_equal(json_token_string(token, zxv_array()), text);
  }
  int count = u_num(token, "length"), start = u_num(token, "start");
  if ((int)zxv_length(text) != count) {
    return 0;
  }
  zx_value data = u_get(token, "chars");
  for (int i = 0; i < count; i++) {
    if (u_at_number(data, start + i) != zxv_char_code(text, i)) {
      return 0;
    }
  }
  return 1;
}

static zx_value json_token_test(zx_value token, zx_value args) {
  return zxv_boolean(json_token_equals(token, u_at(args, 0)));
}

static zx_value json_token_value(zx_value token, zx_value args) {
  int kind = json_token_kind(token);
  zx_value value = kind == TOKEN_NULL    ? zxv_null()
                   : kind == TOKEN_OTHER ? json_token_string(token, args)
                                         : zxv_boolean(kind == TOKEN_TRUE);
  return json_new(zxv_null(), zxv_list(value));
}

static zx_value json_token_new(zx_value context, zx_value args) {
  zx_value token = zxv_record("chars", zxv_null(), "start", zxv_number(0), "length",
                              zxv_number(0), "unescape", zxv_boolean(0));
  json_token_type(token, TOKEN_OTHER);
  zx_value methods;
  if (gdx_class(token, "json_token", 0, &methods)) {
    gdx_share_self(methods, "equalsString", json_token_test);
    gdx_share_self(methods, "toString", json_token_string);
    gdx_share_self(methods, "value", json_token_value);
    gdx_identify(methods, JSON_TOKEN_NAME);
  }

  return token;
}

/* The last position before END that is not a space or tab. An empty word ends
 * before START. */
static int json_trim(zx_value data, int start, int end) {
  while (--end > start) {
    int unit = u_at_number(data, end);
    if (unit != ' ' && unit != '\t') {
      break;
    }
  }
  return end;
}

static int json_token_word(zx_value data, int start, int count) {
  zx_value text =
      count == 4 || count == 5 ? json_slice(data, start, count) : zxv_string("");
  return u_is(text, "true")    ? TOKEN_TRUE
         : u_is(text, "null")  ? TOKEN_NULL
         : u_is(text, "false") ? TOKEN_FALSE
                               : TOKEN_OTHER;
}

static zx_value json_skim_run(zx_value run, zx_value args) {
  zx_value self = u_get(run, "self"), data = u_get(run, "data"), stack = zxv_array(),
           title = u_get(self, "__name"), value = u_get(self, "__value");
  /* STRING is the token being read; NAMED means that the next event has a name. */
  zx_value string = value;
  int at = u_num(run, "at"), end = u_num(run, "end"), state = 1, done = 0, named = 0;
  while (!done && state) {
    int todo;
    if (at == end) {
      todo = state_end(&skimmer_table, state);
      done = 1;
    } else {
      todo = state_step(&skimmer_table, &state, json_unit(run, data, at));
    }
    for (int left = skimmer_actions[todo++]; left; left--) {
      int op = skimmer_actions[todo++], escaped = 0;
      u_number(run, "at", at);
      switch (op) {
      case 0:
      case 2:
        json_hook(self, "push",
                  zxv_list(named ? title : zxv_null(), zxv_boolean(op == 0)));
        if (json_stopped(self)) {
          return zxv_undefined();
        }
        named = 0;
        u_push(stack, zxv_number(state));
        state = op ? SKIM_IN_ARRAY : SKIM_IN_OBJECT;
        break;
      case 1:
      case 3:
        json_hook(self, "pop", zxv_array());
        if (json_stopped(self)) {
          return zxv_undefined();
        }
        if (!zxv_length(stack)) {
          json_error("ArrayIndexOutOfBoundsException");
        }
        state = zxv_as_number(zxv_method0(stack, "pop"));
        break;
      case 4:
        at = json_comment(run, data, at, end);
        break;
      case 5:
      case 6: {
        int start = at;
        u_number(string, "start", start);
        at = json_trim(data, start, json_bare(run, data, at, end, op == 5, &escaped));
        u_number(string, "length", at - start + 1);
        if (op == 6) {
          json_token_type(string, json_token_word(data, start, at - start + 1));
        }
        break;
      }
      case 7: {
        int start = ++at;
        u_number(string, "start", start);
        at = json_quoted(run, data, at, end, &escaped);
        u_number(string, "length", at - start);
        break;
      }
      case 8:
        named = 1;
        string = title;
        break;
      case 9:
        u_set(title, "unescape", zxv_boolean(0));
        string = value;
        break;
      case 10:
        json_hook(self, "value", zxv_list(named ? title : zxv_null(), value));
        if (json_stopped(self)) {
          return zxv_undefined();
        }
        u_set(value, "unescape", zxv_boolean(0));
        json_token_type(value, TOKEN_OTHER);
        named = 0;
        string = value;
        break;
      }
      if (escaped) {
        u_set(string, "unescape", zxv_boolean(1));
      }
    }
    if (!done && state) {
      at++;
    }
    u_number(run, "at", at);
  }
  return zxv_undefined();
}

static void json_skim(zx_value self, zx_value data, int at, int end) {
  zx_value run = zxv_record("self", self, "data", data, "at", zxv_number(at), "end",
                            zxv_number(end));
  u_set(self, "__stopped", zxv_boolean(0));
  u_set(u_get(self, "__name"), "chars", data);
  u_set(u_get(self, "__value"), "chars", data);
  zx_value result = zxv_protect(zxv_bind(json_skim_run, run));
  int failed = !zxv_truth(u_at(result, 0));
  if (!failed && json_stopped(self)) {
    return;
  }
  at = u_num(run, "at");
  if (at < end) {
    json_near(data, at, end, failed ? u_at(result, 1) : zxv_null());
  }
  if (failed) {
    json_broken(data, u_at(result, 1));
  }
}

static zx_value json_skimmer_parse(zx_value self, zx_value args) {
  zx_value loaded = json_from_file(self, args);
  if (!u_is_null(loaded)) {
    return u_at(loaded, 0);
  }
  zx_value source = json_source(args);
  json_skim(self, u_at(source, 0), u_int(source, 1), u_int(source, 2));
  return zxv_undefined();
}

static zx_value json_skimmer_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("__stopped", zxv_boolean(0), "__name",
                             json_token_new(zxv_null(), zxv_array()), "__value",
                             json_token_new(zxv_null(), zxv_array()));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "parse", json_skimmer_parse);
    gdx_share_self(methods, "stop", json_stop);
    gdx_share_self(methods, "isStopped", json_is_stopped);
    gdx_identify(methods, JSON_SKIMMER_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
