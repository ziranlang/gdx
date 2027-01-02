#ifndef GDX_ANIMATION_CONTROLLER_H
#define GDX_ANIMATION_CONTROLLER_H

/* AnimationController and BaseAnimationController of libGDX 1.14.2 (Apache-2.0). */
#define CONTROLLER_PACKAGE "com.badlogic.gdx.graphics.g3d.utils."

static zx_value ctl_throw(const char *name, zx_value message) {
  return zxv_throw(zxv_record("name", zxv_string(name), "message", message));
}

static zx_value ctl_present(zx_value value) {
  if (u_is_null(value) || u_is_undefined(value)) {
    ctl_throw("NullPointerException", zxv_null());
  }
  return value;
}

enum { AT_IDT, AT_RESET, AT_SET, AT_LERP, AT_MATRIX, AT_STRING };

static zx_value transform_blend(zx_value self, zx_value t, zx_value r, zx_value s,
                                zx_value alpha) {
  zxv_method2(u_get(self, "translation"), "lerp", t, alpha);
  zxv_method2(u_get(self, "rotation"), "slerp", r, alpha);
  zxv_method2(u_get(self, "scale"), "lerp", s, alpha);
  return self;
}

static zx_value transform_assign(zx_value self, zx_value t, zx_value r, zx_value s) {
  zxv_method1(u_get(self, "translation"), "set", t);
  zxv_method1(u_get(self, "rotation"), "set", r);
  zxv_method1(u_get(self, "scale"), "set", s);
  return self;
}

static zx_value transform_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           t = u_get(self, "translation"), r = u_get(self, "rotation"),
           s = u_get(self, "scale");
  int op = u_int(binding, 1), n = gdx_count(args);
  switch (op) {
  case AT_IDT:
  case AT_RESET:
    zxv_method3(t, "set", zxv_number(0), zxv_number(0), zxv_number(0));
    zxv_method0(r, "idt");
    zxv_method3(s, "set", zxv_number(1), zxv_number(1), zxv_number(1));
    return op == AT_IDT ? self : zxv_undefined();
  case AT_SET:
  case AT_LERP: {
    int whole = n == (op == AT_SET ? 1 : 2);
    ctl_present(first);
    zx_value rotation = whole ? u_get(first, "rotation") : u_at(args, 1),
             scale = whole ? u_get(first, "scale") : u_at(args, 2),
             moved = whole ? u_get(first, "translation") : first;
    return op == AT_SET
               ? transform_assign(self, moved, rotation, scale)
               : transform_blend(self, moved, rotation, scale, u_at(args, n - 1));
  }
  case AT_MATRIX:
    return zxv_method3(ctl_present(first), "set", t, r, s);
  }
  zx_value gap = zxv_string(" - ");
  return zxv_concat(zxv_concat(zxv_concat(zxv_concat(zxv_method0(t, "toString"), gap),
                                          zxv_method0(r, "toString")),
                               gap),
                    zxv_method0(s, "toString"));
}

static zx_value ctl_vector(double x, double y, double z) {
  return zxv_call3(zxv_import("./vector3.c", "Vector3"), zxv_number(x), zxv_number(y),
                   zxv_number(z));
}

static zx_value transform_new(zx_value unused, zx_value args) {
  zx_value self = zxv_record("translation", ctl_vector(0, 0, 0), "rotation",
                             zxv_call0(zxv_import("./math.c", "Quaternion")), "scale",
                             ctl_vector(1, 1, 1));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"idt",  "reset",     "set",
                                        "lerp", "toMatrix4", "toString"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], transform_method, i, 0);
    }
    gdx_implement(methods, GDX_POOLABLE);
    gdx_identify(methods, CONTROLLER_PACKAGE "BaseAnimationController.Transform");
  }
  zxv_set_prototype(self, methods);

  return self;
}

static float frame_time(zx_value frames, int index) {
  return u_num(u_at(frames, index), "keytime");
}

static int frame_index(zx_value frames, int size, float time) {
  int low = 0, high = size - 1;
  if (high <= 0 || time < frame_time(frames, 0) || time > frame_time(frames, high)) {
    return 0;
  }
  while (low < high) {
    int middle = (low + high) / 2;
    if (time > frame_time(frames, middle + 1)) {
      low = middle + 1;
    } else if (time < frame_time(frames, middle)) {
      high = middle - 1;
    } else {
      return middle;
    }
  }
  return low;
}

