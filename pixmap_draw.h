#ifndef GDX_PIXMAP_DRAW_H
#define GDX_PIXMAP_DRAW_H
#include <stdlib.h>
#include "nio_buffer.h"

/* The drawing of gdx2d from libGDX 1.14.2 (Apache-2.0). Pixels live in the storage of
 * the pixmap's ByteBuffer. A call copies the area that it can touch into C memory,
 * draws there, and stores the area again. */
enum {
  PIXELS_ALPHA = 1,
  PIXELS_LUMINANCE_ALPHA,
  PIXELS_RGB888,
  PIXELS_RGBA8888,
  PIXELS_RGB565,
  PIXELS_RGBA4444
};

typedef struct {
  uint8_t *data;
  int width, height, format, size, blend, scale;
  int left, top, right, bottom;
} Raster;

static int pixels_size(int format) {
  static const int sizes[] = {4, 1, 2, 3, 4, 2, 2};
  return format >= PIXELS_ALPHA && format <= PIXELS_RGBA4444 ? sizes[format] : 4;
}

static uint32_t pixels_channel(uint32_t value, int bits) {
  float top = (float)((1 << bits) - 1);
  return (uint32_t)((float)(value & ((1u << bits) - 1)) / top * 255);
}

static uint32_t pixels_encode(int format, uint32_t color) {
  uint32_t r = color >> 24, g = color >> 16 & 255, b = color >> 8 & 255,
           a = color & 255;
  switch (format) {
  case PIXELS_ALPHA:
    return a;
  case PIXELS_LUMINANCE_ALPHA:
    return ((uint32_t)(0.2126f * (float)r + 0.7152 * g + 0.0722 * b) & 255) << 8 | a;
  case PIXELS_RGB888:
    return color >> 8;
  case PIXELS_RGBA8888:
    return color;
  case PIXELS_RGB565:
    return r >> 3 << 11 | g >> 2 << 5 | b >> 3;
  case PIXELS_RGBA4444:
    return r >> 4 << 12 | g >> 4 << 8 | b >> 4 << 4 | a >> 4;
  }
  return 0;
}

static uint32_t pixels_decode(int format, uint32_t color) {
  switch (format) {
  case PIXELS_ALPHA:
    return (color & 255) | 0xffffff00u;
  case PIXELS_LUMINANCE_ALPHA:
    return (color & 0xff00) << 16 | (color & 0xff00) << 8 | (color & 0xffff);
  case PIXELS_RGB888:
    return color << 8 | 255;
  case PIXELS_RGBA8888:
    return color;
  case PIXELS_RGB565:
    return pixels_channel(color >> 11, 5) << 24 | pixels_channel(color >> 5, 6) << 16 |
           pixels_channel(color, 5) << 8 | 255;
  case PIXELS_RGBA4444:
    return pixels_channel(color >> 12, 4) << 24 | pixels_channel(color >> 8, 4) << 16 |
           pixels_channel(color >> 4, 4) << 8 | pixels_channel(color, 4);
  }
  return 0;
}

/* The two luminance bytes go in alpha first and come out luminance first, as they do
 * in the original on a little endian machine. */
static void pixels_put(uint8_t *at, int format, uint32_t color) {
  switch (pixels_size(format)) {
  case 1:
    at[0] = (uint8_t)color;
    break;
  case 2:
    at[0] = (uint8_t)color;
    at[1] = (uint8_t)(color >> 8);
    break;
  case 3:
    at[0] = (uint8_t)(color >> 16);
    at[1] = (uint8_t)(color >> 8);
    at[2] = (uint8_t)color;
    break;
  default:
    at[0] = (uint8_t)(color >> 24);
    at[1] = (uint8_t)(color >> 16);
    at[2] = (uint8_t)(color >> 8);
    at[3] = (uint8_t)color;
  }
}

