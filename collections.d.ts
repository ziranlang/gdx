// Generated from the ZX01 image descriptor table.
export interface IntFloatMapConstructor {
  new (arg0: number, arg1?: number): IntFloatMap;
  new (): IntFloatMap;
  new (arg0: IntFloatMap): IntFloatMap;
  readonly Entries: { new (arg0: IntFloatMap): MapEntries<number, number> };
  readonly Keys: { new (arg0: IntFloatMap): PrimitiveMapValues<number> };
  readonly Values: { new (arg0: IntFloatMap): PrimitiveMapValues<number> };
  readonly Entry: { new (): MapEntry<number, number> };
}

export interface IntFloatMap {
  size: number;
  ensureCapacity: (arg0: number) => void;
  shrink: (arg0: number) => void;
  toString: () => string;
  put: ((arg0: number, arg1: number) => void) &
    ((arg0: number, arg1: number, arg2: number) => number);
  putMissing: ((arg0: number, arg1: number) => void) &
    ((arg0: number, arg1: number, arg2: number) => number);
  get: (arg0: number, arg1: number) => number;
  getAndIncrement: (arg0: number, arg1: number, arg2: number) => number;
  remove: (arg0: number, arg1: number) => number;
  containsValue: (arg0: number, arg1?: number) => boolean;
  putAll: (arg0: IntFloatMap) => void;
  containsKey: (arg0: number) => boolean;
  findKey: ((arg0: number, arg1: number) => number) &
    ((arg0: number, arg1: number, arg2: number) => number);
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: (arg0?: number) => void;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  entries: () => MapEntries<number, number>;
  iterator: () => MapEntries<number, number>;
  keys: () => PrimitiveMapKeys;
  values: () => PrimitiveMapValues<number>;
}

export type MapEntry<K = unknown, V = unknown> = {
  key: K;
  value: V;
  toString: () => string;
};
export type PrimitiveMapValues<T = number> = {
  next: () => T;
  hasNext: () => boolean;
  iterator: () => PrimitiveMapValues<T>;
  remove: () => void;
  reset: () => void;
  toArray: (() => {
    items: T[];
    size: number;
    sort: () => void;
    get: (arg0: number) => T;
  }) &
    ((arg0: { add: (arg0: T) => void }) => unknown);
};

export interface PrimitiveMapKeys {
  hasNext: boolean;
  next: () => number;
  remove: () => void;
  reset: () => void;
  toArray: (() => {
    items: number[];
    size: number;
    sort: () => void;
    get: (arg0: number) => number;
  }) &
    ((arg0: { add: (arg0: number) => void }) => unknown);
}

export type MapEntries<K = unknown, V = unknown> = {
  next: () => MapEntry<K, V>;
  hasNext: () => boolean;
  iterator: () => MapEntries<K, V>;
  remove: () => void;
  reset: () => void;
};

export interface IntIntMapConstructor {
  new (arg0: number, arg1?: number): IntIntMap;
  new (): IntIntMap;
  new (arg0: IntIntMap): IntIntMap;
  readonly Entries: { new (arg0: IntIntMap): MapEntries<number, number> };
  readonly Keys: { new (arg0: IntIntMap): PrimitiveMapValues<number> };
  readonly Values: { new (arg0: IntIntMap): PrimitiveMapValues<number> };
  readonly Entry: { new (): MapEntry<number, number> };
}

export interface IntIntMap {
  size: number;
  ensureCapacity: (arg0: number) => void;
  shrink: (arg0: number) => void;
  toString: () => string;
  put: ((arg0: number, arg1: number) => void) &
    ((arg0: number, arg1: number, arg2: number) => number);
  putMissing: ((arg0: number, arg1: number) => void) &
    ((arg0: number, arg1: number, arg2: number) => number);
  get: (arg0: number, arg1: number) => number;
  getAndIncrement: (arg0: number, arg1: number, arg2: number) => number;
  remove: (arg0: number, arg1: number) => number;
  containsValue: (arg0: number, arg1?: number) => boolean;
  putAll: (arg0: IntIntMap) => void;
  containsKey: (arg0: number) => boolean;
  findKey: ((arg0: number, arg1: number) => number) &
    ((arg0: number, arg1: number, arg2: number) => number);
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: (arg0?: number) => void;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  entries: () => MapEntries<number, number>;
  iterator: () => MapEntries<number, number>;
  keys: () => PrimitiveMapKeys;
  values: () => PrimitiveMapValues<number>;
}

export interface IntMapConstructor {
  new <V>(arg0: number, arg1?: number): IntMap<V>;
  new <V>(): IntMap<V>;
  new <V>(arg0: IntMap<V>): IntMap<V>;
  readonly Entries: { new <V>(arg0: IntMap<V>): MapEntries<number, V> };
  readonly Keys: { new <V>(arg0: IntMap<V>): PrimitiveMapValues<number> };
  readonly Values: { new <V>(arg0: IntMap<V>): MapValues<V> };
  readonly Entry: { new <V>(): MapEntry<number, V | null> };
}

