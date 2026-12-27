#ifndef GDX_VECTOR_TEXT_H
#define GDX_VECTOR_TEXT_H
#include "float_text.h"
#include "number_parse.h"

static const char *const vector_text_fields[] = {"x", "y", "z", "w"};

static zx_value vector_text(zx_value v, int dim) {
  return gdx_float_fields(v, vector_text_fields, dim, "(", ")");
}

static zx_value vector_string_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), text = u_at(args, 0);
  int dim = u_int(binding, 2);
  int bounds = dim == 4 && !u_is_undefined(u_get(self, "__gdxRectangle"));
  if (!u_int(binding, 1)) {
    return bounds ? gdx_float_fields(self, gdx_bounds_fields, 4, "[", "]")
                  : vector_text(self, dim);
  }
  if (u_is_null(text)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  int n = zxv_length(text), start = 1;
  double components[4];
  int ok = n >= 2 && zxv_char_code(text, 0) == (bounds ? '[' : '(') &&
           zxv_char_code(text, n - 1) == (bounds ? ']' : ')');
  for (int i = 0; ok && i < dim; ++i) {
    int end = i + 1 == dim ? n - 1 : (int)zxv_find(text, zxv_string(","), start);
    ok = end > start && gdx_parse_real(text, start, end, 1, &components[i]);
    start = end + 1;
  }
  if (!ok) {
    zx_value message = zxv_concat(zxv_string(bounds     ? "Malformed Rectangle: "
                                             : dim == 2 ? "Malformed Vector2: "
                                             : dim == 3 ? "Malformed Vector3: "
                                                        : "Malformed Vector4: "),
                                  text);
    zxv_throw(
        zxv_record("name", zxv_string("GdxRuntimeException"), "message", message));
  }
  /* Do not mutate the receiver until every component is valid. */
  const char *const *fields = bounds ? gdx_bounds_fields : vector_text_fields;
  for (int i = 0; i < dim; ++i) {
    u_number(self, fields[i], components[i]);
  }
  return self;
}
#endif
