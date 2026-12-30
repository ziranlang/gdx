#ifndef GDX_SCREEN_UTILS_H
#define GDX_SCREEN_UTILS_H

/* libGDX 1.14.2 ScreenUtils.clear (Apache-2.0). Coverage samples exist only
 * when the display format asks for them. */
#define SCREEN_NAME "com.badlogic.gdx.utils.ScreenUtils"

static zx_value screen_clear(zx_value unused, zx_value args) {
  zx_value color = u_at(args, 0), services = zxv_import("./services.c", "services");
  zx_value gl = u_get(services, "gl");
  int object = u_is_object(color), flags = object ? 1 : 4, mask = 0x4000;
  zx_value part[4];
  const char *names[] = {"r", "g", "b", "a"};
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

static zx_value screen_new(zx_value context, zx_value args) {
  return gdx_identify(zxv_object(), SCREEN_NAME);
}

static zx_value screen_type(void) {
  zx_value type = zxv_bind(screen_new, zxv_null());
  u_set(type, "clear", zxv_bind(screen_clear, zxv_null()));
  return gdx_register(type, SCREEN_NAME, GDX_DEFAULT_CTOR, NULL);
}
#endif
