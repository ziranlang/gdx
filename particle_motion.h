#ifndef GDX_PARTICLE_MOTION_H
#define GDX_PARTICLE_MOTION_H
#include "angles.h"

/* The 2D particle simulation. Random draws, float rounding and millisecond
 * truncation follow ParticleEmitter.java in libGDX 1.14.2 (Apache-2.0). */
enum {
  MOVE_SCALE = 1,
  MOVE_ANGLE = 2,
  MOVE_ROTATION = 4,
  MOVE_VELOCITY = 8,
  MOVE_WIND = 16,
  MOVE_GRAVITY = 32,
  MOVE_TINT = 64,
  MOVE_SPRITE = 128
};

enum { MODE_SINGLE, MODE_RANDOM, MODE_ANIMATED };

static zx_value emitter_value(zx_value self, const char *getter) {
  return u_get(gdx_invoke(self, getter, zxv_array()), "__particleValue");
}

static float emitter_random(float range) {
  zx_value stream = u_get(zxv_import("./math.c", "MathUtils"), "random");
  return (float)zxv_as_number(zxv_method0(stream, "nextFloat")) * range;
}

static float emitter_low(zx_value value) {
  float low = u_num(value, "lowMin"), high = u_num(value, "lowMax");
  return low + (high - low) * emitter_random(1);
}

static float emitter_high(zx_value value) {
  float low = u_num(value, "highMin"), high = u_num(value, "highMax");
  return low + (high - low) * emitter_random(1);
}

static float emitter_scale(zx_value value, float percent) {
  return zxv_as_number(particle_curve(value, percent, 0, zxv_null(), 0));
}

static int emitter_on(zx_value value, const char *flag) {
  return zxv_truth(u_get(value, flag));
}

static int emitter_moving(zx_value value) {
  return zxv_length(u_get(value, "timeline")) > 1;
}

/* A high value is stored relative to the low one unless it already is. */
static float emitter_spread(zx_value value, float low) {
  float high = emitter_high(value);
  return emitter_on(value, "relative") ? high : high - low;
}

static zx_value emitter_slots(zx_value data) {
  zx_value active = u_get(data, "active");
  if (u_is_null(active)) {
    record_null();
  }
  return active;
}

static void emitter_allocate(zx_value data, int count) {
  zx_value active = zxv_array(), particles = zxv_array();
  for (int i = 0; i < count; i++) {
    u_push(active, zxv_boolean(0));
    u_push(particles, zxv_null());
  }
  u_set(data, "active", active);
  u_set(data, "particles", particles);
  u_number(data, "activeCount", 0);
}

static void emitter_life(zx_value self, zx_value data) {
  zx_value value = emitter_value(self, "getLife");
  int life = gdx_to_int(emitter_low(value)), diff = gdx_to_int(emitter_high(value));
  u_number(data, "life", life);
  u_number(data, "lifeDiff",
           emitter_on(value, "relative") ? diff : gdx_i32((double)diff - life));
}

static void emitter_life_offset(zx_value self, zx_value data) {
  zx_value value = emitter_value(self, "getLifeOffset");
  int offset = emitter_on(value, "active") ? gdx_to_int(emitter_low(value)) : 0,
      diff = gdx_to_int(emitter_high(value));
  u_number(data, "lifeOffset", offset);
  u_number(data, "lifeOffsetDiff",
           emitter_on(value, "relative") ? diff : gdx_i32((double)diff - offset));
}

