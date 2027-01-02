#ifndef GDX_XML_READER_H
#define GDX_XML_READER_H
#include "json_matcher.h"
#include "xml_element.h"

/* libGDX 1.14.2 XmlReader (Apache-2.0). The Ragel tables are the upstream ones, so the
 * parser accepts the same mistakes. An unfinished parse leaves its elements behind for
 * the next one, as upstream does. */
#define XML_READER_NAME "com.badlogic.gdx.utils.XmlReader"

enum { XML_START = 1, XML_BODY = 15 };

static const unsigned char xml_actions[] = {0, 1, 0, 1, 1, 1, 2, 1, 3, 1, 4, 1, 5, 2, 1,
                                            4, 2, 2, 4, 2, 6, 7, 2, 6, 8, 3, 0, 6, 7};
static const short xml_key_offsets[] = {
    0,  0,  4,  9,  14, 20, 26, 30, 35, 36, 37,  42,  46,  50,  51,  52,  56,  57,
    62, 67, 73, 79, 83, 88, 89, 90, 95, 99, 103, 104, 108, 109, 110, 111, 112, 115};
static const unsigned char xml_trans_keys[] = {
    32, 60, 9,  13, 32, 47, 62, 9,  13, 32, 47, 62, 9,  13, 32, 47, 61, 62, 9,  13,
    32, 47, 61, 62, 9,  13, 32, 61, 9,  13, 32, 34, 39, 9,  13, 34, 34, 32, 47, 62,
    9,  13, 32, 62, 9,  13, 32, 62, 9,  13, 39, 39, 32, 60, 9,  13, 60, 32, 47, 62,
    9,  13, 32, 47, 62, 9,  13, 32, 47, 61, 62, 9,  13, 32, 47, 61, 62, 9,  13, 32,
    61, 9,  13, 32, 34, 39, 9,  13, 34, 34, 32, 47, 62, 9,  13, 32, 62, 9,  13, 32,
    62, 9,  13, 60, 32, 47, 9,  13, 62, 62, 39, 39, 32, 9,  13, 0};
static const unsigned char xml_single_lengths[] = {0, 2, 3, 3, 4, 4, 2, 3, 1, 1, 3, 2,
                                                   2, 1, 1, 2, 1, 3, 3, 4, 4, 2, 3, 1,
                                                   1, 3, 2, 2, 1, 2, 1, 1, 1, 1, 1, 0};
static const unsigned char xml_range_lengths[] = {0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1,
                                                  1, 0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0,
                                                  0, 1, 1, 1, 0, 1, 0, 0, 0, 0, 1, 0};
static const short xml_index_offsets[] = {
    0,  0,  4,  9,  14, 20, 26, 30, 35,  37,  39,  44,  48,  52,  54,  56,  60,  62,
    67, 72, 78, 84, 88, 93, 95, 97, 102, 106, 110, 112, 116, 118, 120, 122, 124, 127};
static const unsigned char xml_indicies[] = {
    0,  2,  0,  1,  2,  1,  1,  2,  3,  5,  6,  7,  5,  4,  9,  10, 1,  11, 9,
    8,  13, 1,  14, 1,  13, 12, 15, 16, 15, 1,  16, 17, 18, 16, 1,  20, 19, 22,
    21, 9,  10, 11, 9,  1,  23, 24, 23, 1,  25, 11, 25, 1,  20, 26, 22, 27, 29,
    30, 29, 28, 32, 31, 30, 34, 1,  30, 33, 36, 37, 38, 36, 35, 40, 41, 1,  42,
    40, 39, 44, 1,  45, 1,  44, 43, 46, 47, 46, 1,  47, 48, 49, 47, 1,  51, 50,
    53, 52, 40, 41, 42, 40, 1,  54, 55, 54, 1,  56, 42, 56, 1,  57, 1,  57, 34,
    57, 1,  1,  58, 59, 58, 51, 60, 53, 61, 62, 62, 1,  1,  0};
