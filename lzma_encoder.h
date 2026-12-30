#ifndef GDX_LZMA_ENCODER_H
#define GDX_LZMA_ENCODER_H
#include "lzma_match.h"
#include "lzma_range.h"
#include <string.h>

/* The LZMA encoder. It holds the whole input in memory and makes the same choices as
 * the Java version, so the output has the same bytes. */
enum {
  LZ_STATES = 12,
  LZ_REPS = 4,
  LZ_SLOT_BITS = 6,
  LZ_LENGTHS = 272,
  LZ_LONGEST = 273,
  LZ_FULL = 128,
  LZ_ALIGN = 16,
  LZ_OPTIMA = 1 << 12,
  LZ_INFINITE = 0xfffffff
};

typedef struct {
  short choice[2], low[16][8], mid[16][8], high[256];
  int prices[16][LZ_LENGTHS], left[16];
} LzLengths;

typedef struct {
  int state, price, from, back, from2, back2;
  int backs[LZ_REPS];
  int after_char, two_steps;
} LzOptimum;

typedef struct {
  LzOut rc;
  LzTree tree;
  int dictionary, fast_bytes, finder, lc, lp, pb, end_mark;
  int state, reps[LZ_REPS];
  uint8_t previous;
  short match[LZ_STATES << 4], rep0_long[LZ_STATES << 4];
  short rep[LZ_STATES], rep_g0[LZ_STATES], rep_g1[LZ_STATES], rep_g2[LZ_STATES];
  short slots[4][64], positions[LZ_FULL], align[LZ_ALIGN];
  short *literals;
  LzLengths lengths, rep_lengths;
  int slot_prices[4][64], distance_prices[4][LZ_FULL], align_prices[LZ_ALIGN];
  int align_uses, match_uses, slot_count;
  int found[LZ_LONGEST * 2 + 2], found_count;
  int ahead, optimum_end, optimum_at, longest, longest_known, back;
  LzOptimum optimum[LZ_OPTIMA];
} LzEncoder;

static int lz_after_char(int state) {
  return state < 4 ? 0 : state < 10 ? state - 3 : state - 6;
}

static int lz_after_match(int state) {
  return state < 7 ? 7 : 10;
}

static int lz_after_rep(int state) {
  return state < 7 ? 8 : 11;
}

static int lz_after_short(int state) {
  return state < 7 ? 9 : 11;
}

static int lz_length_state(int length) {
  return length < 6 ? length - 2 : 3;
}

/* Twice the highest bit of a distance, plus the bit below it. */
static int lz_slot(uint32_t distance) {
  if (distance < 4) {
    return (int)distance;
  }
  int bits = 31;
  while (!(distance >> bits)) {
    bits--;
  }
  return bits * 2 + (int)(distance >> (bits - 1) & 1);
}

static short *lz_literal(short *all, int lc, int lp, int position, int previous) {
  return all + 0x300 * (((position & ((1 << lp) - 1)) << lc) +
                        ((previous & 255) >> (8 - lc)));
}

static void lz_lengths_reset(LzLengths *lengths) {
  lz_reset(lengths->choice, 2);
  lz_reset(lengths->low[0], 128);
  lz_reset(lengths->mid[0], 128);
  lz_reset(lengths->high, 256);
}

static void lz_lengths_prices(LzEncoder *e, LzLengths *lengths, int pos_state) {
  int count = e->fast_bytes - 1, *prices = lengths->prices[pos_state];
  int a0 = lz_price0(lengths->choice[0]), a1 = lz_price1(lengths->choice[0]),
      b0 = a1 + lz_price0(lengths->choice[1]), b1 = a1 + lz_price1(lengths->choice[1]);
  for (int i = 0; i < count; i++) {
    prices[i] =
        i < 8 ? a0 + lz_tree_price(lengths->low[pos_state], zxv_null(), 0, 3, i, 0)
        : i < 16
            ? b0 + lz_tree_price(lengths->mid[pos_state], zxv_null(), 0, 3, i - 8, 0)
            : b1 + lz_tree_price(lengths->high, zxv_null(), 0, 8, i - 16, 0);
  }
  lengths->left[pos_state] = count;
}

