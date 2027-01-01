#ifndef GDX_MESSAGE_TEXT_H
#define GDX_MESSAGE_TEXT_H
#include "number_parse.h"

/* The patterns of java.text.MessageFormat, as far as TextFormatter from libGDX 1.14.2
 * (Apache-2.0) passes them on: plain arguments, numbers, dates, times and choices. */
enum {
  LOCALE_TAG = 1,
  LOCALE_ZONE = 8,
  LOCALE_NUMBER = 9,
  LOCALE_STYLE_PATTERN = 11,
  LOCALE_DATE = 13
};

static zx_value locale_tag(zx_value locale) {
  zx_value language = zxv_method0(locale, "getLanguage"),
           country = zxv_method0(locale, "getCountry");
  if (!zxv_length(language)) {
    return zxv_string("und");
  }
  return zxv_length(country)
             ? zxv_concat(language, zxv_concat(zxv_string("-"), country))
             : language;
}

static void message_wrong(const char *text) {
  file_fail("IllegalArgumentException", zxv_string(text), zxv_null());
}

static zx_value message_text(zx_value locale, zx_value pattern, zx_value values);

/* All decimals of a number, so that a half that is a little more goes up. */
static zx_value message_digits(double number) {
  double left = fabs(number) - trunc(fabs(number)), whole = trunc(fabs(number));
  int bits = 0;
  while (left != trunc(left) && bits < 61) {
    left *= 2;
    bits++;
  }
  if (!bits || bits > 60 || whole > 1e15) {
    return zxv_number(number);
  }
  uint64_t rest = (uint64_t)left, unit = (uint64_t)1 << bits;
  zx_value out =
      zxv_concat(zxv_string(number < 0 ? "-" : ""),
                 zxv_concat(zxv_to_string(zxv_number(whole)), zxv_string(".")));
  /* A last 1 stands for what follows 17 decimals. */
  for (int i = 0; rest && i < 17; i++) {
    rest *= 10;
    out = zxv_concat(out, zxv_char('0' + (int)(rest / unit)));
    rest %= unit;
  }
  return rest ? zxv_concat(out, zxv_string("1")) : out;
}

static zx_value message_number(zx_value locale, zx_value value, zx_value skeleton) {
  zx_value tag = zxv_locale(LOCALE_TAG, zxv_list(locale_tag(locale)));
  if (zxv_as_number(zxv_method1(skeleton, "indexOf", zxv_string("group"))) < 0) {
    skeleton = zxv_concat(skeleton, zxv_string(" group-on-aligned"));
  }
  value = message_digits(zxv_as_number(value));
  return u_at(zxv_locale(LOCALE_NUMBER, zxv_list(tag, skeleton, value)), 0);
}

static int message_is_date(zx_value value) {
  return u_is_object(value) && u_is_function(u_get(value, "getTime"));
}

/* KIND is date, time or empty for both. STYLE names a length or is a pattern. */
static zx_value message_date(zx_value locale, zx_value value, zx_value kind,
                             zx_value style) {
  static const char *const lengths[] = {"full", "long", "medium", "short"};
  zx_value tag = zxv_locale(LOCALE_TAG, zxv_list(locale_tag(locale))), pattern = style,
           name = zxv_method0(style, "toLowerCase");
  int length = zxv_length(kind) ? 2 : 3, named = !zxv_length(name);
  for (int i = 0; i < 4; i++) {
    if (u_is(name, lengths[i])) {
      length = i;
      named = 1;
    }
  }
  if (named) {
    pattern = zxv_locale(LOCALE_STYLE_PATTERN,
                         zxv_list(tag, zxv_number(u_is(kind, "time") ? -1 : length),
                                  zxv_number(u_is(kind, "date") ? -1 : length)));
  }
  zx_value time = zxv_is_number(value) ? value : zxv_method0(value, "getTime"),
           zone = zxv_locale(LOCALE_ZONE, zxv_array());
  /* Without a language the JDK has the order of the numbers, and short English names.
   */
  if (u_is(tag, "und")) {
    tag = zxv_string("en");
    pattern = zxv_method2(pattern, "replaceAll", zxv_string("MMMM"), zxv_string("MMM"));
    pattern = zxv_method2(pattern, "replaceAll", zxv_string("EEEE"), zxv_string("EEE"));
  }
  return u_at(zxv_locale(LOCALE_DATE, zxv_list(tag, pattern, zone, time)), 0);
}

static int message_find(zx_value text, int unit, int from) {
  int at = from, count = zxv_length(text);
  while (at < count && (int)zxv_char_code(text, at) != unit) {
    at++;
  }
  return at;
}

static zx_value message_trim(zx_value text) {
  int from = 0, to = zxv_length(text);
  while (from < to && zxv_char_code(text, from) <= ' ') {
    from++;
  }
  while (to > from && zxv_char_code(text, to - 1) <= ' ') {
    to--;
  }
  return zxv_units(text, from, to - from);
}

/* The part of java.text.DecimalFormat that has zeros, number signs, a comma and a
 * percent sign, as a number skeleton. */
