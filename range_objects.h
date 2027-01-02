#ifndef GDX_RANGE_OBJECTS_H
#define GDX_RANGE_OBJECTS_H
#include "lzma_range.h"

/* The range coder classes that a program can hold. Their state is in ordinary fields
 * and arrays, and each call takes it into native memory and back. */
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

static zx_value lz_init_models(zx_value context, zx_value args) {
  zx_value models = u_at(args, 0);
  for (int i = 0, n = zxv_length(models); i < n; i++) {
    zxv_set(models, zxv_number(i), zxv_number(LZ_MODEL_TOTAL / 2));
  }
  return zxv_undefined();
}

/* rangecoder.Encoder */
enum {
  RC_STREAM,
  RC_RELEASE,
  RC_INIT,
  RC_FLUSH_DATA,
  RC_FLUSH,
  RC_SHIFT,
  RC_DIRECT,
  RC_SIZE,
  RC_ENCODE
};

static LzOut lz_out_load(zx_value self) {
  LzOut rc = {0};
  rc.low = (int64_t)u_num(self, "Low");
  rc.position = (int64_t)u_num(self, "_position");
  rc.range = (uint32_t)gdx_i32(u_num(self, "Range"));
  rc.cache_size = u_num(self, "_cacheSize");
  rc.cache = u_num(self, "_cache");
  return rc;
}

static void lz_out_store(zx_value self, LzOut *rc) {
  u_number(self, "Low", (double)rc->low);
  u_number(self, "_position", (double)rc->position);
  u_number(self, "Range", (int32_t)rc->range);
  u_number(self, "_cacheSize", rc->cache_size);
  u_number(self, "_cache", rc->cache);
  zx_value bytes = zxv_array(), stream = u_get(self, "Stream");
  for (size_t i = 0; i < rc->used; i++) {
    u_push(bytes, zxv_number(rc->out[i]));
  }
  free(rc->out);
  int count = zxv_length(bytes);
  if (count && u_is_null(stream)) {
    lz_throw("NullPointerException", NULL);
  }
  for (int i = 0; i < count; i++) {
    gdx_invoke(stream, "write", zxv_list(u_at(bytes, i)));
  }
}

static zx_value lz_out_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == RC_STREAM || op == RC_RELEASE) {
    u_set(self, "Stream", op == RC_STREAM ? u_at(args, 0) : zxv_null());
    return zxv_undefined();
  }
  if (op == RC_FLUSH) {
    if (u_is_null(u_get(self, "Stream"))) {
      lz_throw("NullPointerException", NULL);
    }
    gdx_invoke(u_get(self, "Stream"), "flush", zxv_array());
    return zxv_undefined();
  }
  LzOut rc = lz_out_load(self);
  switch (op) {
  case RC_INIT:
    lz_start(&rc);
    break;
  case RC_FLUSH_DATA:
    lz_finish(&rc);
    break;
  case RC_SHIFT:
    lz_shift(&rc);
    break;
  case RC_DIRECT:
    lz_encode_direct(&rc, u_int(args, 0), u_int(args, 1));
    break;
  case RC_SIZE:
    return zxv_number((double)(rc.cache_size + rc.position + 4));
  case RC_ENCODE:
    lz_encode(&rc, NULL, u_at(args, 0), u_int(args, 1), u_int(args, 2));
    break;
  }
  lz_out_store(self, &rc);
  return zxv_undefined();
}

static zx_value lz_out_new(zx_value context, zx_value args) {
  zx_value zero = zxv_number(0);
  zx_value self = zxv_record("Stream", zxv_null(), "Low", zero, "Range", zero);
  u_number(self, "_cacheSize", 0);
  u_number(self, "_cache", 0);
  u_number(self, "_position", 0);
  static const char *const names[] = {
      "SetStream",        "ReleaseStream",       "Init",
      "FlushData",        "FlushStream",         "ShiftLow",
      "EncodeDirectBits", "GetProcessedSizeAdd", "Encode"};
  lz_bind_all(self, lz_out_call, names, u_count(names));
  return gdx_identify(self, LZ_NAME "rangecoder.Encoder");
}

static zx_value lz_price_call(zx_value op, zx_value args) {
  int prob = u_int(args, 0), kind = zxv_as_number(op);
  if (kind && (prob < kind - 1 || prob >= LZ_MODEL_TOTAL + kind - 1)) {
    lz_throw("ArrayIndexOutOfBoundsException", NULL);
  }
  return zxv_number(kind == 1   ? lz_price0(prob)
                    : kind == 2 ? lz_price1(prob)
                                : lz_price(prob, u_int(args, 1)));
}

static zx_value lz_out_class(void) {
  zx_value type = gdx_register(zxv_bind(lz_out_new, zxv_null()),
                               LZ_NAME "rangecoder.Encoder", GDX_DEFAULT_CTOR, NULL);
  static const char *const names[] = {"GetPrice", "GetPrice0", "GetPrice1"};
  for (int i = 0; i < 3; i++) {
    u_set(type, names[i], zxv_bind(lz_price_call, zxv_number(i)));
  }
  u_set(type, "InitBitModels", zxv_bind(lz_init_models, zxv_null()));
  u_number(type, "kNumBitPriceShiftBits", 6);
  return type;
}

/* rangecoder.Decoder */
enum { RD_STREAM, RD_RELEASE, RD_INIT, RD_DIRECT, RD_BIT };

static LzIn lz_in_load(zx_value self) {
  LzIn rc = {(uint32_t)gdx_i32(u_num(self, "Range")),
             (uint32_t)gdx_i32(u_num(self, "Code"))};
  return rc;
}

