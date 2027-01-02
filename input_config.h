#ifndef GDX_INPUT_CONFIG_H
#define GDX_INPUT_CONFIG_H

/* Configuration data stays independent of the host keyboard. */
static const char *input_props[] = {
    "type",         "preventCorrection", "textInputWrapper",
    "multiLine",    "maxLength",         "validator",
    "placeholder",  "maskInput",         "showUnmaskButton",
    "autoComplete", "closeCallback"};

static zx_value input_config_access(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int id = u_int(binding, 1);
  if (!u_int(binding, 2)) {
    return u_get(self, input_props[id]);
  }
  u_set(self, input_props[id], u_at(args, 0));
  return self;
}

static zx_value input_default_close(zx_value binding, zx_value args) {
  return zxv_boolean(0);
}

static zx_value input_validate(zx_value self, zx_value args) {
  const char *reason = NULL;
  zx_value type = u_get(self, "type");
  int complete = !u_is_null(u_get(self, "autoComplete"));
  /* libGDX reports the last unsatisfied constraint. */
  if (u_is_null(type)) {
    reason = "OnscreenKeyboardType needs to be non null";
  }
  if (u_is_null(u_get(self, "textInputWrapper"))) {
    reason = "TextInputWrapper needs to be non null";
  }
  if (zxv_truth(u_get(self, "showUnmaskButton")) &&
      !zxv_truth(u_get(self, "maskInput"))) {
    reason = "ShowUnmaskButton only works with MaskInput";
  }
  if (u_is_null(u_get(self, "placeholder"))) {
    reason = "Placeholder needs to be non null";
  }
  if (complete &&
      !zxv_equal(type, u_get(zxv_import("./contracts.c", "OnscreenKeyboardType"),
                             "Default"))) {
    reason = "AutoComplete should only be used with OnscreenKeyboardType.Default";
  }
  if (complete && zxv_truth(u_get(self, "multiLine"))) {
    reason = "AutoComplete shouldn't be used with multiline";
  }
  if (u_is_null(u_get(self, "closeCallback"))) {
    reason = "CloseCallback needs to be non null";
  }
  if (reason) {
    zxv_throw(zxv_record(
        "name", zxv_string("IllegalArgumentException"), "message",
        zxv_concat(zxv_string("NativeInputConfiguration validation failed: "),
                   zxv_string(reason))));
  }
  return zxv_undefined();
}

static zx_value input_config_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object();
  static const char *const get[] = {
      "getType",         "isPreventCorrection", "getTextInputWrapper",
      "isMultiLine",     "getMaxLength",        "getValidator",
      "getPlaceholder",  "isMaskInput",         "isShowUnmaskButton",
      "getAutoComplete", "getCloseCallback"};
  static const char *const set[] = {
      "setType",         "setPreventCorrection", "setTextInputWrapper",
      "setMultiLine",    "setMaxLength",         "setValidator",
      "setPlaceholder",  "setMaskInput",         "setShowUnmaskButton",
      "setAutoComplete", "setCloseCallback"};
  zx_value callback = zxv_record("onClose", zxv_bind(input_default_close, zxv_null()));
  zx_value defaults[] = {
      u_get(zxv_import("./contracts.c", "OnscreenKeyboardType"), "Default"),
      zxv_boolean(0),
      zxv_null(),
      zxv_boolean(0),
      zxv_number(-1),
      zxv_null(),
      zxv_string(""),
      zxv_boolean(0),
      zxv_boolean(0),
      zxv_null(),
      callback};
  for (int i = 0; i < u_count(input_props); i++) {
    u_set(self, input_props[i], defaults[i]);
    u_set(self, get[i], u_bind(input_config_access, self, i, 0));
    u_set(self, set[i], u_bind(input_config_access, self, i, 1));
  }
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "validate", input_validate);
    gdx_identify(methods, "com.badlogic.gdx.input.NativeInputConfiguration");
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