static zx_value message_pattern(zx_value pattern) {
  int count = zxv_length(pattern), whole = 0, group = 0, point = 0, percent = 0;
  zx_value digits = zxv_string("."), width = zxv_string("");
  for (int i = 0; i < count; i++) {
    int unit = zxv_char_code(pattern, i);
    if (unit == '.' && !point) {
      point = 1;
    } else if (unit == ',' && !point) {
      group = 1;
    } else if (unit == '%' && i == count - 1) {
      percent = 1;
    } else if (unit == '0' || unit == '#') {
      if (point) {
        digits = zxv_concat(digits, zxv_char(unit));
      } else if (unit == '0') {
        width = zxv_concat(width, zxv_string("0"));
        whole = 1;
      }
    } else {
      file_fail("IllegalArgumentException",
                zxv_concat(zxv_string("Number pattern is not supported: "), pattern),
                zxv_null());
    }
  }
  zx_value out = zxv_length(digits) > 1 ? digits : zxv_string("precision-integer");
  out = zxv_concat(out, zxv_string(group ? " rounding-mode-half-even"
                                         : " rounding-mode-half-even group-off"));
  if (percent) {
    out = zxv_concat(out, zxv_string(" percent"));
  }
  return zxv_concat(
      out,
      zxv_concat(zxv_string(whole ? " integer-width/+" : " integer-width/+#"), width));
}

/* A choice such as 0#none|1#one|1<many: the text of the last limit reached. */
static zx_value message_choice(zx_value locale, zx_value style, double value,
                               zx_value values) {
  zx_value found = zxv_string("");
  int at = 0, count = zxv_length(style), first = 1;
  while (at < count) {
    int end = message_find(style, '|', at), sign = at;
    while (sign < end && zxv_char_code(style, sign) != '#' &&
           zxv_char_code(style, sign) != '<' && zxv_char_code(style, sign) != 0x2264) {
      sign++;
    }
    if (sign >= end) {
      file_fail("IllegalArgumentException",
                zxv_string("Each interval must contain a number before a format"),
                zxv_null());
    }
    zx_value bound = message_trim(zxv_units(style, at, sign - at));
    double limit;
    if (!gdx_parse_real(bound, 0, zxv_length(bound), 0, &limit)) {
      file_fail("IllegalArgumentException", bound, zxv_null());
    }
    int reached = zxv_char_code(style, sign) == '<' ? value > limit : value >= limit;
    if (reached || first) {
      found = zxv_units(style, sign + 1, end - sign - 1);
    }
    if (!reached) {
      break;
    }
    first = 0;
    at = end + 1;
  }
  return message_find(found, '{', 0) < zxv_length(found)
             ? message_text(locale, found, values)
             : found;
}

static zx_value message_value(zx_value locale, zx_value part, zx_value values) {
  int comma = message_find(part, ',', 0), at = 0, digits = 0;
  zx_value number = message_trim(zxv_units(part, 0, comma));
  for (int i = 0; i < zxv_length(number); i++) {
    int unit = zxv_char_code(number, i);
    if (unit < '0' || unit > '9' || digits > 4) {
      digits = 0;
      break;
    }
    at = at * 10 + unit - '0';
    digits++;
  }
  if (!digits) {
    file_fail("IllegalArgumentException",
              zxv_concat(zxv_string("can't parse argument number: "), number),
              zxv_null());
  }
  zx_value kind = zxv_string(""), style = zxv_string("");
  if (comma < zxv_length(part)) {
    int next = message_find(part, ',', comma + 1);
    kind = zxv_method0(message_trim(zxv_units(part, comma + 1, next - comma - 1)),
                       "toLowerCase");
    if (next < zxv_length(part)) {
      style = zxv_units(part, next + 1, zxv_length(part) - next - 1);
    }
  }
  int date = u_is(kind, "date") || u_is(kind, "time");
  if (zxv_length(kind) && !date && !u_is(kind, "number") && !u_is(kind, "choice")) {
    file_fail("IllegalArgumentException",
              zxv_concat(zxv_string("unknown format type: "), kind), zxv_null());
  }
  if (u_is_null(values)) {
    return zxv_string("");
  }
  if (at >= zxv_length(values)) {
    return zxv_concat(zxv_string("{"),
                      zxv_concat(zxv_to_string(zxv_number(at)), zxv_string("}")));
  }
  zx_value value = zxv_get(values, zxv_number(at));
  if (file_absent(value)) {
    return zxv_string("null");
  }
  value = gdx_is_character(value) ? value : gdx_unbox(value);
  if (date && !zxv_is_number(value) && !message_is_date(value)) {
    message_wrong("Cannot format given Object as a Date");
  }
  if (date || (!zxv_length(kind) && message_is_date(value))) {
    return message_date(locale, value, kind, message_trim(style));
  }
  if (!zxv_length(kind)) {
    return zxv_is_number(value)
               ? message_number(locale, value,
                                zxv_string(".### rounding-mode-half-even"))
               : zxv_to_string(value);
  }
  if (u_is(kind, "choice") && zxv_is_number(value)) {
    return message_choice(locale, style, zxv_as_number(value), values);
  }
  if (!zxv_is_number(value)) {
    message_wrong("Cannot format given Object as a Number");
  }
  zx_value name = message_trim(style), skeleton;
  if (!zxv_length(name)) {
    skeleton = zxv_string(".### rounding-mode-half-even");
  } else if (u_is(name, "integer")) {
    skeleton = zxv_string("precision-integer rounding-mode-half-even");
  } else if (u_is(name, "percent")) {
    skeleton = zxv_string("percent precision-integer rounding-mode-half-even");
  } else {
    skeleton = message_pattern(name);
  }
  if (zxv_as_number(zxv_method1(skeleton, "indexOf", zxv_string("percent"))) >= 0) {
    value = zxv_number(zxv_as_number(value) * 100);
  }
  return message_number(locale, value, skeleton);
}