export type MapValues<T = unknown> = {
  next: () => T;
  hasNext: () => boolean;
  iterator: () => MapValues<T>;
  remove: () => void;
  reset: () => void;
  toArray: (() => GdxArray<T>) & ((arg0: GdxArray<T>) => GdxArray<T>);
};
export type GdxArray<T = unknown> = {
  iterator: () => ArrayIterator<T>;
  toString: (arg0?: string | null) => string;
  shuffle: () => void;
  random: () => T | null;
  items: T[];
  size: number;
  ordered: boolean;
  add: (arg0: T | null, arg1?: T | null, arg2?: T | null, arg3?: T | null) => void;
  addAll: (arg0: GdxArray<T> | T[], arg1?: number, arg2?: number) => void;
  get: (arg0: number) => T;
  set: (arg0: number, arg1: T) => void;
  insert: (arg0: number, arg1: T) => void;
  insertRange: (arg0: number, arg1: number) => void;
  swap: (arg0: number, arg1: number) => void;
  contains: (arg0: T | null, arg1: boolean) => boolean;
  indexOf: (arg0: T | null, arg1: boolean) => number;
  lastIndexOf: (arg0: T | null, arg1: boolean) => number;
  removeValue: (arg0: T | null, arg1: boolean) => boolean;
  removeIndex: (arg0: number) => T;
  removeRange: (arg0: number, arg1: number) => void;
  removeAll: (arg0: GdxArray<T>, arg1: boolean) => boolean;
  pop: () => T;
  peek: () => T;
  first: () => T;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: () => void;
  shrink: () => T[];
  ensureCapacity: (arg0: number) => T[];
  setSize: (arg0: number) => T[];
  reverse: () => void;
  truncate: (arg0: number) => void;
  toArray: (arg0?: ArrayType<any>) => T[];
  select: (arg0: Accepts<any>) => PredicateIterable<T>;
  equals: (arg0: unknown) => boolean;
  equalsIdentity: (arg0: unknown) => boolean;
  hashCode: () => number;
  sort: (arg0?: GdxComparator<T>) => void;
  selectRanked: (arg0: GdxComparator<T>, arg1: number) => T;
  selectRankedIndex: (arg0: GdxComparator<T>, arg1: number) => number;
  containsAll: (arg0: GdxArray<T>, arg1: boolean) => boolean;
  containsAny: (arg0: GdxArray<T>, arg1: boolean) => boolean;
  replaceFirst: (arg0: T | null, arg1: boolean, arg2: T) => boolean;
  replaceAll: (arg0: T | null, arg1: boolean, arg2: T) => number;
};
export type GdxComparator<T> =
  ((arg0: T, arg1: T) => number) | { compare: (arg0: T, arg1: T) => number };
export type PredicateIterable<T> = {
  cachedIterator: PredicateIterator<T> | null;
  iterable: Source<T>;
  predicate: Accepts<any>;
  iterator: () => PredicateIterator<T>;
  set: (arg0: Source<any>, arg1: Accepts<any>) => void;
};
export type Source<T> = { iterator: () => Cursor<T> };
export type Cursor<T> = { hasNext: () => boolean; next: () => T; remove: () => void };
export type PredicateIterator<T> = {
  nextValue: T | null;
  iterator: Cursor<T>;
  predicate: Accepts<any>;
  end: boolean;
  peeked: boolean;
  hasNext: () => boolean;
  next: () => T;
  remove: () => void;
  set: (arg0: Cursor<any> | Source<any>, arg1: Accepts<any>) => void;
};
export type Accepts<T> = Predicate<T> | ((arg0: T) => boolean);
export type Predicate<T> = { evaluate: (arg0: T) => boolean };
export type ArrayType<T> =
  PoolClass<any> | JavaPoolClass | ArraySupplier<T[]> | ((arg0: number) => T[]);

export interface JavaPoolClass {
  getName: () => string;
}

export type ArraySupplier<T> = { get: (arg0: number) => T };
export type PoolClass<T> = { new (...arg0: any[]): T };
export type ArrayIterator<T = unknown> = {
  hasNext: () => boolean;
  next: () => T;
  remove: () => void;
  reset: () => void;
  iterator: () => ArrayIterator<T>;
};
export type IntMap<V = unknown> = {
  size: number;
  ensureCapacity: (arg0: number) => void;
  shrink: (arg0: number) => void;
  toString: () => string;
  put: (arg0: number, arg1: V | null) => V | null;
  putMissing: (arg0: number, arg1: V | null) => V | null;
  get: (arg0: number, arg1?: V | null) => V | null;
  remove: (arg0: number) => V | null;
  containsValue: (arg0: V | null, arg1: boolean) => boolean;
  equalsIdentity: (arg0: unknown) => boolean;
  putAll: (arg0: IntMap<V>) => void;
  containsKey: (arg0: number) => boolean;
  findKey: (arg0: V | null, arg1: boolean, arg2: number) => number;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: (arg0?: number) => void;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  entries: () => MapEntries<number, V>;
  iterator: () => MapEntries<number, V>;
  keys: () => PrimitiveMapKeys;
  values: () => MapValues<V>;
};