static void lz_in_store(zx_value self, const LzIn *rc) {
  u_number(self, "Range", (int32_t)rc->range);
  u_number(self, "Code", (int32_t)rc->code);
}

static zx_value lz_in_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), stream = u_get(self, "Stream"),
           result = zxv_undefined();
  int op = u_int(binding, 1);
  if (op == RD_STREAM || op == RD_RELEASE) {
    u_set(self, "Stream", op == RD_STREAM ? u_at(args, 0) : zxv_null());
    return result;
  }
  LzIn rc = lz_in_load(self);
  if (op == RD_INIT) {
    lz_open(&rc, stream);
  } else {
    result = zxv_number(
        op == RD_BIT ? lz_decode(&rc, stream, NULL, u_at(args, 0), u_int(args, 1))
                     : lz_decode_direct(&rc, stream, u_int(args, 0)));
  }
  lz_in_store(self, &rc);
  return result;
}

static zx_value lz_in_new(zx_value context, zx_value args) {
  zx_value self =
      zxv_record("Stream", zxv_null(), "Range", zxv_number(0), "Code", zxv_number(0));
  static const char *const names[] = {"SetStream", "ReleaseStream", "Init",
                                      "DecodeDirectBits", "DecodeBit"};
  lz_bind_all(self, lz_in_call, names, u_count(names));
  return gdx_identify(self, LZ_NAME "rangecoder.Decoder");
}

static zx_value lz_in_class(void) {
  zx_value type = gdx_register(zxv_bind(lz_in_new, zxv_null()),
                               LZ_NAME "rangecoder.Decoder", GDX_DEFAULT_CTOR, NULL);
  u_set(type, "InitBitModels", zxv_bind(lz_init_models, zxv_null()));
  return type;
}

/* BitTreeEncoder and BitTreeDecoder */
enum { BT_INIT, BT_CODE, BT_REVERSE, BT_PRICE, BT_REVERSE_PRICE };

static void lz_put_symbol(zx_value coder, zx_value models, int start, int levels,
                          int symbol, int reversed) {
  LzOut rc = lz_out_load(coder);
  lz_tree_encode(&rc, NULL, models, start, levels, symbol, reversed);
  lz_out_store(coder, &rc);
}

static zx_value lz_get_symbol(zx_value coder, zx_value models, int start, int levels,
                              int reversed) {
  LzIn rc = lz_in_load(coder);
  int symbol = lz_tree_decode(&rc, u_get(coder, "Stream"), NULL, models, start, levels,
                              reversed);
  lz_in_store(coder, &rc);
  return zxv_number(symbol);
}

static zx_value lz_bits_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), models = u_get(self, "Models");
  int op = u_int(binding, 1), levels = u_num(self, "NumBitLevels");
  if (op == BT_INIT) {
    return lz_init_models(zxv_null(), zxv_list(models));
  }
  if (op >= BT_PRICE) {
    return zxv_number(
        lz_tree_price(NULL, models, 0, levels, u_int(args, 0), op == BT_REVERSE_PRICE));
  }
  if (zxv_truth(u_at(binding, 2))) {
    return lz_get_symbol(u_at(args, 0), models, 0, levels, op == BT_REVERSE);
  }
  lz_put_symbol(u_at(args, 0), models, 0, levels, u_int(args, 1), op == BT_REVERSE);
  return zxv_undefined();
}

static zx_value lz_bits_new(zx_value decoder, zx_value args) {
  int decode = zxv_truth(decoder), levels = u_int(args, 0);
  zx_value self = zxv_record("NumBitLevels", zxv_number(levels), "Models",
                             lz_zeros((int)(1u << (levels & 31))));
  static const char *const names[][5] = {
      {"Init", "Encode", "ReverseEncode", "GetPrice", "ReverseGetPrice"},
      {"Init", "Decode", "ReverseDecode"}};
  zx_value methods;
  if (gdx_class(self, "lz_bits", decode, &methods)) {
    for (int i = 0; i < (decode ? 3 : 5); i++) {
      gdx_share(methods, names[decode][i], lz_bits_call, i, decode);
    }
    gdx_identify(methods, decode ? LZ_NAME "rangecoder.BitTreeDecoder"
                                 : LZ_NAME "rangecoder.BitTreeEncoder");
  }

  return self;
}

static zx_value lz_bits_static(zx_value op, zx_value args) {
  zx_value models = u_at(args, 0);
  int start = u_int(args, 1);
  switch ((int)zxv_as_number(op)) {
  case BT_CODE:
    return lz_get_symbol(u_at(args, 2), models, start, u_int(args, 3), 1);
  case BT_REVERSE:
    lz_put_symbol(u_at(args, 2), models, start, u_int(args, 3), u_int(args, 4), 1);
    return zxv_undefined();
  }
  return zxv_number(
      lz_tree_price(NULL, models, start, u_int(args, 2), u_int(args, 3), 1));
}

static zx_value lz_bits_class(int decode) {
  zx_value type = gdx_register(zxv_bind(lz_bits_new, zxv_number(decode)),
                               decode ? LZ_NAME "rangecoder.BitTreeDecoder"
                                      : LZ_NAME "rangecoder.BitTreeEncoder",
                               0, NULL);
  if (decode) {
    u_set(type, "ReverseDecode", zxv_bind(lz_bits_static, zxv_number(BT_CODE)));
  } else {
    u_set(type, "ReverseEncode", zxv_bind(lz_bits_static, zxv_number(BT_REVERSE)));
    u_set(type, "ReverseGetPrice",
          zxv_bind(lz_bits_static, zxv_number(BT_REVERSE_PRICE)));
  }
  return type;
}
#endif
