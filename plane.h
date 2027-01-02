#ifndef GDX_PLANE_H
#define GDX_PLANE_H

enum { PL_SET, PL_DISTANCE, PL_TEST, PL_FRONT, PL_NORMAL, PL_D, PL_TEXT };

static zx_value plane_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           normal = u_get(self, "normal");
  int op = u_int(binding, 1);
  if (op == PL_NORMAL) {
    return normal;
  }
  if (op == PL_TEXT) {
    return zxv_concat(v3_text(normal),
                      zxv_concat(zxv_string(", "), gdx_float_text(u_num(self, "d"))));
  }
  if (op == PL_D) {
    return u_get(self, "d");
  }
  if (op == PL_SET) {
    int n = zxv_length(args);
    float d;
    if (n == 1) {
      v3_store(normal, v3_coords(u_get(first, "normal")));
      d = u_num(first, "d");
    } else if (n == 2) {
      /* set(point, normal) keeps the magnitude. The constructor takes
       * (normal, point) and normalizes before computing the distance. */
      v3_store(normal, v3_coords(u_at(args, 1)));
      d = -vector_float_dot(v3_coords(first), v3_coords(normal));
    } else if (n == 3) {
      zx_value second = u_at(args, 1), third = u_at(args, 2);
      v3_store(normal, v3_coords(first));
      zxv_method1(normal, "sub", second);
      ZxMathVec3 v = zx_vec3_sub(v3_coords(second), v3_coords(third));
      zxv_method3(normal, "crs", zxv_number(v.x), zxv_number(v.y), zxv_number(v.z));
      zxv_method0(normal, "nor");
      d = -vector_float_dot(v3_coords(first), v3_coords(normal));
    } else if (n == 4) {
      v3_store(normal, vector_static_args(args, 3, 0));
      d = u_at_number(args, 3);
    } else {
      v3_store(normal, vector_static_args(args, 3, 3));
      d = -vector_float_dot(vector_static_args(args, 3, 0), v3_coords(normal));
    }
    u_number(self, "d", d);
    return zxv_undefined();
  }
  float dot = vector_float_dot(v3_coords(normal), v3_args(args));
  if (op == PL_FRONT) {
    return zxv_boolean(dot <= 0);
  }
  float distance = dot + (float)u_num(self, "d");
  if (op == PL_DISTANCE) {
    return zxv_number(distance);
  }
  zx_value side = zxv_import("./math.c", "PlaneSide");
  return u_get(side, distance == 0 ? "OnPlane" : distance < 0 ? "Back" : "Front");
}

static zx_value plane_new(zx_value context, zx_value args) {
  zx_value self = zxv_object(), normal = v3_new_value(zx_vec3(0, 0, 0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"set",           "distance",  "testPoint",
                                        "isFrontFacing", "getNormal", "getD",
                                        "toString"};
    u_set(methods, "[[java:com.badlogic.gdx.math.Plane]]", zxv_boolean(1));
    gdx_share_number(methods, "d", 0);
    for (int i = 0; i <= PL_TEXT; ++i) {
      gdx_share(methods, names[i], plane_method, i, 0);
    }
    gdx_identify(methods, "com.badlogic.gdx.math.Plane");
  }
  zxv_set_prototype(self, methods);

  u_set(self, "normal", normal);
  zxv_set(self, zxv_string("d"), gdx_field_number(zxv_number(0), 0));

  if (zxv_length(args) == 2) {
    zx_value second = u_at(args, 1);
    v3_store(normal, v3_coords(u_at(args, 0)));
    zxv_method0(normal, "nor");
    u_number(self, "d",
             zxv_is_number(second)
                 ? u_at_number(args, 1)
                 : -vector_float_dot(v3_coords(normal), v3_coords(second)));
  } else if (zxv_length(args) == 3) {
    gdx_invoke(self, "set", args);
  }
  return self;
}
#endif
