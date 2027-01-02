#include "value.h"
#include "type_registry.h"
#include "lzma_finder.h"

/* The LZMA package of libGDX 1.14.2 (Apache-2.0). */

/* What a running call works on, outside the reach of an error in a stream. */
static LzEncoder *lz_encoding;
static LzDecoder *lz_decoding;

static zx_value lz_null_check(zx_value stream) {
  if (u_is_null(stream) || u_is_undefined(stream)) {
    lz_throw("NullPointerException", NULL);
  }
  return stream;
}

/* Reads the whole input. Match positions are ints that must not run out. */
static uint8_t *lz_read_input(zx_value stream, int *size) {
  zx_value parts = zxv_array(), counts = zxv_array();
  double total = 0;
  for (;;) {
    zx_value part = lz_zeros(LZ_SEND);
    int count = zxv_as_number(
        gdx_invoke(stream, "read", zxv_list(part, zxv_number(0), zxv_number(LZ_SEND))));
    if (count < 0) {
      break;
    }
    u_push(parts, part);
    u_push(counts, zxv_number(count));
    total += count;
  }
  uint8_t *data = total < LZ_POSITION_END - 256 ? malloc((size_t)total + 8) : NULL;
  if (!data) {
    lz_throw("OutOfMemoryError", NULL);
  }
  *size = 0;
  for (int i = 0, n = zxv_length(parts); i < n; i++) {
    zx_value part = u_at(parts, i);
    for (int k = 0, count = u_int(counts, i); k < count; k++) {
      data[(*size)++] = (uint8_t)(u_int(part, k) & 255);
    }
  }
  return data;
}

static void lz_write_out(LzEncoder *e, zx_value out) {
  for (size_t sent = 0; sent < e->rc.used;) {
    int count = e->rc.used - sent < LZ_SEND ? (int)(e->rc.used - sent) : LZ_SEND;
    zx_value bytes = zxv_array();
    for (int i = 0; i < count; i++) {
      u_push(bytes, zxv_number((signed char)e->rc.out[sent + i]));
    }
    gdx_invoke(out, "write", zxv_list(bytes, zxv_number(0), zxv_number(count)));
    sent += count;
  }
  e->rc.used = 0;
}

static zx_value lz_encoder_run(zx_value streams, zx_value args) {
  LzEncoder *e = lz_encoding;
  LzTree *tree = &e->tree;
  zx_value out = u_at(streams, 1), progress = u_at(streams, 2);
  int size;
  tree->data = lz_read_input(lz_null_check(u_at(streams, 0)), &size);
  lz_null_check(out);
  lz_tree_type(tree, e->finder ? 4 : 2);
  lz_tree_plan(tree, e->dictionary, e->fast_bytes);
  tree->offset = -1;
  tree->pos = 1;
  tree->end = size + 1;
  /* The complete input is resident. No match can refer to a position beyond
     it, even when the stream advertises a much larger dictionary. Keep the
     dictionary's hash mask so collision order and encoded bytes do not change. */
  if (tree->cycle_size > size + 1) {
    tree->cycle_size = size + 1;
  }
  tree->son = calloc((size_t)tree->cycle_size * 2, sizeof(int));
  tree->hash = calloc((size_t)tree->hash_count, sizeof(int));
  e->literals = malloc(((size_t)0x300 << (e->lc + e->lp)) * sizeof(short));
  if (!tree->son || !tree->hash || !e->literals) {
    lz_throw("OutOfMemoryError", NULL);
  }
  lz_prepare(e);
  int position = 0;
  while ((position = lz_block(e, position)) >= 0) {
    double done = (double)(e->rc.cache_size + e->rc.position + 4);
    lz_write_out(e, out);
    if (u_is_object(progress)) {
      gdx_invoke(progress, "SetProgress",
                 zxv_list(zxv_number(position), zxv_number(done)));
    }
  }
  lz_write_out(e, out);
  gdx_invoke(out, "flush", zxv_array());
  return zxv_undefined();
}

static zx_value lz_checked(zx_value result) {
  if (!zxv_truth(u_at(result, 0))) {
    zxv_throw(u_at(result, 1));
  }
  return u_at(result, 1);
}