static void lz_lengths_encode(LzEncoder *e, LzLengths *lengths, int symbol,
                              int pos_state) {
  lz_encode(&e->rc, lengths->choice, zxv_null(), 0, symbol >= 8);
  if (symbol < 8) {
    lz_tree_encode(&e->rc, lengths->low[pos_state], zxv_null(), 0, 3, symbol, 0);
  } else {
    lz_encode(&e->rc, lengths->choice, zxv_null(), 1, symbol >= 16);
    if (symbol < 16) {
      lz_tree_encode(&e->rc, lengths->mid[pos_state], zxv_null(), 0, 3, symbol - 8, 0);
    } else {
      lz_tree_encode(&e->rc, lengths->high, zxv_null(), 0, 8, symbol - 16, 0);
    }
  }
  if (!--lengths->left[pos_state]) {
    lz_lengths_prices(e, lengths, pos_state);
  }
}

static void lz_literal_encode(LzOut *rc, short *models, int byte, int match,
                              int matched) {
  for (int i = 7, node = 1; i >= 0; i--) {
    int bit = byte >> i & 1, index = node;
    if (matched) {
      int other = match >> i & 1;
      index += (1 + other) << 8;
      matched = other == bit;
    }
    lz_encode(rc, models, zxv_null(), index, bit);
    node = node * 2 | bit;
  }
}

static int lz_literal_price(const short *models, int byte, int match, int matched) {
  int price = 0;
  for (int i = 7, node = 1; i >= 0; i--) {
    int bit = byte >> i & 1, index = node;
    if (matched) {
      int other = match >> i & 1;
      index += (1 + other) << 8;
      matched = other == bit;
    }
    price += lz_price(models[index], bit);
    node = node * 2 | bit;
  }
  return price;
}

static int lz_find(LzEncoder *e) {
  int length = 0;
  e->found_count = lz_tree_step(&e->tree, e->found);
  lz_tree_next(&e->tree);
  if (e->found_count) {
    length = e->found[e->found_count - 2];
    if (length == e->fast_bytes) {
      length += lz_tree_length(&e->tree, length - 1, e->found[e->found_count - 1],
                               LZ_LONGEST - length);
    }
  }
  e->ahead++;
  return length;
}

static void lz_skip(LzEncoder *e, int count) {
  e->ahead += count > 0 ? count : 0;
  for (; count > 0; count--) {
    lz_tree_step(&e->tree, NULL);
    lz_tree_next(&e->tree);
  }
}

static int lz_rep_price(LzEncoder *e, int rep, int state, int pos_state) {
  if (!rep) {
    return lz_price0(e->rep_g0[state]) +
           lz_price1(e->rep0_long[state * 16 + pos_state]);
  }
  int price = lz_price1(e->rep_g0[state]);
  return rep == 1 ? price + lz_price0(e->rep_g1[state])
                  : price + lz_price1(e->rep_g1[state]) +
                        lz_price(e->rep_g2[state], rep - 2);
}

static int lz_rep_length_price(LzEncoder *e, int rep, int length, int state,
                               int pos_state) {
  return e->rep_lengths.prices[pos_state][length - 2] +
         lz_rep_price(e, rep, state, pos_state);
}

static int lz_match_price(LzEncoder *e, int distance, int length, int pos_state) {
  int kind = lz_length_state(length);
  int price = distance < LZ_FULL ? e->distance_prices[kind][distance]
                                 : e->slot_prices[kind][lz_slot((uint32_t)distance)] +
                                       e->align_prices[distance & (LZ_ALIGN - 1)];
  return price + e->lengths.prices[pos_state][length - 2];
}

static void lz_offer(LzEncoder *e, int at, int price, int from, int back) {
  LzOptimum *o = &e->optimum[at];
  if (price < o->price) {
    o->price = price;
    o->from = from;
    o->back = back;
    o->after_char = 0;
  }
}

static void lz_extend(LzEncoder *e, int *end, int to) {
  while (*end < to) {
    e->optimum[++*end].price = LZ_INFINITE;
  }
}

/* A match, one literal and then the newest distance again. */
static void lz_offer_chain(LzEncoder *e, int *end, int cur, int length, int distance,
                           int room, int price, int state, int position, int back2) {
  int mask = (1 << e->pb) - 1, left = room - 1 - length;
  int second = lz_tree_length(&e->tree, length, distance,
                              left < e->fast_bytes ? left : e->fast_bytes);
  if (length >= room || second < 2) {
    return;
  }
  int next = (position + length) & mask;
  price += lz_price0(e->match[state * 16 + next]) +
           lz_literal_price(lz_literal(e->literals, e->lc, e->lp, position + length,
                                       lz_tree_byte(&e->tree, length - 2)),
                            lz_tree_byte(&e->tree, length - 1),
                            lz_tree_byte(&e->tree, length - 2 - distance), 1);
  state = lz_after_char(state);
  next = (position + length + 1) & mask;
  price += lz_price1(e->match[state * 16 + next]) + lz_price1(e->rep[state]) +
           lz_rep_length_price(e, 0, second, state, next);
  int at = cur + length + 1 + second;
  lz_extend(e, end, at);
  LzOptimum *o = &e->optimum[at];
  if (price < o->price) {
    o->price = price;
    o->from = cur + length + 1;
    o->back = 0;
    o->after_char = o->two_steps = 1;
    o->from2 = cur;
    o->back2 = back2;
  }
}

