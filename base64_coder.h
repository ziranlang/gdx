#ifndef GDX_BASE64_CODER_H
#define GDX_BASE64_CODER_H
#include "../text/ziran_text.h"

static zx_value coder_table(zx_value table, zx_value args) {
  return table;
}

static zx_value coder_map(zx_value context, zx_value args) {
  zx_value enc = zxv_array(), dec = zxv_array();
  for (int i = 0; i < 128; i++) {
    u_push(dec, zxv_number(-1));
  }
  for (int i = 0; i < 64; i++) {
    int c = i < 26   ? 'A' + i
            : i < 52 ? 'a' + i - 26
            : i < 62 ? '0' + i - 52
                     : u_int(args, i - 62);
    if (c < 0 || c >= 128) {
      zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
      return zxv_undefined();
    }
    u_push(enc, zxv_number(c));
    zxv_set(dec, zxv_number(c), zxv_number(i));
  }
  return gdx_identify(zxv_record("getEncodingMap", zxv_bind(coder_table, enc),
                                 "getDecodingMap", zxv_bind(coder_table, dec)),
                      "com.badlogic.gdx.utils.Base64Coder.CharMap");
}

static zx_value coder_utf8(zx_value text) {
  zx_value bytes = zxv_array();
  int n = zxv_length(text);
  for (int i = 0; i < n; i++) {
    unsigned c = zxv_char_code(text, i);
    if (c >= 0xd800 && c <= 0xdfff) {
      unsigned next = i + 1 < n ? zxv_char_code(text, i + 1) : 0;
      if (zx_text_is_pair(c, next)) {
        c = zx_text_join_pair(c, next);
        i++;
      } else {
        c = '?';
      }
    }
    unsigned char codes[4];
    int width = zx_text_utf8_sequence(c, codes);
    for (int j = 0; j < width; j++) {
      u_push(bytes, zxv_number(codes[j]));
    }
  }
  return bytes;
}

static zx_value coder_error(const char *message) {
  zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                       message ? zxv_string(message) : zxv_null()));
  return zxv_undefined();
}

/* Java chars are UTF-16 numbers. String overloads join the same units. */
static zx_value coder_encode(zx_value input, int offset, int count, zx_value alphabet,
                             int text) {
  zx_value out = zxv_array();
  for (int i = 0; i < count; i += 3) {
    int remaining = count - i;
    int a = u_int(input, offset + i) & 255;
    int b = remaining > 1 ? u_int(input, offset + i + 1) & 255 : 0;
    int c = remaining > 2 ? u_int(input, offset + i + 2) & 255 : 0;
    int word = (a << 16) | (b << 8) | c;
    for (int j = 0; j < 4; j++) {
      int code = j > remaining ? '=' : u_int(alphabet, (word >> (18 - j * 6)) & 63);
      u_push(out, text ? zxv_char(code) : zxv_number(code));
    }
  }
  return text ? zxv_method1(out, "join", zxv_string("")) : out;
}

/* String(byte[], UTF_8) replaces one malformed sequence at a time. Keep the
 * first non-continuation for the next character. Encoded surrogates consume
 * the whole three-byte sequence before replacement. */
static zx_value coder_string(zx_value bytes) {
  zx_value units = zxv_array();
  int length = zxv_length(bytes);
  for (int i = 0; i < length;) {
    unsigned lead = u_int(bytes, i++), code = lead;
    if (lead >= 128) {
      unsigned count = zx_text_continuation_count(lead), read = 0;
      code = lead & (127u >> (count + 1));
      while (read < count && i < length) {
        unsigned next = u_int(bytes, i);
        if (next < 128 || next > 191) {
          break;
        }
        if (!read && (next < zx_text_second_low(lead) ||
                      (lead != 0xed && next > zx_text_second_high(lead)))) {
          break;
        }
        code = (code << 6) | (next & 63);
        i++;
        read++;
      }
      if (!count || read != count || !zx_text_valid_scalar(code, count)) {
        code = 0xfffd;
      }
    }
    uint16_t pair[2];
    int width = zx_text_utf16_sequence(code, pair);
    for (int j = 0; j < width; j++) {
      u_push(units, zxv_char(pair[j]));
    }
  }
  return zxv_method1(units, "join", zxv_string(""));
}

