#ifndef GDX_GAME_SCISSORS_H
#define GDX_GAME_SCISSORS_H

static zx_value scissors, scissor_view;
static int pixel_mode;

static int surface_size(int index) {
  static const char *const methods[] = {"getWidth", "getHeight", "getBackBufferWidth",
                                        "getBackBufferHeight"};
  zx_value graphics = u_get(services, "graphics");
  return zxv_as_number(
      zxv_call_receiver(u_get(graphics, methods[index]), graphics, zxv_array()));
}

static int surface_convert(int value, int dest) {
  int to = surface_size(dest), from = surface_size(dest ^ 2);
  int32_t product = (uint32_t)value * (uint32_t)to;
  if (!from) {
    return product < 0 ? INT32_MIN : product > 0 ? INT32_MAX : 0;
  }
  float result = product / (float)from;
  return result >= 2147483648.0 ? INT32_MAX : (int)result;
}

static void surface_call(const char *method, zx_value args) {
  zx_value driver = u_get(services, "gl");
  if (u_is_null(driver)) {
    zxv_throw(zxv_string("A GL driver is required"));
  }
  zxv_call_receiver(u_get(driver, method), driver, args);
}

static void surface_rect(int viewport, zx_value args) {
  if (!pixel_mode &&
      (surface_size(0) != surface_size(2) || surface_size(1) != surface_size(3))) {
    zx_value converted = zxv_array();
    for (int i = 0; i < 4; i++) {
      u_push(converted, zxv_number(surface_convert(u_int(args, i), 2 + i % 2)));
    }
    args = converted;
  }
  surface_call(viewport ? "glViewport" : "glScissor", args);
}

static zx_value hdpi_method(zx_value context, zx_value args) {
  int op = zxv_as_number(context);
  if (op < 4) {
    return zxv_number(surface_convert(u_int(args, 0), op));
  }
  if (op == 4) {
    pixel_mode = zxv_equal(u_at(args, 0),
                           u_get(zxv_import("./contracts.c", "HdpiMode"), "Pixels"));
  } else {
    surface_rect(op == 5, args);
  }
  return zxv_undefined();
}

static zx_value rect_args(zx_value rect) {
  return zxv_list(u_get(rect, "x"), u_get(rect, "y"), u_get(rect, "width"),
                  u_get(rect, "height"));
}

static void set_bounds(zx_value rect, float x, float y, float w, float h) {
  u_number(rect, "x", x);
  u_number(rect, "y", y);
  u_number(rect, "width", w);
  u_number(rect, "height", h);
}

static void scissors_calculate(zx_value camera, zx_value bounds, zx_value transform,
                               zx_value area, zx_value result) {
  zx_value point = zxv_call0(zxv_import("./vector3.c", "Vector3"));
  float x = u_num(area, "x"), y = u_num(area, "y"), w = u_num(area, "width"),
        h = u_num(area, "height");
  for (int i = 0; i < 2; i++) {
    zxv_method3(point, "set", zxv_number(i ? x + w : x), zxv_number(i ? y + h : y),
                zxv_number(0));
    zxv_method1(point, "mul", transform);
    zxv_call_receiver(u_get(camera, "project"), camera,
                      zxv_list(point, u_at(bounds, 0), u_at(bounds, 1), u_at(bounds, 2),
                               u_at(bounds, 3)));
    if (!i) {
      u_number(result, "x", u_num(point, "x"));
      u_number(result, "y", u_num(point, "y"));
    } else {
      u_number(result, "width", (float)u_num(point, "x") - (float)u_num(result, "x"));
      u_number(result, "height", (float)u_num(point, "y") - (float)u_num(result, "y"));
    }
  }
}

static int scissors_push(zx_value rect, zx_value parent) {
  float x = floor(u_num(rect, "x") + 0.5), y = floor(u_num(rect, "y") + 0.5);
  float w = floor(u_num(rect, "width") + 0.5), h = floor(u_num(rect, "height") + 0.5);
  if (w < 0) {
    x += w;
    w = -w;
  }
  if (h < 0) {
    y += h;
    h = -h;
  }
  set_bounds(rect, x, y, w, h);
  if (w < 1 || h < 1) {
    return 0;
  }
  if (u_is_null(parent)) {
    surface_call("glEnable", zxv_list(zxv_number(0x0c11)));
  } else {
    float px = u_num(parent, "x"), py = u_num(parent, "y");
    float right = u_min(x + w, px + (float)u_num(parent, "width"));
    float top = u_min(y + h, py + (float)u_num(parent, "height"));
    x = u_max(x, px);
    y = u_max(y, py);
    if (right - x < 1 || top - y < 1) {
      return 0;
    }
    set_bounds(rect, x, y, right - x, top - y);
  }
  u_push(scissors, rect);
  surface_rect(0, rect_args(rect));
  return 1;
}

static zx_value scissors_method(zx_value context, zx_value args) {
  int n = zxv_length(scissors), op = zxv_as_number(context);
  zx_value top = n ? u_at(scissors, n - 1) : zxv_null();
  if (op == 0) {
    return top;
  }
  if (op == 1) {
    return zxv_boolean(scissors_push(u_at(args, 0), top));
  }
  if (op == 2) {
    if (!n) {
      zxv_throw(zxv_string("Scissor stack is empty"));
    }
    zxv_method0(scissors, "pop");
    if (n == 1) {
      surface_call("glDisable", zxv_list(zxv_number(0x0c11)));
    } else {
      surface_rect(0, rect_args(u_at(scissors, n - 2)));
    }
    return top;
  }
  if (op == 3) {
    if (u_is_undefined(scissor_view)) {
      scissor_view = zxv_call0(zxv_import("./gdx.c", "Rectangle"));
    }
    if (n) {
      zxv_method1(scissor_view, "set", top);
    } else {
      set_bounds(scissor_view, 0, 0, surface_size(0), surface_size(1));
    }
    return scissor_view;
  }
  int i = zxv_length(args) - 3;
  zx_value bounds =
      i == 1 ? zxv_list(zxv_number(0), zxv_number(0), zxv_number(surface_size(0)),
                        zxv_number(surface_size(1)))
             : zxv_list(u_at(args, 1), u_at(args, 2), u_at(args, 3), u_at(args, 4));
  scissors_calculate(u_at(args, 0), bounds, u_at(args, i), u_at(args, i + 1),
                     u_at(args, i + 2));
  return zxv_undefined();
}

#define SCISSOR_STACK "com.badlogic.gdx.scenes.scene2d.utils.ScissorStack"

static zx_value scissors_new(zx_value unused, zx_value args) {
  return gdx_identify(zxv_object(), SCISSOR_STACK);
}

static void scissors_init(zx_value stack, zx_value hdpi) {
  scissors = zxv_array();
  scissor_view = zxv_undefined();
  static const char *const a[] = {"peekScissors", "pushScissors", "popScissors",
                                  "getViewport", "calculateScissors"};
  static const char *const b[] = {"toLogicalX",    "toLogicalY", "toBackBufferX",
                                  "toBackBufferY", "setMode",    "glViewport",
                                  "glScissor"};
  for (int i = 0; i < u_count(a); i++) {
    u_set(stack, a[i], zxv_bind(scissors_method, zxv_number(i)));
  }
  for (int i = 0; i < u_count(b); i++) {
    u_set(hdpi, b[i], zxv_bind(hdpi_method, zxv_number(i)));
  }
}
#endif
