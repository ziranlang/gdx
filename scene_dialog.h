#ifndef GDX_SCENE_DIALOG_H
#define GDX_SCENE_DIALOG_H

enum { DG_TEXT, DG_BUTTON, DG_SHOW, DG_HIDE, DG_OBJECT, DG_KEY, DG_CANCEL, DG_RESULT };

static zx_value dialog_values(zx_value self, zx_value actor) {
  zx_value values = u_get(self, "_values");
  for (int i = 0; i < zxv_length(values); i++) {
    if (zxv_equal(u_at(u_at(values, i), 0), actor)) {
      return u_at(values, i);
    }
  }
  return zxv_null();
}

static void dialog_assign(zx_value self, zx_value actor, zx_value object) {
  zx_value entry = dialog_values(self, actor),
           value = u_is_undefined(object) ? zxv_null() : object;
  if (u_is_null(entry)) {
    u_push(u_get(self, "_values"), zxv_list(actor, value));
  } else {
    zxv_set(entry, zxv_number(1), value);
  }
}

static zx_value dialog_skin(zx_value self, const char *type) {
  zx_value skin = u_get(self, "_dialogSkin");
  if (u_is_null(skin)) {
    zxv_throw(zxv_record("name", zxv_string("IllegalStateException"), "message",
                         zxv_string("This method may only be used if the dialog was "
                                    "constructed with a Skin.")));
  }
  return skin_lookup(skin, zxv_string("default"), zxv_string(type), 1);
}

/* The result callback can call cancel() to keep the dialog open once. */
static void dialog_finish(zx_value self, zx_value object) {
  zxv_method1(self, "result", object);
  if (!zxv_truth(u_get(self, "_cancelHide"))) {
    zxv_method0(self, "hide");
  }
  u_set(self, "_cancelHide", zxv_boolean(0));
}

static zx_value dialog_chosen(zx_value self, zx_value args) {
  zx_value event = u_at(args, 0), buttons = u_get(self, "_buttonTable");
  if (!zxv_truth(u_get(event, "[[java:com.badlogic.gdx.scenes.scene2d.utils."
                              "ChangeListener.ChangeEvent]]"))) {
    return zxv_boolean(0);
  }
  zx_value actor = zxv_method0(event, "getTarget");
  if (!u_is_null(dialog_values(self, actor))) {
    while (!zxv_equal(u_get(actor, "parent"), buttons)) {
      actor = u_get(actor, "parent");
    }
    zx_value entry = dialog_values(self, actor);
    dialog_finish(self, u_is_null(entry) ? entry : u_at(entry, 1));
  }
  return zxv_boolean(0);
}

/* A modal dialog on top keeps focus unless it returns to the actor that had it
 * before the dialog was shown. */
static zx_value dialog_focus(zx_value self, zx_value args) {
  zx_value event = u_at(args, 0), stage = u_get(self, "stage");
  if (!zxv_truth(u_get(event, "[[java:" FOCUS_EVENT "]]")) ||
      zxv_truth(u_get(event, "focused")) || !zxv_truth(u_get(self, "_modal")) ||
      u_is_null(stage)) {
    return zxv_boolean(0);
  }
  zx_value children = u_get(zxv_method0(stage, "getRoot"), "children"),
           next = u_get(event, "relatedActor");
  if (u_num(children, "size") > 0 && zxv_equal(zxv_method0(children, "peek"), self) &&
      !u_is_null(next) && !zxv_truth(zxv_method1(next, "isDescendantOf", self)) &&
      !zxv_equal(next, u_get(self, "_keyboard")) &&
      !zxv_equal(next, u_get(self, "_scroll"))) {
    zxv_method0(event, "cancel");
  }
  return zxv_boolean(0);
}

static zx_value dialog_stage(zx_value unused, zx_value args) {
  zx_value self = hook_self(args);
  gdx_invoke(self, u_is_null(u_at(args, 1)) ? "addListener" : "removeListener",
             zxv_list(u_get(self, "_focusListener")));
  return actor_enter(unused, args);
}

static zx_value dialog_ignore(zx_value unused, zx_value args) {
  zxv_method0(u_at(args, 0), "cancel");
  return zxv_boolean(0);
}

static const char *const dialog_focuses[] = {"_keyboard", "_scroll"};
static const char *const dialog_getters[] = {"getKeyboardFocus", "getScrollFocus"};
static const char *const dialog_setters[] = {"setKeyboardFocus", "setScrollFocus"};

