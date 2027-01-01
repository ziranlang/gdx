#ifndef GDX_SKIN_FILE_H
#define GDX_SKIN_FILE_H

/* Reads the skin files of Scene2D, from Skin.java of libGDX 1.14.2 (Apache-2.0). */
#define SKIN_BITMAP "com.badlogic.gdx.graphics.g2d.BitmapFont"

static void skin_file_error(zx_value message, zx_value cause) {
  zxv_throw(zxv_record("name", zxv_string("SerializationException"), "message", message,
                       "cause", cause));
}

static zx_value skin_tag_class(const char *name) {
  return u_get(zxv_get(gdx_class_table(), zxv_string(name)), "class");
}

static int skin_error_is(zx_value error, const char *name) {
  zx_value kind = u_is_object(error) ? u_get(error, "name") : zxv_null();
  return zxv_is_string(kind) && u_is(kind, name);
}

/* A text in place of an object is the name of a resource of this skin. */
static zx_value skin_file_lookup(zx_value self, zx_value args) {
  return zxv_method2(self, "get", u_at(args, 0), u_at(args, 1));
}

static zx_value skin_file_unknown(zx_value self, zx_value args) {
  return zxv_boolean(u_is(u_get(u_at(args, 1), "name"), "parent"));
}

static zx_value skin_get_body(zx_value list, zx_value args) {
  return zxv_method2(u_at(list, 0), "get", u_at(list, 1), u_at(list, 2));
}

/* The class that a class extends, or undefined. */
static zx_value skin_file_base(zx_value info) {
  zx_value token = u_get(info, "program"), parent = u_get(info, "parent");
  if (gdx_from_program(token) && zxv_is_string(u_get(token, "parent"))) {
    token = zxv_method0(token, "getSuperclass");
    return u_is_null(token) ? zxv_undefined() : gdx_known_class(token);
  }
  return zxv_is_string(parent) ? zxv_get(gdx_class_table(), parent) : zxv_undefined();
}

/* Fields start with the values of the parent, which may be of a class that this one
 * extends. */
static void skin_file_parent(zx_value self, zx_value json, zx_value object,
                             zx_value map) {
  zx_value name = zxv_method3(json, "readValue", zxv_string("parent"),
                              zxv_string("String"), map),
           info = zxv_get(gdx_class_table(), gdx_class_name(object));
  while (!u_is_undefined(info)) {
    zx_value found = zxv_protect(
        zxv_bind(skin_get_body, zxv_list(self, name, u_get(info, "class"))));
    if (zxv_truth(u_at(found, 0))) {
      zxv_method2(json, "copyFields", u_at(found, 1), object);
      return;
    }
    if (!skin_error_is(u_at(found, 1), "GdxRuntimeException")) {
      zxv_throw(u_at(found, 1));
    }
    info = skin_file_base(info);
  }
  zx_value text =
      zxv_concat(zxv_string("Unable to find parent resource with name: "), name);
  text = zxv_concat(text, zxv_string("\nSerialization trace:\n"));
  zx_value error =
      zxv_record("name", zxv_string("SerializationException"), "message",
                 zxv_concat(text, zxv_method0(u_get(map, "child"), "trace")));
  u_set(error, "_traced", zxv_boolean(1));
  zxv_throw(error);
}

static zx_value skin_file_fields(zx_value context, zx_value args) {
  zx_value map = u_at(args, 1);
  if (zxv_truth(zxv_method1(map, "has", zxv_string("parent")))) {
    skin_file_parent(u_at(context, 0), u_at(context, 1), u_at(args, 0), map);
  }
  return zxv_call(u_at(context, 2), args);
}

static zx_value skin_add_body(zx_value list, zx_value args) {
  return zxv_method3(u_at(list, 0), "add", u_at(list, 1), u_at(list, 2), u_at(list, 3));
}

static int skin_is_drawable(zx_value type) {
  zx_value info = gdx_class_info(type), wanted = zxv_string(SKIN_DRAWABLE);
  zx_value sample = u_is_undefined(info) ? zxv_null() : u_get(info, "name");
  return !u_is_null(sample) &&
         (zxv_equal(sample, wanted) ||
          zxv_truth(zxv_method2(zxv_import("./contracts.c", "ClassReflection"),
                                "isAssignableFrom", skin_tag_class(SKIN_DRAWABLE),
                                type)));
}

