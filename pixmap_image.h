#ifndef GDX_PIXMAP_IMAGE_H
#define GDX_PIXMAP_IMAGE_H
#include <png.h>
#include <jpeglib.h>

/* Decodes PNG, JPEG and BMP to 8 bits a channel. The number of channels, 1 to 4, is
 * also the pixmap format that the original gives the image. */
typedef struct {
  uint8_t *pixels;
  int width, height, channels;
} Picture;

typedef struct {
  const uint8_t *data;
  size_t size, at;
} PictureBytes;

static void picture_png_read(png_structp png, png_bytep out, size_t count) {
  PictureBytes *source = png_get_io_ptr(png);
  if (count > source->size - source->at) {
    png_error(png, "The PNG data ends early");
  }
  memcpy(out, source->data + source->at, count);
  source->at += count;
}

static void picture_png_fail(png_structp png, png_const_charp message) {
  *(const char **)png_get_error_ptr(png) = "Corrupt PNG";
  png_longjmp(png, 1);
}

static void picture_png_warn(png_structp png, png_const_charp message) {
}

static int picture_allocate(Picture *out, const char **error) {
  if ((double)out->width * out->height * out->channels > 1 << 30) {
    *error = "Very large image (corrupt?)";
    return 0;
  }
  out->pixels = calloc((size_t)out->width * out->height * out->channels + 1, 1);
  if (!out->pixels) {
    *error = "Out of memory";
  }
  return out->pixels != NULL;
}

static int picture_png(PictureBytes *source, Picture *out, const char **error) {
  png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, (void *)error,
                                           picture_png_fail, picture_png_warn);
  png_infop info = png_create_info_struct(png);
  uint8_t *volatile row = NULL;
  volatile int done = 0;
  if (!setjmp(png_jmpbuf(png))) {
    png_set_read_fn(png, source, picture_png_read);
    png_read_info(png, info);
    png_set_expand(png);
    int passes = png_set_interlace_handling(png);
    png_read_update_info(png, info);
    out->width = png_get_image_width(png, info);
    out->height = png_get_image_height(png, info);
    out->channels = png_get_channels(png, info);
    int wide = png_get_bit_depth(png, info) == 16, step = out->width * out->channels;
    size_t bytes = png_get_rowbytes(png, info);
    if (picture_allocate(out, error) && (row = calloc(bytes + 1, out->height))) {
      for (int pass = 0; pass < passes; pass++) {
        for (int y = 0; y < out->height; y++) {
          png_read_row(png, row + y * bytes, NULL);
        }
      }
      for (int y = 0; y < out->height; y++) {
        for (int i = 0; i < step; i++) {
          out->pixels[y * step + i] = row[y * bytes + (wide ? i * 2 : i)];
        }
      }
      done = 1;
    }
  }
  free(row);
  png_destroy_read_struct(&png, &info, NULL);
  return done;
}

typedef struct {
  struct jpeg_error_mgr base;
  jmp_buf jump;
} PictureJpegError;

static void picture_jpeg_fail(j_common_ptr info) {
  longjmp(((PictureJpegError *)info->err)->jump, 1);
}

static void picture_jpeg_warn(j_common_ptr info, int level) {
}

static int picture_jpeg(PictureBytes *source, Picture *out, const char **error) {
  struct jpeg_decompress_struct info;
  PictureJpegError errors;
  uint8_t *volatile row = NULL;
  volatile int done = 0;
  info.err = jpeg_std_error(&errors.base);
  errors.base.error_exit = picture_jpeg_fail;
  errors.base.emit_message = picture_jpeg_warn;
  jpeg_create_decompress(&info);
  if (!setjmp(errors.jump)) {
    jpeg_mem_src(&info, source->data, source->size);
    jpeg_read_header(&info, TRUE);
    jpeg_start_decompress(&info);
    int parts = info.output_components;
    out->width = info.output_width;
    out->height = info.output_height;
    out->channels = parts == 1 ? 1 : 3;
    row = calloc((size_t)out->width * parts + 1, 1);
    if (row && picture_allocate(out, error)) {
      for (int y = 0; y < out->height; y++) {
        JSAMPROW line = row;
        jpeg_read_scanlines(&info, &line, 1);
        for (int i = 0; i < out->width * out->channels; i++) {
          int at = i / out->channels * parts, part = i % out->channels;
          uint8_t value = row[at + part];
          if (parts == 4) {
            value = (uint8_t)(value * row[at + 3] / 255);
          }
          out->pixels[y * out->width * out->channels + i] = value;
        }
      }
      done = 1;
    }
  } else {
    *error = "Corrupt JPEG";
  }
  free(row);
  jpeg_destroy_decompress(&info);
  return done;
}

static uint32_t picture_little(const uint8_t *data, int bytes) {
  uint32_t value = 0;
  for (int i = bytes; i--;) {
    value = value << 8 | data[i];
  }
  return value;
}

/* Uncompressed images with a palette of 256 colors, or with 24 or 32 bits a pixel. */
static int picture_bmp(PictureBytes *source, Picture *out, const char **error) {
  const uint8_t *data = source->data;
  uint32_t start = source->size < 54 ? 0 : picture_little(data + 10, 4);
  int depth = start ? (int)picture_little(data + 28, 2) : 0;
  int packing = start ? (int)picture_little(data + 30, 4) : 1;
  int height = start ? (int)picture_little(data + 22, 4) : 0, up = height > 0;
  out->width = start ? (int)picture_little(data + 18, 4) : 0;
  out->height = up ? height : -height;
  out->channels = depth == 32 ? 4 : 3;
  uint32_t palette = start ? 14 + picture_little(data + 14, 4) : 0;
  if ((depth != 8 && depth != 24 && depth != 32) || packing || out->width <= 0 ||
      out->height <= 0) {
    *error = "Corrupt BMP";
    return 0;
  }
  if (!picture_allocate(out, error)) {
    return 0;
  }
  double row = floor((out->width * (double)depth + 31) / 32) * 4;
  if (start + row * out->height > source->size ||
      (depth == 8 && palette + 1024 > source->size)) {
    *error = "Corrupt BMP";
    return 0;
  }
  int seen = 0;
  for (int y = 0; y < out->height; y++) {
    const uint8_t *line =
        data + start + (size_t)(up ? out->height - 1 - y : y) * (size_t)row;
    for (int x = 0; x < out->width; x++) {
      const uint8_t *from =
          depth == 8 ? data + palette + line[x] * 4 : line + x * (depth / 8);
      uint8_t *to = out->pixels + (y * out->width + x) * out->channels;
      to[0] = from[2];
      to[1] = from[1];
      to[2] = from[0];
      if (depth == 32) {
        seen |= to[3] = from[3];
      }
    }
  }
  for (int i = 3; depth == 32 && !seen && i < out->width * out->height * 4; i += 4) {
    out->pixels[i] = 255;
  }
  return 1;
}

static int picture_read(const uint8_t *data, size_t size, Picture *out,
                        const char **error) {
  PictureBytes source = {data, size, 0};
  if (size >= 8 && !memcmp(data, "\x89PNG\r\n\x1a\n", 8)) {
    return picture_png(&source, out, error);
  }
  if (size >= 3 && data[0] == 255 && data[1] == 216 && data[2] == 255) {
    return picture_jpeg(&source, out, error);
  }
  if (size >= 2 && data[0] == 'B' && data[1] == 'M') {
    return picture_bmp(&source, out, error);
  }
  *error = "Image not of any known type, or corrupt";
  return 0;
}
#endif
