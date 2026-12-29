#ifndef GDX_SCENE_FIELD_INPUT_H
#define GDX_SCENE_FIELD_INPUT_H

static zx_value field_position(zx_value field) {
  zx_value v =
      zxv_call2(zxv_import("./gdx.c", "Vector2"), u_get(field, "x"), u_get(field, "y"));
  return zxv_method1(u_get(field, "parent"), "localToStageCoordinates", v);
}

static void field_find(zx_value current, zx_value actors, float x, float y, int up,
                       zx_value *best, float *bx, float *by) {
  for (int i = 0; i < u_num(actors, "size"); i++) {
    zx_value actor = scene_child(actors, i);
    if (zxv_truth(u_get(actor, "[[java:" SCENE_BASE "ui.TextField]]"))) {
      if (zxv_equal(actor, current) || zxv_truth(u_get(actor, "_disabled")) ||
          !zxv_truth(u_get(actor, "_traverse")) ||
          !zxv_truth(zxv_method0(actor, "ascendantsVisible"))) {
        continue;
      }
      zx_value pos = field_position(actor);
      float ax = u_num(pos, "x"), ay = u_num(pos, "y");
      int after = ay != y ? ay < y : ax > x;
      if (after == up) {
        continue;
      }
      int better = ay != *by ? ay > *by : ax < *bx;
      if (u_is_null(*best) || better != up) {
        *best = actor;
        *bx = ax;
        *by = ay;
      }
    } else if (!u_is_null(u_get(actor, "children"))) {
      field_find(current, u_get(actor, "children"), x, y, up, best, bx, by);
    }
  }
}

static zx_value field_next(zx_value self, zx_value args) {
  zx_value stage = u_get(self, "stage");
  if (u_is_null(stage)) {
    return zxv_null();
  }
  int up = zxv_truth(u_at(args, 0));
  zx_value current = self, actors = zxv_method0(stage, "getActors"),
           pos = field_position(current);
  float x = u_num(pos, "x"), y = u_num(pos, "y");
  for (;;) {
    zx_value best = zxv_null();
    float bx = 0, by = 0;
    field_find(current, actors, x, y, up, &best, &bx, &by);
    if (u_is_null(best)) {
      float edge = up ? -3.402823466e38f : 3.402823466e38f;
      field_find(current, actors, edge, edge, up, &best, &bx, &by);
    }
    if (u_is_null(best)) {
      return zxv_null();
    }
    if (zxv_truth(zxv_method1(stage, "setKeyboardFocus", best))) {
      zxv_method0(best, "selectAll");
      return best;
    }
    current = best;
    x = bx;
    y = by;
  }
}