static zx_value skin_file_groups(zx_value self, zx_value args) {
  zx_value json = u_at(args, 0), group = u_get(u_at(args, 1), "child"),
           drawable = skin_tag_class(SKIN_DRAWABLE);
  for (; !u_is_null(group); group = u_get(group, "next")) {
    zx_value type = zxv_method1(json, "_named_class", u_get(group, "name")),
             item = u_get(group, "child"), info = gdx_class_info(type);
    int tinted = !u_is_undefined(info) &&
                 u_is(u_get(info, "name"), SKIN_CLASS ".TintedDrawable");
    zx_value held = tinted ? drawable : type;
    for (; !u_is_null(item); item = u_get(item, "next")) {
      zx_value name = u_get(item, "name"),
               object = zxv_method2(json, "readValue", type, item);
      if (u_is_null(object)) {
        continue;
      }
      zx_value done =
          zxv_protect(zxv_bind(skin_add_body, zxv_list(self, name, object, held)));
      if (!zxv_truth(u_at(done, 0))) {
        zx_value text = zxv_concat(zxv_string("Error reading "), gdx_info_simple(info));
        skin_file_error(zxv_concat(zxv_concat(text, zxv_string(": ")), name),
                        u_at(done, 1));
      }
      if (!tinted && skin_is_drawable(type)) {
        zxv_method3(self, "add", name, object, drawable);
      }
    }
  }
  return self;
}

static zx_value skin_file_color(zx_value self, zx_value args) {
  static const char *names[] = {"r", "g", "b", "a"};
  zx_value json = u_at(args, 0), data = u_at(args, 1), parts = zxv_array(),
           type = zxv_import("./color.c", "Color"),
           hex = zxv_truth(zxv_method0(data, "isObject"))
                     ? zxv_method1(data, "get", zxv_string("hex"))
                     : zxv_null();
  if (!u_is_null(hex)) {
    return zxv_method1(type, "valueOf",
                       zxv_method2(json, "readValue", zxv_string("String"), hex));
  }
  for (int i = 0; i < 4; i++) {
    u_push(parts,
           gdx_unbox(gdx_invoke(json, "readValue",
                                zxv_list(zxv_string(names[i]), zxv_string("float"),
                                         zxv_number(i == 3), data))));
  }
  return zxv_construct(type, parts, type);
}

static zx_value skin_file_tint(zx_value self, zx_value args) {
  zx_value json = u_at(args, 0), data = u_at(args, 1),
           name = zxv_method3(json, "readValue", zxv_string("name"),
                              zxv_string("String"), data),
           color = zxv_method3(json, "readValue", zxv_string("color"),
                               zxv_import("./color.c", "Color"), data);
  if (u_is_null(color)) {
    skin_file_error(zxv_concat(zxv_string("TintedDrawable missing color: "),
                               zxv_method0(data, "toString")),
                    zxv_null());
  }
  zx_value drawable = zxv_method2(self, "newDrawable", name, color);
  if (u_is_function(u_get(drawable, "setName"))) {
    zx_value text = zxv_concat(u_get(data, "name"), zxv_string(" ("));
    text = zxv_concat(zxv_concat(text, name), zxv_string(", "));
    text = zxv_concat(text, zxv_method0(color, "toString"));
    zxv_method1(drawable, "setName", zxv_concat(text, zxv_string(")")));
  }
  return drawable;
}

static zx_value skin_font_make(zx_value list, zx_value args) {
  zx_value self = u_at(list, 0), file = u_at(list, 1), flip = u_at(list, 2),
           type = zxv_import("./records.c", "BitmapFont"), given = zxv_list(file),
           name = zxv_method0(file, "nameWithoutExtension"),
           regions = zxv_method1(self, "getRegions", name), font;
  if (!u_is_null(regions)) {
    zx_value data = zxv_import("./records.c", "BitmapFontData");
    font = zxv_construct(type,
                         zxv_list(zxv_construct(data, zxv_list(file, flip), data),
                                  regions, zxv_boolean(1)),
                         type);
  } else {
    zx_value picture = skin_lookup(self, name, zxv_string(SKIN_REGION), 0);
    if (u_is_null(picture)) {
      picture = zxv_method1(zxv_method0(file, "parent"), "child",
                            zxv_concat(name, zxv_string(".png")));
      if (!zxv_truth(zxv_method0(picture, "exists"))) {
        picture = zxv_null();
      }
    }
    if (!u_is_null(picture)) {
      u_push(given, picture);
    }
    u_push(given, flip);
    font = zxv_construct(type, given, type);
  }
  zx_value data = zxv_method0(font, "getData");
  double size = zxv_as_number(u_at(list, 5));
  u_set(data, "markupEnabled", u_at(list, 3));
  zxv_method1(font, "setUseIntegerPositions", u_at(list, 4));
  /* The size is the height that capital letters should have. */
  if (size != -1) {
    float tall = zxv_as_number(zxv_method0(font, "getCapHeight"));
    zxv_method1(data, "setScale", zxv_number((float)((float)size / tall)));
  }
  return font;
}

