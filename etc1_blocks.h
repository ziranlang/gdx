#ifndef GDX_ETC1_BLOCKS_H
#define GDX_ETC1_BLOCKS_H
#include <stdint.h>
#include <string.h>

/* ETC1 blocks of 4 by 4 pixels in 8 bytes, from the Android Open Source Project's
 * etc1.cpp (Apache-2.0), which libGDX 1.14.2 uses. The results are the same bytes. */
static const int etc_modifiers[8][4] = {
    {2, 8, -2, -8},     {5, 17, -5, -17},   {9, 29, -9, -29},     {13, 42, -13, -42},
    {18, 60, -18, -60}, {24, 80, -24, -80}, {33, 106, -33, -106}, {47, 183, -47, -183}};

typedef struct {
  uint32_t high, low, score;
} EtcBlock;

static int etc_clamp(int value) {
  return value < 0 ? 0 : value > 255 ? 255 : value;
}

static int etc_widen(int value, int bits) {
  int part = value & ((1 << bits) - 1);
  return part << (8 - bits) | part >> (2 * bits - 8);
}

static int etc_narrow(int value, int top) {
  int scaled = value * top;
  return (scaled + 128 + (scaled >> 8)) >> 8;
}

/* Where pixel INDEX, 0 to 7, of half PART of the block is. */
static void etc_place(int index, int part, int flipped, int *x, int *y) {
  *x = flipped ? index >> 1 : (index >> 2) + part * 2;
  *y = flipped ? (index & 1) + part * 2 : index & 3;
}

static void etc_decode(const uint8_t *in, uint8_t *out) {
  uint32_t high = 0, low = 0;
  for (int i = 0; i < 4; i++) {
    high = high << 8 | in[i];
    low = low << 8 | in[i + 4];
  }
  int base[2][3], flipped = high & 1;
  for (int i = 0; i < 3; i++) {
    if (high & 2) {
      int first = high >> (27 - i * 8) & 31, change = high >> (24 - i * 8) & 7;
      base[0][i] = etc_widen(first, 5);
      base[1][i] = etc_widen(first + (change > 3 ? change - 8 : change), 5);
    } else {
      base[0][i] = etc_widen((int)(high >> (28 - i * 8)), 4);
      base[1][i] = etc_widen((int)(high >> (24 - i * 8)), 4);
    }
  }
  for (int part = 0; part < 2; part++) {
    const int *table = etc_modifiers[high >> (part ? 2 : 5) & 7];
    for (int i = 0; i < 8; i++) {
      int x, y;
      etc_place(i, part, flipped, &x, &y);
      int k = y + x * 4, offset = (low >> k & 1) | (low >> (k + 15) & 2);
      for (int c = 0; c < 3; c++) {
        out[3 * (x + 4 * y) + c] = (uint8_t)etc_clamp(base[part][c] + table[offset]);
      }
    }
  }
}

static void etc_average(const uint8_t *in, uint32_t mask, int part, int flipped,
                        int *color) {
  int sums[3] = {0, 0, 0};
  for (int i = 0; i < 8; i++) {
    int x, y;
    etc_place(i, part, flipped, &x, &y);
    if (mask >> (x + 4 * y) & 1) {
      for (int c = 0; c < 3; c++) {
        sums[c] += in[(x + 4 * y) * 3 + c];
      }
    }
  }
  for (int c = 0; c < 3; c++) {
    color[c] = (sums[c] + 4) >> 3 & 255;
  }
}

static uint32_t etc_choose(const int *base, const uint8_t *in, uint32_t *low, int bit,
                           const int *table) {
  uint32_t best = UINT32_MAX;
  int index = 0;
  for (int i = 0; i < 4; i++) {
    int r = etc_clamp(base[0] + table[i]) - in[0],
        g = etc_clamp(base[1] + table[i]) - in[1],
        b = etc_clamp(base[2] + table[i]) - in[2];
    uint32_t score = (uint32_t)(6 * g * g + 3 * r * r + b * b);
    if (score < best) {
      best = score;
      index = i;
    }
  }
  *low |= (uint32_t)((index >> 1) << 16 | (index & 1)) << bit;
  return best;
}

static uint32_t etc_colors(int colors[2][3]) {
  int first[3], change[3], close = 1;
  uint32_t high = 0;
  for (int c = 0; c < 3; c++) {
    first[c] = etc_narrow(colors[0][c], 31);
    change[c] = etc_narrow(colors[1][c], 31) - first[c];
    close = close && change[c] >= -4 && change[c] <= 3;
  }
  for (int c = 0; c < 3; c++) {
    int shift = 24 - c * 8;
    if (close) {
      high |= (uint32_t)(first[c] << 3 | (change[c] & 7)) << shift | 2;
      colors[0][c] = etc_widen(first[c], 5);
      colors[1][c] = etc_widen(first[c] + change[c], 5);
    } else {
      int a = etc_narrow(colors[0][c], 15), b = etc_narrow(colors[1][c], 15);
      high |= (uint32_t)(a << 4 | b) << shift;
      colors[0][c] = etc_widen(a, 4);
      colors[1][c] = etc_widen(b, 4);
    }
  }
  return high;
}

