#include "value.h"

static zx_value services;

static zx_value getter_read(zx_value binding, zx_value args) {
  return zxv_get(u_at(binding, 0), u_at(binding, 1));
}

static zx_value getter(zx_value object, const char *key) {
  return zxv_bind(getter_read, zxv_list(object, zxv_string(key)));
}

static void surface_call(const char *method, zx_value args) {
  zx_value driver = u_get(services, "gl");
  if (u_is_null(driver)) {
    zxv_throw(zxv_string("A GL driver is required"));
  }
  zxv_call_receiver(u_get(driver, method), driver, args);
}

#include "game_texture.h"

#define CUBEMAP_NAME "com.badlogic.gdx.graphics.Cubemap"
#define TEXTURE_ARRAY_NAME "com.badlogic.gdx.graphics.TextureArray"
#define VOLUME_NAME "com.badlogic.gdx.graphics.Texture3D"

/* One set of faces, or six images, or the size of six blank images. */
static zx_value cubemap_new(zx_value state, zx_value args) {
  zx_value data = u_at(args, 0);
  if (gdx_count(args) > 1) {
    data = zxv_invoke_values(zxv_import("./pixmaps.c", "FacedCubemapData"), args);
  }
  return texture_create(state, data, CUBEMAP_NAME);
}

/* The layers come from files, given one by one or as one array, after an optional
 * choice of mipmaps and format, or from paths of internal files. */
static zx_value texture_array_new(zx_value state, zx_value args) {
  int n = gdx_count(args), at = 0;
  zx_value mips = zxv_boolean(0), data = u_at(args, 0);
  zx_value format = u_get(zxv_import("./contracts.c", "Format"), "RGBA8888");
  if (n == 1 && u_is_object(data) &&
      u_is_function(u_get(data, "consumeTextureArrayData"))) {
    return texture_create(state, data, TEXTURE_ARRAY_NAME);
  }
  if (n && u_is(zxv_typeof(data), "boolean")) {
    mips = data;
    at = 1;
    zx_value next = u_at(args, 1);
    if (u_is_object(next) && u_is_function(u_get(next, "ordinal"))) {
      format = next;
      at = 2;
    }
  }
  zx_value items = u_at(args, at), files = zxv_array();
  if (!zxv_is_array(items)) {
    items = zxv_range(args, at, n);
  }
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value item = u_at(items, i);
    if (zxv_is_string(item)) {
      item = zxv_method1(u_get(services, "files"), "internal", item);
    }
    u_push(files, item);
  }
  data =
      zxv_call3(zxv_import("./pixmaps.c", "FileTextureArrayData"), format, mips, files);
  return texture_create(state, data, TEXTURE_ARRAY_NAME);
}

static zx_value volume_texture_new(zx_value state, zx_value args) {
  zx_value data = u_at(args, 0);
  if (gdx_count(args) > 1) {
    data = zxv_invoke_values(zxv_import("./pixmaps.c", "CustomTexture3DData"),
                             zxv_list(data, u_at(args, 1), u_at(args, 2), zxv_number(0),
                                      u_at(args, 3), u_at(args, 4), u_at(args, 5)));
  }
  return texture_create(state, data, VOLUME_NAME);
}

