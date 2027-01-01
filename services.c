#include "../ui/components.h"
#include "type_identity.h"

static zx_value gdx_new(zx_value binding, zx_value args) {
  return gdx_identify(zxv_object(), "com.badlogic.gdx.Gdx");
}

/* Cameras read the same live graphics service as game hosts. Keeping its
 * identity here avoids a game -> camera -> game initialization cycle. */
static void zx_module_init(void) {
  zxv_export("services", zxv_bind(gdx_new, zxv_null()));
  zxv_export("classes", zxv_object());
  /* What modules want to hear from the host of a game. */
  zxv_export("hooks", zxv_object());
  /* Game time counts from here, so nanoseconds stay exact numbers. */
  zxv_export("epoch", zxv_number(zxv_now()));
}
