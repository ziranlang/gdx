#ifndef GDX_PREDICATES_EXACT_H
#define GDX_PREDICATES_EXACT_H
#include "expansion.h"

/* libGDX 1.14.2 ShewchukExactPredicates (Apache-2.0). Each test first uses
 * plain doubles, then an estimate of the exact sum, and only then the full sum.
 * Every stage returns its own value, so the thresholds match upstream. */
#define EXACT_NAME "com.badlogic.gdx.math.ShewchukExactPredicates"

static double orient_exact(double ax, double ay, double bx, double by, double cx,
                           double cy) {
  double left = (ax - cx) * (by - cy), right = (ay - cy) * (bx - cx);
  double det = left - right, size = fabs(left + right), e = EX_EPSILON;
  if (fabs(det) >= (3 + 16 * e) * e * size) {
    return det;
  }
  ex_begin();
  double x = ax - cx, u = bx - cx, y = ay - cy, v = by - cy;
  Expansion b = ex_cross(x, u, y, v);
  det = ex_estimate(b);
  if (fabs(det) >= (2 + 12 * e) * e * size) {
    return det;
  }
  double xt = ex_diff_tail(ax, cx, x), ut = ex_diff_tail(bx, cx, u);
  double yt = ex_diff_tail(ay, cy, y), vt = ex_diff_tail(by, cy, v);
  if (xt == 0 && yt == 0 && ut == 0 && vt == 0) {
    return det;
  }
  double bound = (9 + 64 * e) * e * e * size + EX_RESULT * fabs(det);
  det += (x * vt + v * xt) - (y * ut + u * yt);
  if (fabs(det) >= bound) {
    return det;
  }
  Expansion sum = ex_sum(b, ex_cross(xt, u, yt, v));
  sum = ex_sum(sum, ex_cross(x, ut, y, vt));
  return ex_last(ex_sum(sum, ex_cross(xt, ut, yt, vt)));
}

/* Three corners relative to the tested point. axis[0..2] are x, y and z. */
typedef struct {
  double axis[3][3], tail[3][3], plus[3], minus[3];
} ExactCorners;

static void corners_read(ExactCorners *c, const double *v, int axes) {
  for (int i = 0; i < 3; i++) {
    for (int k = 0; k < axes; k++) {
      c->axis[k][i] = v[i * axes + k] - v[3 * axes + k];
    }
  }
  for (int i = 0; i < 3; i++) {
    int q = (i + 1) % 3, r = (i + 2) % 3;
    c->plus[i] = c->axis[0][q] * c->axis[1][r];
    c->minus[i] = c->axis[0][r] * c->axis[1][q];
  }
}

/* Reads what the subtractions lost. Returns whether anything was. */
static int corners_tails(ExactCorners *c, const double *v, int axes) {
  int any = 0;
  for (int i = 0; i < 3; i++) {
    for (int k = 0; k < axes; k++) {
      double tail = ex_diff_tail(v[i * axes + k], v[3 * axes + k], c->axis[k][i]);
      c->tail[k][i] = tail;
      any |= tail != 0;
    }
  }
  return any;
}

static double corners_minor(ExactCorners *c, int i) {
  int q = (i + 1) % 3, r = (i + 2) % 3;
  return c->axis[0][q] * c->axis[1][r] - c->axis[1][q] * c->axis[0][r];
}

/* First-order change of the minor. */
static double corners_shift(ExactCorners *c, int i) {
  int q = (i + 1) % 3, r = (i + 2) % 3;
  return c->axis[0][q] * c->tail[1][r] + c->axis[1][r] * c->tail[0][q] -
         (c->axis[1][q] * c->tail[0][r] + c->axis[0][r] * c->tail[1][q]);
}

static Expansion corners_cross(ExactCorners *c, int i) {
  int q = (i + 1) % 3, r = (i + 2) % 3;
  return ex_cross(c->axis[0][q], c->axis[1][q], c->axis[0][r], c->axis[1][r]);
}

/* Corner i's tail against the neighbour at p. */
static Expansion corners_edge(ExactCorners *c, int i, int p, int flip) {
  double x = c->tail[0][i], y = c->tail[1][i], u = c->axis[0][p], v = c->axis[1][p];
  if (x == 0 && y == 0) {
    return ex_one(0);
  }
  if (x == 0 || y == 0) {
    Expansion e = ex_make(2);
    double factor = x == 0 ? (flip ? y : -y) : (flip ? -x : x);
    e.v[1] = ex_product(factor, x == 0 ? u : v, &e.v[0]);
    return e;
  }
  return flip ? ex_cross(y, v, x, u) : ex_cross(x, u, y, v);
}

