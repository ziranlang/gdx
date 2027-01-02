#ifndef GDX_SCREEN_UTILS_H
#define GDX_SCREEN_UTILS_H

/* ScreenUtils from libGDX 1.14.2 (Apache-2.0). Coverage samples exist only when the
 * display format asks for them. */
#define SCREEN_NAME "com.badlogic.gdx.utils.ScreenUtils"

static zx_value screen_clear(zx_value unused, zx_value args) {
  zx_value color = u_at(args, 0);
  zx_value gl = u_get(services, "gl");
  int object = u_is_object(color), flags = object ? 1 : 4, mask = 0x4000;
  zx_value part[4];
  static const char *const names[] = {"r", "g", "b", "a"};
  for (int i = 0; i < 4; i++) {
    part[i] = object ? u_get(color, names[i]) : zxv_number((float)u_at_number(args, i));
  }
  gdx_invoke(gl, "glClearColor", u_array(part, 4));
  if (zxv_truth(u_at(args, flags))) {
    mask |= 0x100;
  }
  if (zxv_truth(u_at(args, flags + 1))) {
    zx_value format =
        gdx_invoke(u_get(services, "graphics"), "getBufferFormat", zxv_array());
    if (zxv_truth(u_get(format, "coverageSampling"))) {
      mask |= 0x8000;
    }
  }
  gdx_invoke(gl, "glClear", zxv_list(zxv_number(mask)));
  return zxv_undefined();
}

/* The whole screen, unless the first four arguments name a part of it. */
static zx_value screen_area(zx_value args) {
  if (gdx_count(args) >= 4) {
    return zxv_range(args, 0, 4);
  }
  return zxv_list(zxv_number(0), zxv_number(0),
                  frame_graphics("getBackBufferWidth", zxv_array()),
                  frame_graphics("getBackBufferHeight", zxv_array()));
}

static zx_value screen_pixmap(zx_value unused, zx_value args) {
  return gdx_invoke(zxv_import("./pixmaps.c", "Pixmap"), "createFromFrameBuffer", args);
}

static int screen_power(int value) {
  int power = 1;
  while (power < value && power < 1 << 30) {
    power *= 2;
  }
  return power;
}

/* The picture of the screen, upright in a texture whose sides are powers of two. */
static zx_value screen_texture(zx_value unused, zx_value args) {
  zx_value area = screen_area(args), pixmap = screen_pixmap(zxv_null(), area),
           width = u_at(area, 2), height = u_at(area, 3), zero = zxv_number(0);
  zx_value even = zxv_call3(zxv_import("./pixmaps.c", "Pixmap"),
                            zxv_number(screen_power(u_int(area, 2))),
                            zxv_number(screen_power(u_int(area, 3))),
                            u_get(zxv_import("./contracts.c", "Format"), "RGBA8888"));
  zxv_method1(even, "setBlending",
              u_get(zxv_import("./contracts.c", "Blending"), "None"));
  zxv_method3(even, "drawPixmap", pixmap, zero, zero);
  zx_value texture = zxv_call1(zxv_import("./game.c", "Texture"), even);
  zx_value region = zxv_invoke_values(
      zxv_import("./contracts.c", "TextureRegion"),
      zxv_list(texture, zero, height, width, zxv_number(-u_int(area, 3))));
  zxv_method0(even, "dispose");
  zxv_method0(pixmap, "dispose");
  return region;
}

/* Signed RGBA bytes. The driver gives the lowest row first. */
static zx_value screen_pixels(zx_value unused, zx_value args) {
  zx_value area = screen_area(args), result = zxv_array(), gl = u_get(services, "gl");
  int width = u_int(area, 2), height = u_int(area, 3), n = gdx_count(args);
  int flip = zxv_truth(u_at(args, n - 1));
  gdx_invoke(gl, "glPixelStorei", zxv_list(zxv_number(3333), zxv_number(1)));
  zx_value pixels =
      zxv_method1(zxv_import("./buffers.c", "BufferUtils"), "newByteBuffer",
                  zxv_number((double)width * height * 4));
  gdx_invoke(gl, "glReadPixels",
             zxv_list(u_at(area, 0), u_at(area, 1), u_at(area, 2), u_at(area, 3),
                      zxv_number(6408), zxv_number(5121), pixels));
  for (int y = 0; y < height; y++) {
    int row = (flip ? height - y - 1 : y) * width * 4;
    for (int x = 0; x < width * 4; x++) {
      u_push(result, zxv_method1(pixels, "get", zxv_number(row + x)));
    }
  }
  return result;
}

static zx_value screen_new(zx_value context, zx_value args) {
  return gdx_identify(zxv_object(), SCREEN_NAME);
}

static zx_value screen_type(void) {
  zx_value type = zxv_bind(screen_new, zxv_null());
  u_set(type, "clear", zxv_bind(screen_clear, zxv_null()));
  u_set(type, "getFrameBufferPixmap", zxv_bind(screen_pixmap, zxv_null()));
  u_set(type, "getFrameBufferTexture", zxv_bind(screen_texture, zxv_null()));
  u_set(type, "getFrameBufferPixels", zxv_bind(screen_pixels, zxv_null()));
  return gdx_register(type, SCREEN_NAME, GDX_DEFAULT_CTOR, NULL);
}
#endif
