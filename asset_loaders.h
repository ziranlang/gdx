#ifndef GDX_ASSET_LOADERS_H
#define GDX_ASSET_LOADERS_H
#include "asset_manager.h"

/* The loaders of com.badlogic.gdx.assets.loaders from libGDX 1.14.2 (Apache-2.0). An
 * app makes a loader of its own by giving a plain one its methods. */
#define KIND_TEXTURE "com.badlogic.gdx.graphics.Texture"
#define KIND_ATLAS "com.badlogic.gdx.graphics.g2d.TextureAtlas"

typedef enum {
  LOAD_ANY,
  LOAD_SYNC,
  LOAD_ASYNC,
  LOAD_TEXTURE,
  LOAD_PIXMAP,
  LOAD_CUBEMAP,
  LOAD_FONT,
  LOAD_SHADER,
  LOAD_SKIN,
  LOAD_SOUND,
  LOAD_MUSIC,
  LOAD_BUNDLE,
  LOAD_ATLAS,
  LOAD_EFFECT,
  LOAD_POLYGON
} AssetLoaderKind;

enum { ASK_RESOLVE, ASK_NEEDS, ASK_ASYNC, ASK_SYNC, ASK_UNLOAD, ASK_LOAD };

static const char *loader_methods[] = {"resolve",  "getDependencies", "loadAsync",
                                       "loadSync", "unloadAsync",     "load"};

/* A field of the parameters that an app may leave out. */
static zx_value load_option(zx_value params, const char *name) {
  zx_value value = file_absent(params) ? zxv_null() : u_get(params, name);
  return u_is_undefined(value) ? zxv_null() : value;
}

