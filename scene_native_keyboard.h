#ifndef GDX_SCENE_NATIVE_KEYBOARD_H
#define GDX_SCENE_NATIVE_KEYBOARD_H
#define NATIVE_KEYBOARD SCENE_BASE "ui.TextField.NativeOnscreenKeyboard"

/* A platform text field edits the text and hands it back to the widget. */
static zx_value native_valid(zx_value field, zx_value args) {
  zx_value filter = u_get(field, "_filter"), text = u_at(args, 0);
  for (int i = 0; i < zxv_length(text); i++) {
    if (!zxv_truth(
            zxv_call_receiver(u_get(filter, "acceptChar"), filter,
                              zxv_list(field, zxv_number(zxv_char_code(text, i)))))) {
      return zxv_boolean(0);
    }
  }
  return zxv_boolean(1);
}

static zx_value native_closed(zx_value field, zx_value args) {
  if (zxv_truth(u_at(args, 0))) {
    zx_value next = zxv_method1(field, "next", zxv_boolean(0));
    if (!u_is_null(next)) {
      zx_value keyboard = zxv_method0(next, "getOnscreenKeyboard");
      zxv_call_receiver(u_get(keyboard, "show"), keyboard, zxv_list(next));
      return zxv_boolean(1);
    }
  }
  return zxv_boolean(0);
}

static zx_value native_write(zx_value field, zx_value args) {
  zx_value text = u_at(args, 0);
  int from = u_int(args, 1), to = u_int(args, 2);
  if (zxv_truth(u_get(field, "_plainInput"))) {
    text = zxv_method0(text, "trim");
    int n = zxv_length(text);
    from = from < n ? from : n;
    to = to < n ? to : n;
  }
  zxv_method1(field, "setText", text);
  if (from == to) {
    zxv_method1(field, "setCursorPosition", zxv_number(to));
  } else {
    zxv_method2(field, "setSelection", zxv_number(from), zxv_number(to));
  }
  return zxv_undefined();
}

static zx_value native_input(void) {
  return u_get(zxv_import("./game.c", "Gdx"), "input");
}

static zx_value native_open(zx_value field, zx_value args) {
  zx_value config = zxv_call0(zxv_import("./records.c", "NativeInputConfiguration")),
           types = zxv_import("./contracts.c", "OnscreenKeyboardType"),
           type = u_get(field, "_keyboardType"), message = u_get(field, "_message"),
           input = native_input();
  int password = zxv_truth(u_get(field, "_password")), max = u_num(field, "_maxLength");
  if (password && zxv_equal(type, u_get(types, "Default"))) {
    type = u_get(types, "Password");
  }
  zxv_method1(config, "setType", type);
  zxv_method1(config, "setMaskInput", zxv_boolean(password));
  zxv_method1(config, "setShowUnmaskButton", zxv_boolean(password));
  zxv_method1(config, "setMaxLength", zxv_number(max > 0 ? max : -1));
  zxv_method1(config, "setMultiLine", u_get(field, "writeEnters"));
  zxv_method1(config, "setPreventCorrection",
              zxv_boolean(zxv_truth(u_get(field, "_plainInput")) ||
                          zxv_equal(type, u_get(types, "Password"))));
  zxv_method1(config, "setPlaceholder", u_is_null(message) ? zxv_string("") : message);
  zxv_method1(config, "setAutoComplete", u_get(field, "_complete"));
  if (!u_is_null(u_get(field, "_filter"))) {
    zxv_method1(config, "setValidator",
                zxv_record("validate", zxv_bind(native_valid, field)));
  }
  zxv_method1(config, "setCloseCallback",
              zxv_record("onClose", zxv_bind(native_closed, field)));
  zxv_method1(config, "setTextInputWrapper",
              zxv_record("getText", u_get(field, "getText"), "getSelectionStart",
                         u_get(field, "getSelectionStart"), "getSelectionEnd",
                         u_get(field, "getCursorPosition"), "writeResults",
                         zxv_bind(native_write, field)));
  zxv_call_receiver(u_get(input, "openTextInputField"), input, zxv_list(config));
  return zxv_boolean(1);
}

static zx_value native_show(zx_value self, zx_value args) {
  zx_value field = u_at(args, 0), input = native_input();
  if (zxv_truth(zxv_method0(input, "isTextInputFieldOpened"))) {
    zxv_call_receiver(
        u_get(input, "closeTextInputField"), input,
        zxv_list(zxv_boolean(0), zxv_record("onClose", zxv_bind(native_open, field))));
  } else {
    native_open(field, args);
  }
  return zxv_undefined();
}

static zx_value native_close(zx_value self, zx_value args) {
  zx_value input = native_input();
  zxv_call_receiver(u_get(input, "closeTextInputField"), input,
                    zxv_list(zxv_boolean(0)));
  return zxv_undefined();
}

static zx_value native_keyboard_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object();
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "show", native_show);
    gdx_share_self(methods, "close", native_close);
    gdx_identify(methods, FIELD_KEYBOARD);
    gdx_identify(methods, NATIVE_KEYBOARD);
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
