// Generated from the ZX01 image descriptor table.
export interface FileHandle {
  path: () => string;
  name: () => string;
  extension: () => string;
  nameWithoutExtension: () => string;
  pathWithoutExtension: () => string;
  type: () => any;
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
  list: (arg0?: string | FileFilter | FilenameFilter) => FileHandle[];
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
  map: (arg0?: string) => any;
}

export type FilePath = File;

export interface File {
  getPath: () => string;
  getName: () => string;
  getParent: () => string | null;
  getParentFile: () => File | null;
  getAbsolutePath: () => string;
  getAbsoluteFile: () => File;
  getCanonicalPath: () => string;
  getCanonicalFile: () => File;
  isAbsolute: () => boolean;
  exists: () => boolean;
  isDirectory: () => boolean;
  isFile: () => boolean;
  isHidden: () => boolean;
  canRead: () => boolean;
  canWrite: () => boolean;
  canExecute: () => boolean;
  length: () => number;
  lastModified: () => number;
  delete: () => boolean;
  mkdir: () => boolean;
  mkdirs: () => boolean;
  createNewFile: () => boolean;
  renameTo: (arg0: File) => boolean;
  list: (arg0?: FilenameFilter | null) => string[] | null;
  listFiles: (arg0?: FileFilter | FilenameFilter | null) => File[] | null;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  compareTo: (arg0: File) => number;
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
  ((arg0: File) => boolean) | { accept: (arg0: File) => boolean };
export type FilenameFilter =
  | ((arg0: File, arg1: string) => boolean)
  | { accept: (arg0: File, arg1: string) => boolean };

export interface Preferences {
  putBoolean: (arg0: string, arg1: boolean) => Preferences;
  putInteger: (arg0: string, arg1: number) => Preferences;
  putLong: (arg0: string, arg1: number) => Preferences;
  putFloat: (arg0: string, arg1: number) => Preferences;
  putString: (arg0: string, arg1: string) => Preferences;
  put: (arg0: Map<string, boolean | number | string>) => Preferences;
  getBoolean: (arg0: string, arg1?: boolean) => boolean;
  getInteger: (arg0: string, arg1?: number) => number;
  getLong: (arg0: string, arg1?: number) => number;
  getFloat: (arg0: string, arg1?: number) => number;
  getString: (arg0: string, arg1?: string) => string;
  get: () => Map<string, string>;
  contains: (arg0: string) => boolean;
  clear: () => void;
  remove: (arg0: string) => void;
  flush: () => void;
}

export type Map = GdxMap;

export interface GdxMap {
  getLayers: () => MapLayers;
  getProperties: () => MapProperties;
  dispose: () => void;
}

export interface MapLayers {
  get: (arg0: number | string) => MapLayer | null;
  getIndex: (arg0: MapLayer | string) => number;
  getByType: <T extends MapLayer>(
    arg0: MapClass<T> | JavaMapClass | null,
    arg1?: any | null
  ) => any;
  add: (arg0: MapLayer | null) => void;
  remove: (arg0: MapLayer | number | null) => void;
  getCount: () => number;
  size: () => number;
  iterator: () => MapCursor<MapLayer | null>;
}

export interface JavaMapClass {
  isInstance: (arg0: unknown) => boolean;
  getName: () => string;
}

export interface MapProperties {
  containsKey: (arg0: string) => boolean;
  get: ((arg0: string) => any) &
    ((arg0: string, arg1: unknown) => any) &
    ((arg0: string, arg1: any, arg2: unknown) => any);
  put: (arg0: string, arg1: any) => void;
  putAll: (arg0: MapProperties) => void;
  remove: (arg0: string) => void;
  clear: () => void;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  toString: () => string;
  getKeys: () => MapCursor<string>;
  getValues: () => MapCursor<any>;
}

export type MapCursor<T> = {
  hasNext: () => boolean;
  next: () => T;
  remove: () => void;
};
export type MapClass<T> = { new (...arg0: any[]): T };

export interface MapLayer {
  getProperties: () => MapProperties;
  getObjects: () => MapObjects;
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getParent: () => MapLayer | null;
  setParent: (arg0: MapLayer | null) => void;
  getTintColor: () => any;
  setTintColor: (arg0: MapTint) => void;
  getCombinedTintColor: () => any;
  getOffsetX: () => number;
  setOffsetX: (arg0: number) => void;
  getOffsetY: () => number;
  setOffsetY: (arg0: number) => void;
  getRenderOffsetX: () => number;
  getRenderOffsetY: () => number;
  invalidateRenderOffset: () => void;
  getParallaxX: () => number;
  setParallaxX: (arg0: number) => void;
  getParallaxY: () => number;
  setParallaxY: (arg0: number) => void;
}

export interface MapObjects {
  get: (arg0: number | string) => MapObject | null;
  getIndex: (arg0: MapObject | string) => number;
  getByType: <T extends MapObject>(
    arg0: MapClass<T> | JavaMapClass | null,
    arg1?: any | null
  ) => any;
  add: (arg0: MapObject | null) => void;
  remove: (arg0: MapObject | number | null) => void;
  getCount: () => number;
  iterator: () => MapCursor<MapObject | null>;
}

export interface MapObject {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: MapTint | null) => void;
  getProperties: () => MapProperties;
}