/* Turns the chain of best steps around, so that it reads from the start. */
static int lz_backward(LzEncoder *e, int cur) {
  LzOptimum *all = e->optimum;
  int from = all[cur].from, back = all[cur].back;
  e->optimum_end = cur;
  do {
    if (all[cur].after_char) {
      all[from].back = -1;
      all[from].after_char = 0;
      all[from].from = from - 1;
      if (all[cur].two_steps) {
        all[from - 1].after_char = 0;
        all[from - 1].from = all[cur].from2;
        all[from - 1].back = all[cur].back2;
      }
    }
    int at = from, step = back;
    back = all[at].back;
    from = all[at].from;
    all[at].back = step;
    all[at].from = cur;
    cur = at;
  } while (cur > 0);
  e->back = all[0].back;
  return e->optimum_at = all[0].from;
}

/* The state and the last four distances after the best way to "cur". */
static int lz_arrive(LzEncoder *e, int cur, int reps[LZ_REPS]) {
  LzOptimum *all = e->optimum, *at = &all[cur];
  int from = at->from, state;
  if (at->after_char) {
    from--;
    if (at->two_steps) {
      state = all[at->from2].state;
      state = at->back2 < LZ_REPS ? lz_after_rep(state) : lz_after_match(state);
    } else {
      state = all[from].state;
    }
    state = lz_after_char(state);
  } else {
    state = all[from].state;
  }
  if (from == cur - 1) {
    return at->back ? lz_after_char(state) : lz_after_short(state);
  }
  int back = at->back;
  if (at->after_char && at->two_steps) {
    from = at->from2;
    back = at->back2;
    state = lz_after_rep(state);
  } else {
    state = back < LZ_REPS ? lz_after_rep(state) : lz_after_match(state);
  }
  const int *old = all[from].backs;
  int last = back < LZ_REPS ? back : LZ_REPS - 1;
  reps[0] = back < LZ_REPS ? old[back] : back - LZ_REPS;
  for (int i = 1; i < LZ_REPS; i++) {
    reps[i] = old[i <= last ? i - 1 : i];
  }
  return state;
}

