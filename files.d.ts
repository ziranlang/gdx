// Generated from the ZX01 image descriptor table.
export interface Files {
  getFileHandle: (arg0: string, arg1: FileKind) => FileHandle;
  classpath: (arg0: string) => FileHandle;
  internal: (arg0: string) => FileHandle;
  external: (arg0: string) => FileHandle;
  absolute: (arg0: string) => FileHandle;
  local: (arg0: string) => FileHandle;
  getExternalStoragePath: () => string;
  isExternalStorageAvailable: () => boolean;
  getLocalStoragePath: () => string;
  isLocalStorageAvailable: () => boolean;
}

export type FileKind = {
  ordinal: () => number;
  name: () => string;
  toString: () => string;
};

export interface FileHandle {
  path: () => string;
  name: () => string;
  extension: () => string;
  nameWithoutExtension: () => string;
  pathWithoutExtension: () => string;
  type: () => FileKind;
  file: () => FilePath;
  read: (arg0?: number) => FileInput;
  reader: ((arg0?: string) => FileReader) &
    ((arg0: number, arg1?: string) => FileReader);
  readString: (arg0?: string | null) => string;
  readBytes: (() => number[]) &
    ((arg0: number[], arg1: number, arg2: number) => number);
  write: ((arg0: boolean, arg1?: number) => FileOutput) &
    ((arg0: FileSource, arg1: boolean) => void);
  writer: (arg0: boolean, arg1?: string | null) => FileWriter;
  writeString: (arg0: string, arg1: boolean, arg2?: string | null) => void;
  writeBytes: ((arg0: number[], arg1: boolean) => void) &
    ((arg0: number[], arg1: number, arg2: number, arg3: boolean) => void);
  list: (arg0?: string | FileFilter) => FileHandle[];
  isDirectory: () => boolean;
  child: (arg0: string) => FileHandle;
  sibling: (arg0: string) => FileHandle;
  parent: () => FileHandle;
  mkdirs: () => void;
  exists: () => boolean;
  delete: () => boolean;
  deleteDirectory: () => boolean;
  emptyDirectory: (arg0?: boolean) => void;
  copyTo: (arg0: FileHandle) => void;
  moveTo: (arg0: FileHandle) => void;
  length: () => number;
  lastModified: () => number;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  toString: () => string;
}

export interface FilePath {
  getPath: () => string;
  getName: () => string;
  getParent: () => string | null;
  getParentFile: () => FilePath | null;
  getAbsolutePath: () => string;
  isAbsolute: () => boolean;
  exists: () => boolean;
  isDirectory: () => boolean;
  isFile: () => boolean;
  length: () => number;
  lastModified: () => number;
  delete: () => boolean;
  mkdirs: () => boolean;
  list: () => string[] | null;
  equals: (arg0: unknown) => boolean;
  toString: () => string;
}

export interface FileInput {
  read: (() => number) & ((arg0: number[], arg1?: number, arg2?: number) => number);
  readAllBytes: () => number[];
  available: () => number;
  skip: (arg0: number) => number;
  markSupported: () => boolean;
  mark: (arg0: number) => void;
  reset: () => void;
  close: () => void;
}

export interface FileReader {
  read: (() => number) & ((arg0: number[], arg1?: number, arg2?: number) => number);
  readLine: () => string | null;
  ready: () => boolean;
  skip: (arg0: number) => number;
  markSupported: () => boolean;
  mark: (arg0: number) => void;
  reset: () => void;
  close: () => void;
}

export interface FileOutput {
  write: (arg0: number | number[], arg1?: number, arg2?: number) => void;
  flush: () => void;
  close: () => void;
}

export interface FileSource {
  read: (arg0: number[], arg1: number, arg2: number) => number;
  close: () => void;
}

export interface FileWriter {
  write: (arg0: number | string | number[], arg1?: number, arg2?: number) => void;
  append: (arg0: string | number) => FileWriter;
  flush: () => void;
  close: () => void;
}

export type FileFilter =
  { accept: (arg0: any, arg1?: any) => boolean } | ((arg0: any, arg1?: any) => boolean);

export interface FileHandleStream {
  path: () => string;
  name: () => string;
  extension: () => string;
  nameWithoutExtension: () => string;
  pathWithoutExtension: () => string;
  type: () => FileKind;
  file: () => FilePath;
  read: (arg0?: number) => FileInput;
  reader: ((arg0?: string) => FileReader) &
    ((arg0: number, arg1?: string) => FileReader);
  readString: (arg0?: string | null) => string;
  readBytes: (() => number[]) &
    ((arg0: number[], arg1: number, arg2: number) => number);
  write: ((arg0: boolean, arg1?: number) => FileOutput) &
    ((arg0: FileSource, arg1: boolean) => void);
  writer: (arg0: boolean, arg1?: string | null) => FileWriter;
  writeString: (arg0: string, arg1: boolean, arg2?: string | null) => void;
  writeBytes: ((arg0: number[], arg1: boolean) => void) &
    ((arg0: number[], arg1: number, arg2: number, arg3: boolean) => void);
  list: (arg0?: string | FileFilter) => FileHandle[];
  isDirectory: () => boolean;
  child: (arg0: string) => FileHandle;
  sibling: (arg0: string) => FileHandle;
  parent: () => FileHandle;
  mkdirs: () => void;
  exists: () => boolean;
  delete: () => boolean;
  deleteDirectory: () => boolean;
  emptyDirectory: (arg0?: boolean) => void;
  copyTo: (arg0: FileHandle) => void;
  moveTo: (arg0: FileHandle) => void;
  length: () => number;
  lastModified: () => number;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  toString: () => string;
}

export declare const Files: { new (): Files };
export declare const FileHandleStream: { new (arg0: string): FileHandleStream };
export declare const FileHandle: {
  new (arg0: string | { getPath: () => string }): FileHandle;
  tempFile: (arg0: string) => FileHandle;
  tempDirectory: (arg0: string) => FileHandle;
};
