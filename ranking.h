#ifndef GDX_RANKING_H
#define GDX_RANKING_H

/* Array, QuickSelect, Select and Sort, libGDX 1.14.2 (Apache-2.0).
 * Rank is one-based. The order left by partitioning is visible to the caller. */
static double rank_compare(zx_value comparator, zx_value left, zx_value right) {
  if (u_is_null(comparator) || u_is_undefined(comparator)) {
    map_error("NullPointerException");
  }
  return u_value_number(object_array_compare_pair(comparator, left, right));
}

static void rank_swap(zx_value items, int left, int right) {
  zx_value previous = u_at(items, left);
  zxv_set(items, zxv_number(left), u_at(items, right));
  zxv_set(items, zxv_number(right), previous);
}

/* Choose the same pivot on equal elements as the JVM. */
static int rank_pivot(zx_value items, zx_value comparator, int left, int right) {
  int mid = left + (right - left) / 2;
  zx_value a = u_at(items, left), b = u_at(items, mid), c = u_at(items, right);
  if (rank_compare(comparator, a, b) > 0) {
    if (rank_compare(comparator, b, c) > 0) {
      return mid;
    }
    return rank_compare(comparator, a, c) > 0 ? right : left;
  }
  if (rank_compare(comparator, a, c) > 0) {
    return left;
  }
  return rank_compare(comparator, b, c) > 0 ? right : mid;
}

static int rank_index(zx_value items, zx_value comparator, int rank, int size,
                      int quick) {
  if (!quick && (size < 1 || rank > size)) {
    gdx_raise("GdxRuntimeException",
              size < 1 ? "cannot select from empty array (size < 1)"
                       : "Kth rank is larger than size. k: #, size: #",
              rank, size, 0);
  }
  if (size < 1 || size > zxv_length(items)) {
    map_error("ArrayIndexOutOfBoundsException");
  }
  if (!quick && (rank == 1 || rank == size)) {
    int best = 0;
    for (int i = 1; i < size; i++) {
      double cmp = rank_compare(comparator, u_at(items, i), u_at(items, best));
      if (rank == 1 ? cmp < 0 : cmp > 0) {
        best = i;
      }
    }
    return best;
  }
  int left = 0, right = size - 1;
  while (left < right) {
    int mid = rank_pivot(items, comparator, left, right);
    zx_value pivot = u_at(items, mid);
    rank_swap(items, right, mid);
    int split = left;
    for (int i = left; i < right; ++i) {
      if (rank_compare(comparator, u_at(items, i), pivot) < 0) {
        rank_swap(items, split++, i);
      }
    }
    rank_swap(items, right, split);
    if (rank == split + 1) {
      return split;
    }
    if (rank <= split) {
      right = split - 1;
    } else {
      left = split + 1;
    }
  }
  if (left > right) {
    map_error("ArrayIndexOutOfBoundsException");
  }
  return left;
}

static zx_value rank_range(zx_value items, zx_value comparator, int start, int end,
                           int reverse) {
  if (start > end) {
    map_error("IllegalArgumentException");
  }
  if (start < 0 || end > zxv_length(items)) {
    map_error("ArrayIndexOutOfBoundsException");
  }
  zx_value active = zxv_method2(items, "slice", zxv_number(start), zxv_number(end));
  if (reverse) {
    zxv_method0(active, "reverse");
  } else {
    zxv_method1(active, "sort", zxv_bind(object_array_compare, comparator));
  }
  for (int i = start; i < end; i++) {
    zxv_set(items, zxv_number(i), u_at(active, i - start));
  }
  return zxv_undefined();
}

enum { RANK_SORT, RANK_SELECT, RANK_QUICK, RANK_INDEX };

static zx_value ranking_method(zx_value binding, zx_value args) {
  int op = zxv_as_number(binding);
  zx_value list = u_at(args, 0), cmp = u_at(args, 1);
  if (op == RANK_SORT) {
    if (!zxv_is_array(list)) {
      return rank_range(u_get(list, "items"), cmp, 0, u_num(list, "size"), 0);
    }
    if (zxv_is_number(cmp)) {
      return rank_range(list, zxv_undefined(), u_int(args, 1), u_int(args, 2), 0);
    }
    if (!u_is_undefined(u_at(args, 2))) {
      return rank_range(list, cmp, u_int(args, 2), u_int(args, 3), 0);
    }
    return rank_range(list, cmp, 0, zxv_length(list), 0);
  }
  int index = rank_index(list, cmp, u_int(args, 2), u_int(args, 3), op == RANK_QUICK);
  return op == RANK_SELECT ? u_at(list, index) : zxv_number(index);
}

static const char *ranking_name(int kind) {
  return kind == RANK_SORT    ? GDX_UTIL "Sort"
         : kind == RANK_QUICK ? GDX_UTIL "QuickSelect"
                              : GDX_UTIL "Select";
}

static zx_value ranking_new(zx_value binding, zx_value args) {
  int kind = zxv_as_number(binding);
  zx_value self = zxv_object();
  u_set(self, kind == RANK_SORT ? "sort" : "select", zxv_bind(ranking_method, binding));
  if (kind == RANK_SELECT) {
    u_set(self, "selectIndex", zxv_bind(ranking_method, zxv_number(RANK_INDEX)));
  }
  return gdx_identify(self, ranking_name(kind));
}

static zx_value ranking_instance(zx_value self, zx_value args) {
  return self;
}

static zx_value ranking_constructor(int kind) {
  zx_value type = zxv_number(kind), ctor = zxv_bind(ranking_new, type);
  if (kind != RANK_QUICK) {
    u_set(ctor, "instance", zxv_bind(ranking_instance, ranking_new(type, zxv_array())));
  }
  return gdx_register(ctor, ranking_name(kind), GDX_DEFAULT_CTOR, NULL);
}
#endif