/* One property of a node at a time: 0 moves, 1 turns and 2 scales. */
static void frame_apply(zx_value track, zx_value node, float time, int property,
                        zx_value out) {
  static const char *const tracks[] = {"translation", "rotation", "scaling"};
  static const char *const fields[] = {"translation", "rotation", "scale"};
  zx_value frames = u_get(track, tracks[property]),
           target = u_get(out, fields[property]);
  if (u_is_null(frames)) {
    zxv_method1(target, "set", u_get(node, fields[property]));
    return;
  }
  zx_value items = u_get(frames, "items");
  int size = u_num(frames, "size"), index = frame_index(items, size, time);
  if (!size) {
    ctl_throw("IndexOutOfBoundsException",
              zxv_string("index can't be >= size: 0 >= 0"));
  }
  zxv_method1(target, "set", u_get(u_at(items, index), "value"));
  if (size > 1 && index + 1 < size) {
    float from = frame_time(items, index);
    float step = (float)(time - from) / (float)(frame_time(items, index + 1) - from);
    zx_value next = u_get(u_at(items, index + 1), "value");
    if (property == 1) {
      zxv_method2(target, "slerp", next, zxv_number(step));
    } else {
      zxv_method2(target, "lerp", next, zxv_number(step));
    }
  }
}

static zx_value track_pose(zx_value track, zx_value node, float time) {
  zx_value out = transform_new(zxv_null(), zxv_array());
  for (int i = 0; i < 3; i++) {
    frame_apply(track, node, time, i, out);
  }
  return out;
}

static void pose_write(zx_value pose, zx_value node) {
  zxv_method1(pose, "toMatrix4", u_get(node, "localTransform"));
}

static zx_value animation_tracks(zx_value animation) {
  return u_get(ctl_present(animation), "nodeAnimations");
}

static void nodes_released(zx_value animation) {
  zx_value tracks = animation_tracks(animation);
  for (int i = 0; i < u_num(tracks, "size"); i++) {
    zx_value node = u_get(u_at(u_get(tracks, "items"), i), "node");
    u_set(ctl_present(node), "isAnimated", zxv_boolean(0));
  }
}

static void animation_apply(zx_value self, zx_value animation, float time) {
  zx_value tracks = animation_tracks(animation);
  for (int i = 0; i < u_num(tracks, "size"); i++) {
    zx_value track = u_at(u_get(tracks, "items"), i),
             node = ctl_present(u_get(track, "node"));
    u_set(node, "isAnimated", zxv_boolean(1));
    pose_write(track_pose(track, node, time), node);
  }
  zxv_method0(u_get(self, "target"), "calculateTransforms");
}

static int node_position(zx_value nodes, zx_value node) {
  for (int i = 0; i < zxv_length(nodes); i++) {
    if (zxv_equal(u_at(nodes, i), node)) {
      return i;
    }
  }
  return -1;
}

static void blend_add(zx_value nodes, zx_value poses, zx_value animation, float time,
                      float alpha) {
  zx_value tracks = animation_tracks(animation), weight = zxv_number(alpha);
  for (int i = 0; i < zxv_length(nodes); i++) {
    u_set(u_at(nodes, i), "isAnimated", zxv_boolean(0));
  }
  for (int i = 0; i < u_num(tracks, "size"); i++) {
    zx_value track = u_at(u_get(tracks, "items"), i),
             node = ctl_present(u_get(track, "node"));
    u_set(node, "isAnimated", zxv_boolean(1));
    zx_value pose = track_pose(track, node, time);
    int at = node_position(nodes, node);
    if (alpha <= 0.999999f) {
      zx_value start =
          at < 0 ? transform_assign(transform_new(zxv_null(), zxv_array()),
                                    u_get(node, "translation"), u_get(node, "rotation"),
                                    u_get(node, "scale"))
                 : u_at(poses, at);
      pose = transform_blend(start, u_get(pose, "translation"), u_get(pose, "rotation"),
                             u_get(pose, "scale"), weight);
    }
    if (at < 0) {
      u_push(nodes, node);
      u_push(poses, pose);
    } else {
      zxv_set(poses, zxv_number(at), pose);
    }
  }
  for (int i = 0; i < zxv_length(nodes); i++) {
    zx_value node = u_at(nodes, i);
    if (!zxv_truth(u_get(node, "isAnimated"))) {
      u_set(node, "isAnimated", zxv_boolean(1));
      transform_blend(u_at(poses, i), u_get(node, "translation"),
                      u_get(node, "rotation"), u_get(node, "scale"), weight);
    }
  }
}

