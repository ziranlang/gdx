#include "long_value.h"
#include "type_registry.h"
#include "nio_methods.h"

/* BufferUtils from libGDX core 1.14.2 (Apache-2.0). Arrays carry no element type, so a
 * copy takes it from a typed array or from the target buffer. */
#define BUFFER_UTILS "com.badlogic.gdx.utils.BufferUtils"

static zx_value buffer_allocate(zx_value state, int bytes) {
  if (bytes < 0) {
    nio_error("IllegalArgumentException",
              nio_range_text("capacity < 0: (", bytes, " < ", 0));
  }
  zx_value data = zxv_new_bytes(zxv_number(bytes));
  double address = u_num(state, "address");
  u_number(state, "address", address + ceil(bytes / 16.0) * 16 + 16);
  return zxv_record("bytes", data, "view", zxv_new_data_view(u_get(data, "buffer")),
                    "address", zxv_number(address));
}

static zx_value buffer_create(zx_value binding, zx_value args) {
  int kind = u_int(binding, 1), count = u_int(args, 0);
  zx_value storage = buffer_allocate(u_at(binding, 0), count * nio_sizes[kind]);
  return nio_new(storage, kind, 0, count, zxv_boolean(1));
}

static zx_value heap_buffer(zx_value items, int kind) {
  zx_value data = u_get(zxv_new_bytes(zxv_number(8)), "buffer");
  zx_value storage = zxv_record("items", items, "size", zxv_number(nio_sizes[kind]),
                                "view", zxv_new_data_view(data));
  return nio_new(storage, kind | NIO_HEAP, 0, zxv_length(items),
                 zxv_boolean(kind != NIO_BYTE));
}

enum { HEAP_ALLOCATE, HEAP_WRAP, HEAP_DIRECT };

/* FloatBuffer.allocate(4), FloatBuffer.wrap(numbers) and ByteBuffer.allocateDirect(4).
 */
static zx_value buffer_make(zx_value binding, zx_value args) {
  int op = u_int(binding, 1), kind = u_int(binding, 2), n = gdx_count(args);
  zx_value items = u_at(args, 0);
  if (op != HEAP_WRAP && u_int(args, 0) < 0) {
    nio_error("IllegalArgumentException",
              nio_range_text("capacity < 0: (", u_int(args, 0), " < ", 0));
  }
  if (op == HEAP_DIRECT) {
    zx_value made = buffer_create(zxv_list(u_at(binding, 0), zxv_number(kind)), args);
    u_set(made, "_little", zxv_boolean(0));
    return made;
  }
  if (op == HEAP_ALLOCATE) {
    items = zxv_array();
    for (int i = 0; i < u_int(args, 0); i++) {
      u_push(items, zxv_number(0));
    }
    return heap_buffer(items, kind);
  }
  int text = zxv_is_string(items), length = zxv_length(items);
  if (text) {
    zx_value codes = zxv_array();
    for (int i = 0; i < length; i++) {
      u_push(codes, zxv_number(zxv_char_code(items, i)));
    }
    items = codes;
  }
  zx_value made = heap_buffer(items, kind);
  if (n == 3) {
    int from = u_int(args, 1), count = text ? u_int(args, 2) - from : u_int(args, 2);
    nio_check(from, count, length);
    u_number(made, "_limit", from + count);
    u_number(made, "_position", from);
  }
  u_set(made, "_readOnly", zxv_boolean(text));
  return made;
}

static void buffer_need(zx_value buffer) {
  if (u_is_null(buffer)) {
    nio_error("NullPointerException", zxv_null());
  }
  if (!nio_is(buffer) || nio_heap(buffer)) {
    nio_error("GdxRuntimeException",
              zxv_string("Can't copy to a buffer that is not direct"));
  }
}

static int buffer_position(zx_value buffer) {
  return nio_position(buffer) * nio_sizes[nio_kind(buffer)];
}

