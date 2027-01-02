#ifndef GDX_GAME_VIEWPORT_H
#define GDX_GAME_VIEWPORT_H

enum {
  VIEW_BASE,
  VIEW_FIT,
  VIEW_FILL,
  VIEW_STRETCH,
  VIEW_SCALE,
  VIEW_EXTEND,
  VIEW_SCREEN
};

static void viewport_apply(zx_value view, int center) {
  zx_value camera = u_get(view, "camera");
  /* ZX batches consume the bounds directly. A bound GL driver must also receive them.
   */
  if (!u_is_null(u_get(services, "gl"))) {
    surface_rect(1, rect_args(view));
  }
  float w = u_num(view, "worldWidth"), h = u_num(view, "worldHeight");
  u_number(camera, "viewportWidth", w);
  u_number(camera, "viewportHeight", h);
  if (center) {
    zxv_method3(u_get(camera, "position"), "set", zxv_number(w / 2), zxv_number(h / 2),
                zxv_number(0));
  }
  zxv_call_receiver(u_get(camera, "update"), camera, zxv_array());
}

static void viewport_resize(zx_value view, int kind, int sw, int sh) {
  /* A standalone ZX viewport owns its surface size until a host is attached. */
  if (!flag(state, "active")) {
    graphics_size(sw, sh, sw, sh);
  }
  if (kind == VIEW_BASE) {
    return;
  }
  float w, h;
  int width = sw, height = sh;
  if (kind == VIEW_SCREEN) {
    float units = u_num(view, "unitsPerPixel");
    w = sw * units;
    h = sh * units;
  } else {
    w = u_num(view, kind == VIEW_EXTEND ? "minWorldWidth" : "worldWidth");
    h = u_num(view, kind == VIEW_EXTEND ? "minWorldHeight" : "worldHeight");
    zx_value scaling = u_get(view, "scaling");
    zx_value size = zxv_call_receiver(
        u_get(scaling, "apply"), scaling,
        zxv_list(zxv_number(w), zxv_number(h), zxv_number(sw), zxv_number(sh)));
    width = floor(u_num(size, "x") + 0.5);
    height = floor(u_num(size, "y") + 0.5);
    if (kind == VIEW_EXTEND) {
      if (width < sw && height > 0) {
        float extra = (sw - width) * (h / height), cap = u_num(view, "maxWorldWidth");
        if (cap > 0) {
          extra = u_min(extra, cap - w);
        }
        width += (int)floor(extra * (height / h) + 0.5);
        w += extra;
      }
      if (height < sh && width > 0) {
        float extra = (sh - height) * (w / width), cap = u_num(view, "maxWorldHeight");
        if (cap > 0) {
          extra = u_min(extra, cap - h);
        }
        height += (int)floor(extra * (width / w) + 0.5);
        h += extra;
      }
    }
  }
  u_number(view, "worldWidth", w);
  u_number(view, "worldHeight", h);
  set_bounds(view, (sw - width) / 2, (sh - height) / 2, width, height);
}

static zx_value viewport_coords(zx_value view, zx_value args, int op) {
  zx_value camera = u_get(view, "camera"), p = u_at(args, 0), b = u_at(args, 1);
  zx_value x = u_get(view, "x"), y = u_get(view, "y"), w = u_get(view, "width"),
           h = u_get(view, "height");
  if (op == 4) {
    return zxv_call_receiver(u_get(camera, "getPickRay"), camera,
                             zxv_list(p, b, x, y, w, h));
  }
  if (op == 5) {
    scissors_calculate(camera, rect_args(view), p, b, u_at(args, 2));
    return zxv_undefined();
  }
  int flat = u_is_undefined(u_get(p, "z"));
  zx_value point = p;
  if (flat) {
    point = u_get(view, "tmp");
    zxv_method3(point, "set", u_get(p, "x"), u_get(p, "y"),
                zxv_number(op == 6 ? 0 : 1));
  }
  if (op == 6) {
    zxv_method1(point, "mul", b);
  }
  zxv_call_receiver(u_get(camera, op == 3 ? "unproject" : "project"), camera,
                    zxv_list(point, x, y, w, h));
  if (flat) {
    u_set(p, "x", u_get(point, "x"));
    float py = u_num(point, "y");
    u_number(p, "y", op == 6 ? surface_size(1) - py : py);
  }
  return p;
}

static zx_value viewport_event(zx_value binding, zx_value args) {
  zx_value view = u_at(binding, 0);
  int op = u_int(binding, 1), kind = u_int(binding, 2);
  if (op <= 1) {
    if (!op) {
      viewport_resize(view, kind, u_int(args, 0), u_int(args, 1));
    }
    viewport_apply(view, zxv_truth(u_at(args, op ? 0 : 2)));
  } else if (op <= 6) {
    return viewport_coords(view, args, op);
  } else if (op == 7) {
    u_number(view, "worldWidth", (float)u_at_number(args, 0));
    u_number(view, "worldHeight", (float)u_at_number(args, 1));
  } else if (op <= 10) {
    if (op != 9) {
      u_number(view, "x", u_int(args, 0));
      u_number(view, "y", u_int(args, 1));
    }
    if (op != 8) {
      int offset = op == 9 ? 0 : 2;
      u_number(view, "width", u_int(args, offset));
      u_number(view, "height", u_int(args, offset + 1));
    }
  } else {
    int x = u_num(view, "x"), y = u_num(view, "y"), right = x + u_num(view, "width"),
        top = y + u_num(view, "height");
    if (op == 11) {
      return zxv_number(x);
    }
    if (op == 12) {
      return zxv_number(right);
    }
    if (op == 13) {
      return zxv_number(surface_size(0) - right);
    }
    if (op == 14) {
      return zxv_number(y);
    }
    if (op == 15) {
      return zxv_number(top);
    }
    return zxv_number(surface_size(1) - top);
  }
  return zxv_undefined();
}

