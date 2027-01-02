#ifndef GDX_LZMA_FINDER_H
#define GDX_LZMA_FINDER_H
#include "lzma_objects.h"
#include <string.h>

/* lz.InWindow and lz.BinTree. A BinTree keeps its two tables as bytes. */
enum {
  IW_MOVE_BLOCK,
  IW_READ_BLOCK,
  IW_CREATE,
  IW_STREAM,
  IW_RELEASE,
  IW_INIT,
  IW_MOVE,
  IW_BYTE,
  IW_LENGTH,
  IW_AVAILABLE,
  IW_REDUCE
};

static int lz_field(zx_value self, const char *name) {
  return u_num(self, name);
}

static void lz_add(zx_value self, const char *name, int amount) {
  u_number(self, name, gdx_i32((double)lz_field(self, name) + amount));
}

static int lz_buffer_byte(zx_value self, int at) {
  zx_value buffer = u_get(self, "_bufferBase");
  if (u_is_null(buffer)) {
    lz_throw("NullPointerException", NULL);
  }
  if (at < 0 || at >= (int)zxv_length(buffer)) {
    lz_throw("ArrayIndexOutOfBoundsException", NULL);
  }
  return u_int(buffer, at);
}

static void lz_move_block(zx_value self) {
  int offset = lz_field(self, "_bufferOffset") + lz_field(self, "_pos") -
               lz_field(self, "__keepBefore");
  offset -= offset > 0;
  int count = lz_field(self, "_bufferOffset") + lz_field(self, "_streamPos") - offset;
  for (int i = 0; i < count; i++) {
    zxv_set(u_get(self, "_bufferBase"), zxv_number(i),
            zxv_number(lz_buffer_byte(self, offset + i)));
  }
  lz_add(self, "_bufferOffset", -offset);
}

static void lz_read_block(zx_value self) {
  if (zxv_truth(u_get(self, "__ended"))) {
    return;
  }
  for (;;) {
    int offset = lz_field(self, "_bufferOffset"), end = lz_field(self, "_streamPos"),
        size = lz_field(self, "_blockSize") - offset - end;
    if (!size) {
      return;
    }
    zx_value stream = u_get(self, "__stream");
    if (u_is_null(stream)) {
      lz_throw("NullPointerException", NULL);
    }
    int count =
        zxv_as_number(gdx_invoke(stream, "read",
                                 zxv_list(u_get(self, "_bufferBase"),
                                          zxv_number(offset + end), zxv_number(size))));
    if (count == -1) {
      int safe = lz_field(self, "__lastSafe");
      u_number(self, "__posLimit", offset + end > safe ? safe - offset : end);
      u_set(self, "__ended", zxv_boolean(1));
      return;
    }
    end += count;
    u_number(self, "_streamPos", end);
    if (end >= lz_field(self, "_pos") + lz_field(self, "__keepAfter")) {
      u_number(self, "__posLimit", end - lz_field(self, "__keepAfter"));
    }
  }
}

static void lz_window_create(zx_value self, int before, int after, int spare) {
  int size = before + after + spare;
  u_number(self, "__keepBefore", before);
  u_number(self, "__keepAfter", after);
  if (u_is_null(u_get(self, "_bufferBase")) || lz_field(self, "_blockSize") != size) {
    u_number(self, "_blockSize", size);
    u_set(self, "_bufferBase", lz_zeros(size));
  }
  u_number(self, "__lastSafe", size - after);
}

static void lz_window_init(zx_value self) {
  u_number(self, "_bufferOffset", 0);
  u_number(self, "_pos", 0);
  u_number(self, "_streamPos", 0);
  u_set(self, "__ended", zxv_boolean(0));
  lz_read_block(self);
}

static void lz_window_move(zx_value self) {
  lz_add(self, "_pos", 1);
  int at = lz_field(self, "_pos");
  if (at > lz_field(self, "__posLimit")) {
    if (lz_field(self, "_bufferOffset") + at > lz_field(self, "__lastSafe")) {
      lz_move_block(self);
    }
    lz_read_block(self);
  }
}

static void lz_window_reduce(zx_value self, int by) {
  lz_add(self, "_bufferOffset", by);
  lz_add(self, "__posLimit", -by);
  lz_add(self, "_pos", -by);
  lz_add(self, "_streamPos", -by);
}

