#ifndef GDX_SCENE_TEXT_FIELD_H
#define GDX_SCENE_TEXT_FIELD_H
#define FIELD_STYLE SCENE_BASE "ui.TextField.TextFieldStyle"
#define FIELD_KEYBOARD SCENE_BASE "ui.TextField.OnscreenKeyboard"
#define DIGITS_FILTER SCENE_BASE "ui.TextField.TextFieldFilter.DigitsOnlyFilter"

/* Character.isDigit(char) tests the decimal digit category in the BMP. */
static zx_value field_digit(zx_value self, zx_value args) {
  zx_value v = u_at(args, 1);
  int code = zxv_value_type(v) == ZXV_STRING ? zxv_char_code(v, 0) : u_int(args, 1);
  static const int zeroes[] = {
      0x30,   0x660,  0x6f0,  0x7c0,  0x966,  0x9e6,  0xa66,  0xae6,  0xb66,  0xbe6,
      0xc66,  0xce6,  0xd66,  0xde6,  0xe50,  0xed0,  0xf20,  0x1040, 0x1090, 0x17e0,
      0x1810, 0x1946, 0x19d0, 0x1a80, 0x1a90, 0x1b50, 0x1bb0, 0x1c40, 0x1c50, 0xa620,
      0xa8d0, 0xa900, 0xa9d0, 0xa9f0, 0xaa50, 0xabf0, 0xff10};
  for (int i = 0; i < u_count(zeroes); i++) {
    if (code >= zeroes[i] && code < zeroes[i] + 10) {
      return zxv_boolean(1);
    }
  }
  return zxv_boolean(0);
}

static zx_value field_digits_new(zx_value binding, zx_value args) {
  zx_value filter = zxv_record("acceptChar", zxv_bind(field_digit, zxv_null()));
  gdx_identify(filter, SCENE_BASE "ui.TextField.TextFieldFilter");
  return gdx_identify(filter, DIGITS_FILTER);
}

/* The methods of a text field that a subclass may replace, as in field_hooks. */
enum {
  FIELD_INITIALIZE,
  FIELD_LISTENER_NEW,
  FIELD_LETTER,
  FIELD_WORD_CHARACTER,
  FIELD_WORD,
  FIELD_OFFSETS,
  FIELD_BACKGROUND,
  FIELD_TEXT_Y,
  FIELD_DRAW_BACKGROUND,
  FIELD_DRAW_SELECTION,
  FIELD_DRAW_TEXT,
  FIELD_DRAW_MESSAGE,
  FIELD_DRAW_CURSOR,
  FIELD_DISPLAY,
  FIELD_MOVE,
  FIELD_CONTINUE
};

static zx_value field_ask(zx_value self, int method, zx_value args) {
  return hook_call(self, field_hooks, method, args);
}

static zx_value field_slice(zx_value text, int from, int to) {
  return zxv_method2(text, "slice", zxv_number(from), zxv_number(to));
}

static zx_value field_font(zx_value self) {
  return u_get(u_get(self, "_style"), "font");
}

static zx_value field_font_data(zx_value self) {
  return zxv_method0(field_font(self), "getData");
}

static int field_area(zx_value self) {
  return zxv_truth(u_get(self, "_area"));
}

static int field_length(zx_value self) {
  return zxv_length(u_get(self, "text"));
}

static int field_change(zx_value self, zx_value old, zx_value text);

/* ---- Undo ----
 * "_states" holds the texts before each edit, and "_undo" the place in them. */

static zx_value field_state(zx_value self) {
  return zxv_record("text", u_get(self, "text"), "cursor", u_get(self, "cursor"),
                    "start", u_get(self, "selectionStart"), "selected",
                    u_get(self, "hasSelection"));
}

static void field_restore(zx_value self, zx_value state) {
  u_set(self, "cursor", u_get(state, "cursor"));
  u_set(self, "hasSelection", u_get(state, "selected"));
  u_set(self, "selectionStart", u_get(state, "start"));
}

