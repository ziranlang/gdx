/* libGDX 1.14.2 Bits.java (Apache-2.0, see LIBGDX-LICENSE).
 * The ZX map stores nonzero 32-bit halves, never a Java long converted to a
 * double. Capacity is visible in 64-bit words, independent of logical length. */
enum {
  B_GET,
  B_GET_CLEAR,
  B_GET_SET,
  B_SET,
  B_FLIP,
  B_CLEAR,
  B_CAPACITY,
  B_LENGTH,
  B_NOT_EMPTY,
  B_EMPTY,
  B_NEXT_SET,
  B_NEXT_CLEAR,
  B_AND,
  B_AND_NOT,
  B_OR,
  B_XOR,
  B_INTERSECTS,
  B_CONTAINS,
  B_HASH,
  B_EQUALS
};

static uint32_t bits_read(zx_value words, int half) {
  return (uint32_t)gdx_i32(u_value_number(zxv_method1(words, "get", zxv_number(half))));
}

static void bits_write(zx_value words, int half, uint32_t value) {
  if (value == 0) {
    zxv_method1(words, "delete", zxv_number(half));
  } else {
    zxv_method2(words, "set", zxv_number(half), zxv_number((int32_t)value));
  }
}

static int bits_last_half(zx_value pairs) {
  int last = -1;
  for (int i = 0; i < zxv_length(pairs); i++) {
    int half = u_int(u_at(pairs, i), 0);
    if (half > last) {
      last = half;
    }
  }
  return last;
}

static uint32_t bits_length(zx_value words) {
  int half = bits_last_half(map_pairs(words));
  if (half < 0) {
    return 0;
  }
  uint32_t word = bits_read(words, half);
  int bit = 31;
  while (!(word & (1u << bit))) {
    bit--;
  }
  return (uint32_t)half * 32u + bit + 1;
}

static zx_value bits_next(zx_value words, int capacity, uint32_t from, int clear) {
  int half = from >> 5;
  int end = capacity * 2;
  uint32_t word = 0;
  if (half < end) {
    word = bits_read(words, half);
    if (clear) {
      word = ~word;
    }
    word &= 0xffffffffu << (from & 31);
    if (!word && !clear) {
      zx_value pairs = map_pairs(words);
      int next = end;
      for (int i = 0; i < zxv_length(pairs); i++) {
        int candidate = u_int(u_at(pairs, i), 0);
        if (candidate > half && candidate < next) {
          next = candidate;
        }
      }
      half = next;
      if (half < end) {
        word = bits_read(words, half);
      }
    }
    while (clear && !word && ++half < end) {
      word = ~bits_read(words, half);
    }
  }
  if (!word) {
    return zxv_number(clear ? (int32_t)((uint32_t)capacity << 6) : -1);
  }
  int bit = 0;
  while (!(word & (1u << bit))) {
    bit++;
  }
  return zxv_number((int32_t)((uint32_t)half * 32u + bit));
}

static zx_value bits_hash(zx_value words, int capacity) {
  int last = bits_length(words) >> 6;
  /* Upstream's inclusive loop reads the next word at exact multiples of 64. */
  if (last >= capacity) {
    map_error("ArrayIndexOutOfBoundsException");
  }
  uint32_t hash = 0;
  for (int i = 0; i <= last; i++) {
    uint32_t folded = bits_read(words, 2 * i) ^ bits_read(words, 2 * i + 1);
    hash = hash * 127u + folded;
  }
  return zxv_number((int32_t)hash);
}