/* Cubemaps, texture arrays and 3D textures. */
static void zx_module_init(void) {
  zxv_type_source(
      "import type { FileHandle } from \"./files.c\";\n"
      "import type { Format, TextureWrap, CubemapSide } from "
      "\"./contracts.c\";\n"
      "import type { Pixmap, TextureData, CubemapData, TextureArrayData, "
      "Texture3DData } from \"./pixmaps.c\";\n"
      "import type { GLTexture, Application } from \"./game.c\";\n"
      "/** Six images around a point. The order of the sides is positive "
      "and negative X, then Y, then Z. */\n"
      "export interface Cubemap extends GLTexture { load(data: "
      "CubemapData): void; getCubemapData(): CubemapData; }\n"
      "export declare const Cubemap: { new(width: number, height: "
      "number, depth: number, format: Format): Cubemap; new(data: "
      "CubemapData): Cubemap; new(positiveX: Pixmap, negativeX: Pixmap, "
      "positiveY: Pixmap, negativeY: Pixmap, positiveZ: Pixmap, "
      "negativeZ: Pixmap, useMipMaps?: boolean): Cubemap; new(positiveX: "
      "FileHandle, negativeX: FileHandle, positiveY: FileHandle, "
      "negativeY: FileHandle, positiveZ: FileHandle, negativeZ: "
      "FileHandle, useMipMaps?: boolean): Cubemap; new(positiveX: "
      "TextureData, negativeX: TextureData, positiveY: TextureData, "
      "negativeY: TextureData, positiveZ: TextureData, negativeZ: "
      "TextureData): Cubemap; clearAllCubemaps(app: Application): void; "
      "invalidateAllCubemaps(app: Application): void; "
      "setAssetManager(manager: any): void; getManagedStatus(): string; "
      "getNumManagedCubemaps(): number; };\n"
      "export interface TextureArray extends GLTexture {}\n"
      "export declare const TextureArray: { new(useMipMaps: boolean, "
      "format: Format, ...files: FileHandle[]): TextureArray; "
      "new(useMipMaps: boolean, format: Format, files: FileHandle[]): "
      "TextureArray; new(useMipMaps: boolean, ...files: FileHandle[]): "
      "TextureArray; new(useMipMaps: boolean, files: FileHandle[]): "
      "TextureArray; new(data: TextureArrayData): TextureArray; "
      "new(...files: FileHandle[]): TextureArray; new(files: "
      "FileHandle[]): TextureArray; new(...paths: string[]): "
      "TextureArray; new(paths: string[]): TextureArray; "
      "clearAllTextureArrays(app: Application): void; "
      "invalidateAllTextureArrays(app: Application): void; "
      "getManagedStatus(): string; getNumManagedTextureArrays(): number; "
      "};\n"
      "export interface Texture3D extends GLTexture { getData(): "
      "Texture3DData; upload(): void; setWrap(u: TextureWrap, v: "
      "TextureWrap, r?: TextureWrap): void; unsafeSetWrap(u: TextureWrap "
      "| null, v: TextureWrap | null, force?: boolean): void; "
      "unsafeSetWrap(u: TextureWrap | null, v: TextureWrap | null, r: "
      "TextureWrap | null, force?: boolean): void; }\n"
      "export declare const Texture3D: { new(width: number, height: "
      "number, depth: number, format: number, internalFormat: number, "
      "type: number): Texture3D; new(data: Texture3DData): Texture3D; "
      "clearAllTextureArrays(app: Application): void; "
      "invalidateAllTextureArrays(app: Application): void; "
      "getManagedStatus(): string; getNumManagedTextures3D(): number; };\n");
  services = zxv_import("./services.c", "services");
  static const char *const cubes[] = {"clearAllCubemaps", "invalidateAllCubemaps",
                                      "setAssetManager", "getManagedStatus",
                                      "getNumManagedCubemaps"};
  zxv_export("Cubemap", gdx_register(texture_class(cubemap_new, 34067,
                                                   "Managed cubemap/app: { ", cubes),
                                     CUBEMAP_NAME, 0, GL_TEXTURE_NAME));
  static const char *const arrays[] = {
      "clearAllTextureArrays", "invalidateAllTextureArrays", NULL, "getManagedStatus",
      "getNumManagedTextureArrays"};
  zxv_export("TextureArray",
             gdx_register(texture_class(texture_array_new, 35866,
                                        "Managed TextureArrays/app: { ", arrays),
                          TEXTURE_ARRAY_NAME, 0, GL_TEXTURE_NAME));
  static const char *const volumes[] = {"clearAllTextureArrays",
                                        "invalidateAllTextureArrays", NULL,
                                        "getManagedStatus", "getNumManagedTextures3D"};
  zxv_export("Texture3D",
             gdx_register(texture_class(volume_texture_new, 32879,
                                        "Managed TextureArrays/app: { ", volumes),
                          VOLUME_NAME, 0, GL_TEXTURE_NAME));
}
