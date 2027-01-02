#ifndef GDX_SCENE_FIELD_INPUT_H
#define GDX_SCENE_FIELD_INPUT_H
#define FIELD_LISTENER SCENE_BASE "ui.TextField.TextFieldClickListener"
#define AREA_LISTENER SCENE_BASE "ui.TextArea.TextAreaListener"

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

/* ---- The input listener ----
 * Its protected methods are shared as those of actors are. */
enum {
  LISTENER_CURSOR,
  LISTENER_HOME,
  LISTENER_END,
  LISTENER_REPEAT,
  LISTENER_TRAVERSE
};

static zx_value field_listener_hooks, area_listener_hooks;

static zx_value listener_ask(zx_value listener, int method, zx_value args) {
  return hook_call(listener, field_listener_hooks, method, args);
}

static zx_value listener_field(zx_value args) {
  return u_get(hook_self(args), "_field");
}

static zx_value listener_cursor(zx_value unused, zx_value args) {
  zx_value self = listener_field(args);
  u_set(self, "cursor", field_ask(self, FIELD_LETTER, zxv_list(u_at(args, 1))));
  field_blink(self);
  return zxv_undefined();
}

static zx_value listener_home(zx_value unused, zx_value args) {
  u_number(listener_field(args), "cursor", 0);
  return zxv_undefined();
}

static zx_value listener_end(zx_value unused, zx_value args) {
  zx_value self = listener_field(args);
  u_number(self, "cursor", field_length(self));
  return zxv_undefined();
}

/* Holding a key repeats it until the key goes up or the focus moves. */
static zx_value field_repeat(zx_value self, zx_value args) {
  if (u_is_null(u_get(self, "stage"))) {
    field_cancel(u_get(self, "_repeat"));
    return zxv_undefined();
  }
  return zxv_method2(u_get(self, "_inputListener"), "keyDown", zxv_null(),
                     u_get(self, "_repeatKey"));
}

static zx_value listener_repeat(zx_value unused, zx_value args) {
  zx_value self = listener_field(args), task = u_get(self, "_repeat"),
           ctor = u_get(self, "_class"), key = u_at(args, 1);
  if (u_is_null(task)) {
    task = field_task(self, zxv_bind(field_repeat, self));
    u_set(self, "_repeat", task);
  } else if (zxv_truth(zxv_method0(task, "isScheduled")) &&
             zxv_equal(u_get(self, "_repeatKey"), key)) {
    return zxv_undefined();
  }
  u_set(self, "_repeatKey", key);
  zxv_method0(task, "cancel");
  field_schedule(task, u_get(ctor, "keyRepeatInitialTime"),
                 u_get(ctor, "keyRepeatTime"));
  return zxv_undefined();
}

static zx_value listener_traverse(zx_value unused, zx_value args) {
  int code = u_int(args, 1);
  return zxv_boolean(zxv_truth(u_get(listener_field(args), "_traverse")) &&
                     (code == 9 || (ui_is_mobile && (code == 10 || code == 13))));
}

static zx_value area_traverse(zx_value unused, zx_value args) {
  return zxv_boolean(zxv_truth(u_get(listener_field(args), "_traverse")) &&
                     u_int(args, 1) == 9);
}

/* Finds the line of the pointer first. */
static zx_value area_cursor(zx_value unused, zx_value args) {
  zx_value self = listener_field(args),
           back = u_get(u_get(self, "_style"), "background");
  float top = label_edge(back, "getTopHeight"), x = u_at_number(args, 1),
        y = (float)u_at_number(args, 2) - top,
        height = (float)zxv_as_number(zxv_method0(self, "getHeight")) - top;
  x = fmaxf(0, x - label_edge(back, "getLeftWidth"));
  int line = gdx_to_int(floorf((height - y) / area_line_height(self))) +
             (int)u_num(self, "_firstLine"),
      last = area_count(self) - 1;
  line = line > last ? last : line;
  u_number(self, "_moveOffset", -1);
  u_number(self, "_line", line > 0 ? line : 0);
  listener_cursor(unused, zxv_list(u_at(args, 0), zxv_number(x), zxv_number(y)));
  area_show(self);
  return zxv_undefined();
}

/* Home and End stay on the line unless they jump. */
static zx_value area_home(zx_value unused, zx_value args) {
  zx_value self = listener_field(args);
  int at = (int)u_num(self, "_line") * 2;
  if (zxv_truth(u_at(args, 1))) {
    u_number(self, "cursor", 0);
  } else if (at < area_size(self)) {
    u_number(self, "cursor", area_at(self, at));
  }
  return zxv_undefined();
}