/* The limit follows the position by the copied bytes, counted in whole elements. */
static void buffer_extend(zx_value buffer, int bytes) {
  nio_set_limit(buffer, nio_position(buffer) + bytes / nio_sizes[nio_kind(buffer)]);
}

static int buffer_item(zx_value source, int fallback) {
  zx_value type = u_get(u_get(source, "constructor"), "name");
  const char *names[] = {"Int8Array",     "Uint16Array",  "Int16Array",  "Int32Array",
                         "BigInt64Array", "Float32Array", "Float64Array"};
  for (int i = 0; i < u_count(names); i++) {
    if (u_is(type, names[i])) {
      return i;
    }
  }
  return fallback;
}

static zx_value buffer_copy(zx_value source, zx_value args) {
  int n = zxv_length(args);
  zx_value first = u_at(args, 0);
  if (nio_is(u_at(args, 1)) && n == 3) {
    zx_value target = u_at(args, 1);
    buffer_need(first);
    nio_check_writable(target);
    int bytes = u_int(args, 2) * nio_sizes[nio_kind(first)];
    int from = (int)u_num(first, "_base") + buffer_position(first);
    buffer_extend(target, bytes);
    zx_value part = zxv_method2(u_get(u_get(first, "_storage"), "bytes"), "subarray",
                                zxv_number(from), zxv_number(from + bytes));
    zxv_method2(u_get(u_get(target, "_storage"), "bytes"), "set", part,
                zxv_number(u_num(target, "_base") + buffer_position(target)));
    return zxv_undefined();
  }
  if (nio_is(u_at(args, 1))) {
    zx_value target = u_at(args, 1);
    int kind = nio_kind(target), count = u_int(args, 2);
    if (kind == NIO_BYTE || kind == NIO_FLOAT) {
      nio_set_limit(target, kind == NIO_BYTE ? count * 4 : count);
    }
    nio_copy(first, u_int(args, 3), target, 0, count, NIO_FLOAT);
    nio_set_position(target, 0);
    return zxv_undefined();
  }
  int extend = nio_is(u_at(args, 2));
  zx_value target = u_at(args, extend ? 2 : 3);
  buffer_need(target);
  int kind = nio_kind(target), count = u_int(args, extend ? 3 : 2);
  int item = buffer_item(first, kind == NIO_BYTE && !extend ? NIO_FLOAT : kind);
  if (extend) {
    buffer_extend(target, count * nio_sizes[item]);
  }
  nio_copy(first, u_int(args, 1), target, buffer_position(target), count, item);
  return zxv_undefined();
}

/* Vertices are floats in an array, or in the bytes from a buffer's position. */
static float buffer_float(zx_value data, int start, int index) {
  if (!nio_is(data)) {
    if (index < 0 || index >= zxv_length(data)) {
      nio_error("IndexOutOfBoundsException", zxv_null());
    }
    return (float)u_at_number(data, index);
  }
  int at = (int)u_num(data, "_base") + start + index * 4;
  return (float)zxv_as_number(nio_read(nio_view(data), NIO_FLOAT, at, zxv_boolean(1)));
}