static void emitter_restart(zx_value self, zx_value data) {
  zx_value delay = emitter_value(self, "getDelay"),
           emission = emitter_value(self, "getEmission");
  u_number(data, "delay", emitter_on(delay, "active") ? emitter_low(delay) : 0);
  u_number(data, "delayTimer", 0);
  u_number(self, "durationTimer",
           (float)u_num(self, "durationTimer") - (float)u_num(self, "duration"));
  u_number(self, "duration", emitter_low(emitter_value(self, "getDuration")));
  int rate = gdx_to_int(emitter_low(emission)),
      spread = gdx_to_int(emitter_high(emission));
  u_number(data, "emission", rate);
  u_number(data, "emissionDiff",
           emitter_on(emission, "relative") ? spread : gdx_i32((double)spread - rate));
  if (!emitter_on(emitter_value(self, "getLife"), "independent")) {
    emitter_life(self, data);
  }
  if (!emitter_on(emitter_value(self, "getLifeOffset"), "independent")) {
    emitter_life_offset(self, data);
  }
  static const char *const getters[] = {"getSpawnWidth", "getSpawnHeight"};
  static const char *const fields[] = {"spawnWidth", "spawnHeight"};
  static const char *const spreads[] = {"spawnWidthDiff", "spawnHeightDiff"};
  for (int i = 0; i < 2; i++) {
    zx_value value = emitter_value(self, getters[i]);
    float low = emitter_low(value);
    u_number(data, fields[i], low);
    u_number(data, spreads[i], emitter_spread(value, low));
  }
  zx_value angle = emitter_value(self, "getAngle"),
           stretch = emitter_value(self, "getYScale"),
           rotation = emitter_value(self, "getRotation");
  int flags = 0;
  if (emitter_on(angle, "active") && emitter_moving(angle)) {
    flags |= MOVE_ANGLE;
  }
  if (emitter_on(emitter_value(self, "getVelocity"), "active")) {
    flags |= MOVE_VELOCITY;
  }
  if (emitter_moving(emitter_value(self, "getXScale")) ||
      (emitter_on(stretch, "active") && emitter_moving(stretch))) {
    flags |= MOVE_SCALE;
  }
  if (emitter_on(rotation, "active") && emitter_moving(rotation)) {
    flags |= MOVE_ROTATION;
  }
  if (emitter_on(emitter_value(self, "getWind"), "active")) {
    flags |= MOVE_WIND;
  }
  if (emitter_on(emitter_value(self, "getGravity"), "active")) {
    flags |= MOVE_GRAVITY;
  }
  if (emitter_moving(emitter_value(self, "getTint"))) {
    flags |= MOVE_TINT;
  }
  if (u_num(u_get(data, "getSpriteMode"), "__ordinal") == MODE_ANIMATED) {
    flags |= MOVE_SPRITE;
  }
  u_number(data, "updateFlags", flags);
}

/* A particle property that moves from its low value along the value's curve. */
static float particle_track(zx_value particle, zx_value value, const char *base,
                            const char *diff, float percent) {
  return (float)u_num(particle, base) +
         (float)u_num(particle, diff) * emitter_scale(value, percent);
}

static void particle_start(zx_value particle, zx_value value, const char *base,
                           const char *diff, float size) {
  float low = emitter_low(value) / size;
  u_number(particle, base, low);
  float high = emitter_high(value) / size;
  u_number(particle, diff, emitter_on(value, "relative") ? high : high - low);
}

static void particle_size(zx_value self, zx_value particle, float percent) {
  zx_value wide = emitter_value(self, "getXScale"),
           tall = emitter_value(self, "getYScale");
  float x = particle_track(particle, wide, "_xScale", "_xScaleDiff", percent);
  if (emitter_on(tall, "active")) {
    float y = particle_track(particle, tall, "_yScale", "_yScaleDiff", percent);
    zxv_method2(particle, "setScale", zxv_number(x), zxv_number(y));
  } else {
    zxv_method1(particle, "setScale", zxv_number(x));
  }
}

static void particle_tint(zx_value self, zx_value data, zx_value particle,
                          zx_value color, float percent) {
  float alpha = particle_track(particle, emitter_value(self, "getTransparency"),
                               "_transparency", "_transparencyDiff", percent);
  float r = u_at_number(color, 0), g = u_at_number(color, 1), b = u_at_number(color, 2);
  if (emitter_on(data, "isPremultipliedAlpha")) {
    r *= alpha;
    g *= alpha;
    b *= alpha;
    alpha *= emitter_on(data, "isAdditive") ? 0 : 1;
  }
  gdx_invoke(particle, "setColor",
             zxv_list(zxv_number(r), zxv_number(g), zxv_number(b), zxv_number(alpha)));
}

static void particle_frame(zx_value data, zx_value particle, float percent) {
  zx_value sprites = u_get(data, "getSprites");
  int size = u_num(sprites, "size"), frame = gdx_to_int(percent * size);
  frame = frame < size - 1 ? frame : size - 1;
  if (u_num(particle, "_frame") == frame) {
    return;
  }
  zx_value sprite = zxv_method1(sprites, "get", zxv_number(frame));
  float width = zxv_as_number(zxv_method0(particle, "getWidth")),
        height = zxv_as_number(zxv_method0(particle, "getHeight"));
  zx_value w = zxv_method0(sprite, "getWidth"), h = zxv_method0(sprite, "getHeight");
  zxv_method1(particle, "setRegion", sprite);
  zxv_method2(particle, "setSize", w, h);
  zxv_method2(particle, "setOrigin", zxv_method0(sprite, "getOriginX"),
              zxv_method0(sprite, "getOriginY"));
  zxv_method2(particle, "translate",
              zxv_number((width - (float)zxv_as_number(w)) * .5f),
              zxv_number((height - (float)zxv_as_number(h)) * .5f));
  u_number(particle, "_frame", frame);
}

static void particle_turn(zx_value self, zx_value particle, float percent, int aligned,
                          float angle) {
  float rotation = particle_track(particle, emitter_value(self, "getRotation"), "_turn",
                                  "_turnDiff", percent);
  zxv_method1(particle, "setRotation",
              zxv_number(aligned ? rotation + angle : rotation));
}

