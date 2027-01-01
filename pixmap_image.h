#ifndef GDX_PIXMAP_IMAGE_H
#define GDX_PIXMAP_IMAGE_H
#include <png.h>
#include <jpeglib.h>

/* Decodes PNG, JPEG and BMP to 8 bits a channel. The number of channels, 1 to 4, is
 * also the pixmap format that the original gives the image. */
typedef struct {
  uint8_t *data, *pixels, *row;
  size_t size, at;
  int width, height, channels;
  png_structp png;
  png_infop info;
  struct jpeg_decompress_struct *jpeg;
} Picture;

/* The reason why the last image did not load. */
static zx_value picture_error;

/* Releases what reading needs, but not the pixels. */
static void picture_close(Picture *picture) {
  free(picture->row);
  free(picture->data);
  if (picture->png) {
    png_destroy_read_struct(&picture->png, &picture->info, NULL);
  }
  if (picture->jpeg) {
    jpeg_destroy_decompress(picture->jpeg);
  }
}

static void picture_fail(Picture *picture, const char *error) {
  picture_close(picture);
  free(picture->pixels);
  picture_error = zxv_string(error);
  pixmap_fail("IOException",
              zxv_concat(zxv_string("Error loading pixmap: "), picture_error),
              zxv_null());
}

static void picture_png_read(png_structp png, png_bytep out, size_t count) {
  Picture *source = png_get_io_ptr(png);
  if (count > source->size - source->at) {
    png_error(png, "The PNG data ends early");
  }
  memcpy(out, source->data + source->at, count);
  source->at += count;
}

static void picture_png_fail(png_structp png, png_const_charp message) {
  picture_fail(png_get_error_ptr(png), "Corrupt PNG");
}

static void picture_png_warn(png_structp png, png_const_charp message) {
}

static uint8_t *picture_memory(Picture *picture, size_t size) {
  uint8_t *data = calloc(size + 1, 1);
  if (!data) {
    picture_fail(picture, "Out of memory");
  }
  return data;
}

static void picture_allocate(Picture *out) {
  if ((double)out->width * out->height * out->channels > 1 << 30) {
    picture_fail(out, "Very large image (corrupt?)");
  }
  out->pixels = picture_memory(out, (size_t)out->width * out->height * out->channels);
}

static void picture_png(Picture *out) {
  png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, out, picture_png_fail,
                                           picture_png_warn);
  png_infop info = png_create_info_struct(png);
  out->png = png;
  out->info = info;
  png_set_read_fn(png, out, picture_png_read);
  png_read_info(png, info);
  png_set_expand(png);
  int passes = png_set_interlace_handling(png);
  png_read_update_info(png, info);
  out->width = png_get_image_width(png, info);
  out->height = png_get_image_height(png, info);
  out->channels = png_get_channels(png, info);
  int wide = png_get_bit_depth(png, info) == 16, step = out->width * out->channels;
  size_t bytes = png_get_rowbytes(png, info);
  picture_allocate(out);
  out->row = picture_memory(out, bytes * out->height);
  for (int pass = 0; pass < passes; pass++) {
    for (int y = 0; y < out->height; y++) {
      png_read_row(png, out->row + y * bytes, NULL);
    }
  }
  for (int y = 0; y < out->height; y++) {
    for (int i = 0; i < step; i++) {
      out->pixels[y * step + i] = out->row[y * bytes + (wide ? i * 2 : i)];
    }
  }
}

typedef struct {
  struct jpeg_error_mgr base;
  Picture *picture;
} PictureJpegError;

static void picture_jpeg_fail(j_common_ptr info) {
  picture_fail(((PictureJpegError *)info->err)->picture, "Corrupt JPEG");
}

static void picture_jpeg_warn(j_common_ptr info, int level) {
}

static void picture_jpeg(Picture *out) {
  struct jpeg_decompress_struct info;
  PictureJpegError errors;
  info.err = jpeg_std_error(&errors.base);
  errors.base.error_exit = picture_jpeg_fail;
  errors.base.emit_message = picture_jpeg_warn;
  errors.picture = out;
  jpeg_create_decompress(&info);
  out->jpeg = &info;
  jpeg_mem_src(&info, out->data, out->size);
  jpeg_read_header(&info, TRUE);
  jpeg_start_decompress(&info);
  int parts = info.output_components;
  out->width = info.output_width;
  out->height = info.output_height;
  out->channels = parts == 1 ? 1 : 3;
  out->row = picture_memory(out, (size_t)out->width * parts);
  picture_allocate(out);
  for (int y = 0; y < out->height; y++) {
    JSAMPROW line = out->row;
    jpeg_read_scanlines(&info, &line, 1);
    for (int i = 0; i < out->width * out->channels; i++) {
      int at = i / out->channels * parts, part = i % out->channels;
      uint8_t value = line[at + part];
      if (parts == 4) {
        value = (uint8_t)(value * line[at + 3] / 255);
      }
      out->pixels[y * out->width * out->channels + i] = value;
    }
  }
  out->jpeg = NULL;
  jpeg_destroy_decompress(&info);
}

static uint32_t picture_little(const uint8_t *data, int bytes) {
  uint32_t value = 0;
  for (int i = bytes; i--;) {
    value = value << 8 | data[i];
  }
  return value;
}

/* Uncompressed images with a palette of 256 colors, or with 24 or 32 bits a pixel. */
static void picture_bmp(Picture *out) {
  const uint8_t *data = out->data;
  uint32_t start = out->size < 54 ? 0 : picture_little(data + 10, 4);
  int depth = start ? (int)picture_little(data + 28, 2) : 0;
  int packing = start ? (int)picture_little(data + 30, 4) : 1;
  int height = start ? (int)picture_little(data + 22, 4) : 0, up = height > 0;
  out->width = start ? (int)picture_little(data + 18, 4) : 0;
  out->height = up ? height : -height;
  out->channels = depth == 32 ? 4 : 3;
  uint32_t palette = start ? 14 + picture_little(data + 14, 4) : 0;
  if ((depth != 8 && depth != 24 && depth != 32) || packing || out->width <= 0 ||
      out->height <= 0) {
    picture_fail(out, "Corrupt BMP");
  }
  picture_allocate(out);
  double row = floor((out->width * (double)depth + 31) / 32) * 4;
  if (start + row * out->height > out->size ||
      (depth == 8 && palette + 1024 > out->size)) {
    picture_fail(out, "Corrupt BMP");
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
}

/* Reads the file in the allocated DATA and releases it. */
static Picture picture_read(uint8_t *data, size_t size) {
  Picture picture = {.data = data, .size = size};
  if (size >= 8 && !memcmp(data, "\x89PNG\r\n\x1a\n", 8)) {
    picture_png(&picture);
  } else if (size >= 3 && data[0] == 255 && data[1] == 216 && data[2] == 255) {
    picture_jpeg(&picture);
  } else if (size >= 2 && data[0] == 'B' && data[1] == 'M') {
    picture_bmp(&picture);
  } else {
    picture_fail(&picture, "Image not of any known type, or corrupt");
  }
  picture_close(&picture);
  return picture;
}
#endif