static uint32_t pixels_take(const uint8_t *at, int format) {
  switch (pixels_size(format)) {
  case 1:
    return at[0];
  case 2:
    return format == PIXELS_LUMINANCE_ALPHA ? (uint32_t)at[0] << 8 | at[1]
                                            : (uint32_t)at[1] << 8 | at[0];
  case 3:
    return (uint32_t)at[0] << 16 | (uint32_t)at[1] << 8 | at[2];
  }
  return (uint32_t)at[0] << 24 | (uint32_t)at[1] << 16 | (uint32_t)at[2] << 8 | at[3];
}

static uint32_t pixels_blend(uint32_t from, uint32_t to) {
  uint32_t over = from & 255, under = to & 255;
  if (!over) {
    return to;
  }
  under -= under * over / 255;
  uint32_t alpha = under + over, result = alpha;
  for (int shift = 8; shift < 32; shift += 8) {
    result |= ((to >> shift & 255) * under + (from >> shift & 255) * over) / alpha
              << shift;
  }
  return result;
}

/* Copy the area between C memory and the buffer, four bytes at a time. */
static void raster_move(zx_value buffer, Raster *raster, int store) {
  zx_value view = nio_view(buffer), little = zxv_boolean(1);
  int base = u_num(buffer, "_base"),
      row = (raster->right - raster->left) * raster->size;
  for (int y = raster->top; y < raster->bottom; y++) {
    int at = base + (y * raster->width + raster->left) * raster->size, i = 0;
    uint8_t *data = raster->data + (y - raster->top) * row;
    for (; i + 4 <= row; i += 4) {
      zx_value place = zxv_number(at + i);
      if (store) {
        uint32_t word = (uint32_t)data[i] | (uint32_t)data[i + 1] << 8 |
                        (uint32_t)data[i + 2] << 16 | (uint32_t)data[i + 3] << 24;
        zxv_method3(view, "setUint32", place, zxv_number(word), little);
      } else {
        uint32_t word =
            (uint32_t)zxv_as_number(zxv_method2(view, "getUint32", place, little));
        for (int k = 0; k < 4; k++) {
          data[i + k] = (uint8_t)(word >> k * 8);
        }
      }
    }
    for (; i < row; i++) {
      zx_value place = zxv_number(at + i);
      if (store) {
        zxv_method2(view, "setUint8", place, zxv_number(data[i]));
      } else {
        data[i] = (uint8_t)zxv_as_number(zxv_method1(view, "getUint8", place));
      }
    }
  }
}

static void raster_describe(zx_value self, Raster *raster) {
  raster->width = u_num(self, "_width");
  raster->height = u_num(self, "_height");
  raster->format = u_num(self, "_format");
  raster->blend = u_num(self, "_blend");
  raster->scale = u_num(self, "_scale");
  raster->size = pixels_size(raster->format);
}

static int raster_limit(double value, int top) {
  return value < 0 ? 0 : value > top ? top : (int)value;
}

/* The whole image, or its part between two corners. */
static void raster_open(zx_value self, Raster *raster, double left, double top,
                        double right, double bottom) {
  raster_describe(self, raster);
  raster->left = raster_limit(left, raster->width);
  raster->top = raster_limit(top, raster->height);
  raster->right = raster_limit(right, raster->width);
  raster->bottom = raster_limit(bottom, raster->height);
  if (raster->right < raster->left) {
    raster->right = raster->left;
  }
  if (raster->bottom < raster->top) {
    raster->bottom = raster->top;
  }
  size_t size = (size_t)(raster->right - raster->left) *
                (size_t)(raster->bottom - raster->top) * (size_t)raster->size;
  raster->data = calloc(size + 1, 1);
  if (!raster->data) {
    nio_error("GdxRuntimeException",
              zxv_string("Unable to allocate memory for drawing"));
  }
  raster_move(u_get(self, "_pixels"), raster, 0);
}

static void raster_open_all(zx_value self, Raster *raster) {
  raster_open(self, raster, 0, 0, 1e9, 1e9);
}