static zx_value bits_combine(zx_value self, zx_value words, int op, zx_value other) {
  if (!u_is_object(other) || u_is_undefined(u_get(other, "__gdxBits"))) {
    if (op == B_EQUALS) {
      return zxv_boolean(0);
    }
    map_error("NullPointerException");
  }
  zx_value right = u_get(other, "__gdxBits");
  if (op == B_EQUALS && u_num(words, "size") != u_num(right, "size")) {
    return zxv_boolean(0);
  }
  if ((op == B_OR || op == B_XOR) &&
      u_num(other, "__capacity") > u_num(self, "__capacity")) {
    /* checkCapacity receives the other array's length, not its last index. */
    u_number(self, "__capacity", u_num(other, "__capacity") + 1);
  }
  /* Snapshot before mutating, including for a.xor(a) and a.andNot(a). */
  zx_value pairs = map_pairs(op == B_AND ? words : right);
  for (int i = 0; i < zxv_length(pairs); i++) {
    int half = u_int(u_at(pairs, i), 0);
    uint32_t a = bits_read(words, half), b = bits_read(right, half);
    switch (op) {
    case B_AND:
      bits_write(words, half, a & b);
      break;
    case B_AND_NOT:
      bits_write(words, half, a & ~b);
      break;
    case B_OR:
      bits_write(words, half, a | b);
      break;
    case B_XOR:
      bits_write(words, half, a ^ b);
      break;
    case B_INTERSECTS:
      if (a & b) {
        return zxv_boolean(1);
      }
      break;
    case B_CONTAINS:
    case B_EQUALS:
      if (op == B_EQUALS ? a != b : (a & b) != b) {
        return zxv_boolean(0);
      }
      break;
    }
  }
  if (op == B_INTERSECTS || op == B_CONTAINS || op == B_EQUALS) {
    return zxv_boolean(op != B_INTERSECTS);
  }
  return zxv_undefined();
}

static zx_value bits_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  zx_value words = u_get(self, "__gdxBits");
  int op = u_int(binding, 1), capacity = u_num(self, "__capacity");
  if (op == B_CAPACITY) {
    return zxv_number((int32_t)((uint32_t)capacity << 6));
  }
  if (op == B_LENGTH) {
    return zxv_number((int32_t)bits_length(words));
  }
  if (op == B_EMPTY || op == B_NOT_EMPTY) {
    return zxv_boolean((u_num(words, "size") == 0) == (op == B_EMPTY));
  }
  if (op == B_HASH) {
    return bits_hash(words, capacity);
  }
  if (op >= B_AND) {
    return bits_combine(self, words, op, first);
  }
  if (op == B_CLEAR && u_is_undefined(first)) {
    zxv_method0(words, "clear");
    return zxv_undefined();
  }
  uint32_t index = (uint32_t)gdx_i32(u_value_number(first));
  if (op == B_NEXT_SET || op == B_NEXT_CLEAR) {
    return bits_next(words, capacity, index, op == B_NEXT_CLEAR);
  }
  int half = index >> 5;
  uint32_t mask = 1u << (index & 31), old = bits_read(words, half);
  if (op == B_SET || op == B_GET_SET || op == B_FLIP) {
    if (half / 2 >= capacity) {
      u_number(self, "__capacity", half / 2 + 1);
    }
    bits_write(words, half, op == B_FLIP ? old ^ mask : old | mask);
  } else if (op == B_CLEAR || op == B_GET_CLEAR) {
    bits_write(words, half, old & ~mask);
  }
  if (op == B_GET || op == B_GET_SET || op == B_GET_CLEAR) {
    return zxv_boolean((old & mask) != 0);
  }
  return zxv_undefined();
}

static zx_value bits_new(zx_value binding, zx_value args) {
  zx_value first = u_at(args, 0);
  if (u_is_null(first)) {
    map_error("NullPointerException");
  }
  int copy = u_is_object(first);
  int capacity = copy ? (int)u_num(first, "__capacity")
                      : (int)(((uint32_t)gdx_i32(u_value_number(first))) >> 6) + 1;
  zx_value words =
      zxv_new_map(copy ? map_pairs(u_get(first, "__gdxBits")) : zxv_array());
  zx_value self = zxv_record("__gdxBits", words, "__capacity", zxv_number(capacity));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "get",        "getAndClear",  "getAndSet",   "set",      "flip",
        "clear",      "numBits",      "length",      "notEmpty", "isEmpty",
        "nextSetBit", "nextClearBit", "and",         "andNot",   "or",
        "xor",        "intersects",   "containsAll", "hashCode", "equals"};
    for (int i = 0; i <= B_EQUALS; i++) {
      gdx_share(methods, names[i], bits_method, i, 0);
    }
    gdx_identify(methods, GDX_UTIL "Bits");
  }
  zxv_set_prototype(self, methods);

  return self;
}
