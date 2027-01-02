#ifndef GDX_CONTRACT_ENUM_H
#define GDX_CONTRACT_ENUM_H

static void contract_error_with(const char *name, zx_value message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message));
}

static void contract_error(const char *name) {
  zx_value error = zxv_record("name", zxv_string(name));
  zxv_throw(error);
}

enum { E_NAME, E_ORDINAL, E_EQUAL, E_COMPARE, E_VALUES, E_VALUE_OF, K_NAME, K_VALUE };

static zx_value contract_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == E_NAME) {
    return u_get(self, "__name");
  }
  if (op == E_ORDINAL) {
    return u_get(self, "__ordinal");
  }
  if (op == E_EQUAL) {
    return zxv_boolean(zxv_equal(self, first));
  }
  if (op == E_COMPARE) {
    if (u_is_null(first)) {
      contract_error("NullPointerException");
    }
    if (!zxv_equal(u_get(self, "__enum"), u_get(first, "__enum"))) {
      contract_error("ClassCastException");
    }
    return zxv_number(u_num(self, "__ordinal") - u_num(first, "__ordinal"));
  }
  zx_value values = u_get(self, "__values");
  if (op == E_VALUES) {
    return zxv_method0(values, "slice");
  }
  if (op == E_VALUE_OF) {
    if (u_is_null(first)) {
      contract_error_with("NullPointerException", zxv_string("Name is null"));
    }
    for (int i = 0; i < zxv_length(values); i++) {
      zx_value value = u_at(values, i);
      if (zxv_equal(first, u_get(value, "__name"))) {
        return value;
      }
    }
    zx_value class =
        zxv_concat(u_get(u_get(self, "__gdxClass"), "name"), zxv_string("."));
    contract_error_with(
        "IllegalArgumentException",
        zxv_concat(zxv_string("No enum constant "), zxv_concat(class, first)));
  }
  return zxv_undefined();
}

static zx_value contract_enum(zx_value names) {
  zx_value result = zxv_object(), values = zxv_array();
  u_set(result, "__values", values);
  for (int i = 0; i < zxv_length(names); i++) {
    zx_value value = zxv_object();
    u_set(value, "__name", u_at(names, i));
    u_number(value, "__ordinal", i);
    u_set(value, "__enum", result);
    static const char *const methods[] = {"name", "ordinal", "equals", "compareTo",
                                          "toString"};
    for (int j = 0; j < 5; j++) {
      u_set(value, methods[j], u_bind(contract_method, value, j == 4 ? E_NAME : j, 0));
    }
    zxv_set(result, u_at(names, i), value);
    u_push(values, value);
  }
  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    gdx_share(shared, "values", contract_method, E_VALUES, 0);
    gdx_share(shared, "valueOf", contract_method, E_VALUE_OF, 0);
  }
  zxv_set_prototype(result, shared);

  return result;
}

#endif
