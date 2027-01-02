#ifndef GDX_ANIMATION_H
#define GDX_ANIMATION_H
#include "random_next.h"

/* libGDX 1.14.2 Animation (Apache-2.0). The random mode keeps a frame while the
 * time stays inside it, so the last lookup is part of the state. */
#define ANIMATION_NAME "com.badlogic.gdx.graphics.g2d.Animation"

/* Ordinals of PlayMode. */
enum {
  PLAY_NORMAL,
  PLAY_REVERSED,
  PLAY_LOOP,
  PLAY_LOOP_REVERSED,
  PLAY_PINGPONG,
  PLAY_RANDOM
};

enum {
  ANIM_FRAME,
  ANIM_INDEX,
  ANIM_FRAMES,
  ANIM_MODE,
  ANIM_SET_MODE,
  ANIM_FINISHED,
  ANIM_SET_TIME,
  ANIM_TIME,
  ANIM_TOTAL
};

static void animation_error(const char *name) {
  zxv_throw(zxv_record("name", zxv_string(name)));
}

static void animation_length(zx_value self, float time) {
  u_number(self, "__time", time);
  u_number(self, "__total", (float)zxv_length(u_get(self, "__frames")) * time);
}

static int animation_step(zx_value self, float time) {
  return gdx_to_int(time / (float)u_num(self, "__time"));
}

static int animation_index(zx_value self, float time, int mode) {
  int n = zxv_length(u_get(self, "__frames")), at = animation_step(self, time);
  if (n == 1) {
    return 0;
  }
  if (mode < 0) {
    animation_error("NullPointerException");
  }
  if (n == 0 && mode >= PLAY_LOOP && mode <= PLAY_LOOP_REVERSED) {
    animation_error("ArithmeticException");
  }
  switch (mode) {
  case PLAY_NORMAL:
    at = at < n - 1 ? at : n - 1;
    break;
  case PLAY_REVERSED:
    at = gdx_i32((double)n - at - 1);
    at = at > 0 ? at : 0;
    break;
  case PLAY_LOOP:
    at %= n;
    break;
  case PLAY_LOOP_REVERSED:
    at = n - at % n - 1;
    break;
  case PLAY_PINGPONG:
    at %= n * 2 - 2;
    at = at < n ? at : 2 * n - 2 - at;
    break;
  case PLAY_RANDOM:
    if (animation_step(self, u_num(self, "__lastTime")) == at) {
      at = u_num(self, "__last");
    } else {
      zx_value random = u_get(zxv_import("./math.c", "MathUtils"), "random");
      at = zxv_as_number(gdx_next_int(random, zxv_number(n)));
    }
    break;
  }
  u_number(self, "__last", at);
  u_number(self, "__lastTime", time);
  return at;
}

static zx_value animation_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  zx_value frames = u_get(self, "__frames"), current = u_get(self, "__mode");
  float time = u_at_number(args, 0);
  int op = u_int(binding, 1),
      mode = u_is_null(current) ? -1 : u_num(current, "__ordinal");
  switch (op) {
  case ANIM_FRAME: {
    zx_value looping = u_at(args, 1);
    if (!u_is_undefined(looping)) {
      int once = mode == PLAY_NORMAL || mode == PLAY_REVERSED;
      if (zxv_truth(looping) && once) {
        mode = mode == PLAY_NORMAL ? PLAY_LOOP : PLAY_LOOP_REVERSED;
      } else if (!zxv_truth(looping) && !once) {
        mode = mode == PLAY_LOOP_REVERSED ? PLAY_REVERSED : PLAY_LOOP;
      }
    }
    int at = animation_index(self, time, mode);
    if (at < 0 || at >= (int)zxv_length(frames)) {
      animation_error("ArrayIndexOutOfBoundsException");
    }
    return u_at(frames, at);
  }
  case ANIM_INDEX:
    return zxv_number(animation_index(self, time, mode));
  case ANIM_FRAMES:
    return frames;
  case ANIM_MODE:
    return current;
  case ANIM_SET_MODE:
    u_set(self, "__mode", first);
    break;
  case ANIM_FINISHED:
    return zxv_boolean((int)zxv_length(frames) - 1 < animation_step(self, time));
  case ANIM_SET_TIME:
    animation_length(self, time);
    break;
  case ANIM_TIME:
    return u_get(self, "__time");
  case ANIM_TOTAL:
    return u_get(self, "__total");
  }
  return zxv_undefined();
}

static zx_value animation_new(zx_value context, zx_value args) {
  zx_value source = u_at(args, 1), mode = u_at(args, 2), frames;
  zx_value normal = u_get(context, "NORMAL");
  if (u_is_null(source)) {
    animation_error("NullPointerException");
  }
  if (u_is_object(source) &&
      zxv_truth(u_get(source, "[[java:com.badlogic.gdx.utils.Array]]"))) {
    frames = zxv_method2(u_get(source, "items"), "slice", zxv_number(0),
                         u_get(source, "size"));
    normal = u_is_undefined(mode) ? normal : mode;
  } else if (zxv_is_array(source) && u_is_undefined(mode)) {
    frames = source;
  } else {
    /* Omitted arguments arrive as undefined. */
    frames = zxv_array();
    for (int i = 1; !u_is_undefined(u_at(args, i)); i++) {
      u_push(frames, u_at(args, i));
    }
  }
  zx_value self = zxv_record("__frames", frames, "__mode", normal, "__last",
                             zxv_number(0), "__lastTime", zxv_number(0));
  animation_length(self, u_at_number(args, 0));

  zx_value methods;
  if (gdx_class(self, "animation", 0, &methods)) {
    static const char *const names[] = {
        "getKeyFrame",      "getKeyFrameIndex", "getKeyFrames",
        "getPlayMode",      "setPlayMode",      "isAnimationFinished",
        "setFrameDuration", "getFrameDuration", "getAnimationDuration"};
    for (int i = 0; i <= ANIM_TOTAL; i++) {
      gdx_share(methods, names[i], animation_method, i, 0);
    }
    gdx_identify(methods, ANIMATION_NAME);
  }

  return self;
}
#endif
