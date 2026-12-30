#include "value.h"
#include "type_registry.h"
#include "range_objects.h"

/* The range coder package of libGDX 1.14.2 (Apache-2.0). */
static void zx_module_init(void) {
  zxv_type_source(
      "export interface Encoder { SetStream(output: unknown): void; "
      "ReleaseStream(): void; Init(): void; FlushData(): void; FlushStream(): void; "
      "ShiftLow(): void; EncodeDirectBits(value: number, bits: number): void; "
      "GetProcessedSizeAdd(): number; Encode(models: number[], index: number, bit: "
      "number): void; }\n"
      "export declare const Encoder: { new(): Encoder; readonly "
      "kNumBitPriceShiftBits: number; InitBitModels(models: number[]): void; "
      "GetPrice(model: number, bit: number): number; GetPrice0(model: number): number; "
      "GetPrice1(model: number): number; };\n"
      "export interface Decoder { SetStream(input: unknown): void; "
      "ReleaseStream(): void; Init(): void; DecodeDirectBits(bits: number): number; "
      "DecodeBit(models: number[], index: number): number; }\n"
      "export declare const Decoder: { new(): Decoder; InitBitModels(models: "
      "number[]): void; };\n"
      "export interface BitTreeEncoder { Init(): void; Encode(encoder: Encoder, "
      "symbol: number): void; ReverseEncode(encoder: Encoder, symbol: number): "
      "void; GetPrice(symbol: number): number; ReverseGetPrice(symbol: number): "
      "number; }\n"
      "export declare const BitTreeEncoder: { new(levels: number): BitTreeEncoder; "
      "ReverseEncode(models: number[], start: number, encoder: Encoder, levels: "
      "number, symbol: number): void; ReverseGetPrice(models: number[], start: number, "
      "levels: number, symbol: number): number; };\n"
      "export interface BitTreeDecoder { Init(): void; Decode(decoder: Decoder): "
      "number; ReverseDecode(decoder: Decoder): number; }\n"
      "export declare const BitTreeDecoder: { new(levels: number): BitTreeDecoder; "
      "ReverseDecode(models: number[], start: number, decoder: Decoder, levels: "
      "number): number; };\n");
  lz_fill_prices();
  zxv_export("Encoder", lz_out_class());
  zxv_export("Decoder", lz_in_class());
  zxv_export("BitTreeEncoder", lz_bits_class(0));
  zxv_export("BitTreeDecoder", lz_bits_class(1));
}
