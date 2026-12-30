#ifndef GDX_JSON_TYPES_H
#define GDX_JSON_TYPES_H

#define JSON_READER_TYPES                                                              \
  "/** Characters or signed bytes, as java.io.Reader and InputStream supply them. "    \
  "*/\n"                                                                               \
  "export interface JsonStream { read(data: number[], offset: number, length: "        \
  "number): number; close?(): void; }\n"                                               \
  "/** A stream or a FileHandle. */\n"                                                 \
  "export type JsonInput = JsonStream | {reader(charset?: string): JsonStream};\n"     \
  "/** An empty document gives null. */\n"                                             \
  "export interface BaseJsonReader { parse(input: string | Uint8Array | JsonInput): "  \
  "JsonValue; }\n"                                                                     \
  "export declare const BaseJsonReader: {readonly prototype: BaseJsonReader};\n"       \
  "export interface JsonReader extends BaseJsonReader { parse(data: number[], "        \
  "offset: number, length: number): JsonValue; parse(input: string | "                 \
  "Uint8Array | JsonInput): JsonValue; stop(): void; isStopped(): boolean; "           \
  "startObject?(name: string | null): void; startArray?(name: string | null): void; "  \
  "pop?(): void; "                                                                     \
  "string?(name: string | null, value: string | null): void; bool?(name: string | "    \
  "null, value: boolean): void; "                                                      \
  "number?(name: string | null, value: number, text: string): void; unescape?(text: "  \
  "string): string; }\n"                                                               \
  "export declare const JsonReader: {new(): JsonReader};\n"                            \
  "export interface JsonToken { chars: number[]; start: number; length: number; "      \
  "unescape: boolean; type: AssetEnum; equalsString(text: string | null): boolean; "   \
  "toString(): string; value(): JsonValue; }\n"                                        \
  "export declare const JsonToken: {readonly prototype: JsonToken};\n"                 \
  "export interface JsonSkimmer { parse(data: number[], offset: number, length: "      \
  "number): void; parse(input: string | Uint8Array | JsonInput): void; stop(): "       \
  "void; isStopped(): boolean; "                                                       \
  "push?(name: JsonToken | null, object: boolean): void; pop?(): void; "               \
  "value?(name: JsonToken | null, value: JsonToken): void; }\n"                        \
  "export declare const JsonSkimmer: {new(): JsonSkimmer};\n"                          \
  "export interface JsonProcessor { process(value: JsonValue): void; }\n"              \
  "export declare const Processor: {readonly prototype: JsonProcessor};\n"             \
  "type JsonHandler = JsonProcessor | ((value: JsonValue) => void) | null;\n"          \
  "export interface JsonMatcher extends JsonSkimmer { addPattern(pattern: string, "    \
  "processor?: JsonHandler): number; setProcessor(processor: JsonHandler): void; "     \
  "parseValue(data: number[], offset: number, length: number): JsonValue; "            \
  "parseValue(input: string | Uint8Array | JsonInput): JsonValue; depth(): number; "   \
  "pattern(): number; path(): string; parent(up?: number): string; end(): void; "      \
  "reject(pattern?: number): void; rejectAll(): void; clear(pattern?: number): "       \
  "void; clearAll(): void; parseStart?(): void; "                                      \
  "parseEnd?(): void; process?(value: JsonValue): void; }\n"                           \
  "export declare const JsonMatcher: {new(...patterns: string[]): JsonMatcher};\n"
#endif
