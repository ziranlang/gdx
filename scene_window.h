#ifndef GDX_SCENE_WINDOW_H
#define GDX_SCENE_WINDOW_H
#define WINDOW_NAME SCENE_BASE "ui.Window"

enum { EDGE_TOP = 2, EDGE_BOTTOM = 4, EDGE_LEFT = 8, EDGE_RIGHT = 16, EDGE_MOVE = 32 };

enum { PAD_TOP = 10, PAD_LEFT, PAD_BOTTOM, PAD_RIGHT };

static float window_round(float value) {
  return floor((double)value + 0.5);
}

/* A corner is easier to grab: once one border matches, its neighbors match
 * within a wider band. */
static int window_edge(zx_value self, float x, float y) {
  float border = (float)u_num(self, "_resizeBorder") / 2,
        height = u_num(self, "_height"), left = container_value(self, PAD_LEFT),
        right = (float)u_num(self, "_width") - container_value(self, PAD_RIGHT),
        bottom = container_value(self, PAD_BOTTOM);
  int edge = 0;
  if (zxv_truth(u_get(self, "_resizable")) && x >= left - border &&
      x <= right + border && y >= bottom - border) {
    for (int pass = 0; pass < 2; pass++) {
      edge |= (x < left + border ? EDGE_LEFT : 0) |
              (x > right - border ? EDGE_RIGHT : 0) |
              (y < bottom + border ? EDGE_BOTTOM : 0);
      border += edge ? 25 : 0;
    }
  }
  if (!edge && zxv_truth(u_get(self, "_movable")) && y <= height &&
      y >= height - container_value(self, PAD_TOP) && x >= left && x <= right) {
    edge = EDGE_MOVE;
  }
  return edge;
}

static void window_drag(zx_value self, float x, float y) {
  zx_value stage = u_get(self, "stage");
  int edge = u_num(self, "edge"),
      clamp = zxv_truth(u_get(self, "_keepWithin")) && !u_is_null(stage) &&
              zxv_equal(u_get(self, "parent"), zxv_method0(stage, "getRoot"));
  static const char *const low[] = {"getMinWidth", "getMinHeight"};
  static const char *const room[] = {"getWidth", "getHeight"};
  static const char *const start[] = {"_startX", "_startY"}, *const last[] = {"_lastX",
                                                                              "_lastY"};
  float point[] = {x, y}, at[] = {u_num(self, "x"), u_num(self, "y")},
        size[] = {u_num(self, "_width"), u_num(self, "_height")};
  for (int i = 0; i < 2; i++) {
    float least = zxv_as_number(gdx_invoke(self, low[i], zxv_array())),
          delta = point[i] - (float)u_num(self, start[i]);
    if (edge & EDGE_MOVE) {
      at[i] += delta;
    }
    if (edge & (i ? EDGE_BOTTOM : EDGE_LEFT)) {
      if (size[i] - delta < least) {
        delta = -(least - size[i]);
      }
      if (clamp && at[i] + delta < 0) {
        delta = -at[i];
      }
      size[i] -= delta;
      at[i] += delta;
    }
    if (edge & (i ? EDGE_TOP : EDGE_RIGHT)) {
      delta = point[i] - (float)u_num(self, last[i]) - size[i];
      if (size[i] + delta < least) {
        delta = least - size[i];
      }
      if (clamp) {
        float limit = zxv_as_number(gdx_invoke(stage, room[i], zxv_array()));
        if (at[i] + size[i] + delta > limit) {
          delta = limit - at[i] - size[i];
        }
      }
      size[i] += delta;
    }
  }
  gdx_invoke(self, "setBounds",
             zxv_list(zxv_number(window_round(at[0])), zxv_number(window_round(at[1])),
                      zxv_number(window_round(size[0])),
                      zxv_number(window_round(size[1]))));
}