/* The length of the next step. Its distance goes to e->back, where -1 is a literal. */
static int lz_choose(LzEncoder *e, int position) {
  LzOptimum *all = e->optimum;
  LzTree *tree = &e->tree;
  int reps[LZ_REPS], rep_lengths[LZ_REPS], best = 0, mask = (1 << e->pb) - 1;
  if (e->optimum_end != e->optimum_at) {
    int length = all[e->optimum_at].from - e->optimum_at;
    e->back = all[e->optimum_at].back;
    e->optimum_at = all[e->optimum_at].from;
    return length;
  }
  e->optimum_at = e->optimum_end = 0;
  int main = e->longest_known ? e->longest : lz_find(e);
  e->longest_known = 0;
  e->back = -1;
  if (tree->end - tree->pos + 1 < 2) {
    return 1;
  }
  for (int i = 0; i < LZ_REPS; i++) {
    reps[i] = e->reps[i];
    rep_lengths[i] = lz_tree_length(tree, -1, reps[i], LZ_LONGEST);
    best = rep_lengths[i] > rep_lengths[best] ? i : best;
  }
  if (rep_lengths[best] >= e->fast_bytes) {
    e->back = best;
    lz_skip(e, rep_lengths[best] - 1);
    return rep_lengths[best];
  }
  if (main >= e->fast_bytes) {
    e->back = e->found[e->found_count - 1] + LZ_REPS;
    lz_skip(e, main - 1);
    return main;
  }
  int byte = lz_tree_byte(tree, -1), other = lz_tree_byte(tree, -reps[0] - 2);
  if (main < 2 && byte != other && rep_lengths[best] < 2) {
    return 1;
  }
  int state = e->state, pos_state = position & mask;
  all[0].state = state;
  all[1].price =
      lz_price0(e->match[state * 16 + pos_state]) +
      lz_literal_price(lz_literal(e->literals, e->lc, e->lp, position, e->previous),
                       byte, other, state >= 7);
  all[1].back = -1;
  all[1].after_char = 0;
  int match_price = lz_price1(e->match[state * 16 + pos_state]),
      rep_price = match_price + lz_price1(e->rep[state]);
  if (other == byte) {
    int price = rep_price + lz_price0(e->rep_g0[state]) +
                lz_price0(e->rep0_long[state * 16 + pos_state]);
    if (price < all[1].price) {
      all[1].price = price;
      all[1].back = 0;
    }
  }
  int end = main >= rep_lengths[best] ? main : rep_lengths[best];
  if (end < 2) {
    e->back = all[1].back;
    return 1;
  }
  all[1].from = 0;
  memcpy(all[0].backs, reps, sizeof reps);
  for (int i = 2; i <= end; i++) {
    all[i].price = LZ_INFINITE;
  }
  for (int i = 0; i < LZ_REPS; i++) {
    int price = rep_price + lz_rep_price(e, i, state, pos_state);
    for (int length = rep_lengths[i]; length >= 2; length--) {
      lz_offer(e, length, price + e->rep_lengths.prices[pos_state][length - 2], 0, i);
    }
  }
  int normal = match_price + lz_price0(e->rep[state]);
  int start = rep_lengths[0] >= 2 ? rep_lengths[0] + 1 : 2, pair = 0;
  for (int length = start; length <= main; length++) {
    while (length > e->found[pair]) {
      pair += 2;
    }
    lz_offer(e, length,
             normal + lz_match_price(e, e->found[pair + 1], length, pos_state), 0,
             e->found[pair + 1] + LZ_REPS);
  }
  for (int cur = 1;; cur++) {
    if (cur == end) {
      return lz_backward(e, cur);
    }
    int length = lz_find(e), count = e->found_count;
    if (length >= e->fast_bytes) {
      e->longest = length;
      e->longest_known = 1;
      return lz_backward(e, cur);
    }
    position++;
    state = lz_arrive(e, cur, reps);
    all[cur].state = state;
    memcpy(all[cur].backs, reps, sizeof reps);
    int price = all[cur].price;
    byte = lz_tree_byte(tree, -1);
    other = lz_tree_byte(tree, -reps[0] - 2);
    pos_state = position & mask;
    int char_price = price + lz_price0(e->match[state * 16 + pos_state]) +
                     lz_literal_price(lz_literal(e->literals, e->lc, e->lp, position,
                                                 lz_tree_byte(tree, -2)),
                                      byte, other, state >= 7);
    LzOptimum *next = &all[cur + 1];
    int is_char = char_price < next->price;
    if (is_char) {
      next->price = char_price;
      next->from = cur;
      next->back = -1;
      next->after_char = 0;
    }
    match_price = price + lz_price1(e->match[state * 16 + pos_state]);
    rep_price = match_price + lz_price1(e->rep[state]);
    if (other == byte && !(next->from < cur && !next->back)) {
      int short_price = rep_price + lz_price0(e->rep_g0[state]) +
                        lz_price0(e->rep0_long[state * 16 + pos_state]);
      if (short_price <= next->price) {
        next->price = short_price;
        next->from = cur;
        next->back = 0;
        next->after_char = 0;
        is_char = 1;
      }
    }
    int room = tree->end - tree->pos + 1;
    room = room < LZ_OPTIMA - 1 - cur ? room : LZ_OPTIMA - 1 - cur;
    if (room < 2) {
      continue;
    }
    int near = room < e->fast_bytes ? room : e->fast_bytes;
    if (!is_char && other != byte) {
      int limit = room - 1 < e->fast_bytes ? room - 1 : e->fast_bytes;
      int second = lz_tree_length(tree, 0, reps[0], limit);
      if (second >= 2) {
        int state2 = lz_after_char(state), next_state = (position + 1) & mask;
        int chain = char_price + lz_price1(e->match[state2 * 16 + next_state]) +
                    lz_price1(e->rep[state2]) +
                    lz_rep_length_price(e, 0, second, state2, next_state);
        int at = cur + 1 + second;
        lz_extend(e, &end, at);
        if (chain < all[at].price) {
          lz_offer(e, at, chain, cur + 1, 0);
          all[at].after_char = 1;
          all[at].two_steps = 0;
        }
      }
    }
    start = 2;
    for (int rep = 0; rep < LZ_REPS; rep++) {
      int same = lz_tree_length(tree, -1, reps[rep], near);
      if (same < 2) {
        continue;
      }
      lz_extend(e, &end, cur + same);
      for (int i = same; i >= 2; i--) {
        lz_offer(e, cur + i,
                 rep_price + lz_rep_length_price(e, rep, i, state, pos_state), cur,
                 rep);
      }
      start = rep ? start : same + 1;
      lz_offer_chain(e, &end, cur, same, reps[rep], room,
                     rep_price + lz_rep_length_price(e, rep, same, state, pos_state),
                     lz_after_rep(state), position, rep);
    }
    if (length > near) {
      length = near;
      for (count = 0; length > e->found[count]; count += 2) {
      }
      e->found[count] = length;
    }
    if (length < start) {
      continue;
    }
    normal = match_price + lz_price0(e->rep[state]);
    lz_extend(e, &end, cur + length);
    pair = 0;
    for (int i = start; i <= length; i++) {
      while (i > e->found[pair]) {
        pair += 2;
      }
      int distance = e->found[pair + 1],
          full = normal + lz_match_price(e, distance, i, pos_state);
      lz_offer(e, cur + i, full, cur, distance + LZ_REPS);
      if (i == e->found[pair]) {
        lz_offer_chain(e, &end, cur, i, distance, room, full, lz_after_match(state),
                       position, distance + LZ_REPS);
      }
    }
  }
}