static void corners_product(Expansion *sum, double a, double b, double z, double tail) {
  double low, high = ex_product(a, b, &low);
  *sum = ex_sum(*sum, ex_scaled_pair(high, low, z));
  if (tail != 0) {
    *sum = ex_sum(*sum, ex_scaled_pair(high, low, tail));
  }
}

static double orient3_adapt(ExactCorners *c, const double *v, double size) {
  double e = EX_EPSILON, *z = c->axis[2], *zt = c->tail[2];
  Expansion minor[3], near[3], far[3], mixed[3];
  ex_begin();
  for (int i = 0; i < 3; i++) {
    minor[i] = corners_cross(c, i);
  }
  Expansion sum = ex_sum3(ex_scale(minor[0], z[0]), ex_scale(minor[1], z[1]),
                          ex_scale(minor[2], z[2]));
  double det = ex_estimate(sum);
  if (fabs(det) >= (3 + 28 * e) * e * size || !corners_tails(c, v, 3)) {
    return det;
  }
  double bound = (26 + 288 * e) * e * e * size + EX_RESULT * fabs(det), change = 0;
  for (int i = 0; i < 3; i++) {
    change = change + z[i] * corners_shift(c, i) + zt[i] * corners_minor(c, i);
  }
  det += change;
  if (fabs(det) >= bound) {
    return det;
  }
  for (int i = 0; i < 3; i++) {
    near[i] = corners_edge(c, i, (i + 1) % 3, 0);
    far[i] = corners_edge(c, i, (i + 2) % 3, 1);
  }
  for (int i = 0; i < 3; i++) {
    mixed[i] = ex_sum(near[(i + 1) % 3], far[(i + 2) % 3]);
    sum = ex_sum(sum, ex_scale(mixed[i], z[i]));
  }
  for (int i = 0; i < 3; i++) {
    if (zt[i] != 0) {
      sum = ex_sum(sum, ex_scale(minor[i], zt[i]));
      sum = ex_sum(sum, ex_scale(mixed[i], zt[i]));
    }
  }
  for (int i = 0; i < 3; i++) {
    int q = (i + 1) % 3, r = (i + 2) % 3;
    double x = c->tail[0][i];
    if (x != 0 && c->tail[1][q] != 0) {
      corners_product(&sum, x, c->tail[1][q], z[r], zt[r]);
    }
    if (x != 0 && c->tail[1][r] != 0) {
      corners_product(&sum, -x, c->tail[1][r], z[q], zt[q]);
    }
  }
  return ex_last(sum);
}

static double orient3_exact(const double *v, int fast) {
  ExactCorners c;
  corners_read(&c, v, 3);
  double *x = c.axis[0], *y = c.axis[1], *z = c.axis[2];
  if (fast) {
    return x[0] * (z[1] * y[2] - y[1] * z[2]) + x[1] * (z[2] * y[0] - y[2] * z[0]) +
           x[2] * (z[0] * y[1] - y[0] * z[1]);
  }
  double det = z[0] * (c.minus[0] - c.plus[0]) + z[1] * (c.minus[1] - c.plus[1]) +
               z[2] * (c.minus[2] - c.plus[2]);
  double size = (fabs(c.plus[0]) + fabs(c.minus[0])) * fabs(z[0]) +
                (fabs(c.plus[1]) + fabs(c.minus[1])) * fabs(z[1]) +
                (fabs(c.plus[2]) + fabs(c.minus[2])) * fabs(z[2]);
  double bound = (7 + 56 * EX_EPSILON) * EX_EPSILON * size;
  return det > bound || -det > bound ? det : -orient3_adapt(&c, v, size);
}