/* Quotes keep braces as text, and two quotes make one. */
static zx_value message_fill(zx_value locale, zx_value pattern, zx_value values) {
  zx_value out = zxv_string(""), part = out;
  int depth = 0, quoted = 0, count = zxv_length(pattern);
  for (int i = 0; i < count; i++) {
    int unit = zxv_char_code(pattern, i);
    zx_value text = zxv_char(unit);
    if (!depth) {
      if (unit == '\'') {
        if (i + 1 < count && zxv_char_code(pattern, i + 1) == '\'') {
          out = zxv_concat(out, text);
          i++;
        } else {
          quoted = !quoted;
        }
      } else if (unit == '{' && !quoted) {
        depth = 1;
        part = zxv_string("");
      } else {
        out = zxv_concat(out, text);
      }
      continue;
    }
    quoted = unit == '\'' ? !quoted : quoted;
    depth += quoted ? 0 : unit == '{' ? 1 : unit == '}' ? -1 : 0;
    if (depth) {
      part = zxv_concat(part, text);
    } else {
      out = zxv_concat(out, message_value(locale, part, values));
    }
  }
  if (depth) {
    file_fail("IllegalArgumentException",
              zxv_string("Unmatched braces in the pattern."), zxv_null());
  }
  return out;
}

static zx_value message_text(zx_value locale, zx_value pattern, zx_value values) {
  message_fill(locale, pattern, zxv_null());
  return message_fill(locale, pattern, values);
}

/* A quote is only a quote here, and two braces make one. */
static zx_value message_escape(zx_value pattern) {
  zx_value out = zxv_string("");
  int count = zxv_length(pattern);
  for (int i = 0; i < count; i++) {
    int unit = zxv_char_code(pattern, i), end = i + 1;
    if (unit == '\'') {
      out = zxv_concat(out, zxv_string("''"));
    } else if (unit != '{') {
      out = zxv_concat(out, zxv_char(unit));
    } else {
      while (end < count && zxv_char_code(pattern, end) == '{') {
        end++;
      }
      if (end - i > 1) {
        out = zxv_concat(out, zxv_string("'"));
        for (int left = (end - i) / 2; left; left--) {
          out = zxv_concat(out, zxv_string("{"));
        }
        out = zxv_concat(out, zxv_string("'"));
      }
      if ((end - i) % 2) {
        out = zxv_concat(out, zxv_string("{"));
      }
      i = end - 1;
    }
  }
  return out;
}

static zx_value message_simple(zx_value pattern, zx_value values) {
  zx_value out = zxv_string("");
  int at = -1, count = zxv_length(pattern);
  for (int i = 0; i < count; i++) {
    int unit = zxv_char_code(pattern, i);
    if (at < 0) {
      if (unit == '{' && (i + 1 >= count || zxv_char_code(pattern, i + 1) != '{')) {
        at = 0;
      } else {
        i += unit == '{';
        out = zxv_concat(out, zxv_char(unit));
      }
    } else if (unit == '}') {
      if (at >= zxv_length(values)) {
        file_fail("IllegalArgumentException",
                  zxv_concat(zxv_string("Argument index out of bounds: "),
                             zxv_to_string(zxv_number(at))),
                  zxv_null());
      }
      if (zxv_char_code(pattern, i - 1) == '{') {
        message_wrong("Missing argument index after a left curly brace");
      }
      zx_value value = zxv_get(values, zxv_number(at));
      out = zxv_concat(out,
                       file_absent(value) ? zxv_string("null") : zxv_to_string(value));
      at = -1;
    } else if (unit < '0' || unit > '9') {
      file_fail("IllegalArgumentException",
                zxv_concat(zxv_string("Unexpected '"),
                           zxv_concat(zxv_char(unit),
                                      zxv_string("' while parsing argument index"))),
                zxv_null());
    } else {
      at = gdx_i32(at * 10.0 + unit - '0');
    }
  }
  if (at >= 0) {
    message_wrong("Unmatched braces in the pattern.");
  }
  return out;
}
#endif