static void undo_store(zx_value self, zx_value state) {
  zx_value states = u_get(self, "_states");
  while (zxv_length(states) > u_num(self, "_undo")) {
    zxv_method0(states, "pop");
  }
  if (zxv_length(states) >= u_num(self, "_limit")) {
    zxv_method0(states, "shift");
  }
  u_push(states, state);
  u_number(self, "_undo", zxv_length(states));
}

static void field_travel(zx_value self, int redo, int notify) {
  zx_value states = u_get(self, "_states");
  int at = u_num(self, "_undo"), target = at + (redo ? 1 : -1);
  if (target < 0 || target >= zxv_length(states) ||
      zxv_equal(u_get(u_at(states, target), "text"), u_get(self, "text"))) {
    return;
  }
  zx_value state = u_at(states, target);
  zxv_set(states, zxv_number(at), field_state(self));
  u_number(self, "_undo", target);
  if (!notify) {
    u_set(self, "text", u_get(state, "text"));
  } else if (!field_change(self, u_get(self, "text"), u_get(state, "text"))) {
    u_number(self, "_undo", at);
    if (!redo && at == zxv_length(states) - 1) {
      zxv_method0(states, "pop");
    }
    return;
  }
  field_restore(self, state);
  field_ask(self, FIELD_DISPLAY, zxv_array());
}

static zx_value field_history(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  field_travel(self, u_int(binding, 1), zxv_truth(u_get(self, "_notify")));
  return zxv_undefined();
}

/* ---- Text ---- */

/* Shows TEXT unless a listener cancels the change. */
static int field_change(zx_value self, zx_value old, zx_value text) {
  if (zxv_equal(text, old)) {
    return 0;
  }
  u_set(self, "text", text);
  if (zxv_truth(scene_change(self))) {
    u_set(self, "text", old);
    return 0;
  }
  return 1;
}

/* Returns the new cursor. A listener can refuse, and then nothing changes. */
static int field_delete(zx_value self, int notify) {
  zx_value old = u_get(self, "text");
  int from = u_num(self, "selectionStart"), to = u_num(self, "cursor"),
      low = from < to ? from : to, high = from > to ? from : to;
  zx_value text =
      zxv_concat(field_slice(old, 0, low), field_slice(old, high, zxv_length(old)));
  if (!notify) {
    u_set(self, "text", text);
  } else if (!field_change(self, old, text)) {
    return to;
  }
  zxv_method0(self, "clearSelection");
  return low;
}

static zx_value field_insert(zx_value old, int cursor, zx_value added) {
  return zxv_concat(zxv_concat(field_slice(old, 0, cursor), added),
                    field_slice(old, cursor, zxv_length(old)));
}

static zx_value field_copy(zx_value self, zx_value args) {
  if (!zxv_truth(u_get(self, "hasSelection")) || zxv_truth(u_get(self, "_password"))) {
    return zxv_undefined();
  }
  zx_value clip = u_get(self, "_clipboard");
  if (u_is_null(clip)) {
    contract_error("NullPointerException");
  }
  int from = u_num(self, "selectionStart"), to = u_num(self, "cursor");
  zxv_call_receiver(u_get(clip, "setContents"), clip,
                    zxv_list(field_slice(u_get(self, "text"), from < to ? from : to,
                                         from < to ? to : from)));
  return zxv_undefined();
}

static void field_cut(zx_value self, int notify) {
  if (!zxv_truth(u_get(self, "hasSelection")) || zxv_truth(u_get(self, "_password"))) {
    return;
  }
  zxv_method0(self, "copy");
  zx_value state = field_state(self);
  u_number(self, "cursor", field_delete(self, notify));
  if (!zxv_equal(u_get(state, "text"), u_get(self, "text"))) {
    undo_store(self, state);
  }
  field_ask(self, FIELD_DISPLAY, zxv_array());
}

static zx_value field_cut_call(zx_value self, zx_value args) {
  field_cut(self, zxv_truth(u_get(self, "_notify")));
  return zxv_undefined();
}

static int field_fits(zx_value self, int size) {
  int most = u_num(self, "_maxLength");
  return most <= 0 || size < most;
}

