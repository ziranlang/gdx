#ifndef GDX_TEXTURE_ONLY_H
#define GDX_TEXTURE_ONLY_H
#include "game_texture.h"

/* Storage on the driver that no image fills, such as what a frame buffer draws to. */
static zx_value texture_data_action(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case 0:
    if (flag(self, "prepared")) {
      texture_error("Already prepared");
    }
    u_set(self, "prepared", zxv_boolean(1));
    break;
  case 1:
    surface_call("glTexImage2D",
                 zxv_list(u_at(args, 0), u_get(self, "mipLevel"),
                          u_get(self, "internalFormat"), u_get(self, "width"),
                          u_get(self, "height"), zxv_number(0), u_get(self, "format"),
                          u_get(self, "type"), zxv_null()));
    break;
  case 2:
  case 3:
    texture_error("This TextureData implementation does not return a Pixmap");
    break;
  case 4:
    return u_get(zxv_import("./contracts.c", "TextureDataType"), "Custom");
  case 5:
    return u_get(zxv_import("./contracts.c", "Format"), "RGBA8888");
  default:
    return zxv_boolean(0);
  }
  return zxv_undefined();
}

static zx_value only_texture_data(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  static const char *const keys[] = {"width",          "height", "mipLevel",
                                     "internalFormat", "format", "type"};
  for (int i = 0; i < u_count(keys); i++) {
    u_set(self, keys[i], u_at(args, i));
  }
  u_set(self, "prepared", zxv_boolean(0));
  u_set(self, "getWidth", getter(self, "width"));
  u_set(self, "getHeight", getter(self, "height"));
  u_set(self, "isPrepared", getter(self, "prepared"));

  zx_value methods;
  if (gdx_class(self, "only_texture_data", 0, &methods)) {
    static const char *const actions[] = {
        "prepare", "consumeCustomData", "consumePixmap", "disposePixmap",
        "getType", "getFormat",         "useMipMaps",    "isManaged"};
    for (int i = 0; i < u_count(actions); i++) {
      gdx_share(methods, actions[i], texture_data_action, i, 0);
    }
    gdx_identify(methods, TEXTURE_DATA_NAME);
    gdx_identify(methods, ONLY_DATA_NAME);
  }

  return self;
}
#endif
