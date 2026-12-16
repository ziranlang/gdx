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