static void lz_encoder_code(zx_value self, zx_value in, zx_value out,
                            zx_value progress) {
  LzEncoder *e = calloc(1, sizeof *e), *outer = lz_encoding;
  if (!e) {
    lz_throw("OutOfMemoryError", NULL);
  }
  e->dictionary = u_num(self, "__dictionary");
  e->fast_bytes = u_num(self, "__fastBytes");
  e->finder = u_num(self, "__finder");
  e->lc = u_num(self, "__lc");
  e->lp = u_num(self, "__lp");
  e->pb = u_num(self, "__pb");
  e->end_mark = zxv_truth(u_get(self, "__endMark"));
  while (e->dictionary > 1 << (e->slot_count / 2)) {
    e->slot_count += 2;
  }
  lz_encoding = e;
  zx_value result = zxv_protect(zxv_bind(lz_encoder_run, zxv_list(in, out, progress)));
  lz_encoding = outer;
  free((void *)e->tree.data);
  free(e->tree.son);
  free(e->tree.hash);
  free(e->literals);
  free(e->rc.out);
  free(e);
  lz_checked(result);
  u_set(self, "__coded", zxv_boolean(1));
}

static void lz_write_properties(zx_value self, zx_value out) {
  zx_value bytes = zxv_array();
  int first = (int)((u_num(self, "__pb") * 5 + u_num(self, "__lp")) * 9 +
                    u_num(self, "__lc")),
      dictionary = u_num(self, "__dictionary");
  u_push(bytes, zxv_number((signed char)first));
  for (int i = 0; i < 4; i++) {
    u_push(bytes, zxv_number((signed char)(dictionary >> (8 * i))));
  }
  gdx_invoke(lz_null_check(out), "write",
             zxv_list(bytes, zxv_number(0), zxv_number(5)));
}

enum {
  LE_CODE,
  LE_BLOCK,
  LE_ALGORITHM,
  LE_DICTIONARY,
  LE_END_MARK,
  LE_MODEL,
  LE_FINDER,
  LE_FAST_BYTES,
  LE_PROPERTIES
};

static zx_value lz_encoder_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), value = 0;
  if (zxv_is_number(first)) {
    value = u_int(args, 0);
  }
  switch (op) {
  case LE_CODE:
    lz_encoder_code(self, first, u_at(args, 1), u_at(args, 4));
    break;
  case LE_BLOCK:
    /* Only Code() starts a stream, so there is never a block left here. */
    zxv_set(first, zxv_number(0), zxv_number(0));
    zxv_set(u_at(args, 1), zxv_number(0), zxv_number(0));
    zxv_set(u_at(args, 2), zxv_number(0), zxv_boolean(1));
    if (!zxv_truth(u_get(self, "__coded"))) {
      lz_throw("NullPointerException", NULL);
    }
    break;
  case LE_ALGORITHM:
    return zxv_boolean(1);
  case LE_DICTIONARY:
    if (value < 1 || value > 1 << 29) {
      return zxv_boolean(0);
    }
    u_number(self, "__dictionary", value);
    return zxv_boolean(1);
  case LE_END_MARK:
    u_set(self, "__endMark", zxv_boolean(zxv_truth(first)));
    break;
  case LE_MODEL: {
    int lp = u_int(args, 1), pb = u_int(args, 2);
    if (lp < 0 || lp > 4 || value < 0 || value > 8 || pb < 0 || pb > 4) {
      return zxv_boolean(0);
    }
    u_number(self, "__lc", value);
    u_number(self, "__lp", lp);
    u_number(self, "__pb", pb);
    return zxv_boolean(1);
  }
  case LE_FINDER:
    if (value < 0 || value > 2) {
      return zxv_boolean(0);
    }
    u_number(self, "__finder", value);
    return zxv_boolean(1);
  case LE_FAST_BYTES:
    if (value < 5 || value > LZ_LONGEST) {
      return zxv_boolean(0);
    }
    u_number(self, "__fastBytes", value);
    return zxv_boolean(1);
  case LE_PROPERTIES:
    lz_write_properties(self, first);
  }
  return zxv_undefined();
}