static int particle_step(zx_value self, zx_value data, zx_value particle, float delta,
                         int millis) {
  int life = (int)u_num(particle, "_currentLife") - millis,
      flags = u_num(data, "updateFlags"), aligned = emitter_on(data, "isAligned");
  if (life <= 0) {
    return 0;
  }
  u_number(particle, "_currentLife", life);
  float percent = 1 - (float)life / (float)u_num(particle, "_life");
  if (flags & MOVE_SCALE) {
    particle_size(self, particle, percent);
  }
  if (flags & MOVE_VELOCITY) {
    float velocity = particle_track(particle, emitter_value(self, "getVelocity"),
                                    "_velocity", "_velocityDiff", percent) *
                     delta;
    float x, y;
    if (flags & MOVE_ANGLE) {
      float angle = particle_track(particle, emitter_value(self, "getAngle"), "_angle",
                                   "_angleDiff", percent);
      x = velocity * gdx_sin(angle, 1, 1);
      y = velocity * gdx_sin(angle, 1, 0);
      if (flags & MOVE_ROTATION) {
        particle_turn(self, particle, percent, aligned, angle);
      }
    } else {
      x = velocity * (float)u_num(particle, "_angleCos");
      y = velocity * (float)u_num(particle, "_angleSin");
      if (aligned || flags & MOVE_ROTATION) {
        particle_turn(self, particle, percent, aligned, u_num(particle, "_angle"));
      }
    }
    if (flags & MOVE_WIND) {
      x += particle_track(particle, emitter_value(self, "getWind"), "_wind",
                          "_windDiff", percent) *
           delta;
    }
    if (flags & MOVE_GRAVITY) {
      y += particle_track(particle, emitter_value(self, "getGravity"), "_gravity",
                          "_gravityDiff", percent) *
           delta;
    }
    zxv_method2(particle, "translate", zxv_number(x), zxv_number(y));
  } else if (flags & MOVE_ROTATION) {
    particle_turn(self, particle, percent, 0, 0);
  }
  zx_value color = u_get(particle, "_tint");
  if (flags & MOVE_TINT) {
    color = zxv_method1(zxv_method0(self, "getTint"), "getColor", zxv_number(percent));
  }
  particle_tint(self, data, particle, color, percent);
  if (flags & MOVE_SPRITE) {
    particle_frame(data, particle, percent);
  }
  return 1;
}

/* Moves a spawn position into the emitter's shape. An ellipse edge also aims the
 * particle outwards unless its angle follows a timeline. */
static void particle_place(zx_value self, zx_value data, zx_value particle,
                           float percent, float at[2]) {
  zx_value shape = emitter_value(self, "getSpawnShape");
  zx_value form = u_get(u_get(shape, "shape"), "__name");
  if (zxv_equal(form, zxv_string("point"))) {
    return;
  }
  float width = (float)u_num(data, "spawnWidth") +
                (float)u_num(data, "spawnWidthDiff") *
                    emitter_scale(emitter_value(self, "getSpawnWidth"), percent);
  float height = (float)u_num(data, "spawnHeight") +
                 (float)u_num(data, "spawnHeightDiff") *
                     emitter_scale(emitter_value(self, "getSpawnHeight"), percent);
  if (zxv_equal(form, zxv_string("square"))) {
    at[0] += emitter_random(width) - width * .5f;
    at[1] += emitter_random(height) - height * .5f;
    return;
  }
  if (zxv_equal(form, zxv_string("line"))) {
    if (width != 0) {
      float along = width * emitter_random(1);
      at[0] += along;
      at[1] += along * (height / width);
    } else {
      at[1] += height * emitter_random(1);
    }
    return;
  }
  float rx = width * .5f, ry = height * .5f;
  if (rx == 0 || ry == 0) {
    return;
  }
  float ratio = rx / ry;
  if (emitter_on(shape, "edges")) {
    int side = u_num(u_get(shape, "side"), "__ordinal");
    float angle = emitter_random(side ? 179 : 360);
    if (side == 1) {
      angle = -angle;
    }
    float c = gdx_sin(angle, 1, 1), s = gdx_sin(angle, 1, 0);
    at[0] += c * rx;
    at[1] += s * rx / ratio;
    if (!((int)u_num(data, "updateFlags") & MOVE_ANGLE)) {
      u_number(particle, "_angle", angle);
      u_number(particle, "_angleCos", c);
      u_number(particle, "_angleSin", s);
    }
    return;
  }
  float x, y;
  do {
    x = emitter_random(width) - rx;
    y = emitter_random(width) - rx;
  } while (!(x * x + y * y <= rx * rx));
  at[0] += x;
  at[1] += y / ratio;
}

static zx_value emitter_new_particle(zx_value self, zx_value data, zx_value sprite) {
  zx_value particle = zxv_method1(self, "newParticle", sprite);
  zxv_method2(particle, "flip", u_get(data, "flipX"), u_get(data, "flipY"));
  return particle;
}

