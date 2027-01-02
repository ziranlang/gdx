#ifndef GDX_RANDOM_VALUES_H
#define GDX_RANDOM_VALUES_H
#include "value.h"
#include "angles.h"

static float gdx_draw(zx_value stream) {
  return u_value_number(zxv_method0(stream, "nextFloat"));
}

static zx_value gdx_random_direction(zx_value binding, zx_value args) {
  (void)args;
  zx_value self = u_at(binding, 0);
  zx_value stream = u_get(zxv_import("./math.c", "MathUtils"), "random");
  int dim = u_int(binding, 2);
  if (dim < 4) {
    float theta = 2 * GDX_PI * gdx_draw(stream);
    if (dim == 3) {
      float phi = (float)acos(2 * gdx_draw(stream) - 1);
      return zxv_method2(self, "setFromSpherical", zxv_number(theta), zxv_number(phi));
    }
    u_number(self, "x", gdx_sin(theta, 0, 1));
    u_number(self, "y", gdx_sin(theta, 0, 0));
    return self;
  }
  /* Vector4 uses two independent Marsaglia polar pairs before normalizing. */
  static const char *const fields[] = {"x", "y", "z", "w"};
  for (int i = 0; i < 4; i += 2) {
    float a, b, s;
    do {
      a = (gdx_draw(stream) - .5f) * 2;
      b = (gdx_draw(stream) - .5f) * 2;
      s = a * a + b * b;
    } while (s == 0 || s >= 1);
    float scale = (float)sqrt(-2 * log(s) / s);
    u_number(self, fields[i], a * scale);
    u_number(self, fields[i + 1], b * scale);
  }
  return zxv_method0(self, "nor");
}
#endif
