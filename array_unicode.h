/* libGDX CharArray.java, Apache-2.0. Slices and offsets use UTF-16 unit
 * indices. A surrogate straddling the requested range counts as one unit. */
#include "../text/ziran_text.h"

enum {
  CHAR_AT_POINT,
  CHAR_BEFORE_POINT,
  CHAR_COUNT_POINTS,
  CHAR_OFFSET_POINTS,
  CHAR_ADD_POINT,
  CHAR_PADDING,
  CHAR_PAD_LEFT,
  CHAR_PAD_RIGHT,
  CHAR_NULL,
  CHAR_LINE,
  CHAR_LN,
  CHAR_SEPARATOR
};

static int char_pair_at(zx_value items, int at, int end) {
  return at >= 0 && at + 1 < end &&
         zx_text_is_pair((unsigned)u_at_number(items, at),
                         (unsigned)u_at_number(items, at + 1));
}

static zx_value char_points(zx_value items, int size, int op, int index, int arg) {
  if (op == CHAR_AT_POINT || op == CHAR_BEFORE_POINT) {
    int pos = op == CHAR_AT_POINT ? index : index - 1;
    if (op == CHAR_BEFORE_POINT && (pos < 0 || pos >= size)) {
      gdx_check_place(index < 1 ? -1 : index, size);
    }
    if (pos < 0 || pos >= size) {
      gdx_raise("IndexOutOfBoundsException", NULL, 0, 0, 0);
    }
    int start = op == CHAR_AT_POINT ? pos : pos - 1;
    if (char_pair_at(items, start, size)) {
      return zxv_number(zx_text_join_pair((unsigned)u_at_number(items, start),
                                          (unsigned)u_at_number(items, start + 1)));
    }
    return u_at(items, pos);
  }
  if (op == CHAR_COUNT_POINTS) {
    if (index < 0 || arg > size || index > arg) {
      gdx_raise("IndexOutOfBoundsException", NULL, 0, 0, 0);
    }
    int count = 0;
    while (index < arg) {
      index += char_pair_at(items, index, arg) ? 2 : 1;
      count++;
    }
    return zxv_number(count);
  }
  if (index < 0 || index > size) {
    gdx_raise("IndexOutOfBoundsException", NULL, 0, 0, 0);
  }
  while (arg > 0 && index < size) {
    index += char_pair_at(items, index, size) ? 2 : 1;
    arg--;
  }
  while (arg < 0 && index > 0) {
    index -= char_pair_at(items, index - 2, size) ? 2 : 1;
    arg++;
  }
  if (arg != 0) {
    gdx_raise("IndexOutOfBoundsException", NULL, 0, 0, 0);
  }
  return zxv_number(index);
}

static zx_value char_extra(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  int op = u_int(binding, 1), size = u_num(self, "size");
  if (op <= CHAR_OFFSET_POINTS) {
    return char_points(u_get(self, "items"), size, op, u_int(args, 0), u_int(args, 1));
  }
  if (op == CHAR_ADD_POINT) {
    int point = u_int(args, 0);
    if (point < 0 || point > 0x10ffff) {
      array_error("IllegalArgumentException", "invalid code point");
    }
    uint16_t units[2];
    int length = zx_text_utf16_sequence((unsigned)point, units);
    zx_value items = array_reserve(self, size + length, 1.75f);
    for (int i = 0; i < length; i++) {
      zxv_set(items, zxv_number(size + i), zxv_number(units[i]));
    }
    u_number(self, "size", size + length);
    return self;
  }
  if (op == CHAR_PADDING || op == CHAR_PAD_LEFT || op == CHAR_PAD_RIGHT) {
    int padding = op == CHAR_PADDING, width = u_int(args, padding ? 0 : 1);
    if (width <= 0) {
      return self;
    }
    zx_value text = padding              ? zxv_string("")
                    : u_is_object(first) ? zxv_to_string(zxv_method0(first, "toString"))
                                         : zxv_to_string(first);
    int offset = op == CHAR_PAD_LEFT ? zxv_length(text) - width : 0;
    zx_value pad = array_number(A_CHAR, u_at_number(args, padding ? 1 : 2));
    zx_value items = array_reserve(self, size + width, 1.75f);
    for (int i = 0; i < width; i++) {
      int pos = i + offset;
      zxv_set(items, zxv_number(size + i),
              pos >= 0 && pos < zxv_length(text) ? zxv_number(zxv_char_code(text, pos))
                                                 : pad);
    }
    u_number(self, "size", size + width);
    return self;
  }
  if (op == CHAR_SEPARATOR) {
    zx_value separator = first;
    if (!u_int(binding, 2) && zxv_is_number(second)) {
      if (u_int(args, 1) <= 0) {
        return self;
      }
    } else if (!size) {
      separator = second;
    }
    return u_is_null(separator) || u_is_undefined(separator)
               ? self
               : zxv_method1(self, "append", separator);
  }
  if (op == CHAR_NULL) {
    return zxv_method1(self, "append", zxv_string("null"));
  }
  if (!u_is_undefined(first)) {
    if (u_is_undefined(second)) {
      zxv_method1(self, "append", first);
    } else {
      zxv_method3(self, "append", first, second, u_at(args, 2));
    }
  }
  return zxv_method1(self, "append", zxv_number(10));
}

static void char_extra_bind(zx_value self) {
  zx_value methods;
  if (gdx_class(self, "char_extra_bind", 0, &methods)) {
    static const char *const names[] = {"codePointAt",
                                        "codePointBefore",
                                        "codePointCount",
                                        "offsetByCodePoints",
                                        "appendCodePoint",
                                        "appendPadding",
                                        "appendFixedWidthPadLeft",
                                        "appendFixedWidthPadRight",
                                        "appendNull",
                                        "appendLine",
                                        "appendln",
                                        "appendSeparator"};
    gdx_share(methods, "appendSeparatorOrDefault", char_extra, CHAR_SEPARATOR, 1);
    for (int i = 0; i <= CHAR_SEPARATOR; i++) {
      gdx_share(methods, names[i], char_extra, i, 0);
    }
  }
}
