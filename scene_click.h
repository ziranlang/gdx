#ifndef GDX_SCENE_CLICK_H
#define GDX_SCENE_CLICK_H
#include "scene_listener.h"

static int click_inside(zx_value self, float x, float y) {
  float sx = u_num(self, "touchDownX"), sy = u_num(self, "touchDownY"),
        size = u_num(self, "tapSquareSize");
  return (sx != -1 || sy != -1) && fabs(x - sx) < size && fabs(y - sy) < size;
}

static int click_over(zx_value self, zx_value actor, float x, float y) {
  if (u_is_null(actor)) {
    contract_error("NullPointerException");
  }
  zx_value hit =
      zxv_method3(actor, "hit", zxv_number(x), zxv_number(y), zxv_boolean(1));
  return (!u_is_null(hit) && zxv_truth(zxv_method1(hit, "isDescendantOf", actor))) ||
         click_inside(self, x, y);
}

static void click_invalidate(zx_value self) {
  u_number(self, "touchDownX", -1);
  u_number(self, "touchDownY", -1);
}

static void click_visual(zx_value self, int active) {
  float seconds = u_num(u_get(self, "clickConstructor"), "visualPressedDuration");
  u_number(self, "visualEnd", active ? zxv_now() + trunc(seconds * 1000) : 0);
}

static zx_value click_event(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), event = u_at(args, 0);
  int op = u_int(binding, 1), pointer = u_int(args, 3), button = u_num(self, "button"),
      cancelled = zxv_truth(u_get(self, "cancelled"));
  float x = u_at_number(args, 1), y = u_at_number(args, 2);
  if (op == INPUT_ENTER || op == INPUT_EXIT) {
    if (pointer == -1) {
      u_set(self, cancelled ? "cancelledOver" : "over", zxv_boolean(op == INPUT_ENTER));
    }
    return zxv_undefined();
  }
  if (op == INPUT_DOWN) {
    if (zxv_truth(u_get(self, "pressed")) ||
        (!pointer && button != -1 && button != u_int(args, 4))) {
      return zxv_boolean(0);
    }
    u_set(self, "pressed", zxv_boolean(1));
    u_number(self, "pressedPointer", pointer);
    u_number(self, "pressedButton", u_int(args, 4));
    u_number(self, "touchDownX", x);
    u_number(self, "touchDownY", y);
    click_visual(self, 1);
    return zxv_boolean(1);
  }
  if (pointer != u_num(self, "pressedPointer")) {
    return zxv_undefined();
  }
  if (!cancelled) {
    if (u_is_null(event)) {
      contract_error("NullPointerException");
    }
    int over = click_over(self, zxv_method0(event, "getListenerActor"), x, y);
    if (op == INPUT_MOVE) {
      u_set(self, "pressed", zxv_boolean(over));
      if (!over) {
        click_invalidate(self);
      }
    } else if (over && (pointer != 0 || button == -1 || button == u_int(args, 4))) {
      double now = zxv_now();
      int count = now - u_num(self, "lastTap") > u_num(self, "interval")
                      ? 0
                      : u_num(self, "tapCount");
      u_number(self, "tapCount", gdx_i32((double)count + 1));
      u_number(self, "lastTap", now);
      zxv_method3(self, "clicked", event, u_at(args, 1), u_at(args, 2));
    }
  }
  if (op == INPUT_UP) {
    u_set(self, "pressed", zxv_boolean(0));
    u_number(self, "pressedPointer", -1);
    u_number(self, "pressedButton", -1);
    if (cancelled) {
      u_set(self, "over", u_get(self, "cancelledOver"));
    }
    u_set(self, "cancelled", zxv_boolean(0));
  }
  return zxv_undefined();
}

enum {
  CLICK_CANCEL,
  CLICK_VISUAL,
  CLICK_SET_VISUAL,
  CLICK_INTERVAL,
  CLICK_OVER,
  CLICK_INSIDE,
  CLICK_INVALIDATE
};

static zx_value click_query(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == CLICK_CANCEL) {
    if (u_num(self, "pressedPointer") != -1 && !zxv_truth(u_get(self, "cancelled"))) {
      u_set(self, "cancelled", zxv_boolean(1));
      u_set(self, "cancelledOver", u_get(self, "over"));
      u_set(self, "over", zxv_boolean(0));
      u_set(self, "pressed", zxv_boolean(0));
    }
  } else if (op == CLICK_VISUAL) {
    if (zxv_truth(u_get(self, "pressed")) || u_num(self, "visualEnd") > zxv_now()) {
      return zxv_boolean(1);
    }
    u_number(self, "visualEnd", 0);
    return zxv_boolean(0);
  } else if (op == CLICK_SET_VISUAL) {
    click_visual(self, zxv_truth(u_at(args, 0)));
  } else if (op == CLICK_INTERVAL) {
    u_number(self, "interval", (float)u_at_number(args, 0) * 1000.0);
  } else if (op == CLICK_OVER) {
    if (!zxv_length(args)) {
      return zxv_boolean(zxv_truth(u_get(self, "over")) ||
                         zxv_truth(u_get(self, "pressed")));
    }
    return zxv_boolean(
        click_over(self, u_at(args, 0), u_at_number(args, 1), u_at_number(args, 2)));
  } else if (op == CLICK_INSIDE) {
    if (!zxv_length(args)) {
      return zxv_boolean(u_num(self, "touchDownX") != -1);
    }
    return zxv_boolean(click_inside(self, u_at_number(args, 0), u_at_number(args, 1)));
  } else {
    click_invalidate(self);
  }
  return zxv_undefined();
}

