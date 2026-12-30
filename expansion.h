#ifndef GDX_EXPANSION_H
#define GDX_EXPANSION_H

/* Shewchuk's floating-point expansions, as used by libGDX 1.14.2
 * ShewchukExactPredicates (public domain algorithm, Apache-2.0 port).
 * An expansion is an exact sum of non-overlapping doubles, smallest first.
 * The operation order is part of the result: do not reorder arithmetic. */
#define EX_EPSILON 1.1102230246251565e-16
#define EX_SPLITTER 134217729.0
#define EX_RESULT ((3 + 8 * EX_EPSILON) * EX_EPSILON)

typedef struct {
  int n;
  double *v;
} Expansion;

/* The slow paths build at most this many components. They run one at a time
 * and never call out, so they share one block. */
enum { EX_POOL = 40960 };

static double *ex_pool;
static int ex_used;

static void ex_begin(void) {
  if (!ex_pool) {
    ex_pool = malloc(EX_POOL * sizeof *ex_pool);
    if (!ex_pool) {
      zxv_throw(zxv_record("name", zxv_string("OutOfMemoryError")));
    }
  }
  ex_used = 0;
}

static Expansion ex_make(int capacity) {
  Expansion e = {capacity, ex_pool + ex_used};
  ex_used += capacity;
  return e;
}

static double ex_sum_tail(double a, double b, double x) {
  double part = x - a;
  return a - (x - part) + (b - part);
}

static double ex_diff_tail(double a, double b, double x) {
  double part = a - x;
  return a - (x + part) + (part - b);
}

static double ex_high(double a) {
  double c = EX_SPLITTER * a;
  return c - (c - a);
}

static double ex_product_tail(double a, double b, double x) {
  double ah = ex_high(a), al = a - ah, bh = ex_high(b), bl = b - bh;
  return al * bl - (x - ah * bh - al * bh - ah * bl);
}

static double ex_square_tail(double a, double x) {
  double h = ex_high(a), l = a - h;
  return l * l - (x - h * h - (h + h) * l);
}

static Expansion ex_one(double value) {
  Expansion e = ex_make(1);
  e.v[0] = value;
  return e;
}

/* (s1 + s0) + (t1 + t0) as four components. */
static Expansion ex_pair_sum(double s1, double s0, double t1, double t0) {
  Expansion e = ex_make(4);
  double i = s0 + t0;
  e.v[0] = ex_sum_tail(s0, t0, i);
  double j = s1 + i, k = ex_sum_tail(s1, i, j);
  i = k + t1;
  e.v[1] = ex_sum_tail(k, t1, i);
  double top = j + i;
  e.v[2] = ex_sum_tail(j, i, top);
  e.v[3] = top;
  return e;
}

/* a * d - c * b */
static Expansion ex_cross(double a, double b, double c, double d) {
  double s1 = a * d, t1 = c * b;
  double s0 = ex_product_tail(a, d, s1), t0 = ex_product_tail(c, b, t1);
  Expansion e = ex_make(4);
  double i = s0 - t0;
  e.v[0] = ex_diff_tail(s0, t0, i);
  double j = s1 + i, k = ex_sum_tail(s1, i, j);
  i = k - t1;
  e.v[1] = ex_diff_tail(k, t1, i);
  double top = j + i;
  e.v[2] = ex_sum_tail(j, i, top);
  e.v[3] = top;
  return e;
}

static Expansion ex_products(double a, double b, double c, double d) {
  double s = a * b, t = c * d;
  return ex_pair_sum(s, ex_product_tail(a, b, s), t, ex_product_tail(c, d, t));
}

static Expansion ex_squares(double a, double b) {
  double s = a * a, t = b * b;
  return ex_pair_sum(s, ex_square_tail(a, s), t, ex_square_tail(b, t));
}

static double ex_product(double a, double b, double *low) {
  double x = a * b;
  *low = ex_product_tail(a, b, x);
  return x;
}

/* (a1 + a0) * b */
static Expansion ex_scaled_pair(double a1, double a0, double b) {
  Expansion e = ex_make(4);
  double low, i = ex_product(a0, b, &e.v[0]), j = ex_product(a1, b, &low);
  double k = i + low;
  e.v[1] = ex_sum_tail(i, low, k);
  double top = j + k;
  e.v[2] = k - (top - j);
  e.v[3] = top;
  return e;
}

static Expansion ex_sum(Expansion e, Expansion f) {
  Expansion h = ex_make(e.n + f.n);
  double enow = e.v[0], fnow = f.v[0], q, next, low;
  int i = 0, j = 0, n = 0;
  if ((fnow > enow) == (fnow > -enow)) {
    q = enow;
    enow = ++i < e.n ? e.v[i] : 0;
  } else {
    q = fnow;
    fnow = ++j < f.n ? f.v[j] : 0;
  }
  /* The first addition may use the shorter two-term sum. */
  int quick = i < e.n && j < f.n;
  while (i < e.n || j < f.n) {
    double term;
    if (j >= f.n || (i < e.n && (fnow > enow) == (fnow > -enow))) {
      term = enow;
      enow = ++i < e.n ? e.v[i] : 0;
    } else {
      term = fnow;
      fnow = ++j < f.n ? f.v[j] : 0;
    }
    next = q + term;
    low = quick ? q - (next - term) : ex_sum_tail(q, term, next);
    quick = 0;
    q = next;
    if (low != 0) {
      h.v[n++] = low;
    }
  }
  if (q != 0 || !n) {
    h.v[n++] = q;
  }
  h.n = n;
  return h;
}

static Expansion ex_scale(Expansion e, double b) {
  Expansion h = ex_make(2 * e.n);
  int n = 0;
  double low, q = ex_product(e.v[0], b, &low);
  if (low != 0) {
    h.v[n++] = low;
  }
  for (int i = 1; i < e.n; i++) {
    double tail, product = ex_product(e.v[i], b, &tail);
    double sum = q + tail;
    low = ex_sum_tail(q, tail, sum);
    if (low != 0) {
      h.v[n++] = low;
    }
    q = product + sum;
    low = sum - (q - product);
    if (low != 0) {
      h.v[n++] = low;
    }
  }
  if (q != 0 || !n) {
    h.v[n++] = q;
  }
  h.n = n;
  return h;
}

static Expansion ex_sum3(Expansion a, Expansion b, Expansion c) {
  return ex_sum(ex_sum(a, b), c);
}

static Expansion ex_twice(Expansion e, double a, double b) {
  return ex_scale(ex_scale(e, a), b);
}

static Expansion ex_negate(Expansion e) {
  for (int i = 0; i < e.n; i++) {
    e.v[i] = -e.v[i];
  }
  return e;
}

static double ex_estimate(Expansion e) {
  double q = e.v[0];
  for (int i = 1; i < e.n; i++) {
    q += e.v[i];
  }
  return q;
}

static double ex_last(Expansion e) {
  return e.v[e.n - 1];
}
#endif
