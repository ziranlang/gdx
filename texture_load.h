#ifndef GDX_TEXTURE_LOAD_H
#define GDX_TEXTURE_LOAD_H

static int is_file_handle(zx_value value) {
  return u_is_object(value) && u_is_function(u_get(value, "nameWithoutExtension"));
}

/* The texture of an image file. ziran/gdx/game knows how to make one. */
static zx_value load_texture(zx_value file) {
  zx_value load = u_get(zxv_import("./services.c", "services"), "loadTexture");
  if (!u_is_function(load)) {
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                         zxv_string("Import ziran/gdx/game to load image files.")));
  }
  return zxv_call3(load, file, zxv_null(), zxv_boolean(0));
}
#endif