static const unsigned char xml_trans_targs[] = {
    1,  0,  2,  3,  3,  4,  11, 34, 5,  4,  11, 34, 5,  6,  7,  6,  7,  8,  13, 9,  10,
    9,  10, 12, 34, 12, 14, 14, 16, 15, 17, 16, 17, 18, 30, 18, 19, 26, 28, 20, 19, 26,
    28, 20, 21, 22, 21, 22, 23, 32, 24, 25, 24, 25, 27, 28, 27, 29, 31, 35, 33, 33, 34};
static const unsigned char xml_trans_actions[] = {
    0, 0,  0,  1,  0, 3, 3, 13, 1, 0,  0, 9,  0, 11, 11, 0, 0, 0,  0, 1, 25,
    0, 19, 5,  16, 0, 1, 0, 1,  0, 0,  0, 22, 1, 0,  0,  3, 3, 13, 1, 0, 0,
    9, 0,  11, 11, 0, 0, 0, 0,  1, 25, 0, 19, 5, 16, 0,  0, 0, 7,  1, 0, 0};
static const StateTable xml_table = {xml_actions,       xml_key_offsets,
                                     xml_trans_keys,    xml_single_lengths,
                                     xml_range_lengths, xml_index_offsets,
                                     xml_indicies,      xml_trans_targs,
                                     xml_trans_actions, NULL};

static zx_value xml_last(zx_value elements) {
  int count = zxv_length(elements);
  return count ? u_at(elements, count - 1) : zxv_null();
}

static zx_value xml_current(zx_value self) {
  zx_value current = u_get(self, "__current");
  if (u_is_null(current)) {
    json_error("NullPointerException");
  }
  return current;
}

/* The protected methods, which a program may replace. */
enum { XML_OPEN, XML_ATTRIBUTE, XML_ENTITY, XML_TEXT, XML_CLOSE };

/* Integer.parseInt(name, 16) cast to a char. */
static zx_value xml_code(zx_value name) {
  int at = 2, count = zxv_length(name), minus = 0;
  double value = 0;
  if (at < count &&
      (zxv_char_code(name, at) == '-' || zxv_char_code(name, at) == '+')) {
    minus = zxv_char_code(name, at++) == '-';
  }
  int empty = at == count;
  for (; at < count; at++) {
    int unit = zxv_char_code(name, at), lower = unit | 32,
        digit = unit >= '0' && unit <= '9'     ? unit - '0'
                : lower >= 'a' && lower <= 'f' ? lower - 'a' + 10
                                               : 16;
    value = value * 16 + digit;
    if (digit > 15 || value > 2147483647.0 + minus) {
      empty = 1;
      break;
    }
  }
  if (empty) {
    json_error("NumberFormatException");
  }
  return zxv_char((unsigned)(int)(minus ? -value : value) & 65535);
}

static zx_value xml_entity(zx_value name) {
  static const char *const names[] = {"lt", "gt", "amp", "apos", "quot"},
                           *const values[] = {"<", ">", "&", "'", "\""};
  for (int i = 0; i < u_count(names); i++) {
    if (u_is(name, names[i])) {
      return zxv_string(values[i]);
    }
  }
  return zxv_starts_with(name, zxv_string("#x")) ? xml_code(name) : zxv_null();
}

static zx_value xml_event(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), elements = u_get(self, "__elements"),
           first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case XML_OPEN: {
    zx_value parent = u_get(self, "__current"),
             child = xml_new(zxv_null(), zxv_list(first, parent));
    if (!u_is_null(parent)) {
      zxv_method1(parent, "addChild", child);
    }
    u_push(elements, child);
    u_set(self, "__current", child);
    break;
  }
  case XML_ATTRIBUTE:
    zxv_method2(xml_current(self), "setAttribute", first, u_at(args, 1));
    break;
  case XML_ENTITY:
    return xml_entity(first);
  case XML_TEXT: {
    zx_value current = xml_current(self), text = zxv_method0(current, "getText");
    zxv_method1(current, "setText", u_is_null(text) ? first : zxv_concat(text, first));
    break;
  }
  case XML_CLOSE: {
    zx_value root = xml_last(elements);
    if (u_is_null(root)) {
      json_fail("IllegalStateException", zxv_string("Array is empty."), zxv_null());
    }
    zxv_method0(elements, "pop");
    u_set(self, "__root", root);
    u_set(self, "__current", xml_last(elements));
  }
  }
  return zxv_undefined();
}

