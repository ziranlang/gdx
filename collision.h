#ifndef GDX_COLLISION_H
#define GDX_COLLISION_H

/* The collision objects own their vectors. Mutate existing vectors so references
 * obtained through the public final fields stay live across set() and clr(). */
enum { GDX_SPHERE = 1, GDX_SEGMENT, GDX_RAY };

static zx_value collision_new(zx_value context, zx_value args);

static zx_value collision_compare(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), other = u_at(args, 0);
  int hash = u_int(binding, 1), kind = u_int(binding, 2);
  const char *first = kind == GDX_RAY       ? "direction"
                      : kind == GDX_SEGMENT ? "a"
                                            : "center";
  const char *second = kind == GDX_RAY ? "origin" : "b";
  if (hash) {
    uint32_t prime = kind == GDX_RAY ? 73u : 71u;
    uint32_t a =
        (uint32_t)gdx_i32(u_value_number(zxv_method0(u_get(self, first), "hashCode")));
    uint32_t b = kind == GDX_SPHERE ? gdx_float_bits(u_num(self, "radius"))
                                    : (uint32_t)gdx_i32(u_value_number(zxv_method0(
                                          u_get(self, second), "hashCode")));
    return zxv_number(gdx_i32((prime + a) * prime + b));
  }
  if (zxv_equal(self, other)) {
    return zxv_boolean(1);
  }
  if (!u_is_object(other) || u_num(other, "__gdxCollision") != kind ||
      !zxv_truth(zxv_method1(u_get(self, first), "equals", u_get(other, first)))) {
    return zxv_boolean(0);
  }
  if (kind == GDX_SPHERE) {
    return zxv_boolean(u_num(self, "radius") == u_num(other, "radius"));
  }
  return zxv_method1(u_get(self, second), "equals", u_get(other, second));
}

enum { SPHERE_OVERLAPS, SPHERE_VOLUME, SPHERE_SURFACE, SEGMENT_LEN, SEGMENT_LEN2 };

static zx_value collision_measure(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), other = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == SEGMENT_LEN || op == SEGMENT_LEN2) {
    zx_value a = u_get(self, "a"), b = u_get(self, "b");
    return op == SEGMENT_LEN ? zxv_method1(a, "dst", b) : zxv_method1(a, "dst2", b);
  }
  float r = u_num(self, "radius");
  if (op == SPHERE_OVERLAPS) {
    float sum = r + (float)u_num(other, "radius");
    float squared = u_value_number(
        zxv_method1(u_get(self, "center"), "dst2", u_get(other, "center")));
    return zxv_boolean(squared < sum * sum);
  }
  float four_pi = 4.0f * (float)M_PI;
  return zxv_number(op == SPHERE_VOLUME ? four_pi / 3.0f * r * r * r : four_pi * r * r);
}

static void collision_pair(zx_value a, zx_value b, zx_value args) {
  if (zxv_is_number(u_at(args, 0))) {
    v3_store(a, vector_static_args(args, 3, 0));
    v3_store(b, vector_static_args(args, 3, 3));
  } else {
    v3_store(a, v3_coords(u_at(args, 0)));
    v3_store(b, v3_coords(u_at(args, 1)));
  }
}

enum { RAY_SET, RAY_COPY, RAY_END, RAY_MUL, RAY_TEXT };

static zx_value ray_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  zx_value origin = u_get(self, "origin"), direction = u_get(self, "direction");
  int op = u_int(binding, 1);
  if (op == RAY_TEXT) {
    zx_value out = zxv_concat(zxv_string("ray ["), v3_text(origin));
    out = zxv_concat(out, zxv_concat(zxv_string(":"), v3_text(direction)));
    return zxv_concat(out, zxv_string("]"));
  }
  if (op == RAY_MUL) {
    zx_value end = v3_new_value(zx_vec3_add(v3_coords(origin), v3_coords(direction)));
    zx_value values = u_get(first, "val");
    gdx_transform3(end, values, GDX_MUL);
    gdx_transform3(origin, values, GDX_MUL);
    v3_store(direction, zx_vec3_sub(v3_coords(end), v3_coords(origin)));
    zxv_method0(direction, "nor");
    return self;
  }
  if (op == RAY_COPY) {
    return collision_new(zxv_number(GDX_RAY), zxv_list(origin, direction));
  }
  if (op == RAY_END) {
    /* The caller can use the origin or direction itself as the output. */
    v3_store(first, v3_coords(direction));
    zxv_method1(first, "scl", u_at(args, 1));
    return zxv_method1(first, "add", origin);
  }
  if (zxv_length(args) == 1) {
    v3_store(origin, v3_coords(u_get(first, "origin")));
    v3_store(direction, v3_coords(u_get(first, "direction")));
  } else {
    collision_pair(origin, direction, args);
  }
  zxv_method0(direction, "nor");
  return self;
}

static zx_value collision_new(zx_value context, zx_value args) {
  int kind = u_value_number(context);
  zx_value self = zxv_object();
  u_number(self, "__gdxCollision", kind);
  u_set(self, "equals", u_bind(collision_compare, self, 0, kind));
  u_set(self, "hashCode", u_bind(collision_compare, self, 1, kind));
  if (kind == GDX_SPHERE) {
    u_set(self, "[[java:com.badlogic.gdx.math.collision.Sphere]]", zxv_boolean(1));
    u_set(self, "center", v3_new_value(v3_coords(u_at(args, 0))));
    gdx_number_field(self, zxv_object(), "radius", 0, u_at(args, 1));
    u_set(self, "overlaps", u_bind(collision_measure, self, SPHERE_OVERLAPS, 0));
    u_set(self, "volume", u_bind(collision_measure, self, SPHERE_VOLUME, 0));
    u_set(self, "surfaceArea", u_bind(collision_measure, self, SPHERE_SURFACE, 0));
  } else if (kind == GDX_SEGMENT) {
    u_set(self, "[[java:com.badlogic.gdx.math.collision.Segment]]", zxv_boolean(1));
    zx_value a = v3_new_value(zx_vec3(0, 0, 0)), b = v3_new_value(zx_vec3(0, 0, 0));
    collision_pair(a, b, args);
    u_set(self, "a", a);
    u_set(self, "b", b);
    u_set(self, "len", u_bind(collision_measure, self, SEGMENT_LEN, 0));
    u_set(self, "len2", u_bind(collision_measure, self, SEGMENT_LEN2, 0));
  } else {
    u_set(self, "[[java:com.badlogic.gdx.math.collision.Ray]]", zxv_boolean(1));
    u_set(self, "origin", v3_new_value(zx_vec3(0, 0, 0)));
    u_set(self, "direction", v3_new_value(zx_vec3(0, 0, 0)));
    u_set(self, "set", u_bind(ray_method, self, RAY_SET, 0));
    u_set(self, "cpy", u_bind(ray_method, self, RAY_COPY, 0));
    u_set(self, "toString", u_bind(ray_method, self, RAY_TEXT, 0));
    u_set(self, "mul", u_bind(ray_method, self, RAY_MUL, 0));
    u_set(self, "getEndPoint", u_bind(ray_method, self, RAY_END, 0));
    if (zxv_length(args)) {
      zxv_call(u_get(self, "set"), args);
    }
  }
  const char *classes[] = {"com.badlogic.gdx.math.collision.Sphere",
                           "com.badlogic.gdx.math.collision.Segment",
                           "com.badlogic.gdx.math.collision.Ray"};
  return gdx_identify(self, classes[kind - GDX_SPHERE]);
}

#endif