static void animations_apply(zx_value self, zx_value first, float first_time,
                             zx_value second, float second_time, float weight) {
  if (u_is_null(second) || weight == 0) {
    animation_apply(self, first, first_time);
  } else if (u_is_null(first) || weight == 1) {
    animation_apply(self, second, second_time);
  } else {
    zx_value nodes = zxv_array(), poses = zxv_array();
    blend_add(nodes, poses, first, first_time, 1);
    blend_add(nodes, poses, second, second_time, weight);
    for (int i = 0; i < zxv_length(nodes); i++) {
      pose_write(u_at(poses, i), u_at(nodes, i));
    }
    zxv_method0(u_get(self, "target"), "calculateTransforms");
  }
}

static int ctl_loops(float value) {
  value = value < 0 ? -value : value;
  return value != value ? 0 : value >= 2147483648.0f ? 2147483647 : (int)value;
}

static void desc_event(zx_value desc, int ended) {
  zx_value listener = u_get(desc, "listener");
  if (!u_is_null(listener)) {
    if (ended) {
      zxv_method1(listener, "onEnd", desc);
    } else {
      zxv_method1(listener, "onLoop", desc);
    }
  }
}

/* Moves one animation on. The result is the time left after its last loop, or -1. */
static float desc_update(zx_value desc, float delta) {
  if (!u_num(desc, "loopCount") || u_is_null(u_get(desc, "animation"))) {
    return delta;
  }
  float speed = u_num(desc, "speed"), step = speed * delta,
        duration = u_num(desc, "duration"), time = u_num(desc, "time");
  int loops = 1;
  if (!(fabsf(duration) <= 1e-6f)) {
    time += step;
    if (speed < 0) {
      float back = duration - time;
      loops = ctl_loops(back / duration);
      time = duration - fabsf(fmodf(back, duration));
    } else {
      loops = ctl_loops(time / duration);
      time = fabsf(fmodf(time, duration));
    }
    u_number(desc, "time", time);
  }
  for (int i = 0; i < loops; i++) {
    if (u_num(desc, "loopCount") > 0) {
      u_number(desc, "loopCount", u_num(desc, "loopCount") - 1);
    }
    if (u_num(desc, "loopCount")) {
      desc_event(desc, 0);
    }
    if (!u_num(desc, "loopCount")) {
      duration = u_num(desc, "duration");
      time = u_num(desc, "time");
      float left = (float)((float)((loops - 1) - i) * duration) +
                   (step < 0 ? duration - time : time);
      u_number(desc, "time", step < 0 ? 0 : duration);
      desc_event(desc, 1);
      return left;
    }
  }
  return -1;
}

#define DESC_NAME CONTROLLER_PACKAGE "AnimationController.AnimationDesc"

static zx_value desc_new(void) {
  zx_value self = zxv_object(), methods;
  if (gdx_class(self, "animation_desc", 0, &methods)) {
    gdx_identify(methods, DESC_NAME);
  }
  u_set(self, "listener", zxv_null());
  u_set(self, "animation", zxv_null());
  static const char *const floats[] = {"speed", "time", "offset", "duration"};
  for (int i = 0; i < u_count(floats); i++) {
    gdx_number_field(self, floats[i], 0, zxv_number(0));
  }
  gdx_number_field(self, "loopCount", 1, zxv_number(0));
  return self;
}

static void desc_free(zx_value self, zx_value desc) {
  if (u_is_null(desc)) {
    ctl_throw("IllegalArgumentException", zxv_string("object cannot be null."));
  }
  u_push(u_get(self, "__free"), desc);
}

static zx_value desc_obtain(zx_value self, zx_value animation, float offset,
                            float duration, zx_value loops, float speed,
                            zx_value listener) {
  if (u_is_null(animation)) {
    return animation;
  }
  zx_value unused = u_get(self, "__free");
  zx_value desc = zxv_length(unused) ? zxv_method0(unused, "pop") : desc_new();
  u_set(desc, "animation", animation);
  u_set(desc, "listener", u_is_undefined(listener) ? zxv_null() : listener);
  u_set(desc, "loopCount", loops);
  u_number(desc, "speed", speed);
  u_number(desc, "offset", offset);
  u_number(desc, "duration",
           duration < 0 ? (float)u_num(animation, "duration") - offset : duration);
  u_set(desc, "time", speed < 0 ? u_get(desc, "duration") : zxv_number(0));
  return desc;
}