/* Moves past a comment, a CDATA section or a declaration. Returns the new position. */
static int xml_skip(zx_value self, zx_value run, int start, int at) {
  zx_value data = u_get(run, "data");
  const char *mark = "[CDATA[";
  int i = 0;
  while (i < 7 && json_unit(run, data, start + 1 + i) == mark[i]) {
    i++;
  }
  if (i == 7) {
    start += 8;
    at = start + 2;
    while (json_unit(run, data, at - 2) != ']' || json_unit(run, data, at - 1) != ']' ||
           json_unit(run, data, at) != '>') {
      at++;
    }
    gdx_invoke(self, "text", zxv_list(json_slice(data, start, at - start - 2)));
    return at;
  }
  if (json_unit(run, data, start) == '!' && json_unit(run, data, start + 1) == '-' &&
      json_unit(run, data, start + 2) == '-') {
    at = start + 3;
    while (json_unit(run, data, at) != '-' || json_unit(run, data, at + 1) != '-' ||
           json_unit(run, data, at + 2) != '>') {
      at++;
    }
    return at + 2;
  }
  while (json_unit(run, data, at) != '>') {
    at++;
  }
  return at;
}

/* Text without trailing space and with its entities replaced. */
static void xml_value(zx_value self, zx_value run, int start, int end) {
  zx_value data = u_get(run, "data");
  int found = 0;
  while (end != start) {
    int unit = json_unit(run, data, end - 1);
    if (unit != ' ' && unit != '\t' && unit != '\n' && unit != '\r') {
      break;
    }
    end--;
  }
  for (int at = start; at != end;) {
    if (json_unit(run, data, at++) != '&') {
      continue;
    }
    int name_start = at;
    while (at != end) {
      if (json_unit(run, data, at++) != ';') {
        continue;
      }
      zx_value held = u_get(self, "__held"),
               name = json_slice(data, name_start, at - name_start - 1);
      held = zxv_concat(held, json_slice(data, start, name_start - start - 1));
      u_set(self, "__held", held);
      zx_value value = gdx_invoke(self, "entity", zxv_list(name));
      u_set(self, "__held",
            zxv_concat(held, u_is_null(value) || u_is_undefined(value) ? name : value));
      start = at;
      found = 1;
      break;
    }
  }
  zx_value rest = start < end ? json_slice(data, start, end - start) : zxv_string("");
  if (found) {
    rest = zxv_concat(u_get(self, "__held"), rest);
    u_set(self, "__held", zxv_string(""));
  }
  u_set(run, "value", rest);
}

static zx_value xml_run(zx_value run, zx_value args) {
  zx_value self = u_get(run, "self"), data = u_get(run, "data");
  int at = u_num(run, "at"), end = u_num(run, "end"), state = XML_START, start = 0,
      body = 0;
  while (at != end) {
    int actions = state_step(&xml_table, &state, json_unit(run, data, at));
    for (int i = 0; actions && i < xml_actions[actions]; i++) {
      int op = xml_actions[actions + 1 + i], jump = 0;
      switch (op) {
      case 0:
        start = at;
        break;
      case 1: {
        int unit = json_unit(run, data, start);
        if (unit == '?' || unit == '!') {
          at = xml_skip(self, run, start, at);
          jump = 1;
          break;
        }
        body = 1;
        gdx_invoke(self, "open", zxv_list(json_slice(data, start, at - start)));
        break;
      }
      case 2:
        body = 0;
        gdx_invoke(self, "close", zxv_array());
        jump = 1;
        break;
      case 3:
        gdx_invoke(self, "close", zxv_array());
        jump = 1;
        break;
      case 4:
        jump = body;
        break;
      case 5:
        u_set(run, "name", json_slice(data, start, at - start));
        break;
      case 6:
        xml_value(self, run, start, at);
        break;
      case 7:
        gdx_invoke(self, "attribute",
                   zxv_list(u_get(run, "name"), u_get(run, "value")));
        break;
      case 8:
        gdx_invoke(self, "text", zxv_list(u_get(run, "value")));
      }
      if (jump) {
        state = XML_BODY;
        break;
      }
    }
    if (!state) {
      break;
    }
    at++;
  }
  u_number(run, "at", at);
  return zxv_undefined();
}