static zx_value buffer_transform(zx_value context, zx_value args) {
  zx_value data = u_at(args, 0), matrix = u_get(u_at(args, 4), "val");
  int size = u_int(args, 1), stride = u_int(args, 2) / 4, count = u_int(args, 3);
  int wide = zxv_length(matrix) == 16 ? 4 : 3;
  if (size < 2 || size > wide) {
    nio_error("IllegalArgumentException", zxv_null());
  }
  if (nio_is(data)) {
    nio_check_writable(data);
  }
  int start = nio_is(data) ? buffer_position(data) : 0;
  int offset = (start + (gdx_count(args) > 5 ? u_int(args, 5) : 0)) / 4;
  float m[16];
  for (int i = 0; i < wide * wide; i++) {
    m[i] = (float)u_at_number(matrix, i);
  }
  for (int i = 0; i < count; i++) {
    float in[4];
    for (int k = 0; k < size; k++) {
      in[k] = buffer_float(data, 0, offset + i * stride + k);
    }
    for (int k = 0; k < size; k++) {
      float sum = in[0] * m[k];
      for (int j = 1; j < size; j++) {
        sum += in[j] * m[j * wide + k];
      }
      if (size < wide) {
        sum += m[(wide - 1) * wide + k];
      }
      int at = offset + i * stride + k;
      if (nio_is(data)) {
        nio_write(nio_view(data), NIO_FLOAT, (int)u_num(data, "_base") + at * 4,
                  zxv_number(sum), zxv_boolean(1));
      } else {
        zxv_set(data, zxv_number(at), zxv_number(sum));
      }
    }
  }
  return zxv_undefined();
}

static zx_value buffer_find(zx_value context, zx_value args) {
  zx_value vertex = u_at(args, 0), vertices = u_at(args, 2);
  int size = u_int(args, 1) / 4, count = u_int(args, 3), near = gdx_count(args) > 4;
  int from = nio_is(vertex) ? buffer_position(vertex) / 4 * 4 : 0;
  int start = nio_is(vertices) ? buffer_position(vertices) / 4 * 4 : 0;
  float epsilon = near ? (float)u_at_number(args, 4) : 0;
  for (int i = 0; i < count; i++) {
    int same = 1;
    for (int k = 0; k < size && same; k++) {
      float a = buffer_float(vertices, start, i * size + k),
            b = buffer_float(vertex, from, k);
      if (gdx_float_bits(a) != gdx_float_bits(b)) {
        float gap = a > b ? a - b : b - a;
        same = near ? !(gap > epsilon) : a == b;
      }
    }
    if (same) {
      return zxv_number(i);
    }
  }
  return zxv_number(-1);
}

enum {
  UNSAFE_NEW,
  UNSAFE_DISPOSE,
  UNSAFE_IS,
  UNSAFE_BYTES,
  UNSAFE_ADDRESS,
  UNSAFE_CLEAR
};

static zx_value buffer_unsafe(zx_value binding, zx_value args) {
  zx_value state = u_at(binding, 0), buffer = u_at(args, 0);
  zx_value held = u_get(state, "unsafe");
  int op = u_int(binding, 1), index = -1;
  double total = u_num(state, "allocated");
  if (op == UNSAFE_BYTES) {
    return zxv_number(total);
  }
  if (op == UNSAFE_NEW) {
    if (zxv_is_number(buffer)) {
      buffer = buffer_create(zxv_list(state, zxv_number(NIO_BYTE)), args);
    }
    u_push(held, buffer);
    u_number(state, "allocated", gdx_i32(total + u_num(buffer, "_capacity")));
    return buffer;
  }
  if (op == UNSAFE_ADDRESS) {
    return zxv_number(u_num(u_get(buffer, "_storage"), "address") +
                      u_num(buffer, "_base") + nio_position(buffer));
  }
  if (op == UNSAFE_CLEAR) {
    double from = u_num(buffer, "_base");
    zxv_method3(u_get(u_get(buffer, "_storage"), "bytes"), "fill", zxv_number(0),
                zxv_number(from), zxv_number(from + u_at_number(args, 1)));
    return zxv_undefined();
  }
  for (int i = 0; i < zxv_length(held); i++) {
    if (zxv_equal(u_at(held, i), buffer)) {
      index = i;
      break;
    }
  }
  if (op == UNSAFE_IS) {
    return zxv_boolean(index >= 0);
  }
  if (index < 0) {
    nio_error("IllegalArgumentException",
              zxv_string("buffer not allocated with newUnsafeByteBuffer or already "
                         "disposed"));
  }
  zxv_method2(held, "splice", zxv_number(index), zxv_number(1));
  u_number(state, "allocated", gdx_i32(total - u_num(buffer, "_capacity")));
  return zxv_undefined();
}