static void emitter_activate(zx_value self, zx_value data, int index) {
  zx_value sprites = u_get(data, "getSprites"), particles = u_get(data, "particles"),
           particle = u_at(particles, index),
           sprite = u_num(u_get(data, "getSpriteMode"), "__ordinal") == MODE_RANDOM
                        ? zxv_method0(sprites, "random")
                        : zxv_method0(sprites, "first");
  if (u_is_null(particle)) {
    particle = emitter_new_particle(self, data, sprite);
    zxv_set(particles, zxv_number(index), particle);
  } else {
    zxv_method1(particle, "set", sprite);
  }
  float percent = (float)u_num(self, "durationTimer") / (float)u_num(self, "duration");
  zx_value life = emitter_value(self, "getLife"),
           offset = emitter_value(self, "getLifeOffset"),
           velocity = emitter_value(self, "getVelocity"),
           aim = emitter_value(self, "getAngle"),
           tall = emitter_value(self, "getYScale"),
           rotation = emitter_value(self, "getRotation");
  if (emitter_on(life, "independent")) {
    emitter_life(self, data);
  }
  if (emitter_on(offset, "independent")) {
    emitter_life_offset(self, data);
  }
  int span = gdx_i32(u_num(data, "life") + gdx_to_int((float)u_num(data, "lifeDiff") *
                                                      emitter_scale(life, percent)));
  u_number(particle, "_life", span);
  u_number(particle, "_currentLife", span);
  if (emitter_on(velocity, "active")) {
    particle_start(particle, velocity, "_velocity", "_velocityDiff", 1);
  }
  particle_start(particle, aim, "_angle", "_angleDiff", 1);
  float angle = 0;
  if (!((int)u_num(data, "updateFlags") & MOVE_ANGLE)) {
    angle = particle_track(particle, aim, "_angle", "_angleDiff", 0);
    u_number(particle, "_angle", angle);
    u_number(particle, "_angleCos", gdx_sin(angle, 1, 1));
    u_number(particle, "_angleSin", gdx_sin(angle, 1, 0));
  }
  float width = zxv_as_number(zxv_method0(sprite, "getWidth")),
        height = zxv_as_number(zxv_method0(sprite, "getHeight"));
  particle_start(particle, emitter_value(self, "getXScale"), "_xScale", "_xScaleDiff",
                 width);
  if (emitter_on(tall, "active")) {
    particle_start(particle, tall, "_yScale", "_yScaleDiff", height);
  }
  particle_size(self, particle, 0);
  if (emitter_on(rotation, "active")) {
    particle_start(particle, rotation, "_turn", "_turnDiff", 1);
    particle_turn(self, particle, 0, emitter_on(data, "isAligned"), angle);
  }
  static const char *const forces[] = {"getWind", "getGravity"};
  static const char *const bases[] = {"_wind", "_gravity"};
  static const char *const diffs[] = {"_windDiff", "_gravityDiff"};
  for (int i = 0; i < 2; i++) {
    zx_value force = emitter_value(self, forces[i]);
    if (emitter_on(force, "active")) {
      particle_start(particle, force, bases[i], diffs[i], 1);
    }
  }
  zx_value color = zxv_method1(zxv_method0(self, "getTint"), "getColor", zxv_number(0));
  u_set(particle, "_tint", zxv_list(u_at(color, 0), u_at(color, 1), u_at(color, 2)));
  zx_value fade = emitter_value(self, "getTransparency");
  float alpha = emitter_low(fade);
  u_number(particle, "_transparency", alpha);
  u_number(particle, "_transparencyDiff", emitter_high(fade) - alpha);

  float at[2] = {(float)u_num(data, "getX"), (float)u_num(data, "getY")};
  static const char *const offsets[] = {"getXOffsetValue", "getYOffsetValue"};
  for (int i = 0; i < 2; i++) {
    zx_value shift = emitter_value(self, offsets[i]);
    if (emitter_on(shift, "active")) {
      at[i] += emitter_low(shift);
    }
  }
  particle_place(self, data, particle, percent, at);
  gdx_invoke(particle, "setBounds",
             zxv_list(zxv_number(at[0] - width * .5f), zxv_number(at[1] - height * .5f),
                      zxv_number(width), zxv_number(height)));
  int skip =
      gdx_to_int((float)u_num(data, "lifeOffset") +
                 (float)u_num(data, "lifeOffsetDiff") * emitter_scale(offset, percent));
  if (skip > 0) {
    skip = skip >= span ? span - 1 : skip;
    particle_step(self, data, particle, skip / 1000.0f, skip);
  }
}