static zx_value field_typed(zx_value self, zx_value args) {
  zx_value ch = u_at(args, 1);
  int c = zxv_value_type(ch) == ZXV_STRING ? zxv_char_code(ch, 0) : u_int(args, 1);
  if (zxv_truth(u_get(self, "_disabled")) ||
      (c < 32 && c != 8 && c != 9 && c != 10 && c != 13) ||
      !zxv_truth(zxv_method0(self, "hasKeyboardFocus"))) {
    return zxv_boolean(0);
  }
  if (c == 9 && zxv_truth(u_get(self, "_traverse"))) {
    if (u_is_null(zxv_method1(self, "next", zxv_boolean(selection_modifier(59, 60))))) {
      zx_value keyboard = u_get(self, "_keyboard");
      zxv_call_receiver(u_get(keyboard, "close"), keyboard, zxv_array());
    }
  } else {
    zx_value old = u_get(self, "_text"),
             data = zxv_method0(u_get(u_get(self, "_style"), "font"), "getData");
    int erase = c == 8 || c == 127, enter = c == 10 || c == 13,
        add = enter ? zxv_truth(u_get(self, "_multiline"))
                    : (!zxv_truth(u_get(self, "_onlyFont")) ||
                       zxv_truth(zxv_method1(data, "hasGlyph", zxv_number(c))));
    if (erase || add) {
      zx_value snapshot = field_snapshot(self);
      int cursor = u_num(self, "_cursor"),
          anchor =
              zxv_truth(u_get(self, "_selected")) ? u_num(self, "_anchor") : cursor,
          n = zxv_length(old), lo = cursor < anchor ? cursor : anchor,
          hi = cursor > anchor ? cursor : anchor, max = u_num(self, "_maxLength");
      if (!erase && (!field_accept(self, c) || (max > 0 && n - (hi - lo) >= max))) {
        return zxv_boolean(1);
      }
      if (erase && !zxv_truth(u_get(self, "_selected"))) {
        if (c == 8 && lo > 0) {
          lo--;
        } else if (c == 127 && hi < n) {
          hi++;
        }
      }
      zx_value text =
          zxv_concat(zxv_concat(field_slice(old, 0, lo),
                                erase ? zxv_string("") : zxv_char(enter ? 10 : c)),
                     field_slice(old, hi, n));
      u_set(self, "_selected", zxv_boolean(0));
      u_number(self, "_cursor", lo + !erase);
      if (!zxv_equal(text, old)) {
        if (field_change(self, text, 1)) {
          double now = zxv_now();
          if (now - 750 > u_num(self, "_lastTyped")) {
            field_store(self, snapshot);
          }
          u_number(self, "_lastTyped", now);
          field_clamp(self);
        } else {
          u_number(self, "_cursor", cursor);
          u_set(self, "_selected", u_get(snapshot, "selected"));
        }
      }
    }
  }
  zx_value listener = u_get(self, "_fieldListener");
  if (!u_is_null(listener)) {
    zxv_call_receiver(u_get(listener, "keyTyped"), listener,
                      zxv_list(self, zxv_number(c)));
  }
  return zxv_boolean(1);
}

static zx_value field_keys(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  if (zxv_truth(u_get(self, "_disabled"))) {
    return zxv_boolean(0);
  }
  if (u_int(binding, 1) == INPUT_KEY_UP) {
    return zxv_boolean(1);
  }
  if (!zxv_truth(zxv_method0(self, "hasKeyboardFocus"))) {
    return zxv_boolean(0);
  }
  int key = u_int(args, 1), ctrl = selection_modifier(129, 130),
      shift = selection_modifier(59, 60), handled = !ctrl;
  zx_value text = u_get(self, "_text");
  int n = zxv_length(text), old = u_num(self, "_cursor"), next = old;
  if (ctrl &&
      (key == 29 || key == 31 || key == 124 || key == 52 || key == 53 || key == 54)) {
    zx_value notify = u_get(self, "_notify");
    u_set(self, "_notify", zxv_boolean(1));
    if (key == 29) {
      zxv_method0(self, "selectAll");
    } else if (key == 31 || key == 124) {
      zxv_method0(self, "copy");
    } else if (key == 52) {
      zxv_method0(self, "cut");
    } else if (key == 53 || shift) {
      zxv_method0(self, "redo");
    } else {
      zxv_method0(self, "undo");
    }
    u_set(self, "_notify", notify);
    return zxv_boolean(1);
  }
  if (key == 21 || key == 22 || key == 3 || key == 123) {
    handled = 1;
    next = key == 3 ? 0 : key == 123 ? n : old + (key == 21 ? -1 : 1);
    if (shift) {
      if (!zxv_truth(u_get(self, "_selected"))) {
        u_number(self, "_anchor", old);
        u_set(self, "_selected", zxv_boolean(1));
      }
    } else {
      u_set(self, "_selected", zxv_boolean(0));
    }
    u_number(self, "_cursor", next < 0 ? 0 : next > n ? n : next);
  }
  return zxv_boolean(handled);
}