static void raster_close(zx_value self, Raster *raster, int store) {
  if (store) {
    raster_move(u_get(self, "_pixels"), raster, 1);
  }
  free(raster->data);
}

static uint8_t *raster_place(const Raster *raster, int x, int y) {
  if (x < raster->left || y < raster->top || x >= raster->right ||
      y >= raster->bottom) {
    return NULL;
  }
  int row = raster->right - raster->left;
  return raster->data + ((y - raster->top) * row + x - raster->left) * raster->size;
}

static uint32_t raster_get(const Raster *raster, int x, int y) {
  const uint8_t *at = raster_place(raster, x, y);
  return at ? pixels_decode(raster->format, pixels_take(at, raster->format)) : 0;
}

static void raster_set(const Raster *raster, int x, int y, uint32_t color, int blend) {
  uint8_t *at = raster_place(raster, x, y);
  if (at) {
    if (blend) {
      color = pixels_blend(
          color, pixels_decode(raster->format, pixels_take(at, raster->format)));
    }
    pixels_put(at, raster->format, pixels_encode(raster->format, color));
  }
}

static void raster_draw(const Raster *raster, int x, int y, uint32_t color) {
  raster_set(raster, x, y, color, raster->blend);
}

static void raster_clear(const Raster *raster, uint32_t color) {
  color = pixels_encode(raster->format, color);
  if (raster->format == PIXELS_LUMINANCE_ALPHA) {
    color = (color & 255) << 8 | color >> 8;
  }
  int count = (raster->right - raster->left) * (raster->bottom - raster->top);
  for (int i = 0; i < count; i++) {
    pixels_put(raster->data + i * raster->size, raster->format, color);
  }
}

/* COUNT pixels in a row or a column between two places in any order. */
static void raster_span(const Raster *raster, int from, int to, int other, int down,
                        uint32_t color) {
  int end = down ? raster->height : raster->width;
  int side = down ? raster->width : raster->height;
  if (from > to) {
    int swap = from;
    from = to;
    to = swap;
  }
  if (other < 0 || other >= side || from >= end || to < 0) {
    return;
  }
  from = from < 0 ? 0 : from;
  to = to >= end ? end - 1 : to;
  for (int i = from; i <= to; i++) {
    raster_draw(raster, down ? other : i, down ? i : other, color);
  }
}

static void raster_row(const Raster *raster, int from, int to, int y, uint32_t color) {
  raster_span(raster, from, to, y, 0, color);
}

static void raster_line(const Raster *raster, int x, int y, int x2, int y2,
                        uint32_t color) {
  int dx = x2 - x, dy = y2 - y, step_x = dx < 0 ? -1 : 1, step_y = dy < 0 ? -1 : 1;
  dx = abs(dx) * 2;
  dy = abs(dy) * 2;
  raster_draw(raster, x, y, color);
  if (dx > dy) {
    int fraction = dy - (dx >> 1);
    while (x != x2) {
      if (fraction >= 0) {
        y += step_y;
        fraction -= dx;
      }
      x += step_x;
      fraction += dy;
      raster_draw(raster, x, y, color);
    }
    return;
  }
  int fraction = dx - (dy >> 1);
  while (y != y2) {
    if (fraction >= 0) {
      x += step_x;
      fraction -= dy;
    }
    y += step_y;
    fraction += dx;
    raster_draw(raster, x, y, color);
  }
}

/* The four corners belong to two lines, so a blended color covers them twice. */
static void raster_box(const Raster *raster, int x, int y, int width, int height,
                       uint32_t color) {
  int x2 = x + width - 1, y2 = y + height - 1;
  raster_row(raster, x, x2, y, color);
  raster_row(raster, x, x2, y2, color);
  raster_span(raster, y, y2, x, 1, color);
  raster_span(raster, y, y2, x2, 1, color);
}

