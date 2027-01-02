#ifndef GDX_RENDER_CONTEXT_H
#define GDX_RENDER_CONTEXT_H

/* A texture binder gives each texture a unit and remembers it for reuse. */
#define G3D_UTILS G3D "utils."

enum { BINDER_ROUND, BINDER_RECENT };

enum {
  BINDER_BEGIN,
  BINDER_END,
  BINDER_BIND,
  BINDER_COUNT,
  BINDER_REUSED,
  BINDER_RESET
};

static int binder_round(zx_value self, zx_value texture, int count, int *reused) {
  zx_value held = u_get(self, "_textures");
  int current = u_num(self, "_current");
  for (int i = 0; i < count; i++) {
    int at = (current + i) % count;
    if (zxv_equal(u_at(held, at), texture)) {
      *reused = 1;
      return at;
    }
  }
  if (!count) {
    draw_error("ArithmeticException", zxv_string("/ by zero"));
  }
  current = (current + 1) % count;
  u_number(self, "_current", current);
  return current;
}

static int binder_recent(zx_value self, zx_value texture, int count, int *reused) {
  zx_value held = u_get(self, "_textures"), units = u_get(self, "_units");
  int i = 0;
  for (; i < count; i++) {
    zx_value item = u_at(held, u_int(units, i));
    if (zxv_equal(item, texture)) {
      *reused = 1;
      break;
    }
    if (u_is_null(item)) {
      break;
    }
  }
  if (i >= count) {
    i = count - 1;
  }
  if (i < 0) {
    draw_error("ArrayIndexOutOfBoundsException", zxv_null());
  }
  zx_value unit = u_at(units, i);
  for (; i > 0; i--) {
    zxv_set(units, zxv_number(i), u_at(units, i - 1));
  }
  zxv_set(units, zxv_number(0), unit);
  return zxv_as_number(unit);
}

static zx_value binder_bind(zx_value self, zx_value texture) {
  int method = u_num(self, "_method"), count = u_num(self, "_count"), reused = 0;
  static const char *const keys[] = {"uWrap", "vWrap", "minFilter", "magFilter"};
  zx_value settings[4];
  int described = !u_is_undefined(u_get(draw_need(texture), "magFilter")) &&
                  u_is_undefined(u_get(texture, "glTarget"));
  for (int i = 0; i < 4; i++) {
    settings[i] = described ? u_get(texture, keys[i]) : zxv_null();
  }
  texture = described ? u_get(texture, "texture") : texture;
  if (method != BINDER_ROUND && method != BINDER_RECENT) {
    return zxv_number(-1);
  }
  int at = method == BINDER_ROUND ? binder_round(self, texture, count, &reused)
                                  : binder_recent(self, texture, count, &reused);
  int unit = (int)u_num(self, "_offset") + at;
  if (reused) {
    draw_gl("glActiveTexture", zxv_list(zxv_number(33984 + unit)));
  } else {
    zxv_set(u_get(self, "_textures"), zxv_number(at), texture);
    gdx_invoke(draw_need(texture), "bind", zxv_list(zxv_number(unit)));
  }
  const char *key = reused ? "_reused" : "_bound";
  u_number(self, key, u_num(self, key) + 1);
  gdx_invoke(texture, "unsafeSetWrap", zxv_list(settings[0], settings[1]));
  gdx_invoke(texture, "unsafeSetFilter", zxv_list(settings[2], settings[3]));
  return zxv_number(unit);
}

static void binder_begin(zx_value self) {
  for (int i = 0; i < u_num(self, "_count"); i++) {
    zxv_set(u_get(self, "_textures"), zxv_number(i), zxv_null());
    zxv_set(u_get(self, "_units"), zxv_number(i), zxv_number(i));
  }
}

static zx_value binder_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  switch (u_int(binding, 1)) {
  case BINDER_BEGIN:
    binder_begin(self);
    break;
  case BINDER_END:
    draw_gl("glActiveTexture", zxv_list(zxv_number(33984)));
    break;
  case BINDER_BIND:
    return binder_bind(self, u_at(args, 0));
  case BINDER_COUNT:
    return u_get(self, "_bound");
  case BINDER_REUSED:
    return u_get(self, "_reused");
  case BINDER_RESET:
    u_number(self, "_bound", 0);
    u_number(self, "_reused", 0);
    break;
  }
  return zxv_undefined();
}

static zx_value binder_new(zx_value context, zx_value args) {
  int given = gdx_count(args), offset = given > 1 ? u_int(args, 1) : 0;
  zx_value limits = zxv_method1(zxv_import("./buffers.c", "BufferUtils"),
                                "newIntBuffer", zxv_number(16));
  draw_gl("glGetIntegerv", zxv_list(zxv_number(34930), limits));
  int most = zxv_as_number(zxv_method1(limits, "get", zxv_number(0)));
  most = most > 32 ? 32 : most;
  int count = given > 2 ? u_int(args, 2) : -1;
  if (count < 0) {
    count = most - offset;
  }
  if (offset < 0 || count < 0 || offset + count > most) {
    draw_fail("Illegal arguments");
  }
  zx_value self = zxv_record("_method", u_at(args, 0), "_textures", zxv_array(),
                             "_units", zxv_array());
  u_number(self, "_offset", offset);
  u_number(self, "_count", count);
  u_number(self, "_current", 0);
  u_number(self, "_bound", 0);
  u_number(self, "_reused", 0);
  for (int i = 0; i < count; i++) {
    u_push(u_get(self, "_textures"), zxv_null());
    u_push(u_get(self, "_units"), zxv_number(0));
  }

  zx_value methods;
  if (gdx_class(self, "binder", 0, &methods)) {
    static const char *const names[] = {"begin",        "end",           "bind",
                                        "getBindCount", "getReuseCount", "resetCounts"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], binder_method, i, 0);
    }
    gdx_implement(methods, G3D_UTILS "TextureBinder");
    gdx_identify(methods, G3D_UTILS "DefaultTextureBinder");
  }

  return self;
}

