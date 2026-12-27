#ifndef GDX_ARRAY_STRINGS_H
#define GDX_ARRAY_STRINGS_H
#include "value.h"
#include "float_text.h"

static zx_value gdx_element_text(zx_value value) {
  return u_is_object(value) && u_is_function(u_get(value, "toString"))
             ? zxv_method0(value, "toString")
             : zxv_to_string(value);
}

static zx_value gdx_join_elements(zx_value parts, zx_value separator) {
  int brackets = u_is_undefined(separator);
  zx_value text = zxv_method1(parts, "join",
                              brackets ? zxv_string(", ") : zxv_to_string(separator));
  return brackets ? zxv_concat(zxv_concat(zxv_string("["), text), zxv_string("]"))
                  : text;
}

static zx_value gdx_array_string(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), items = u_get(self, "items"), parts = zxv_array();
  int floats = u_int(binding, 1), size = u_num(self, "size");
  for (int i = 0; i < size; ++i) {
    u_push(parts, floats ? gdx_float_text(u_at_number(items, i))
                         : gdx_element_text(u_at(items, i)));
  }
  return gdx_join_elements(parts, u_at(args, 0));
}
#endif