static zx_value lz_encoder_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  static const char *const fields[] = {"__dictionary", "__fastBytes", "__finder",
                                       "__lc",         "__lp",        "__pb"};
  int values[] = {1 << 22, 32, 1, 3, 0, 2};
  for (int i = 0; i < u_count(fields); i++) {
    u_number(self, fields[i], values[i]);
  }
  u_set(self, "__endMark", zxv_boolean(0));
  u_set(self, "__coded", zxv_boolean(0));
  static const char *const names[] = {"Code",
                                      "CodeOneBlock",
                                      "SetAlgorithm",
                                      "SetDictionarySize",
                                      "SetEndMarkerMode",
                                      "SetLcLpPb",
                                      "SetMatchFinder",
                                      "SetNumFastBytes",
                                      "WriteCoderProperties"};
  lz_bind_all(self, lz_encoder_call, names, u_count(names));
  return gdx_identify(self, LZ_NAME "lzma.Encoder");
}

static zx_value lz_decoder_run(zx_value context, zx_value args) {
  LzDecoder *d = lz_decoding;
  return zxv_boolean(lz_decode_all(d, u_at(context, 0), u_at(context, 1),
                                   zxv_as_number(u_at(context, 2))));
}

static zx_value lz_decoder_code(zx_value self, zx_value in, zx_value out,
                                zx_value size) {
  zx_value properties = u_get(self, "__properties");
  if (u_is_null(properties)) {
    lz_throw("NullPointerException", NULL);
  }
  LzDecoder *d = calloc(1, sizeof *d), *outer = lz_decoding;
  if (!d) {
    lz_throw("OutOfMemoryError", NULL);
  }
  d->lc = u_int(properties, 0);
  d->lp = u_int(properties, 1);
  d->pb = u_int(properties, 2);
  d->dictionary = u_int(properties, 3);
  d->window_size = d->dictionary > 1 << 12 ? d->dictionary : 1 << 12;
  d->window = calloc((size_t)d->window_size, 1);
  d->literals = malloc(((size_t)0x300 << (d->lc + d->lp)) * sizeof(short));
  zx_value result = zxv_null();
  if (d->window && d->literals) {
    lz_decoding = d;
    result = zxv_protect(zxv_bind(lz_decoder_run, zxv_list(in, out, size)));
    lz_decoding = outer;
  }
  free(d->window);
  free(d->literals);
  free(d);
  if (u_is_null(result)) {
    lz_throw("OutOfMemoryError", NULL);
  }
  return lz_checked(result);
}

static int lz_set_properties(zx_value self, zx_value data) {
  if (zxv_length(data) < 5) {
    return 0;
  }
  int packed = u_int(data, 0) & 255, pb = packed / 45;
  uint32_t dictionary = 0;
  for (int i = 0; i < 4; i++) {
    dictionary |= (uint32_t)(u_int(data, 1 + i) & 255) << (8 * i);
  }
  if (pb > 4) {
    return 0;
  }
  /* A refused size keeps the one from before. */
  zx_value old = u_get(self, "__properties");
  int size = (int)dictionary;
  u_set(self, "__properties",
        zxv_list(zxv_number(packed % 9), zxv_number(packed / 9 % 5), zxv_number(pb),
                 size >= 0        ? zxv_number(size)
                 : u_is_null(old) ? zxv_number(0)
                                  : u_at(old, 3)));
  return size >= 0;
}

static zx_value lz_decoder_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  return u_int(binding, 1) ? zxv_boolean(lz_set_properties(self, first))
                           : lz_decoder_code(self, first, u_at(args, 1), u_at(args, 2));
}

static zx_value lz_decoder_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("__properties", zxv_null());
  static const char *const names[] = {"Code", "SetDecoderProperties"};
  lz_bind_all(self, lz_decoder_call, names, 2);
  return gdx_identify(self, LZ_NAME "lzma.Decoder");
}

