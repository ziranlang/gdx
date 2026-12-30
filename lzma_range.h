#ifndef GDX_LZMA_RANGE_H
#define GDX_LZMA_RANGE_H
#include <stdint.h>
#include <stdlib.h>

/* The range coder and bit trees of the LZMA SDK as libGDX 1.14.2 ships them
 * (Apache-2.0). Bit models are shorts in native memory, or the array of a program when
 * "fast" is NULL. */
enum { LZ_MODEL_BITS = 11, LZ_MODEL_TOTAL = 1 << 11, LZ_MODEL_SHIFT = 5 };

typedef struct {
  int64_t low, position;
  uint32_t range;
  int cache_size, cache;
  uint8_t *out;
  size_t used, room;
} LzOut;

typedef struct {
  uint32_t range, code;
} LzIn;

static int lz_prices[LZ_MODEL_TOTAL >> 2];

static void lz_throw(const char *name, const char *text) {
  zxv_throw(zxv_record("name", zxv_string(name), "message",
                       text ? zxv_string(text) : zxv_null(), "cause", zxv_null()));
}

static void lz_fill_prices(void) {
  for (int i = 8; i >= 0; i--) {
    int start = 1 << (8 - i), end = 1 << (9 - i);
    for (int j = start; j < end; j++) {
      lz_prices[j] = (i << 6) + (((end - j) << 6) >> (8 - i));
    }
  }
}

static int lz_price(int prob, int bit) {
  return lz_prices[(((prob - bit) ^ -bit) & (LZ_MODEL_TOTAL - 1)) >> 2];
}

static int lz_price0(int prob) {
  return lz_prices[prob >> 2];
}

static int lz_price1(int prob) {
  return lz_prices[(LZ_MODEL_TOTAL - prob) >> 2];
}

static int lz_model(const short *fast, zx_value slow, int index) {
  if (fast) {
    return fast[index];
  }
  if (index < 0 || index >= (int)zxv_length(slow)) {
    lz_throw("ArrayIndexOutOfBoundsException", NULL);
  }
  return u_int(slow, index);
}

static void lz_learn(short *fast, zx_value slow, int index, int prob, int bit) {
  prob = bit ? prob - (int)((uint32_t)prob >> LZ_MODEL_SHIFT)
             : prob + (int)((uint32_t)(LZ_MODEL_TOTAL - prob) >> LZ_MODEL_SHIFT);
  if (fast) {
    fast[index] = (short)prob;
  } else {
    zxv_set(slow, zxv_number(index), zxv_number((short)prob));
  }
}

static void lz_reset(short *models, int count) {
  while (count--) {
    models[count] = LZ_MODEL_TOTAL / 2;
  }
}

static void lz_put(LzOut *rc, int byte) {
  if (rc->used == rc->room) {
    size_t room = rc->room ? rc->room * 2 : 256;
    uint8_t *grown = realloc(rc->out, room);
    if (!grown) {
      lz_throw("OutOfMemoryError", NULL);
    }
    rc->out = grown;
    rc->room = room;
  }
  rc->out[rc->used++] = (uint8_t)byte;
}

static void lz_start(LzOut *rc) {
  rc->low = rc->position = 0;
  rc->range = 0xffffffffu;
  rc->cache_size = 1;
  rc->cache = 0;
}

static void lz_shift(LzOut *rc) {
  int carry = (int)(rc->low >> 32);
  if (carry || rc->low < 0xff000000LL) {
    int byte = rc->cache;
    rc->position += rc->cache_size;
    do {
      lz_put(rc, byte + carry);
      byte = 255;
    } while (--rc->cache_size);
    rc->cache = (int)((uint32_t)rc->low >> 24);
  }
  rc->cache_size++;
  rc->low = (rc->low & 0xffffff) << 8;
}

static void lz_widen(LzOut *rc) {
  if (!(rc->range >> 24)) {
    rc->range <<= 8;
    lz_shift(rc);
  }
}

