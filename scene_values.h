#ifndef GDX_SCENE_VALUES_H
#define GDX_SCENE_VALUES_H

#include "float_text.h"

/* Value instances are evaluated when a constraint is read. This keeps
 * percentage sizes tied to live actors after the cell has been configured. */
static zx_value layout_fixed_method(zx_value binding, zx_value args) {
  zx_value value = u_at(binding, 0);
  return u_int(binding, 1) ? gdx_float_text(zxv_as_number(value)) : value;
}

static zx_value layout_fixed(float value) {
  zx_value number = zxv_number(value);
  zx_value self = zxv_record("get", u_bind(layout_fixed_method, number, 0, 0),
                             "toString", u_bind(layout_fixed_method, number, 1, 0));
  gdx_implement(self, SCENE_BASE "ui.Value");
  return gdx_identify(self, SCENE_BASE "ui.Value.Fixed");
}

static zx_value layout_cached(zx_value cache, float value) {
  if (value < -10 || value > 100 || value != trunc(value)) {
    return layout_fixed(value);
  }
  int index = (int)value + 10;
  zx_value item = u_at(cache, index);
  if (u_is_undefined(item)) {
    item = layout_fixed(value == 0 ? 0 : value);
    zxv_set(cache, zxv_number(index), item);
  }
  return item;
}

static zx_value layout_fixed_new(zx_value cache, zx_value args) {
  float value = u_at_number(args, 0);
  return u_is_null(cache) ? layout_fixed(value) : layout_cached(cache, value);
}

static zx_value layout_dimension(zx_value binding, zx_value args) {
  int index = u_int(binding, 1);
  zx_value actor = u_at(args, 0);
  if (u_is_null(actor) || u_is_undefined(actor)) {
    return zxv_number(0);
  }
  static const char *const methods[] = {"getMinWidth",  "getMinHeight",
                                        "getPrefWidth", "getPrefHeight",
                                        "getMaxWidth",  "getMaxHeight"};
  zx_value getter = u_get(actor, methods[index]);
  if (u_is_function(getter)) {
    return zxv_call0(getter);
  }
  return index % 2 ? zxv_method0(actor, "getHeight") : zxv_method0(actor, "getWidth");
}

static zx_value layout_percent_get(zx_value binding, zx_value args) {
  zx_value actor = u_at(binding, 0);
  if (u_is_null(actor)) {
    actor = u_at(args, 0);
  }
  if (u_is_null(actor) || u_is_undefined(actor)) {
    contract_error("NullPointerException");
  }
  zx_value size = u_int(binding, 1) ? zxv_method0(actor, "getHeight")
                                    : zxv_method0(actor, "getWidth");
  return zxv_number((float)zxv_as_number(size) * (float)u_at_number(binding, 2));
}

static zx_value layout_percent(zx_value vertical, zx_value args) {
  zx_value actor = zxv_null();
  if (zxv_length(args) > 1) {
    actor = u_at(args, 1);
    if (u_is_null(actor)) {
      gdx_raise("IllegalArgumentException", "actor cannot be null.", 0, 0, 0);
    }
  }
  zx_value binding = zxv_list(actor, vertical, u_at(args, 0));
  return zxv_record("get", zxv_bind(layout_percent_get, binding));
}

static zx_value layout_values(zx_value cache) {
  zx_value values = zxv_bind(value_new, zxv_null());
  u_set(values, "zero", layout_cached(cache, 0));
  static const char *const names[] = {"minWidth",   "minHeight", "prefWidth",
                                      "prefHeight", "maxWidth",  "maxHeight"};
  for (int i = 0; i < 6; i++) {
    u_set(values, names[i],
          gdx_identify(zxv_record("get", u_bind(layout_dimension, zxv_null(), i, 0)),
                       SCENE_BASE "ui.Value"));
  }
  u_set(values, "percentWidth", zxv_bind(layout_percent, zxv_number(0)));
  u_set(values, "percentHeight", zxv_bind(layout_percent, zxv_number(1)));
  return values;
}
#endif