export interface ObjectFloatMapConstructor {
  new <K>(arg0: number, arg1?: number): ObjectFloatMap<K>;
  new <K>(): ObjectFloatMap<K>;
  new <K>(arg0: ObjectFloatMap<K>): ObjectFloatMap<K>;
  readonly Entries: { new <K>(arg0: ObjectFloatMap<K>): MapEntries<K, number> };
  readonly Keys: { new <K>(arg0: ObjectFloatMap<K>): MapValues<K> };
  readonly Values: { new <K>(arg0: ObjectFloatMap<K>): PrimitiveMapValues<number> };
  readonly Entry: { new <K>(): MapEntry<K | null, number> };
}

export type ObjectFloatMap<K = unknown> = {
  size: number;
  ensureCapacity: (arg0: number) => void;
  shrink: (arg0: number) => void;
  toString: (arg0?: string) => string;
  put: ((arg0: K, arg1: number) => void) &
    ((arg0: K, arg1: number, arg2: number) => number);
  putMissing: ((arg0: K, arg1: number) => void) &
    ((arg0: K, arg1: number, arg2: number) => number);
  get: (arg0: K, arg1: number) => number;
  getAndIncrement: (arg0: K, arg1: number, arg2: number) => number;
  remove: (arg0: K, arg1: number) => number;
  containsValue: (arg0: number, arg1?: number) => boolean;
  putAll: (arg0: ObjectFloatMap<K>) => void;
  containsKey: (arg0: K) => boolean;
  findKey: (arg0: number, arg1?: number) => K | null;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: (arg0?: number) => void;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  entries: () => MapEntries<K, number>;
  iterator: () => MapEntries<K, number>;
  keys: () => MapValues<K>;
  values: () => PrimitiveMapValues<number>;
};

export interface ObjectIntMapConstructor {
  new <K>(arg0: number, arg1?: number): ObjectIntMap<K>;
  new <K>(): ObjectIntMap<K>;
  new <K>(arg0: ObjectIntMap<K>): ObjectIntMap<K>;
  readonly Entries: { new <K>(arg0: ObjectIntMap<K>): MapEntries<K, number> };
  readonly Keys: { new <K>(arg0: ObjectIntMap<K>): MapValues<K> };
  readonly Values: { new <K>(arg0: ObjectIntMap<K>): PrimitiveMapValues<number> };
  readonly Entry: { new <K>(): MapEntry<K | null, number> };
}

export type ObjectIntMap<K = unknown> = {
  size: number;
  ensureCapacity: (arg0: number) => void;
  shrink: (arg0: number) => void;
  toString: (arg0?: string) => string;
  put: ((arg0: K, arg1: number) => void) &
    ((arg0: K, arg1: number, arg2: number) => number);
  putMissing: ((arg0: K, arg1: number) => void) &
    ((arg0: K, arg1: number, arg2: number) => number);
  get: (arg0: K, arg1: number) => number;
  getAndIncrement: (arg0: K, arg1: number, arg2: number) => number;
  remove: (arg0: K, arg1: number) => number;
  containsValue: (arg0: number, arg1?: number) => boolean;
  putAll: (arg0: ObjectIntMap<K>) => void;
  containsKey: (arg0: K) => boolean;
  findKey: (arg0: number, arg1?: number) => K | null;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: (arg0?: number) => void;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  entries: () => MapEntries<K, number>;
  iterator: () => MapEntries<K, number>;
  keys: () => MapValues<K>;
  values: () => PrimitiveMapValues<number>;
};

export interface ObjectMapConstructor {
  new <K, V>(arg0: number, arg1?: number): ObjectMap<K, V>;
  new <K, V>(): ObjectMap<K, V>;
  new <K, V>(arg0: ObjectMap<K, V>): ObjectMap<K, V>;
  readonly Entries: { new <K, V>(arg0: ObjectMap<K, V>): MapEntries<K, V> };
  readonly Keys: { new <K, V>(arg0: ObjectMap<K, V>): MapValues<K> };
  readonly Values: { new <K, V>(arg0: ObjectMap<K, V>): MapValues<V> };
  readonly Entry: { new <K, V>(): MapEntry<K | null, V | null> };
}

export type ObjectMap<K = unknown, V = unknown> = {
  size: number;
  ensureCapacity: (arg0: number) => void;
  shrink: (arg0: number) => void;
  toString: (arg0?: string) => string;
  put: (arg0: K, arg1: V | null) => V | null;
  putMissing: (arg0: K, arg1: V | null) => V | null;
  get: (arg0: K, arg1?: V | null) => V | null;
  remove: (arg0: K) => V | null;
  containsValue: (arg0: V | null, arg1: boolean) => boolean;
  equalsIdentity: (arg0: unknown) => boolean;
  putAll: (arg0: ObjectMap<K, V>) => void;
  containsKey: (arg0: K) => boolean;
  findKey: (arg0: V | null, arg1: boolean) => K | null;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: (arg0?: number) => void;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  entries: () => MapEntries<K, V>;
  iterator: () => MapEntries<K, V>;
  keys: () => MapValues<K>;
  values: () => MapValues<V>;
};