static void emitter_add(zx_value self, zx_value data, int count) {
  int used = u_num(data, "activeCount"),
      room = (int)u_num(data, "getMaxParticleCount") - used;
  count = count < room ? count : room;
  if (count == 0) {
    return;
  }
  zx_value active = emitter_slots(data);
  int added = 0;
  for (int i = 0; i < zxv_length(active) && added < count; i++) {
    if (!zxv_truth(u_at(active, i))) {
      emitter_activate(self, data, i);
      zxv_set(active, zxv_number(i), zxv_boolean(1));
      added++;
    }
  }
  u_number(data, "activeCount", used + count);
}

/* Advances the delay, duration and emission clocks and spawns what is due. A timed
 * draw() counts the particles from before this call, as libGDX does. */
static void emitter_emit(zx_value self, zx_value data, int millis, int drawing) {
  int drawn = u_num(data, "activeCount");
  float waited = u_num(data, "delayTimer"), timer;
  if (waited < (float)u_num(data, "delay")) {
    u_number(data, "delayTimer", waited + (float)millis);
    return;
  }
  if (zxv_truth(u_get(data, "firstUpdate"))) {
    u_set(data, "firstUpdate", zxv_boolean(0));
    emitter_add(self, data, 1);
  }
  timer = u_num(self, "durationTimer");
  if (timer < (float)u_num(self, "duration")) {
    u_number(self, "durationTimer", timer + (float)millis);
  } else if (!emitter_on(data, "isContinuous") ||
             emitter_on(data, "getAllowCompletion")) {
    return;
  } else {
    emitter_restart(self, data);
  }
  int pending = gdx_i32(u_num(data, "emissionDelta") + millis);
  u_number(data, "emissionDelta", pending);
  float percent = (float)u_num(self, "durationTimer") / (float)u_num(self, "duration");
  float interval = (float)u_num(data, "emission") +
                   (float)u_num(data, "emissionDiff") *
                       emitter_scale(emitter_value(self, "getEmission"), percent);
  if (interval > 0) {
    interval = 1000 / interval;
    if ((float)pending >= interval) {
      int count = gdx_to_int((float)pending / interval),
          room = (int)u_num(data, "getMaxParticleCount") -
                 (drawing ? drawn : (int)u_num(data, "activeCount"));
      count = count < room ? count : room;
      pending = gdx_to_int((float)pending - (float)count * interval);
      pending = gdx_to_int(fmodf((float)pending, interval));
      u_number(data, "emissionDelta", pending);
      emitter_add(self, data, count);
    }
  }
  int missing = (int)u_num(data, "getMinParticleCount") -
                (drawing ? drawn : (int)u_num(data, "activeCount"));
  if (missing > 0) {
    emitter_add(self, data, missing);
  }
}

static void emitter_blend(zx_value batch, int source, int target) {
  zxv_method2(batch, "setBlendFunction", zxv_number(source), zxv_number(target));
}

/* Steps live particles, draws them, or both, in slot order. */
static void emitter_pass(zx_value self, zx_value data, zx_value batch, int stepping,
                         float delta, int millis) {
  int premultiplied = emitter_on(data, "isPremultipliedAlpha"),
      additive = emitter_on(data, "isAdditive"), drawing = !u_is_undefined(batch);
  if (drawing) {
    if (u_is_null(batch)) {
      record_null();
    }
    emitter_blend(batch, premultiplied ? 1 : 770, !premultiplied && additive ? 1 : 771);
  }
  zx_value active = emitter_slots(data), particles = u_get(data, "particles");
  int live = u_num(data, "activeCount");
  for (int i = 0; i < zxv_length(active); i++) {
    if (!zxv_truth(u_at(active, i))) {
      continue;
    }
    zx_value particle = u_at(particles, i);
    if (stepping && !particle_step(self, data, particle, delta, millis)) {
      zxv_set(active, zxv_number(i), zxv_boolean(0));
      live--;
    } else if (drawing) {
      zxv_method1(particle, "draw", batch);
    }
  }
  u_number(data, "activeCount", live);
  if (drawing && emitter_on(data, "cleansUpBlendFunction") &&
      (additive || premultiplied)) {
    emitter_blend(batch, 770, 771);
  }
}

static void emitter_sprites(zx_value data, zx_value sprites) {
  u_set(data, "getSprites", sprites);
  if (u_is_null(sprites)) {
    record_null();
  }
  int size = u_num(sprites, "size"),
      mode = u_num(u_get(data, "getSpriteMode"), "__ordinal");
  if (size == 0) {
    return;
  }
  emitter_slots(data);
  zx_value particles = u_get(data, "particles");
  for (int i = 0; i < zxv_length(particles) && !u_is_null(u_at(particles, i)); i++) {
    zx_value particle = u_at(particles, i), sprite;
    if (mode == MODE_ANIMATED) {
      float life = u_num(particle, "_currentLife"), whole = u_num(particle, "_life");
      int frame = gdx_to_int((1 - life / whole) * size);
      frame = frame < size - 1 ? frame : size - 1;
      u_number(particle, "_frame", frame);
      sprite = zxv_method1(sprites, "get", zxv_number(frame));
    } else {
      sprite = mode == MODE_RANDOM ? zxv_method0(sprites, "random")
                                   : zxv_method0(sprites, "first");
    }
    zxv_method1(particle, "setRegion", sprite);
    zxv_method2(particle, "setOrigin", zxv_method0(sprite, "getOriginX"),
                zxv_method0(sprite, "getOriginY"));
  }
}