static int lz_window_length(zx_value self, int index, int distance, int limit) {
  int at = lz_field(self, "_pos") + index, end = lz_field(self, "_streamPos");
  if (zxv_truth(u_get(self, "__ended")) && at + limit > end) {
    limit = end - at;
  }
  at += lz_field(self, "_bufferOffset");
  int count = 0;
  while (count < limit && lz_buffer_byte(self, at + count) ==
                              lz_buffer_byte(self, at + count - distance - 1)) {
    count++;
  }
  return count;
}

static zx_value lz_in_window_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case IW_MOVE_BLOCK:
    lz_move_block(self);
    break;
  case IW_READ_BLOCK:
    lz_read_block(self);
    break;
  case IW_CREATE:
    lz_window_create(self, u_int(args, 0), u_int(args, 1), u_int(args, 2));
    break;
  case IW_STREAM:
    u_set(self, "__stream", u_at(args, 0));
    break;
  case IW_RELEASE:
    u_set(self, "__stream", zxv_null());
    break;
  case IW_INIT:
    lz_window_init(self);
    break;
  case IW_MOVE:
    lz_window_move(self);
    break;
  case IW_BYTE:
    return zxv_number(lz_buffer_byte(self, lz_field(self, "_bufferOffset") +
                                               lz_field(self, "_pos") +
                                               u_int(args, 0)));
  case IW_LENGTH:
    return zxv_number(
        lz_window_length(self, u_int(args, 0), u_int(args, 1), u_int(args, 2)));
  case IW_AVAILABLE:
    return zxv_number(lz_field(self, "_streamPos") - lz_field(self, "_pos"));
  case IW_REDUCE:
    lz_window_reduce(self, u_int(args, 0));
    break;
  }
  return zxv_undefined();
}

static zx_value lz_in_window_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("_bufferBase", zxv_null(), "__stream", zxv_null(),
                             "__ended", zxv_boolean(0));
  static const char *const fields[] = {"_bufferOffset", "_blockSize",   "_pos",
                                       "_streamPos",    "__keepBefore", "__keepAfter",
                                       "__posLimit",    "__lastSafe"};
  for (int i = 0; i < u_count(fields); i++) {
    u_number(self, fields[i], 0);
  }
  static const char *const names[] = {"MoveBlock",     "ReadBlock",
                                      "Create",        "SetStream",
                                      "ReleaseStream", "Init",
                                      "MovePos",       "GetIndexByte",
                                      "GetMatchLen",   "GetNumAvailableBytes",
                                      "ReduceOffsets"};
  lz_bind_all(self, lz_in_window_call, names, u_count(names));
  return gdx_identify(self, LZ_NAME "lz.InWindow");
}

enum {
  TREE_TYPE,
  TREE_INIT,
  TREE_MOVE,
  TREE_CREATE,
  TREE_MATCHES,
  TREE_SKIP,
  TREE_CUT
};

static LzTree lz_tree_load(zx_value self) {
  LzTree tree = {0};
  lz_tree_type(&tree, lz_field(self, "__hashBytes"));
  tree.offset = lz_field(self, "_bufferOffset");
  tree.pos = lz_field(self, "_pos");
  tree.end = lz_field(self, "_streamPos");
  tree.cycle_pos = lz_field(self, "__cyclePos");
  tree.cycle_size = lz_field(self, "__cycleSize");
  tree.longest = lz_field(self, "__longest");
  tree.cut = lz_field(self, "__cut");
  tree.hash_mask = lz_field(self, "__hashMask");
  tree.hash_count = lz_field(self, "__hashCount");
  return tree;
}

static void lz_tree_move(zx_value self) {
  int at = lz_field(self, "__cyclePos") + 1;
  u_number(self, "__cyclePos", at < lz_field(self, "__cycleSize") ? at : 0);
  lz_window_move(self);
}

static size_t lz_table_size(const LzTree *tree) {
  return ((size_t)tree->cycle_size * 2 + (size_t)tree->hash_count) * sizeof(int);
}

/* The object keeps its tables as the code units of a string, two bytes in each. A byte
 * string would need the Wasm C engine on a web page, which has no DOM. */
static void lz_tables_keep(zx_value self, const void *tables, size_t size) {
  u_set(self, "__tables", zxv_units_from(tables, (unsigned)(size / 2)));
}