export interface ObjectLongMapConstructor {
  new <K>(arg0: number, arg1?: number): ObjectLongMap<K>;
  new <K>(): ObjectLongMap<K>;
  new <K>(arg0: ObjectLongMap<K>): ObjectLongMap<K>;
  readonly Entries: { new <K>(arg0: ObjectLongMap<K>): MapEntries<K, number> };
  readonly Keys: { new <K>(arg0: ObjectLongMap<K>): MapValues<K> };
  readonly Values: { new <K>(arg0: ObjectLongMap<K>): PrimitiveMapValues<number> };
  readonly Entry: { new <K>(): MapEntry<K | null, number> };
}

export type ObjectLongMap<K = unknown> = {
  size: number;
  ensureCapacity: (arg0: number) => void;
  shrink: (arg0: number) => void;
  toString: (arg0?: string) => string;
  put: ((arg0: K, arg1: number) => void) &
    ((arg0: K, arg1: number, arg2: number) => number);
  putMissing: ((arg0: K, arg1: number) => void) &
    ((arg0: K, arg1: number, arg2: number) => number);
  get: (arg0: K, arg1: number) => number;
  getAndIncrement: (arg0: K, arg1: number, arg2: number) => number;
  remove: (arg0: K, arg1: number) => number;
  containsValue: (arg0: number) => boolean;
  putAll: (arg0: ObjectLongMap<K>) => void;
  containsKey: (arg0: K) => boolean;
  findKey: (arg0: number) => K | null;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: (arg0?: number) => void;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  entries: () => MapEntries<K, number>;
  iterator: () => MapEntries<K, number>;
  keys: () => MapValues<K>;
  values: () => PrimitiveMapValues<number>;
};

export interface LongMapConstructor {
  new <V>(arg0: number, arg1?: number): LongMap<V>;
  new <V>(): LongMap<V>;
  new <V>(arg0: LongMap<V>): LongMap<V>;
  readonly Entries: { new <V>(arg0: LongMap<V>): MapEntries<number, V> };
  readonly Keys: { new <V>(arg0: LongMap<V>): PrimitiveMapValues<number> };
  readonly Values: { new <V>(arg0: LongMap<V>): MapValues<V> };
  readonly Entry: { new <V>(): MapEntry<number, V | null> };
}

export type LongMap<V = unknown> = {
  size: number;
  ensureCapacity: (arg0: number) => void;
  shrink: (arg0: number) => void;
  toString: () => string;
  put: (arg0: number, arg1: V | null) => V | null;
  putMissing: (arg0: number, arg1: V | null) => V | null;
  get: (arg0: number, arg1?: V | null) => V | null;
  remove: (arg0: number) => V | null;
  containsValue: (arg0: V | null, arg1: boolean) => boolean;
  equalsIdentity: (arg0: unknown) => boolean;
  putAll: (arg0: LongMap<V>) => void;
  containsKey: (arg0: number) => boolean;
  findKey: (arg0: V | null, arg1: boolean, arg2: number) => number;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: (arg0?: number) => void;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  entries: () => MapEntries<number, V | null>;
  iterator: () => MapEntries<number, V | null>;
  keys: () => PrimitiveMapKeys;
  values: () => MapValues<V | null>;
};

export interface GdxArrayConstructor {
  new <T>(): GdxArray<T>;
  new <T>(arg0: number): GdxArray<T>;
  new <T>(arg0: boolean, arg1: number): GdxArray<T>;
  new <T>(arg0: GdxArray<T> | T[]): GdxArray<T>;
  new <T>(arg0: boolean, arg1: T[], arg2: number, arg3: number): GdxArray<T>;
  new <T>(arg0: ArrayType<T>): GdxArray<T>;
  new <T>(arg0: boolean, arg1: number, arg2: ArrayType<T>): GdxArray<T>;
  with: (<T>(arg0: T[]) => GdxArray<T>) & (<T>(...arg0: T[]) => GdxArray<T>);
  of: (<T>(arg0: ArrayType<T>) => GdxArray<T>) &
    (<T>(arg0: boolean, arg1: number, arg2: ArrayType<T>) => GdxArray<T>);
}

export interface PoolManager {
  addPool: <T>(
    arg0: PoolClass<T> | JavaPoolClass,
    arg1: Pool<T> | PoolSupplier<T> | (() => T)
  ) => void;
  getPool: <T>(arg0: PoolClass<T> | JavaPoolClass) => Pool<T>;
  getPoolOrNull: <T>(arg0: PoolClass<T> | JavaPoolClass) => Pool<T> | null;
  hasPool: (arg0: PoolClass<unknown> | JavaPoolClass) => boolean;
  obtain: <T>(arg0: PoolClass<T> | JavaPoolClass) => T;
  obtainOrNull: <T>(arg0: PoolClass<T> | JavaPoolClass) => T | null;
  free: <T>(arg0: T) => void;
  clear: () => void;
}