static int field_filters(zx_value self, int code) {
  zx_value filter = u_get(self, "_filter");
  return !u_is_null(filter) &&
         !zxv_truth(zxv_call_receiver(u_get(filter, "acceptChar"), filter,
                                      zxv_list(self, zxv_number(code))));
}

static int field_accepts(zx_value self, zx_value data, int code) {
  if (code == 10 || code == 13) {
    return zxv_truth(u_get(self, "writeEnters"));
  }
  return (!zxv_truth(u_get(self, "_onlyFont")) ||
          zxv_truth(zxv_method1(data, "hasGlyph", zxv_number(code)))) &&
         !field_filters(self, code);
}

static void field_paste(zx_value self, zx_value source, int notify) {
  if (u_is_null(source) || u_is_undefined(source)) {
    return;
  }
  zx_value state = field_state(self), data = field_font_data(self),
           added = zxv_string("");
  int selected = zxv_truth(u_get(self, "hasSelection")), kept = field_length(self),
      start = 0, count = zxv_length(source), i = 0;
  if (selected) {
    int gap = (int)u_num(self, "cursor") - (int)u_num(self, "selectionStart");
    kept -= gap < 0 ? -gap : gap;
  }
  for (; i < count && field_fits(self, kept + zxv_length(added) + i - start); i++) {
    if (!field_accepts(self, data, zxv_char_code(source, i))) {
      added = zxv_concat(added, field_slice(source, start, i));
      start = i + 1;
    }
  }
  added = zxv_concat(added, field_slice(source, start, i));
  if (selected) {
    u_number(self, "cursor", field_delete(self, notify));
  }
  zx_value old = u_get(self, "text"),
           text = field_insert(old, u_num(self, "cursor"), added);
  if (!notify) {
    u_set(self, "text", text);
  } else if (!field_change(self, old, text)) {
    return;
  }
  undo_store(self, state);
  u_number(self, "cursor", u_num(self, "cursor") + zxv_length(added));
  field_ask(self, FIELD_DISPLAY, zxv_array());
}

static zx_value field_append(zx_value self, zx_value args) {
  zx_value source = u_at(args, 0);
  zxv_method0(self, "clearSelection");
  u_number(self, "cursor", field_length(self));
  field_paste(self, u_is_null(source) ? zxv_string("") : source,
              zxv_truth(u_get(self, "_notify")));
  return zxv_undefined();
}

static zx_value field_text(zx_value self, zx_value args) {
  zx_value source = u_at(args, 0), old = u_get(self, "text");
  source = u_is_null(source) ? zxv_string("") : source;
  if (zxv_equal(source, old)) {
    return zxv_undefined();
  }
  zxv_method0(self, "clearSelection");
  u_set(self, "text", zxv_string(""));
  field_paste(self, source, 0);
  if (zxv_truth(u_get(self, "_notify"))) {
    field_change(self, old, u_get(self, "text"));
  }
  u_set(self, "_states", zxv_array());
  u_number(self, "_undo", 0);
  u_number(self, "cursor", 0);
  return zxv_undefined();
}

/* ---- Selection and cursor ---- */

enum { SELECT_TEXT, SELECT_RANGE, SELECT_ALL, SELECT_CURSOR, SELECT_NONE };

static zx_value field_select(zx_value self, int from, int to) {
  int count = field_length(self);
  if (from < 0) {
    bar_invalid(zxv_string("selectionStart must be >= 0"));
  }
  if (to < 0) {
    bar_invalid(zxv_string("selectionEnd must be >= 0"));
  }
  from = from < count ? from : count;
  to = to < count ? to : count;
  if (from == to) {
    return zxv_method0(self, "clearSelection");
  }
  u_set(self, "hasSelection", zxv_boolean(1));
  u_number(self, "selectionStart", from < to ? from : to);
  u_number(self, "cursor", from < to ? to : from);
  return zxv_undefined();
}