export interface MapTint {
  r: number;
  g: number;
  b: number;
  a: number;
  set: ((arg0: MapTint) => MapTint) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => MapTint);
  cpy: () => MapTint;
}

export interface FileHandleResolver {
  resolve: (arg0: string) => FileHandle;
}

export interface Resolution {
  readonly portraitWidth: number;
  readonly portraitHeight: number;
  readonly folder: string | null;
}

export interface PrefixFileHandleResolver {
  resolve: (arg0: string) => FileHandle;
  getBaseResolver: () => FileHandleResolver;
  setBaseResolver: (arg0: FileHandleResolver) => void;
  getPrefix: () => string;
  setPrefix: (arg0: string) => void;
}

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

export interface FileHandleStream {
  path: () => string;
  name: () => string;
  extension: () => string;
  nameWithoutExtension: () => string;
  pathWithoutExtension: () => string;
  type: () => any;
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
  list: (arg0?: string | FileFilter | FilenameFilter) => FileHandle[];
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
  map: (arg0?: string) => any;
}

export type ClasspathFileHandleResolver = FileHandleResolver;
export type InternalFileHandleResolver = FileHandleResolver;
export type ExternalFileHandleResolver = FileHandleResolver;
export type AbsoluteFileHandleResolver = FileHandleResolver;
export type LocalFileHandleResolver = FileHandleResolver;
export type ResolutionFileResolver = FileHandleResolver;
export type MapMode = string;
export declare const Preferences: { new (arg0: FileHandle): Preferences };
export declare const ResolutionFileResolver: {
  new (arg0: FileHandleResolver | null, ...arg1: Resolution[]): FileHandleResolver;
  new (arg0: FileHandleResolver | null, arg1: Resolution[]): FileHandleResolver;
  choose: ((...arg0: Resolution[]) => any) & ((arg0: Resolution[]) => any);
};
export declare const PrefixFileHandleResolver: {
  new (arg0: FileHandleResolver | null, arg1: string): PrefixFileHandleResolver;
};
export declare const LocalFileHandleResolver: { new (): FileHandleResolver };
export declare const AbsoluteFileHandleResolver: { new (): FileHandleResolver };
export declare const ExternalFileHandleResolver: { new (): FileHandleResolver };
export declare const InternalFileHandleResolver: { new (): FileHandleResolver };
export declare const ClasspathFileHandleResolver: { new (): FileHandleResolver };
export declare const FileHandleResolver: {};
export declare const Files: { new (): Files };
export declare const FileHandleStream: { new (arg0: string): FileHandleStream };
export declare const FileHandle: {
  new (arg0: string | { getPath: () => string }): FileHandle;
  tempFile: (arg0: string) => FileHandle;
  tempDirectory: (arg0: string) => FileHandle;
};
export declare const FilenameFilter: object;
export declare const FileFilter: object;
export declare const File: {
  new (arg0: string): File;
  new (arg0: string | File | null, arg1: string): File;
  readonly separator: string;
  readonly separatorChar: number;
  readonly pathSeparator: string;
  readonly pathSeparatorChar: number;
};
export declare const FileChannel: { readonly MapMode: any };
export declare const MapMode: {
  readonly READ_ONLY: string;
  readonly READ_WRITE: string;
  readonly PRIVATE: string;
};
