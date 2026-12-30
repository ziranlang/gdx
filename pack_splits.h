#ifndef GDX_PACK_SPLITS_H
#define GDX_PACK_SPLITS_H

/* The border of a .9 image: black lines at the top and left say what stretches, those
 * at the bottom and right where the content goes. From PixmapPacker in libGDX 1.14.2
 * (Apache-2.0), without its debug output for other colors. */
static int split_point(zx_value image, int x, int y, int start, int across) {
  int end = packer_measure(image, !across), next = across ? x : y;
  while (next != end) {
    uint32_t pixel = (uint32_t)(int32_t)zxv_as_number(
        zxv_method2(image, "getPixel", zxv_number(across ? next : x),
                    zxv_number(across ? y : next)));
    if ((int)((float)(pixel & 255) / 255.0f * 255.0f) == (start ? 255 : 0)) {
      return next;
    }
    next++;
  }
  return 0;
}

static zx_value split_list(const int *at) {
  return zxv_list(zxv_number(at[0]), zxv_number(at[1]), zxv_number(at[2]),
                  zxv_number(at[3]));
}

/* Points on the border, from both sides, to sizes without the border. */
static void split_sizes(int *at, int size) {
  if (at[0] > 0) {
    at[0]--;
    at[1] = size - 2 - (at[1] - 1);
  } else {
    at[1] = size - 2;
  }
}

static zx_value pack_splits(zx_value image) {
  int at[4];
  at[0] = split_point(image, 1, 0, 1, 1);
  at[1] = split_point(image, at[0], 0, 0, 1);
  at[2] = split_point(image, 0, 1, 1, 0);
  at[3] = split_point(image, 0, at[2], 0, 0);
  if (!at[0] && !at[1] && !at[2] && !at[3]) {
    return zxv_null();
  }
  split_sizes(at, packer_measure(image, 0));
  split_sizes(at + 2, packer_measure(image, 1));
  return split_list(at);
}

static zx_value pack_pads(zx_value image, zx_value splits) {
  int at[4] = {0, 0, 0, 0}, same = !u_is_null(splits);
  int bottom = packer_measure(image, 1) - 1, right = packer_measure(image, 0) - 1;
  at[0] = split_point(image, 1, bottom, 1, 1);
  at[2] = split_point(image, right, 1, 1, 0);
  if (at[0]) {
    at[1] = split_point(image, at[0] + 1, bottom, 0, 1);
  }
  if (at[2]) {
    at[3] = split_point(image, right, at[2] + 1, 0, 0);
  }
  if (!at[0] && !at[1] && !at[2] && !at[3]) {
    return zxv_null();
  }
  for (int i = 0; i < 4; i += 2) {
    if (!at[i] && !at[i + 1]) {
      at[i] = at[i + 1] = -1;
    } else {
      split_sizes(at + i, (i ? bottom : right) + 1);
    }
  }
  for (int i = 0; same && i < 4; i++) {
    same = at[i] == u_int(splits, i);
  }
  return same ? zxv_null() : split_list(at);
}
#endif