static zx_value field_selection(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == SELECT_TEXT) {
    int from = u_num(self, "selectionStart"), to = u_num(self, "cursor");
    return zxv_truth(u_get(self, "hasSelection"))
               ? field_slice(u_get(self, "text"), from < to ? from : to,
                             from < to ? to : from)
               : zxv_string("");
  }
  if (op == SELECT_RANGE) {
    return field_select(self, u_int(args, 0), u_int(args, 1));
  }
  if (op == SELECT_ALL) {
    return zxv_method2(self, "setSelection", zxv_number(0),
                       zxv_number(field_length(self)));
  }
  if (op == SELECT_CURSOR) {
    int cursor = u_int(args, 0), count = field_length(self);
    if (cursor < 0) {
      bar_invalid(zxv_string("cursorPosition must be >= 0"));
    }
    zxv_method0(self, "clearSelection");
    u_number(self, "cursor", cursor < count ? cursor : count);
  } else {
    u_set(self, "hasSelection", zxv_boolean(0));
  }
  return zxv_undefined();
}

/* Character.isLetterOrDigit. Letters with two cases need no table. */
static int field_word_code(int c) {
  if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
    return 1;
  }
  if (c >= 0x80) {
    zx_value text = zxv_char(c);
    if (!zxv_equal(zxv_method0(text, "toLowerCase"),
                   zxv_method0(text, "toUpperCase"))) {
      return 1;
    }
    static const int plain[] = {0x5d0,  0x5ea,  0x620,  0x64a,  0x904,  0x939,
                                0xe01,  0xe30,  0x3041, 0x3096, 0x30a1, 0x30fa,
                                0x3400, 0x4dbf, 0x4e00, 0x9fff, 0xac00, 0xd7a3};
    for (int i = 0; i < u_count(plain); i += 2) {
      if (c >= plain[i] && c <= plain[i + 1]) {
        return 1;
      }
    }
  }
  return zxv_truth(field_digit(zxv_null(), zxv_list(zxv_null(), zxv_number(c))));
}

static zx_value field_word_character(zx_value unused, zx_value args) {
  return zxv_boolean(field_word_code(u_int(args, 1)));
}

static int field_in_word(zx_value self, int index) {
  int code = zxv_char_code(u_get(self, "text"), index);
  return hook_replaced(self, field_hooks, FIELD_WORD_CHARACTER)
             ? zxv_truth(
                   field_ask(self, FIELD_WORD_CHARACTER, zxv_list(zxv_number(code))))
             : field_word_code(code);
}

static zx_value field_word(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  int at = u_int(args, 1), count = field_length(self), left = at, right = at;
  if (at >= count) {
    left = count;
    right = 0;
  } else {
    while (right < count && field_in_word(self, right)) {
      right++;
    }
    while (left > 0 && field_in_word(self, left - 1)) {
      left--;
    }
  }
  return zxv_list(zxv_number(left), zxv_number(right));
}

static zx_value field_continue(zx_value unused, zx_value args) {
  return zxv_boolean(field_in_word(hook_self(args), u_int(args, 1) + u_int(args, 2)));
}

static zx_value field_move(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  int forward = zxv_truth(u_at(args, 1)), jump = zxv_truth(u_at(args, 2)),
      cursor = u_num(self, "cursor"), limit = forward ? field_length(self) : 0;
  do {
    cursor += forward ? 1 : -1;
    u_number(self, "cursor", cursor);
  } while (
      (forward ? cursor < limit : cursor > limit) && jump &&
      zxv_truth(field_ask(self, FIELD_CONTINUE,
                          zxv_list(zxv_number(cursor), zxv_number(forward ? 0 : -1)))));
  return zxv_undefined();
}

/* ---- The glyphs of the text ---- */

static float field_x(zx_value self, int index) {
  return zxv_as_number(
      zxv_method1(u_get(self, "glyphPositions"), "get", zxv_number(index)));
}

/* TEXT with a space for every character without a glyph, and if BREAKS for the ends of
 * lines only. */
static zx_value field_visible(zx_value data, zx_value text, int breaks) {
  zx_value out = zxv_string("");
  int count = zxv_length(text), start = 0;
  for (int i = 0; i < count; i++) {
    int code = zxv_char_code(text, i);
    if (breaks ? code == 10 || code == 13
               : !zxv_truth(zxv_method1(data, "hasGlyph", zxv_number(code)))) {
      out = zxv_concat(zxv_concat(out, field_slice(text, start, i)), zxv_string(" "));
      start = i + 1;
    }
  }
  return start ? zxv_concat(out, field_slice(text, start, count)) : text;
}

