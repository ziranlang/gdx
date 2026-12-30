#ifndef GDX_STATE_TABLE_H
#define GDX_STATE_TABLE_H

/* libGDX 1.14.2 generates its JSON grammars with Ragel (Apache-2.0). These are the
 * tables of JsonReader, JsonSkimmer and PatternParser, with one routine that
 * walks all three. State 0 is the error state and 1 the first one. */
typedef struct {
  const unsigned char *actions;
  const short *key_offsets;
  const unsigned char *trans_keys, *single_lengths, *range_lengths;
  const short *index_offsets;
  const unsigned char *indicies, *trans_targs, *trans_actions, *eof_actions;
} StateTable;

/* Enters the next state for UNIT and returns where its actions start: a count and
 * then that many action numbers. */
static int state_step(const StateTable *table, int *state, int unit) {
  const unsigned char *keys = table->trans_keys + table->key_offsets[*state];
  int at = table->index_offsets[*state], singles = table->single_lengths[*state],
      ranges = table->range_lengths[*state], i = 0;
  while (i < singles && keys[i] != unit) {
    i++;
  }
  if (i == singles) {
    keys += singles;
    int r = 0;
    while (r < ranges && (unit < keys[r * 2] || unit > keys[r * 2 + 1])) {
      r++;
    }
    i += r;
  }
  int step = table->indicies[at + i];
  *state = table->trans_targs[step];
  return table->trans_actions[step];
}

static int state_end(const StateTable *table, int state) {
  return table->eof_actions[state];
}

static const unsigned char reader_actions[] = {0, 1, 1, 1, 2, 1, 3, 1, 4, 1,
                                               5, 1, 6, 1, 7, 1, 8, 2, 0, 7,
                                               2, 0, 8, 2, 1, 3, 2, 1, 5};
static const short reader_key_offsets[] = {
    0,   0,   11,  13,  14,  16,  25,  31,  37,  39,  50,  57,  64,
    73,  74,  83,  85,  87,  96,  98,  100, 101, 103, 105, 116, 123,
    130, 141, 142, 153, 155, 157, 168, 170, 172, 174, 179, 184, 184};
static const unsigned char reader_trans_keys[] = {
    13, 32, 34, 44,  47,  58,  91,  93, 123, 9,   10, 42, 47, 34,  42, 47, 13, 32,  34,
    44, 47, 58, 125, 9,   10,  13,  32, 47,  58,  9,  10, 13, 32,  47, 58, 9,  10,  42,
    47, 13, 32, 34,  44,  47,  58,  91, 93,  123, 9,  10, 9,  10,  13, 32, 44, 47,  125,
    9,  10, 13, 32,  44,  47,  125, 13, 32,  34,  44, 47, 58, 125, 9,  10, 34, 13,  32,
    34, 44, 47, 58,  125, 9,   10,  42, 47,  42,  47, 13, 32, 34,  44, 47, 58, 125, 9,
    10, 42, 47, 42,  47,  34,  42,  47, 42,  47,  13, 32, 34, 44,  47, 58, 91, 93,  123,
    9,  10, 9,  10,  13,  32,  44,  47, 93,  9,   10, 13, 32, 44,  47, 93, 13, 32,  34,
    44, 47, 58, 91,  93,  123, 9,   10, 34,  13,  32, 34, 44, 47,  58, 91, 93, 123, 9,
    10, 42, 47, 42,  47,  13,  32,  34, 44,  47,  58, 91, 93, 123, 9,  10, 42, 47,  42,
    47, 42, 47, 13,  32,  47,  9,   10, 13,  32,  47, 9,  10, 0};
static const unsigned char reader_single_lengths[] = {
    0, 9, 2, 1, 2, 7, 4, 4, 2, 9, 7, 7, 7, 1, 7, 2, 2, 7, 2, 2,
    1, 2, 2, 9, 7, 7, 9, 1, 9, 2, 2, 9, 2, 2, 2, 3, 3, 0, 0};
static const unsigned char reader_range_lengths[] = {
    0, 1, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0,
    0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0};
static const short reader_index_offsets[] = {
    0,   0,   11,  14,  16,  19,  28,  34,  40,  43,  54,  62,  70,
    79,  81,  90,  93,  96,  105, 108, 111, 113, 116, 119, 130, 138,
    146, 157, 159, 170, 173, 176, 187, 190, 193, 196, 201, 206, 207};
