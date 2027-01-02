#ifndef GDX_FRUSTUM_H
#define GDX_FRUSTUM_H

/* Corner order and inward plane winding follow libGDX 1.14.2 Frustum.java
 * (Apache-2.0). Clients may keep references to all fourteen objects. */
static void frustum_update(zx_value self, zx_value matrix) {
  zx_value points = u_get(self, "planePoints"), planes = u_get(self, "planes");
  zx_value values = u_get(matrix, "val");
  for (int i = 0; i < 8; ++i) {
    zx_value p = u_at(points, i);
    int corner = i & 3;
    v3_store(p, zx_vec3(corner == 1 || corner == 2 ? 1 : -1, corner >= 2 ? 1 : -1,
                        i >= 4 ? 1 : -1));
    gdx_transform3(p, values, GDX_PRJ);
  }
  static const int order[] = {1, 0, 2, 4, 5, 7, 0, 4, 3, 5, 1, 6, 2, 3, 6, 4, 0, 1};
  for (int i = 0; i < 6; ++i) {
    zxv_method3(u_at(planes, i), "set", u_at(points, order[3 * i]),
                u_at(points, order[3 * i + 1]), u_at(points, order[3 * i + 2]));
  }
}

enum { FR_UPDATE, FR_POINT, FR_SPHERE, FR_SIDES, FR_BOUNDS };

static zx_value frustum_bounds(zx_value planes, zx_value args) {
  zx_value first = u_at(args, 0);
  ZxMathVec3 corners[8];
  if (zxv_length(args) == 1) {
    for (int i = 0; i < 8; ++i) {
      corners[i] = box_vertex(first, i);
    }
  } else {
    ZxMathVec3 c = v3_args(args);
    /* The vector overload takes full dimensions, the scalar one half extents. */
    ZxMathVec3 h = zxv_length(args) == 2 ? zx_vec3_scale(v3_coords(u_at(args, 1)), .5)
                                         : vector_static_args(args, 3, 3);
    ZxMathVec3 lo = zx_vec3_sub(c, h), hi = zx_vec3_add(c, h);
    for (int j = 0; j < 8; ++j) {
      corners[j] =
          zx_vec3(j & 4 ? (float)hi.x : (float)lo.x, j & 2 ? (float)hi.y : (float)lo.y,
                  j & 1 ? (float)hi.z : (float)lo.z);
    }
  }
  for (int i = 0; i < 6; ++i) {
    zx_value plane = u_at(planes, i);
    ZxMathVec3 normal = v3_coords(u_get(plane, "normal"));
    float d = u_num(plane, "d");
    int outside = 1;
    for (int j = 0; j < 8; ++j) {
      if (!(vector_float_dot(normal, corners[j]) + d < 0)) {
        outside = 0;
        break;
      }
    }
    if (outside) {
      return zxv_boolean(0);
    }
  }
  return zxv_boolean(1);
}

static zx_value frustum_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), planes = u_get(self, "planes");
  int op = u_int(binding, 1);
  if (op == FR_UPDATE) {
    frustum_update(self, u_at(args, 0));
    return zxv_undefined();
  }
  if (op == FR_BOUNDS) {
    return frustum_bounds(planes, args);
  }
  ZxMathVec3 p = v3_args(args);
  float radius = u_at_number(args, zxv_length(args) - 1);
  for (int i = op == FR_SIDES ? 2 : 0; i < 6; ++i) {
    zx_value plane = u_at(planes, i);
    float dot = vector_float_dot(v3_coords(u_get(plane, "normal")), p);
    float d = u_num(plane, "d");
    if (op == FR_POINT ? dot + d < 0 : dot < -radius - d) {
      return zxv_boolean(0);
    }
  }
  return zxv_boolean(1);
}

static zx_value frustum_new(zx_value context, zx_value args) {
  (void)context;
  (void)args;
  zx_value self = zxv_object(), planes = zxv_array(), points = zxv_array();
  for (int i = 0; i < 6; ++i) {
    u_push(planes, plane_new(zxv_undefined(), zxv_array()));
  }
  for (int i = 0; i < 8; ++i) {
    u_push(points, v3_new_value(zx_vec3(0, 0, 0)));
  }
  u_set(self, "planes", planes);
  u_set(self, "planePoints", points);

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"update", "pointInFrustum", "sphereInFrustum",
                                        "sphereInFrustumWithoutNearFar",
                                        "boundsInFrustum"};
    for (int i = 0; i <= FR_BOUNDS; ++i) {
      gdx_share(methods, names[i], frustum_method, i, 0);
    }
    gdx_identify(methods, "com.badlogic.gdx.math.Frustum");
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