static zx_value area_end(zx_value unused, zx_value args) {
  zx_value self = listener_field(args);
  int line = u_num(self, "_line");
  if (zxv_truth(u_at(args, 1)) || line >= area_count(self)) {
    u_number(self, "cursor", field_length(self));
  } else if (line * 2 + 1 < area_size(self)) {
    u_number(self, "cursor", area_at(self, line * 2 + 1));
  }
  return zxv_undefined();
}

/* The first character whose middle is right of X. */
static zx_value field_letter(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), style = u_get(self, "_style"),
           items = u_get(u_get(self, "glyphPositions"), "items");
  int count = u_num(u_get(self, "glyphPositions"), "size");
  float x = (float)u_at_number(args, 1) -
            ((float)u_num(self, "textOffset") + (float)u_num(self, "fontOffset") -
             (float)u_num(field_font_data(self), "cursorX") -
             field_x(self, u_num(self, "visibleTextStart")));
  if (!u_is_null(field_ask(self, FIELD_BACKGROUND, zxv_array()))) {
    x -= (float)zxv_as_number(zxv_method0(u_get(style, "background"), "getLeftWidth"));
  }
  for (int i = 1; i < count; i++) {
    float right = u_at_number(items, i);
    if (right > x) {
      return zxv_number(right - x <= x - (float)u_at_number(items, i - 1) ? i : i - 1);
    }
  }
  return zxv_number(count - 1);
}

/* ---- Keys ---- */

enum {
  KEY_HOME = 3,
  KEY_UP = 19,
  KEY_DOWN = 20,
  KEY_LEFT = 21,
  KEY_RIGHT = 22,
  KEY_A = 29,
  KEY_C = 31,
  KEY_V = 50,
  KEY_X = 52,
  KEY_Y = 53,
  KEY_Z = 54,
  KEY_COMMAND = 63,
  KEY_DELETE = 112,
  KEY_END = 123,
  KEY_INSERT = 124
};

/* Returns whether the key changed the text. */
static int field_edit(zx_value self, int c, int *ignored) {
  zx_value state = field_state(self), old = u_get(self, "text"), text = old;
  int enter = c == 10 || c == 13, remove = c == 8 || c == 127,
      selected = zxv_truth(u_get(self, "hasSelection")), cursor = u_num(self, "cursor"),
      count = zxv_length(old);
  if (remove && !selected) {
    int from = c == 8 ? cursor - 1 : cursor;
    if (from >= 0 && from < count) {
      text = zxv_concat(field_slice(old, 0, from), field_slice(old, from + 1, count));
      u_number(self, "cursor", from);
      if (c == 8) {
        u_number(self, "_renderOffset", 0);
      }
    }
    u_set(self, "text", text);
  } else {
    if (!remove) {
      int gap = selected ? cursor - (int)u_num(self, "selectionStart") : 0;
      *ignored = (!enter && field_filters(self, c)) ||
                 !field_fits(self, count - (gap < 0 ? -gap : gap));
      if (*ignored) {
        return 0;
      }
    }
    if (selected) {
      cursor = field_delete(self, 0);
      u_number(self, "cursor", cursor);
    }
    if (!remove) {
      u_number(self, "cursor", cursor + 1);
      u_set(self, "text",
            field_insert(u_get(self, "text"), cursor, zxv_char(enter ? 10 : c)));
    }
    text = u_get(self, "text");
  }
  if (zxv_equal(text, old)) {
    return 0;
  }
  if (!field_change(self, old, text)) {
    field_restore(self, state);
    return 0;
  }
  double now = zxv_now();
  if (now - 750 > u_num(self, "_lastTyped")) {
    undo_store(self, state);
  }
  u_number(self, "_lastTyped", now);
  field_ask(self, FIELD_DISPLAY, zxv_array());
  return 1;
}

