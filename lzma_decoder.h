#ifndef GDX_LZMA_DECODER_H
#define GDX_LZMA_DECODER_H
#include "lzma_range.h"

/* The LZMA decoder. It reads its input byte by byte, so that whatever follows the
 * compressed data stays in the stream. */
typedef struct {
  short choice[2], low[16][8], mid[16][8], high[256];
} LzLengthModels;

typedef struct {
  LzIn rc;
  int lc, lp, pb, dictionary;
  short match[12 << 4], rep0_long[12 << 4];
  short rep[12], rep_g0[12], rep_g1[12], rep_g2[12];
  short slots[4][64], positions[128], align[16];
  short *literals;
  LzLengthModels lengths, rep_lengths;
  uint8_t *window;
  int window_size, at, sent;
} LzDecoder;

enum { LZ_SEND = 1 << 15 };

/* The window goes out when it is full, and what is left of it at the end. */
static void lz_send(LzDecoder *d, zx_value stream) {
  while (d->sent < d->at) {
    int count = d->at - d->sent < LZ_SEND ? d->at - d->sent : LZ_SEND;
    zx_value bytes = zxv_array();
    for (int i = 0; i < count; i++) {
      u_push(bytes, zxv_number((signed char)d->window[d->sent + i]));
    }
    gdx_invoke(stream, "write", zxv_list(bytes, zxv_number(0), zxv_number(count)));
    d->sent += count;
  }
  if (d->at >= d->window_size) {
    d->at = 0;
  }
  d->sent = d->at;
}

static void lz_emit(LzDecoder *d, zx_value stream, int byte) {
  d->window[d->at++] = (uint8_t)byte;
  if (d->at >= d->window_size) {
    lz_send(d, stream);
  }
}

static int lz_seen(const LzDecoder *d, int distance) {
  int at = d->at - distance - 1;
  return d->window[at < 0 ? at + d->window_size : at];
}

static int lz_read_length(LzDecoder *d, zx_value in, LzLengthModels *models,
                          int pos_state) {
  zx_value none = zxv_null();
  if (!lz_decode(&d->rc, in, models->choice, none, 0)) {
    return 2 + lz_tree_decode(&d->rc, in, models->low[pos_state], none, 0, 3, 0);
  }
  if (!lz_decode(&d->rc, in, models->choice, none, 1)) {
    return 10 + lz_tree_decode(&d->rc, in, models->mid[pos_state], none, 0, 3, 0);
  }
  return 18 + lz_tree_decode(&d->rc, in, models->high, none, 0, 8, 0);
}

static int lz_read_literal(LzDecoder *d, zx_value in, int position, int previous,
                           int state, int distance) {
  short *models = d->literals + 0x300 * (((position & ((1 << d->lp) - 1)) << d->lc) +
                                         (previous >> (8 - d->lc)));
  int node = 1, matched = state >= 7, other = matched ? lz_seen(d, distance) : 0;
  while (node < 256) {
    int index = node, expected = other >> 7 & 1;
    if (matched) {
      index += (1 + expected) << 8;
      other <<= 1;
    }
    int bit = lz_decode(&d->rc, in, models, zxv_null(), index);
    matched = matched && bit == expected;
    node = node * 2 | bit;
  }
  return node & 255;
}

/* The distance of a new match: -1 for an end marker, and below that for bad data. */
static int lz_read_distance(LzDecoder *d, zx_value in, int length) {
  zx_value none = zxv_null();
  int kind = length < 6 ? length - 2 : 3;
  int slot = lz_tree_decode(&d->rc, in, d->slots[kind], none, 0, 6, 0);
  if (slot < 4) {
    return slot;
  }
  int bits = (slot >> 1) - 1;
  uint32_t base = (2u | (uint32_t)(slot & 1)) << bits;
  if (slot < 14) {
    return (int)base +
           lz_tree_decode(&d->rc, in, d->positions, none, (int)base - slot, bits, 1);
  }
  base += (uint32_t)lz_decode_direct(&d->rc, in, bits - 4) << 4;
  return (int)(base + (uint32_t)lz_tree_decode(&d->rc, in, d->align, none, 0, 4, 1));
}

static void lz_decoder_reset(LzDecoder *d) {
  LzLengthModels *lengths[] = {&d->lengths, &d->rep_lengths};
  for (int i = 0; i < 2; i++) {
    lz_reset(lengths[i]->choice, 2);
    lz_reset(lengths[i]->low[0], 128);
    lz_reset(lengths[i]->mid[0], 128);
    lz_reset(lengths[i]->high, 256);
  }
  lz_reset(d->match, 12 << 4);
  lz_reset(d->rep0_long, 12 << 4);
  lz_reset(d->rep, 12);
  lz_reset(d->rep_g0, 12);
  lz_reset(d->rep_g1, 12);
  lz_reset(d->rep_g2, 12);
  lz_reset(d->slots[0], 256);
  lz_reset(d->positions, 128);
  lz_reset(d->align, 16);
  lz_reset(d->literals, 0x300 << (d->lc + d->lp));
}

/* Returns 0 for bad data, and then the end of the window is not written. */
static int lz_decode_all(LzDecoder *d, zx_value in, zx_value out, double size) {
  zx_value none = zxv_null();
  int state = 0, reps[4] = {0}, previous = 0,
      limit = d->dictionary > 1 ? d->dictionary : 1;
  double position = 0;
  lz_decoder_reset(d);
  lz_open(&d->rc, in);
  while (size < 0 || position < size) {
    int low = (int)fmod(position, 65536), pos_state = low & ((1 << d->pb) - 1);
    if (!lz_decode(&d->rc, in, d->match, none, state * 16 + pos_state)) {
      previous = lz_read_literal(d, in, low, previous, state, reps[0]);
      lz_emit(d, out, previous);
      state = state < 4 ? 0 : state < 10 ? state - 3 : state - 6;
      position++;
      continue;
    }
    int length = 0;
    if (lz_decode(&d->rc, in, d->rep, none, state)) {
      int which = 0;
      if (!lz_decode(&d->rc, in, d->rep_g0, none, state)) {
        length = !lz_decode(&d->rc, in, d->rep0_long, none, state * 16 + pos_state);
      } else if (!lz_decode(&d->rc, in, d->rep_g1, none, state)) {
        which = 1;
      } else {
        which = 2 + lz_decode(&d->rc, in, d->rep_g2, none, state);
      }
      int distance = reps[which];
      for (; which; which--) {
        reps[which] = reps[which - 1];
      }
      reps[0] = distance;
      if (length) {
        state = state < 7 ? 9 : 11;
      } else {
        length = lz_read_length(d, in, &d->rep_lengths, pos_state);
        state = state < 7 ? 8 : 11;
      }
    } else {
      for (int i = 3; i; i--) {
        reps[i] = reps[i - 1];
      }
      length = lz_read_length(d, in, &d->lengths, pos_state);
      state = state < 7 ? 7 : 10;
      reps[0] = lz_read_distance(d, in, length);
      if (reps[0] == -1) {
        break;
      }
    }
    if (reps[0] < 0 || reps[0] >= position || reps[0] >= limit) {
      return 0;
    }
    for (int i = 0; i < length; i++) {
      lz_emit(d, out, lz_seen(d, reps[0]));
    }
    position += length;
    previous = lz_seen(d, 0);
  }
  lz_send(d, out);
  return 1;
}
#endif