static EtcBlock etc_try(const uint8_t *in, uint32_t mask, int flipped) {
  int colors[2][3];
  etc_average(in, mask, 0, flipped, colors[0]);
  etc_average(in, mask, 1, flipped, colors[1]);
  EtcBlock base = {etc_colors(colors) | (uint32_t)flipped, 0, 0};
  for (int part = 0; part < 2; part++) {
    EtcBlock best = base;
    for (int i = 0; i < 8; i++) {
      EtcBlock next = {base.high | (uint32_t)i << (part ? 2 : 5), base.low, base.score};
      for (int k = 0; k < 8; k++) {
        int x, y;
        etc_place(k, part, flipped, &x, &y);
        if (mask >> (x + 4 * y) & 1) {
          next.score += etc_choose(colors[part], in + (x + 4 * y) * 3, &next.low,
                                   y + x * 4, etc_modifiers[i]);
        }
      }
      if (!i || next.score < best.score) {
        best = next;
      }
    }
    base = best;
  }
  return base;
}

static void etc_encode(const uint8_t *in, uint32_t mask, uint8_t *out) {
  EtcBlock best = etc_try(in, mask, 0), flipped = etc_try(in, mask, 1);
  if (best.score > flipped.score) {
    best = flipped;
  }
  for (int i = 0; i < 4; i++) {
    out[i] = (uint8_t)(best.high >> (24 - i * 8));
    out[i + 4] = (uint8_t)(best.low >> (24 - i * 8));
  }
}

static int etc_side(int size) {
  return (size + 3) & ~3;
}

/* PIXEL is 3 bytes for RGB888 and 2 for RGB565, low byte first. Pixels past the right
 * and bottom edges keep what the block before them held. */
static void etc_encode_image(const uint8_t *in, int width, int height, int pixel,
                             uint8_t *out) {
  uint8_t block[48] = {0};
  for (int y = 0; y < height; y += 4) {
    for (int x = 0; x < width; x += 4, out += 8) {
      uint32_t mask = 0;
      for (int i = 0; i < 16; i++) {
        int px = x + i % 4, py = y + i / 4;
        if (px >= width || py >= height) {
          continue;
        }
        const uint8_t *from = in + (py * width + px) * pixel;
        mask |= 1u << i;
        if (pixel == 3) {
          memcpy(block + i * 3, from, 3);
        } else {
          int color = from[1] << 8 | from[0];
          block[i * 3] = (uint8_t)etc_widen(color >> 11, 5);
          block[i * 3 + 1] = (uint8_t)etc_widen(color >> 5, 6);
          block[i * 3 + 2] = (uint8_t)etc_widen(color, 5);
        }
      }
      etc_encode(block, mask, out);
    }
  }
}

static void etc_decode_image(const uint8_t *in, uint8_t *out, int width, int height,
                             int pixel) {
  uint8_t block[48];
  for (int y = 0; y < height; y += 4) {
    for (int x = 0; x < width; x += 4, in += 8) {
      etc_decode(in, block);
      for (int i = 0; i < 16; i++) {
        int px = x + i % 4, py = y + i / 4;
        if (px >= width || py >= height) {
          continue;
        }
        uint8_t *to = out + (py * width + px) * pixel, *from = block + i * 3;
        if (pixel == 3) {
          memcpy(to, from, 3);
        } else {
          int color = from[0] >> 3 << 11 | from[1] >> 2 << 5 | from[2] >> 3;
          to[0] = (uint8_t)color;
          to[1] = (uint8_t)(color >> 8);
        }
      }
    }
  }
}

static const uint8_t pkm_magic[8] = {'P', 'K', 'M', ' ', '1', '0', 0, 0};

static void pkm_write(uint8_t *at, int width, int height) {
  int sizes[4] = {etc_side(width), etc_side(height), width, height};
  memcpy(at, pkm_magic, 8);
  for (int i = 0; i < 4; i++) {
    at[8 + i * 2] = (uint8_t)(sizes[i] >> 8);
    at[9 + i * 2] = (uint8_t)sizes[i];
  }
}

static int pkm_number(const uint8_t *at, int offset) {
  return at[offset] << 8 | at[offset + 1];
}

static int pkm_valid(const uint8_t *at) {
  int wide = pkm_number(at, 8) - pkm_number(at, 12),
      high = pkm_number(at, 10) - pkm_number(at, 14);
  return !memcmp(at, pkm_magic, 8) && wide >= 0 && wide < 4 && high >= 0 && high < 4;
}
#endif