static const unsigned char reader_indicies[] = {
    1,  1,  2,  3,  4,  3,  5,  3,  6,  1,  0,  7,  7,  3,  8,  3,  9,  9,  3,  11, 11,
    12, 13, 14, 3,  15, 11, 10, 16, 16, 17, 18, 16, 3,  19, 19, 20, 21, 19, 3,  22, 22,
    3,  21, 21, 24, 3,  25, 3,  26, 3,  27, 21, 23, 28, 29, 29, 28, 30, 31, 32, 3,  33,
    34, 34, 33, 13, 35, 15, 3,  34, 34, 12, 36, 37, 3,  15, 34, 10, 16, 3,  36, 36, 12,
    3,  38, 3,  3,  36, 10, 39, 39, 3,  40, 40, 3,  13, 13, 12, 3,  41, 3,  15, 13, 10,
    42, 42, 3,  43, 43, 3,  28, 3,  44, 44, 3,  45, 45, 3,  47, 47, 48, 49, 50, 3,  51,
    52, 53, 47, 46, 54, 55, 55, 54, 56, 57, 58, 3,  59, 60, 60, 59, 49, 61, 52, 3,  60,
    60, 48, 62, 63, 3,  51, 52, 53, 60, 46, 54, 3,  62, 62, 48, 3,  64, 3,  51, 3,  53,
    62, 46, 65, 65, 3,  66, 66, 3,  49, 49, 48, 3,  67, 3,  51, 52, 53, 49, 46, 68, 68,
    3,  69, 69, 3,  70, 70, 3,  8,  8,  71, 8,  3,  72, 72, 73, 72, 3,  3,  3,  0};
static const unsigned char reader_trans_targs[] = {
    35, 1,  3,  0,  4,  36, 36, 36, 36, 1,  6,  5,  13, 17, 22, 37, 7,  8,  9,
    7,  8,  9,  7,  10, 20, 21, 11, 11, 11, 12, 17, 19, 37, 11, 12, 19, 14, 16,
    15, 14, 12, 18, 17, 11, 9,  5,  24, 23, 27, 31, 34, 25, 38, 25, 25, 26, 31,
    33, 38, 25, 26, 33, 28, 30, 29, 28, 26, 32, 31, 25, 23, 2,  36, 2};
static const unsigned char reader_trans_actions[] = {
    13, 0,  15, 0,  0,  7,  3,  11, 1,  11, 17, 0,  20, 0,  0, 5, 1, 1, 1,
    0,  0,  0,  11, 13, 15, 0,  7,  3,  1,  1,  1,  1,  23, 0, 0, 0, 0, 0,
    0,  11, 11, 0,  11, 11, 11, 11, 13, 0,  15, 0,  0,  7,  9, 3, 1, 1, 1,
    1,  26, 0,  0,  0,  0,  0,  0,  11, 11, 0,  11, 11, 11, 1, 0, 0};
static const unsigned char reader_eof_actions[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0};
static const StateTable reader_table = {reader_actions,       reader_key_offsets,
                                        reader_trans_keys,    reader_single_lengths,
                                        reader_range_lengths, reader_index_offsets,
                                        reader_indicies,      reader_trans_targs,
                                        reader_trans_actions, reader_eof_actions};

static const unsigned char skimmer_actions[] = {0, 1, 0, 1, 1,  1, 2, 1,  3, 1, 4,
                                                1, 6, 1, 7, 1,  9, 1, 10, 2, 8, 5,
                                                2, 8, 7, 2, 10, 1, 2, 10, 3};
static const short skimmer_key_offsets[] = {0,   0,   11,  13,  15,  24,  30,  36,  38,
                                            49,  56,  63,  72,  81,  83,  85,  94,  96,
                                            98,  100, 102, 113, 120, 127, 138, 149, 151,
                                            153, 164, 166, 168, 170, 175, 180, 180};
static const unsigned char skimmer_trans_keys[] = {
    13, 32, 34,  44, 47, 58,  91, 93, 123, 9,   10, 42, 47,  42,  47, 13,  32, 34,  44,
    47, 58, 125, 9,  10, 13,  32, 47, 58,  9,   10, 13, 32,  47,  58, 9,   10, 42,  47,
    13, 32, 34,  44, 47, 58,  91, 93, 123, 9,   10, 9,  10,  13,  32, 44,  47, 125, 9,
    10, 13, 32,  44, 47, 125, 13, 32, 34,  44,  47, 58, 125, 9,   10, 13,  32, 34,  44,
    47, 58, 125, 9,  10, 42,  47, 42, 47,  13,  32, 34, 44,  47,  58, 125, 9,  10,  42,
    47, 42, 47,  42, 47, 42,  47, 13, 32,  34,  44, 47, 58,  91,  93, 123, 9,  10,  9,
    10, 13, 32,  44, 47, 93,  9,  10, 13,  32,  44, 47, 93,  13,  32, 34,  44, 47,  58,
    91, 93, 123, 9,  10, 13,  32, 34, 44,  47,  58, 91, 93,  123, 9,  10,  42, 47,  42,
    47, 13, 32,  34, 44, 47,  58, 91, 93,  123, 9,  10, 42,  47,  42, 47,  42, 47,  13,
    32, 47, 9,   10, 13, 32,  47, 9,  10,  0};
