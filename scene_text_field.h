#ifndef GDX_SCENE_TEXT_FIELD_H
#define GDX_SCENE_TEXT_FIELD_H
#define FIELD_STYLE SCENE_BASE "ui.TextField.TextFieldStyle"
#define FIELD_KEYBOARD SCENE_BASE "ui.TextField.OnscreenKeyboard"
#define DIGITS_FILTER SCENE_BASE "ui.TextField.TextFieldFilter.DigitsOnlyFilter"

/* Character.isDigit(char) tests the decimal digit category in the BMP. */
static zx_value field_digit(zx_value self, zx_value args) {
  zx_value v = u_at(args, 1);
  int code = zxv_value_type(v) == ZXV_STRING ? zxv_char_code(v, 0) : u_int(args, 1);
  const int zeroes[] = {0x30,   0x660,  0x6f0,  0x7c0,  0x966,  0x9e6,  0xa66,  0xae6,
                        0xb66,  0xbe6,  0xc66,  0xce6,  0xd66,  0xde6,  0xe50,  0xed0,
                        0xf20,  0x1040, 0x1090, 0x17e0, 0x1810, 0x1946, 0x19d0, 0x1a80,
                        0x1a90, 0x1b50, 0x1bb0, 0x1c40, 0x1c50, 0xa620, 0xa8d0, 0xa900,
                        0xa9d0, 0xa9f0, 0xaa50, 0xabf0, 0xff10};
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

static zx_value field_slice(zx_value text, int from, int to) {
  return zxv_method2(text, "slice", zxv_number(from), zxv_number(to));
}

static zx_value field_snapshot(zx_value self) {
  return zxv_record("text", u_get(self, "_text"), "cursor", u_get(self, "_cursor"),
                    "anchor", u_get(self, "_anchor"), "selected",
                    u_get(self, "_selected"));
}

static void field_store(zx_value self, zx_value state) {
  zx_value history = u_get(self, "_history");
  int i = u_num(self, "_historyIndex");
  while (zxv_length(history) > i) {
    zxv_method0(history, "pop");
  }
  if (zxv_length(history) >= u_num(self, "_limit")) {
    zxv_method0(history, "shift");
  }
  u_push(history, state);
  u_number(self, "_historyIndex", zxv_length(history));
}

static int field_change(zx_value self, zx_value text, int notify) {
  zx_value old = u_get(self, "_text");
  if (notify && zxv_equal(text, old)) {
    return 0;
  }
  u_set(self, "_text", text);
  if (notify && zxv_truth(scene_change(self))) {
    u_set(self, "_text", old);
    return 0;
  }
  return 1;
}

static void field_clamp(zx_value self) {
  int n = zxv_length(u_get(self, "_text"));
  if (u_num(self, "_anchor") > n) {
    u_number(self, "_anchor", n);
  }
  if (u_num(self, "_cursor") > n) {
    u_number(self, "_cursor", n);
  }
  if (u_num(self, "_cursor") == u_num(self, "_anchor")) {
    u_set(self, "_selected", zxv_boolean(0));
  }
}

static void field_travel(zx_value self, int redo, int notify) {
  zx_value history = u_get(self, "_history");
  int i = u_num(self, "_historyIndex"), target = i + (redo ? 1 : -1);
  if (target < 0 || target >= zxv_length(history)) {
    return;
  }
  zx_value state = u_at(history, target);
  if (zxv_equal(u_get(self, "_text"), u_get(state, "text"))) {
    return;
  }
  zxv_set(history, zxv_number(i), field_snapshot(self));
  if (field_change(self, u_get(state, "text"), notify)) {
    u_number(self, "_historyIndex", target);
    u_set(self, "_cursor", u_get(state, "cursor"));
    u_set(self, "_anchor", u_get(state, "anchor"));
    u_set(self, "_selected", u_get(state, "selected"));
    field_clamp(self);
  }
}

static zx_value field_history(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  field_travel(self, u_int(binding, 1), zxv_truth(u_get(self, "_notify")));
  return zxv_undefined();
}

static zx_value field_digit(zx_value self, zx_value args);
static zx_value field_display(zx_value self);
#include "scene_text_area.h"

static zx_value field_selection(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), text = u_get(self, "_text");
  int op = u_int(binding, 1), n = zxv_length(text), a = u_num(self, "_anchor"),
      b = u_num(self, "_cursor");
  if (op == 0) {
    return zxv_truth(u_get(self, "_selected"))
               ? field_slice(text, a < b ? a : b, a < b ? b : a)
               : zxv_string("");
  }
  if (op == 1 || op == 2) {
    a = op == 1 ? u_int(args, 0) : 0;
    b = op == 1 ? u_int(args, 1) : n;
    if (a < 0) {
      bar_invalid(zxv_string("selectionStart must be >= 0"));
    }
    if (b < 0) {
      bar_invalid(zxv_string("selectionEnd must be >= 0"));
    }
    if (a > n) {
      a = n;
    }
    if (b > n) {
      b = n;
    }
    if (a != b) {
      u_number(self, "_anchor", a < b ? a : b);
      u_number(self, "_cursor", a > b ? a : b);
    }
    u_set(self, "_selected", zxv_boolean(a != b));
    if (field_area(self)) {
      area_show(self);
    }
    return zxv_undefined();
  }
  if (op == 3) {
    int cursor = u_int(args, 0);
    if (cursor < 0) {
      bar_invalid(zxv_string("cursorPosition must be >= 0"));
    }
    u_number(self, "_cursor", cursor > n ? n : cursor);
  }
  u_set(self, "_selected", zxv_boolean(0));
  return zxv_undefined();
}

