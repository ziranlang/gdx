export interface CharSequence {
  length(): number;
  charAt(index: number): number;
}

export interface PrimitiveArray {
  removeAll(source: PrimitiveArray): boolean;
  sort(): void;
  equals(other: unknown, epsilon?: number): boolean;
  hashCode(): number;
  items: number[];
  size: number;
  ordered: boolean;
  add(a: number, b?: number, c?: number, d?: number): void;
  get(index: number): number;
  set(index: number, value: number): void;
  incr(indexOrValue: number, value?: number): void;
  mul(indexOrValue: number, value?: number): void;
  insert(index: number, value: number): void;
  swap(first: number, second: number): void;
  contains(value: number): boolean;
  indexOf(value: number): number;
  lastIndexOf(value: number): number;
  removeValue(value: number): boolean;
  removeIndex(index: number): number;
  pop(): number;
  peek(): number;
  first(): number;
  notEmpty(): boolean;
  isEmpty(): boolean;
  clear(): void;
  shrink(): number[];
  ensureCapacity(additional: number): number[];
  setSize(size: number): number[];
  reverse(): void;
  truncate(size: number): void;
  toArray(): number[];
  addAll(source: PrimitiveArray | number[], offset?: number, length?: number): void;
  removeRange(start: number, end: number): void;
  insertRange(index: number, count: number): void;
  replaceFirst(value: number, replacement: number): boolean;
  replaceAll(value: number, replacement: number): number;
}

export interface PrimitiveArrayConstructor {
  with(source: number[]): PrimitiveArray;
  new (): PrimitiveArray;
  new (capacity: number): PrimitiveArray;
  new (ordered: boolean, capacity: number): PrimitiveArray;
  new (source: PrimitiveArray | number[]): PrimitiveArray;
  new (
    ordered: boolean,
    source: number[],
    offset: number,
    count: number
  ): PrimitiveArray;
}

export type IntArray = PrimitiveArray;
export type FloatArray = PrimitiveArray;
export type ByteArray = PrimitiveArray;
export type ShortArray = PrimitiveArray;

export interface CharArray {
  removeAll(source: CharArray): boolean;
  sort(): void;
  equals(other: CharArray | null): boolean;
  hashCode(): number;
  items: number[];
  size: number;
  ordered: boolean;
  add(a: number, b?: number, c?: number, d?: number): void;
  get(index: number): number;
  set(index: number, value: number): void;
  incr(indexOrValue: number, value?: number): void;
  mul(indexOrValue: number, value?: number): void;
  insert(index: number, value: number): void;
  swap(first: number, second: number): void;
  contains(value: number | string): boolean;
  indexOf(value: number | string, start?: number): number;
  lastIndexOf(value: number | string, start?: number): number;
  removeValue(value: number): boolean;
  removeIndex(index: number): number;
  pop(): number;
  peek(): number;
  first(): number;
  notEmpty(): boolean;
  isEmpty(): boolean;
  clear(): void;
  shrink(): number[];
  ensureCapacity(additional: number): number[];
  setSize(size: number): number[];
  reverse(): void;
  truncate(size: number): void;
  toArray(): number[];
  addAll(source: CharArray | number[], offset?: number, length?: number): void;
  removeRange(start: number, end: number): void;
  insertRange(index: number, count: number): void;
  replaceFirst(value: number, replacement: number): boolean;
  replaceAll(value: number, replacement: number): number;
  length(): number;
  capacity(): number;
  charAt(index: number): number;
  toString(separator?: string): string;
  substring(start: number, end?: number): string;
  subSequence(start: number, end: number): string;
  toStringAndClear(): string;
  toCharArray(start?: number, end?: number): number[];
  startsWith(text: string): boolean;
  endsWith(text: string): boolean;
  setCharAt(index: number, value: number): CharArray;
  setLength(length: number): CharArray;
  trim(): CharArray;
  trimToSize(): void;
  delete(start: number, end: number): CharArray;
  deleteCharAt(index: number): CharArray;
  equalsString(text: string | null): boolean;
  getChars(target: number[] | null): number[];
  getChars(start: number, end: number, target: number[], offset: number): void;
  append(
    value: string | number | boolean | number[] | CharSequence | null,
    start?: number,
    end?: number
  ): CharArray;
  leftString(length: number): string;
  rightString(length: number): string;
  midString(index: number, length: number): string;
}

export interface CharArrayConstructor {
  wrap(source: number[], length?: number): CharArray;
  with(source: number[]): CharArray;
  new (): CharArray;
  new (source: string | CharSequence): CharArray;
  new (capacity: number): CharArray;
  new (ordered: boolean, capacity: number): CharArray;
  new (source: CharArray | number[]): CharArray;
  new (ordered: boolean, source: number[], offset: number, count: number): CharArray;
}

export interface BooleanArray {
  items: boolean[];
  size: number;
  ordered: boolean;
  add(a: boolean, b?: boolean, c?: boolean, d?: boolean): void;
  addAll(source: BooleanArray | boolean[], offset?: number, length?: number): void;
  get(index: number): boolean;
  set(index: number, value: boolean): void;
  insert(index: number, value: boolean): void;
  insertRange(index: number, count: number): void;
  swap(first: number, second: number): void;
  replaceFirst(value: boolean, replacement: boolean): boolean;
  replaceAll(value: boolean, replacement: boolean): number;
  removeIndex(index: number): boolean;
  removeRange(start: number, end: number): void;
  removeAll(source: BooleanArray): boolean;
  pop(): boolean;
  peek(): boolean;
  first(): boolean;
  notEmpty(): boolean;
  isEmpty(): boolean;
  clear(): void;
  shrink(): boolean[];
  ensureCapacity(additional: number): boolean[];
  setSize(size: number): boolean[];
  reverse(): void;
  truncate(size: number): void;
  toArray(): boolean[];
  hashCode(): number;
  equals(other: unknown): boolean;
}

export interface BooleanArrayConstructor {
  with(source: boolean[]): BooleanArray;
  new (): BooleanArray;
  new (capacity: number): BooleanArray;
  new (ordered: boolean, capacity: number): BooleanArray;
  new (source: BooleanArray | boolean[]): BooleanArray;
  new (
    ordered: boolean,
    source: boolean[],
    offset: number,
    count: number
  ): BooleanArray;
}