export type PoolSupplier<T> = { get: () => T };
export type Pool<T> = {
  readonly max: number;
  peak: number;
  newObject: () => T;
  obtain: () => T;
  fill: (arg0: number) => void;
  free: (arg0: T | null) => void;
  freeAll: (arg0: GdxArray<T> | null) => void;
  getFree: () => number;
  clear: () => void;
};
export type ReflectionPool<T> = Pool<T> & {};
export type DefaultPool<T> = Pool<T> & {};
export type IdentitySet<T = unknown> = ObjectSet<T> & {};
export type ObjectSet<T = unknown> = {
  size: number;
  ensureCapacity: (arg0: number) => void;
  shrink: (arg0: number) => void;
  add: (arg0: T) => boolean;
  contains: (arg0: T) => boolean;
  remove: (arg0: T) => boolean;
  first: () => T;
  clear: (arg0?: number) => void;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  iterator: () => ObjectSetIterator<T>;
  get: (arg0: T) => T | null;
  toString: (arg0?: string) => string;
  addAll: ((arg0: T[], arg1?: number, arg2?: number) => boolean) &
    ((arg0: GdxArray<T>, arg1?: number, arg2?: number) => void) &
    ((arg0: ObjectSet<T>) => void);
};
export type ObjectSetIterator<T> = {
  hasNextValue: boolean;
  next: () => T;
  remove: () => void;
  reset: () => void;
  hasNext: () => boolean;
  iterator: () => ObjectSetIterator<T>;
  toArray: (arg0?: GdxArray<T>) => GdxArray<T>;
};
export type IdentityMap<K = unknown, V = unknown> = ObjectMap<K, V> & {};
export type AtomicQueue<T> = { put: (arg0: T | null) => boolean; poll: () => T | null };
export type FlushablePool<T> = Pool<T> & { flush: () => void };

export interface Bits {
  get: (arg0: number) => boolean;
  getAndClear: (arg0: number) => boolean;
  getAndSet: (arg0: number) => boolean;
  set: (arg0: number) => void;
  flip: (arg0: number) => void;
  clear: (arg0?: number) => void;
  numBits: () => number;
  length: () => number;
  notEmpty: () => boolean;
  isEmpty: () => boolean;
  nextSetBit: (arg0: number) => number;
  nextClearBit: (arg0: number) => number;
  and: (arg0: Bits | null) => void;
  andNot: (arg0: Bits | null) => void;
  or: (arg0: Bits | null) => void;
  xor: (arg0: Bits | null) => void;
  intersects: (arg0: Bits | null) => boolean;
  containsAll: (arg0: Bits | null) => boolean;
  hashCode: () => number;
  equals: (arg0: unknown) => boolean;
}

export type QueueIterable<T = unknown> = { iterator: () => QueueIterator<T> };
export type QueueIterator<T = unknown> = {
  hasNext: () => boolean;
  next: () => T;
  remove: () => void;
  reset: () => void;
  iterator: () => QueueIterator<T>;
};
export type Queue<T = unknown> = {
  size: number;
  addFirst: (arg0: T | null) => void;
  addLast: (arg0: T | null) => void;
  ensureCapacity: (arg0: number) => void;
  removeFirst: () => T | null;
  removeLast: () => T | null;
  indexOf: (arg0: T | null, arg1: boolean) => number;
  removeValue: (arg0: T | null, arg1: boolean) => boolean;
  removeIndex: (arg0: number) => T | null;
  notEmpty: () => boolean;
  isEmpty: () => boolean;
  first: () => T | null;
  last: () => T | null;
  get: (arg0: number) => T | null;
  clear: () => void;
  iterator: () => QueueIterator<T>;
  toString: (arg0?: string) => string;
  hashCode: () => number;
  equals: (arg0: unknown) => boolean;
  equalsIdentity: (arg0: unknown) => boolean;
};

export interface LongQueue {
  size: number;
  addFirst: (arg0: number) => void;
  addLast: (arg0: number) => void;
  ensureCapacity: (arg0: number) => void;
  removeFirst: () => number;
  removeLast: () => number;
  indexOf: (arg0: number) => number;
  removeValue: (arg0: number) => boolean;
  removeIndex: (arg0: number) => number;
  notEmpty: () => boolean;
  isEmpty: () => boolean;
  first: () => number;
  last: () => number;
  get: (arg0: number) => number;
  clear: () => void;
  toString: (arg0?: string) => string;
  hashCode: () => number;
  equals: (arg0: unknown) => boolean;
}

export type ArrayIterable<T = unknown> = { iterator: () => ArrayIterator<T> };

export interface Select {
  select: <T>(arg0: T[], arg1: GdxComparator<T>, arg2: number, arg3: number) => T;
  selectIndex: <T>(
    arg0: T[],
    arg1: GdxComparator<T>,
    arg2: number,
    arg3: number
  ) => number;
}

export type QuickSelect<T = unknown> = {
  select: (arg0: T[], arg1: GdxComparator<T>, arg2: number, arg3: number) => number;
};

export interface Sort {
  sort: (<T>(arg0: GdxArray<T> | T[], arg1?: GdxComparator<T>) => void) &
    (<T>(arg0: T[], arg1: number, arg2: number) => void) &
    (<T>(arg0: T[], arg1: GdxComparator<T>, arg2: number, arg3: number) => void);
}

