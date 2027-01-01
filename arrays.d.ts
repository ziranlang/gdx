// Generated from the ZX01 image descriptor table.
export interface PrimitiveArrayConstructor {
  new (): PrimitiveArray;
  new (arg0: number): PrimitiveArray;
  new (arg0: boolean, arg1: number): PrimitiveArray;
  new (arg0: PrimitiveArray | number[]): PrimitiveArray;
  new (arg0: boolean, arg1: number[], arg2: number, arg3: number): PrimitiveArray;
  with: ((arg0: number[]) => PrimitiveArray) & ((...arg0: number[]) => PrimitiveArray);
}

export interface PrimitiveArray {
  toString: (arg0?: string | null) => string;
  shuffle: () => void;
  random: () => number;
  removeAll: (arg0: PrimitiveArray) => boolean;
  sort: () => void;
  equals: (arg0: unknown, arg1?: number) => boolean;
  hashCode: () => number;
  items: number[];
  size: number;
  ordered: boolean;
  add: (arg0: number, arg1?: number, arg2?: number, arg3?: number) => void;
  get: (arg0: number) => number;
  set: (arg0: number, arg1: number) => void;
  incr: (arg0: number, arg1?: number) => void;
  mul: (arg0: number, arg1?: number) => void;
  insert: (arg0: number, arg1: number) => void;
  swap: (arg0: number, arg1: number) => void;
  contains: (arg0: number) => boolean;
  indexOf: (arg0: number) => number;
  lastIndexOf: (arg0: number) => number;
  removeValue: (arg0: number) => boolean;
  removeIndex: (arg0: number) => number;
  pop: () => number;
  peek: () => number;
  first: () => number;
  notEmpty: () => boolean;
  isEmpty: () => boolean;
  clear: () => void;
  shrink: () => number[];
  ensureCapacity: (arg0: number) => number[];
  setSize: (arg0: number) => number[];
  reverse: () => void;
  truncate: (arg0: number) => void;
  toArray: () => number[];
  addAll: ((arg0: PrimitiveArray | number[], arg1?: number, arg2?: number) => void) &
    ((...arg0: number[]) => void);
  removeRange: (arg0: number, arg1: number) => void;
  insertRange: (arg0: number, arg1: number) => void;
  replaceFirst: (arg0: number, arg1: number) => boolean;
  replaceAll: (arg0: number, arg1: number) => number;
}

export interface Node {
  getValue: () => number;
  toString: () => string;
}

export type BinaryHeap<T extends Node = Node> = {
  size: number;
  add: (arg0: T, arg1?: number) => T;
  contains: (arg0: T | null, arg1: boolean) => boolean;
  peek: () => T;
  pop: () => T;
  remove: (arg0: T) => T;
  notEmpty: () => boolean;
  isEmpty: () => boolean;
  clear: () => void;
  setValue: (arg0: T, arg1: number) => void;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  toString: () => string;
};

export interface CharArrayConstructor {
  new (): CharArray;
  new (arg0: string | CharSequence): CharArray;
  new (arg0: number): CharArray;
  new (arg0: boolean, arg1: number): CharArray;
  new (arg0: CharArray | number[]): CharArray;
  new (arg0: boolean, arg1: number[], arg2: number, arg3: number): CharArray;
  numChars: (arg0: number, arg1: number) => number;
  wrap: (arg0: number[], arg1?: number) => CharArray;
  with: ((arg0: number[]) => CharArray) & ((...arg0: number[]) => CharArray);
}