static void field_limit(zx_value self, const char *name, int low, int high) {
  int value = u_num(self, name);
  if (value < low || value > high) {
    u_number(self, name, value < low ? low : high);
  }
}

static zx_value field_update_display(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), font = field_font(self),
           data = zxv_method0(font, "getData"), text = u_get(self, "text"),
           mask = u_get(self, "_mask"), layout = u_get(self, "glyphLayout"),
           positions = u_get(self, "glyphPositions");
  int count = zxv_length(text);
  if (zxv_truth(u_get(self, "_password")) &&
      zxv_truth(zxv_method1(data, "hasGlyph", mask))) {
    zx_value hidden = u_get(self, "_hidden");
    while (zxv_length(hidden) < count) {
      hidden = zxv_concat(hidden, zxv_char(zxv_as_number(mask)));
    }
    u_set(self, "_hidden", field_slice(hidden, 0, count));
    u_set(self, "displayText", u_get(self, "_hidden"));
  } else {
    u_set(self, "displayText", field_visible(data, text, 0));
  }
  zx_value markup = u_get(data, "markupEnabled");
  u_set(data, "markupEnabled", zxv_boolean(0));
  zxv_method2(layout, "setText", font,
              field_visible(data, u_get(self, "displayText"), 1));
  u_set(data, "markupEnabled", markup);
  zxv_method0(positions, "clear");
  zx_value runs = u_get(layout, "runs");
  float x = 0, offset = 0;
  if (u_num(runs, "size")) {
    zx_value advances = u_get(zxv_method0(runs, "first"), "xAdvances");
    offset = zxv_as_number(zxv_method0(advances, "first"));
    for (int i = 1; i < u_num(advances, "size"); i++) {
      zxv_method1(positions, "add", zxv_number(x));
      x += (float)zxv_as_number(zxv_method1(advances, "get", zxv_number(i)));
    }
  }
  u_number(self, "fontOffset", offset);
  zxv_method1(positions, "add", zxv_number(x));
  int last = (int)u_num(positions, "size") - 1;
  field_limit(self, "visibleTextStart", 0, last);
  field_limit(self, "visibleTextEnd", u_num(self, "visibleTextStart"), last);
  field_limit(self, "cursor", -1, count);
  field_limit(self, "selectionStart", -1, count);
  if (u_num(self, "selectionStart") == u_num(self, "cursor")) {
    u_set(self, "hasSelection", zxv_boolean(0));
  }
  return zxv_undefined();
}

static zx_value field_mask(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), value = u_at(args, 0);
  if (u_int(binding, 1)) {
    u_set(self, "_mask",
          zxv_is_string(value) ? zxv_number(zxv_char_code(value, 0)) : value);
  } else {
    u_set(self, "_password", value);
  }
  if (!u_int(binding, 1) || zxv_truth(u_get(self, "_password"))) {
    field_ask(self, FIELD_DISPLAY, zxv_array());
  }
  return zxv_undefined();
}

/* ---- Size and style ---- */

#include "scene_text_area.h"

static zx_value field_style(zx_value self, zx_value args) {
  zx_value style = u_at(args, 0);
  if (u_is_null(style)) {
    bar_invalid(zxv_string("style cannot be null."));
  }
  zx_value font = u_get(style, "font");
  if (u_is_null(font)) {
    contract_error("NullPointerException");
  }
  u_set(self, "_style", style);
  int descents = field_area(self) ? 1 : 2;
  u_number(self, "textHeight",
           (float)zxv_as_number(zxv_method0(font, "getCapHeight")) -
               (float)zxv_as_number(zxv_method0(font, "getDescent")) * descents);
  if (!u_is_null(u_get(self, "text"))) {
    field_ask(self, FIELD_DISPLAY, zxv_array());
  }
  return zxv_method0(self, "invalidateHierarchy");
}