static zx_value xml_parse_range(zx_value self, zx_value data, int at, int end) {
  zx_value run = zxv_record("self", self, "data", data, "at", zxv_number(at), "end",
                            zxv_number(end), "name", zxv_null(), "value", zxv_null()),
           elements = u_get(self, "__elements");
  xml_run(run, zxv_array());
  at = u_num(run, "at");
  if (at < end) {
    int line = 1;
    for (int i = 0; i < at; i++) {
      line += u_at_number(data, i) == '\n';
    }
    zx_value text = zxv_concat(zxv_string("Error parsing XML on line "),
                               zxv_to_string(zxv_number(line)));
    text = zxv_concat(text, zxv_string(" near: "));
    json_fail("SerializationException",
              zxv_concat(text, json_slice(data, at, end - at < 32 ? end - at : 32)),
              zxv_null());
  }
  zx_value open = xml_last(elements);
  if (!u_is_null(open)) {
    u_set(self, "__elements", zxv_array());
    json_fail("SerializationException",
              zxv_concat(zxv_string("Error parsing XML, unclosed element: "),
                         zxv_method0(open, "getName")),
              zxv_null());
  }
  zx_value root = u_get(self, "__root");
  u_set(self, "__root", zxv_null());
  return root;
}

static zx_value xml_parse_stream(zx_value context, zx_value args) {
  zx_value stream = u_at(context, 1), read = json_read_all(zxv_list(stream), args),
           data = u_at(read, 0), chars = u_get(stream, "chars");
  int count = u_int(read, 1);
  if (!u_is_undefined(chars) && !zxv_truth(chars)) {
    data = json_decode(data, count);
    count = zxv_length(data);
    json_pad(data);
  }
  return xml_parse_range(u_at(context, 0), data, 0, count);
}

static zx_value xml_parse_opened(zx_value context, zx_value args) {
  return gdx_invoke(u_at(context, 0), "parse",
                    zxv_list(json_open_file(u_at(context, 1), args)));
}

static zx_value xml_parse(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0);
  if (u_is_null(first) || u_is_undefined(first)) {
    record_null();
  }
  if (zxv_is_string(first)) {
    zx_value data = json_units(first);
    return xml_parse_range(self, data, 0, zxv_length(data));
  }
  if (!u_is_undefined(u_at(args, 1))) {
    return xml_parse_range(self, first, u_int(args, 1), u_int(args, 2));
  }
  int file = json_is_file(first);
  zx_value context = zxv_list(self, first),
           result = file ? zxv_protect(zxv_bind(xml_parse_opened, context))
                         : zxv_protect(zxv_bind(xml_parse_stream, context)),
           value = u_at(result, 1);
  if (!file && u_is_function(u_get(first, "close"))) {
    zxv_protect(zxv_bind(json_close, first));
  }
  if (zxv_truth(u_at(result, 0))) {
    return value;
  }
  if (file) {
    json_fail("SerializationException",
              zxv_concat(zxv_string("Error parsing file: "),
                         gdx_invoke(first, "toString", zxv_array())),
              value);
  }
  if (json_is_io_error(value)) {
    json_fail("SerializationException", zxv_string(""), value);
  }
  zxv_throw(value);
  return zxv_undefined();
}

static zx_value xml_reader_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("__elements", zxv_array(), "__root", zxv_null(),
                             "__current", zxv_null(), "__held", zxv_string(""));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"open", "attribute", "entity", "text", "close"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], xml_event, i, 0);
    }
    gdx_share_self(methods, "parse", xml_parse);
    gdx_identify(methods, XML_READER_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
