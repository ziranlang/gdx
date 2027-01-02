#ifndef GDX_CAMERA_H
#define GDX_CAMERA_H

/* The camera's vectors, matrices and frustum keep their identity across updates. */
static void camera_update(zx_value self, int ortho, int update_frustum) {
  zx_value position = u_get(self, "position"), direction = u_get(self, "direction"),
           up = u_get(self, "up");
  zx_value projection = u_get(self, "projection"), view = u_get(self, "view"),
           combined = u_get(self, "combined");
  float w = u_num(self, "viewportWidth"), h = u_num(self, "viewportHeight"),
        near = u_num(self, "near"), far = u_num(self, "far");
  if (ortho) {
    float zoom = u_num(self, "zoom"), x = zoom * w / 2, y = zoom * h / 2;
    gdx_invoke(projection, "setToOrtho",
               zxv_list(zxv_number(-x), zxv_number(x), zxv_number(-y), zxv_number(y),
                        zxv_number(near), zxv_number(far)));
    zxv_method2(view, "setToLookAt", direction, up);
    zxv_method3(view, "translate", zxv_number(-u_num(position, "x")),
                zxv_number(-u_num(position, "y")), zxv_number(-u_num(position, "z")));
  } else {
    gdx_invoke(projection, "setToProjection",
               zxv_list(zxv_number(fabs(near)), zxv_number(fabs(far)),
                        u_get(self, "fieldOfView"), zxv_number(w / h)));
    zx_value target = zxv_method1(zxv_method0(position, "cpy"), "add", direction);
    zxv_method3(view, "setToLookAt", position, target, up);
  }
  zxv_method1(combined, "set", projection);
  zxv_method1(combined, "mul", view);
  if (update_frustum) {
    zx_value inverse = u_get(self, "invProjectionView");
    zxv_method1(inverse, "set", combined);
    zxv_method1(zxv_import("./math.c", "Matrix4"), "inv", u_get(inverse, "val"));
    frustum_update(u_get(self, "frustum"), inverse);
  }
}

static void camera_normalize(zx_value direction, zx_value up) {
  zx_value right = zxv_method1(zxv_method0(direction, "cpy"), "crs", up);
  zxv_method1(up, "set", right);
  zxv_method1(up, "crs", direction);
  zxv_method0(up, "nor");
}

static void camera_rotate(zx_value direction, zx_value up, zx_value args) {
  zx_value a = u_at(args, 0);
  if (zxv_length(args) == 1) {
    if (zxv_is_number(a)) {
      zxv_method2(direction, "rotate", direction, a);
      zxv_method2(up, "rotate", direction, a);
    } else if (!u_is_undefined(u_get(a, "val"))) {
      zxv_method1(direction, "rot", a);
      zxv_method1(up, "rot", a);
    } else {
      zxv_method1(a, "transform", direction);
      zxv_method1(a, "transform", up);
    }
  } else {
    gdx_invoke(direction, "rotate", args);
    gdx_invoke(up, "rotate", args);
  }
}

static float camera_dimension(const char *method) {
  zx_value graphics = u_get(zxv_import("./services.c", "services"), "graphics");
  return zxv_as_number(
      zxv_call_receiver(u_get(graphics, method), graphics, zxv_array()));
}

/* The graphics service uses a top-left input origin, the projection a bottom-left one.
 */
static zx_value camera_screen(zx_value camera, zx_value args, int project, int pick) {
  int i = pick ? 2 : 1, full = zxv_length(args) == i;
  float vx = full ? 0 : u_at_number(args, i), vy = full ? 0 : u_at_number(args, i + 1);
  float w = full ? camera_dimension("getWidth") : u_at_number(args, i + 2);
  float h = full ? camera_dimension("getHeight") : u_at_number(args, i + 3);
  zx_value point = u_at(args, 0);
  if (project) {
    zxv_method1(point, "prj", u_get(camera, "combined"));
    float x = u_num(point, "x"), y = u_num(point, "y"), z = u_num(point, "z");
    return v3_store(point,
                    zx_vec3(w * (x + 1) / 2 + vx, h * (y + 1) / 2 + vy, (z + 1) / 2));
  }
  float x = (pick ? (float)u_at_number(args, 0) : (float)u_num(point, "x")) - vx;
  float y = camera_dimension("getHeight") -
            (pick ? (float)u_at_number(args, 1) : (float)u_num(point, "y")) - vy;
  x = 2 * x / w - 1;
  y = 2 * y / h - 1;
  zx_value inverse = u_get(camera, "invProjectionView");
  if (!pick) {
    v3_store(point, zx_vec3(x, y, 2 * (float)u_num(point, "z") - 1));
    return zxv_method1(point, "prj", inverse);
  }
  zx_value ray = u_get(camera, "_ray");
  if (u_is_undefined(ray)) {
    ray = collision_new(zxv_number(GDX_RAY), zxv_array());
    u_set(camera, "_ray", ray);
  }
  zx_value origin = u_get(ray, "origin"), direction = u_get(ray, "direction");
  zxv_method1(v3_store(origin, zx_vec3(x, y, -1)), "prj", inverse);
  zxv_method1(v3_store(direction, zx_vec3(x, y, 1)), "prj", inverse);
  zxv_method1(direction, "sub", origin);
  zxv_method0(direction, "nor");
  return ray;
}