/* One step on the tables of the object. Writes the matches to "found", if any. */
static int lz_tree_run(zx_value self, zx_value found) {
  LzTree tree = lz_tree_load(self);
  zx_value buffer = u_get(self, "_bufferBase"), tables = u_get(self, "__tables");
  if (u_is_null(buffer) || u_is_null(tables)) {
    lz_throw("NullPointerException", NULL);
  }
  int count = 0, size = zxv_length(buffer);
  size_t bytes = lz_table_size(&tree);
  uint8_t *data = malloc((size_t)size + 1);
  int *pairs = malloc(((size_t)tree.longest * 2 + 4) * sizeof(int));
  int *held = malloc(bytes + 1);
  if (data && pairs && held) {
    zxv_unit_data(tables, (unsigned short *)held, (unsigned)(bytes / 2));
    for (int i = 0; i < size; i++) {
      data[i] = (uint8_t)(u_int(buffer, i) & 255);
    }
    tree.data = data;
    tree.son = held;
    tree.hash = tree.son + (size_t)tree.cycle_size * 2;
    count = lz_tree_step(&tree, u_is_null(found) ? NULL : pairs);
    lz_tables_keep(self, held, bytes);
    for (int i = 0; i < count; i++) {
      zxv_set(found, zxv_number(i), zxv_number(pairs[i]));
    }
  }
  free(data);
  free(pairs);
  free(held);
  return count;
}

static zx_value lz_tree_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  LzTree tree = lz_tree_load(self);
  switch (u_int(binding, 1)) {
  case TREE_TYPE:
    u_set(self, "__hashBytes", u_at(args, 0));
    break;
  case TREE_INIT: {
    lz_window_init(self);
    size_t size = lz_table_size(&tree);
    char *zeros = calloc(size + 1, 1);
    if (!zeros) {
      lz_throw("OutOfMemoryError", NULL);
    }
    lz_tables_keep(self, zeros, size);
    free(zeros);
    u_number(self, "__cyclePos", 0);
    lz_window_reduce(self, -1);
    break;
  }
  case TREE_MOVE:
    lz_tree_move(self);
    break;
  case TREE_CREATE: {
    if (gdx_count(args) == 3) {
      /* The one of InWindow, which has no search tables. */
      return lz_in_window_call(zxv_list(self, zxv_number(IW_CREATE)), args);
    }
    int history = u_int(args, 0), before = u_int(args, 1), longest = u_int(args, 2),
        after = u_int(args, 3);
    if (!lz_tree_plan(&tree, history, longest)) {
      return zxv_boolean(0);
    }
    lz_window_create(self, history + before, longest + after,
                     (history + before + longest + after) / 2 + 256);
    u_number(self, "__cut", tree.cut);
    u_number(self, "__longest", longest);
    u_number(self, "__cycleSize", tree.cycle_size);
    u_number(self, "__hashMask", tree.hash_mask);
    u_number(self, "__hashCount", tree.hash_count);
    return zxv_boolean(1);
  }
  case TREE_MATCHES: {
    int count = lz_tree_run(self, u_at(args, 0));
    lz_tree_move(self);
    return zxv_number(count);
  }
  case TREE_SKIP:
    for (int i = u_int(args, 0); i; i--) {
      lz_tree_run(self, zxv_null());
      lz_tree_move(self);
    }
    break;
  case TREE_CUT:
    u_number(self, "__cut", u_int(args, 0));
    break;
  }
  return zxv_undefined();
}

static zx_value lz_tree_new(zx_value context, zx_value args) {
  zx_value self = lz_in_window_new(context, args);
  static const char *const fields[] = {"__cyclePos", "__cycleSize", "__longest",
                                       "__hashMask", "__hashCount"};
  for (int i = 0; i < u_count(fields); i++) {
    u_number(self, fields[i], 0);
  }
  u_number(self, "__cut", 255);
  u_number(self, "__hashBytes", 4);
  u_set(self, "__tables", zxv_null());
  static const char *const names[] = {"SetType",    "Init", "MovePos",    "Create",
                                      "GetMatches", "Skip", "SetCutValue"};
  lz_bind_all(self, lz_tree_call, names, u_count(names));
  return gdx_identify(self, LZ_NAME "lz.BinTree");
}
#endif