static void lz_distance_prices(LzEncoder *e) {
  int extra[LZ_FULL] = {0};
  for (int i = 4; i < LZ_FULL; i++) {
    int slot = lz_slot((uint32_t)i), bits = (slot >> 1) - 1,
        base = (2 | (slot & 1)) << bits;
    extra[i] = lz_tree_price(e->positions, zxv_null(), base - slot, bits, i - base, 1);
  }
  for (int kind = 0; kind < 4; kind++) {
    int *prices = e->slot_prices[kind];
    for (int slot = 0; slot < e->slot_count; slot++) {
      prices[slot] =
          lz_tree_price(e->slots[kind], zxv_null(), 0, LZ_SLOT_BITS, slot, 0) +
          (slot < 14 ? 0 : ((slot >> 1) - 5) << 6);
    }
    for (int i = 0; i < LZ_FULL; i++) {
      e->distance_prices[kind][i] = prices[lz_slot((uint32_t)i)] + extra[i];
    }
  }
  e->match_uses = 0;
}

static void lz_align_prices(LzEncoder *e) {
  for (int i = 0; i < LZ_ALIGN; i++) {
    e->align_prices[i] = lz_tree_price(e->align, zxv_null(), 0, 4, i, 1);
  }
  e->align_uses = 0;
}

static void lz_write_literal(LzEncoder *e, int position) {
  int byte = lz_tree_byte(&e->tree, -e->ahead);
  short *models = lz_literal(e->literals, e->lc, e->lp, position, e->previous);
  int matched = e->state >= 7,
      other = matched ? lz_tree_byte(&e->tree, -e->reps[0] - 1 - e->ahead) : 0;
  lz_literal_encode(&e->rc, models, byte, other, matched);
  e->previous = (uint8_t)byte;
  e->state = lz_after_char(e->state);
}

static void lz_write_match(LzEncoder *e, int distance, int length, int pos_state) {
  LzOut *rc = &e->rc;
  zx_value none = zxv_null();
  lz_encode(rc, e->rep, none, e->state, 0);
  e->state = lz_after_match(e->state);
  lz_lengths_encode(e, &e->lengths, length - 2, pos_state);
  int slot = lz_slot((uint32_t)distance);
  lz_tree_encode(rc, e->slots[lz_length_state(length)], none, 0, LZ_SLOT_BITS, slot, 0);
  if (slot >= 4) {
    int bits = (slot >> 1) - 1, base = (2 | (slot & 1)) << bits, rest = distance - base;
    if (slot < 14) {
      lz_tree_encode(rc, e->positions, none, base - slot, bits, rest, 1);
    } else {
      lz_encode_direct(rc, rest >> 4, bits - 4);
      lz_tree_encode(rc, e->align, none, 0, 4, rest & 15, 1);
      e->align_uses++;
    }
  }
  memmove(e->reps + 1, e->reps, 3 * sizeof *e->reps);
  e->reps[0] = distance;
  e->match_uses++;
}