export type Node<T = unknown> = { index: number; value: T | null };
export type SortedIntListIterator<T> = {
  hasNext: () => boolean;
  next: () => Node<T>;
  remove: () => void;
  reset: () => SortedIntListIterator<T>;
};
export type SortedIntList<T = unknown> = {
  insert: (arg0: number, arg1: T | null) => T | null;
  get: (arg0: number) => T | null;
  clear: () => void;
  size: () => number;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  iterator: () => SortedIntListIterator<T>;
};

export interface LongSet {
  size: number;
  ensureCapacity: (arg0: number) => void;
  shrink: (arg0: number) => void;
  add: (arg0: number) => boolean;
  contains: (arg0: number) => boolean;
  remove: (arg0: number) => boolean;
  first: () => number;
  clear: (arg0?: number) => void;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  iterator: () => LongSetIterator;
  toString: () => string;
  addAll: ((
    arg0: number[] | { items: number[]; size: number },
    arg1?: number,
    arg2?: number
  ) => boolean) &
    ((arg0: LongSet) => boolean);
}

export interface LongSetIterator {
  next: () => number;
  remove: () => void;
  reset: () => void;
  hasNext: boolean;
  toArray: () => {
    items: number[];
    size: number;
    get: (arg0: number) => number;
    sort: () => void;
    contains: (arg0: number) => boolean;
  };
}

export interface IntSet {
  size: number;
  ensureCapacity: (arg0: number) => void;
  shrink: (arg0: number) => void;
  add: (arg0: number) => boolean;
  contains: (arg0: number) => boolean;
  remove: (arg0: number) => boolean;
  first: () => number;
  clear: (arg0?: number) => void;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  iterator: () => IntSetIterator;
  toString: () => string;
  addAll: ((
    arg0: number[] | { items: number[]; size: number },
    arg1?: number,
    arg2?: number
  ) => void) &
    ((arg0: IntSet) => void);
}

export interface IntSetIterator {
  next: () => number;
  remove: () => void;
  reset: () => void;
  hasNext: boolean;
  toArray: () => {
    items: number[];
    size: number;
    get: (arg0: number) => number;
    sort: () => void;
    contains: (arg0: number) => boolean;
  };
}

export type OrderedMap<K = unknown, V = unknown> = ObjectMap<K, V> & {
  orderedKeys: () => GdxArray<K>;
  removeIndex: (arg0: number) => V | null;
  alter: (arg0: K, arg1: K) => boolean;
  alterIndex: (arg0: number, arg1: K) => boolean;
};
export type OrderedSet<T = unknown> = ObjectSet<T> & {
  add: (arg0: T, arg1?: number) => boolean;
  orderedItems: () => GdxArray<T>;
  removeIndex: (arg0: number) => T;
  alter: (arg0: T, arg1: T) => boolean;
  alterIndex: (arg0: number, arg1: T) => boolean;
};
export type PooledLinkedList<T = unknown> = {
  add: (arg0: T | null) => void;
  addFirst: (arg0: T | null) => void;
  size: () => number;
  iter: () => void;
  iterReverse: () => void;
  next: () => T | null;
  previous: () => T | null;
  remove: () => void;
  removeLast: () => T | null;
  clear: () => void;
};
export type Entries<K = unknown, V = unknown> = MapEntries<K, V> & {};
export type ArrayMap<K = unknown, V = unknown> = {
  keys: K[];
  values: V[];
  size: number;
  ordered: boolean;
  put: (arg0: K, arg1: V, arg2?: number) => number;
  putMissing: (arg0: K, arg1: V) => V | null;
  insert: (arg0: number, arg1: K, arg2: V) => void;
  putAll: ((arg0: ArrayMap<K, V>) => void) &
    ((arg0: ArrayMap<K, V>, arg1: number, arg2: number) => void);
  get: (arg0: K, arg1?: V) => V | null;
  getKey: (arg0: V, arg1: boolean) => K | null;
  getKeyAt: (arg0: number) => K;
  getValueAt: (arg0: number) => V;
  firstKey: () => K;
  firstValue: () => V;
  peekKey: () => K;
  peekValue: () => V;
  setKey: (arg0: number, arg1: K) => void;
  setValue: (arg0: number, arg1: V) => void;
  containsKey: (arg0: K) => boolean;
  containsValue: (arg0: V, arg1: boolean) => boolean;
  indexOfKey: (arg0: K) => number;
  indexOfValue: (arg0: V, arg1: boolean) => number;
  removeKey: (arg0: K) => V | null;
  removeValue: (arg0: V, arg1: boolean) => boolean;
  removeIndex: (arg0: number) => void;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: (arg0?: number) => void;
  shrink: () => void;
  ensureCapacity: (arg0: number) => void;
  reverse: () => void;
  shuffle: () => void;
  truncate: (arg0: number) => void;
  hashCode: () => number;
  equals: (arg0: unknown) => boolean;
  equalsIdentity: (arg0: unknown) => boolean;
  toString: () => string;
  keyIterator: () => Keys<K>;
  valueIterator: () => Values<V>;
  entries: () => MapEntries<K, V>;
  iterator: () => MapEntries<K, V>;
};
export type Values<V = unknown> = MapValues<V> & {};
export type Keys<K = unknown> = MapValues<K> & {};