static zx_value emitter_bounds(zx_value data) {
  zx_value box = u_get(data, "bounds");
  if (u_is_null(box)) {
    box = zxv_call0(zxv_import("./vector3.c", "BoundingBox"));
    u_set(data, "bounds", box);
  }
  zx_value active = emitter_slots(data), particles = u_get(data, "particles");
  zxv_method0(box, "inf");
  for (int i = 0; i < zxv_length(active); i++) {
    if (zxv_truth(u_at(active, i))) {
      zx_value r = zxv_method0(u_at(particles, i), "getBoundingRectangle");
      float x = u_num(r, "x"), y = u_num(r, "y"), w = u_num(r, "width"),
            h = u_num(r, "height");
      zxv_method3(box, "ext", zxv_number(x), zxv_number(y), zxv_number(0));
      zxv_method3(box, "ext", zxv_number(x + w), zxv_number(y + h), zxv_number(0));
    }
  }
  return box;
}

enum {
  EA_ADD,
  EA_ADD_MANY,
  EA_UPDATE,
  EA_DRAW,
  EA_START,
  EA_RESET,
  EA_SPRITES,
  EA_ALLOCATE,
  EA_FLIP,
  EA_BOUNDS,
  EA_COUNT,
  EA_GET_SPRITES,
  EA_PARTICLES,
  EA_SAVE,
  EA_LOAD
};

static const char *emitter_actions[] = {"addParticle",
                                        "addParticles",
                                        "update",
                                        "draw",
                                        "start",
                                        "reset",
                                        "setSprites",
                                        "preAllocateParticles",
                                        "setFlip",
                                        "getBoundingBox",
                                        "getActiveCount",
                                        "getSprites",
                                        "getParticles",
                                        "save",
                                        "load"};

static void emitter_reset(zx_value self, zx_value data, int start) {
  u_number(data, "emissionDelta", 0);
  u_set(self, "durationTimer", u_get(self, "duration"));
  zx_value active = emitter_slots(data);
  zxv_method1(active, "fill", zxv_boolean(0));
  u_number(data, "activeCount", 0);
  if (start) {
    zxv_method0(self, "start");
  }
}

static void emitter_save(zx_value self, zx_value data, zx_value out);
static void emitter_load(zx_value self, zx_value data, zx_value in);

static zx_value emitter_action(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           data = u_get(self, "__emitter");
  int op = u_int(binding, 1);
  if (op == EA_ADD || op == EA_ADD_MANY) {
    emitter_add(self, data, op == EA_ADD ? 1 : u_int(args, 0));
  } else if (op == EA_UPDATE || op == EA_DRAW) {
    int drawing = op == EA_DRAW, timed = !drawing || zxv_length(args) > 1;
    zx_value batch = drawing ? first : zxv_undefined();
    float delta = timed ? (float)u_at_number(args, drawing) : 0,
          clock = (float)u_num(data, "accumulator") + delta * 1000;
    if (!timed) {
      emitter_pass(self, data, batch, 0, 0, 0);
      return zxv_undefined();
    }
    int millis = clock < 1 ? 0 : gdx_to_int(clock);
    u_number(data, "accumulator", clock - (float)millis);
    if (clock < 1) {
      if (drawing) {
        zxv_method1(self, "draw", batch);
      }
    } else if (drawing) {
      emitter_pass(self, data, batch, 1, delta, millis);
      emitter_emit(self, data, millis, 1);
    } else {
      emitter_emit(self, data, millis, 0);
      emitter_pass(self, data, batch, 1, delta, millis);
    }
  } else if (op == EA_START) {
    u_set(data, "firstUpdate", zxv_boolean(1));
    u_set(data, "getAllowCompletion", zxv_boolean(0));
    emitter_restart(self, data);
  } else if (op == EA_RESET) {
    emitter_reset(self, data, u_is_undefined(first) || zxv_truth(first));
  } else if (op == EA_SPRITES) {
    emitter_sprites(data, first);
  } else if (op == EA_ALLOCATE) {
    zx_value sprites = u_get(data, "getSprites");
    if (!u_num(sprites, "size")) {
      particle_error("IllegalStateException",
                     zxv_string("ParticleEmitter.setSprites() must have been called "
                                "before preAllocateParticles()"));
    }
    emitter_slots(data);
    zx_value particles = u_get(data, "particles");
    for (int i = 0; i < zxv_length(particles); i++) {
      if (u_is_null(u_at(particles, i))) {
        zxv_set(particles, zxv_number(i),
                emitter_new_particle(self, data, zxv_method0(sprites, "first")));
      }
    }
  } else if (op == EA_FLIP) {
    zx_value particles = u_get(data, "particles");
    u_set(data, "flipX", first);
    u_set(data, "flipY", u_at(args, 1));
    for (int i = 0; !u_is_null(particles) && i < zxv_length(particles); i++) {
      if (!u_is_null(u_at(particles, i))) {
        zxv_method2(u_at(particles, i), "flip", first, u_at(args, 1));
      }
    }
  } else if (op == EA_BOUNDS) {
    return emitter_bounds(data);
  } else if (op == EA_SAVE) {
    emitter_save(self, data, first);
  } else if (op == EA_LOAD) {
    emitter_load(self, data, first);
  } else {
    return u_get(data, op == EA_COUNT         ? "activeCount"
                       : op == EA_GET_SPRITES ? "getSprites"
                                              : "particles");
  }
  return zxv_undefined();
}

