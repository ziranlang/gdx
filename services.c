#include <ziran_value.h>

/* Cameras read the same live graphics service as game hosts. Keeping its
 * identity here avoids a game -> camera -> game initialization cycle. */
static void zx_module_init(void) {
  zxv_export("services", zxv_object());
  zxv_export("classes", zxv_object());
  /* Game time counts from here, so nanoseconds stay exact numbers. */
  zxv_export("epoch", zxv_number(zxv_now()));
}
