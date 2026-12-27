#ifndef GDX_MATRIX_TEXT_H
#define GDX_MATRIX_TEXT_H
#include "float_text.h"

static zx_value gdx_matrix_text(const float *values, int size, int final_newline) {
  zx_value text = zxv_string("");
  for (int row = 0; row < size; ++row) {
    for (int col = 0; col < size; ++col) {
      text = zxv_concat(text, zxv_string(col ? "|" : "["));
      text = zxv_concat(text, gdx_float_text(values[row + col * size]));
    }
    text = zxv_concat(text, zxv_string(row + 1 < size || final_newline ? "]\n" : "]"));
  }
  return text;
}

#endif