export interface CharArray {
  appendWhole: (arg0: number | bigint) => CharArray;
  appendFloat: (arg0: number) => CharArray;
  appendDouble: (arg0: number) => CharArray;
  appendlnWhole: (arg0: number | bigint) => CharArray;
  appendlnFloat: (arg0: number) => CharArray;
  appendlnDouble: (arg0: number) => CharArray;
  insertWhole: (arg0: number, arg1: number | bigint) => CharArray;
  insertFloat: (arg0: number, arg1: number) => CharArray;
  insertDouble: (arg0: number, arg1: number) => CharArray;
  reader: () => CharArrayReader;
  writer: () => CharArrayWriter;
  readFrom: (arg0: unknown, arg1?: number) => number;
  appendTo: (arg0: unknown) => void;
  indexOfIgnoreCase: (arg0: string, arg1: number) => number;
  containsIgnoreCase: (arg0: string) => boolean;
  equalsIgnoreCase: (arg0: CharArray | string | null) => boolean;
  appendAll: ((arg0: CharSource | null) => CharArray) &
    ((...arg0: unknown[]) => CharArray);
  appendWithSeparators: (arg0: CharSource, arg1: string | null) => CharArray;
  append: ((
    arg0: {
      remaining: () => number;
      position: () => number;
      get: (arg0: number) => number;
    },
    arg1: number,
    arg2: number
  ) => CharArray) &
    ((arg0: unknown) => CharArray) &
    ((arg0: number, arg1: number, arg2?: number) => CharArray) &
    ((arg0: string | null, arg1: string | null) => CharArray) &
    ((
      arg0: string | number | boolean | number[] | CharSequence | null,
      arg1?: number,
      arg2?: number
    ) => CharArray);
  appendln: ((arg0: unknown) => CharArray) &
    ((
      arg0?: string | number | boolean | number[] | CharSequence | null,
      arg1?: number,
      arg2?: number
    ) => CharArray);
  shuffle: () => void;
  random: () => number;
  removeAll: (arg0: CharArray) => boolean;
  sort: () => void;
  set: ((arg0: string | CharSequence | null) => CharArray) &
    ((arg0: number, arg1: number) => void);
  insert: ((arg0: number, arg1: number) => void) &
    ((arg0: number, arg1: unknown) => CharArray) &
    ((arg0: number, arg1: number[], arg2: number, arg3: number) => CharArray);
  deleteFirst: (arg0: string | number | null) => CharArray;
  deleteAll: (arg0: string | number | null) => CharArray;
  replace: ((arg0: number, arg1: string) => CharArray) &
    ((arg0: number, arg1: number, arg2: string) => CharArray);
  replaceAll: ((arg0: number, arg1: number) => number) &
    ((arg0: string, arg1: string) => CharArray);
  replaceFirst: ((arg0: number, arg1: number) => boolean) &
    ((arg0: string, arg1: string) => CharArray);
  drainChar: (arg0: number) => number;
  drainChars: (arg0: number, arg1: number, arg2: number[], arg3: number) => number;
  reverseCodePoints: () => CharArray;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  items: number[];
  size: number;
  ordered: boolean;
  add: (arg0: number, arg1?: number, arg2?: number, arg3?: number) => void;
  get: (arg0: number) => number;
  incr: (arg0: number, arg1?: number) => void;
  mul: (arg0: number, arg1?: number) => void;
  swap: (arg0: number, arg1: number) => void;
  contains: (arg0: number | string) => boolean;
  indexOf: (arg0: number | string, arg1?: number) => number;
  lastIndexOf: (arg0: number | string, arg1?: number) => number;
  removeValue: (arg0: number) => boolean;
  removeIndex: (arg0: number) => number;
  pop: () => number;
  peek: () => number;
  first: () => number;
  notEmpty: () => boolean;
  isEmpty: () => boolean;
  clear: () => void;
  shrink: () => number[];
  ensureCapacity: (arg0: number) => number[];
  setSize: (arg0: number) => number[];
  reverse: () => void;
  truncate: (arg0: number) => void;
  toArray: () => number[];
  addAll: ((arg0: CharArray | number[], arg1?: number, arg2?: number) => void) &
    ((...arg0: number[]) => void);
  removeRange: (arg0: number, arg1: number) => void;
  insertRange: (arg0: number, arg1: number) => void;
  length: () => number;
  capacity: () => number;
  charAt: (arg0: number) => number;
  toString: (arg0?: string | null) => string;
  substring: (arg0: number, arg1?: number) => string;
  subSequence: (arg0: number, arg1: number) => string;
  toStringAndClear: () => string;
  toCharArray: (arg0?: number, arg1?: number) => number[];
  startsWith: (arg0: string) => boolean;
  endsWith: (arg0: string) => boolean;
  setCharAt: (arg0: number, arg1: number) => CharArray;
  setLength: (arg0: number) => CharArray;
  trim: () => CharArray;
  trimToSize: () => void;
  delete: (arg0: number, arg1: number) => CharArray;
  deleteCharAt: (arg0: number) => CharArray;
  equalsString: (arg0: string | null) => boolean;
  getChars: ((arg0: number[] | null) => number[]) &
    ((arg0: number, arg1: number, arg2: number[], arg3: number) => void);
  leftString: (arg0: number) => string;
  rightString: (arg0: number) => string;
  midString: (arg0: number, arg1: number) => string;
  codePointAt: (arg0: number) => number;
  codePointBefore: (arg0: number) => number;
  codePointCount: (arg0: number, arg1: number) => number;
  offsetByCodePoints: (arg0: number, arg1: number) => number;
  appendCodePoint: (arg0: number) => CharArray;
  appendPadding: (arg0: number, arg1: number) => CharArray;
  appendFixedWidthPadLeft: (arg0: unknown, arg1: number, arg2: number) => CharArray;
  appendFixedWidthPadRight: (arg0: unknown, arg1: number, arg2: number) => CharArray;
  appendNull: () => CharArray;
  appendLine: (arg0?: string | null) => CharArray;
  appendSeparatorOrDefault: (arg0: number, arg1: number) => CharArray;
  appendSeparator: (
    arg0: string | number | null,
    arg1?: string | number | null
  ) => CharArray;
}

