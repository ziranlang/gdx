#ifndef GDX_SHADOW_LIGHT_H
#define GDX_SHADOW_LIGHT_H

/* DirectionalShadowLight from libGDX 1.14.2 (Apache-2.0): a light that sees the scene
 * through its own camera and keeps the depths it sees in a frame buffer. */
#define ENVIRONMENT "com.badlogic.gdx.graphics.g3d.environment."

enum {
  SHADOW_UPDATE,
  SHADOW_BEGIN,
  SHADOW_END,
  SHADOW_BUFFER,
  SHADOW_CAMERA,
  SHADOW_MATRIX,
  SHADOW_MAP,
  SHADOW_DISPOSE
};

/* Moves the camera with the viewer, or to a center. The direction is not needed. */
static void shadow_update(zx_value self, zx_value args) {
  zx_value camera = u_get(self, "_camera"), center = u_at(args, 0),
           direction = u_get(self, "direction");
  if (gdx_count(args) == 1) {
    zx_value moved = zxv_method0(u_get(center, "direction"), "cpy");
    center = zxv_method1(moved, "scl", u_get(self, "_halfHeight"));
  }
  zx_value position = zxv_method1(u_get(camera, "position"), "set", direction);
  zxv_method1(position, "scl", zxv_number(-u_num(self, "_halfDepth")));
  zxv_method1(position, "add", center);
  zxv_method0(zxv_method1(u_get(camera, "direction"), "set", direction), "nor");
  zxv_method0(camera, "normalizeUp");
  zxv_method0(camera, "update");
}

static void shadow_begin(zx_value buffer) {
  zx_value gl = u_get(services, "gl"), one = zxv_number(1);
  double w = zxv_as_number(zxv_method0(buffer, "getWidth")),
         h = zxv_as_number(zxv_method0(buffer, "getHeight"));
  zxv_method0(buffer, "begin");
  gdx_invoke(gl, "glViewport",
             zxv_list(zxv_number(0), zxv_number(0), zxv_number(w), zxv_number(h)));
  gdx_invoke(gl, "glClearColor", zxv_list(one, one, one, one));
  zxv_method1(gl, "glClear", zxv_number(16384 | 256));
  zxv_method1(gl, "glEnable", zxv_number(3089));
  gdx_invoke(gl, "glScissor", zxv_list(one, one, zxv_number(w - 2), zxv_number(h - 2)));
}

static zx_value shadow_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), buffer = u_get(self, "_buffer");
  int op = u_int(binding, 1);
  if (op == SHADOW_BUFFER || op == SHADOW_CAMERA) {
    return u_get(self, op == SHADOW_BUFFER ? "_buffer" : "_camera");
  }
  if (op == SHADOW_MATRIX) {
    return u_get(u_get(self, "_camera"), "combined");
  }
  if (op == SHADOW_UPDATE || (op == SHADOW_BEGIN && gdx_count(args))) {
    shadow_update(self, args);
  }
  if (op == SHADOW_DISPOSE) {
    if (!u_is_null(buffer)) {
      zxv_method0(buffer, "dispose");
    }
    u_set(self, "_buffer", zxv_null());
    return zxv_undefined();
  }
  if (op == SHADOW_END) {
    zxv_method1(u_get(services, "gl"), "glDisable", zxv_number(3089));
  }
  if (op != SHADOW_UPDATE && u_is_null(buffer)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  if (op == SHADOW_BEGIN) {
    shadow_begin(buffer);
  } else if (op == SHADOW_END) {
    zxv_method0(buffer, "end");
  } else if (op == SHADOW_MAP) {
    zx_value map = u_get(self, "_map");
    u_set(map, "texture", zxv_method0(buffer, "getColorBufferTexture"));
    return map;
  }
  return zxv_undefined();
}

static zx_value shadow_new(zx_value context, zx_value args) {
  zx_value self = zxv_call0(zxv_import("./vector3.c", "DirectionalLight")),
           format = u_get(zxv_import("./contracts.c", "Format"), "RGBA8888"),
           buffer =
               zxv_invoke_values(frame_type, zxv_list(format, u_at(args, 0),
                                                      u_at(args, 1), zxv_boolean(1))),
           camera = zxv_call2(zxv_import("./vector3.c", "OrthographicCamera"),
                              u_at(args, 2), u_at(args, 3)),
           map = zxv_call0(zxv_import("./records.c", "TextureDescriptor")),
           nearest = u_get(zxv_import("./contracts.c", "TextureFilter"), "Nearest"),
           clamp = u_get(zxv_import("./contracts.c", "TextureWrap"), "ClampToEdge");
  float near = u_at_number(args, 4), far = u_at_number(args, 5);
  u_set(camera, "near", u_at(args, 4));
  u_set(camera, "far", u_at(args, 5));
  u_set(map, "minFilter", nearest);
  u_set(map, "magFilter", nearest);
  u_set(map, "uWrap", clamp);
  u_set(map, "vWrap", clamp);
  u_set(self, "_buffer", buffer);
  u_set(self, "_camera", camera);
  u_set(self, "_map", map);
  u_number(self, "_halfHeight", (float)((float)u_at_number(args, 3) * 0.5f));
  u_number(self, "_halfDepth", (float)(near + 0.5f * (far - near)));

  zx_value methods;
  if (gdx_class(self, "shadow", 0, &methods)) {
    static const char *const names[] = {
        "update",           "begin",       "end",    "getFrameBuffer", "getCamera",
        "getProjViewTrans", "getDepthMap", "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], shadow_method, i, 0);
    }
    gdx_implement(methods, ENVIRONMENT "ShadowMap");
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, ENVIRONMENT "DirectionalShadowLight");
  }

  return self;
}
#endif