static zx_value desc_copy(zx_value self, zx_value desc) {
  return desc_obtain(self, u_get(desc, "animation"), u_num(desc, "offset"),
                     u_num(desc, "duration"), u_get(desc, "loopCount"),
                     u_num(desc, "speed"), u_get(desc, "listener"));
}

enum { AC_SET, AC_ANIMATE, AC_QUEUE, AC_ACTION, AC_UPDATE };

static int desc_is_done(zx_value current) {
  return u_is_null(current) || !u_num(current, "loopCount");
}

static int desc_same(zx_value self, zx_value current, zx_value next) {
  return !zxv_truth(u_get(self, "allowSameAnimation")) && !u_is_null(next) &&
         zxv_equal(u_get(current, "animation"), u_get(next, "animation"));
}

static zx_value controller_set(zx_value self, zx_value next) {
  zx_value current = u_get(self, "current");
  if (!u_is_null(current)) {
    if (desc_same(self, current, next)) {
      u_set(next, "time", u_get(current, "time"));
    } else {
      nodes_released(u_get(current, "animation"));
    }
    desc_free(self, current);
  }
  u_set(self, "current", next);
  u_set(self, "__changed", zxv_boolean(1));
  return next;
}

static void controller_queue(zx_value self, zx_value next, zx_value seconds);

static void controller_animate(zx_value self, zx_value next, zx_value seconds) {
  zx_value current = u_get(self, "current"), previous = u_get(self, "previous");
  if (!desc_is_done(current)) {
    if (zxv_truth(u_get(self, "inAction"))) {
      controller_queue(self, next, seconds);
      return;
    }
    if (desc_same(self, current, next)) {
      u_set(next, "time", u_get(current, "time"));
      desc_free(self, current);
    } else {
      if (!u_is_null(previous)) {
        nodes_released(u_get(previous, "animation"));
        desc_free(self, previous);
      }
      u_set(self, "previous", current);
      u_set(self, "current", next);
      u_number(self, "transitionCurrentTime", 0);
      u_set(self, "transitionTargetTime", seconds);
    }
  }
  u_set(self, "current", next);
}

static void controller_queue(zx_value self, zx_value next, zx_value seconds) {
  zx_value current = u_get(self, "current"), queued = u_get(self, "queued");
  if (desc_is_done(current)) {
    controller_animate(self, next, seconds);
    return;
  }
  if (!u_is_null(queued)) {
    desc_free(self, queued);
  }
  u_set(self, "queued", next);
  u_set(self, "queuedTransitionTime", seconds);
  if (u_num(current, "loopCount") < 0) {
    u_number(current, "loopCount", 1);
  }
}

static void controller_action(zx_value self, zx_value next, zx_value seconds) {
  zx_value current = u_get(self, "current");
  if (u_num(ctl_present(next), "loopCount") < 0) {
    ctl_throw("GdxRuntimeException", zxv_string("An action cannot be continuous"));
  }
  if (desc_is_done(current)) {
    controller_animate(self, next, seconds);
    return;
  }
  zx_value after =
      zxv_truth(u_get(self, "inAction")) ? zxv_null() : desc_copy(self, current);
  u_set(self, "inAction", zxv_boolean(0));
  controller_animate(self, next, seconds);
  u_set(self, "inAction", zxv_boolean(1));
  if (!u_is_null(after)) {
    controller_queue(self, after, seconds);
  }
}

static void controller_update(zx_value self, float delta) {
  while (!zxv_truth(u_get(self, "paused"))) {
    zx_value previous = u_get(self, "previous");
    if (!u_is_null(previous)) {
      u_number(self, "transitionCurrentTime",
               (float)u_num(self, "transitionCurrentTime") + delta);
      if (u_num(self, "transitionCurrentTime") >= u_num(self, "transitionTargetTime")) {
        nodes_released(u_get(previous, "animation"));
        u_set(self, "__changed", zxv_boolean(1));
        desc_free(self, previous);
        u_set(self, "previous", zxv_null());
      }
    }
    if (zxv_truth(u_get(self, "__changed"))) {
      zxv_method0(u_get(self, "target"), "calculateTransforms");
      u_set(self, "__changed", zxv_boolean(0));
    }
    zx_value current = u_get(self, "current");
    if (desc_is_done(current) || u_is_null(u_get(current, "animation"))) {
      return;
    }
    float left = desc_update(current, delta);
    zx_value queued = u_get(self, "queued");
    if (left >= 0 && !u_is_null(queued)) {
      u_set(self, "inAction", zxv_boolean(0));
      controller_animate(self, queued, u_get(self, "queuedTransitionTime"));
      u_set(self, "queued", zxv_null());
      if (left > 0) {
        delta = left;
        continue;
      }
      return;
    }
    /* A listener may have changed what is playing. */
    current = ctl_present(u_get(self, "current"));
    previous = u_get(self, "previous");
    float time = (float)u_num(current, "offset") + (float)u_num(current, "time");
    if (u_is_null(previous)) {
      animation_apply(self, u_get(current, "animation"), time);
    } else {
      animations_apply(self, u_get(previous, "animation"),
                       (float)u_num(previous, "offset") +
                           (float)u_num(previous, "time"),
                       u_get(current, "animation"), time,
                       (float)u_num(self, "transitionCurrentTime") /
                           (float)u_num(self, "transitionTargetTime"));
    }
    return;
  }
}