static void lz_encode(LzOut *rc, short *fast, zx_value slow, int index, int bit) {
  int prob = lz_model(fast, slow, index);
  uint32_t bound = (rc->range >> LZ_MODEL_BITS) * (uint32_t)prob;
  if (bit) {
    rc->low += bound;
    rc->range -= bound;
  } else {
    rc->range = bound;
  }
  lz_learn(fast, slow, index, prob, bit != 0);
  lz_widen(rc);
}

static void lz_encode_direct(LzOut *rc, int value, int bits) {
  for (int i = bits - 1; i >= 0; i--) {
    rc->range >>= 1;
    if ((uint32_t)value >> i & 1) {
      rc->low += rc->range;
    }
    lz_widen(rc);
  }
}

static void lz_finish(LzOut *rc) {
  for (int i = 0; i < 5; i++) {
    lz_shift(rc);
  }
}

/* The end of the input reads as -1, which sets every bit. */
static uint32_t lz_next(zx_value stream) {
  if (u_is_null(stream) || u_is_undefined(stream)) {
    lz_throw("NullPointerException", NULL);
  }
  return (uint32_t)(int)zxv_as_number(gdx_invoke(stream, "read", zxv_array()));
}

static void lz_refill(LzIn *rc, zx_value stream) {
  if (!(rc->range >> 24)) {
    rc->code = (rc->code << 8) | lz_next(stream);
    rc->range <<= 8;
  }
}

static void lz_open(LzIn *rc, zx_value stream) {
  rc->code = 0;
  rc->range = 0xffffffffu;
  for (int i = 0; i < 5; i++) {
    rc->code = (rc->code << 8) | lz_next(stream);
  }
}

static int lz_decode(LzIn *rc, zx_value stream, short *fast, zx_value slow, int index) {
  int prob = lz_model(fast, slow, index);
  uint32_t bound = (rc->range >> LZ_MODEL_BITS) * (uint32_t)prob;
  int bit = rc->code >= bound;
  if (bit) {
    rc->range -= bound;
    rc->code -= bound;
  } else {
    rc->range = bound;
  }
  lz_learn(fast, slow, index, prob, bit);
  lz_refill(rc, stream);
  return bit;
}

static int lz_decode_direct(LzIn *rc, zx_value stream, int bits) {
  uint32_t result = 0;
  for (; bits; bits--) {
    rc->range >>= 1;
    uint32_t below = (rc->code - rc->range) >> 31;
    rc->code -= rc->range & (below - 1);
    result = (result << 1) | (1 - below);
    lz_refill(rc, stream);
  }
  return (int)result;
}

/* A bit tree reads from its highest bit, and a reversed one from its lowest. */
static void lz_tree_encode(LzOut *rc, short *fast, zx_value slow, int start, int levels,
                           int symbol, int reversed) {
  for (int i = 0, node = 1; i < levels; i++) {
    int bit = (int)((uint32_t)symbol >> (reversed ? i : levels - 1 - i)) & 1;
    lz_encode(rc, fast, slow, start + node, bit);
    node = node * 2 + bit;
  }
}

static int lz_tree_decode(LzIn *rc, zx_value stream, short *fast, zx_value slow,
                          int start, int levels, int reversed) {
  int symbol = 0, node = 1;
  for (int i = 0; i < levels; i++) {
    int bit = lz_decode(rc, stream, fast, slow, start + node);
    node = node * 2 + bit;
    symbol |= bit << i;
  }
  return reversed ? symbol : node - (1 << levels);
}

static int lz_tree_price(const short *fast, zx_value slow, int start, int levels,
                         int symbol, int reversed) {
  int price = 0;
  for (int i = 0, node = 1; i < levels; i++) {
    int bit = (int)((uint32_t)symbol >> (reversed ? i : levels - 1 - i)) & 1;
    price += lz_price(lz_model(fast, slow, start + node), bit);
    node = node * 2 + bit;
  }
  return price;
}
#endif