static zx_value viewport_set(zx_value binding, zx_value args) {
  zx_value value = u_at(args, 0);
  if (u_int(binding, 2) == 1) {
    value = zxv_number((float)u_at_number(args, 0));
  }
  zxv_set(u_at(binding, 0), u_at(binding, 1), value);
  return zxv_undefined();
}

static zx_value viewport_new(zx_value context, zx_value args) {
  int kind = zxv_as_number(context), offset = kind == VIEW_SCALE, n = gdx_count(args);
  int capped = kind == VIEW_EXTEND && n >= 4;
  int ci = kind == VIEW_SCREEN ? 0 : capped ? 4 : offset + 2;
  zx_value view = zxv_object();
  set_bounds(view, 0, 0, 0, 0);
  u_set(view, "camera",
        kind == VIEW_BASE ? zxv_null()
        : n > ci          ? u_at(args, ci)
                          : zxv_call0(zxv_import("./vector3.c", "OrthographicCamera")));
  u_set(view, "tmp", zxv_call0(zxv_import("./vector3.c", "Vector3")));
  int sized = kind >= VIEW_FIT && kind <= VIEW_SCALE;
  u_number(view, "worldWidth", sized ? (float)u_at_number(args, offset) : 0);
  u_number(view, "worldHeight", sized ? (float)u_at_number(args, offset + 1) : 0);
  if (kind == VIEW_EXTEND) {
    u_number(view, "minWorldWidth", (float)u_at_number(args, 0));
    u_number(view, "minWorldHeight", (float)u_at_number(args, 1));
    u_number(view, "maxWorldWidth", capped ? (float)u_at_number(args, 2) : 0);
    u_number(view, "maxWorldHeight", capped ? (float)u_at_number(args, 3) : 0);
  }
  if (kind == VIEW_SCREEN) {
    u_number(view, "unitsPerPixel", 1);
  }
  if (sized || kind == VIEW_EXTEND) {
    const char *mode = kind == VIEW_FILL      ? "fill"
                       : kind == VIEW_STRETCH ? "stretch"
                                              : "fit";
    u_set(view, "scaling",
          offset ? u_at(args, 0) : u_get(zxv_import("./gdx.c", "Scaling"), mode));
  }
  static const char *const keys[] = {"x",
                                     "y",
                                     "width",
                                     "height",
                                     "camera",
                                     "worldWidth",
                                     "worldHeight",
                                     "scaling",
                                     "minWorldWidth",
                                     "minWorldHeight",
                                     "maxWorldWidth",
                                     "maxWorldHeight",
                                     "unitsPerPixel"};
  static const char *const reads[] = {
      "getScreenX",       "getScreenY",        "getScreenWidth",   "getScreenHeight",
      "getCamera",        "getWorldWidth",     "getWorldHeight",   "getScaling",
      "getMinWorldWidth", "getMinWorldHeight", "getMaxWorldWidth", "getMaxWorldHeight",
      "getUnitsPerPixel"};
  static const char *const writes[] = {
      "setScreenX",       "setScreenY",        "setScreenWidth",   "setScreenHeight",
      "setCamera",        "setWorldWidth",     "setWorldHeight",   "setScaling",
      "setMinWorldWidth", "setMinWorldHeight", "setMaxWorldWidth", "setMaxWorldHeight",
      "setUnitsPerPixel"};
  for (int i = 0; i < u_count(keys); i++) {
    if (u_is_undefined(u_get(view, keys[i]))) {
      continue;
    }
    if (i != 7 || kind != VIEW_EXTEND) {
      u_set(view, reads[i], getter(view, keys[i]));
    }
    u_set(view, writes[i],
          zxv_bind(viewport_set,
                   zxv_list(view, zxv_string(keys[i]), zxv_number(i >= 5 && i != 7))));
  }

  zx_value methods;
  if (gdx_class(view, "viewport", kind, &methods)) {
    static const char *const ops[] = {"update",
                                      "apply",
                                      "project",
                                      "unproject",
                                      "getPickRay",
                                      "calculateScissors",
                                      "toScreenCoordinates",
                                      "setWorldSize",
                                      "setScreenPosition",
                                      "setScreenSize",
                                      "setScreenBounds",
                                      "getLeftGutterWidth",
                                      "getRightGutterX",
                                      "getRightGutterWidth",
                                      "getBottomGutterHeight",
                                      "getTopGutterY",
                                      "getTopGutterHeight"};
    for (int i = 0; i < u_count(ops); i++) {
      gdx_share(methods, ops[i], viewport_event, i, kind);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.viewport.Viewport");
    if (kind >= VIEW_FIT && kind <= VIEW_SCALE) {
      gdx_implement(methods, "com.badlogic.gdx.utils.viewport.ScalingViewport");
    }
    static const char *const classes[] = {
        "com.badlogic.gdx.utils.viewport.Viewport",
        "com.badlogic.gdx.utils.viewport.FitViewport",
        "com.badlogic.gdx.utils.viewport.FillViewport",
        "com.badlogic.gdx.utils.viewport.StretchViewport",
        "com.badlogic.gdx.utils.viewport.ScalingViewport",
        "com.badlogic.gdx.utils.viewport.ExtendViewport",
        "com.badlogic.gdx.utils.viewport.ScreenViewport"};
    gdx_identify(methods, classes[kind]);
  }

  return view;
}

#endif