/* A render context skips driver calls that would not change the state. */
enum {
  CONTEXT_BEGIN,
  CONTEXT_END,
  CONTEXT_MASK,
  CONTEXT_DEPTH,
  CONTEXT_BLEND,
  CONTEXT_CULL
};

static void context_switch(int capability, int on) {
  draw_gl(on ? "glEnable" : "glDisable", zxv_list(zxv_number(capability)));
}

static void context_begin(zx_value self) {
  context_switch(2929, 0);
  draw_gl("glDepthMask", zxv_list(zxv_boolean(1)));
  context_switch(3042, 0);
  context_switch(2884, 0);
  u_number(self, "_depth", 0);
  u_set(self, "_mask", zxv_boolean(1));
  u_set(self, "_blending", zxv_boolean(0));
  u_number(self, "_cull", 0);
  u_set(self, "_factors",
        zxv_list(zxv_number(0), zxv_number(0), zxv_number(0), zxv_number(0)));
  gdx_invoke(draw_need(u_get(self, "textureBinder")), "begin", zxv_array());
}

static void context_end(zx_value self) {
  if (u_num(self, "_depth") != 0) {
    context_switch(2929, 0);
  }
  if (!zxv_truth(u_get(self, "_mask"))) {
    draw_gl("glDepthMask", zxv_list(zxv_boolean(1)));
  }
  if (zxv_truth(u_get(self, "_blending"))) {
    context_switch(3042, 0);
  }
  if (u_num(self, "_cull") > 0) {
    context_switch(2884, 0);
  }
  gdx_invoke(draw_need(u_get(self, "textureBinder")), "end", zxv_array());
}

static void context_depth(zx_value self, zx_value args) {
  int test = u_int(args, 0), old = u_num(self, "_depth"), ranged = gdx_count(args) > 1;
  float near = ranged ? u_at_number(args, 1) : 0,
        far = ranged ? u_at_number(args, 2) : 1;
  if (old != test) {
    u_number(self, "_depth", test);
    context_switch(2929, test != 0);
    if (test) {
      draw_gl("glDepthFunc", zxv_list(zxv_number(test)));
    }
  }
  if (!test) {
    return;
  }
  if (!old) {
    draw_gl("glDepthFunc", zxv_list(zxv_number(test)));
  }
  if (!old || (float)u_num(self, "_near") != near ||
      (float)u_num(self, "_far") != far) {
    u_number(self, "_near", near);
    u_number(self, "_far", far);
    draw_gl("glDepthRangef", zxv_list(zxv_number(near), zxv_number(far)));
  }
}

static void context_blend(zx_value self, zx_value args) {
  int on = zxv_truth(u_at(args, 0)), changed = 0;
  if (on != zxv_truth(u_get(self, "_blending"))) {
    u_set(self, "_blending", zxv_boolean(on));
    context_switch(3042, on);
  }
  zx_value next = zxv_array(), old = u_get(self, "_factors");
  int split = gdx_count(args) > 3;
  for (int i = 0; i < 4; i++) {
    u_push(next, u_at(args, 1 + (split ? i : i % 2)));
    changed |= u_int(old, i) != u_int(next, i);
  }
  if (on && changed) {
    draw_gl("glBlendFuncSeparate", next);
    u_set(self, "_factors", next);
  }
}

static zx_value context_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case CONTEXT_BEGIN:
    context_begin(self);
    break;
  case CONTEXT_END:
    context_end(self);
    break;
  case CONTEXT_MASK:
    if (zxv_truth(u_get(self, "_mask")) != zxv_truth(first)) {
      u_set(self, "_mask", first);
      draw_gl("glDepthMask", zxv_list(first));
    }
    break;
  case CONTEXT_DEPTH:
    context_depth(self, args);
    break;
  case CONTEXT_BLEND:
    context_blend(self, args);
    break;
  case CONTEXT_CULL: {
    int face = u_int(args, 0);
    if (face == u_num(self, "_cull")) {
      break;
    }
    u_number(self, "_cull", face);
    int on = face == 1028 || face == 1029 || face == 1032;
    context_switch(2884, on);
    if (on) {
      draw_gl("glCullFace", zxv_list(first));
    }
    break;
  }
  }
  return zxv_undefined();
}

static zx_value context_new(zx_value context, zx_value args) {
  zx_value zero = zxv_number(0);
  zx_value self = zxv_record("textureBinder", u_at(args, 0), "_depth", zero, "_near",
                             zero, "_far", zero, "_cull", zero, "_mask", zxv_boolean(0),
                             "_blending", zxv_boolean(0));
  u_set(self, "_factors", zxv_list(zero, zero, zero, zero));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"begin",        "end",         "setDepthMask",
                                        "setDepthTest", "setBlending", "setCullFace"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], context_method, i, 0);
    }
    gdx_identify(methods, G3D_UTILS "RenderContext");
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