export interface DelayedRemovalArrayConstructor {
  new <T>(): DelayedRemovalArray<T>;
  new <T>(arg0: number): DelayedRemovalArray<T>;
  new <T>(arg0: boolean, arg1: number): DelayedRemovalArray<T>;
  new <T>(arg0: GdxArray<T> | T[]): DelayedRemovalArray<T>;
  new <T>(arg0: boolean, arg1: T[], arg2: number, arg3: number): DelayedRemovalArray<T>;
  new <T>(arg0: ArrayType<T>): DelayedRemovalArray<T>;
  new <T>(arg0: boolean, arg1: number, arg2: ArrayType<T>): DelayedRemovalArray<T>;
  with: (<T>(arg0: T[]) => DelayedRemovalArray<T>) &
    (<T>(...arg0: T[]) => DelayedRemovalArray<T>);
}

export type DelayedRemovalArray<T = unknown> = GdxArray<T> & {
  begin: () => void;
  end: () => void;
};

export interface SnapshotArrayConstructor {
  new <T>(): SnapshotArray<T>;
  new <T>(arg0: number): SnapshotArray<T>;
  new <T>(arg0: boolean, arg1: number): SnapshotArray<T>;
  new <T>(arg0: GdxArray<T> | T[]): SnapshotArray<T>;
  new <T>(arg0: boolean, arg1: T[], arg2: number, arg3: number): SnapshotArray<T>;
  new <T>(arg0: ArrayType<T>): SnapshotArray<T>;
  new <T>(arg0: boolean, arg1: number, arg2: ArrayType<T>): SnapshotArray<T>;
  with: (<T>(arg0: T[]) => SnapshotArray<T>) & (<T>(...arg0: T[]) => SnapshotArray<T>);
}

export type SnapshotArray<T = unknown> = GdxArray<T> & {
  begin: () => (T | null)[];
  end: () => void;
};
export type Collections = object;
export type Pools = object;

export interface Poolable {
  reset: () => void;
}