static zx_value particle_new(zx_value unused, zx_value args) {
  zx_value self = zxv_call1(zxv_import("./contracts.c", "Sprite"),
                            u_is_undefined(u_at(args, 0)) ? zxv_null() : u_at(args, 0));
  static const char *const zero[] = {
      "_life",       "_currentLife", "_frame",       "_angleCos",   "_angleSin",
      "_turn",       "_turnDiff",    "_xScale",      "_xScaleDiff", "_yScale",
      "_yScaleDiff", "_velocity",    "_velocityDiff"};
  for (int i = 0; i < u_count(zero); i++) {
    u_number(self, zero[i], 0);
  }
  u_set(self, "_tint", zxv_null());
  return gdx_identify(self, "com.badlogic.gdx.graphics.g2d.ParticleEmitter.Particle");
}

static void emitter_motion_init(zx_value self, zx_value data, zx_value source) {
  static const char *const zero[] = {
      "delay",          "delayTimer",  "emission",        "emissionDiff",
      "emissionDelta",  "accumulator", "activeCount",     "life",
      "lifeDiff",       "lifeOffset",  "lifeOffsetDiff",  "spawnWidth",
      "spawnWidthDiff", "spawnHeight", "spawnHeightDiff", "updateFlags"};
  static const char *const flags[] = {"firstUpdate", "flipX", "flipY"};
  static const char *const none[] = {"active", "particles", "bounds"};
  for (int i = 0; i < u_count(zero); i++) {
    u_number(data, zero[i], 0);
  }
  for (int i = 0; i < 3; i++) {
    u_set(data, flags[i], zxv_boolean(0));
    u_set(data, none[i], zxv_null());
  }
  zx_value list = zxv_import("./collections.c", "Array");
  if (u_is_undefined(source)) {
    u_set(data, "getSprites", zxv_call0(list));
  } else {
    zx_value sprites = zxv_method0(source, "getSprites");
    if (u_is_null(sprites)) {
      record_null();
    }
    u_set(data, "getSprites", zxv_call1(list, sprites));
    emitter_allocate(data, u_num(data, "getMaxParticleCount"));
  }
  zx_value methods;
  if (gdx_class(self, "emitter_motion", 0, &methods)) {
    gdx_share_self(methods, "newParticle", particle_new);
    for (int i = 0; i < u_count(emitter_actions); i++) {
      gdx_share(methods, emitter_actions[i], emitter_action, i, 0);
    }
  }
}

/* Files list these sections in this order. X and Y scale carry the one legacy
 * header, a single scale section. */
static const char *const emitter_sections[] = {
    "Delay -",         "getDelay",        "Duration - ",
    "getDuration",     "Count - ",        "",
    "Emission - ",     "getEmission",     "Life - ",
    "getLife",         "Life Offset - ",  "getLifeOffset",
    "X Offset - ",     "getXOffsetValue", "Y Offset - ",
    "getYOffsetValue", "Spawn Shape - ",  "getSpawnShape",
    "Spawn Width - ",  "getSpawnWidth",   "Spawn Height - ",
    "getSpawnHeight",  "X Scale - ",      "getXScale",
    "Y Scale - ",      "getYScale",       "Velocity - ",
    "getVelocity",     "Angle - ",        "getAngle",
    "Rotation - ",     "getRotation",     "Wind - ",
    "getWind",         "Gravity - ",      "getGravity",
    "Tint - ",         "getTint",         "Transparency - ",
    "getTransparency"};
static const char *const emitter_options[] = {
    "attached", "continuous", "aligned", "additive", "behind", "premultipliedAlpha"};
static const char *const emitter_option_keys[] = {"isAttached", "isContinuous",
                                                  "isAligned",  "isAdditive",
                                                  "isBehind",   "isPremultipliedAlpha"};

