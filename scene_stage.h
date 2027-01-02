#ifndef GDX_SCENE_STAGE_H
#define GDX_SCENE_STAGE_H
#include "scene_stage_input.h"
#include "scene_stage_update.h"

static int stage_focus(zx_value stage, int scroll, zx_value actor) {
  const char *key = scroll ? "scroll" : "keyboard";
  zx_value old = u_get(stage, key);
  if (zxv_equal(old, actor)) {
    return 1;
  }
  zx_value event = stage_event(stage, scene_focus_type);
  u_set(event, "type", u_get(u_get(stage, "focusTypes"), key));
  int done = 1;
  if (!u_is_null(old)) {
    u_set(event, "focused", zxv_boolean(0));
    u_set(event, "relatedActor", actor);
    done = !zxv_truth(zxv_method1(old, "fire", event));
  }
  if (done) {
    u_set(stage, key, actor);
    if (!u_is_null(actor)) {
      u_set(event, "focused", zxv_boolean(1));
      u_set(event, "relatedActor", old);
      done = !zxv_truth(zxv_method1(actor, "fire", event));
      if (!done) {
        u_set(stage, key, old);
      }
    }
  }
  stage_event_done(stage, event);
  return done;
}

static void stage_unfocus(zx_value stage, zx_value actor) {
  if (!u_is_null(actor)) {
    zxv_method1(stage, "cancelTouchFocus", actor);
  }
  for (int scroll = 1; scroll >= 0; scroll--) {
    zx_value focus = u_get(stage, scroll ? "scroll" : "keyboard");
    if (!u_is_null(focus) &&
        (u_is_null(actor) || zxv_truth(zxv_method1(focus, "isDescendantOf", actor)))) {
      stage_focus(stage, scroll, zxv_null());
    }
  }
  if (u_is_null(actor)) {
    zxv_method0(stage, "cancelTouchFocus");
  }
}

enum {
  ST_KEY,
  ST_SCROLL,
  ST_UNFOCUS,
  ST_ALL,
  ST_CLEAR,
  ST_ROOT,
  ST_HIT,
  ST_WIDTH,
  ST_HEIGHT,
  ST_CAMERA,
  ST_PROJECT,
  ST_UNPROJECT,
  ST_SCREEN,
  ST_CHILDREN,
  ST_ADD,
  ST_ACTION,
  ST_LISTEN,
  ST_REMOVE,
  ST_CAPTURE,
  ST_RELEASE
};

static const char *stage_methods[] = {"setKeyboardFocus",
                                      "setScrollFocus",
                                      "unfocus",
                                      "unfocusAll",
                                      "clear",
                                      "setRoot",
                                      "hit",
                                      "getWidth",
                                      "getHeight",
                                      "getCamera",
                                      "stageToScreenCoordinates",
                                      "screenToStageCoordinates",
                                      "toScreenCoordinates",
                                      "getActors",
                                      "addActor",
                                      "addAction",
                                      "addListener",
                                      "removeListener",
                                      "addCaptureListener",
                                      "removeCaptureListener"};

