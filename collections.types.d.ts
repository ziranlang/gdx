export interface MapEntry<K = unknown, V = unknown> {
  key: K;
  value: V;
}

export interface MapEntries<K = unknown, V = unknown> {
  next(): MapEntry<K, V>;
  hasNext(): boolean;
  iterator(): MapEntries<K, V>;
  remove(): void;
  reset(): void;
}

export interface MapValues<T = unknown> {
  next(): T;
  hasNext(): boolean;
  iterator(): MapValues<T>;
  remove(): void;
  reset(): void;
  toArray(): GdxArray<T>;
  toArray(target: GdxArray<T>): GdxArray<T>;
}

export interface PrimitiveMapValues<T = number> {
  next(): T;
  hasNext(): boolean;
  iterator(): PrimitiveMapValues<T>;
  remove(): void;
  reset(): void;
  toArray(): { items: T[]; size: number; get(index: number): T };
  toArray(target: { add(value: T): void }): unknown;
}

export interface ObjectMap<K = unknown, V = unknown> {
  size: number;
  put(key: K, value: V | null): V | null;
  putMissing(key: K, value: V | null): V | null;
  get(key: K, defaultValue?: V | null): V | null;
  remove(key: K): V | null;
  containsValue(value: V | null, identity: boolean): boolean;
  equalsIdentity(other: unknown): boolean;
  putAll(other: ObjectMap<K, V>): void;
  containsKey(key: K): boolean;
  findKey(value: V | null, identity: boolean): K | null;
  isEmpty(): boolean;
  notEmpty(): boolean;
  clear(): void;
  equals(other: unknown): boolean;
  hashCode(): number;
  entries(): MapEntries<K, V>;
  iterator(): MapEntries<K, V>;
  keys(): MapValues<K>;
  values(): MapValues<V>;
}

export interface ObjectMapConstructor {
  new <K, V>(): ObjectMap<K, V>;
  new <K, V>(source: ObjectMap<K, V>): ObjectMap<K, V>;
}

export interface ObjectIntMap<K = unknown> {
  size: number;
  put(key: K, value: number): void;
  put(key: K, value: number, defaultValue: number): number;
  putMissing(key: K, value: number): void;
  putMissing(key: K, value: number, defaultValue: number): number;
  get(key: K, defaultValue: number): number;
  getAndIncrement(key: K, defaultValue: number, increment: number): number;
  remove(key: K, defaultValue: number): number;
  containsValue(value: number, epsilon?: number): boolean;
  putAll(other: ObjectIntMap<K>): void;
  containsKey(key: K): boolean;
  findKey(value: number, epsilon?: number): K | null;
  isEmpty(): boolean;
  notEmpty(): boolean;
  clear(): void;
  equals(other: unknown): boolean;
  hashCode(): number;
  entries(): MapEntries<K, number>;
  iterator(): MapEntries<K, number>;
  keys(): MapValues<K>;
  values(): PrimitiveMapValues<number>;
}

export interface ObjectIntMapConstructor {
  new <K>(): ObjectIntMap<K>;
  new <K>(source: ObjectIntMap<K>): ObjectIntMap<K>;
}

export interface ObjectFloatMap<K = unknown> {
  size: number;
  put(key: K, value: number): void;
  put(key: K, value: number, defaultValue: number): number;
  putMissing(key: K, value: number): void;
  putMissing(key: K, value: number, defaultValue: number): number;
  get(key: K, defaultValue: number): number;
  getAndIncrement(key: K, defaultValue: number, increment: number): number;
  remove(key: K, defaultValue: number): number;
  containsValue(value: number, epsilon?: number): boolean;
  putAll(other: ObjectFloatMap<K>): void;
  containsKey(key: K): boolean;
  findKey(value: number, epsilon?: number): K | null;
  isEmpty(): boolean;
  notEmpty(): boolean;
  clear(): void;
  equals(other: unknown): boolean;
  hashCode(): number;
  entries(): MapEntries<K, number>;
  iterator(): MapEntries<K, number>;
  keys(): MapValues<K>;
  values(): PrimitiveMapValues<number>;
}

export interface ObjectFloatMapConstructor {
  new <K>(): ObjectFloatMap<K>;
  new <K>(source: ObjectFloatMap<K>): ObjectFloatMap<K>;
}

export interface IntMap<V = unknown> {
  size: number;
  put(key: number, value: V | null): V | null;
  putMissing(key: number, value: V | null): V | null;
  get(key: number, defaultValue?: V | null): V | null;
  remove(key: number): V | null;
  containsValue(value: V | null, identity: boolean): boolean;
  equalsIdentity(other: unknown): boolean;
  putAll(other: IntMap<V>): void;
  containsKey(key: number): boolean;
  findKey(value: V | null, identity: boolean, notFound: number): number;
  isEmpty(): boolean;
  notEmpty(): boolean;
  clear(): void;
  equals(other: unknown): boolean;
  hashCode(): number;
  entries(): MapEntries<number, V>;
  iterator(): MapEntries<number, V>;
  keys(): PrimitiveMapKeys;
  values(): MapValues<V>;
}

