#ifndef GDX_LZMA_MATCH_H
#define GDX_LZMA_MATCH_H
#include <stdint.h>

/* The binary tree match finder of LZMA. "offset" is what InWindow calls _bufferOffset:
 * positions start at 1, so that 0 can mean an empty entry. The caller moves on to the
 * next position after each step. */
enum { LZ_HASH2 = 1 << 10, LZ_HASH3 = 1 << 16, LZ_POSITION_END = (1 << 30) - 1 };

typedef struct {
  const uint8_t *data;
  int offset, pos, end;
  int cycle_pos, cycle_size, longest, cut;
  int hash_mask, hash_count, direct, shortest, fixed;
  int *son, *hash;
} LzTree;

static uint32_t lz_crc(int byte) {
  uint32_t row = (uint32_t)byte;
  for (int i = 0; i < 8; i++) {
    row = row & 1 ? (row >> 1) ^ 0xedb88320u : row >> 1;
  }
  return row;
}

static uint32_t lz_crc_table[256];

static void lz_tree_type(LzTree *tree, int hash_bytes) {
  int wide = hash_bytes > 2;
  tree->direct = wide ? 0 : 2;
  tree->shortest = wide ? 4 : 3;
  tree->fixed = wide ? LZ_HASH2 + LZ_HASH3 : 0;
}

/* Sets every size but does not allocate. */
static int lz_tree_plan(LzTree *tree, int history, int longest) {
  if (history > LZ_POSITION_END - 256) {
    return 0;
  }
  tree->cut = 16 + (longest >> 1);
  tree->longest = longest;
  tree->cycle_size = history + 1;
  int size = 1 << 16;
  if (!tree->direct) {
    size = history - 1;
    for (int shift = 1; shift < 16; shift *= 2) {
      size |= size >> shift;
    }
    size = (size >> 1) | 0xffff;
    if (size > 1 << 24) {
      size >>= 1;
    }
    tree->hash_mask = size;
    size += 1 + tree->fixed;
  }
  tree->hash_count = size;
  return 1;
}

/* Writes pairs of length and distance, the shortest match first, unless "found" is
 * NULL. Returns how many numbers it wrote. */
static int lz_tree_step(LzTree *tree, int *found) {
  int limit = tree->longest, count = 0, longest = 1;
  if (tree->pos + limit > tree->end) {
    limit = tree->end - tree->pos;
    if (limit < tree->shortest) {
      return 0;
    }
  }
  int oldest = tree->pos > tree->cycle_size ? tree->pos - tree->cycle_size : 0,
      pos = tree->pos;
  const uint8_t *base = tree->data + tree->offset, *cur = base + pos;
  int *hash = tree->hash, *son = tree->son, match;
  if (!tree->direct) {
    uint32_t mix = lz_crc_table[cur[0]] ^ cur[1];
    int two = (int)(mix & (LZ_HASH2 - 1));
    mix ^= (uint32_t)cur[2] << 8;
    int three = LZ_HASH2 + (int)(mix & (LZ_HASH3 - 1));
    int four = tree->fixed +
               (int)((mix ^ (lz_crc_table[cur[3]] << 5)) & (uint32_t)tree->hash_mask);
    int near = hash[two], next = hash[three];
    match = hash[four];
    hash[two] = hash[three] = hash[four] = pos;
    if (found) {
      if (near > oldest && base[near] == cur[0]) {
        found[count++] = longest = 2;
        found[count++] = pos - near - 1;
      }
      if (next > oldest && base[next] == cur[0]) {
        count = next == near ? 0 : count;
        found[count++] = longest = 3;
        found[count++] = pos - next - 1;
        near = next;
      }
      if (count && near == match) {
        count -= 2;
        longest = 1;
      }
    }
  } else {
    int two = cur[0] | cur[1] << 8;
    match = hash[two];
    hash[two] = pos;
    if (found && match > oldest && base[match + 2] != cur[2]) {
      found[count++] = longest = 2;
      found[count++] = pos - match - 1;
    }
  }
  int left = tree->cycle_pos * 2 + 1, right = tree->cycle_pos * 2;
  int len0 = tree->direct, len1 = tree->direct;
  for (int tries = tree->cut;; tries--) {
    if (match <= oldest || !tries) {
      son[left] = son[right] = 0;
      return count;
    }
    int delta = pos - match, slot = tree->cycle_pos - delta;
    slot = (slot < 0 ? slot + tree->cycle_size : slot) * 2;
    const uint8_t *old = base + match;
    int len = len0 < len1 ? len0 : len1;
    if (old[len] == cur[len]) {
      while (++len != limit && old[len] == cur[len]) {
      }
      if (!found || longest < len) {
        if (found) {
          found[count++] = longest = len;
          found[count++] = delta - 1;
        }
        if (len == limit) {
          son[right] = son[slot];
          son[left] = son[slot + 1];
          return count;
        }
      }
    }
    if (old[len] < cur[len]) {
      son[right] = match;
      right = slot + 1;
      match = son[right];
      len1 = len;
    } else {
      son[left] = match;
      left = slot;
      match = son[left];
      len0 = len;
    }
  }
}

static void lz_tree_next(LzTree *tree) {
  tree->cycle_pos = tree->cycle_pos + 1 < tree->cycle_size ? tree->cycle_pos + 1 : 0;
  tree->pos++;
}

/* "at" counts from the current position. */
static uint8_t lz_tree_byte(const LzTree *tree, int at) {
  return tree->data[tree->offset + tree->pos + at];
}

static int lz_tree_length(const LzTree *tree, int at, int distance, int limit) {
  const uint8_t *from = tree->data + tree->offset + tree->pos + at;
  int left = tree->end - tree->pos - at, count = 0;
  limit = limit < left ? limit : left;
  while (count < limit && from[count] == from[count - distance - 1]) {
    count++;
  }
  return count;
}
#endif