static int field_letter(zx_value self, float x) {
  field_display(self);
  zx_value pos = u_get(self, "_positions"), st = u_get(self, "_style"),
           data = zxv_method0(u_get(st, "font"), "getData");
  int n = zxv_length(pos), start = u_num(self, "_start");
  x -= u_num(self, "_textOffset") + u_num(self, "_fontOffset") -
       u_num(data, "cursorX") - u_at_number(pos, start < n ? start : n - 1);
  if (!u_is_null(field_background(self))) {
    x -= zxv_as_number(zxv_method0(u_get(st, "background"), "getLeftWidth"));
  }
  for (int i = 1; i < n; i++) {
    float right = u_at_number(pos, i);
    if (right > x) {
      return right - x <= x - u_at_number(pos, i - 1) ? i : i - 1;
    }
  }
  return n - 1;
}

static int field_word(int c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
         zxv_truth(field_digit(zxv_null(), zxv_list(zxv_null(), zxv_number(c))));
}

static zx_value field_clicked(zx_value self, zx_value args) {
  int taps = (int)u_num(u_get(self, "_inputListener"), "tapCount") % 4;
  if (!taps) {
    return zxv_method0(self, "clearSelection");
  }
  if (taps == 3) {
    return zxv_method0(self, "selectAll");
  }
  if (taps == 2) {
    zx_value text = u_get(self, "_text");
    int left = field_letter(self, u_at_number(args, 1)), right = left,
        n = zxv_length(text);
    if (left >= n) {
      right = 0;
    } else {
      while (left > 0 && field_word(zxv_char_code(text, left - 1))) {
        left--;
      }
      while (right < n && field_word(zxv_char_code(text, right))) {
        right++;
      }
    }
    return zxv_method2(self, "setSelection", zxv_number(left), zxv_number(right));
  }
  return zxv_undefined();
}

static zx_value field_pointer(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), listener = u_get(self, "_inputListener");
  int op = u_int(binding, 1);
  if (op == INPUT_UP && u_num(self, "_anchor") == u_num(self, "_cursor")) {
    u_set(self, "_selected", zxv_boolean(0));
  }
  zx_value result = click_event(zxv_list(listener, u_at(binding, 1)), args);
  if (op == INPUT_UP) {
    return result;
  }
  if (op == INPUT_DOWN) {
    if (!zxv_truth(result) || (!u_int(args, 3) && u_int(args, 4))) {
      return zxv_boolean(0);
    }
    if (zxv_truth(u_get(self, "_disabled"))) {
      return result;
    }
  }
  u_number(self, "_cursor", field_letter(self, u_at_number(args, 1)));
  u_number(self, "_blinkStart", zxv_now());
  if (op == INPUT_DOWN) {
    u_set(self, "_anchor", u_get(self, "_cursor"));
    zx_value stage = u_get(self, "stage"), keyboard = u_get(self, "_keyboard");
    if (!u_is_null(stage)) {
      zxv_method1(stage, "setKeyboardFocus", self);
    }
    zxv_call_receiver(u_get(keyboard, "show"), keyboard, zxv_list(self));
    u_set(self, "_selected", zxv_boolean(1));
  }
  return result;
}

static void field_input(zx_value self, zx_value click) {
  zx_value listener = zxv_call0(click);
  u_set(self, "_inputListener", listener);
  scene_read(self, "_inputListener", "getDefaultInputListener");
  u_set(self, "_fieldListener", zxv_null());
  u_number(self, "_lastTyped", -1000);
  u_set(
      self, "setTextFieldListener",
      zxv_bind(scene_set, zxv_list(self, zxv_string("_fieldListener"), zxv_number(5))));
  u_set(self, "next", zxv_bind(field_next, self));
  u_set(listener, "clicked", zxv_bind(field_clicked, self));
  u_set(listener, "touchDown", u_bind(field_pointer, self, INPUT_DOWN, 0));
  u_set(listener, "touchUp", u_bind(field_pointer, self, INPUT_UP, 0));
  u_set(listener, "touchDragged", u_bind(field_pointer, self, INPUT_MOVE, 0));
  u_set(listener, "keyDown", u_bind(field_keys, self, INPUT_KEY_DOWN, 0));
  u_set(listener, "keyUp", u_bind(field_keys, self, INPUT_KEY_UP, 0));
  u_set(listener, "keyTyped", zxv_bind(field_typed, self));
  zxv_method1(self, "addListener", listener);
}
#endif
