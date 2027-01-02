#include "value.h"
#include "type_registry.h"
#include "charset_text.h"
#include "message_text.h"

/* Translated texts from .properties files, after I18NBundle of libGDX 1.14.2
 * (Apache-2.0). A text that a language misses comes from its parent. */
#define BUNDLE_NAME "com.badlogic.gdx.utils.I18NBundle"

static zx_value settings, locale_class;

enum { LOCALE_LANGUAGE, LOCALE_COUNTRY, LOCALE_VARIANT, LOCALE_TEXT, LOCALE_EQUALS };

static zx_value locale_part(zx_value locale, int part) {
  return part == LOCALE_LANGUAGE  ? zxv_method0(locale, "getLanguage")
         : part == LOCALE_COUNTRY ? zxv_method0(locale, "getCountry")
                                  : zxv_method0(locale, "getVariant");
}

static int locale_equal(zx_value left, zx_value right) {
  for (int i = 0; i <= LOCALE_VARIANT; i++) {
    if (!zxv_equal(locale_part(left, i), locale_part(right, i))) {
      return 0;
    }
  }
  return 1;
}

/* The parts up to the last given one, with the empty ones between them. */
static zx_value locale_text(zx_value locale) {
  zx_value out = locale_part(locale, LOCALE_LANGUAGE),
           country = locale_part(locale, LOCALE_COUNTRY),
           variant = locale_part(locale, LOCALE_VARIANT), line = zxv_string("_");
  if (zxv_length(country) || zxv_length(variant)) {
    out = zxv_concat(out, zxv_concat(line, country));
  }
  return zxv_length(variant) ? zxv_concat(out, zxv_concat(line, variant)) : out;
}

static zx_value locale_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), other = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == LOCALE_TEXT) {
    return locale_text(self);
  }
  if (op == LOCALE_EQUALS) {
    return zxv_boolean(u_is_object(other) &&
                       u_is_function(u_get(other, "getLanguage")) &&
                       locale_equal(self, other));
  }
  return u_at(u_get(self, "_parts"), op);
}

static zx_value locale_new(zx_value context, zx_value args) {
  zx_value parts = zxv_array(), empty = zxv_string("");
  for (int i = 0; i <= LOCALE_VARIANT; i++) {
    zx_value part = u_at(args, i);
    part = u_is_undefined(part) ? empty : part;
    if (u_is_null(part)) {
      file_fail("NullPointerException", zxv_null(), zxv_null());
    }
    u_push(parts, i == LOCALE_LANGUAGE  ? zxv_method0(part, "toLowerCase")
                  : i == LOCALE_COUNTRY ? zxv_method0(part, "toUpperCase")
                                        : part);
  }
  zx_value self = zxv_record("_parts", parts);

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"getLanguage", "getCountry", "getVariant",
                                        "toString", "equals"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], locale_call, i, 0);
    }
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value locale_make(zx_value language, zx_value country) {
  return locale_new(zxv_null(), zxv_list(language, country));
}

/* The language of the host: the first two parts of a tag such as en-US. */
static zx_value locale_default(zx_value context, zx_value args) {
  zx_value set = u_get(settings, "locale");
  if (!u_is_undefined(set)) {
    return set;
  }
  zx_value tag = zxv_host_locale();
  if (!zxv_length(tag)) {
    tag = zxv_string("en");
  }
  int count = zxv_length(tag), end = 0, next;
  while (end < count && zxv_char_code(tag, end) != '-' &&
         zxv_char_code(tag, end) != '_') {
    end++;
  }
  next = end + 1;
  while (next < count && zxv_char_code(tag, next) != '-' &&
         zxv_char_code(tag, next) != '_' && zxv_char_code(tag, next) != '.') {
    next++;
  }
  int size = next - end - 1;
  return locale_make(zxv_units(tag, 0, end), size == 2 || size == 3
                                                 ? zxv_units(tag, end + 1, size)
                                                 : zxv_string(""));
}

static zx_value locale_set(zx_value context, zx_value args) {
  u_set(settings, "locale", u_at(args, 0));
  return zxv_undefined();
}