static zx_value load_resolve(zx_value self, zx_value name) {
  zx_value resolver = u_get(self, "_resolver");
  if (file_absent(resolver)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  return u_is_function(resolver) ? zxv_call1(resolver, name)
                                 : gdx_invoke(resolver, "resolve", zxv_list(name));
}

static void load_look(zx_value texture, zx_value params) {
  if (!file_absent(params)) {
    zxv_method2(texture, "setFilter", u_get(params, "minFilter"),
                u_get(params, "magFilter"));
    zxv_method2(texture, "setWrap", u_get(params, "wrapU"), u_get(params, "wrapV"));
  }
}

/* The texture parameters that a font, an atlas or a polygon passes on. */
static zx_value load_texture_params(zx_value from, const char *mips) {
  zx_value params = zxv_call0(zxv_import("./records.c", "TextureParameter"));
  if (!file_absent(from)) {
    u_set(params, "genMipMaps", u_get(from, mips));
    u_set(params, "minFilter", u_get(from, "minFilter"));
    u_set(params, "magFilter", u_get(from, "magFilter"));
  }
  return params;
}

static void load_image_data(zx_value self, zx_value name, zx_value file,
                            zx_value params, int cube) {
  zx_value data = load_option(params, cube ? "cubemapData" : "textureData");
  u_set(self, "_target", load_option(params, cube ? "cubemap" : "texture"));
  if (u_is_null(data) && !cube) {
    zx_value mips = load_option(params, "genMipMaps"),
             source = u_get(zxv_import("./pixmaps.c", "TextureData"), "Factory");
    data = zxv_method3(source, "loadFromFile", file, load_option(params, "format"),
                       zxv_boolean(zxv_truth(mips)));
  } else if (u_is_null(data)) {
    if (zxv_truth(zxv_method1(name, "includes", zxv_string(".ktx"))) ||
        zxv_truth(zxv_method1(name, "includes", zxv_string(".zktx")))) {
      data =
          zxv_call2(zxv_import("./pixmaps.c", "KTXTextureData"), file, zxv_boolean(0));
      u_set(self, "_data", data);
    }
    data = u_get(self, "_data");
    if (u_is_null(data)) {
      file_fail("NullPointerException", zxv_null(), zxv_null());
    }
  }
  u_set(self, "_data", data);
  if (!zxv_truth(gdx_invoke(data, "isPrepared", zxv_array()))) {
    gdx_invoke(data, "prepare", zxv_array());
  }
}

static zx_value load_image(zx_value self, zx_value params, int cube) {
  zx_value texture = u_get(self, "_target"), data = u_get(self, "_data");
  if (!u_is_null(texture)) {
    zxv_method1(texture, "load", data);
  } else if (cube) {
    texture = zxv_call1(zxv_import("./textures.c", "Cubemap"), data);
  } else {
    texture = zxv_call1(zxv_import("./game.c", "Texture"), data);
  }
  load_look(texture, params);
  return texture;
}

static zx_value load_font_needs(zx_value self, zx_value file, zx_value params) {
  zx_value needs = asset_list(), data = load_option(params, "bitmapFontData"),
           atlas = load_option(params, "atlasName");
  if (!u_is_null(data)) {
    u_set(self, "_data", data);
    return needs;
  }
  data = zxv_call2(zxv_import("./records.c", "BitmapFontData"), file,
                   zxv_boolean(zxv_truth(load_option(params, "flip"))));
  u_set(self, "_data", data);
  if (!u_is_null(atlas)) {
    zxv_method1(needs, "add", asset_describe(atlas, KIND_ATLAS, zxv_null()));
    return needs;
  }
  zx_value paths = u_get(data, "imagePaths");
  for (int i = 0; i < zxv_length(paths); i++) {
    zxv_method1(needs, "add",
                asset_describe(gdx_invoke(self, "resolve", zxv_list(u_at(paths, i))),
                               KIND_TEXTURE,
                               load_texture_params(params, "genMipMaps")));
  }
  return needs;
}

static zx_value load_font(zx_value self, zx_value manager, zx_value file,
                          zx_value params) {
  zx_value type = zxv_import("./records.c", "BitmapFont"), data = u_get(self, "_data"),
           atlas = load_option(params, "atlasName"), paths = u_get(data, "imagePaths");
  if (!u_is_null(atlas)) {
    zx_value name = zxv_method0(zxv_method1(file, "sibling", u_at(paths, 0)),
                                "nameWithoutExtension"),
             region =
                 zxv_method1(manager_get(manager, zxv_list(atlas)), "findRegion", name);
    if (u_is_null(region)) {
      asset_fail("Could not find font region ",
                 zxv_concat(name, zxv_concat(zxv_string(" in atlas "), atlas)), "");
    }
    return zxv_call2(type, file, region);
  }
  zx_value regions = asset_list(), wrap = zxv_import("./contracts.c", "TextureRegion");
  for (int i = 0; i < zxv_length(paths); i++) {
    zxv_method1(regions, "add",
                zxv_call1(wrap, manager_get(manager, zxv_list(u_at(paths, i)))));
  }
  return zxv_call3(type, data, regions, zxv_boolean(1));
}

static zx_value load_swap(zx_value name, zx_value from, zx_value to) {
  int keep = zxv_length(name) - zxv_length(from);
  return zxv_truth(zxv_method1(name, "endsWith", from))
             ? zxv_concat(zxv_units(name, 0, keep), to)
             : zxv_null();
}

static zx_value load_shader(zx_value self, zx_value manager, zx_value name,
                            zx_value file, zx_value params) {
  zx_value ends = u_get(self, "_ends"), vertex = load_option(params, "vertexFile"),
           fragment = load_option(params, "fragmentFile");
  if (u_is_null(vertex)) {
    vertex = load_swap(name, u_at(ends, 1), u_at(ends, 0));
  }
  if (u_is_null(fragment)) {
    fragment = load_swap(name, u_at(ends, 0), u_at(ends, 1));
  }
  zx_value first =
      u_is_null(vertex) ? file : gdx_invoke(self, "resolve", zxv_list(vertex));
  zx_value second =
      u_is_null(fragment) ? file : gdx_invoke(self, "resolve", zxv_list(fragment));
  zx_value source = zxv_method0(first, "readString"),
           other = zxv_truth(zxv_method1(first, "equals", second))
                       ? source
                       : zxv_method0(second, "readString");
  zx_value before = load_option(params, "prependVertexCode"),
           between = load_option(params, "prependFragmentCode");
  source = u_is_null(before) ? source : zxv_concat(before, source);
  other = u_is_null(between) ? other : zxv_concat(between, other);
  zx_value shader =
      zxv_call2(zxv_import("./contracts.c", "ShaderProgram"), source, other);
  if ((file_absent(params) || zxv_truth(u_get(params, "logOnCompileFailure"))) &&
      !zxv_truth(zxv_method0(shader, "isCompiled"))) {
    zx_value text = zxv_concat(zxv_string("ShaderProgram "),
                               zxv_concat(name, zxv_string(" failed to compile:\n")));
    gdx_invoke(zxv_method0(manager, "getLogger"), "error",
               zxv_list(zxv_concat(text, zxv_method0(shader, "getLog"))));
  }
  return shader;
}

static zx_value load_skin_atlas(zx_value file, zx_value params) {
  zx_value path = load_option(params, "textureAtlasPath");
  return u_is_null(path) ? zxv_concat(zxv_method0(file, "pathWithoutExtension"),
                                      zxv_string(".atlas"))
                         : path;
}

static zx_value load_skin(zx_value self, zx_value manager, zx_value file,
                          zx_value params) {
  zx_value atlas = manager_get(manager, zxv_list(load_skin_atlas(file, params))),
           skin = zxv_call1(zxv_import("./scene.c", "Skin"), atlas),
           extra = load_option(params, "resources");
  if (!u_is_null(extra)) {
    zx_value names = zxv_method0(zxv_method0(extra, "keys"), "toArray");
    for (int i = 0; i < u_num(names, "size"); i++) {
      zx_value name = zxv_method1(names, "get", zxv_number(i));
      zxv_method2(skin, "add", name, zxv_method1(extra, "get", name));
    }
  }
  gdx_invoke(skin, "load", zxv_list(file));
  return skin;
}

static zx_value load_sound(zx_value file, int music) {
  zx_value audio = u_get(zxv_import("./services.c", "services"), "audio");
  if (file_absent(audio)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  return gdx_invoke(audio, music ? "newMusic" : "newSound", zxv_list(file));
}

static zx_value load_atlas_needs(zx_value self, zx_value file, zx_value params) {
  zx_value data = zxv_call3(zxv_import("./contracts.c", "TextureAtlasData"), file,
                            zxv_method0(file, "parent"),
                            zxv_boolean(zxv_truth(load_option(params, "flip")))),
           pages = zxv_method0(data, "getPages"), needs = asset_list();
  u_set(self, "_data", data);
  for (int i = 0; i < u_num(pages, "size"); i++) {
    zx_value page = zxv_method1(pages, "get", zxv_number(i)),
             look = load_texture_params(page, "useMipMaps");
    u_set(look, "format", u_get(page, "format"));
    zxv_method1(needs, "add",
                asset_describe(u_get(page, "textureFile"), KIND_TEXTURE, look));
  }
  return needs;
}

static zx_value load_atlas(zx_value self, zx_value manager) {
  zx_value data = u_get(self, "_data"), pages = zxv_method0(data, "getPages");
  for (int i = 0; i < u_num(pages, "size"); i++) {
    zx_value page = zxv_method1(pages, "get", zxv_number(i));
    u_set(page, "texture",
          manager_get(manager,
                      zxv_list(zxv_method0(u_get(page, "textureFile"), "path"))));
  }
  return zxv_call1(zxv_import("./contracts.c", "TextureAtlas"), data);
}

static zx_value load_effect(zx_value manager, zx_value file, zx_value params) {
  zx_value effect = zxv_call0(zxv_import("./records.c", "ParticleEffect")),
           atlas = load_option(params, "atlasFile"),
           images = load_option(params, "imagesDir");
  if (!u_is_null(atlas)) {
    zxv_method3(effect, "load", file, manager_get(manager, zxv_list(atlas)),
                load_option(params, "atlasPrefix"));
  } else {
    zxv_method2(effect, "load", file,
                u_is_null(images) ? zxv_method0(file, "parent") : images);
  }
  return effect;
}

/* A shape file names its image in a line of its own, or shares its name with it. */
static zx_value load_polygon_needs(zx_value file, zx_value params) {
  if (file_absent(params)) {
    params = zxv_call0(zxv_import("./records.c", "PolygonRegionParameters"));
  }
  zx_value image = zxv_null(), prefix = u_get(params, "texturePrefix"), line,
           reader = zxv_method1(file, "reader", u_get(params, "readerBuffer")),
           ends = u_get(params, "textureExtensions");
  while (u_is_null(image) && !u_is_null(line = zxv_method0(reader, "readLine"))) {
    if (zxv_truth(zxv_method1(line, "startsWith", prefix))) {
      image = zxv_method1(line, "slice", zxv_number(zxv_length(prefix)));
    }
  }
  zxv_method0(reader, "close");
  if (u_is_null(image) && !file_absent(ends)) {
    zx_value name =
        zxv_concat(zxv_method0(file, "nameWithoutExtension"), zxv_string("."));
    for (int i = 0; i < zxv_length(ends); i++) {
      zx_value other = zxv_method1(file, "sibling", zxv_concat(name, u_at(ends, i)));
      if (zxv_truth(zxv_method0(other, "exists"))) {
        image = zxv_method0(other, "name");
      }
    }
  }
  if (u_is_null(image)) {
    return image;
  }
  zx_value needs = asset_list();
  zxv_method1(
      needs, "add",
      asset_describe(zxv_method1(file, "sibling", image), KIND_TEXTURE, zxv_null()));
  return needs;
}

static zx_value load_polygon(zx_value region, zx_value file) {
  zx_value reader = zxv_method1(file, "reader", zxv_number(256)), line,
           points = zxv_null();
  while (u_is_null(points) && !u_is_null(line = zxv_method0(reader, "readLine"))) {
    if (zxv_length(line) && zxv_char_code(line, 0) == 's') {
      points = zxv_method1(message_trim(zxv_units(line, 1, zxv_length(line) - 1)),
                           "split", zxv_string(","));
    }
  }
  zxv_method0(reader, "close");
  if (u_is_null(points)) {
    asset_fail("Polygon shape not found: ", zxv_method0(file, "path"), "");
  }
  for (int i = 0; i < zxv_length(points); i++) {
    zx_value text = u_at(points, i);
    double value;
    if (!gdx_parse_real(text, 0, zxv_length(text), 1, &value)) {
      file_fail("NumberFormatException",
                zxv_concat(zxv_string("For input string: \""),
                           zxv_concat(text, zxv_string("\""))),
                zxv_null());
    }
    zxv_set(points, zxv_number(i), zxv_number((float)value));
  }
  zx_value triangles =
      zxv_method1(zxv_call0(zxv_import("./geometry.c", "EarClippingTriangulator")),
                  "computeTriangles", points);
  return zxv_call3(zxv_import("./contracts.c", "PolygonRegion"), region, points,
                   zxv_method0(triangles, "toArray"));
}

static zx_value load_bundle(zx_value file, zx_value params) {
  zx_value locale = load_option(params, "locale"),
           encoding = load_option(params, "encoding");
  return zxv_method3(zxv_import("./i18n.c", "I18NBundle"), "createBundle", file,
                     u_is_null(locale) ? zxv_undefined() : locale,
                     u_is_null(encoding) ? zxv_undefined() : encoding);
}

static zx_value load_needs(zx_value self, int kind, zx_value file, zx_value params) {
  if (kind == LOAD_FONT) {
    return load_font_needs(self, file, params);
  }
  if (kind == LOAD_ATLAS) {
    return load_atlas_needs(self, file, params);
  }
  if (kind == LOAD_POLYGON) {
    return load_polygon_needs(file, params);
  }
  zx_value atlas = kind == LOAD_SKIN     ? load_skin_atlas(file, params)
                   : kind == LOAD_EFFECT ? load_option(params, "atlasFile")
                                         : zxv_null();
  if (u_is_null(atlas)) {
    return atlas;
  }
  zx_value needs = asset_list();
  zxv_method1(needs, "add", asset_describe(atlas, KIND_ATLAS, zxv_null()));
  return needs;
}

/* What the loaders of images, sounds and texts read before the last step. */
static void load_early(zx_value self, int kind, zx_value name, zx_value file,
                       zx_value params) {
  if (kind == LOAD_TEXTURE || kind == LOAD_CUBEMAP) {
    load_image_data(self, name, file, params, kind == LOAD_CUBEMAP);
  } else if (kind == LOAD_PIXMAP) {
    u_set(self, "_data", zxv_null());
    u_set(self, "_data", zxv_call1(zxv_import("./pixmaps.c", "Pixmap"), file));
  } else if (kind == LOAD_SOUND || kind == LOAD_MUSIC) {
    u_set(self, "_data", load_sound(file, kind == LOAD_MUSIC));
  } else if (kind == LOAD_BUNDLE) {
    u_set(self, "_data", zxv_null());
    u_set(self, "_data", load_bundle(file, params));
  }
}

static zx_value load_last(zx_value self, int kind, zx_value manager, zx_value name,
                          zx_value file, zx_value params) {
  zx_value held;
  switch (kind) {
  case LOAD_TEXTURE:
  case LOAD_CUBEMAP:
    return load_image(self, params, kind == LOAD_CUBEMAP);
  case LOAD_FONT:
    return load_font(self, manager, file, params);
  case LOAD_SHADER:
    return load_shader(self, manager, name, file, params);
  case LOAD_SKIN:
    return load_skin(self, manager, file, params);
  case LOAD_ATLAS:
    held = load_atlas(self, manager);
    u_set(self, "_data", zxv_null());
    return held;
  case LOAD_EFFECT:
    return load_effect(manager, file, params);
  case LOAD_POLYGON:
    return zxv_undefined();
  }
  held = u_get(self, "_data");
  u_set(self, "_data", zxv_null());
  return held;
}

static zx_value loader_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1),
           third = u_at(args, 2);
  int op = u_int(binding, 1), kind = u_int(binding, 2);
  if (op == ASK_RESOLVE) {
    return load_resolve(self, first);
  }
  if (op == ASK_UNLOAD) {
    return zxv_undefined();
  }
  if (kind <= LOAD_ASYNC) {
    file_fail("AbstractMethodError", zxv_string(loader_methods[op]), zxv_null());
  }
  if (op == ASK_NEEDS) {
    return load_needs(self, kind, second, third);
  }
  if (kind == LOAD_POLYGON) {
    zx_value region = first, file = second;
    if (zxv_is_string(second)) {
      zx_value needs = zxv_method1(first, "getDependencies", second);
      if (u_is_null(needs)) {
        file_fail("NullPointerException", zxv_null(), zxv_null());
      }
      zx_value name = zxv_method1(needs, "get", zxv_number(0));
      region = zxv_call1(zxv_import("./contracts.c", "TextureRegion"),
                         manager_get(first, zxv_list(name)));
      file = third;
    }
    return load_polygon(region, file);
  }
  if (op == ASK_ASYNC) {
    load_early(self, kind, second, third, u_at(args, 3));
    return zxv_undefined();
  }
  return load_last(self, kind, first, second, third, u_at(args, 3));
}