static const unsigned char skimmer_single_lengths[] = {
    0, 9, 2, 2, 7, 4, 4, 2, 9, 7, 7, 7, 7, 2, 2, 7, 2, 2,
    2, 2, 9, 7, 7, 9, 9, 2, 2, 9, 2, 2, 2, 3, 3, 0, 0};
static const unsigned char skimmer_range_lengths[] = {
    0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 0,
    0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0};
static const short skimmer_index_offsets[] = {
    0,   0,   11,  14,  17,  26,  32,  38,  41,  52,  60,  68,
    77,  86,  89,  92,  101, 104, 107, 110, 113, 124, 132, 140,
    151, 162, 165, 168, 179, 182, 185, 188, 193, 198, 199};
static const unsigned char skimmer_indicies[] = {
    1,  1,  2,  3,  4,  3,  5,  3,  6,  1,  0,  7,  7,  3,  8,  8,  3,  10, 10, 11, 12,
    13, 3,  14, 10, 9,  15, 15, 16, 17, 15, 3,  18, 18, 19, 20, 18, 3,  21, 21, 3,  20,
    20, 23, 3,  24, 3,  25, 3,  26, 20, 22, 27, 28, 28, 27, 29, 30, 31, 3,  32, 33, 33,
    32, 12, 34, 14, 3,  33, 33, 11, 35, 36, 3,  14, 33, 9,  35, 35, 11, 3,  37, 3,  3,
    35, 9,  38, 38, 3,  39, 39, 3,  12, 12, 11, 3,  40, 3,  14, 12, 9,  41, 41, 3,  42,
    42, 3,  43, 43, 3,  44, 44, 3,  46, 46, 47, 48, 49, 3,  50, 51, 52, 46, 45, 53, 54,
    54, 53, 55, 56, 57, 3,  58, 59, 59, 58, 48, 60, 51, 3,  59, 59, 47, 61, 62, 3,  50,
    51, 52, 59, 45, 61, 61, 47, 3,  63, 3,  50, 3,  52, 61, 45, 64, 64, 3,  65, 65, 3,
    48, 48, 47, 3,  66, 3,  50, 51, 52, 48, 45, 67, 67, 3,  68, 68, 3,  69, 69, 3,  70,
    70, 71, 70, 3,  72, 72, 73, 72, 3,  3,  3,  0};
static const unsigned char skimmer_trans_targs[] = {
    31, 1,  31, 0,  3,  32, 32, 32, 1,  5,  4,  5,  15, 19, 33, 6,  7,  8,  6,
    7,  8,  6,  9,  9,  18, 10, 10, 10, 11, 15, 17, 33, 10, 11, 17, 12, 14, 13,
    12, 11, 16, 15, 10, 8,  4,  21, 20, 21, 27, 30, 22, 34, 22, 22, 23, 27, 29,
    34, 22, 23, 29, 24, 26, 25, 24, 23, 28, 27, 22, 20, 32, 2,  32, 2};
static const unsigned char skimmer_trans_actions[] = {
    11, 0, 13, 0,  0,  5, 1, 9,  9,  19, 0,  22, 0,  0,  3,  15, 15, 15, 0,
    0,  0, 9,  11, 13, 0, 5, 1,  17, 17, 17, 17, 25, 0,  0,  0,  0,  0,  0,
    9,  9, 0,  9,  9,  9, 9, 11, 0,  13, 0,  0,  5,  7,  1,  17, 17, 17, 17,
    28, 0, 0,  0,  0,  0, 0, 9,  9,  0,  9,  9,  9,  17, 17, 0,  0};
static const unsigned char skimmer_eof_actions[] = {0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
                                                    0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0,
                                                    0, 0, 0, 0, 0, 0, 0, 17, 0, 0, 0};