static zx_value dialog_fade(zx_value self, const char *name) {
  return gdx_invoke(u_get(self, "_actions"), name,
                    zxv_list(zxv_number(0.4f),
                             u_get(zxv_import("./math.c", "Interpolation"), "fade")));
}

static void dialog_show(zx_value self, zx_value args) {
  zx_value stage = u_at(args, 0), action = u_at(args, 1),
           actions = u_get(self, "_actions");
  int plain = zxv_length(args) < 2 || u_is_undefined(action);
  if (plain) {
    action =
        zxv_method2(actions, "sequence", zxv_method1(actions, "alpha", zxv_number(0)),
                    dialog_fade(self, "fadeIn"));
  }
  zxv_method0(self, "clearActions");
  zxv_method1(self, "removeCaptureListener", u_get(self, "ignoreTouchDown"));
  for (int i = 0; i < 2; i++) {
    zx_value actor = gdx_invoke(stage, dialog_getters[i], zxv_array());
    int outside =
        !u_is_null(actor) && !zxv_truth(zxv_method1(actor, "isDescendantOf", self));
    u_set(self, dialog_focuses[i], outside ? actor : zxv_null());
  }
  zxv_method1(stage, "addActor", self);
  zxv_method0(self, "pack");
  zxv_method0(stage, "cancelTouchFocus");
  zxv_method1(stage, "setKeyboardFocus", self);
  zxv_method1(stage, "setScrollFocus", self);
  if (!u_is_null(action)) {
    zxv_method1(self, "addAction", action);
  }
  if (plain) {
    float width = zxv_as_number(zxv_method0(stage, "getWidth")),
          height = zxv_as_number(zxv_method0(stage, "getHeight"));
    zxv_method2(self, "setPosition",
                zxv_number(window_round((width - (float)u_num(self, "_width")) / 2)),
                zxv_number(window_round((height - (float)u_num(self, "_height")) / 2)));
  }
}

static void dialog_hide(zx_value self, zx_value args) {
  zx_value stage = u_get(self, "stage"), actions = u_get(self, "_actions"),
           action = u_at(args, 0);
  if (!zxv_length(args) || u_is_undefined(action)) {
    action = dialog_fade(self, "fadeOut");
  }
  if (!u_is_null(stage)) {
    zxv_method1(self, "removeListener", u_get(self, "_focusListener"));
    for (int i = 0; i < 2; i++) {
      zx_value old = u_get(self, dialog_focuses[i]),
               actor = gdx_invoke(stage, dialog_getters[i], zxv_array());
      if (!u_is_null(old) && u_is_null(u_get(old, "stage"))) {
        old = zxv_null();
        u_set(self, dialog_focuses[i], old);
      }
      if (u_is_null(actor) || zxv_truth(zxv_method1(actor, "isDescendantOf", self))) {
        gdx_invoke(stage, dialog_setters[i], zxv_list(old));
      }
    }
  }
  if (u_is_null(action)) {
    zxv_method0(self, "remove");
    return;
  }
  zx_value ignore = u_get(self, "ignoreTouchDown");
  zxv_method1(self, "addCaptureListener", ignore);
  zxv_method1(
      self, "addAction",
      zxv_method3(actions, "sequence", action,
                  zxv_method2(actions, "removeListener", ignore, zxv_boolean(1)),
                  zxv_method0(actions, "removeActor")));
}

static zx_value dialog_task(zx_value binding, zx_value args) {
  dialog_finish(u_at(binding, 0), u_at(binding, 1));
  return zxv_undefined();
}

static zx_value dialog_key(zx_value binding, zx_value args) {
  if (u_int(args, 1) == u_int(binding, 1)) {
    zx_value app = u_get(zxv_import("./game.c", "Gdx"), "app"),
             task = zxv_bind(dialog_task, zxv_list(u_at(binding, 0), u_at(binding, 2)));
    zxv_method1(app, "postRunnable", zxv_record("run", task));
  }
  return zxv_boolean(0);
}

static int dialog_actor(zx_value value) {
  return !u_is_null(value) && !u_is_undefined(value) &&
         zxv_value_type(value) != ZXV_STRING &&
         u_is_function(u_get(value, "__sceneActor"));
}