static void listener_share(zx_value methods, int kind) {
  static const char *const drags[] = {"cancel", "getDeltaX", "getDeltaY",
                                      "getDragDistance"};
  static const char *const clicks[] = {
      "cancel", "isVisualPressed", "setVisualPressed",   "setTapCountInterval",
      "isOver", "inTapSquare",     "invalidateTapSquare"};
  gdx_share_self(methods, "__sceneListener", scene_identity);
  gdx_share_self(methods, "handle", input_handle);
  gdx_identify(methods, SCENE_BASE "EventListener");
  gdx_identify(methods, SCENE_BASE "InputListener");
  for (int i = 0; i < u_count(input_methods); i++) {
    if (kind == INPUT_DRAG && i <= INPUT_MOVE) {
      gdx_share(methods, input_methods[i], drag_event, i, 0);
    } else if (kind == INPUT_CLICK &&
               (i <= INPUT_MOVE || i == INPUT_ENTER || i == INPUT_EXIT)) {
      gdx_share(methods, input_methods[i], click_event, i, 0);
    } else {
      input_share(methods, input_methods[i], i);
    }
  }
  if (kind == INPUT_BASE) {
    return;
  }
  scene_share_property(methods, "button", "getButton", "setButton", 1);
  scene_share_property(methods, "tapSquareSize", "getTapSquareSize", "setTapSquareSize",
                       0);
  scene_share_read(methods, "touchDownX", "getTouchDownX");
  scene_share_read(methods, "touchDownY", "getTouchDownY");
  if (kind == INPUT_DRAG) {
    gdx_identify(methods, SCENE_BASE "utils.DragListener");
    scene_share_read(methods, "stageTouchDownX", "getStageTouchDownX");
    scene_share_read(methods, "stageTouchDownY", "getStageTouchDownY");
    scene_share_read(methods, "dragging", "isDragging");
    scene_share_read(methods, "dragX", "getDragX");
    scene_share_read(methods, "dragY", "getDragY");
    scene_share_property(methods, "dragStartX", "getDragStartX", "setDragStartX", 0);
    scene_share_property(methods, "dragStartY", "getDragStartY", "setDragStartY", 0);
    for (int i = 0; i < u_count(drags); i++) {
      gdx_share(methods, drags[i], drag_query, i, 0);
    }
    input_share(methods, "dragStart", INPUT_UP);
    input_share(methods, "dragStop", INPUT_UP);
    input_share(methods, "drag", INPUT_UP);
    return;
  }
  gdx_identify(methods, SCENE_BASE "utils.ClickListener");
  scene_share_read(methods, "pressed", "isPressed");
  scene_share_read(methods, "pressedPointer", "getPressedPointer");
  scene_share_read(methods, "pressedButton", "getPressedButton");
  scene_share_property(methods, "tapCount", "getTapCount", "setTapCount", 1);
  for (int i = 0; i < u_count(clicks); i++) {
    gdx_share(methods, clicks[i], click_query, i, 0);
  }
  input_share(methods, "clicked", INPUT_UP);
}

static zx_value listener_new(zx_value binding, zx_value args) {
  int kind = u_int(binding, 1);
  zx_value self = zxv_object(), no = zxv_boolean(0), methods;
  if (gdx_class(self, "listener", kind, &methods)) {
    listener_share(methods, kind);
  }
  if (kind == INPUT_BASE) {
    return self;
  }
  click_invalidate(self);
  u_number(self, "pressedPointer", -1);
  u_number(self, "tapSquareSize", 14);
  u_number(self, "button", zxv_length(args) ? u_int(args, 0) : 0);
  if (kind == INPUT_DRAG) {
    drag_cancel(self);
    u_number(self, "stageTouchDownX", -1);
    u_number(self, "stageTouchDownY", -1);
    static const char *const keys[] = {"dragX",      "dragY",     "dragStartX",
                                       "dragStartY", "dragLastX", "dragLastY"};
    for (int i = 0; i < u_count(keys); i++) {
      u_number(self, keys[i], 0);
    }
  } else {
    u_set(self, "clickConstructor", u_get(u_at(binding, 0), "click"));
    u_number(self, "interval", 400);
    u_number(self, "visualEnd", 0);
    u_number(self, "lastTap", 0);
    u_number(self, "tapCount", 0);
    u_number(self, "pressedButton", -1);
    u_set(self, "pressed", no);
    u_set(self, "over", no);
    u_set(self, "cancelled", no);
  }
  return self;
}

static zx_value payload_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object();
  zx_value methods;
  if (gdx_class(self, "payload", 0, &methods)) {
    gdx_identify(methods, SCENE_BASE "utils.DragAndDrop.Payload");
    scene_share_property(methods, "object", "getObject", "setObject", 5);
    scene_share_property(methods, "dragActor", "getDragActor", "setDragActor", 7);
    scene_share_property(methods, "validDragActor", "getValidDragActor",
                         "setValidDragActor", 7);
    scene_share_property(methods, "invalidDragActor", "getInvalidDragActor",
                         "setInvalidDragActor", 7);
  }

  u_set(self, "object", zxv_null());
  u_set(self, "dragActor", zxv_null());
  u_set(self, "validDragActor", zxv_null());
  u_set(self, "invalidDragActor", zxv_null());

  return self;
}
#endif
