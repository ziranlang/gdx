// Generated from the ZX01 image descriptor table.
export type DoubleBuffer = Uint8Array & {};
export type BufferClass<T> = {
  allocate: (arg0: number) => T;
  wrap: (arg0: number[], arg1?: number, arg2?: number) => T;
};
export type FloatBuffer = Uint8Array & {};
export type LongBuffer = Uint8Array & {};
export type IntBuffer = Uint8Array & {};
export type ShortBuffer = Uint8Array & {};
export type CharBuffer = Uint8Array & {
  put: ((arg0: number) => any) &
    ((arg0: number, arg1: number) => any) &
    ((arg0: number[], arg1?: number, arg2?: number) => any) &
    ((arg0: Uint8Array | string) => any);
  length: () => number;
  charAt: (arg0: number) => number;
};
export type ByteBuffer = Uint8Array & {
  asCharBuffer: () => CharBuffer;
  asShortBuffer: () => ShortBuffer;
  asIntBuffer: () => IntBuffer;
  asLongBuffer: () => LongBuffer;
  asFloatBuffer: () => FloatBuffer;
  asDoubleBuffer: () => DoubleBuffer;
  getChar: (arg0?: number) => number;
  getShort: (arg0?: number) => number;
  getInt: (arg0?: number) => number;
  getLong: (arg0?: number) => number;
  getFloat: (arg0?: number) => number;
  getDouble: (arg0?: number) => number;
  putChar: ((arg0: number) => any) & ((arg0: number, arg1: number) => any);
  putShort: ((arg0: number) => any) & ((arg0: number, arg1: number) => any);
  putInt: ((arg0: number) => any) & ((arg0: number, arg1: number) => any);
  putLong: ((arg0: number) => any) & ((arg0: number, arg1: number) => any);
  putFloat: ((arg0: number) => any) & ((arg0: number, arg1: number) => any);
  putDouble: ((arg0: number) => any) & ((arg0: number, arg1: number) => any);
};
export type BufferItems =
  number[] | unknown | unknown | unknown | unknown | unknown | unknown;

export interface BufferMatrix {
  readonly val: number[];
}

export type BufferUtils = object;

export interface Buffer {
  capacity: () => number;
  position: (() => number) & ((arg0: number) => any);
  limit: (() => number) & ((arg0: number) => any);
  mark: () => any;
  reset: () => any;
  clear: () => any;
  flip: () => any;
  rewind: () => any;
  remaining: () => number;
  hasRemaining: () => boolean;
  isDirect: () => boolean;
  isReadOnly: () => boolean;
  hasArray: () => boolean;
  duplicate: () => any;
  slice: () => any;
  compact: () => any;
  order: (() => string) & ((arg0: string) => any);
  get: (() => number) &
    ((arg0: number) => number) &
    ((arg0: number[], arg1?: number, arg2?: number) => any);
  put: ((arg0: number) => any) &
    ((arg0: number, arg1: number) => any) &
    ((arg0: number[], arg1?: number, arg2?: number) => any) &
    ((arg0: Uint8Array) => any);
  equals: (arg0: unknown) => boolean;
  toString: () => string;
  array: () => number[];
  arrayOffset: () => number;
  asReadOnlyBuffer: () => any;
  compareTo: (arg0: Uint8Array) => number;
  hashCode: () => number;
}

export type Int8Array = unknown;
export type Uint16Array = unknown;
export type Int16Array = unknown;
export type Int32Array = unknown;
export type Float32Array = unknown;
export type Float64Array = unknown;
export declare const DoubleBuffer: BufferClass<DoubleBuffer>;
export declare const FloatBuffer: BufferClass<FloatBuffer>;
export declare const LongBuffer: BufferClass<LongBuffer>;
export declare const IntBuffer: BufferClass<IntBuffer>;
export declare const ShortBuffer: BufferClass<ShortBuffer>;
export declare const CharBuffer: BufferClass<CharBuffer> & {
  wrap: (arg0: string, arg1?: number, arg2?: number) => CharBuffer;
};
export declare const ByteBuffer: BufferClass<ByteBuffer> & {
  allocateDirect: (arg0: number) => ByteBuffer;
};
export declare const Buffer: object;
export declare const BufferUtils: {
  newByteBuffer: (arg0: number) => ByteBuffer;
  newCharBuffer: (arg0: number) => CharBuffer;
  newShortBuffer: (arg0: number) => ShortBuffer;
  newIntBuffer: (arg0: number) => IntBuffer;
  newLongBuffer: (arg0: number) => LongBuffer;
  newFloatBuffer: (arg0: number) => FloatBuffer;
  newDoubleBuffer: (arg0: number) => DoubleBuffer;
  newUnsafeByteBuffer: (arg0: number | ByteBuffer) => ByteBuffer;
  disposeUnsafeByteBuffer: (arg0: ByteBuffer) => void;
  isUnsafeByteBuffer: (arg0: ByteBuffer) => boolean;
  getAllocatedBytesUnsafe: () => number;
  getUnsafeBufferAddress: (arg0: Uint8Array) => number;
  clear: (arg0: ByteBuffer, arg1: number) => void;
  copy: ((arg0: Uint8Array, arg1: Uint8Array, arg2: number) => void) &
    ((arg0: BufferItems, arg1: Uint8Array, arg2: number, arg3: number) => void) &
    ((arg0: BufferItems, arg1: number, arg2: Uint8Array, arg3: number) => void) &
    ((arg0: BufferItems, arg1: number, arg2: number, arg3: Uint8Array) => void);
  transform: (
    arg0: Uint8Array | number[],
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: BufferMatrix,
    arg5?: number
  ) => void;
  findFloats: (
    arg0: Uint8Array | number[],
    arg1: number,
    arg2: Uint8Array | number[],
    arg3: number,
    arg4?: number
  ) => number;
};
