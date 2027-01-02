#ifndef GDX_LZMA_OBJECTS_H
#define GDX_LZMA_OBJECTS_H
#include "lzma_decoder.h"
#include "lzma_encoder.h"

/* lz.OutWindow in ordinary fields and arrays. */
#define LZ_NAME "com.badlogic.gdx.utils.compression."

static void lz_bind_all(zx_value self, zx_value (*call)(zx_value, zx_value),
                        const char *const *names, int count) {
  for (int i = 0; i < count; i++) {
    u_set(self, names[i], u_bind(call, self, i, 0));
  }
}

static zx_value lz_zeros(int count) {
  if (count < 0) {
    lz_throw("NegativeArraySizeException", NULL);
  }
  return gdx_extend(zxv_array(), count, zxv_number(0));
}

enum { OW_CREATE, OW_STREAM, OW_RELEASE, OW_INIT, OW_FLUSH, OW_COPY, OW_PUT, OW_GET };

static void lz_window_flush(zx_value self) {
  double at = u_num(self, "_pos"), sent = u_num(self, "_streamPos");
  if (at == sent) {
    return;
  }
  zx_value stream = u_get(self, "_stream");
  if (u_is_null(stream)) {
    lz_throw("NullPointerException", NULL);
  }
  gdx_invoke(stream, "write",
             zxv_list(u_get(self, "_buffer"), zxv_number(sent), zxv_number(at - sent)));
  at = at >= u_num(self, "_windowSize") ? 0 : at;
  u_number(self, "_pos", at);
  u_number(self, "_streamPos", at);
}

static zx_value lz_window_at(zx_value self, int distance) {
  int at = (int)u_num(self, "_pos") - distance - 1;
  at += at < 0 ? (int)u_num(self, "_windowSize") : 0;
  if (u_is_null(u_get(self, "_buffer"))) {
    lz_throw("NullPointerException", NULL);
  }
  zx_value byte = u_at(u_get(self, "_buffer"), at);
  if (at < 0 || u_is_undefined(byte)) {
    lz_throw("ArrayIndexOutOfBoundsException", NULL);
  }
  return byte;
}

static void lz_window_put(zx_value self, zx_value byte) {
  double at = u_num(self, "_pos");
  if (u_is_null(u_get(self, "_buffer"))) {
    lz_throw("NullPointerException", NULL);
  }
  zxv_set(u_get(self, "_buffer"), zxv_number(at), byte);
  u_number(self, "_pos", at + 1);
  if (at + 1 >= u_num(self, "_windowSize")) {
    lz_window_flush(self);
  }
}

static zx_value lz_window_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case OW_CREATE:
    if (u_is_null(u_get(self, "_buffer")) ||
        u_num(self, "_windowSize") != u_int(args, 0)) {
      u_set(self, "_buffer", lz_zeros(u_int(args, 0)));
    }
    u_set(self, "_windowSize", first);
    u_number(self, "_pos", 0);
    u_number(self, "_streamPos", 0);
    break;
  case OW_STREAM:
    lz_window_flush(self);
    u_set(self, "_stream", first);
    break;
  case OW_RELEASE:
    lz_window_flush(self);
    u_set(self, "_stream", zxv_null());
    break;
  case OW_INIT:
    if (!zxv_truth(first)) {
      u_number(self, "_pos", 0);
      u_number(self, "_streamPos", 0);
    }
    break;
  case OW_FLUSH:
    lz_window_flush(self);
    break;
  case OW_COPY:
    for (int i = u_int(args, 1); i; i--) {
      lz_window_put(self, lz_window_at(self, u_int(args, 0)));
    }
    break;
  case OW_PUT:
    lz_window_put(self, first);
    break;
  case OW_GET:
    return lz_window_at(self, u_int(args, 0));
  }
  return zxv_undefined();
}

static zx_value lz_window_new(zx_value context, zx_value args) {
  zx_value self =
      zxv_record("_buffer", zxv_null(), "_stream", zxv_null(), "_pos", zxv_number(0));
  u_number(self, "_windowSize", 0);
  u_number(self, "_streamPos", 0);
  static const char *const names[] = {"Create",  "SetStream", "ReleaseStream",
                                      "Init",    "Flush",     "CopyBlock",
                                      "PutByte", "GetByte"};
  lz_bind_all(self, lz_window_call, names, u_count(names));
  return gdx_identify(self, LZ_NAME "lz.OutWindow");
}
#endif