static zx_value buffer_utils(zx_value state) {
  zx_value type = zxv_object();
  const char *creators[] = {"newByteBuffer",  "newCharBuffer", "newShortBuffer",
                            "newIntBuffer",   "newLongBuffer", "newFloatBuffer",
                            "newDoubleBuffer"};
  for (int i = 0; i < NIO_KINDS; i++) {
    u_set(type, creators[i], u_bind(buffer_create, state, i, 0));
  }
  const char *unsafe[] = {"newUnsafeByteBuffer",    "disposeUnsafeByteBuffer",
                          "isUnsafeByteBuffer",     "getAllocatedBytesUnsafe",
                          "getUnsafeBufferAddress", "clear"};
  for (int i = 0; i < u_count(unsafe); i++) {
    u_set(type, unsafe[i], u_bind(buffer_unsafe, state, i, 0));
  }
  u_set(type, "copy", zxv_bind(buffer_copy, zxv_null()));
  u_set(type, "transform", zxv_bind(buffer_transform, zxv_null()));
  u_set(type, "findFloats", zxv_bind(buffer_find, zxv_null()));
  return gdx_register(type, BUFFER_UTILS, GDX_STATIC, 0);
}

static zx_value buffer_class(zx_value state, int kind) {
  zx_value type = zxv_object();
  u_set(type, "allocate", u_bind(buffer_make, state, HEAP_ALLOCATE, kind));
  u_set(type, "wrap", u_bind(buffer_make, state, HEAP_WRAP, kind));
  if (kind == NIO_BYTE) {
    u_set(type, "allocateDirect", u_bind(buffer_make, state, HEAP_DIRECT, kind));
  }
  return gdx_register(type, nio_classes[kind], 0, "java.nio.Buffer");
}