export type OrderedSetIterator<T = unknown> = ObjectSetIterator<T>;
export type OrderedMapKeys<K = unknown> = MapValues<K>;
export type OrderedMapValues<V = unknown> = MapValues<V>;
export type OrderedMapEntries<K = unknown, V = unknown> = MapEntries<K, V>;
export type Array<T = unknown> = GdxArray<T>;
export declare const IntFloatMap: IntFloatMapConstructor;
export declare const IntIntMap: IntIntMapConstructor;
export declare const IntMap: IntMapConstructor;
export declare const ObjectFloatMap: ObjectFloatMapConstructor;
export declare const ObjectIntMap: ObjectIntMapConstructor;
export declare const ObjectMap: ObjectMapConstructor;
export declare const ObjectLongMap: ObjectLongMapConstructor;
export declare const LongMap: LongMapConstructor;
export declare const Array: GdxArrayConstructor;
export declare const PoolManager: { new (): PoolManager };
export declare const ReflectionPool: {
  new <T>(
    arg0: PoolClass<T> | JavaPoolClass,
    arg1?: number,
    arg2?: number
  ): ReflectionPool<T>;
};
export declare const DefaultPool: {
  new <T>(
    arg0: PoolSupplier<T> | (() => T),
    arg1?: number,
    arg2?: number
  ): DefaultPool<T>;
};
export declare const Poolable: object;
export declare const IdentitySet: {
  new <T>(arg0?: number, arg1?: number): IdentitySet<T>;
  new <T>(arg0: IdentitySet<T>): IdentitySet<T>;
  with: (<T>(arg0: T[]) => IdentitySet<T>) & (<T>(...arg0: T[]) => IdentitySet<T>);
};
export declare const IdentityMap: {
  new <K, V>(arg0?: number, arg1?: number): IdentityMap<K, V>;
  new <K, V>(arg0: IdentityMap<K, V>): IdentityMap<K, V>;
};
export declare const AtomicQueue: { new <T>(arg0: number): AtomicQueue<T> };
export declare const PredicateIterable: {
  new <T>(arg0: Source<T>, arg1: Accepts<T>): PredicateIterable<T>;
};
export declare const PredicateIterator: {
  new <T>(arg0: Cursor<T> | Source<T>, arg1: Accepts<T>): PredicateIterator<T>;
};
export declare const Predicate: object;
export declare const ArraySupplier: {
  readonly ANY: ArraySupplier<any>;
  object: <T>() => ArraySupplier<T>;
};
export declare const Pools: {
  WARN_ON_REFLECTION_POOL_CREATION: boolean;
  THROW_ON_REFLECTION_POOL_CREATION: boolean;
  get: (<T>(arg0: PoolClass<T>, arg1?: number) => Pool<T>) &
    ((arg0: JavaPoolClass, arg1?: number) => Pool<any>);
  set: (<T>(arg0: PoolClass<T> | JavaPoolClass, arg1: Pool<T>) => void) &
    (<T>(arg0: PoolSupplier<T> | (() => T), arg1?: number) => void);
  obtain: (<T>(arg0: PoolClass<T>) => T) & ((arg0: JavaPoolClass) => any);
  free: (arg0: unknown) => void;
  freeAll: (arg0: GdxArray<any> | null, arg1?: boolean) => void;
};
export declare const FlushablePool: {
  new <T>(arg0?: number, arg1?: number): FlushablePool<T>;
};
export declare const PoolSupplier: object;
export declare const Pool: { new <T>(arg0?: number, arg1?: number): Pool<T> };
export declare const Bits: { new (arg0?: number | Bits | null): Bits };
export declare const QueueIterable: {
  new <T>(arg0: Queue<T>, arg1?: boolean): QueueIterable<T>;
};
export declare const QueueIterator: {
  new <T>(arg0: Queue<T>, arg1?: boolean): QueueIterator<T>;
};
export declare const Queue: { new <T>(arg0?: number, arg1?: ArrayType<T>): Queue<T> };
export declare const LongQueue: { new (arg0?: number): LongQueue };
export declare const ArrayIterable: {
  new <T>(arg0: GdxArray<T>, arg1?: boolean): ArrayIterable<T>;
};
export declare const ArrayIterator: {
  new <T>(arg0: GdxArray<T>, arg1?: boolean): ArrayIterator<T>;
};
export declare const Collections: { new (): object; allocateIterators: boolean };
export declare const Select: { new (): Select; instance: () => Select };
export declare const QuickSelect: { new <T>(): QuickSelect<T> };
export declare const Sort: { new (): Sort; instance: () => Sort };
export declare const Node: { new <T>(): Node<T> };
export declare const SortedIntList: {
  new <T>(): SortedIntList<T>;
  Iterator: { new <T>(arg0: SortedIntList<T>): SortedIntListIterator<T> };
};
export declare const LongSetIterator: { new (arg0: LongSet): LongSetIterator };
export declare const LongSet: {
  new (): LongSet;
  new (arg0: number, arg1?: number): LongSet;
  new (arg0: LongSet): LongSet;
  with: ((arg0: number[]) => LongSet) & ((...arg0: number[]) => LongSet);
};
export declare const IntSetIterator: { new (arg0: IntSet): IntSetIterator };
export declare const IntSet: {
  new (): IntSet;
  new (arg0: number, arg1?: number): IntSet;
  new (arg0: IntSet): IntSet;
  with: ((arg0: number[]) => IntSet) & ((...arg0: number[]) => IntSet);
};
export declare const ObjectSetIterator: {
  new <T>(arg0: ObjectSet<T>): ObjectSetIterator<T>;
};
export declare const ObjectSet: {
  new <T>(): ObjectSet<T>;
  new <T>(arg0: number, arg1?: number): ObjectSet<T>;
  new <T>(arg0: ObjectSet<T>): ObjectSet<T>;
  with: (<T>(arg0: T[]) => ObjectSet<T>) & (<T>(...arg0: T[]) => ObjectSet<T>);
};
export declare const OrderedMapValues: {
  new <V>(arg0: OrderedMap<any, V>): MapValues<V>;
};
export declare const OrderedMapKeys: {
  new <K>(arg0: OrderedMap<K, any>): MapValues<K>;
};
export declare const OrderedMapEntries: {
  new <K, V>(arg0: OrderedMap<K, V>): MapEntries<K, V>;
};
export declare const OrderedSetIterator: {
  new <T>(arg0: OrderedSet<T>): ObjectSetIterator<T>;
};
export declare const OrderedMap: {
  new <K, V>(): OrderedMap<K, V>;
  new <K, V>(arg0: number, arg1?: number): OrderedMap<K, V>;
  new <K, V>(arg0: OrderedMap<K, V>): OrderedMap<K, V>;
};
export declare const OrderedSet: {
  new <T>(): OrderedSet<T>;
  new <T>(arg0: number, arg1?: number): OrderedSet<T>;
  new <T>(arg0: OrderedSet<T>): OrderedSet<T>;
  with: (<T>(arg0: T[]) => OrderedSet<T>) & (<T>(...arg0: T[]) => OrderedSet<T>);
};
export declare const PooledLinkedList: { new <T>(arg0: number): PooledLinkedList<T> };
export declare const Entries: { new <K, V>(arg0: ArrayMap<K, V>): Entries<K, V> };
export declare const Values: { new <V>(arg0: ArrayMap<any, V>): Values<V> };
export declare const Keys: { new <K>(arg0: ArrayMap<K, any>): Keys<K> };
export declare const ArrayMap: {
  new <K, V>(arg0?: number): ArrayMap<K, V>;
  new <K, V>(arg0: boolean, arg1: number): ArrayMap<K, V>;
  new <K, V>(arg0: ArrayType<K>, arg1: ArrayType<V>): ArrayMap<K, V>;
  new <K, V>(
    arg0: boolean,
    arg1: number,
    arg2: ArrayType<K>,
    arg3: ArrayType<V>
  ): ArrayMap<K, V>;
  new <K, V>(arg0: ArrayMap<K, V>): ArrayMap<K, V>;
};
export declare const DelayedRemovalArray: DelayedRemovalArrayConstructor;
export declare const SnapshotArray: SnapshotArrayConstructor;
