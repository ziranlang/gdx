#ifndef GDX_COLOR_HSV_H
#define GDX_COLOR_HSV_H

/* Hue, saturation and value, from Color.java of libGDX 1.14.2 (Apache-2.0). */
static zx_value color_from_hsv(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0);
  float part[3];
  for (int i = 0; i < 3; i++) {
    part[i] =
        (float)(zxv_is_number(first) ? u_at_number(args, i) : u_at_number(first, i));
  }
  float s = part[1], v = part[2], x = fmodf(part[0] / 60.0f + 6, 6);
  int sector = gdx_i32(x);
  float f = x - sector, p = v * (1 - s), q = v * (1 - s * f), t = v * (1 - s * (1 - f));
  float rgb[4] = {v, p, q, (float)u_num(self, "a")};
  const float sectors[][3] = {{v, t, p}, {q, v, p}, {p, v, t}, {p, q, v}, {t, p, v}};
  if (sector >= 0 && sector < 5) {
    memcpy(rgb, sectors[sector], sizeof(sectors[0]));
  }
  return color_store(self, rgb, 1);
}

static zx_value color_to_hsv(zx_value self, zx_value args) {
  zx_value out = u_at(args, 0);
  float r = u_num(self, "r"), g = u_num(self, "g"), b = u_num(self, "b"),
        most = fmaxf(fmaxf(r, g), b), least = fminf(fminf(r, g), b),
        range = most - least, hue = 0;
  if (range != 0) {
    hue = most == r   ? fmodf(60 * (g - b) / range + 360, 360)
          : most == g ? 60 * (b - r) / range + 120
                      : 60 * (r - g) / range + 240;
  }
  zxv_set(out, zxv_number(0), zxv_number(hue));
  zxv_set(out, zxv_number(1), zxv_number(most > 0 ? 1 - least / most : 0));
  zxv_set(out, zxv_number(2), zxv_number(most));
  return out;
}
#endif