static zx_value field_height(zx_value self, zx_value args) {
  zx_value style = u_get(self, "_style");
  float pad = 0, h = 0, rows = field_area(self) ? (float)u_num(self, "_prefRows") : 0;
  if (rows > 0) {
    zx_value back = u_get(style, "background");
    h = ceilf(area_line_height(self) * rows);
    return zxv_number(u_is_null(back) ? h
                                      : fmaxf(h + select_height(back),
                                              label_edge(back, "getMinHeight")));
  }
  static const char *const fields[] = {"background", "focusedBackground",
                                       "disabledBackground"};
  for (int i = 0; i < 3; i++) {
    zx_value bg = u_get(style, fields[i]);
    pad = fmaxf(pad, select_height(bg));
    h = fmaxf(h, label_edge(bg, "getMinHeight"));
  }
  return zxv_number(fmaxf(h, pad + u_num(self, "textHeight")));
}

static zx_value field_keyboard(zx_value show, zx_value args) {
  zx_value input = u_get(zxv_import("./game.c", "Gdx"), "input");
  return zxv_call_receiver(u_get(input, "setOnscreenKeyboardVisible"), input,
                           zxv_list(show));
}

static zx_value field_default_keyboard(zx_value binding, zx_value args) {
  zx_value keyboard = zxv_record("show", zxv_bind(field_keyboard, zxv_boolean(1)),
                                 "close", zxv_bind(field_keyboard, zxv_boolean(0)));
  gdx_identify(keyboard, FIELD_KEYBOARD);
  return gdx_identify(keyboard, SCENE_BASE "ui.TextField.DefaultOnscreenKeyboard");
}

#include "scene_field_draw.h"
#include "scene_field_input.h"
#include "scene_native_keyboard.h"

static zx_value field_initialize(zx_value unused, zx_value args) {
  zx_value self = hook_self(args),
           listener = field_ask(self, FIELD_LISTENER_NEW, zxv_array());
  u_set(self, "_inputListener", listener);
  zxv_method1(self, "addListener", listener);
  return zxv_undefined();
}

static zx_value field_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  zxv_method1(self, "setStyle", skin_style(args, 1, FIELD_STYLE, "default"));
  zx_value app = u_get(zxv_import("./game.c", "Gdx"), "app");
  if (u_is_null(app)) {
    contract_error("NullPointerException");
  }
  u_set(self, "_clipboard",
        zxv_call_receiver(u_get(app, "getClipboard"), app, zxv_array()));
  field_ask(self, FIELD_INITIALIZE, zxv_array());
  zxv_method1(self, "setText", u_at(args, 0));
  zxv_method2(self, "setSize", zxv_method0(self, "getPrefWidth"),
              zxv_method0(self, "getPrefHeight"));
  return zxv_undefined();
}