static const StateTable skimmer_table = {skimmer_actions,       skimmer_key_offsets,
                                         skimmer_trans_keys,    skimmer_single_lengths,
                                         skimmer_range_lengths, skimmer_index_offsets,
                                         skimmer_indicies,      skimmer_trans_targs,
                                         skimmer_trans_actions, skimmer_eof_actions};

static const unsigned char pattern_actions[] = {
    0,  1,  0, 1, 1, 1,  2, 1, 4, 1, 5, 1, 6, 1, 7, 1,  9, 1,  11, 1,
    12, 2,  0, 8, 2, 1,  4, 2, 1, 6, 2, 3, 1, 2, 4, 13, 2, 10, 0,  2,
    11, 13, 3, 1, 4, 13, 3, 3, 1, 4, 3, 3, 1, 6, 4, 3,  1, 4,  13};
static const short pattern_key_offsets[] = {0,  0,  9,  10, 11, 12, 21, 29, 38,
                                            39, 44, 45, 47, 48, 51, 52, 56, 61,
                                            68, 70, 73, 78, 81, 83, 87};
static const unsigned char pattern_trans_keys[] = {
    39, 40, 41, 42, 44, 47, 64, 91, 93, 93, 39, 39, 39, 40, 41, 42, 44, 47, 64,
    91, 93, 41, 44, 47, 64, 91, 93, 39, 42, 39, 40, 41, 42, 44, 47, 64, 91, 93,
    39, 39, 41, 44, 64, 91, 39, 41, 44, 93, 41, 44, 64, 41, 41, 44, 64, 91, 41,
    42, 44, 64, 91, 44, 47, 64, 91, 93, 39, 42, 44, 47, 44, 47, 64, 39, 44, 47,
    64, 91, 44, 47, 64, 44, 47, 44, 47, 64, 91, 42, 44, 47, 64, 91, 0};
static const unsigned char pattern_single_lengths[] = {
    0, 9, 1, 1, 1, 9, 6, 9, 1, 5, 1, 2, 1, 3, 1, 4, 5, 5, 2, 3, 5, 3, 2, 4, 5};
static const unsigned char pattern_range_lengths[] = {
    0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0};
static const short pattern_index_offsets[] = {0,  0,  10, 12, 14,  16,  26, 34, 44,
                                              46, 52, 54, 57, 59,  63,  65, 70, 76,
                                              83, 86, 90, 96, 100, 103, 108};
static const unsigned char pattern_indicies[] = {
    1,  2,  4,  3,  4,  4,  4,  4,  4,  0,  5,  4,  7,  6,  9,  8,  11, 12, 13, 14,
    4,  4,  4,  4,  4,  10, 16, 17, 4,  18, 19, 4,  4,  15, 11, 12, 4,  14, 4,  4,
    4,  4,  4,  10, 21, 20, 22, 23, 24, 25, 26, 4,  28, 27, 29, 30, 4,  31, 4,  29,
    30, 32, 4,  33, 4,  16, 17, 18, 19, 4,  16, 34, 17, 18, 19, 4,  36, 37, 38, 39,
    4,  4,  35, 40, 41, 4,  40, 41, 42, 4,  43, 44, 45, 46, 47, 4,  48, 49, 50, 4,
    48, 49, 4,  36, 37, 38, 39, 4,  51, 36, 37, 38, 39, 4,  0};
static const unsigned char pattern_trans_targs[] = {
    17, 3,  5,  24, 0,  19, 3,  20, 3,  20, 6,  8,  14, 23, 16, 6,  21, 7,
    11, 12, 8,  9,  10, 21, 7,  11, 12, 8,  9,  21, 7,  13, 11, 15, 15, 17,
    1,  1,  18, 2,  1,  1,  18, 4,  1,  1,  18, 2,  1,  1,  22, 23};
static const unsigned char pattern_trans_actions[] = {
    1,  1,  36, 21, 0, 9,  0,  0,  5,  5,  1,  1,  1,  13, 21, 0,  24, 24,
    27, 3,  0,  0,  0, 46, 46, 50, 30, 5,  5,  7,  7,  9,  11, 13, 15, 0,
    24, 42, 27, 3,  7, 33, 11, 0,  46, 54, 50, 30, 17, 39, 19, 15};
static const unsigned char pattern_eof_actions[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 42, 33, 33, 54, 39, 39, 42, 42};
static const StateTable pattern_table = {pattern_actions,       pattern_key_offsets,
                                         pattern_trans_keys,    pattern_single_lengths,
                                         pattern_range_lengths, pattern_index_offsets,
                                         pattern_indicies,      pattern_trans_targs,
                                         pattern_trans_actions, pattern_eof_actions};
#endif
