#ifndef GDX_RECORDS_ASSETS_H
#define GDX_RECORDS_ASSETS_H

#define GDX_ATLAS_ENTRY "com.badlogic.gdx.graphics.g2d.TextureAtlas.TextureAtlasData."

/* libGDX asset parameters carry configuration only. No file or GPU is opened
 * when constructing one. Use the same enum objects as the contracts entry. */
enum {
  ASSET_TEXTURE,
  ASSET_CUBEMAP,
  ASSET_FONT,
  ASSET_ATLAS,
  ASSET_PARTICLE,
  ASSET_SHADER,
  ASSET_MODEL,
  ASSET_OBJ,
  ASSET_SKIN,
  ASSET_POLYGON,
  ASSET_TILED,
  ASSET_SAVE,
  ASSET_PAGE,
  ASSET_REGION,
  ASSET_BOUNDS,
  ASSET_RESOLUTION,
  ASSET_BUFFER,
  ASSET_PRETTY,
  ASSET_CONFIG
};

static zx_value asset_bounds(zx_value self, zx_value args) {
  const char *keys[] = {"x", "y", "width", "height"};
  for (int i = 0; i < 4; i++) {
    u_set(self, keys[i], u_at(args, i));
  }
  return zxv_undefined();
}

#include "atlas_values.h"

static const char *asset_buffer_keys[] = {
    "r", "g", "b", "a", "depth", "stencil", "samples", "coverageSampling"};

static zx_value asset_buffer_text(zx_value self, zx_value args) {
  const char *labels[] = {
      "r: ",       ", g: ",       ", b: ",           ", a: ",
      ", depth: ", ", stencil: ", ", num samples: ", ", coverage sampling: "};
  zx_value result = zxv_string("");
  for (int i = 0; i < 8; i++) {
    result = zxv_concat(result, zxv_string(labels[i]));
    result = zxv_concat(result, zxv_to_string(u_get(self, asset_buffer_keys[i])));
  }
  return result;
}

static void asset_texture(zx_value self, zx_value storage, int kind) {
  int model = kind == ASSET_MODEL;
  zx_value filter =
      u_get(zxv_import("./contracts.c", "TextureFilter"), model ? "Linear" : "Nearest");
  zx_value wrap = u_get(zxv_import("./contracts.c", "TextureWrap"),
                        model ? "Repeat" : "ClampToEdge");
  u_set(self, "format", zxv_null());
  u_set(self, "minFilter", filter);
  u_set(self, "magFilter", filter);
  u_set(self, "wrapU", wrap);
  u_set(self, "wrapV", wrap);
  if (kind == ASSET_CUBEMAP) {
    u_set(self, "cubemap", zxv_null());
    u_set(self, "cubemapData", zxv_null());
  } else {
    u_set(self, "texture", zxv_null());
    u_set(self, "textureData", zxv_null());
    u_set(self, "loadedCallback", zxv_null());
    gdx_number_field(self, storage, "genMipMaps", 4, zxv_boolean(0));
  }
}

#define JSON_SETTINGS_NAME "com.badlogic.gdx.utils.JsonValue.PrettyPrintSettings"

static const char *asset_classes[] = {
    [ASSET_TEXTURE] = "com.badlogic.gdx.assets.loaders.TextureLoader.TextureParameter",
    [ASSET_CUBEMAP] = "com.badlogic.gdx.assets.loaders.CubemapLoader.CubemapParameter",
    [ASSET_FONT] =
        "com.badlogic.gdx.assets.loaders.BitmapFontLoader.BitmapFontParameter",
    [ASSET_ATLAS] =
        "com.badlogic.gdx.assets.loaders.TextureAtlasLoader.TextureAtlasParameter",
    [ASSET_PARTICLE] =
        "com.badlogic.gdx.assets.loaders.ParticleEffectLoader.ParticleEffectParameter",
    [ASSET_SHADER] =
        "com.badlogic.gdx.assets.loaders.ShaderProgramLoader.ShaderProgramParameter",
    [ASSET_MODEL] = "com.badlogic.gdx.assets.loaders.ModelLoader.ModelParameters",
    [ASSET_OBJ] = "com.badlogic.gdx.graphics.g3d.loader.ObjLoader.ObjLoaderParameters",
    [ASSET_SKIN] = "com.badlogic.gdx.assets.loaders.SkinLoader.SkinParameter",
    [ASSET_POLYGON] =
        "com.badlogic.gdx.graphics.g2d.PolygonRegionLoader.PolygonRegionParameters",
    [ASSET_TILED] = "com.badlogic.gdx.maps.tiled.BaseTiledMapLoader.Parameters",
    [ASSET_SAVE] = "com.badlogic.gdx.graphics.g2d.PixmapPackerIO.SaveParameters",
    [ASSET_BOUNDS] = "com.badlogic.gdx.graphics.g2d.PixmapPacker.Bounds",
    [ASSET_RESOLUTION] =
        "com.badlogic.gdx.assets.loaders.resolvers.ResolutionFileResolver.Resolution",
    [ASSET_BUFFER] = "com.badlogic.gdx.Graphics.BufferFormat",
    [ASSET_PRETTY] = "com.badlogic.gdx.utils.JsonValue.PrettyPrintSettings",
    [ASSET_CONFIG] = "com.badlogic.gdx.graphics.g3d.shaders.DefaultShader.Config"};