static zx_value window_input(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), modal = u_get(self, "_modal");
  int op = u_int(binding, 1);
  float x = 0, y = 0;
  if (op < INPUT_KEY_DOWN) {
    x = u_at_number(args, 1);
    y = u_at_number(args, 2);
  }
  if (op == INPUT_UP) {
    u_set(self, "dragging", zxv_boolean(0));
    return zxv_undefined();
  }
  if (op == INPUT_MOVE) {
    if (zxv_truth(u_get(self, "dragging"))) {
      window_drag(self, x, y);
    }
    return zxv_undefined();
  }
  if (op == INPUT_MOUSE || (op == INPUT_DOWN && !u_int(args, 4))) {
    u_number(self, "edge", window_edge(self, x, y));
  }
  if (op != INPUT_DOWN) {
    return modal;
  }
  int edge = u_num(self, "edge");
  if (!u_int(args, 4)) {
    u_set(self, "dragging", zxv_boolean(edge != 0));
    u_number(self, "_startX", x);
    u_number(self, "_startY", y);
    u_number(self, "_lastX", x - (float)u_num(self, "_width"));
    u_number(self, "_lastY", y - (float)u_num(self, "_height"));
  }
  return zxv_boolean(edge != 0 || zxv_truth(modal));
}

static zx_value window_raise(zx_value self, zx_value args) {
  zxv_method0(self, "toFront");
  return zxv_boolean(0);
}

static zx_value window_label_style(zx_value style) {
  return zxv_call2(zxv_import("./records.c", "LabelStyle"), u_get(style, "titleFont"),
                   u_get(style, "titleFontColor"));
}

static zx_value window_style(zx_value self, zx_value args) {
  zx_value style = u_at(args, 0);
  if (u_is_null(style)) {
    bar_invalid(zxv_string("style cannot be null."));
  }
  u_set(self, "_style", style);
  zxv_method1(self, "setBackground", u_get(style, "background"));
  zxv_method1(u_get(self, "_titleLabel"), "setStyle", window_label_style(style));
  zxv_method0(self, "invalidateHierarchy");
  return zxv_undefined();
}

/* An orthographic camera can pan, so its view bounds the window at any depth.
 * Other cameras only limit windows that are direct children of the root. */
static zx_value window_keep(zx_value self, zx_value args) {
  zx_value stage = u_get(self, "stage");
  if (!zxv_truth(u_get(self, "_keepWithin")) || u_is_null(stage)) {
    return zxv_undefined();
  }
  zx_value camera = zxv_method0(stage, "getCamera"), zoom = u_get(camera, "zoom"),
           position = u_get(camera, "position");
  float room[] = {zxv_as_number(zxv_method0(stage, "getWidth")),
                  zxv_as_number(zxv_method0(stage, "getHeight"))};
  if (!u_is_undefined(zoom)) {
    static const int sides[] = {EDGE_RIGHT, EDGE_LEFT, EDGE_TOP, EDGE_BOTTOM};
    for (int i = 0; i < 4; i++) {
      int vertical = i > 1, high = !(i & 1);
      zx_value side = zxv_number(sides[i]);
      float x = zxv_as_number(zxv_method1(self, "getX", side)),
            y = zxv_as_number(zxv_method1(self, "getY", side)),
            center = u_num(position, vertical ? "y" : "x"),
            half = room[vertical] / 2 / (float)u_value_number(zoom),
            offset = (vertical ? y : x) - center;
      if (high ? offset > half : offset < -half) {
        float edge = high ? center + half : center - half;
        zxv_method3(self, "setPosition", zxv_number(vertical ? x : edge),
                    zxv_number(vertical ? edge : y), side);
      }
    }
  } else if (zxv_equal(u_get(self, "parent"), zxv_method0(stage, "getRoot"))) {
    static const char *const at[] = {"x", "y"}, *const size[] = {"_width", "_height"},
                             *const set[] = {"setX", "setY"};
    for (int i = 0; i < 2; i++) {
      if (u_num(self, at[i]) < 0) {
        gdx_invoke(self, set[i], zxv_list(zxv_number(0)));
      }
      float extent = u_num(self, size[i]);
      if ((float)u_num(self, at[i]) + extent > room[i]) {
        gdx_invoke(self, set[i], zxv_list(zxv_number(room[i] - extent)));
      }
    }
  }
  return zxv_undefined();
}