static double circle_adapt(ExactCorners *c, const double *v, double size) {
  double e = EX_EPSILON;
  double *x = c->axis[0], *y = c->axis[1], *xt = c->tail[0], *yt = c->tail[1];
  Expansion minor[3], square[3], lead[2][3], part[3];
  ex_begin();
  for (int i = 0; i < 3; i++) {
    minor[i] = corners_cross(c, i);
    part[i] = ex_sum(ex_twice(minor[i], x[i], x[i]), ex_twice(minor[i], y[i], y[i]));
  }
  Expansion sum = ex_sum3(part[0], part[1], part[2]);
  double det = ex_estimate(sum);
  if (fabs(det) >= (4 + 48 * e) * e * size || !corners_tails(c, v, 2)) {
    return det;
  }
  double bound = (44 + 576 * e) * e * e * size + EX_RESULT * fabs(det), change[3];
  for (int i = 0; i < 3; i++) {
    change[i] = (x[i] * x[i] + y[i] * y[i]) * corners_shift(c, i) +
                2 * (x[i] * xt[i] + y[i] * yt[i]) * corners_minor(c, i);
  }
  det += change[0] + change[1] + change[2];
  if (fabs(det) >= bound) {
    return det;
  }
  for (int i = 0; i < 3; i++) {
    square[i] = ex_squares(x[i], y[i]);
  }
  for (int i = 0; i < 3; i++) {
    int q = (i + 1) % 3, r = (i + 2) % 3;
    if (xt[i] != 0) {
      lead[0][i] = ex_scale(minor[i], xt[i]);
      sum = ex_sum(sum, ex_sum3(ex_scale(lead[0][i], 2 * x[i]),
                                ex_twice(square[r], xt[i], y[q]),
                                ex_twice(square[q], xt[i], -y[r])));
    }
    if (yt[i] != 0) {
      lead[1][i] = ex_scale(minor[i], yt[i]);
      sum = ex_sum(sum, ex_sum3(ex_scale(lead[1][i], 2 * y[i]),
                                ex_twice(square[q], yt[i], x[r]),
                                ex_twice(square[r], yt[i], -x[q])));
    }
  }
  for (int i = 0; i < 3; i++) {
    int q = (i + 1) % 3, r = (i + 2) % 3;
    if (xt[i] == 0 && yt[i] == 0) {
      continue;
    }
    Expansion mixed, tails;
    if (xt[q] != 0 || yt[q] != 0 || xt[r] != 0 || yt[r] != 0) {
      mixed = ex_sum(ex_products(xt[q], y[r], x[q], yt[r]),
                     ex_products(xt[r], -y[q], x[r], -yt[q]));
      tails = ex_cross(xt[q], yt[q], xt[r], yt[r]);
    } else {
      mixed = ex_one(0);
      tails = ex_one(0);
    }
    for (int k = 0; k < 2; k++) {
      double tail = c->tail[k][i], full = 2 * c->axis[k][i];
      if (tail == 0) {
        continue;
      }
      Expansion first = ex_scale(mixed, tail), second = ex_scale(tails, tail);
      sum = ex_sum(sum, ex_sum(ex_scale(lead[k][i], tail), ex_scale(first, full)));
      sum = ex_sum(sum, ex_sum3(ex_scale(second, full), ex_scale(second, tail),
                                ex_scale(first, tail)));
      if (k == 0 && yt[q] != 0) {
        sum = ex_sum(sum, ex_twice(square[r], tail, yt[q]));
      }
      if (k == 0 && yt[r] != 0) {
        sum = ex_sum(sum, ex_twice(square[q], -tail, yt[r]));
      }
    }
  }
  return ex_last(sum);
}

static double circle_exact(const double *v, int fast) {
  ExactCorners c;
  corners_read(&c, v, 2);
  double lift[3];
  for (int i = 0; i < 3; i++) {
    lift[i] = c.axis[0][i] * c.axis[0][i] + c.axis[1][i] * c.axis[1][i];
  }
  double det = lift[0] * (c.plus[0] - c.minus[0]) + lift[1] * (c.plus[1] - c.minus[1]) +
               lift[2] * (c.plus[2] - c.minus[2]);
  double size = (fabs(c.plus[0]) + fabs(c.minus[0])) * lift[0] +
                (fabs(c.plus[1]) + fabs(c.minus[1])) * lift[1] +
                (fabs(c.plus[2]) + fabs(c.minus[2])) * lift[2];
  double bound = (10 + 96 * EX_EPSILON) * EX_EPSILON * size;
  return fast || det > bound || -det > bound ? det : circle_adapt(&c, v, size);
}

/* Pairs of the four corners a, b, c, d, in upstream's orientation. */
enum { SP_AB, SP_BC, SP_CD, SP_DA, SP_AC, SP_BD, SP_PAIRS };

static const int sphere_pairs[SP_PAIRS][2] = {{0, 1}, {1, 2}, {2, 3},
                                              {3, 0}, {0, 2}, {1, 3}};

static double sphere_minor(int corner, const double *z, const double *m) {
  switch (corner) {
  case 0:
    return z[1] * m[SP_CD] - z[2] * m[SP_BD] + z[3] * m[SP_BC];
  case 1:
    return z[2] * m[SP_DA] + z[3] * m[SP_AC] + z[0] * m[SP_CD];
  case 2:
    return z[3] * m[SP_AB] + z[0] * m[SP_BD] + z[1] * m[SP_DA];
  }
  return z[0] * m[SP_BC] - z[1] * m[SP_AC] + z[2] * m[SP_AB];
}