/* An outline of a circle always replaces the pixels, also when blending is on. */
static void raster_ring(const Raster *raster, int cx, int cy, int radius,
                        uint32_t color) {
  int x = 0, y = radius, p = (5 - radius * 4) / 4;
  while (1) {
    if (!x || x <= y) {
      for (int i = 0; i < 4; i++) {
        int sx = i & 1 ? -1 : 1, sy = i & 2 ? -1 : 1;
        raster_set(raster, cx + sx * x, cy + sy * y, color, 0);
        raster_set(raster, cx + sx * y, cy + sy * x, color, 0);
      }
    }
    if (x >= y) {
      break;
    }
    x++;
    if (p < 0) {
      p += 2 * x + 1;
    } else {
      y--;
      p += 2 * (x - y) + 1;
    }
  }
}

static void raster_disc(const Raster *raster, int cx, int cy, int radius,
                        uint32_t color) {
  int f = 1 - radius, step_x = 1, step_y = -2 * radius, x = 0, y = radius;
  raster_row(raster, cx, cx, cy + radius, color);
  raster_row(raster, cx, cx, cy - radius, color);
  raster_row(raster, cx - radius, cx + radius, cy, color);
  while (x < y) {
    if (f >= 0) {
      y--;
      step_y += 2;
      f += step_y;
    }
    x++;
    step_x += 2;
    f += step_x;
    raster_row(raster, cx - x, cx + x, cy + y, color);
    raster_row(raster, cx - x, cx + x, cy - y, color);
    raster_row(raster, cx - y, cx + y, cy + x, color);
    raster_row(raster, cx - y, cx + y, cy - x, color);
  }
}

/* A row without a positive width still covers its ends, like a line drawn backwards. */
static void raster_rectangle(const Raster *raster, int x, int y, int width, int height,
                             uint32_t color) {
  for (int row = y < 0 ? 0 : y; row < y + height && row < raster->height; row++) {
    raster_row(raster, x, x + width - 1, row, color);
  }
}

typedef struct {
  int x1, y1, x2, y2;
} RasterEdge;

static RasterEdge raster_edge(int x1, int y1, int x2, int y2) {
  RasterEdge up = {x2, y2, x1, y1}, down = {x1, y1, x2, y2};
  return y2 > y1 ? down : up;
}

static void raster_swap(RasterEdge *edges, int a, int b) {
  RasterEdge keep = edges[a];
  edges[a] = edges[b];
  edges[b] = keep;
}

static int raster_edge_x(const RasterEdge *edge, int y) {
  float slope = (float)(edge->x1 - edge->x2) / (float)(edge->y2 - edge->y1);
  return (int)((float)edge->x2 + slope * (float)(edge->y2 - y) + 0.5);
}

/* Fill between the longest edge and the others. An edge that ends above the image runs
 * on to its last row, because the original compares that end without a sign. */
static void raster_triangle(const Raster *raster, const int *p, uint32_t color) {
  if ((p[2] - p[0]) * (p[5] - p[1]) == (p[4] - p[0]) * (p[3] - p[1])) {
    return;
  }
  RasterEdge edges[3] = {raster_edge(p[0], p[1], p[2], p[3]),
                         raster_edge(p[0], p[1], p[4], p[5]),
                         raster_edge(p[2], p[3], p[4], p[5])};
  int lengths[3];
  for (int i = 0; i < 3; i++) {
    lengths[i] = edges[i].y2 - edges[i].y1;
  }
  if (lengths[1] >= lengths[0] && lengths[1] >= lengths[2]) {
    raster_swap(edges, 0, 1);
    lengths[1] = lengths[0];
  } else if (lengths[2] >= lengths[0] && lengths[2] >= lengths[1]) {
    raster_swap(edges, 0, 2);
    lengths[2] = lengths[0];
  }
  if (lengths[2] > lengths[1]) {
    raster_swap(edges, 1, 2);
  }
  for (int i = 1; i < 3; i++) {
    if (i == 2 && edges[2].y2 <= edges[2].y1) {
      break;
    }
    int from = edges[i].y1 > 0 ? edges[i].y1 : 0, last = raster->height - 1;
    int to = edges[i].y2 >= 0 && edges[i].y2 < last ? edges[i].y2 : last;
    for (int y = from; y <= to; y++) {
      raster_row(raster, raster_edge_x(&edges[0], y), raster_edge_x(&edges[i], y), y,
                 color);
    }
  }
}