static int field_copy_text(zx_value self) {
  if (!zxv_truth(u_get(self, "_selected")) || zxv_truth(u_get(self, "_password"))) {
    return 0;
  }
  zx_value clip = u_get(self, "_clipboard");
  if (u_is_null(clip)) {
    contract_error("NullPointerException");
  }
  zxv_call_receiver(u_get(clip, "setContents"), clip,
                    zxv_list(zxv_method0(self, "getSelection")));
  return 1;
}

/* Returns the new cursor. A listener can refuse, and then nothing changes. */
static int field_delete(zx_value self, int notify) {
  zx_value old = u_get(self, "_text");
  int a = u_num(self, "_anchor"), b = u_num(self, "_cursor"), lo = a < b ? a : b,
      hi = a > b ? a : b;
  zx_value text =
      zxv_concat(field_slice(old, 0, lo), field_slice(old, hi, zxv_length(old)));
  if (!field_change(self, text, notify)) {
    return b;
  }
  u_set(self, "_selected", zxv_boolean(0));
  return lo;
}

static void field_cut(zx_value self, int notify) {
  if (!field_copy_text(self)) {
    return;
  }
  zx_value state = field_snapshot(self);
  u_number(self, "_cursor", field_delete(self, notify));
  if (!zxv_equal(u_get(state, "text"), u_get(self, "_text"))) {
    field_store(self, state);
  }
  field_clamp(self);
}

static zx_value field_copy(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  if (u_int(binding, 1)) {
    field_cut(self, zxv_truth(u_get(self, "_notify")));
  } else {
    field_copy_text(self);
  }
  return zxv_undefined();
}

static int field_accept(zx_value self, int code) {
  if (code == 10 || code == 13) {
    return zxv_truth(u_get(self, "_multiline"));
  }
  zx_value data = zxv_method0(u_get(u_get(self, "_style"), "font"), "getData"),
           filter = u_get(self, "_filter");
  if (zxv_truth(u_get(self, "_onlyFont")) &&
      !zxv_truth(zxv_method1(data, "hasGlyph", zxv_number(code)))) {
    return 0;
  }
  return u_is_null(filter) ||
         zxv_truth(zxv_call_receiver(u_get(filter, "acceptChar"), filter,
                                     zxv_list(self, zxv_number(code))));
}