/* The name comes first. Loops, speed and the listener may be left out, and all but
 * setAnimation end with the time of the transition. */
static zx_value controller_play(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), listener = zxv_null(),
           loops = zxv_number(1), next = zxv_null();
  int op = u_int(binding, 1), n = gdx_count(args) - (op != AC_SET);
  zx_value seconds = op == AC_SET ? zxv_number(0) : u_at(args, n);
  float offset = 0, duration = -1, speed = 1;
  if (n >= 5) {
    offset = u_at_number(args, 1);
    duration = u_at_number(args, 2);
    loops = u_at(args, 3);
    speed = u_at_number(args, 4);
    listener = n > 5 ? u_at(args, 5) : listener;
  } else {
    int at = 1;
    if (at < n && zxv_is_number(u_at(args, at))) {
      loops = u_at(args, at++);
    }
    if (at < n && zxv_is_number(u_at(args, at))) {
      speed = u_at_number(args, at++);
    }
    listener = at < n ? u_at(args, at) : listener;
  }
  if (zxv_is_string(first)) {
    zx_value animation = zxv_method1(u_get(self, "target"), "getAnimation", first);
    if (u_is_null(animation)) {
      ctl_throw("GdxRuntimeException",
                zxv_concat(zxv_string("Unknown animation: "), first));
    }
    next = desc_obtain(self, animation, offset, duration, loops, speed, listener);
  } else if (!u_is_null(first)) {
    /* The protected forms take an animation, or one that is ready to play. */
    next = u_is_undefined(u_get(first, "loopCount"))
               ? desc_obtain(self, first, offset, duration, loops, speed, listener)
               : first;
  }
  switch (op) {
  case AC_SET:
    controller_set(self, next);
    break;
  case AC_ANIMATE:
    controller_animate(self, next, seconds);
    break;
  case AC_QUEUE:
    controller_queue(self, next, seconds);
    break;
  case AC_ACTION:
    controller_action(self, next, seconds);
    break;
  }
  return next;
}

static zx_value controller_method(zx_value self, zx_value args) {
  controller_update(self, u_at_number(args, 0));
  return zxv_undefined();
}

static zx_value base_controller_new(zx_value unused, zx_value args) {
  zx_value target = u_at(args, 0);
  zx_value self = zxv_record("target", u_is_undefined(target) ? zxv_null() : target);
  return gdx_identify(self, CONTROLLER_PACKAGE "BaseAnimationController");
}

static zx_value controller_new(zx_value unused, zx_value args) {
  zx_value self = base_controller_new(unused, args);
  static const char *const names[] = {"current", "queued", "previous"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], zxv_null());
  }
  static const char *const flags[] = {"inAction", "paused", "allowSameAnimation",
                                      "__changed"};
  for (int i = 0; i < u_count(flags); i++) {
    u_set(self, flags[i], zxv_boolean(0));
  }
  static const char *const times[] = {"queuedTransitionTime", "transitionCurrentTime",
                                      "transitionTargetTime"};
  zx_value methods;
  if (gdx_class(self, "controller", 0, &methods)) {
    static const char *const plays[] = {"setAnimation", "animate", "queue", "action"};
    for (int i = 0; i < u_count(times); i++) {
      gdx_share_number(methods, times[i], 0);
    }
    for (int i = 0; i < u_count(plays); i++) {
      gdx_share(methods, plays[i], controller_play, i, 0);
    }
    gdx_share_self(methods, "update", controller_method);
    gdx_identify(methods, CONTROLLER_PACKAGE "AnimationController");
  }
  for (int i = 0; i < u_count(times); i++) {
    zxv_set(self, zxv_string(times[i]), gdx_field_number(zxv_number(0), 0));
  }
  u_set(self, "__free", zxv_array());

  return self;
}
#endif