typedef struct {
  int x, y;
  uint32_t width, height;
} RasterArea;

/* Copy pixels one to one. The original counts from the source corner without a sign, so
 * an area that starts left of or above the source copies nothing. */
static void raster_copy(const Raster *from, const Raster *to, RasterArea area, int x,
                        int y) {
  for (int sy = area.y, dy = y; (uint32_t)sy < (uint32_t)area.y + area.height;
       sy++, dy++) {
    if (sy < 0 || dy < 0) {
      continue;
    }
    if (sy >= from->height || dy >= to->height) {
      break;
    }
    for (int sx = area.x, dx = x; (uint32_t)sx < (uint32_t)area.x + area.width;
         sx++, dx++) {
      if (sx < 0 || dx < 0) {
        continue;
      }
      if (sx >= from->width || dx >= to->width) {
        break;
      }
      raster_draw(to, dx, dy, raster_get(from, sx, sy));
    }
  }
}

static uint32_t raster_mix(const Raster *from, RasterArea area, int x, int y, float fx,
                           float fy) {
  uint32_t colors[4];
  int wide = (uint32_t)(x + 1) < area.width, high = (uint32_t)(y + 1) < area.height;
  colors[0] = raster_get(from, x, y);
  colors[1] = wide ? raster_get(from, x + 1, y) : colors[0];
  colors[2] = high ? raster_get(from, x, y + 1) : colors[0];
  colors[3] = wide && high ? raster_get(from, x + 1, y + 1) : colors[0];
  float weights[4] = {(1 - fx) * (1 - fy), fx * (1 - fy), (1 - fx) * fy, fx * fy};
  uint32_t result = 0;
  for (int shift = 0; shift < 32; shift += 8) {
    float sum = 0;
    for (int i = 0; i < 4; i++) {
      sum += (float)(colors[i] >> shift & 255) * weights[i];
    }
    result |= ((uint32_t)sum & 255) << shift;
  }
  return result;
}

static void raster_stretch(const Raster *from, const Raster *to, RasterArea area,
                           RasterArea place) {
  if (!place.width || !place.height) {
    return;
  }
  int smooth = to->scale != 0;
  uint32_t step_x = (area.width << 16) / place.width + 1,
           step_y = (area.height << 16) / place.height + 1;
  float ratio_x = ((float)area.width - 1) / (float)place.width,
        ratio_y = ((float)area.height - 1) / (float)place.height;
  for (int i = 0; (uint32_t)i < place.height; i++) {
    int sy = smooth ? (int)((float)i * ratio_y) + area.y
                    : (int)((uint32_t)i * step_y >> 16) + area.y;
    int dy = i + place.y;
    float fy = (ratio_y * (float)i + (float)area.y) - (float)sy;
    if (sy < 0 || dy < 0) {
      continue;
    }
    if (sy >= from->height || dy >= to->height) {
      break;
    }
    for (int j = 0; (uint32_t)j < place.width; j++) {
      int sx = smooth ? (int)((float)j * ratio_x) + area.x
                      : (int)((uint32_t)j * step_x >> 16) + area.x;
      int dx = j + place.x;
      float fx = (ratio_x * (float)j + (float)area.x) - (float)sx;
      if (sx < 0 || dx < 0) {
        continue;
      }
      if (sx >= from->width || dx >= to->width) {
        break;
      }
      raster_draw(to, dx, dy,
                  smooth ? raster_mix(from, area, sx, sy, fx, fy)
                         : raster_get(from, sx, sy));
    }
  }
}
#endif
