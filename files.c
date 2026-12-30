#include "value.h"
#include "type_registry.h"
#include "file_handle.h"

/* Files for desktop programs. Importing this entry sets Gdx.files. */
#define FILES_NAME "com.badlogic.gdx.Files"

enum { FILES_GET = 5, FILES_EXTERNAL_PATH, FILES_LOCAL_PATH, FILES_AVAILABLE };

static zx_value files_call(zx_value binding, zx_value args) {
  int op = u_int(binding, 0);
  if (op == FILES_EXTERNAL_PATH) {
    return file_external_root();
  }
  if (op == FILES_LOCAL_PATH) {
    return file_local_root();
  }
  if (op == FILES_AVAILABLE) {
    return zxv_boolean(1);
  }
  return file_handle(file_path_of(u_at(args, 0)),
                     op == FILES_GET ? u_at(args, 1) : file_type_value(op));
}

static zx_value files_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  const char *names[] = {"classpath",
                         "internal",
                         "external",
                         "absolute",
                         "local",
                         "getFileHandle",
                         "getExternalStoragePath",
                         "getLocalStoragePath",
                         "isExternalStorageAvailable",
                         "isLocalStorageAvailable"};
  for (int i = 0; i < u_count(names); i++) {
    int op = i < FILES_AVAILABLE ? i : FILES_AVAILABLE;
    u_set(self, names[i], zxv_bind(files_call, zxv_list(zxv_number(op))));
  }
  return gdx_identify(self, FILES_NAME);
}

static void zx_module_init(void) {
  zxv_type_source(
      "export type FileKind = {ordinal(): number; name(): string; toString(): "
      "string};\n"
      "/** java.io.File, as FileHandle.file() and the list filters see it. */\n"
      "export interface FilePath { getPath(): string; getName(): string; getParent(): "
      "string | null; getParentFile(): FilePath | null; getAbsolutePath(): string; "
      "isAbsolute(): boolean; exists(): boolean; isDirectory(): boolean; isFile(): "
      "boolean; length(): number; lastModified(): number; delete(): boolean; mkdirs(): "
      "boolean; list(): string[] | null; equals(other: unknown): boolean; toString(): "
      "string; }\n"
      "/** Bytes are signed in an array and unsigned from read(). */\n"
      "export interface FileInput { read(): number; read(data: number[], offset?: "
      "number, length?: number): number; readAllBytes(): number[]; available(): "
      "number; skip(count: number): number; markSupported(): boolean; mark(limit: "
      "number): void; reset(): void; close(): void; }\n"
      "export interface FileReader { read(): number; read(data: number[], offset?: "
      "number, length?: number): number; readLine(): string | null; ready(): boolean; "
      "skip(count: number): number; markSupported(): boolean; mark(limit: number): "
      "void; reset(): void; close(): void; }\n"
      "export interface FileOutput { write(data: number | number[], offset?: number, "
      "length?: number): void; flush(): void; close(): void; }\n"
      "export interface FileWriter { write(data: number | string | number[], offset?: "
      "number, length?: number): void; append(text: string | number): FileWriter; "
      "flush(): void; close(): void; }\n"
      "export interface FileSource { read(data: number[], offset: number, length: "
      "number): number; close(): void; }\n"
      "type FileFilter = {accept(file: any, name?: any): boolean} | ((file: any, "
      "name?: "
      "any) => boolean);\n"
      "export interface FileHandle { path(): string; name(): string; extension(): "
      "string; nameWithoutExtension(): string; pathWithoutExtension(): string; type(): "
      "FileKind; file(): FilePath; read(bufferSize?: number): FileInput; "
      "reader(charset?: string): FileReader; reader(bufferSize: number, charset?: "
      "string): FileReader; readString(charset?: string | null): string; readBytes(): "
      "number[]; readBytes(data: number[], offset: number, size: number): number; "
      "write(append: boolean, bufferSize?: number): FileOutput; write(input: "
      "FileSource, append: boolean): void; writer(append: boolean, charset?: string | "
      "null): FileWriter; writeString(text: string, append: boolean, charset?: string "
      "| null): void; writeBytes(data: number[], append: boolean): void; "
      "writeBytes(data: number[], offset: number, length: number, append: boolean): "
      "void; list(filter?: string | FileFilter): FileHandle[]; isDirectory(): boolean; "
      "child(name: string): FileHandle; sibling(name: string): FileHandle; parent(): "
      "FileHandle; mkdirs(): void; exists(): boolean; delete(): boolean; "
      "deleteDirectory(): boolean; emptyDirectory(preserveTree?: boolean): void; "
      "copyTo(target: FileHandle): void; moveTo(target: FileHandle): void; length(): "
      "number; lastModified(): number; equals(other: unknown): boolean; hashCode(): "
      "number; toString(): string; }\n"
      "export declare const FileHandle: { new(file: string | {getPath(): string}): "
      "FileHandle; tempFile(prefix: string): FileHandle; tempDirectory(prefix: "
      "string): FileHandle; };\n"
      "/** Assign read() or write() for a file that lives elsewhere. */\n"
      "export interface FileHandleStream extends FileHandle {}\n"
      "export declare const FileHandleStream: { new(path: string): FileHandleStream; "
      "};\n"
      "export interface Files { getFileHandle(path: string, type: FileKind): "
      "FileHandle; classpath(path: string): FileHandle; internal(path: string): "
      "FileHandle; external(path: string): FileHandle; absolute(path: string): "
      "FileHandle; local(path: string): FileHandle; getExternalStoragePath(): string; "
      "isExternalStorageAvailable(): boolean; getLocalStoragePath(): string; "
      "isLocalStorageAvailable(): boolean; }\n"
      "export declare const Files: { new(): Files };\n");
  zxv_export("FileHandle", file_handle_class());
  zxv_export("FileHandleStream", gdx_register(zxv_bind(file_stream_new, zxv_null()),
                                              FILE_STREAM_NAME, 0, FILE_HANDLE_NAME));
  zxv_export("Files",
             gdx_register(zxv_bind(files_new, zxv_null()), FILES_NAME, 0, NULL));
  zx_value services = zxv_import("./services.c", "services");
  if (file_absent(u_get(services, "files"))) {
    u_set(services, "files", files_new(zxv_null(), zxv_array()));
  }
}
