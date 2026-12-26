#ifndef GDX_ARRAY_TEXT_H
#define GDX_ARRAY_TEXT_H

/* UTF-16 code-unit storage and libGDX CharArray ranges. String construction,
 * searching, slicing and movement use the shared portable text/array core. */
static zx_value char_array_string(zx_value self, int begin, int end,
                                  zx_value separator) {
  zx_value text = zxv_string(""), items = u_get(self, "items");
  for (int i = begin; i < end; i++) {
    if (i > begin && !u_is_undefined(separator)) {
      text = zxv_concat(text, zxv_to_string(separator));
    }
    text = zxv_concat(text, zxv_char((unsigned)u_at_number(items, i)));
  }
  return text;
}

static void char_array_range(int start, int end, int size) {
  if (start < 0 || end > size || start > end) {
    array_error("IndexOutOfBoundsException", "invalid character range");
  }
}

static zx_value char_array_wrap(zx_value binding, zx_value args) {
  zx_value input = u_at(args, 0);
  zx_value self = new_primitive_array(zxv_number(A_CHAR), zxv_list(zxv_number(0)));
  u_set(self, "items", input);
  u_number(self, "size",
           u_is_undefined(u_at(args, 1)) ? zxv_length(input) : u_at_number(args, 1));
  return self;
}