/* The .lzma file format: the properties, the size in eight bytes and the data. */
static zx_value lz_compress(zx_value context, zx_value args) {
  zx_value in = u_at(args, 0), out = u_at(args, 1),
           encoder = lz_encoder_new(zxv_null(), zxv_array());
  u_number(encoder, "__dictionary", 1 << 23);
  u_number(encoder, "__fastBytes", 128);
  lz_write_properties(encoder, out);
  double size = zxv_as_number(gdx_invoke(lz_null_check(in), "available", zxv_array()));
  for (int i = 0; i < 8; i++) {
    int byte = size == 0 ? 255 : (int)fmod(floor(size / pow(256, i)), 256);
    gdx_invoke(out, "write", zxv_list(zxv_number(byte)));
  }
  lz_encoder_code(encoder, in, out, zxv_null());
  return zxv_undefined();
}

static zx_value lz_decompress(zx_value context, zx_value args) {
  zx_value in = lz_null_check(u_at(args, 0)), data = lz_zeros(5),
           decoder = lz_decoder_new(zxv_null(), zxv_array());
  if (zxv_as_number(
          gdx_invoke(in, "read", zxv_list(data, zxv_number(0), zxv_number(5)))) != 5) {
    lz_throw("RuntimeException", "input .lzma file is too short");
  }
  if (!lz_set_properties(decoder, data)) {
    lz_throw("RuntimeException", "Incorrect stream properties");
  }
  double size = 0;
  int last = 0;
  for (int i = 0; i < 8; i++) {
    last = zxv_as_number(gdx_invoke(in, "read", zxv_array()));
    if (last < 0) {
      lz_throw("RuntimeException", "Can't read stream size");
    }
    size += last * pow(256, i);
  }
  /* A negative size means that an end marker follows the data. */
  if (!zxv_truth(lz_decoder_code(decoder, in, u_at(args, 1),
                                 zxv_number(last > 127 ? -1 : size)))) {
    lz_throw("RuntimeException", "Error in data stream");
  }
  return zxv_undefined();
}

static zx_value lz_plain_new(zx_value context, zx_value args) {
  return gdx_identify(zxv_object(), LZ_NAME "Lzma");
}

