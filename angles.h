#ifndef GDX_ANGLES_H
#define GDX_ANGLES_H
/* libGDX 1.14.2's public approximation and float-boundary contracts.
 * Coefficients and lookup-index rules follow MathUtils.java (Apache-2.0). */
#define GDX_PI 3.14159265358979323846f

static int32_t gdx_to_int(double value) {
  return isnan(value)             ? 0
         : value >= 2147483647.0  ? 2147483647
         : value <= -2147483648.0 ? (-2147483647 - 1)
                                  : (int32_t)value;
}

static float gdx_sin(float value, int degrees, int cosine) {
  float scale = degrees ? 16384.0f / 360.0f : 16384.0f / (2 * GDX_PI);
  float angle = (value + (cosine ? (degrees ? 90.0f : GDX_PI / 2) : 0)) * scale;
  int index = gdx_to_int(angle) & 16383;
  if (index == 0 || index == 8192) {
    return 0;
  }
  if (index == 4096) {
    return 1;
  }
  if (index == 12288) {
    return -1;
  }
  float radians = ((float)index + .5f) / 16384.0f * (2 * GDX_PI);
  return (float)sin(radians);
}

#endif