static zx_value listener_typed(zx_value listener, zx_value args) {
  zx_value self = u_get(listener, "_field"), ch = u_at(args, 1);
  int c = zxv_is_string(ch) ? zxv_char_code(ch, 0) : u_int(args, 1), ignored = 0;
  if (zxv_truth(u_get(self, "_disabled")) ||
      (c < 32 && c != 8 && c != 9 && c != 10 && c != 13) ||
      !zxv_truth(zxv_method0(self, "hasKeyboardFocus"))) {
    return zxv_boolean(0);
  }
  if (ui_is_mac && selection_modifier(KEY_COMMAND, KEY_COMMAND)) {
    return zxv_boolean(1);
  }
  if (zxv_truth(listener_ask(listener, LISTENER_TRAVERSE, zxv_list(zxv_number(c))))) {
    if (u_is_null(zxv_method1(self, "next", zxv_boolean(selection_modifier(59, 60))))) {
      zx_value keyboard = u_get(self, "_keyboard");
      zxv_call_receiver(u_get(keyboard, "close"), keyboard, zxv_array());
    }
  } else if (c == 8 || c == 127 ||
             (c == 10 || c == 13
                  ? zxv_truth(u_get(self, "writeEnters"))
                  : !zxv_truth(u_get(self, "_onlyFont")) ||
                        zxv_truth(zxv_method1(field_font_data(self), "hasGlyph",
                                              zxv_number(c))))) {
    field_edit(self, c, &ignored);
  }
  zx_value told = u_get(self, "_fieldListener");
  if (!ignored && !u_is_null(told)) {
    zxv_call_receiver(u_get(told, "keyTyped"), told, zxv_list(self, zxv_number(c)));
  }
  return zxv_boolean(1);
}

static zx_value field_clip(zx_value self) {
  zx_value clip = u_get(self, "_clipboard");
  return zxv_call_receiver(u_get(clip, "getContents"), clip, zxv_array());
}

/* Keys with Control. Returns whether the key is done. */
static int field_command(zx_value self, int key) {
  if (key == KEY_C || key == KEY_INSERT) {
    zxv_method0(self, "copy");
  } else if (key == KEY_X) {
    field_cut(self, 1);
  } else if (key == KEY_A) {
    zxv_method0(self, "selectAll");
  } else if (key == KEY_Z || key == KEY_Y) {
    field_travel(self, key == KEY_Y || selection_modifier(59, 60), 1);
  } else {
    return 0;
  }
  return 1;
}

static int field_key(zx_value self, zx_value listener, int key) {
  if (zxv_truth(u_get(self, "_disabled"))) {
    return 0;
  }
  field_blink(self);
  if (!zxv_truth(zxv_method0(self, "hasKeyboardFocus"))) {
    return 0;
  }
  int ctrl = selection_modifier(129, 130), handled = !ctrl, repeat = 0;
  zx_value jump = zxv_boolean(ctrl && !zxv_truth(u_get(self, "_password")));
  if (ctrl && key == KEY_V) {
    field_paste(self, field_clip(self), 1);
    handled = repeat = 1;
  } else if (ctrl && field_command(self, key)) {
    return 1;
  }
  int shift = selection_modifier(59, 60), old = u_num(self, "cursor");
  if (shift && key == KEY_INSERT) {
    field_paste(self, field_clip(self), 1);
  } else if (shift && key == KEY_DELETE) {
    field_cut(self, 1);
  } else if (key == KEY_LEFT || key == KEY_RIGHT || key == KEY_HOME || key == KEY_END) {
    if (key == KEY_LEFT || key == KEY_RIGHT) {
      field_ask(self, FIELD_MOVE, zxv_list(zxv_boolean(key == KEY_RIGHT), jump));
      repeat = 1;
    } else {
      listener_ask(listener, key == KEY_HOME ? LISTENER_HOME : LISTENER_END,
                   zxv_list(jump));
    }
    handled = 1;
    if (!shift) {
      zxv_method0(self, "clearSelection");
    } else if (!zxv_truth(u_get(self, "hasSelection"))) {
      u_number(self, "selectionStart", old);
      u_set(self, "hasSelection", zxv_boolean(1));
    }
  }
  field_limit(self, "cursor", 0, field_length(self));
  if (repeat) {
    listener_ask(listener, LISTENER_REPEAT, zxv_list(zxv_number(key)));
  }
  return handled;
}

static int area_key(zx_value self, zx_value listener, int key) {
  if (key != KEY_UP && key != KEY_DOWN) {
    u_number(self, "_moveOffset", -1);
    area_show(self);
    return 1;
  }
  if (!selection_modifier(59, 60)) {
    zxv_method0(self, "clearSelection");
  } else if (!zxv_truth(u_get(self, "hasSelection"))) {
    u_set(self, "selectionStart", u_get(self, "cursor"));
    u_set(self, "hasSelection", zxv_boolean(1));
  }
  zxv_method1(self, "moveCursorLine",
              zxv_number((int)u_num(self, "_line") + (key == KEY_DOWN ? 1 : -1)));
  listener_ask(listener, LISTENER_REPEAT, zxv_list(zxv_number(key)));
  area_show(self);
  return 1;
}