static void field_paste(zx_value self, zx_value source, int notify) {
  if (u_is_null(source) || u_is_undefined(source)) {
    return;
  }
  zx_value state = field_snapshot(self), added = zxv_string("");
  int selected = zxv_truth(u_get(self, "_selected")), max = u_num(self, "_maxLength"),
      kept = zxv_length(u_get(self, "_text"));
  if (selected) {
    int gap = (int)u_num(self, "_cursor") - (int)u_num(self, "_anchor");
    kept -= gap < 0 ? -gap : gap;
  }
  for (int i = 0; i < zxv_length(source); i++) {
    int code = zxv_char_code(source, i);
    if (max > 0 && kept + zxv_length(added) >= max) {
      break;
    }
    if (field_accept(self, code)) {
      added = zxv_concat(added, zxv_char(code));
    }
  }
  if (selected) {
    u_number(self, "_cursor", field_delete(self, notify));
  }
  zx_value old = u_get(self, "_text"), text = added;
  int n = zxv_length(old), cursor = u_num(self, "_cursor");
  if (n) {
    text = zxv_concat(zxv_concat(field_slice(old, 0, cursor), added),
                      field_slice(old, cursor, n));
  }
  if (!field_change(self, text, notify)) {
    return;
  }
  field_store(self, state);
  u_number(self, "_cursor", cursor + zxv_length(added));
  field_clamp(self);
}

static zx_value field_text(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), source = u_at(args, 0), old = u_get(self, "_text");
  int append = u_int(binding, 1), notify = zxv_truth(u_get(self, "_notify"));
  if (u_is_null(source)) {
    source = zxv_string("");
  }
  if (!append && zxv_equal(source, old)) {
    return zxv_undefined();
  }
  u_set(self, "_selected", zxv_boolean(0));
  if (append) {
    u_number(self, "_cursor", zxv_length(old));
    field_paste(self, source, notify);
    return zxv_undefined();
  }
  u_set(self, "_text", zxv_string(""));
  field_paste(self, source, 0);
  if (notify) {
    zx_value text = u_get(self, "_text");
    u_set(self, "_text", old);
    field_change(self, text, 1);
  }
  u_set(self, "_history", zxv_array());
  u_number(self, "_historyIndex", 0);
  u_number(self, "_cursor", 0);
  field_clamp(self);
  return zxv_undefined();
}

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
  u_number(self, "_textHeight",
           (float)zxv_as_number(zxv_method0(font, "getCapHeight")) -
               (float)zxv_as_number(zxv_method0(font, "getDescent")) * descents);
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
  const char *fields[] = {"background", "focusedBackground", "disabledBackground"};
  for (int i = 0; i < 3; i++) {
    zx_value bg = u_get(style, fields[i]);
    pad = fmaxf(pad, select_height(bg));
    h = fmaxf(h, label_edge(bg, "getMinHeight"));
  }
  return zxv_number(fmaxf(h, pad + u_num(self, "_textHeight")));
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