static void zx_module_init(void) {
  zxv_type_source(
      "export type BufferUtils = object;\n"

      "export interface Buffer { capacity():number; position():number; "
      "position(value:number):this; limit():number; limit(value:number):this; "
      "mark():this; reset():this; clear():this; flip():this; rewind():this; "
      "remaining():number; hasRemaining():boolean; isDirect():boolean; "
      "isReadOnly():boolean; hasArray():boolean; duplicate():this; slice():this; "
      "compact():this; order():string; order(value:string):this; get():number; "
      "get(index:number):number; "
      "get(target:number[],offset?:number,count?:number):this; "
      "put(value:number):this; put(index:number,value:number):this; "
      "put(source:number[],offset?:number,count?:number):this; "
      "put(source:Buffer):this; equals(other:unknown):boolean; toString():string; "
      "array():number[]; arrayOffset():number; asReadOnlyBuffer():this; "
      "compareTo(other:Buffer):number; hashCode():number; } "
      "export interface CharBuffer extends Buffer { put(value:number):this; "
      "put(index:number,value:number):this; "
      "put(source:number[],offset?:number,count?:number):this; "
      "put(source:Buffer|string):this; "
      "length():number; charAt(index:number):number; } "
      "export interface ShortBuffer extends Buffer {} "
      "export interface IntBuffer extends Buffer {} "
      "export interface LongBuffer extends Buffer {} "
      "export interface FloatBuffer extends Buffer {} "
      "export interface DoubleBuffer extends Buffer {} "
      "export interface ByteBuffer extends Buffer { "
      "asCharBuffer():CharBuffer; asShortBuffer():ShortBuffer; "
      "asIntBuffer():IntBuffer; asLongBuffer():LongBuffer; "
      "asFloatBuffer():FloatBuffer; asDoubleBuffer():DoubleBuffer; "
      "getChar(index?:number):number; getShort(index?:number):number; "
      "getInt(index?:number):number; getLong(index?:number):number; "
      "getFloat(index?:number):number; getDouble(index?:number):number; "
      "putChar(value:number):this; putChar(index:number,value:number):this; "
      "putShort(value:number):this; putShort(index:number,value:number):this; "
      "putInt(value:number):this; putInt(index:number,value:number):this; "
      "putLong(value:number):this; putLong(index:number,value:number):this; "
      "putFloat(value:number):this; putFloat(index:number,value:number):this; "
      "putDouble(value:number):this; putDouble(index:number,value:number):this; } "
      "export interface BufferMatrix { readonly val:number[]; } "
      "export type BufferItems=number[]|Int8Array|Uint16Array|Int16Array|Int32Array|"
      "Float32Array|Float64Array; "
      "export declare const BufferUtils:{ "
      "newByteBuffer(size:number):ByteBuffer; newCharBuffer(size:number):CharBuffer; "
      "newShortBuffer(size:number):ShortBuffer; newIntBuffer(size:number):IntBuffer; "
      "newLongBuffer(size:number):LongBuffer; "
      "newFloatBuffer(size:number):FloatBuffer; "
      "newDoubleBuffer(size:number):DoubleBuffer; "
      "newUnsafeByteBuffer(source:number|ByteBuffer):ByteBuffer; "
      "disposeUnsafeByteBuffer(buffer:ByteBuffer):void; "
      "isUnsafeByteBuffer(buffer:ByteBuffer):boolean; "
      "getAllocatedBytesUnsafe():number; "
      "getUnsafeBufferAddress(buffer:Buffer):number; "
      "clear(buffer:ByteBuffer,bytes:number):void; "
      "copy(source:Buffer,target:Buffer,count:number):void; "
      "copy(source:BufferItems,target:Buffer,count:number,offset:number):void; "
      "copy(source:BufferItems,offset:number,target:Buffer,count:number):void; "
      "copy(source:BufferItems,offset:number,count:number,target:Buffer):void; "
      "transform(data:Buffer|number[],size:number,stride:number,count:number,"
      "matrix:BufferMatrix,offset?:number):void; "
      "findFloats(vertex:Buffer|number[],stride:number,vertices:Buffer|number[],"
      "count:number,epsilon?:number):number; }; "
      "export interface BufferClass<T> { allocate(size:number):T; "
      "wrap(items:number[],offset?:number,count?:number):T; } "
      "export declare const Buffer:object; "
      "export declare const ByteBuffer:BufferClass<ByteBuffer>&{ "
      "allocateDirect(size:number):ByteBuffer }; "
      "export declare const CharBuffer:BufferClass<CharBuffer>&{ "
      "wrap(text:string,from?:number,to?:number):CharBuffer }; "
      "export declare const ShortBuffer:BufferClass<ShortBuffer>; "
      "export declare const IntBuffer:BufferClass<IntBuffer>; "
      "export declare const LongBuffer:BufferClass<LongBuffer>; "
      "export declare const FloatBuffer:BufferClass<FloatBuffer>; "
      "export declare const DoubleBuffer:BufferClass<DoubleBuffer>;");
  zx_value state = zxv_record("address", zxv_number(4096), "allocated", zxv_number(0),
                              "unsafe", zxv_array());
  zxv_export("BufferUtils", buffer_utils(state));
  /* A Java program can bind the java.nio names to these and declare them. */
  zxv_export("Buffer", gdx_register(zxv_object(), "java.nio.Buffer", 0, 0));
  zxv_export("ByteBuffer", buffer_class(state, NIO_BYTE));
  zxv_export("CharBuffer", buffer_class(state, NIO_CHAR));
  zxv_export("ShortBuffer", buffer_class(state, NIO_SHORT));
  zxv_export("IntBuffer", buffer_class(state, NIO_INT));
  zxv_export("LongBuffer", buffer_class(state, NIO_LONG));
  zxv_export("FloatBuffer", buffer_class(state, NIO_FLOAT));
  zxv_export("DoubleBuffer", buffer_class(state, NIO_DOUBLE));
}