/* The title table sits in the top padding. It is painted with the background,
 * then skipped when the clipped children are drawn. */
static zx_value window_background(zx_value unused, zx_value args) {
  table_art_background(unused, args);
  zx_value self = hook_self(args), title = u_get(self, "_titleTable");
  float top = container_value(self, PAD_TOP), left = container_value(self, PAD_LEFT);
  zxv_set(u_get(title, "color"), zxv_string("a"), u_get(u_get(self, "color"), "a"));
  zxv_method2(title, "setSize",
              zxv_number((float)u_num(self, "_width") - left -
                         container_value(self, PAD_RIGHT)),
              zxv_number(top));
  zxv_method2(title, "setPosition", zxv_number(left),
              zxv_number((float)u_num(self, "_height") - top));
  return table_draw(title, zxv_list(u_at(args, 1), u_at(args, 2)));
}

/* Arguments are the window, the batch, the alpha of the parent and the area. */
static zx_value window_stage_art(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), batch = u_at(args, 1);
  list_tint(batch, u_get(self, "color"), u_at_number(args, 2));
  list_art(batch, u_get(u_get(self, "_style"), "stageBackground"), u_at_number(args, 3),
           u_at_number(args, 4), u_at_number(args, 5), u_at_number(args, 6));
  return zxv_undefined();
}

static zx_value window_draw(zx_value self, zx_value args) {
  zx_value stage = u_get(self, "stage"), batch = u_at(args, 0),
           art = u_get(u_get(self, "_style"), "stageBackground");
  if (!u_is_null(stage)) {
    if (u_is_null(zxv_method0(stage, "getKeyboardFocus"))) {
      zxv_method1(stage, "setKeyboardFocus", self);
    }
    zxv_method0(self, "keepWithinStage");
    if (!u_is_null(art)) {
      zx_value vector = zxv_import("./gdx.c", "Vector2"),
               from = zxv_method1(self, "stageToLocalCoordinates", zxv_call0(vector)),
               to = zxv_method1(self, "stageToLocalCoordinates",
                                zxv_call2(vector, zxv_method0(stage, "getWidth"),
                                          zxv_method0(stage, "getHeight")));
      float x = u_num(self, "x"), y = u_num(self, "y");
      gdx_invoke(self, "drawStageBackground",
                 zxv_list(batch, u_at(args, 1), zxv_number(x + (float)u_num(from, "x")),
                          zxv_number(y + (float)u_num(from, "y")),
                          zxv_number(x + (float)u_num(to, "x")),
                          zxv_number(y + (float)u_num(to, "y"))));
    }
  }
  return table_draw(self, args);
}

static zx_value window_hit(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  if (!zxv_truth(u_get(self, "visible"))) {
    return zxv_null();
  }
  zx_value hit = zxv_call(u_at(binding, 1), args);
  float x = u_at_number(args, 0), y = u_at_number(args, 1),
        height = u_num(self, "_height");
  if (u_is_null(hit)) {
    int blocked = zxv_truth(u_get(self, "_modal")) &&
                  (!zxv_truth(u_at(args, 2)) ||
                   zxv_equal(u_get(self, "touchable"), u_get(self, "enabled")));
    return blocked ? self : hit;
  }
  if (!zxv_equal(hit, self) && y <= height &&
      y >= height - container_value(self, PAD_TOP) && x >= 0 &&
      x <= u_num(self, "_width")) {
    zx_value current = hit;
    while (!zxv_equal(u_get(current, "parent"), self)) {
      current = u_get(current, "parent");
    }
    if (!u_is_null(zxv_method1(self, "getCell", current))) {
      return self;
    }
  }
  return hit;
}

static zx_value window_width(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  float width = zxv_as_number(zxv_call0(u_at(binding, 1))),
        title = zxv_as_number(zxv_method0(u_get(self, "_titleTable"), "getPrefWidth"));
  return zxv_number(fmaxf(width, title + container_value(self, PAD_LEFT) +
                                     container_value(self, PAD_RIGHT)));
}

static zx_value window_label_new(zx_value unused, zx_value args) {
  return zxv_call2(scene_label_type, u_at(args, 1), u_at(args, 2));
}