static zx_value field_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(zxv_list(u_at(binding, 0), zxv_number(0)), zxv_array()),
           style = skin_style(args, 1, FIELD_STYLE, "default"), ctor = u_at(binding, 2);
  int area = u_int(binding, 3);
  u_set(self, "_multiline", zxv_boolean(area));
  if (area) {
    area_init(self);
  }
  u_set(self, "_lines", zxv_array());
  u_set(self, "_class", ctor);
  u_set(self, "_keyboardType",
        u_get(zxv_import("./contracts.c", "OnscreenKeyboardType"), "Default"));
  u_set(self, "_plainInput", zxv_boolean(0));
  u_set(self, "_complete", zxv_null());
  u_set(self, "_history", zxv_array());
  u_number(self, "_historyIndex", 0);
  u_set(self, "_limit", u_get(ctor, "undoMax"));
  u_number(self, "_prefWidth", 150);
  u_set(self, "_text", zxv_null());
  u_number(self, "_anchor", 0);
  u_number(self, "_cursor", 0);
  u_set(self, "_selected", zxv_boolean(0));
  u_set(self, "_message", zxv_null());
  u_set(self, "_keyboard", u_get(ctor, "DEFAULT_ONSCREEN_KEYBOARD"));
  u_set(self, "_filter", zxv_null());
  u_set(self, "_disabled", zxv_boolean(0));
  u_set(self, "_password", zxv_boolean(0));
  u_set(self, "_notify", zxv_boolean(0));
  u_set(self, "_traverse", zxv_boolean(1));
  u_set(self, "_onlyFont", zxv_boolean(1));
  u_number(self, "_maxLength", 0);
  u_number(self, "_alignment", 8);
  scene_read(self, "_prefWidth", "getPrefWidth");
  scene_read(self, "_style", "getStyle");
  scene_read(self, "_text", "getText");
  scene_read(self, "_cursor", "getCursorPosition");
  scene_read(self, "_anchor", "getSelectionStart");
  scene_property(self, "_keyboard", "getOnscreenKeyboard", "setOnscreenKeyboard", 5);
  scene_property(self, "_filter", "getTextFieldFilter", "setTextFieldFilter", 5);
  scene_property(self, "_message", "getMessageText", "setMessageText", 5);
  scene_property(self, "_notify", "getProgrammaticChangeEvents",
                 "setProgrammaticChangeEvents", 4);
  scene_property(self, "_traverse", "getFocusTraversal", "setFocusTraversal", 4);
  scene_property(self, "_disabled", "isDisabled", "setDisabled", 4);
  scene_property(self, "_password", "isPasswordMode", "setPasswordMode", 4);
  scene_property(self, "_maxLength", "getMaxLength", "setMaxLength", 1);
  scene_property(self, "_alignment", "getAlignment", "setAlignment", 1);
  const char *setters[] = {"setOnlyFontChars", "setPreventAutoCorrection",
                           "setClipboard", "setKeyboardType", "setAutocompleteOptions"};
  const char *targets[] = {"_onlyFont", "_plainInput", "_clipboard", "_keyboardType",
                           "_complete"};
  for (int i = 0; i < u_count(setters); i++) {
    u_set(self, setters[i],
          zxv_bind(scene_set,
                   zxv_list(self, zxv_string(targets[i]), zxv_number(i < 2 ? 4 : 5))));
  }
  u_set(self, "getPrefHeight", zxv_bind(field_height, self));
  u_set(self, "setStyle", zxv_bind(field_style, self));
  u_set(self, "setText", u_bind(field_text, self, 0, 0));
  u_set(self, "appendText", u_bind(field_text, self, 1, 0));
  u_set(self, "undo", u_bind(field_history, self, 0, 0));
  u_set(self, "redo", u_bind(field_history, self, 1, 0));
  u_set(self, "copy", u_bind(field_copy, self, 0, 0));
  u_set(self, "cut", u_bind(field_copy, self, 1, 0));
  const char *methods[] = {"getSelection", "setSelection", "selectAll",
                           "setCursorPosition", "clearSelection"};
  for (int i = 0; i < u_count(methods); i++) {
    u_set(self, methods[i], u_bind(field_selection, self, i, 0));
  }
  zxv_method1(self, "setStyle", style);
  zx_value app = u_get(zxv_import("./game.c", "Gdx"), "app");
  if (u_is_null(app)) {
    contract_error("NullPointerException");
  }
  u_set(self, "_clipboard",
        zxv_call_receiver(u_get(app, "getClipboard"), app, zxv_array()));
  field_render_init(self);
  field_input(self, u_at(binding, 1));
  zxv_method1(self, "setText", u_at(args, 0));
  zxv_method2(self, "setSize", zxv_method0(self, "getPrefWidth"),
              zxv_method0(self, "getPrefHeight"));
  gdx_implement(self, SCENE_BASE "ui.Styleable");
  gdx_implement(self, SCENE_BASE "utils.Disableable");
  gdx_identify(self, SCENE_BASE "ui.TextField");
  return area ? gdx_identify(self, SCENE_BASE "ui.TextArea") : self;
}
#endif