static zx_value stage_op(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), root = u_get(self, "root"),
           view = u_get(self, "viewport"), a = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op <= ST_SCROLL) {
    return zxv_boolean(stage_focus(self, op, scene_actor_ref(a)));
  }
  if (op <= ST_CLEAR) {
    stage_unfocus(self, op == ST_UNFOCUS ? scene_actor_ref(a) : zxv_null());
    if (op == ST_CLEAR) {
      zxv_method0(root, "clear");
    }
  } else if (op == ST_ROOT) {
    zx_value next = scene_actor_ref(a), parent = u_get(next, "parent");
    if (!u_is_null(parent)) {
      zxv_method2(parent, "removeActor", next, zxv_boolean(0));
    }
    u_set(self, "root", next);
    scene_adopt(next, zxv_null());
    scene_attach(next, self);
  } else if (op == ST_HIT) {
    zx_value point = zxv_call2(zxv_import("./gdx.c", "Vector2"), a, u_at(args, 1));
    zxv_method1(root, "parentToLocalCoordinates", point);
    return zxv_method3(root, "hit", u_get(point, "x"), u_get(point, "y"),
                       u_at(args, 2));
  } else if (op == ST_WIDTH) {
    return zxv_method0(view, "getWorldWidth");
  } else if (op == ST_HEIGHT) {
    return zxv_method0(view, "getWorldHeight");
  } else if (op == ST_CAMERA) {
    return zxv_method0(view, "getCamera");
  } else if (op == ST_PROJECT) {
    zxv_method1(view, "project", a);
    zx_value graphics = u_get(zxv_import("./game.c", "Gdx"), "graphics");
    u_number(a, "y", zxv_as_number(zxv_method0(graphics, "getHeight")) - u_num(a, "y"));
    return a;
  } else if (op == ST_UNPROJECT) {
    return zxv_method1(view, "unproject", a);
  } else if (op == ST_SCREEN) {
    return zxv_method2(view, "toScreenCoordinates", a, u_at(args, 1));
  } else if (op == ST_CHILDREN) {
    return zxv_method0(root, "getChildren");
  } else {
    return gdx_invoke(root, stage_methods[op], args);
  }
  return zxv_undefined();
}

static zx_value stage_new(zx_value binding, zx_value args) {
  zx_value view = u_at(args, 0), batch = u_at(args, 1);
  int owns = u_is_undefined(batch);
  if (u_is_undefined(view)) {
    zx_value graphics = u_get(zxv_import("./game.c", "Gdx"), "graphics"),
             camera = zxv_call0(zxv_import("./vector3.c", "OrthographicCamera"));
    view = zxv_call(zxv_import("./game.c", "ScalingViewport"),
                    zxv_list(u_get(zxv_import("./gdx.c", "Scaling"), "stretch"),
                             zxv_method0(graphics, "getWidth"),
                             zxv_method0(graphics, "getHeight"), camera));
  }
  if (owns) {
    batch = zxv_call0(zxv_import("./batches.c", "SpriteBatch"));
  }
  if (u_is_null(view)) {
    bar_invalid(zxv_string("viewport cannot be null."));
  }
  if (u_is_null(batch)) {
    bar_invalid(zxv_string("batch cannot be null."));
  }
  zx_value root =
      scene_actor_new(zxv_list(u_at(binding, 0), zxv_number(1)), zxv_array());
  zx_value self = zxv_record("root", root, "viewport", view, "batch", batch,
                             "focusTypes", u_at(binding, 1));
  u_set(self, "ownsBatch", zxv_boolean(owns));

  stage_input_init(self, u_at(binding, 2));
  scene_attach(root, self);
  u_set(self, "keyboard", zxv_null());
  u_set(self, "scroll", zxv_null());

  zx_value methods;
  if (gdx_class(self, "stage", 0, &methods)) {
    for (int i = 0; i <= ST_RELEASE; i++) {
      gdx_share(methods, stage_methods[i], stage_op, i, 0);
    }
    hook_share(methods, stage_hooks);
    scene_share_read(methods, "keyboard", "getKeyboardFocus");
    scene_share_read(methods, "scroll", "getScrollFocus");
    scene_share_read(methods, "root", "getRoot");
    scene_share_read(methods, "batch", "getBatch");
    scene_share_property(methods, "viewport", "getViewport", "setViewport", 5);
    gdx_identify(methods, SCENE_BASE "Stage");
  }

  zx_value graphics = u_get(zxv_import("./game.c", "Gdx"), "graphics");
  stage_update_init(self);
  zxv_method3(view, "update", zxv_method0(graphics, "getWidth"),
              zxv_method0(graphics, "getHeight"), zxv_boolean(1));
  return self;
}
#endif