static zx_value skin_file_font(zx_value context, zx_value args) {
  static const char *names[] = {"flip", "markupEnabled", "useIntegerPositions"};
  zx_value self = u_at(context, 0), json = u_at(args, 0), data = u_at(args, 1),
           path = zxv_method3(json, "readValue", zxv_string("file"),
                              zxv_string("String"), data),
           size = gdx_invoke(json, "readValue",
                             zxv_list(zxv_string("scaledSize"), zxv_string("float"),
                                      zxv_number(-1), data)),
           file = zxv_method1(zxv_method0(u_at(context, 1), "parent"), "child", path),
           given = zxv_list(self, file);
  if (!zxv_truth(zxv_method0(file, "exists"))) {
    file = zxv_method1(u_get(zxv_import("./services.c", "services"), "files"),
                       "internal", path);
    zxv_set(given, zxv_number(1), file);
  }
  if (!zxv_truth(zxv_method0(file, "exists"))) {
    skin_file_error(
        zxv_concat(zxv_string("Font file not found: "), zxv_method0(file, "toString")),
        zxv_null());
  }
  for (int i = 0; i < 3; i++) {
    u_push(given, gdx_invoke(json, "readValue",
                             zxv_list(zxv_string(names[i]), zxv_string("Boolean"),
                                      zxv_boolean(i == 2), data)));
  }
  u_push(given, gdx_unbox(size));
  zx_value done = zxv_protect(zxv_bind(skin_font_make, given));
  if (!zxv_truth(u_at(done, 0))) {
    skin_file_error(zxv_concat(zxv_string("Error loading bitmap font: "),
                               zxv_method0(file, "toString")),
                    u_at(done, 1));
  }
  return u_at(done, 1);
}

static void skin_file_serializer(zx_value json, zx_value type, zx_value read) {
  zx_value reader = zxv_call0(zxv_import("./json.c", "ReadOnlySerializer"));
  u_set(reader, "read", read);
  zxv_method2(json, "setSerializer", type, reader);
}

static zx_value skin_file_json(zx_value self, zx_value file) {
  zx_value json = zxv_call0(zxv_import("./json.c", "Json")),
           tags = zxv_method0(self, "getJsonClassTags"),
           names = zxv_method0(zxv_method0(tags, "keys"), "toArray");
  u_set(json, "_lookup", zxv_bind(skin_file_lookup, self));
  u_set(json, "ignoreUnknownField", zxv_bind(skin_file_unknown, self));
  u_set(json, "readFields",
        zxv_bind(skin_file_fields, zxv_list(self, json, u_get(json, "readFields"))));
  zxv_method1(json, "setTypeName", zxv_null());
  zxv_method1(json, "setUsePrototypes", zxv_boolean(0));
  skin_file_serializer(json, skin_tag_class(SKIN_CLASS),
                       zxv_bind(skin_file_groups, self));
  skin_file_serializer(json, skin_tag_class(SKIN_BITMAP),
                       zxv_bind(skin_file_font, zxv_list(self, file)));
  skin_file_serializer(json, skin_tag_class(SKIN_COLOR),
                       zxv_bind(skin_file_color, self));
  skin_file_serializer(json, skin_tag_class(SKIN_CLASS ".TintedDrawable"),
                       zxv_bind(skin_file_tint, self));
  for (int i = 0; i < u_num(names, "size"); i++) {
    zx_value name = zxv_method1(names, "get", zxv_number(i));
    zxv_method2(json, "addClassTag", name, zxv_method1(tags, "get", name));
  }
  return json;
}

static zx_value skin_file_loader(zx_value unused, zx_value args) {
  return skin_file_json(hook_self(args), u_at(args, 1));
}

static zx_value skin_file_body(zx_value list, zx_value args) {
  zx_value self = u_at(list, 0), file = u_at(list, 1),
           json = hook_call(self, skin_hooks, 0, zxv_list(file));
  return zxv_method2(json, "fromJson", skin_tag_class(SKIN_CLASS), file);
}

static zx_value skin_file_load(zx_value self, zx_value args) {
  zx_value file = u_at(args, 0),
           done = zxv_protect(zxv_bind(skin_file_body, zxv_list(self, file)));
  if (!zxv_truth(u_at(done, 0))) {
    if (!skin_error_is(u_at(done, 1), "SerializationException")) {
      zxv_throw(u_at(done, 1));
    }
    skin_file_error(
        zxv_concat(zxv_string("Error reading file: "), zxv_method0(file, "toString")),
        u_at(done, 1));
  }
  return zxv_undefined();
}

/* The regions of an atlas that is beside the file belong to the skin. */
static zx_value skin_file_atlas(zx_value file) {
  zx_value name = zxv_concat(zxv_method0(file, "nameWithoutExtension"),
                             zxv_string(".atlas")),
           atlas = zxv_method1(file, "sibling", name);
  return zxv_truth(zxv_method0(atlas, "exists"))
             ? zxv_call1(zxv_import("./contracts.c", "TextureAtlas"), atlas)
             : zxv_undefined();
}
#endif