static void lz_write_rep(LzEncoder *e, int rep, int length, int pos_state) {
  LzOut *rc = &e->rc;
  zx_value none = zxv_null();
  int state = e->state;
  lz_encode(rc, e->rep, none, state, 1);
  lz_encode(rc, e->rep_g0, none, state, rep > 0);
  if (!rep) {
    lz_encode(rc, e->rep0_long, none, state * 16 + pos_state, length > 1);
  } else {
    lz_encode(rc, e->rep_g1, none, state, rep > 1);
    if (rep > 1) {
      lz_encode(rc, e->rep_g2, none, state, rep - 2);
    }
  }
  if (length == 1) {
    e->state = lz_after_short(state);
  } else {
    lz_lengths_encode(e, &e->rep_lengths, length - 2, pos_state);
    e->state = lz_after_rep(state);
  }
  int distance = e->reps[rep];
  memmove(e->reps + 1, e->reps, rep * sizeof *e->reps);
  e->reps[0] = distance;
}

static void lz_end(LzEncoder *e, int position) {
  if (e->end_mark) {
    int pos_state = position & ((1 << e->pb) - 1);
    lz_encode(&e->rc, e->match, zxv_null(), e->state * 16 + pos_state, 1);
    lz_encode(&e->rc, e->rep, zxv_null(), e->state, 0);
    e->state = lz_after_match(e->state);
    lz_lengths_encode(e, &e->lengths, 0, pos_state);
    lz_tree_encode(&e->rc, e->slots[0], zxv_null(), 0, LZ_SLOT_BITS, 63, 0);
    lz_encode_direct(&e->rc, (1 << 26) - 1, 26);
    lz_tree_encode(&e->rc, e->align, zxv_null(), 0, 4, 15, 1);
  }
  lz_finish(&e->rc);
}

static void lz_prepare(LzEncoder *e) {
  short *models[] = {e->match,  e->rep0_long, e->rep,   e->rep_g0,  e->rep_g1,
                     e->rep_g2, e->positions, e->align, e->slots[0]};
  int counts[] = {LZ_STATES * 16, LZ_STATES * 16, LZ_STATES, LZ_STATES, LZ_STATES,
                  LZ_STATES,      LZ_FULL,        LZ_ALIGN,  256};
  for (int i = 0; i < 9; i++) {
    lz_reset(models[i], counts[i]);
  }
  lz_reset(e->literals, 0x300 << (e->lc + e->lp));
  lz_lengths_reset(&e->lengths);
  lz_lengths_reset(&e->rep_lengths);
  lz_start(&e->rc);
  lz_distance_prices(e);
  lz_align_prices(e);
  for (int i = 0; i < 1 << e->pb; i++) {
    lz_lengths_prices(e, &e->lengths, i);
    lz_lengths_prices(e, &e->rep_lengths, i);
  }
}

/* Encodes about 4 KiB of input. Returns the new position, or its complement when that
 * was the end. */
static int lz_block(LzEncoder *e, int position) {
  int first = position, mask = (1 << e->pb) - 1;
  if (!position) {
    if (e->tree.end == e->tree.pos) {
      lz_end(e, position);
      return ~position;
    }
    lz_find(e);
    lz_encode(&e->rc, e->match, zxv_null(), 0, 0);
    lz_write_literal(e, 0);
    e->ahead--;
    position++;
  }
  if (e->tree.end == e->tree.pos) {
    lz_end(e, position);
    return ~position;
  }
  for (;;) {
    int length = lz_choose(e, position), back = e->back, pos_state = position & mask;
    int literal = length == 1 && back == -1;
    lz_encode(&e->rc, e->match, zxv_null(), e->state * 16 + pos_state, !literal);
    if (literal) {
      lz_write_literal(e, position);
    } else {
      if (back < LZ_REPS) {
        lz_write_rep(e, back, length, pos_state);
      } else {
        lz_write_match(e, back - LZ_REPS, length, pos_state);
      }
      e->previous = lz_tree_byte(&e->tree, length - 1 - e->ahead);
    }
    e->ahead -= length;
    position += length;
    if (e->ahead) {
      continue;
    }
    if (e->match_uses >= 128) {
      lz_distance_prices(e);
    }
    if (e->align_uses >= LZ_ALIGN) {
      lz_align_prices(e);
    }
    if (e->tree.end == e->tree.pos) {
      lz_end(e, position);
      return ~position;
    }
    if (position - first >= 1 << 12) {
      return position;
    }
  }
}
#endif
