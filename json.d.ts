// Generated from the ZX01 image descriptor table.
export type ReadOnlySerializer<T = any> = Serializer<T> & {};
export type Serializer<T = any> = {
  write: (arg0: Json, arg1: T, arg2: any) => void;
  read: (arg0: Json, arg1: any, arg2: any) => T;
};

export interface Json {
  setIgnoreUnknownFields: (arg0: boolean) => void;
  getIgnoreUnknownFields: () => boolean;
  setIgnoreDeprecated: (arg0: boolean) => void;
  setReadDeprecated: (arg0: boolean) => void;
  setOutputType: (arg0: any) => void;
  setQuoteLongValues: (arg0: boolean) => void;
  setEnumNames: (arg0: boolean) => void;
  addClassTag: (arg0: string, arg1: any) => void;
  getClass: (arg0: string) => any;
  getTag: (arg0: any) => any;
  setTypeName: (arg0: string | null) => void;
  setDefaultSerializer: (arg0: any) => void;
  setSerializer: (arg0: any, arg1: any) => void;
  getSerializer: (arg0: any) => any;
  setUsePrototypes: (arg0: boolean) => void;
  setElementType: (arg0: any, arg1: string, arg2: any) => void;
  setDeprecated: (arg0: any, arg1: string, arg2: boolean) => void;
  setSortFields: (arg0: boolean) => void;
  sortFields: (arg0: any, arg1: any) => void;
  toJson: ((arg0: any) => string) &
    ((arg0: any, arg1: any) => string) &
    ((arg0: any, arg1: any, arg2: any) => string) &
    ((arg0: any, arg1: any, arg2: any, arg3: any) => void);
  setWriter: (arg0: any) => void;
  getWriter: () => any;
  setReader: (arg0: any) => void;
  getReader: () => any;
  writeFields: (arg0: any) => void;
  writeField: (arg0: any, arg1: string, arg2?: any, arg3?: any) => void;
  writeValue: ((arg0: any, arg1?: any, arg2?: any) => void) &
    ((arg0: string, arg1: any, arg2?: any, arg3?: any) => void);
  writeObjectStart: (arg0?: any, arg1?: any, arg2?: any) => void;
  writeObjectEnd: () => void;
  writeArrayStart: (arg0?: string) => void;
  writeArrayEnd: () => void;
  writeType: (arg0: any) => void;
  fromJson: ((arg0: any, arg1: any) => any) &
    ((arg0: any, arg1: any, arg2: any) => any) &
    ((arg0: any, arg1: any, arg2: number, arg3: number) => any) &
    ((arg0: any, arg1: any, arg2: any, arg3: number, arg4: number) => any);
  readField: ((arg0: any, arg1: any, arg2: any) => void) &
    ((arg0: any, arg1: any, arg2: any, arg3: any) => void) &
    ((arg0: any, arg1: any, arg2: string, arg3: any, arg4: any) => void);
  readFields: (arg0: any, arg1: any) => void;
  ignoreUnknownField: (arg0: any, arg1: any) => boolean;
  readValue: ((arg0: any, arg1: any) => any) &
    ((arg0: any, arg1: any, arg2: any) => any) &
    ((arg0: any, arg1: any, arg2: any, arg3: any) => any) &
    ((arg0: string, arg1: any, arg2: any, arg3: any, arg4: any) => any);
  copyFields: (arg0: any, arg1: any) => void;
  newInstance: (arg0: any) => any;
  prettyPrint: ((arg0: any) => string) & ((arg0: any, arg1: number | any) => string);
}

export interface Serializable {
  write: (arg0: Json) => void;
  read: (arg0: Json, arg1: any) => void;
}

export declare const Serializable: object;
export declare const ReadOnlySerializer: { new <T = any>(): ReadOnlySerializer<T> };
export declare const Serializer: object;
export declare const Json: {
  new (arg0?: any): Json;
  readonly Serializer: any;
  readonly ReadOnlySerializer: any;
  readonly Serializable: any;
};