export interface CharArrayReader {
  read: (() => number) & ((arg0: number[], arg1?: number, arg2?: number) => number);
  ready: () => boolean;
  mark: (arg0: number) => void;
  reset: () => void;
  skip: (arg0: number) => number;
  markSupported: () => boolean;
  close: () => void;
}

export interface CharArrayWriter {
  write: (arg0: string | number | number[], arg1?: number, arg2?: number) => void;
  append: (
    arg0: string | number | null,
    arg1?: number,
    arg2?: number
  ) => CharArrayWriter;
  flush: () => void;
  close: () => void;
}

export type CharSource = unknown[] | CharIterator | { iterator: () => CharIterator };

export interface CharIterator {
  hasNext: () => boolean;
  next: () => unknown;
}

export interface CharSequence {
  length: () => number;
  charAt: (arg0: number) => number;
}

export interface BooleanArrayConstructor {
  new (): BooleanArray;
  new (arg0: number): BooleanArray;
  new (arg0: boolean, arg1: number): BooleanArray;
  new (arg0: BooleanArray | boolean[]): BooleanArray;
  new (arg0: boolean, arg1: boolean[], arg2: number, arg3: number): BooleanArray;
  with: ((arg0: boolean[]) => BooleanArray) & ((...arg0: boolean[]) => BooleanArray);
}

export interface BooleanArray {
  toString: (arg0?: string | null) => string;
  shuffle: () => void;
  random: () => boolean;
  items: boolean[];
  size: number;
  ordered: boolean;
  add: (arg0: boolean, arg1?: boolean, arg2?: boolean, arg3?: boolean) => void;
  addAll: ((arg0: BooleanArray | boolean[], arg1?: number, arg2?: number) => void) &
    ((...arg0: boolean[]) => void);
  get: (arg0: number) => boolean;
  set: (arg0: number, arg1: boolean) => void;
  insert: (arg0: number, arg1: boolean) => void;
  insertRange: (arg0: number, arg1: number) => void;
  swap: (arg0: number, arg1: number) => void;
  replaceFirst: (arg0: boolean, arg1: boolean) => boolean;
  replaceAll: (arg0: boolean, arg1: boolean) => number;
  removeIndex: (arg0: number) => boolean;
  removeRange: (arg0: number, arg1: number) => void;
  removeAll: (arg0: BooleanArray) => boolean;
  pop: () => boolean;
  peek: () => boolean;
  first: () => boolean;
  notEmpty: () => boolean;
  isEmpty: () => boolean;
  clear: () => void;
  shrink: () => boolean[];
  ensureCapacity: (arg0: number) => boolean[];
  setSize: (arg0: number) => boolean[];
  reverse: () => void;
  truncate: (arg0: number) => void;
  toArray: () => boolean[];
  hashCode: () => number;
  equals: (arg0: unknown) => boolean;
}

export type LongArray = PrimitiveArray;
export type IntArray = PrimitiveArray;
export type FloatArray = PrimitiveArray;
export type ByteArray = PrimitiveArray;
export type ShortArray = PrimitiveArray;
export declare const ShortArray: PrimitiveArrayConstructor;
export declare const ByteArray: PrimitiveArrayConstructor;
export declare const FloatArray: PrimitiveArrayConstructor;
export declare const Node: { new (arg0: number): Node };
export declare const BinaryHeap: {
  new <T extends Node = Node>(): BinaryHeap<T>;
  new <T extends Node = Node>(arg0: number, arg1: boolean): BinaryHeap<T>;
};
export declare const IntArray: PrimitiveArrayConstructor;
export declare const LongArray: PrimitiveArrayConstructor;
export declare const CharArray: CharArrayConstructor;
export declare const BooleanArray: BooleanArrayConstructor;