static zx_value char_text_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), items = u_get(self, "items");
  int op = u_int(binding, 1), size = u_num(self, "size"), index = u_value_number(first);
  if (zxv_is_string(first)) {
    first = zxv_to_string(first);
  }
  if (op == 0) {
    return zxv_number(size);
  }
  if (op == 1) {
    return zxv_number(zxv_length(items));
  }
  if (op == 2) {
    array_index(index, size, 0);
    return u_at(items, index);
  }
  if (op == 3 || op == 6) {
    zx_value text = char_array_string(self, 0, size, op == 3 ? first : zxv_undefined());
    if (op == 6) {
      u_number(self, "size", 0);
    }
    return text;
  }
  if (op == 4 || op == 5 || op == 7 || op == 21) {
    int end = u_is_undefined(u_at(args, 1)) ? size : u_at_number(args, 1);
    if (op == 7 && u_is_undefined(first)) {
      index = 0;
    }
    if (op == 21 && array_arg_count(args) <= 1) {
      zx_value target = first;
      if (u_is_null(target) || u_is_undefined(target) || zxv_length(target) < size) {
        target = zxv_method2(items, "slice", zxv_number(0), zxv_number(size));
      } else {
        for (int i = 0; i < size; i++) {
          zxv_set(target, zxv_number(i), u_at(items, i));
        }
      }
      return target;
    }
    char_array_range(index, end, size);
    if (op == 21) {
      zx_value target = u_at(args, 2);
      int offset = u_at_number(args, 3);
      if (offset < 0 || offset + end - index > zxv_length(target)) {
        array_error("IndexOutOfBoundsException", "invalid target range");
      }
      for (int i = index; i < end; i++) {
        zxv_set(target, zxv_number(offset + i - index), u_at(items, i));
      }
      return zxv_undefined();
    }
    return op == 7 ? zxv_method2(items, "slice", zxv_number(index), zxv_number(end))
                   : char_array_string(self, index, end, zxv_undefined());
  }
  if (op >= 8 && op <= 12) {
    zx_value text = char_array_string(self, 0, size, zxv_undefined());
    if (zxv_is_number(first)) {
      int start = u_is_undefined(u_at(args, 1)) ? (op == 12 ? size - 1 : 0)
                                                : u_at_number(args, 1);
      int result = -1;
      if (op == 12) {
        if (start >= size) {
          start = size - 1;
        }
        for (int i = start; i >= 0; i--) {
          if (u_at_number(items, i) == index) {
            result = i;
            break;
          }
        }
      } else {
        if (start < 0) {
          start = 0;
        }
        for (int i = start; i < size; i++) {
          if (u_at_number(items, i) == index) {
            result = i;
            break;
          }
        }
      }
      return op == 10 ? zxv_boolean(result >= 0) : zxv_number(result);
    }
    if (u_is_null(first)) {
      array_error("NullPointerException", "null search string");
    }
    if (op == 8) {
      return zxv_method1(text, "startsWith", first);
    }
    if (op == 9) {
      return zxv_method1(text, "endsWith", first);
    }
    zx_value position = u_at(args, 1);
    zx_value result;
    if (op == 12) {
      result = u_is_undefined(position)
                   ? zxv_method1(text, "lastIndexOf", first)
                   : zxv_method2(text, "lastIndexOf", first, position);
    } else {
      result = u_is_undefined(position) ? zxv_method1(text, "indexOf", first)
                                        : zxv_method2(text, "indexOf", first, position);
    }
    return op == 10 ? zxv_boolean(zxv_as_number(result) >= 0) : result;
  }
  if (op == 13) {
    array_index(index, size, 1);
    if (index >= zxv_length(items)) {
      array_error("ArrayIndexOutOfBoundsException", "index exceeds capacity");
    }
    zxv_set(items, zxv_number(index), array_number(A_CHAR, u_at_number(args, 1)));
    return self;
  }
  if (op == 14) {
    if (index < 0) {
      array_error("IndexOutOfBoundsException", "negative length");
    }
    items = array_reserve(self, index, 1.75f);
    for (int i = size; i < index; i++) {
      zxv_set(items, zxv_number(i), zxv_number(0));
    }
    u_number(self, "size", index);
    return self;
  }
  if (op == 15) {
    int begin = 0, end = size;
    while (begin < end && u_at_number(items, begin) <= 32) {
      begin++;
    }
    while (begin < end && u_at_number(items, end - 1) <= 32) {
      end--;
    }
    zxv_method3(items, "copyWithin", zxv_number(0), zxv_number(begin), zxv_number(end));
    u_number(self, "size", end - begin);
    return self;
  }
  if (op == 16) {
    if (zxv_length(items) > size) {
      array_resize(self, size);
    }
    return zxv_undefined();
  }
  if (op == 17 || op == 18) {
    int end = op == 18 ? index + 1 : u_at_number(args, 1);
    char_array_range(index, end, size);
    zxv_method3(items, "copyWithin", zxv_number(index), zxv_number(end),
                zxv_number(size));
    u_number(self, "size", size - end + index);
    return self;
  }
  if (op == 19 || op == 20) {
    if (u_is_null(first)) {
      return zxv_boolean(0);
    }
    if (op == 20) {
      return zxv_boolean(
          zxv_equal(char_array_string(self, 0, size, zxv_undefined()), first));
    }
    if (!u_is_object(first) || u_num(first, "__gdxArrayKind") != A_CHAR ||
        u_num(first, "size") != size) {
      return zxv_boolean(0);
    }
    for (int i = 0; i < size; i++) {
      if (!zxv_equal(u_at(items, i), u_at(u_get(first, "items"), i))) {
        return zxv_boolean(0);
      }
    }
    return zxv_boolean(1);
  }
  if (op == 22) {
    if (array_arg_count(args) == 2) {
      if (size) {
        zxv_method1(self, "append", u_at(args, 1));
      }
      return zxv_method1(self, "append", first);
    }
    zx_value input = first;
    int own_array =
        u_is_object(first) && !u_is_undefined(u_get(first, "__gdxArrayKind"));
    if (own_array) {
      input = u_get(first, "items");
    }
    if (!zxv_is_array(input)) {
      zx_value text = zxv_is_number(first) ? zxv_char((unsigned)index)
                      : u_is_object(first)
                          ? zxv_to_string(zxv_method0(first, "toString"))
                          : zxv_to_string(first);
      input = zxv_array();
      for (int i = 0; i < zxv_length(text); i++) {
        u_push(input, zxv_number(zxv_char_code(text, i)));
      }
    }
    int begin = 0, end = zxv_length(input);
    if (own_array) {
      end = u_num(first, "size");
    }
    if (!u_is_null(first) && !u_is_undefined(u_at(args, 1))) {
      begin = u_at_number(args, 1);
      end = u_at_number(args, 2);
      if (zxv_is_array(first)) {
        end += begin;
      }
      char_array_range(begin, end, zxv_length(input));
    }
    items = array_reserve(self, size + end - begin, 1.75f);
    for (int i = begin; i < end; i++) {
      zxv_set(items, zxv_number(size + i - begin),
              array_number(A_CHAR, u_at_number(input, i)));
    }
    u_number(self, "size", size + end - begin);
    return self;
  }
  if (op >= 23 && op <= 25) {
    int begin = op == 24 ? size - index : op == 25 ? index : 0;
    int end = op == 25 ? index + u_at_number(args, 1) : op == 24 ? size : index;
    if ((op != 25 && index < 0) ||
        (op == 25 && (index < 0 || u_at_number(args, 1) < 0))) {
      array_error("IndexOutOfBoundsException", "negative string range");
    }
    if (begin < 0) {
      begin = 0;
    }
    if (begin > size) {
      begin = size;
    }
    if (end > size) {
      end = size;
    }
    return char_array_string(self, begin, end, zxv_undefined());
  }
  return zxv_undefined();
}
#endif