static Expansion sphere_scaled(const Expansion *m, int a, int b, int c, double az,
                               double bz, double cz) {
  return ex_sum3(ex_scale(m[a], az), ex_scale(m[b], bz), ex_scale(m[c], cz));
}

static Expansion sphere_lift(Expansion e, const double *p) {
  return ex_sum3(ex_twice(e, p[0], p[0]), ex_twice(e, p[1], p[1]),
                 ex_twice(e, p[2], p[2]));
}

static Expansion sphere_difference(Expansion a, Expansion b, Expansion c, Expansion d,
                                   const double *p) {
  return sphere_lift(ex_sum(ex_sum(a, b), ex_negate(ex_sum(c, d))), p);
}

static double sphere_full(const double *v) {
  static const int pairs[10][2] = {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0},
                                   {0, 2}, {1, 3}, {2, 4}, {3, 0}, {4, 1}};

  enum { AB, BC, CD, DE, EA, AC, BD, CE, DA, EB };

  Expansion m[10];
  double z[5];
  for (int i = 0; i < 5; i++) {
    z[i] = v[3 * i + 2];
  }
  ex_begin();
  for (int i = 0; i < 10; i++) {
    const double *p = v + 3 * pairs[i][0], *q = v + 3 * pairs[i][1];
    m[i] = ex_cross(p[0], p[1], q[0], q[1]);
  }
  Expansion abc = sphere_scaled(m, AB, BC, AC, z[2], z[0], -z[1]);
  Expansion bcd = sphere_scaled(m, BC, CD, BD, z[3], z[1], -z[2]);
  Expansion cde = sphere_scaled(m, CD, DE, CE, z[4], z[2], -z[3]);
  Expansion dea = sphere_scaled(m, DE, EA, DA, z[0], z[3], -z[4]);
  Expansion eab = sphere_scaled(m, EA, AB, EB, z[1], z[4], -z[0]);
  Expansion abd = sphere_scaled(m, AB, BD, DA, z[3], z[0], z[1]);
  Expansion bce = sphere_scaled(m, BC, CE, EB, z[4], z[1], z[2]);
  Expansion cda = sphere_scaled(m, CD, DA, AC, z[0], z[2], z[3]);
  Expansion deb = sphere_scaled(m, DE, EB, BD, z[1], z[3], z[4]);
  Expansion eac = sphere_scaled(m, EA, AC, CE, z[2], z[4], z[0]);
  Expansion a = sphere_difference(cde, bce, deb, bcd, v);
  Expansion b = sphere_difference(dea, cda, eac, cde, v + 3);
  Expansion c = sphere_difference(eab, deb, abd, dea, v + 6);
  Expansion d = sphere_difference(abc, eac, bce, eab, v + 9);
  Expansion e = sphere_difference(bcd, abd, cda, abc, v + 12);
  return ex_last(ex_sum3(a, b, ex_sum3(c, d, e)));
}

static double sphere_adapt(const double *v, double size) {
  double e = EX_EPSILON, p[4][3], tail[4][3], z[4], zt[4], top[SP_PAIRS],
         shift[SP_PAIRS];
  Expansion m[SP_PAIRS];
  int any = 0;
  ex_begin();
  for (int i = 0; i < 4; i++) {
    for (int k = 0; k < 3; k++) {
      p[i][k] = v[3 * i + k] - v[12 + k];
      tail[i][k] = ex_diff_tail(v[3 * i + k], v[12 + k], p[i][k]);
      any |= tail[i][k] != 0;
    }
    z[i] = p[i][2];
    zt[i] = tail[i][2];
  }
  for (int i = 0; i < SP_PAIRS; i++) {
    const double *a = p[sphere_pairs[i][0]], *b = p[sphere_pairs[i][1]];
    const double *at = tail[sphere_pairs[i][0]], *bt = tail[sphere_pairs[i][1]];
    m[i] = ex_cross(a[0], a[1], b[0], b[1]);
    top[i] = m[i].v[3];
    shift[i] = (a[0] * bt[1] + b[1] * at[0]) - (a[1] * bt[0] + b[0] * at[1]);
  }
  Expansion part[4];
  part[0] = sphere_lift(sphere_scaled(m, SP_BC, SP_CD, SP_BD, z[3], z[1], -z[2]), p[0]);
  part[1] = sphere_lift(sphere_scaled(m, SP_CD, SP_DA, SP_AC, z[0], z[2], z[3]), p[1]);
  part[2] = sphere_lift(sphere_scaled(m, SP_DA, SP_AB, SP_BD, z[1], z[3], z[0]), p[2]);
  part[3] = sphere_lift(sphere_scaled(m, SP_AB, SP_BC, SP_AC, z[2], z[0], -z[1]), p[3]);
  Expansion sum =
      ex_sum(ex_sum(ex_negate(part[0]), part[1]), ex_sum(ex_negate(part[2]), part[3]));
  double det = ex_estimate(sum);
  if (fabs(det) >= (5 + 72 * e) * e * size || !any) {
    return det;
  }
  double bound = (71 + 1408 * e) * e * e * size + EX_RESULT * fabs(det);
  double lift[4], change[4];
  for (int i = 0; i < 4; i++) {
    lift[i] = (p[i][0] * p[i][0] + p[i][1] * p[i][1] + p[i][2] * p[i][2]) *
              (sphere_minor(i, z, shift) + sphere_minor(i, zt, top));
    change[i] = (p[i][0] * tail[i][0] + p[i][1] * tail[i][1] + p[i][2] * tail[i][2]) *
                sphere_minor(i, z, top);
  }
  det += ((lift[1] + lift[3]) - (lift[0] + lift[2])) +
         2 * ((change[1] + change[3]) - (change[0] + change[2]));
  return fabs(det) >= bound ? det : sphere_full(v);
}