static zx_value field_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(zxv_list(u_at(binding, 0), zxv_number(0)), zxv_array()),
           ctor = u_at(binding, 2);
  int area = u_int(binding, 3);

  u_set(self, "_area", zxv_boolean(area));
  u_set(self, "_given", args);
  u_set(self, "_class", ctor);
  u_set(self, "_click", u_at(binding, 1));
  static const char *const nothing[] = {"text",     "displayText", "_style",
                                        "_message", "_clipboard",  "_filter",
                                        "_complete"};
  for (int i = 0; i < u_count(nothing); i++) {
    u_set(self, nothing[i], zxv_null());
  }
  static const char *const off[] = {"hasSelection", "writeEnters", "_disabled",
                                    "_password",    "_notify",     "_plainInput"};
  for (int i = 0; i < u_count(off); i++) {
    u_set(self, off[i], zxv_boolean(0));
  }
  static const char *const zeros[] = {
      "cursor",     "selectionStart",   "fontOffset",       "textHeight",
      "textOffset", "visibleTextStart", "visibleTextEnd",   "_undo",
      "_maxLength", "_renderOffset",    "_selectionOffset", "_selectionWidth"};
  for (int i = 0; i < u_count(zeros); i++) {
    u_number(self, zeros[i], 0);
  }
  u_set(self, "glyphLayout", zxv_call0(zxv_import("./records.c", "GlyphLayout")));
  u_set(self, "glyphPositions", zxv_call0(zxv_import("./arrays.c", "FloatArray")));
  u_set(self, "_keyboardType",
        u_get(zxv_import("./contracts.c", "OnscreenKeyboardType"), "Default"));
  u_set(self, "_states", zxv_array());
  u_number(self, "_lastTyped", -1000);
  u_set(self, "_limit", u_get(ctor, "undoMax"));
  u_number(self, "_prefWidth", 150);
  u_set(self, "_keyboard", u_get(ctor, "DEFAULT_ONSCREEN_KEYBOARD"));
  u_set(self, "_hidden", zxv_string(""));
  u_number(self, "_mask", 0x2022);
  u_set(self, "_traverse", zxv_boolean(1));
  u_set(self, "_onlyFont", zxv_boolean(1));
  u_number(self, "_alignment", 8);

  zx_value shared;
  if (gdx_class(self, "field", area, &shared)) {
    static const char *const methods[] = {"getSelection", "setSelection", "selectAll",
                                          "setCursorPosition", "clearSelection"};
    gdx_share(shared, "setPasswordMode", field_mask, 0, 0);
    gdx_share(shared, "setPasswordCharacter", field_mask, 1, 0);
    gdx_share_self(shared, "getPrefHeight", field_height);
    gdx_share_self(shared, "setStyle", field_style);
    gdx_share_self(shared, "setText", field_text);
    gdx_share_self(shared, "appendText", field_append);
    gdx_share(shared, "undo", field_history, 0, 0);
    gdx_share(shared, "redo", field_history, 1, 0);
    gdx_share_self(shared, "copy", field_copy);
    gdx_share_self(shared, "cut", field_cut_call);
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], field_selection, i, 0);
    }
    gdx_implement(shared, SCENE_BASE "ui.Styleable");
    gdx_implement(shared, SCENE_BASE "utils.Disableable");
    gdx_identify(shared, SCENE_BASE "ui.TextField");
    if (area) {
      gdx_identify(shared, SCENE_BASE "ui.TextArea");
    }
    static const char *const setters[] = {"setOnlyFontChars",
                                          "setPreventAutoCorrection", "setClipboard",
                                          "setKeyboardType", "setAutocompleteOptions"};
    static const char *const targets[] = {"_onlyFont", "_plainInput", "_clipboard",
                                          "_keyboardType", "_complete"};
    hook_share(shared, field_hooks);
    scene_share_read(shared, "_prefWidth", "getPrefWidth");
    scene_share_read(shared, "_style", "getStyle");
    scene_share_read(shared, "text", "getText");
    scene_share_read(shared, "cursor", "getCursorPosition");
    scene_share_read(shared, "selectionStart", "getSelectionStart");
    scene_share_read(shared, "_password", "isPasswordMode");
    scene_share_property(shared, "_keyboard", "getOnscreenKeyboard",
                         "setOnscreenKeyboard", 5);
    scene_share_property(shared, "_filter", "getTextFieldFilter", "setTextFieldFilter",
                         5);
    scene_share_property(shared, "_message", "getMessageText", "setMessageText", 5);
    scene_share_property(shared, "_notify", "getProgrammaticChangeEvents",
                         "setProgrammaticChangeEvents", 4);
    scene_share_property(shared, "_traverse", "getFocusTraversal", "setFocusTraversal",
                         4);
    scene_share_property(shared, "_disabled", "isDisabled", "setDisabled", 4);
    scene_share_property(shared, "_maxLength", "getMaxLength", "setMaxLength", 1);
    scene_share_property(shared, "_alignment", "getAlignment", "setAlignment", 1);
    for (int i = 0; i < u_count(setters); i++) {
      scene_share_set(shared, targets[i], setters[i], i < 2 ? 4 : 5);
    }
  }

  field_render_init(self);
  field_input_init(self);
  if (area) {
    area_init(self);
  }

  scene_start(self, zxv_bind(field_begin, self));
  return self;
}
#endif
