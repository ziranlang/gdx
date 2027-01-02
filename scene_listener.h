#ifndef GDX_SCENE_LISTENER_H
#define GDX_SCENE_LISTENER_H

enum { INPUT_BASE, INPUT_DRAG, INPUT_CLICK };

/* Ordinals follow the InputEvent.Type enum in scene_event.h. */
enum {
  INPUT_DOWN,
  INPUT_UP,
  INPUT_MOVE,
  INPUT_MOUSE,
  INPUT_ENTER,
  INPUT_EXIT,
  INPUT_SCROLL,
  INPUT_KEY_DOWN,
  INPUT_KEY_UP,
  INPUT_KEY_TYPED
};

static const char *input_methods[] = {
    "touchDown", "touchUp",  "touchDragged", "mouseMoved", "enter",
    "exit",      "scrolled", "keyDown",      "keyUp",      "keyTyped"};

static zx_value input_handle(zx_value self, zx_value args) {
  zx_value event = u_at(args, 0);
  if (u_is_null(event) || u_is_undefined(u_get(event, "toCoordinates"))) {
    return zxv_boolean(0);
  }
  zx_value type = zxv_method0(event, "getType");
  if (u_is_null(type)) {
    contract_error("NullPointerException");
  }
  int op = zxv_as_number(zxv_method0(type, "ordinal"));
  if (op < 0 || op >= u_count(input_methods)) {
    contract_error("IllegalArgumentException");
  }
  if (op >= INPUT_KEY_DOWN) {
    return gdx_invoke(self, input_methods[op],
                      zxv_list(event, op == INPUT_KEY_TYPED
                                          ? zxv_method0(event, "getCharacter")
                                          : zxv_method0(event, "getKeyCode")));
  }
  zx_value actor = zxv_method0(event, "getListenerActor");
  if (u_is_null(actor)) {
    contract_error("NullPointerException");
  }
  zx_value point = zxv_call0(zxv_import("./gdx.c", "Vector2"));
  zxv_method2(event, "toCoordinates", actor, point);
  zx_value call = zxv_list(event, u_get(point, "x"), u_get(point, "y"));
  if (op == INPUT_SCROLL) {
    u_push(call, zxv_method0(event, "getScrollAmountX"));
    u_push(call, zxv_method0(event, "getScrollAmountY"));
  } else if (op != INPUT_MOUSE) {
    u_push(call, zxv_method0(event, "getPointer"));
    if (op == INPUT_DOWN || op == INPUT_UP) {
      u_push(call, zxv_method0(event, "getButton"));
    }
    if (op == INPUT_ENTER || op == INPUT_EXIT) {
      u_push(call, zxv_method0(event, "getRelatedActor"));
    }
  }
  zx_value result = gdx_invoke(self, input_methods[op], call);
  if (op == INPUT_DOWN && zxv_truth(result) &&
      zxv_truth(zxv_method0(event, "getTouchFocus"))) {
    zx_value stage = u_get(event, "stage");
    if (u_is_null(stage)) {
      contract_error("NullPointerException");
    }
    gdx_invoke(stage, "addTouchFocus",
               zxv_list(self, actor, zxv_method0(event, "getTarget"), u_at(call, 3),
                        u_at(call, 4)));
  }
  if (op == INPUT_MOVE || op == INPUT_UP) {
    return zxv_boolean(1);
  }
  if (op == INPUT_ENTER || op == INPUT_EXIT) {
    return zxv_boolean(0);
  }
  return result;
}

static zx_value input_default(zx_value binding, zx_value args) {
  int op = zxv_as_number(binding);
  return op == INPUT_DOWN || op == INPUT_MOUSE || op >= INPUT_SCROLL ? zxv_boolean(0)
                                                                     : zxv_undefined();
}

static zx_value input_nothing(zx_value binding, zx_value args) {
  return input_default(u_at(binding, 1), args);
}

/* A method of a listener that does nothing until a program replaces it. */
static void input_share(zx_value methods, const char *name, int op) {
  gdx_share(methods, name, input_nothing, op, 0);
}

static void drag_cancel(zx_value self) {
  u_set(self, "dragging", zxv_boolean(0));
  u_number(self, "pressedPointer", -1);
}

static zx_value drag_event(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), e = u_at(args, 0);
  int op = u_int(binding, 1), pointer = u_int(args, 3),
      pressed = u_num(self, "pressedPointer"), button = u_num(self, "button");
  float x = u_at_number(args, 1), y = u_at_number(args, 2);
  if (op == INPUT_DOWN) {
    if (pressed != -1 || (!pointer && button != -1 && u_int(args, 4) != button)) {
      return zxv_boolean(0);
    }
    u_number(self, "pressedPointer", pointer);
    u_number(self, "touchDownX", x);
    u_number(self, "touchDownY", y);
    if (u_is_null(e)) {
      contract_error("NullPointerException");
    }
    u_set(self, "stageTouchDownX", zxv_method0(e, "getStageX"));
    u_set(self, "stageTouchDownY", zxv_method0(e, "getStageY"));
    return zxv_boolean(1);
  }
  if (pressed != pointer) {
    return zxv_undefined();
  }
  if (op == INPUT_UP) {
    if (button == -1 || u_int(args, 4) == button) {
      if (zxv_truth(u_get(self, "dragging"))) {
        gdx_invoke(self, "dragStop",
                   zxv_list(e, u_at(args, 1), u_at(args, 2), u_at(args, 3)));
      }
      drag_cancel(self);
    }
    return zxv_undefined();
  }
  float size = u_num(self, "tapSquareSize");
  if (!zxv_truth(u_get(self, "dragging")) &&
      (fabs((float)u_num(self, "touchDownX") - x) > size ||
       fabs((float)u_num(self, "touchDownY") - y) > size)) {
    u_set(self, "dragging", zxv_boolean(1));
    u_number(self, "dragStartX", x);
    u_number(self, "dragStartY", y);
    gdx_invoke(self, "dragStart", args);
    u_number(self, "dragX", x);
    u_number(self, "dragY", y);
  }
  if (zxv_truth(u_get(self, "dragging"))) {
    u_set(self, "dragLastX", u_get(self, "dragX"));
    u_set(self, "dragLastY", u_get(self, "dragY"));
    u_number(self, "dragX", x);
    u_number(self, "dragY", y);
    gdx_invoke(self, "drag", args);
  }
  return zxv_undefined();
}

static zx_value drag_query(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (!op) {
    drag_cancel(self);
    return zxv_undefined();
  }
  if (op == 1) {
    return zxv_number((float)u_num(self, "dragX") - (float)u_num(self, "dragLastX"));
  }
  if (op == 2) {
    return zxv_number((float)u_num(self, "dragY") - (float)u_num(self, "dragLastY"));
  }
  float x = (float)u_num(self, "dragX") - (float)u_num(self, "dragStartX"),
        y = (float)u_num(self, "dragY") - (float)u_num(self, "dragStartY");
  return zxv_number((float)sqrt(x * x + y * y));
}
#endif
