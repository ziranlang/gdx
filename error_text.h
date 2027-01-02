#ifndef GDX_ERROR_TEXT_H
#define GDX_ERROR_TEXT_H

/* TEXT with the numbers in place of its "#". One in front of a letter stays, as in
 * "Container#setActor". */
static zx_value gdx_text(const char *text, int a, int b, int c) {
  int numbers[] = {a, b, c}, next = 0;
  zx_value message = zxv_string("");
  for (const char *from = text;; text++) {
    int number = *text == '#' && !((text[1] | 32) >= 'a' && (text[1] | 32) <= 'z');
    if (number || !*text) {
      message = zxv_concat(message, zxv_units(zxv_string(from), 0, (int)(text - from)));
      from = text + 1;
    }
    if (!*text) {
      break;
    }
    if (number) {
      message = zxv_concat(message, zxv_to_string(zxv_number(numbers[next++])));
    }
  }
  return message;
}

/* Throws the exception NAME with the text of libGDX. Some exceptions have none. */
static void gdx_raise(const char *name, const char *text, int a, int b, int c) {
  zxv_throw(zxv_record("name", zxv_string(name), "message",
                       text ? gdx_text(text, a, b, c) : zxv_null()));
}

/* The same with a VALUE behind the text. */
static void gdx_raise_with(const char *name, const char *text, zx_value value) {
  zxv_throw(zxv_record("name", zxv_string(name), "message",
                       zxv_concat(zxv_string(text), zxv_to_string(value))));
}

/* A Java array has no item INDEX. */
static void gdx_no_item(int index, int length) {
  gdx_raise("ArrayIndexOutOfBoundsException", "Index # out of bounds for length #",
            index, length, 0);
}

/* INDEX has to be below SIZE, or equal to it where an item comes in. WHAT names it. */
static void gdx_check_index(zx_value items, const char *what, int index, int size,
                            int insertion) {
  if (index >= size + insertion) {
    zx_value text =
        zxv_concat(zxv_string(what), zxv_string(insertion ? " can't be > size: "
                                                          : " can't be >= size: "));
    text = zxv_concat(text, zxv_to_string(zxv_number(index)));
    text = zxv_concat(text, zxv_string(insertion ? " > " : " >= "));
    zxv_throw(zxv_record("name", zxv_string("IndexOutOfBoundsException"), "message",
                         zxv_concat(text, zxv_to_string(zxv_number(size)))));
  }
  if (index < 0) {
    gdx_no_item(index, zxv_length(items));
  }
}

/* A place between characters, where something comes in. */
static void gdx_check_place(int index, int size) {
  if (index < 0 || index > size) {
    gdx_raise("IndexOutOfBoundsException", "index: #, size: #", index, size, 0);
  }
}

static void gdx_check_range(int start, int end, int size) {
  const char *name = "IndexOutOfBoundsException";
  if (start < 0) {
    gdx_raise(name, "start: #", start, 0, 0);
  }
  if (end > size) {
    gdx_raise(name, "end: #, size: #", end, size, 0);
  }
  if (start > end) {
    gdx_raise(name, "start: #, end: #", start, end, 0);
  }
}

/* CharArray lets the place behind its text pass where it removes, and then moves one
 * item too few. */
static void gdx_need_last(int index, int size) {
  if (index == size) {
    gdx_raise("ArrayIndexOutOfBoundsException", "arraycopy: length -1 is negative", 0,
              0, 0);
  }
}

/* COUNT items from OFFSET on have to be in the SIZE items of a collection. */
static void gdx_need_part(const char *what, int offset, int count, int size) {
  if ((double)offset + count > size) {
    zx_value text = zxv_concat(zxv_string(what), zxv_string(" must be <= size: "));
    int numbers[] = {offset, count, size};
    static const char *const between[] = {"", " + ", " <= "};
    for (int i = 0; i < 3; i++) {
      text = zxv_concat(text, zxv_string(between[i]));
      text = zxv_concat(text, zxv_to_string(zxv_number(numbers[i])));
    }
    zxv_throw(
        zxv_record("name", zxv_string("IllegalArgumentException"), "message", text));
  }
  if (offset < 0 || count < 0) {
    gdx_raise("ArrayIndexOutOfBoundsException", "Index # out of bounds for length #",
              offset < 0 ? offset : count, size, 0);
  }
}

static void gdx_need_size(int size) {
  if (size < 0) {
    gdx_raise("IllegalArgumentException", "newSize must be >= 0: #", size, 0, 0);
  }
}

static void gdx_need_room(int more) {
  if (more < 0) {
    gdx_raise("IllegalArgumentException", "additionalCapacity must be >= 0: #", more, 0,
              0);
  }
}
#endif