static void zx_module_init(void) {
  zxv_type_source(
      "/** Signed bytes in arrays, as java.io.InputStream and OutputStream use. */\n"
      "export interface ByteInput { read(): number; read(data: number[], offset: "
      "number, length: number): number; }\n"
      "export interface ByteOutput { write(value: number): void; write(data: number[], "
      "offset: number, length: number): void; flush(): void; }\n"
      "export interface Lzma {}\n"
      "/** The .lzma file format. */\n"
      "export declare const Lzma: { new(): Lzma; compress(input: unknown, output: "
      "unknown): void; decompress(input: unknown, output: unknown): void; };\n"
      "export interface ICodeProgress { SetProgress(inSize: number, outSize: number): "
      "void; }\n"
      "export declare const ICodeProgress: {};\n"
      "export interface InWindow { _bufferBase: number[]; _bufferOffset: number; "
      "_blockSize: number; _pos: number; _streamPos: number; MoveBlock(): void; "
      "ReadBlock(): void; Create(keepSizeBefore: number, keepSizeAfter: number, "
      "keepSizeReserv: number): void; SetStream(input: unknown): void; "
      "ReleaseStream(): void; Init(): void; MovePos(): void; GetIndexByte(index: "
      "number): number; GetMatchLen(index: number, distance: number, limit: number): "
      "number; GetNumAvailableBytes(): number; ReduceOffsets(subValue: number): void; "
      "}\n"
      "export declare const InWindow: { new(): InWindow };\n"
      "export interface BinTree { _bufferBase: number[]; _bufferOffset: number; "
      "_blockSize: number; _pos: number; _streamPos: number; SetType(hashBytes: "
      "number): void; Init(): void; MovePos(): void; Create(historySize: number, "
      "keepBefore: number, matchMaxLen: number, keepAfter: number): boolean; "
      "GetMatches(distances: number[]): number; Skip(count: number): void; "
      "SetCutValue(value: number): void; SetStream(input: unknown): void; "
      "ReleaseStream(): void; GetIndexByte(index: number): number; GetMatchLen(index: "
      "number, distance: number, limit: number): number; GetNumAvailableBytes(): "
      "number; ReduceOffsets(subValue: number): void; MoveBlock(): void; ReadBlock(): "
      "void; Create(keepSizeBefore: number, keepSizeAfter: number, keepSizeReserv: "
      "number): void; }\n"
      "export declare const BinTree: { new(): BinTree };\n"
      "export interface OutWindow { Create(windowSize: number): void; "
      "SetStream(output: unknown): void; ReleaseStream(): void; Init(solid: boolean): "
      "void; Flush(): void; CopyBlock(distance: number, length: number): void; "
      "PutByte(value: number): void; GetByte(distance: number): number; }\n"
      "export declare const OutWindow: { new(): OutWindow };\n"
      "export interface Encoder { Code(input: unknown, output: unknown, inSize: "
      "number, outSize: number, progress: ICodeProgress | null): void; "
      "CodeOneBlock(inSize: number[], outSize: number[], finished: boolean[]): void; "
      "SetAlgorithm(value: number): boolean; SetDictionarySize(size: number): boolean; "
      "SetEndMarkerMode(write: boolean): void; SetLcLpPb(lc: number, lp: number, pb: "
      "number): boolean; SetMatchFinder(type: number): boolean; SetNumFastBytes(count: "
      "number): boolean; WriteCoderProperties(output: unknown): void; }\n"
      "export declare const Encoder: { new(): Encoder; readonly "
      "EMatchFinderTypeBT2: number; readonly EMatchFinderTypeBT4: number; readonly "
      "kNumLenSpecSymbols: number; readonly kPropSize: number; };\n"
      "export interface Decoder { Code(input: unknown, output: unknown, outSize: "
      "number): boolean; SetDecoderProperties(data: number[]): boolean; }\n"
      "export declare const Decoder: { new(): Decoder };\n");
  lz_fill_prices();
  for (int i = 0; i < 256; i++) {
    lz_crc_table[i] = lz_crc(i);
  }
  zx_value lzma = gdx_register(zxv_bind(lz_plain_new, zxv_null()), LZ_NAME "Lzma",
                               GDX_DEFAULT_CTOR, NULL);
  u_set(lzma, "compress", zxv_bind(lz_compress, zxv_null()));
  u_set(lzma, "decompress", zxv_bind(lz_decompress, zxv_null()));
  zxv_export("Lzma", lzma);
  zxv_export("ICodeProgress",
             gdx_register(zxv_object(), LZ_NAME "ICodeProgress", 0, NULL));
  zxv_export("InWindow", gdx_register(zxv_bind(lz_in_window_new, zxv_null()),
                                      LZ_NAME "lz.InWindow", GDX_DEFAULT_CTOR, NULL));
  zxv_export("BinTree",
             gdx_register(zxv_bind(lz_tree_new, zxv_null()), LZ_NAME "lz.BinTree",
                          GDX_DEFAULT_CTOR, LZ_NAME "lz.InWindow"));
  zxv_export("OutWindow", gdx_register(zxv_bind(lz_window_new, zxv_null()),
                                       LZ_NAME "lz.OutWindow", GDX_DEFAULT_CTOR, NULL));
  zx_value encoder = gdx_register(zxv_bind(lz_encoder_new, zxv_null()),
                                  LZ_NAME "lzma.Encoder", GDX_DEFAULT_CTOR, NULL);
  static const char *const names[] = {"EMatchFinderTypeBT2", "EMatchFinderTypeBT4",
                                      "kNumLenSpecSymbols", "kPropSize"};
  int values[] = {0, 1, 16, 5};
  for (int i = 0; i < 4; i++) {
    u_number(encoder, names[i], values[i]);
  }
  zxv_export("Encoder", encoder);
  zxv_export("Decoder", gdx_register(zxv_bind(lz_decoder_new, zxv_null()),
                                     LZ_NAME "lzma.Decoder", GDX_DEFAULT_CTOR, NULL));
}