/* Arguments are the title and a style or a skin. */
static zx_value window_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  zx_value title = u_at(args, 0), skin = u_at(args, 1),
           style = skin_style(args, 1, WINDOW_NAME ".WindowStyle", "default");
  if (u_is_null(title)) {
    bar_invalid(zxv_string("title cannot be null."));
  }
  zxv_method1(self, "setTouchable", u_get(self, "enabled"));
  zxv_method1(self, "setClip", zxv_boolean(1));
  zx_value label = zxv_method2(self, "newLabel", title, window_label_style(style)),
           bar = u_get(self, "_titleTable");
  u_set(self, "_titleLabel", label);
  zxv_method1(label, "setEllipsis", zxv_boolean(1));
  zxv_method1(zxv_method0(zxv_method1(bar, "add", label), "growX"), "minWidth",
              zxv_number(0));
  zxv_method1(self, "addActor", bar);
  zxv_method1(self, "setStyle", style);
  zxv_method2(self, "setSize", zxv_number(150), zxv_number(150));
  zx_value state = zxv_list(zxv_null(), zxv_number(INPUT_BASE)),
           raise = listener_new(state, zxv_array()),
           input = listener_new(state, zxv_array());
  u_set(raise, "touchDown", zxv_bind(window_raise, self));
  int events[] = {INPUT_DOWN,     INPUT_UP,     INPUT_MOVE,     INPUT_MOUSE,
                  INPUT_KEY_DOWN, INPUT_KEY_UP, INPUT_KEY_TYPED};
  for (int i = 0; i < u_count(events); i++) {
    u_set(input, input_methods[events[i]], u_bind(window_input, self, events[i], 0));
  }
  zxv_method1(self, "addCaptureListener", raise);
  zxv_method1(self, "addListener", input);
  if (is_skin(skin)) {
    zxv_method1(self, "setSkin", skin);
  }
  return zxv_undefined();
}

static zx_value window_new(zx_value binding, zx_value args) {
  zx_value self = zxv_call0(u_at(binding, 0)), bar = zxv_call0(u_at(binding, 0));
  u_set(bar, "draw", zxv_bind(actor_draw, bar));
  u_set(self, "_titleLabel", zxv_null());
  u_set(self, "_titleTable", bar);
  u_set(self, "_modal", zxv_boolean(0));
  u_set(self, "_movable", zxv_boolean(1));
  u_set(self, "_resizable", zxv_boolean(0));
  u_set(self, "_keepWithin", zxv_boolean(1));
  u_set(self, "dragging", zxv_boolean(0));
  u_number(self, "_resizeBorder", 8);
  u_number(self, "edge", 0);

  zx_value methods;
  if (gdx_class(self, "window", 0, &methods)) {
    gdx_share_self(methods, "keepWithinStage", window_keep);
    gdx_share_self(methods, "setStyle", window_style);
    gdx_share_self(methods, "draw", window_draw);
    gdx_implement(methods, SCENE_BASE "ui.Styleable");
    scene_share_read(methods, "_style", "getStyle");
    scene_share_read(methods, "_titleLabel", "getTitleLabel");
    scene_share_read(methods, "_titleTable", "getTitleTable");
    scene_share_read(methods, "dragging", "isDragging");
    scene_share_property(methods, "_modal", "isModal", "setModal", 4);
    scene_share_property(methods, "_movable", "isMovable", "setMovable", 4);
    scene_share_property(methods, "_resizable", "isResizable", "setResizable", 4);
    scene_share_set(methods, "_keepWithin", "setKeepWithinStage", 4);
    scene_share_set(methods, "_resizeBorder", "setResizeBorder", 1);
    hook_share(methods, window_hooks);
    gdx_identify(methods, WINDOW_NAME);
  }

  u_set(self, "hit", zxv_bind(window_hit, zxv_list(self, u_get(self, "hit"))));
  u_set(self, "getPrefWidth",
        zxv_bind(window_width, zxv_list(self, u_get(self, "getPrefWidth"))));

  u_set(self, "_given", args);
  scene_start(self, zxv_bind(window_begin, self));
  return self;
}
#endif