static zx_value dialog_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  int op = u_int(binding, 1);
  if (op == DG_TEXT) {
    if (!dialog_actor(first)) {
      if (u_is_undefined(second)) {
        second = dialog_skin(self, LABEL_STYLE);
      }
      first = zxv_method2(self, "_labels", first, second);
    }
    zxv_method1(u_get(self, "_contentTable"), "add", first);
  } else if (op == DG_BUTTON) {
    if (!dialog_actor(first)) {
      zx_value style = u_at(args, 2);
      if (u_is_undefined(style)) {
        style = dialog_skin(self, TEXT_STYLE);
      }
      first = zxv_method2(self, "_buttons", first, style);
    }
    zxv_method1(u_get(self, "_buttonTable"), "add", first);
    zxv_method2(self, "setObject", first, second);
  } else if (op == DG_SHOW) {
    dialog_show(self, args);
  } else if (op == DG_HIDE) {
    dialog_hide(self, args);
  } else if (op == DG_OBJECT) {
    dialog_assign(self, scene_actor_ref(first), second);
  } else if (op == DG_KEY) {
    zx_value listener =
        listener_new(zxv_list(zxv_null(), zxv_number(INPUT_BASE)), zxv_array());
    u_set(listener, "keyDown", zxv_bind(dialog_key, zxv_list(self, first, second)));
    zxv_method1(self, "addListener", listener);
  } else if (op == DG_CANCEL) {
    u_set(self, "_cancelHide", zxv_boolean(1));
  }
  return op <= DG_SHOW || op == DG_KEY ? self : zxv_undefined();
}

static zx_value dialog_listener(zx_value handler) {
  zx_value listener = zxv_object();
  gdx_identify(listener, SCENE_BASE "EventListener");
  u_set(listener, "handle", handler);
  return listener;
}

static zx_value dialog_begin(zx_value self, zx_value args) {
  args = u_get(self, "_given");
  zx_value skin = u_at(args, 1), space = zxv_number(6);
  skin = is_skin(skin) ? skin : zxv_null();
  u_set(self, "_dialogSkin", skin);
  zxv_method1(self, "setModal", zxv_boolean(1));
  zxv_method1(zxv_method0(self, "defaults"), "space", space);
  zx_value table = u_get(self, "_tableType"), content = zxv_call1(table, skin),
           buttons = zxv_call1(table, skin);
  u_set(self, "_contentTable", content);
  u_set(self, "_buttonTable", buttons);
  zxv_method0(zxv_method1(self, "add", content), "grow");
  zxv_method0(self, "row");
  zxv_method0(zxv_method1(self, "add", buttons), "fillX");
  zxv_method1(zxv_method0(content, "defaults"), "space", space);
  zxv_method1(zxv_method0(buttons, "defaults"), "space", space);
  zxv_method1(buttons, "addListener", dialog_listener(zxv_bind(dialog_chosen, self)));
  return zxv_undefined();
}

static zx_value dialog_new(zx_value binding, zx_value args) {
  zx_value self = window_new(u_at(binding, 0), args),
           ignore =
               listener_new(zxv_list(zxv_null(), zxv_number(INPUT_BASE)), zxv_array());
  u_set(self, "_tableType", u_at(u_at(binding, 0), 0));
  u_set(self, "_dialogSkin", zxv_null());
  u_set(self, "_contentTable", zxv_null());
  u_set(self, "_buttonTable", zxv_null());
  u_set(self, "_labels", u_at(u_at(binding, 0), 1));
  u_set(self, "_buttons", u_at(binding, 1));
  u_set(self, "_actions", u_at(binding, 2));
  u_set(self, "_values", zxv_array());
  u_set(self, "_cancelHide", zxv_boolean(0));
  u_set(self, "_keyboard", zxv_null());
  u_set(self, "_scroll", zxv_null());
  u_set(ignore, "touchDown", zxv_bind(dialog_ignore, zxv_null()));
  u_set(self, "ignoreTouchDown", ignore);
  u_set(self, "_focusListener", dialog_listener(zxv_bind(dialog_focus, self)));

  zx_value methods;
  if (gdx_class(self, "dialog", 0, &methods)) {
    static const char *const names[] = {"text",      "button", "show",   "hide",
                                        "setObject", "key",    "cancel", "result"};
    for (int i = 0; i <= DG_RESULT; i++) {
      gdx_share(methods, names[i], dialog_method, i, 0);
    }
    hook_share(methods, dialog_hooks);
    scene_share_read(methods, "_contentTable", "getContentTable");
    scene_share_read(methods, "_buttonTable", "getButtonTable");
    gdx_identify(methods, SCENE_BASE "ui.Dialog");
  }

  scene_start(self, zxv_bind(dialog_begin, self));
  return self;
}
#endif