static zx_value asset_constructor(zx_value binding, zx_value args) {
  int kind = zxv_as_number(binding), n = zxv_length(args);
  zx_value self = zxv_object(), storage = zxv_object(), first = u_at(args, 0);
  if (kind <= ASSET_TILED && kind != ASSET_TEXTURE) {
    u_set(self, "loadedCallback", zxv_null());
  }
  if (kind == ASSET_TEXTURE || kind == ASSET_CUBEMAP) {
    asset_texture(self, storage, kind);
  } else if (kind == ASSET_MODEL || kind == ASSET_OBJ) {
    zx_value texture = zxv_object();
    asset_texture(texture, zxv_object(), ASSET_MODEL);
    u_set(self, "textureParameter", texture);
    if (kind == ASSET_OBJ) {
      gdx_number_field(self, storage, "flipV", 4, n ? first : zxv_boolean(0));
    }
  } else if (kind == ASSET_FONT || kind == ASSET_SAVE || kind == ASSET_PAGE ||
             kind == ASSET_TILED) {
    zx_value filter = u_get(zxv_import("./contracts.c", "TextureFilter"), "Nearest");
    u_set(self, kind == ASSET_TILED ? "textureMinFilter" : "minFilter", filter);
    u_set(self, kind == ASSET_TILED ? "textureMagFilter" : "magFilter", filter);
    if (kind == ASSET_FONT) {
      gdx_number_field(self, storage, "flip", 4, zxv_boolean(0));
      gdx_number_field(self, storage, "genMipMaps", 4, zxv_boolean(0));
      u_set(self, "bitmapFontData", zxv_null());
      u_set(self, "atlasName", zxv_null());
    } else if (kind == ASSET_TILED) {
      gdx_number_field(self, storage, "generateMipMaps", 4, zxv_boolean(0));
      gdx_number_field(self, storage, "convertObjectToTileSpace", 4, zxv_boolean(0));
      gdx_number_field(self, storage, "flipY", 4, zxv_boolean(1));
      gdx_number_field(self, storage, "forceTextureFilters", 4, zxv_boolean(0));
      u_set(self, "projectFilePath", zxv_null());
    } else if (kind == ASSET_SAVE) {
      u_set(self, "format", u_get(zxv_import("./contracts.c", "ImageFormat"), "PNG"));
      gdx_number_field(self, storage, "useIndexes", 4, zxv_boolean(0));
    } else {
      zx_value wrap = u_get(zxv_import("./contracts.c", "TextureWrap"), "ClampToEdge");
      u_set(self, "format", u_get(zxv_import("./contracts.c", "Format"), "RGBA8888"));
      u_set(self, "uWrap", wrap);
      u_set(self, "vWrap", wrap);
      u_set(self, "texture", zxv_null());
      u_set(self, "textureFile", zxv_null());
      u_set(self, "name", zxv_null());
      gdx_number_field(self, storage, "width", 0, zxv_number(0));
      gdx_number_field(self, storage, "height", 0, zxv_number(0));
      gdx_number_field(self, storage, "useMipMaps", 4, zxv_boolean(0));
      gdx_number_field(self, storage, "pma", 4, zxv_boolean(0));
    }
  } else if (kind == ASSET_REGION || kind == ASSET_BOUNDS) {
    const char *bounds[] = {"x", "y", "width", "height"};
    const char *region[] = {
        "left", "top", "width", "height", "originalWidth", "originalHeight", "degrees"};
    const char **keys = kind == ASSET_BOUNDS ? bounds : region;
    int count = kind == ASSET_BOUNDS ? u_count(bounds) : u_count(region);
    for (int i = 0; i < count; i++) {
      gdx_number_field(self, storage, keys[i], 1, zxv_number(0));
    }
    if (kind == ASSET_BOUNDS) {
      u_set(self, "set", zxv_bind(asset_bounds, self));
      if (n) {
        asset_bounds(self, args);
      }
    } else {
      u_set(self, "page", zxv_null());
      u_set(self, "name", zxv_null());
      u_set(self, "names", zxv_null());
      u_set(self, "values", zxv_null());
      gdx_number_field(self, storage, "offsetX", 0, zxv_number(0));
      gdx_number_field(self, storage, "offsetY", 0, zxv_number(0));
      gdx_number_field(self, storage, "index", 1, zxv_number(-1));
      gdx_number_field(self, storage, "rotate", 4, zxv_boolean(0));
      gdx_number_field(self, storage, "flip", 4, zxv_boolean(0));
      u_set(self, "findValue", zxv_bind(asset_find, self));
    }
  } else if (kind == ASSET_BUFFER) {
    for (int i = 0; i < 8; i++) {
      u_set(self, asset_buffer_keys[i],
            gdx_field_number(u_at(args, i), i == 7 ? 4 : 1));
    }
    u_set(self, "toString", zxv_bind(asset_buffer_text, self));
  } else if (kind == ASSET_RESOLUTION) {
    u_set(self, "portraitWidth", gdx_field_number(first, 1));
    u_set(self, "portraitHeight", gdx_field_number(u_at(args, 1), 1));
    u_set(self, "folder", u_at(args, 2));
  } else if (kind == ASSET_ATLAS) {
    gdx_number_field(self, storage, "flip", 4, n ? first : zxv_boolean(0));
  } else if (kind == ASSET_PARTICLE) {
    u_set(self, "atlasFile", zxv_null());
    u_set(self, "atlasPrefix", zxv_null());
    u_set(self, "imagesDir", zxv_null());
  } else if (kind == ASSET_SHADER) {
    u_set(self, "vertexFile", zxv_null());
    u_set(self, "fragmentFile", zxv_null());
    u_set(self, "prependVertexCode", zxv_null());
    u_set(self, "prependFragmentCode", zxv_null());
    gdx_number_field(self, storage, "logOnCompileFailure", 4, zxv_boolean(1));
  } else if (kind == ASSET_SKIN) {
    int map = n == 1 && u_is_object(first);
    u_set(self, "textureAtlasPath", n && !map ? first : zxv_null());
    u_set(self, "resources", map ? first : n > 1 ? u_at(args, 1) : zxv_null());
  } else if (kind == ASSET_POLYGON) {
    u_set(self, "texturePrefix", zxv_string("i "));
    gdx_number_field(self, storage, "readerBuffer", 1, zxv_number(1024));
    const char *keys[] = {"png", "PNG",  "jpeg", "JPEG", "jpg", "JPG",  "cim",
                          "CIM", "etc1", "ETC1", "ktx",  "KTX", "zktx", "ZKTX"};
    zx_value extensions = zxv_array();
    for (int i = 0; i < u_count(keys); i++) {
      u_push(extensions, zxv_string(keys[i]));
    }
    u_set(self, "textureExtensions", extensions);
  } else if (kind == ASSET_PRETTY) {
    gdx_identify(self, JSON_SETTINGS_NAME);
    u_set(self, "outputType", zxv_null());
    gdx_number_field(self, storage, "singleLineColumns", 1, zxv_number(0));
    gdx_number_field(self, storage, "wrapNumericArrays", 4, zxv_boolean(0));
  } else if (kind == ASSET_CONFIG) {
    u_set(self, "vertexShader", n ? first : zxv_null());
    u_set(self, "fragmentShader", n ? u_at(args, 1) : zxv_null());
    const char *keys[] = {
        "numDirectionalLights", "numPointLights",  "numSpotLights",   "numBones",
        "numBoneWeights",       "defaultCullFace", "defaultDepthFunc"};
    int defaults[] = {2, 5, 0, 12, 4, -1, -1};
    for (int i = 0; i < 7; i++) {
      gdx_number_field(self, storage, keys[i], 1, zxv_number(defaults[i]));
    }
    gdx_number_field(self, storage, "ignoreUnimplemented", 4, zxv_boolean(1));
  }
  if (kind == ASSET_PAGE || kind == ASSET_REGION) {
    return gdx_identify(self, kind == ASSET_PAGE ? GDX_ATLAS_ENTRY "Page"
                                                 : GDX_ATLAS_ENTRY "Region");
  }
  if (kind <= ASSET_TILED) {
    gdx_implement(self, "com.badlogic.gdx.assets.AssetLoaderParameters");
  }
  if (kind == ASSET_OBJ) {
    gdx_implement(self, asset_classes[ASSET_MODEL]);
  }
  return gdx_identify(self, asset_classes[kind]);
}
#endif
