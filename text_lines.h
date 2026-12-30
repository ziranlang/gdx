#ifndef GDX_TEXT_LINES_H
#define GDX_TEXT_LINES_H

/* A text file read line by line, like BufferedReader.readLine. */
static zx_value text_part(zx_value text, int from, int to) {
  return zxv_units(text, from, to - from);
}

static zx_value text_lines(zx_value text) {
  zx_value lines = zxv_array();
  int n = zxv_length(text), start = 0;
  for (int i = 0; i < n; i++) {
    int c = zxv_char_code(text, i);
    if (c != '\n' && c != '\r') {
      continue;
    }
    u_push(lines, text_part(text, start, i));
    if (c == '\r' && i + 1 < n && zxv_char_code(text, i + 1) == '\n') {
      i++;
    }
    start = i + 1;
  }
  if (start < n) {
    u_push(lines, text_part(text, start, n));
  }
  return lines;
}

/* The next line, or null after the last one. */
static zx_value text_next(zx_value reader) {
  int at = u_num(reader, "at");
  zx_value lines = u_get(reader, "lines");
  u_number(reader, "at", at + 1);
  return at < zxv_length(lines) ? u_at(lines, at) : zxv_null();
}

static zx_value text_reader(zx_value file) {
  return zxv_record("at", zxv_number(0), "lines",
                    text_lines(gdx_invoke(file, "readString", zxv_array())));
}

static int text_starts(zx_value text, const char *word) {
  return zxv_starts_with(text, zxv_string(word));
}

static int text_find(zx_value text, const char *word) {
  return zxv_as_number(zxv_method1(text, "indexOf", zxv_string(word)));
}

/* String.trim: everything up to the space character goes. */
static zx_value text_trim(zx_value text) {
  int from = 0, to = zxv_length(text);
  while (from < to && zxv_char_code(text, from) <= ' ') {
    from++;
  }
  while (to > from && zxv_char_code(text, to - 1) <= ' ') {
    to--;
  }
  return text_part(text, from, to);
}
#endif