static zx_value camera_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0), b = u_at(args, 1),
           c = u_at(args, 2);
  zx_value position = u_get(self, "position"), direction = u_get(self, "direction"),
           up = u_get(self, "up");
  int ortho = u_int(binding, 2);
  switch (u_int(binding, 1)) {
  case 0:
    camera_update(self, ortho, !zxv_length(args) || zxv_truth(a));
    break;
  case 1: {
    zx_value target = v3_new_value(v3_args(args));
    zxv_method1(target, "sub", position);
    zxv_method0(target, "nor");
    if (!zxv_truth(zxv_method0(target, "isZero"))) {
      float dot = zxv_as_number(zxv_method1(target, "dot", up));
      if (fabs(dot - 1) < 1e-9 || fabs(dot + 1) < 1e-9) {
        zxv_method1(up, "set", direction);
        if (dot > 0) {
          zxv_method1(up, "scl", zxv_number(-1));
        }
      }
      zxv_method1(direction, "set", target);
      camera_normalize(direction, up);
    }
    break;
  }
  case 2:
    camera_normalize(direction, up);
    break;
  case 3:
    camera_rotate(direction, up, args);
    break;
  case 4: {
    zx_value offset = zxv_method1(zxv_method0(a, "cpy"), "sub", position);
    zxv_method1(position, "add", offset);
    camera_rotate(direction, up, zxv_list(b, c));
    zxv_method2(offset, "rotate", b, c);
    zxv_method1(position, "sub", offset);
    break;
  }
  case 5:
    zxv_method1(position, "mul", a);
    camera_rotate(direction, up, args);
    break;
  case 6: {
    if (zxv_is_number(a)) {
      zxv_method3(position, "add", a, b, zxv_length(args) == 2 ? zxv_number(0) : c);
    } else if (u_is_undefined(u_get(a, "z"))) {
      zxv_method3(position, "add", u_get(a, "x"), u_get(a, "y"), zxv_number(0));
    } else {
      zxv_method1(position, "add", a);
    }
    break;
  }
  case 7:
    return camera_screen(self, args, 1, 0);
  case 8:
    return camera_screen(self, args, 0, 0);
  case 9:
    return camera_screen(self, args, 0, 1);
  case 10: {
    int down = zxv_truth(a);
    v3_store(up, zx_vec3(0, down ? -1 : 1, 0));
    v3_store(direction, zx_vec3(0, 0, down ? 1 : -1));
    int full = zxv_length(args) == 1;
    float zoom = u_num(self, "zoom"),
          w = full ? camera_dimension("getWidth") : u_at_number(args, 1),
          h = full ? camera_dimension("getHeight") : u_at_number(args, 2);
    v3_store(position, zx_vec3(zoom * w / 2, zoom * h / 2, 0));
    u_number(self, "viewportWidth", w);
    u_number(self, "viewportHeight", h);
    camera_update(self, 1, 1);
    break;
  }
  }
  return zxv_undefined();
}

static zx_value camera_new(zx_value context, zx_value args) {
  int ortho = !u_is_null(context) && zxv_truth(context), n = zxv_length(args);
  zx_value matrix = zxv_import("./math.c", "Matrix4");
  zx_value self =
      zxv_record("position", v3_new_value(zx_vec3(0, 0, 0)), "direction",
                 v3_new_value(zx_vec3(0, 0, -1)), "up", v3_new_value(zx_vec3(0, 1, 0)),
                 "frustum", frustum_new(zxv_null(), zxv_array()));
  static const char *const mats[] = {"projection", "view", "combined",
                                     "invProjectionView"};
  for (int i = 0; i < u_count(mats); i++) {
    u_set(self, mats[i], zxv_call0(matrix));
  }
  u_number(self, "near", ortho ? 0 : 1);
  u_number(self, "far", 100);
  u_number(self, "viewportWidth", n ? (float)u_at_number(args, !ortho) : 0);
  u_number(self, "viewportHeight", n ? (float)u_at_number(args, ortho ? 1 : 2) : 0);
  if (ortho) {
    u_number(self, "zoom", 1);
  } else {
    u_number(self, "fieldOfView", n ? (float)u_at_number(args, 0) : 67);
  }

  zx_value shared;
  if (gdx_class(self, "camera", ortho, &shared)) {
    static const char *const methods[] = {"update",     "lookAt",       "normalizeUp",
                                          "rotate",     "rotateAround", "transform",
                                          "translate",  "project",      "unproject",
                                          "getPickRay", "setToOrtho"};
    for (int i = 0; i < u_count(methods) - !ortho; i++) {
      gdx_share(shared, methods[i], camera_method, i, ortho);
    }
    gdx_implement(shared, "com.badlogic.gdx.graphics.Camera");
    gdx_identify(shared, ortho ? "com.badlogic.gdx.graphics.OrthographicCamera"
                               : "com.badlogic.gdx.graphics.PerspectiveCamera");
  }

  if (n) {
    camera_update(self, ortho, 1);
  }

  if (u_is_null(context)) {
    /* A camera of the app: assign update(). */
    u_set(self, "fieldOfView", zxv_undefined());
    u_set(self, "update", zxv_undefined());
    return gdx_identify(self, "com.badlogic.gdx.graphics.Camera");
  }
  return self;
}
#endif