typedef struct {
  const char *name, *type;
} AssetLoaderType;

static const AssetLoaderType loader_types[] = {
    [LOAD_ANY] = {ASSET_LOADERS "AssetLoader", NULL},
    [LOAD_SYNC] = {ASSET_LOADERS "SynchronousAssetLoader", NULL},
    [LOAD_ASYNC] = {ASSET_LOADERS "AsynchronousAssetLoader", NULL},
    [LOAD_TEXTURE] = {ASSET_LOADERS "TextureLoader", KIND_TEXTURE},
    [LOAD_PIXMAP] = {ASSET_LOADERS "PixmapLoader", "com.badlogic.gdx.graphics.Pixmap"},
    [LOAD_CUBEMAP] = {ASSET_LOADERS "CubemapLoader",
                      "com.badlogic.gdx.graphics.Cubemap"},
    [LOAD_FONT] = {ASSET_LOADERS "BitmapFontLoader",
                   "com.badlogic.gdx.graphics.g2d.BitmapFont"},
    [LOAD_SHADER] = {ASSET_LOADERS "ShaderProgramLoader",
                     "com.badlogic.gdx.graphics.glutils.ShaderProgram"},
    [LOAD_SKIN] = {ASSET_LOADERS "SkinLoader",
                   "com.badlogic.gdx.scenes.scene2d.ui.Skin"},
    [LOAD_SOUND] = {ASSET_LOADERS "SoundLoader", "com.badlogic.gdx.audio.Sound"},
    [LOAD_MUSIC] = {ASSET_LOADERS "MusicLoader", "com.badlogic.gdx.audio.Music"},
    [LOAD_BUNDLE] = {ASSET_LOADERS "I18NBundleLoader",
                     "com.badlogic.gdx.utils.I18NBundle"},
    [LOAD_ATLAS] = {ASSET_LOADERS "TextureAtlasLoader", KIND_ATLAS},
    [LOAD_EFFECT] = {ASSET_LOADERS "ParticleEffectLoader",
                     "com.badlogic.gdx.graphics.g2d.ParticleEffect"},
    [LOAD_POLYGON] = {"com.badlogic.gdx.graphics.g2d.PolygonRegionLoader",
                      "com.badlogic.gdx.graphics.g2d.PolygonRegion"}};