static zx_value listener_keys(zx_value binding, zx_value args) {
  zx_value listener = u_at(binding, 0), self = u_get(listener, "_field");
  if (u_int(binding, 1) == INPUT_KEY_UP) {
    if (zxv_truth(u_get(self, "_disabled"))) {
      return zxv_boolean(0);
    }
    field_cancel(u_get(self, "_repeat"));
    return zxv_boolean(1);
  }
  int key = u_int(args, 1), handled = field_key(self, listener, key);
  if (zxv_truth(u_get(listener, "_area")) &&
      zxv_truth(zxv_method0(self, "hasKeyboardFocus"))) {
    handled = area_key(self, listener, key);
  }
  return zxv_boolean(handled);
}

/* ---- Pointers ---- */

static zx_value listener_clicked(zx_value listener, zx_value args) {
  zx_value self = u_get(listener, "_field");
  int taps = zxv_as_number(zxv_method0(listener, "getTapCount"));
  if (taps % 4 == 0) {
    return zxv_method0(self, "clearSelection");
  }
  if (taps % 4 == 2) {
    zx_value at = field_ask(self, FIELD_LETTER, zxv_list(u_at(args, 1))),
             word = field_ask(self, FIELD_WORD, zxv_list(at));
    return zxv_method2(self, "setSelection", u_at(word, 0), u_at(word, 1));
  }
  return taps % 4 == 3 ? zxv_method0(self, "selectAll") : zxv_undefined();
}

static zx_value listener_pointer(zx_value binding, zx_value args) {
  zx_value listener = u_at(binding, 0), self = u_get(listener, "_field");
  int op = u_int(binding, 1);
  if (op == INPUT_UP && u_num(self, "selectionStart") == u_num(self, "cursor")) {
    u_set(self, "hasSelection", zxv_boolean(0));
  }
  zx_value result = click_event(binding, args);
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
  listener_ask(listener, LISTENER_CURSOR, zxv_list(u_at(args, 1), u_at(args, 2)));
  if (op == INPUT_DOWN) {
    u_set(self, "selectionStart", u_get(self, "cursor"));
    zx_value stage = u_get(self, "stage"), keyboard = u_get(self, "_keyboard");
    if (!u_is_null(stage)) {
      zxv_method1(stage, "setKeyboardFocus", self);
    }
    zxv_call_receiver(u_get(keyboard, "show"), keyboard, zxv_list(self));
    u_set(self, "hasSelection", zxv_boolean(1));
  }
  return result;
}

static zx_value area_typed(zx_value listener, zx_value args) {
  zx_value result = listener_typed(listener, args);
  area_show(u_get(listener, "_field"));
  return result;
}

/* The listener belongs to the field that it is made for. */
static zx_value field_listener_new(zx_value binding, zx_value args) {
  zx_value listener = zxv_call0(u_at(binding, 0));
  int area = u_int(binding, 1);
  u_set(listener, "_field", u_at(args, 0));
  u_set(listener, "_area", zxv_boolean(area));

  zx_value methods;
  if (gdx_class(listener, "field_listener", 0, &methods)) {
    static const int pointers[] = {INPUT_DOWN, INPUT_UP, INPUT_MOVE};
    gdx_share_self(methods, "clicked", listener_clicked);
    for (int i = 0; i < u_count(pointers); i++) {
      gdx_share(methods, input_methods[pointers[i]], listener_pointer, pointers[i], 0);
    }
    gdx_share(methods, "keyDown", listener_keys, INPUT_KEY_DOWN, 0);
    gdx_share(methods, "keyUp", listener_keys, INPUT_KEY_UP, 0);
    gdx_identify(methods, FIELD_LISTENER);
    hook_share(methods, field_listener_hooks);
  }

  u_set(listener, "keyTyped",
        area ? zxv_bind(area_typed, listener) : zxv_bind(listener_typed, listener));

  if (area) {
    hook_share(listener, area_listener_hooks);
    gdx_identify(listener, AREA_LISTENER);
  }
  return listener;
}

static zx_value field_create_listener(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  return field_listener_new(zxv_list(u_get(self, "_click"), zxv_number(0)),
                            zxv_list(self));
}

static zx_value area_create_listener(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  return field_listener_new(zxv_list(u_get(self, "_click"), zxv_number(1)),
                            zxv_list(self));
}

static void field_input_init(zx_value self) {
  static const char *const nothing[] = {"_inputListener", "_fieldListener", "_repeat",
                                        "_repeatKey"};
  for (int i = 0; i < u_count(nothing); i++) {
    u_set(self, nothing[i], zxv_null());
  }

  zx_value methods;
  if (gdx_class(self, "field_input_init", 0, &methods)) {
    gdx_share_self(methods, "next", field_next);
    scene_share_read(methods, "_inputListener", "getDefaultInputListener");
    scene_share_set(methods, "_fieldListener", "setTextFieldListener", 5);
  }
}
#endif