static zx_value locale_candidates(zx_value locale) {
  zx_value out = zxv_array(), language = locale_part(locale, LOCALE_LANGUAGE),
           country = locale_part(locale, LOCALE_COUNTRY);
  if (zxv_length(locale_part(locale, LOCALE_VARIANT))) {
    u_push(out, locale);
  }
  if (zxv_length(country)) {
    u_push(out, zxv_length(out) ? locale_make(language, country) : locale);
  }
  if (zxv_length(language)) {
    u_push(out, zxv_length(out) ? locale_make(language, zxv_string("")) : locale);
  }
  u_push(out, u_get(locale_class, "ROOT"));
  return out;
}

enum { BUNDLE_GET, BUNDLE_FORMAT, BUNDLE_LOCALE, BUNDLE_KEYS, BUNDLE_DEBUG };

static zx_value bundle_get(zx_value self, zx_value key) {
  zx_value parent = u_get(self, "_parent"), all = u_get(self, "_properties");
  if (u_is_null(all)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  zx_value text = zxv_method1(all, "get", key);
  if (!u_is_null(text)) {
    return text;
  }
  if (!u_is_null(parent)) {
    return bundle_get(parent, key);
  }
  if (zxv_truth(u_get(settings, "strict"))) {
    file_fail("MissingResourceException",
              zxv_concat(zxv_string("Can't find bundle key "), key), zxv_null());
  }
  return zxv_concat(zxv_string("???"), zxv_concat(key, zxv_string("???")));
}

static zx_value bundle_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           all = u_get(self, "_properties");
  int op = u_int(binding, 1);
  if (op == BUNDLE_GET) {
    return bundle_get(self, first);
  }
  if (op == BUNDLE_LOCALE) {
    return u_get(self, "_locale");
  }
  if (op == BUNDLE_FORMAT) {
    zx_value values = zxv_method1(args, "slice", zxv_number(1)),
             text = bundle_get(self, first);
    /* Java hands its last arguments over in one array. */
    if (zxv_length(values) == 1 && zxv_is_array(u_at(values, 0))) {
      values = u_at(values, 0);
    }
    return zxv_truth(u_get(self, "_simple"))
               ? message_simple(text, values)
               : message_text(u_get(self, "_locale"), message_escape(text), values);
  }
  if (u_is_null(all)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  zx_value names = zxv_method0(zxv_method0(all, "keys"), "toArray"),
           found = zxv_new_set(zxv_undefined());
  for (int i = 0; i < u_num(names, "size"); i++) {
    zx_value name = zxv_method1(names, "get", zxv_number(i));
    if (op == BUNDLE_DEBUG) {
      zxv_method2(all, "put", name, first);
    } else {
      zxv_method1(found, "add", name);
    }
  }
  return op == BUNDLE_DEBUG ? zxv_undefined() : found;
}

static zx_value bundle_new(zx_value context, zx_value args) {
  zx_value self =
      zxv_record("_parent", zxv_null(), "_locale", zxv_null(), "_properties",
                 zxv_null(), "_simple", u_get(settings, "simple"));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"get", "format", "getLocale", "keys", "debug"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], bundle_call, i, 0);
    }
    gdx_identify(methods, BUNDLE_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value bundle_load(zx_value file, zx_value encoding, zx_value locale) {
  zx_value name = zxv_method0(file, "name"), text = locale_text(locale);
  if (zxv_length(text)) {
    name = zxv_concat(name, zxv_concat(zxv_string("_"), text));
  }
  file = zxv_method1(file, "sibling", zxv_concat(name, zxv_string(".properties")));
  if (!zxv_truth(zxv_method0(file, "exists")) ||
      zxv_truth(zxv_method0(file, "isDirectory"))) {
    return zxv_null();
  }
  zx_value self = bundle_new(zxv_null(), zxv_array()),
           all = zxv_call0(zxv_import("./collections.c", "ObjectMap")),
           reader = zxv_method1(file, "reader", encoding);
  zxv_method2(zxv_import("./records.c", "PropertiesUtils"), "load", all, reader);
  zxv_method0(reader, "close");
  u_set(self, "_properties", all);
  u_set(self, "_locale", locale);
  return self;
}

static zx_value bundle_chain(zx_value file, zx_value encoding, zx_value locales, int at,
                             zx_value base) {
  zx_value parent = zxv_null();
  if (at < zxv_length(locales) - 1) {
    parent = bundle_chain(file, encoding, locales, at + 1, base);
  } else if (!u_is_null(base)) {
    return base;
  }
  zx_value self = bundle_load(file, encoding, u_at(locales, at));
  if (u_is_null(self)) {
    return parent;
  }
  u_set(self, "_parent", parent);
  return self;
}

static zx_value bundle_create(zx_value context, zx_value args) {
  zx_value file = u_at(args, 0), locale = u_at(args, 1), encoding = u_at(args, 2);
  if (zxv_is_string(locale)) {
    encoding = locale;
    locale = zxv_undefined();
  }
  locale = u_is_undefined(locale) ? locale_default(zxv_null(), zxv_array()) : locale;
  encoding = u_is_undefined(encoding) ? zxv_string("UTF-8") : encoding;
  if (file_absent(file) || u_is_null(locale) || u_is_null(encoding)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  zx_value target = locale, base = zxv_null(), root = u_get(locale_class, "ROOT");
  while (!u_is_null(target)) {
    zx_value locales = locale_candidates(target),
             found = bundle_chain(file, encoding, locales, 0, base);
    if (!u_is_null(found)) {
      zx_value given = u_get(found, "_locale");
      if (!locale_equal(given, root) || locale_equal(given, locale) ||
          zxv_length(locales) == 1) {
        return found;
      }
      base = found;
    }
    zx_value other = locale_default(zxv_null(), zxv_array());
    target = locale_equal(target, other) ? zxv_null() : other;
  }
  if (u_is_null(base)) {
    zx_value message = zxv_concat(zxv_string("Can't find bundle for base file handle "),
                                  zxv_method0(file, "path"));
    message = zxv_concat(message, zxv_string(", locale "));
    file_fail("MissingResourceException", zxv_concat(message, locale_text(locale)),
              zxv_null());
  }
  return base;
}

static zx_value bundle_setting(zx_value key, zx_value args) {
  if (gdx_count(args)) {
    zxv_set(settings, key, zxv_boolean(zxv_truth(u_at(args, 0))));
    return zxv_undefined();
  }
  return zxv_get(settings, key);
}

static void zx_module_init(void) {
  zxv_type_source(
      "import type { FileHandle } from \"./files.c\";\n"
      "/** A language, and maybe a country and a variant of it. */\n"
      "export interface Locale { getLanguage(): string; getCountry(): string; "
      "getVariant(): string; toString(): string; equals(other: unknown): boolean; }\n"
      "export declare const Locale: { new(language: string, country?: string, "
      "variant?: string): Locale; readonly ROOT: Locale; getDefault(): Locale; "
      "setDefault(locale: Locale): void; };\n"
      "/** Texts by key, for one language. */\n"
      "export interface I18NBundle { get(key: string): string; format(key: string, "
      "...values: any[]): string; getLocale(): Locale; keys(): Set<string>; "
      "debug(text: string): void; }\n"
      "export declare const I18NBundle: { new(): I18NBundle; createBundle(file: "
      "FileHandle, locale?: Locale | string, encoding?: string): I18NBundle; "
      "getSimpleFormatter(): boolean; setSimpleFormatter(simple: boolean): void; "
      "getExceptionOnMissingKey(): boolean; setExceptionOnMissingKey(strict: "
      "boolean): void; };\n");
  settings = zxv_record("simple", zxv_boolean(0), "strict", zxv_boolean(1));
  locale_class = zxv_bind(locale_new, zxv_null());
  u_set(locale_class, "ROOT", locale_new(zxv_null(), zxv_array()));
  u_set(locale_class, "getDefault", zxv_bind(locale_default, zxv_null()));
  u_set(locale_class, "setDefault", zxv_bind(locale_set, zxv_null()));
  zxv_export("Locale", locale_class);
  zx_value type = gdx_register(zxv_bind(bundle_new, zxv_null()), BUNDLE_NAME,
                               GDX_DEFAULT_CTOR, NULL);
  zx_value simple = zxv_bind(bundle_setting, zxv_string("simple")),
           strict = zxv_bind(bundle_setting, zxv_string("strict"));
  u_set(type, "createBundle", zxv_bind(bundle_create, zxv_null()));
  u_set(type, "getSimpleFormatter", simple);
  u_set(type, "setSimpleFormatter", simple);
  u_set(type, "getExceptionOnMissingKey", strict);
  u_set(type, "setExceptionOnMissingKey", strict);
  zxv_export("I18NBundle", type);
}