static void emitter_save(zx_value self, zx_value data, zx_value out) {
  zx_value name = u_get(data, "getName"), paths = u_get(data, "getImagePaths");
  particle_write(out, u_is_null(name) ? zxv_string("null") : name);
  for (int i = 0; i < u_count(emitter_sections); i += 2) {
    particle_write(out, zxv_concat(zxv_string("- "), zxv_string(emitter_sections[i])));
    if (!emitter_sections[i + 1][0]) {
      particle_put(out, zxv_string("min"),
                   zxv_to_string(u_get(data, "getMinParticleCount")));
      particle_put(out, zxv_string("max"),
                   zxv_to_string(u_get(data, "getMaxParticleCount")));
    } else {
      zxv_method1(gdx_invoke(self, emitter_sections[i + 1], zxv_array()), "save", out);
    }
  }
  particle_write(out, zxv_string("- Options - "));
  for (int i = 0; i < u_count(emitter_options); i++) {
    particle_put(out, zxv_string(emitter_options[i]),
                 particle_flag_text(u_get(data, emitter_option_keys[i])));
  }
  particle_put(out, zxv_string("spriteMode"),
               zxv_method0(u_get(data, "getSpriteMode"), "toString"));
  particle_write(out, zxv_string("- Image Paths -"));
  for (int i = 0; i < u_num(paths, "size"); i++) {
    zx_value path = zxv_method1(paths, "get", zxv_number(i));
    particle_write(out, u_is_null(path) ? zxv_string("null") : path);
  }
  particle_write(out, zxv_string(""));
}

static zx_value emitter_required(zx_value line) {
  if (u_is_null(line)) {
    record_null();
  }
  return line;
}

static zx_value emitter_parse(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), in = u_at(binding, 1),
           data = u_get(self, "__emitter"), line;
  u_set(data, "getName", particle_read(in, zxv_string("name")));
  for (int i = 0; i < u_count(emitter_sections); i += 2) {
    const char *getter = emitter_sections[i + 1];
    line = particle_read_line(in);
    if (!getter[0]) {
      int least = particle_integer(particle_read(in, zxv_string("minParticleCount")));
      zxv_method1(self, "setMinParticleCount", zxv_number(least));
      int most = particle_integer(particle_read(in, zxv_string("maxParticleCount")));
      zxv_method1(self, "setMaxParticleCount", zxv_number(most));
      continue;
    }
    int uniform =
        !strcmp(getter, "getXScale") &&
        zxv_equal(particle_trim(emitter_required(line)), zxv_string("- Scale -"));
    zxv_method1(gdx_invoke(self, getter, zxv_array()), "load", in);
    if (uniform) {
      zxv_method1(zxv_method0(self, "getYScale"), "setActive", zxv_boolean(0));
      i += 2;
    }
  }
  particle_read_line(in);
  for (int i = 0; i < 5; i++) {
    zx_value text = particle_read(in, zxv_string(emitter_options[i]));
    u_set(data, emitter_option_keys[i], zxv_boolean(particle_true(text)));
  }
  line = emitter_required(particle_read_line(in));
  if (zxv_starts_with(line, zxv_string("premultipliedAlpha"))) {
    u_set(data, emitter_option_keys[5],
          zxv_boolean(particle_true(particle_tail(line))));
    line = emitter_required(particle_read_line(in));
  }
  if (zxv_starts_with(line, zxv_string("spriteMode"))) {
    u_set(data, "getSpriteMode",
          zxv_method1(zxv_import("./contracts.c", "SpriteMode"), "valueOf",
                      particle_tail(line)));
    particle_read_line(in);
  }
  zx_value paths = zxv_call0(zxv_import("./collections.c", "Array"));
  while (!u_is_null(line = particle_read_line(in)) && zxv_length(line)) {
    zxv_method1(paths, "add", line);
  }
  zxv_method1(self, "setImagePaths", paths);
  return zxv_undefined();
}

/* Reader failures pass through. Anything else names the emitter it broke. */
static void emitter_load(zx_value self, zx_value data, zx_value in) {
  zx_value result = zxv_protect(zxv_bind(emitter_parse, zxv_list(self, in))),
           error = u_at(result, 1), name = u_get(data, "getName");
  if (zxv_truth(u_at(result, 0))) {
    return;
  }
  zx_value message = u_is_object(error) ? u_get(error, "message") : zxv_undefined();
  if (u_is_null(name) ||
      (u_is_object(error) &&
       zxv_equal(u_get(error, "name"), zxv_string("IOException"))) ||
      (zxv_is_string(message) && zxv_starts_with(message, zxv_string("IOException")))) {
    zxv_throw(error);
  }
  zxv_throw(zxv_record("name", zxv_string("RuntimeException"), "message",
                       zxv_concat(zxv_string("Error parsing emitter: "), name), "cause",
                       error));
}
#endif
