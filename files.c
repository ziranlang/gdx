#include "value.h"
#include "type_registry.h"
#include "file_handle.h"
#include "file_resolvers.h"
#include "preferences.h"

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
  static const char *const names[] = {"classpath",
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
      "import type { FileType } from \"./contracts.c\";\n"
      "import type { Resolution as GdxResolution } from \"./records.c\";\n"
      "export type FileKind = {ordinal(): number; name(): string; toString(): "
      "string};\n"
      "/** java.io.File on a system with / in its paths. */\n"
      "export interface File { getPath(): string; getName(): string; getParent(): "
      "string | null; getParentFile(): File | null; getAbsolutePath(): string; "
      "getAbsoluteFile(): File; getCanonicalPath(): string; getCanonicalFile(): File; "
      "isAbsolute(): boolean; exists(): boolean; isDirectory(): boolean; isFile(): "
      "boolean; isHidden(): boolean; canRead(): boolean; canWrite(): boolean; "
      "canExecute(): boolean; length(): number; lastModified(): number; delete(): "
      "boolean; mkdir(): boolean; mkdirs(): boolean; createNewFile(): boolean; "
      "renameTo(target: File): boolean; list(filter?: FilenameFilter | null): string[] "
      "| null; listFiles(filter?: FileFilter | FilenameFilter | null): File[] | null; "
      "equals(other: unknown): boolean; hashCode(): number; compareTo(other: File): "
      "number; toString(): string; }\n"
      "export declare const File: { new(path: string): File; new(parent: string | File "
      "| null, child: string): File; readonly separator: string; readonly "
      "separatorChar: number; readonly pathSeparator: string; readonly "
      "pathSeparatorChar: number; };\n"
      "export type FileFilter = ((file: File) => boolean) | { accept(file: File): "
      "boolean };\n"
      "export declare const FileFilter: object;\n"
      "export type FilenameFilter = ((directory: File, name: string) => boolean) | { "
      "accept(directory: File, name: string): boolean };\n"
      "export declare const FilenameFilter: object;\n"
      "export type FilePath = File;\n"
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
      "export interface FileHandle { path(): string; name(): string; extension(): "
      "string; nameWithoutExtension(): string; pathWithoutExtension(): string; type(): "
      "FileType; file(): FilePath; read(bufferSize?: number): FileInput; "
      "reader(charset?: string): FileReader; reader(bufferSize: number, charset?: "
      "string): FileReader; readString(charset?: string | null): string; readBytes(): "
      "number[]; readBytes(data: number[], offset: number, size: number): number; "
      "write(append: boolean, bufferSize?: number): FileOutput; write(input: "
      "FileSource, append: boolean): void; writer(append: boolean, charset?: string | "
      "null): FileWriter; writeString(text: string, append: boolean, charset?: string "
      "| null): void; writeBytes(data: number[], append: boolean): void; "
      "writeBytes(data: number[], offset: number, length: number, append: boolean): "
      "void; list(filter?: string | FileFilter | FilenameFilter): FileHandle[]; "
      "isDirectory(): boolean; "
      "child(name: string): FileHandle; sibling(name: string): FileHandle; parent(): "
      "FileHandle; mkdirs(): void; exists(): boolean; delete(): boolean; "
      "deleteDirectory(): boolean; emptyDirectory(preserveTree?: boolean): void; "
      "copyTo(target: FileHandle): void; moveTo(target: FileHandle): void; length(): "
      "number; lastModified(): number; equals(other: unknown): boolean; hashCode(): "
      "number; toString(): string; map(mode?:string): any; }\n"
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
      "export declare const Files: { new(): Files };\n"
      "export interface FileHandleResolver { resolve(name: string): FileHandle; }\n"
      "export declare const FileHandleResolver: {};\n"
      "export type ClasspathFileHandleResolver = FileHandleResolver;\n"
      "export type InternalFileHandleResolver = FileHandleResolver;\n"
      "export type ExternalFileHandleResolver = FileHandleResolver;\n"
      "export type AbsoluteFileHandleResolver = FileHandleResolver;\n"
      "export type LocalFileHandleResolver = FileHandleResolver;\n"
      "export type ResolutionFileResolver = FileHandleResolver;\n"
      "export declare const ClasspathFileHandleResolver: { new(): FileHandleResolver "
      "};\n"
      "export declare const InternalFileHandleResolver: { new(): FileHandleResolver "
      "};\n"
      "export declare const ExternalFileHandleResolver: { new(): FileHandleResolver "
      "};\n"
      "export declare const AbsoluteFileHandleResolver: { new(): FileHandleResolver "
      "};\n"
      "export declare const LocalFileHandleResolver: { new(): FileHandleResolver };\n"
      "export interface PrefixFileHandleResolver extends FileHandleResolver { "
      "getBaseResolver(): FileHandleResolver; setBaseResolver(base: "
      "FileHandleResolver): void; getPrefix(): string; setPrefix(prefix: string): "
      "void; }\n"
      "export declare const PrefixFileHandleResolver: { new(base: FileHandleResolver | "
      "null, "
      "prefix: string): PrefixFileHandleResolver };\n"
      "interface Resolution { readonly portraitWidth: number; readonly "
      "portraitHeight: number; readonly folder: string | null; }\n"
      "export declare const ResolutionFileResolver: { new(base: FileHandleResolver | "
      "null, "
      "...sizes: Resolution[]): FileHandleResolver; new(base: FileHandleResolver | "
      "null, sizes: Resolution[]): FileHandleResolver; choose(...sizes: Resolution[]): "
      "GdxResolution; choose(sizes: Resolution[]): GdxResolution; };\n"
      "/** Kept in a file once flush() is called. */\n"
      "export interface Preferences { putBoolean(key: string, value: boolean): "
      "Preferences; putInteger(key: string, value: number): Preferences; putLong(key: "
      "string, value: number): Preferences; putFloat(key: string, value: number): "
      "Preferences; putString(key: string, value: string): Preferences; put(values: "
      "Map<string, boolean | number | string>): Preferences; getBoolean(key: string, "
      "other?: boolean): boolean; getInteger(key: string, other?: number): number; "
      "getLong(key: string, other?: number): number; getFloat(key: string, other?: "
      "number): number; getString(key: string, other?: string): string; get(): "
      "Map<string, string>; contains(key: string): boolean; clear(): void; remove(key: "
      "string): void; flush(): void; }\n"
      "export declare const Preferences: { new(file: FileHandle): Preferences };\n"
      "export type MapMode = string;\n"
      "export declare const MapMode:{readonly READ_ONLY:string; readonly "
      "READ_WRITE:string; readonly PRIVATE:string;};\n"
      "export declare const FileChannel:{readonly MapMode: typeof MapMode;};");
  zx_value modes =
      zxv_record("READ_ONLY", zxv_string("READ_ONLY"), "READ_WRITE",
                 zxv_string("READ_WRITE"), "PRIVATE", zxv_string("PRIVATE"));
  zxv_export("MapMode", modes);
  zxv_export("FileChannel", zxv_record("MapMode", modes));
  zxv_export("File", file_object_class());
  zxv_export("FileFilter", gdx_register(zxv_object(), "java.io.FileFilter", 0, NULL));
  zxv_export("FilenameFilter",
             gdx_register(zxv_object(), "java.io.FilenameFilter", 0, NULL));
  zxv_export("FileHandle", file_handle_class());
  zxv_export("FileHandleStream", gdx_register(zxv_bind(file_stream_new, zxv_null()),
                                              FILE_STREAM_NAME, 0, FILE_HANDLE_NAME));
  zxv_export("Files",
             gdx_register(zxv_bind(files_new, zxv_null()), FILES_NAME, 0, NULL));
  zxv_export("FileHandleResolver", gdx_register(zxv_object(), RESOLVER_NAME, 0, NULL));
  zxv_export("ClasspathFileHandleResolver", resolver_class(FILES_CLASSPATH));
  zxv_export("InternalFileHandleResolver", resolver_class(FILES_INTERNAL));
  zxv_export("ExternalFileHandleResolver", resolver_class(FILES_EXTERNAL));
  zxv_export("AbsoluteFileHandleResolver", resolver_class(FILES_ABSOLUTE));
  zxv_export("LocalFileHandleResolver", resolver_class(FILES_LOCAL));
  zxv_export("PrefixFileHandleResolver",
             gdx_register(zxv_bind(resolver_prefix_new, zxv_null()),
                          LOADERS_NAME "resolvers.PrefixFileHandleResolver", 0, NULL));
  zx_value sizes = gdx_register(zxv_bind(resolution_resolver_new, zxv_null()),
                                RESOLUTION_NAME, 0, NULL);
  u_set(sizes, "choose", zxv_bind(resolution_choose, zxv_null()));
  zxv_export("ResolutionFileResolver", sizes);
  zxv_export("Preferences", gdx_register(zxv_bind(preferences_new, zxv_null()),
                                         PREFERENCES_NAME, 0, NULL));
  zx_value services = zxv_import("./services.c", "services");
  if (file_absent(u_get(services, "files"))) {
    u_set(services, "files", files_new(zxv_null(), zxv_array()));
  }
  u_set(services, "preferences",
        zxv_bind(preferences_named, zxv_new_map(zxv_undefined())));
}
