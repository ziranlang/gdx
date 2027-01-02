#ifndef GDX_CHARSET_TEXT_H
#define GDX_CHARSET_TEXT_H
#include <stdlib.h>

/* The charsets that every Java runtime has. Bytes are text with one character each. */
static void file_fail(const char *name, zx_value message, zx_value cause) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message, "cause", cause));
}

static void file_io_error(const char *text) {
  file_fail("IOException", zxv_string(text), zxv_null());
}

static int file_absent(zx_value value) {
  return u_is_null(value) || u_is_undefined(value);
}

typedef enum {
  CHARSET_UTF8,
  CHARSET_LATIN1,
  CHARSET_ASCII,
  CHARSET_UTF16,
  CHARSET_UTF16BE,
  CHARSET_UTF16LE
} FileCharset;

static FileCharset file_charset(zx_value name) {
  static const char *const names[] = {"UTF-8",  "ISO-8859-1", "US-ASCII",
                                      "UTF-16", "UTF-16BE",   "UTF-16LE",
                                      "UTF8",   "LATIN1",     "ASCII"};
  if (file_absent(name)) {
    return CHARSET_UTF8;
  }
  zx_value upper = zxv_method0(name, "toUpperCase");
  for (int i = 0; i < u_count(names); i++) {
    if (u_is(upper, names[i])) {
      return (FileCharset)(i % 6);
    }
  }
  file_fail("UnsupportedEncodingException", name, zxv_null());
  return CHARSET_UTF8;
}

/* Text from units that the caller allocated. */
static zx_value file_take_units(unsigned short *units, int count) {
  zx_value text = count ? zxv_units_from(units, count) : zxv_string("");
  free(units);
  return text;
}

static unsigned short *file_units(int count) {
  unsigned short *units = malloc((count + 1) * sizeof *units);
  if (!units) {
    file_fail("OutOfMemoryError", zxv_null(), zxv_null());
  }
  return units;
}

static zx_value file_decode(zx_value bytes, FileCharset charset) {
  int count = zxv_length(bytes);
  if (charset == CHARSET_LATIN1) {
    return bytes;
  }
  if (charset == CHARSET_UTF8) {
    unsigned char *memory = malloc(count + 1);
    if (!memory) {
      file_fail("OutOfMemoryError", zxv_null(), zxv_null());
    }
    for (int i = 0; i < count; i++) {
      memory[i] = (unsigned char)zxv_char_code(bytes, i);
    }
    zx_value text = count ? zxv_string_from_utf8(memory, count) : bytes;
    free(memory);
    return text;
  }
  unsigned short *units = file_units(count);
  int used = 0;
  if (charset == CHARSET_ASCII) {
    for (; used < count; used++) {
      int byte = zxv_char_code(bytes, used);
      units[used] = byte < 128 ? byte : 0xfffd;
    }
    return file_take_units(units, used);
  }
  int at = 0, little = charset == CHARSET_UTF16LE;
  if (charset == CHARSET_UTF16 && count > 1) {
    int first = zxv_char_code(bytes, 0) * 256 + zxv_char_code(bytes, 1);
    little = first == 0xfffe;
    at = little || first == 0xfeff ? 2 : 0;
  }
  for (; at + 1 < count; at += 2) {
    int high = zxv_char_code(bytes, at + little),
        low = zxv_char_code(bytes, at + !little);
    units[used++] = (unsigned short)(high * 256 + low);
  }
  if (at < count) {
    units[used++] = 0xfffd;
  }
  return file_take_units(units, used);
}

/* One character per byte. What a charset cannot write becomes '?'. */
static zx_value file_encode(zx_value text, FileCharset charset, int first) {
  int count = zxv_length(text), used = 0;
  unsigned short *bytes = file_units(count * 3 + 2);
  if (charset == CHARSET_UTF16 && first && count) {
    bytes[used++] = 0xfe;
    bytes[used++] = 0xff;
  }
  for (int i = 0; i < count; i++) {
    unsigned unit = zxv_char_code(text, i);
    unsigned low = i + 1 < count ? (unsigned)zxv_char_code(text, i + 1) : 0;
    int surrogate = unit >= 0xd800 && unit < 0xe000,
        pair = surrogate && unit < 0xdc00 && low >= 0xdc00 && low < 0xe000;
    if (charset >= CHARSET_UTF16) {
      if (pair) {
        i++;
      } else if (surrogate) {
        unit = 0xfffd;
      }
      int little = charset == CHARSET_UTF16LE;
      bytes[used + little] = unit >> 8;
      bytes[used + !little] = unit & 255;
      used += 2;
      if (pair) {
        bytes[used + little] = low >> 8;
        bytes[used + !little] = low & 255;
        used += 2;
      }
      continue;
    }
    if (surrogate) {
      i += pair;
      if (!pair || charset != CHARSET_UTF8) {
        bytes[used++] = '?';
        continue;
      }
      unit = 0x10000 + ((unit - 0xd800) << 10) + (low - 0xdc00);
      bytes[used++] = 0xf0 | (unit >> 18);
      bytes[used++] = 0x80 | ((unit >> 12) & 63);
      bytes[used++] = 0x80 | ((unit >> 6) & 63);
      bytes[used++] = 0x80 | (unit & 63);
    } else if (charset != CHARSET_UTF8) {
      bytes[used++] = unit < (charset == CHARSET_ASCII ? 128 : 256) ? unit : '?';
    } else if (unit < 0x80) {
      bytes[used++] = unit;
    } else if (unit < 0x800) {
      bytes[used++] = 0xc0 | (unit >> 6);
      bytes[used++] = 0x80 | (unit & 63);
    } else {
      bytes[used++] = 0xe0 | (unit >> 12);
      bytes[used++] = 0x80 | ((unit >> 6) & 63);
      bytes[used++] = 0x80 | (unit & 63);
    }
  }
  return file_take_units(bytes, used);
}

static void file_range(zx_value array, int offset, int count) {
  if (offset < 0 || count < 0 || count > (int)zxv_length(array) - offset) {
    file_fail("IndexOutOfBoundsException", zxv_null(), zxv_null());
  }
}

static zx_value file_signed_bytes(zx_value data, int at) {
  zx_value bytes = zxv_array();
  for (int count = zxv_length(data); at < count; at++) {
    u_push(bytes, zxv_number((signed char)(unsigned char)zxv_char_code(data, at)));
  }
  return bytes;
}
#endif
