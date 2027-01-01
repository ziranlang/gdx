#ifndef GDX_AUDIO_HOST_H
#define GDX_AUDIO_HOST_H

/* What the host of a game tells the sounds. They hear it through services.c, because a
 * program without sound has no such module. */
enum { HOST_FRAME, HOST_PAUSE, HOST_RESUME, HOST_END };

static int host_type(const char *name) {
  zx_value app = u_get(zxv_import("./services.c", "services"), "app");
  if (!u_is_object(app)) {
    return 0;
  }
  zx_value type = gdx_invoke(app, "getType", zxv_array());
  return u_is(gdx_invoke(type, "name", zxv_array()), name);
}

static void host_tell(int event) {
  zx_value hear = u_get(zxv_import("./services.c", "hooks"), "sound");
  /* Android silences a game in the background, and the other systems let it play. */
  int rest = event == HOST_PAUSE || event == HOST_RESUME;
  if (u_is_function(hear) && (!rest || host_type("Android"))) {
    zxv_call1(hear, zxv_number(event));
  }
}
#endif