static int loader_is_sync(int kind) {
  return kind == LOAD_SYNC || kind >= LOAD_ATLAS;
}

/* Only the names of the sound classes matter here, so an app without sound does not
 * need a sound provider. */
static zx_value loader_token(const char *name) {
  zx_value key = zxv_string(name), info = zxv_get(gdx_class_table(), key);
  if (u_is_undefined(info)) {
    gdx_register(zxv_object(), name, 0, NULL);
    info = zxv_get(gdx_class_table(), key);
  }
  return u_get(info, "class");
}

static zx_value loader_build(zx_value context, zx_value args) {
  int kind = zxv_as_number(context);
  zx_value resolver = u_at(args, 0);
  if (kind == LOAD_POLYGON && u_is_undefined(resolver)) {
    resolver = zxv_call0(zxv_import("./files.c", "InternalFileHandleResolver"));
  }
  zx_value self =
      zxv_record("_resolver", resolver, "_data", zxv_null(), "_target", zxv_null());
  if (kind == LOAD_SHADER) {
    int given = gdx_count(args) > 2;
    u_set(self, "_ends",
          zxv_list(given ? u_at(args, 1) : zxv_string(".vert"),
                   given ? u_at(args, 2) : zxv_string(".frag")));
  }
  gdx_implement(self, loader_types[LOAD_ANY].name);
  for (int i = 0; i < u_count(loader_methods); i++) {
    int sync = i == ASK_LOAD, late = i >= ASK_ASYNC;
    if (!late || (kind != LOAD_ANY && sync == loader_is_sync(kind))) {
      u_set(self, loader_methods[i], u_bind(loader_call, self, i, kind));
    }
  }
  if (kind > LOAD_ASYNC) {
    gdx_implement(self,
                  loader_types[loader_is_sync(kind) ? LOAD_SYNC : LOAD_ASYNC].name);
  }
  return gdx_identify(self, loader_types[kind].name);
}

static zx_value loader_class(int kind) {
  const char *parent = kind == LOAD_ANY
                           ? NULL
                           : loader_types[kind <= LOAD_ASYNC     ? LOAD_ANY
                                          : loader_is_sync(kind) ? LOAD_SYNC
                                                                 : LOAD_ASYNC]
                                 .name;
  return gdx_register(zxv_bind(loader_build, zxv_number(kind)), loader_types[kind].name,
                      0, parent);
}

static void model_loader_defaults(zx_value manager, zx_value resolver);

static void loader_defaults(zx_value manager, zx_value resolver) {
  for (int kind = LOAD_TEXTURE; kind <= LOAD_POLYGON; kind++) {
    manager_set_loader(manager,
                       zxv_list(loader_token(loader_types[kind].type),
                                loader_build(zxv_number(kind), zxv_list(resolver))));
  }
  model_loader_defaults(manager, resolver);
  zx_value effects =
      u_get(zxv_import("./services.c", "services"), "particleEffectLoader");
  if (!u_is_undefined(effects)) {
    zx_value type =
        loader_token("com.badlogic.gdx.graphics.g3d.particles.ParticleEffect");
    manager_set_loader(manager, zxv_list(type, zxv_call1(effects, resolver)));
  }
}
#endif