static zx_value coder_decode(zx_value input, int offset, int count, zx_value alphabet,
                             int text) {
  if (count % 4) {
    return coder_error("Length of Base64 encoded input string is not a multiple of 4.");
  }
  while (count && u_int(input, offset + count - 1) == '=') {
    count--;
  }
  zx_value out = zxv_array();
  unsigned bits = 0;
  int available = 0;
  for (int i = 0; i < count; i++) {
    int c = u_int(input, offset + i), v = c < 0 || c >= 128 ? -1 : u_int(alphabet, c);
    if (v < 0) {
      return coder_error("Illegal character in Base64 encoded data.");
    }
    bits = (bits << 6) | (unsigned)v;
    available += 6;
    if (available >= 8) {
      available -= 8;
      int octet = (bits >> available) & 255;
      u_push(out, zxv_number(!text && octet >= 128 ? octet - 256 : octet));
    }
  }
  return text ? coder_string(out) : out;
}

enum {
  CODER_ENCODE,
  CODER_DECODE,
  CODER_ENCODE_LINES,
  CODER_DECODE_LINES,
  CODER_ENCODE_STRING,
  CODER_DECODE_STRING
};

static zx_value coder_convert(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), input = u_at(args, 0), option = u_at(args, 1);
  int op = u_int(binding, 1), argc = zxv_length(args), decode = op % 2;
  int lines = op == CODER_ENCODE_LINES || op == CODER_DECODE_LINES,
      text = op >= CODER_ENCODE_STRING;
  zx_value map = u_get(self, "regularMap");
  if (text) {
    if (argc > 1 && zxv_truth(option)) {
      map = u_get(self, "urlsafeMap");
    }
  } else if (argc > 1 && !(argc == 2 && zxv_is_number(option))) {
    map = u_at(args, argc - 1);
  }
  zx_value table = zxv_is_array(map) ? map
                   : decode          ? zxv_method0(map, "getDecodingMap")
                                     : zxv_method0(map, "getEncodingMap");
  if (op == CODER_ENCODE_STRING) {
    input = coder_utf8(input);
  }
  if (decode && zxv_is_string(input)) {
    zx_value chars = zxv_array();
    for (int i = 0; i < zxv_length(input); i++) {
      int c = zxv_char_code(input, i);
      if (!lines || (c != ' ' && c != '\t' && c != '\r' && c != '\n')) {
        u_push(chars, zxv_number(c));
      }
    }
    input = chars;
  }
  int offset = argc >= 4 ? u_int(args, 1) : 0,
      count = argc >= 4 ? u_int(args, 2) : zxv_length(input);
  if (op == CODER_ENCODE && argc == 2 && zxv_is_number(option)) {
    count = u_int(args, 1);
  }
  if (offset < 0 || count < 0 || offset > zxv_length(input) ||
      count > zxv_length(input) - offset) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
    return zxv_undefined();
  }
  if (decode) {
    return coder_decode(input, offset, count, table, text);
  }
  if (!lines) {
    return coder_encode(input, offset, count, table, text);
  }
  int block = argc == 1 ? 57 : gdx_i32(3. * u_int(args, 3)) / 4;
  if (block <= 0) {
    return coder_error(NULL);
  }
  zx_value sep = argc == 1 ? zxv_string("\n") : u_at(args, 4), parts = zxv_array();
  while (count > 0) {
    int length = count < block ? count : block;
    u_push(parts, coder_encode(input, offset, length, table, 1));
    u_push(parts, sep);
    offset += length;
    count -= length;
  }
  return zxv_method1(parts, "join", zxv_string(""));
}

static zx_value coder_type(void) {
  zx_value self = zxv_object();
  u_set(self, "regularMap",
        coder_map(zxv_null(), zxv_list(zxv_number('+'), zxv_number('/'))));
  u_set(self, "urlsafeMap",
        coder_map(zxv_null(), zxv_list(zxv_number('-'), zxv_number('_'))));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const ops[] = {"encode",      "decode",       "encodeLines",
                                      "decodeLines", "encodeString", "decodeString"};
    for (int i = 0; i < u_count(ops); i++) {
      gdx_share(methods, ops[i], coder_convert, i, 0);
    }
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
