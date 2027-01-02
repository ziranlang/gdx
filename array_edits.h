#ifndef GDX_ARRAY_EDITS_H
#define GDX_ARRAY_EDITS_H

/* Shift the tail in the existing backing array whenever capacity permits. */
static void char_splice(zx_value self, int begin, int end, zx_value source, int offset,
                        int count, int replacing) {
  int size = u_num(self, "size"), next = size - (end - begin) + count;
  gdx_check_range(begin, end, size);
  zx_value items = u_get(self, "items");
  if (count != end - begin) {
    /* CharArray.replace passes the new total to require(additionalCapacity). */
    if (replacing || count > 0) {
      items = array_reserve(self, replacing ? size + next : next, 1.75f);
    }
    zxv_method3(items, "copyWithin", zxv_number(begin + count), zxv_number(end),
                zxv_number(size));
    u_number(self, "size", next);
  }
  if (zxv_is_array(source)) {
    if (zxv_equal(items, source)) {
      zxv_method3(items, "copyWithin", zxv_number(begin), zxv_number(offset),
                  zxv_number(offset + count));
    } else {
      for (int i = 0; i < count; ++i) {
        zxv_set(items, zxv_number(begin + i),
                array_number(A_CHAR, u_at_number(source, offset + i)));
      }
    }
  } else {
    for (int i = 0; i < count; ++i) {
      zxv_set(items, zxv_number(begin + i),
              zxv_number(zxv_char_code(source, offset + i)));
    }
  }
}

static zx_value char_insert_value(zx_value self, zx_value args) {
  int index = u_int(args, 0), size = u_num(self, "size");
  gdx_check_place(index, size);
  zx_value source = u_at(args, 1);
  if (zxv_is_number(source)) {
    source = char_numeric_text(source);
  } else if (!zxv_is_array(source)) {
    source = u_is_object(source) && u_is_function(u_get(source, "toString"))
                 ? zxv_to_string(zxv_method0(source, "toString"))
                 : zxv_to_string(source);
  }
  int offset = 0, count = zxv_length(source);
  if (zxv_is_array(source) && array_arg_count(args) == 4) {
    offset = u_int(args, 2);
    count = u_int(args, 3);
    if (offset < 0 || offset > zxv_length(source)) {
      gdx_raise("IndexOutOfBoundsException", "Invalid offset: #", offset, 0, 0);
    }
    if (count < 0 || offset > zxv_length(source) - count) {
      gdx_raise("IndexOutOfBoundsException", "Invalid length: #", count, 0, 0);
    }
  }
  char_splice(self, index, index, source, offset, count, 0);
  return self;
}

static zx_value char_substitute(zx_value self, zx_value find, zx_value replacement,
                                int all, int deleting) {
  if (u_is_null(find)) {
    array_error(deleting ? "IllegalArgumentException" : "NullPointerException",
                "null search string");
  }
  int length = zxv_is_number(find) ? 1 : zxv_length(find);
  if (!length) {
    return self;
  }
  int begin = 0;
  while (begin < u_num(self, "size")) {
    int pos = u_value_number(zxv_method2(self, "indexOf", find, zxv_number(begin)));
    if (pos < 0) {
      break;
    }
    if (u_is_null(replacement)) {
      array_error("NullPointerException", "null replacement");
    }
    int count = zxv_length(replacement);
    char_splice(self, pos, pos + length, replacement, 0, count, !deleting);
    if (!all) {
      break;
    }
    begin = pos + count;
  }
  return self;
}

enum {
  CE_REVERSE,
  CE_DRAIN,
  CE_DRAIN_RANGE,
  CE_DELETE_FIRST,
  CE_DELETE_ALL,
  CE_REPLACE
};

static zx_value char_edit(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), items = u_get(self, "items");
  int op = u_int(binding, 1), size = u_num(self, "size");
  if (op == CE_REVERSE) {
    /* Restore each low/high pair formed by reversing an original high/low pair.
     * Leave unpaired UTF-16 units intact. */
    zxv_method0(self, "reverse");
    for (int i = 1; i < size; ++i) {
      if (zx_text_is_pair((unsigned)u_at_number(items, i),
                          (unsigned)u_at_number(items, i - 1))) {
        zx_value low = u_at(items, i - 1);
        zxv_set(items, zxv_number(i - 1), u_at(items, i));
        zxv_set(items, zxv_number(i), low);
        ++i;
      }
    }
    return self;
  }
  if (op == CE_DELETE_FIRST || op == CE_DELETE_ALL) {
    return char_substitute(self, first, zxv_string(""), op == CE_DELETE_ALL, 1);
  }
  int start = u_int(args, 0), end = u_int(args, 1);
  if (op == CE_DRAIN) {
    gdx_check_index(items, "index", start, size, 0);
    zx_value value = u_at(items, start);
    zxv_method1(self, "deleteCharAt", first);
    return value;
  }
  if (op == CE_DRAIN_RANGE) {
    zx_value target = u_at(args, 2);
    if (!size || start == end) {
      return zxv_number(0);
    }
    if (u_is_null(target)) {
      array_error("NullPointerException", "null drain target");
    }
    int capacity = zxv_length(target), offset = u_int(args, 3);
    if (capacity == 0) {
      return zxv_number(0);
    }
    if (offset < 0 || offset > capacity || start < 0 || start > end || start > size) {
      array_error("IndexOutOfBoundsException", "invalid drain range");
    }
    int count = end - start;
    if (count > size) {
      count = size;
    }
    if (count > capacity - offset) {
      count = capacity - offset;
    }
    if (count > size - start) {
      array_error("IndexOutOfBoundsException", "invalid source range");
    }
    if (zxv_equal(items, target)) {
      zxv_method3(items, "copyWithin", zxv_number(offset), first,
                  zxv_number(start + count));
    } else {
      for (int i = 0; i < count; ++i) {
        zxv_set(target, zxv_number(offset + i), u_at(items, start + i));
      }
    }
    zxv_method2(self, "delete", first, zxv_number(start + count));
    return zxv_number(count);
  }
  if (array_arg_count(args) == 2) {
    return char_substitute(self, first, u_at(args, 1), 1, 0);
  }
  zx_value replacement = u_at(args, 2);
  gdx_check_range(start, end, size);
  if (u_is_null(replacement)) {
    array_error("NullPointerException", "null replacement");
  }
  char_splice(self, start, end, replacement, 0, zxv_length(replacement), 1);
  return self;
}

static void char_bind_edits(zx_value self) {
  zx_value methods;
  if (gdx_class(self, "char_bind_edits", 0, &methods)) {
    static const char *const names[] = {"reverseCodePoints", "drainChar", "drainChars",
                                        "deleteFirst",       "deleteAll", "replace"};
    for (int i = 0; i <= CE_REPLACE; ++i) {
      gdx_share(methods, names[i], char_edit, i, 0);
    }
  }
}
#endif