export interface IntMapConstructor {
  new <V>(): IntMap<V>;
  new <V>(source: IntMap<V>): IntMap<V>;
}

export interface IntIntMap {
  size: number;
  put(key: number, value: number): void;
  put(key: number, value: number, defaultValue: number): number;
  putMissing(key: number, value: number): void;
  putMissing(key: number, value: number, defaultValue: number): number;
  get(key: number, defaultValue: number): number;
  getAndIncrement(key: number, defaultValue: number, increment: number): number;
  remove(key: number, defaultValue: number): number;
  containsValue(value: number, epsilon?: number): boolean;
  putAll(other: IntIntMap): void;
  containsKey(key: number): boolean;
  findKey(value: number, notFound: number): number;
  findKey(value: number, epsilon: number, notFound: number): number;
  isEmpty(): boolean;
  notEmpty(): boolean;
  clear(): void;
  equals(other: unknown): boolean;
  hashCode(): number;
  entries(): MapEntries<number, number>;
  iterator(): MapEntries<number, number>;
  keys(): PrimitiveMapKeys;
  values(): PrimitiveMapValues<number>;
}

export interface IntIntMapConstructor {
  new (): IntIntMap;
  new (source: IntIntMap): IntIntMap;
}

export interface IntFloatMap {
  size: number;
  put(key: number, value: number): void;
  put(key: number, value: number, defaultValue: number): number;
  putMissing(key: number, value: number): void;
  putMissing(key: number, value: number, defaultValue: number): number;
  get(key: number, defaultValue: number): number;
  getAndIncrement(key: number, defaultValue: number, increment: number): number;
  remove(key: number, defaultValue: number): number;
  containsValue(value: number, epsilon?: number): boolean;
  putAll(other: IntFloatMap): void;
  containsKey(key: number): boolean;
  findKey(value: number, notFound: number): number;
  findKey(value: number, epsilon: number, notFound: number): number;
  isEmpty(): boolean;
  notEmpty(): boolean;
  clear(): void;
  equals(other: unknown): boolean;
  hashCode(): number;
  entries(): MapEntries<number, number>;
  iterator(): MapEntries<number, number>;
  keys(): PrimitiveMapKeys;
  values(): PrimitiveMapValues<number>;
}

export interface IntFloatMapConstructor {
  new (): IntFloatMap;
  new (source: IntFloatMap): IntFloatMap;
}

export interface GdxArray<T = unknown> {
  items: T[];
  size: number;
  ordered: boolean;
  add(a: T, b?: T, c?: T, d?: T): void;
  addAll(source: GdxArray<T> | T[], offset?: number, length?: number): void;
  get(index: number): T;
  set(index: number, value: T): void;
  insert(index: number, value: T): void;
  insertRange(index: number, count: number): void;
  swap(first: number, second: number): void;
  contains(value: T | null, identity: boolean): boolean;
  indexOf(value: T | null, identity: boolean): number;
  lastIndexOf(value: T | null, identity: boolean): number;
  removeValue(value: T | null, identity: boolean): boolean;
  removeIndex(index: number): T;
  removeRange(start: number, end: number): void;
  removeAll(source: GdxArray<T>, identity: boolean): boolean;
  pop(): T;
  peek(): T;
  first(): T;
  isEmpty(): boolean;
  notEmpty(): boolean;
  clear(): void;
  shrink(): T[];
  ensureCapacity(additional: number): T[];
  setSize(size: number): T[];
  reverse(): void;
  truncate(size: number): void;
  toArray(): T[];
  equals(other: unknown): boolean;
  equalsIdentity(other: unknown): boolean;
  hashCode(): number;
  sort(comparator?: unknown): void;
  containsAll(source: GdxArray<T>, identity: boolean): boolean;
  containsAny(source: GdxArray<T>, identity: boolean): boolean;
  replaceFirst(value: T | null, identity: boolean, replacement: T): boolean;
  replaceAll(value: T | null, identity: boolean, replacement: T): number;
}

export interface GdxArrayConstructor {
  new <T>(): GdxArray<T>;
  new <T>(capacity: number): GdxArray<T>;
  new <T>(ordered: boolean, capacity: number): GdxArray<T>;
  new <T>(source: GdxArray<T> | T[]): GdxArray<T>;
  new <T>(ordered: boolean, source: T[], offset: number, count: number): GdxArray<T>;
  with<T>(source: T[]): GdxArray<T>;
}

export interface PrimitiveMapKeys {
  hasNext: boolean;
  next(): number;
  remove(): void;
  reset(): void;
  toArray(): { items: number[]; size: number; get(index: number): number };
  toArray(target: { add(value: number): void }): unknown;
}
