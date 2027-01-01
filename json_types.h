#ifndef GDX_JSON_TYPES_H
#define GDX_JSON_TYPES_H

#define JSON_READER_TYPES                                                              \
  "/** Characters or signed bytes, as java.io.Reader and InputStream supply them. "    \
  "*/\n"                                                                               \
  "export interface JsonStream { read(data: number[], offset: number, length: "        \
  "number): number; close?(): void; }\n"                                               \
  "/** A stream or a FileHandle. */\n"                                                 \
  "export type JsonInput = JsonStream | {reader(charset?: string): JsonStream};\n"     \
  "/** Assign open(), attribute(), entity(), text() or close() to handle events. */\n" \
  "export interface XmlReader { parse(data: number[], offset: number, length: "        \
  "number): Element; parse(input: string | Uint8Array | JsonInput): Element; "         \
  "open?(name: string): void; attribute?(name: string, value: string): void; "         \
  "entity?(name: string): string | null; text?(text: string): void; close?(): "        \
  "void; }\n"                                                                          \
  "export declare const XmlReader: { new(): XmlReader };\n"                            \
  "export interface XmlTarget { write(text: any, offset?: number, length?: number): "  \
  "unknown; flush(): void; close(): void; }\n"                                         \
  "/** Writes names and values as they are, without escaping. */\n"                    \
  "export interface XmlWriter extends XmlTarget { indent: number; element(name: "      \
  "string, text?: unknown): XmlWriter; attribute(name: string, value: unknown): "      \
  "XmlWriter; text(text: unknown): XmlWriter; pop(): XmlWriter; append(text: "         \
  "string | number | null, start?: number, end?: number): this; }\n"                   \
  "export declare const XmlWriter: { new(writer: XmlTarget): XmlWriter };\n"           \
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
  "/** A stream of signed bytes, a DataInput or a FileHandle. */\n"                    \
  "export interface UBJsonReader { oldFormat: boolean; parse(input: "                  \
  "unknown): JsonValue; }\n"                                                           \
  "export declare const UBJsonReader: {new(): UBJsonReader};\n"                        \
  "/** A whole number is written as an int, or as a long when it needs one."           \
  " Any other number is written as a float when that keeps it, and as a "              \
  "double otherwise. */\n"                                                             \
  "export interface UBJsonWriter { object(name?: string): UBJsonWriter; "              \
  "array(name?: string): UBJsonWriter; name(name: string): UBJsonWriter; "             \
  "valueByte(value:number|number[]):UBJsonWriter; "                                    \
  "setByte(name:string,value:number|number[]):UBJsonWriter; "                          \
  "valueShort(value:number|number[]):UBJsonWriter; "                                   \
  "setShort(name:string,value:number|number[]):UBJsonWriter; "                         \
  "valueChar(value:number|number[]):UBJsonWriter; "                                    \
  "setChar(name:string,value:number|number[]):UBJsonWriter; "                          \
  "valueLong(value:number|number[]):UBJsonWriter; "                                    \
  "setLong(name:string,value:number|number[]):UBJsonWriter; "                          \
  "valueFloat(value:number|number[]):UBJsonWriter; "                                   \
  "setFloat(name:string,value:number|number[]):UBJsonWriter; "                         \
  "valueDouble(value:number|number[]):UBJsonWriter; "                                  \
  "setDouble(name:string,value:number|number[]):UBJsonWriter; "                        \
  "value(value?: unknown): UBJsonWriter; set(name: string, value?: "                   \
  "unknown): UBJsonWriter; pop(): UBJsonWriter; flush(): void; close(): "              \
  "void; }\n"                                                                          \
  "export declare const UBJsonWriter: {new(output: unknown): "                         \
  "UBJsonWriter};\n"                                                                   \
  "/** The java.util.Properties text format, for an ObjectMap of strings. "            \
  "*/\n"                                                                               \
  "export declare const PropertiesUtils: { load(properties: unknown, "                 \
  "reader: unknown): void; store(properties: unknown, writer: unknown, "               \
  "comment?: string | null): void };\n"                                                \
  "export interface JsonToken { chars: number[]; start: number; length: number; "      \
  "unescape: boolean; type: TokenType; equalsString(text: string | null): boolean; "   \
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
  "export declare const JsonMatcher: {new(...patterns: string[]): JsonMatcher; "       \
  "new(patterns: string[]): JsonMatcher};\n"
#endif