static double sphere_exact(const double *v, int fast) {
  double p[4][3], z[4], lift[4], m[SP_PAIRS], sizes[SP_PAIRS];
  for (int i = 0; i < 4; i++) {
    for (int k = 0; k < 3; k++) {
      p[i][k] = v[3 * i + k] - v[12 + k];
    }
    z[i] = p[i][2];
    lift[i] = p[i][0] * p[i][0] + p[i][1] * p[i][1] + p[i][2] * p[i][2];
  }
  for (int i = 0; i < SP_PAIRS; i++) {
    const double *a = p[sphere_pairs[i][0]], *b = p[sphere_pairs[i][1]];
    double s = a[0] * b[1], t = b[0] * a[1];
    m[i] = s - t;
    sizes[i] = fabs(s) + fabs(t);
  }
  double det = (lift[2] * sphere_minor(2, z, m) - lift[3] * sphere_minor(3, z, m)) +
               (lift[0] * sphere_minor(0, z, m) - lift[1] * sphere_minor(1, z, m));
  if (fast) {
    return det;
  }
  for (int i = 0; i < 4; i++) {
    z[i] = fabs(z[i]);
  }
  double *s = sizes;
  double size = (s[SP_CD] * z[1] + s[SP_BD] * z[2] + s[SP_BC] * z[3]) * lift[0] +
                (s[SP_DA] * z[2] + s[SP_AC] * z[3] + s[SP_CD] * z[0]) * lift[1] +
                (s[SP_AB] * z[3] + s[SP_BD] * z[0] + s[SP_DA] * z[1]) * lift[2] +
                (s[SP_BC] * z[0] + s[SP_AC] * z[1] + s[SP_AB] * z[2]) * lift[3];
  double bound = (16 + 224 * EX_EPSILON) * EX_EPSILON * size;
  return det > bound || -det > bound ? det : -sphere_adapt(v, size);
}

enum { EXACT_LINE, EXACT_PLANE, EXACT_CIRCLE, EXACT_SPHERE };

static zx_value exact_method(zx_value binding, zx_value args) {
  int op = zxv_as_number(binding), fast = op & 1;
  double v[15];
  for (int i = 0; i < 15; i++) {
    v[i] = u_at_number(args, i);
  }
  switch (op >> 1) {
  case EXACT_LINE:
    return zxv_number(fast ? (v[0] - v[4]) * (v[3] - v[5]) -
                                 (v[1] - v[5]) * (v[2] - v[4])
                           : orient_exact(v[0], v[1], v[2], v[3], v[4], v[5]));
  case EXACT_PLANE:
    return zxv_number(orient3_exact(v, fast));
  case EXACT_CIRCLE:
    return zxv_number(circle_exact(v, fast));
  }
  return zxv_number(sphere_exact(v, fast));
}

static zx_value exact_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  static const char *const names[] = {"orient2d",     "orient2dfast", "orient3d",
                                      "orient3dfast", "incircle",     "incirclefast",
                                      "insphere",     "inspherefast"};
  for (int i = 0; i < 8; i++) {
    u_set(self, names[i], zxv_bind(exact_method, zxv_number(i)));
  }
  return gdx_identify(self, EXACT_NAME);
}
#endif
