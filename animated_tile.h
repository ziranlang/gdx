#ifndef GDX_ANIMATED_TILE_H
#define GDX_ANIMATED_TILE_H

/* AnimatedTiledMapTile from libGDX 1.14.2 (Apache-2.0). All animated tiles follow one
 * clock, which a renderer moves once a frame. */
#define ANIMATED_TILE "com.badlogic.gdx.maps.tiled.tiles.AnimatedTiledMapTile"

enum {
  ANIMATED_INDEX,
  ANIMATED_FRAME,
  ANIMATED_REGION,
  ANIMATED_X,
  ANIMATED_Y,
  ANIMATED_NO_REGION,
  ANIMATED_NO_OFFSET,
  ANIMATED_TIMES,
  ANIMATED_SET_TIMES,
  ANIMATED_FRAMES,
  ANIMATED_PROPERTIES,
  ANIMATED_OBJECTS
};

static void animated_fail(zx_value text) {
  file_fail("GdxRuntimeException", text, zxv_null());
}

static zx_value animated_tick(zx_value clock, zx_value args) {
  zx_value now = zxv_method0(zxv_import("./math.c", "TimeUtils"), "millis");
  u_number(clock, "time", zxv_as_number(now) - u_num(clock, "start"));
  return zxv_undefined();
}

static int animated_index(zx_value self) {
  zx_value times = u_get(self, "_times");
  int loop = u_num(self, "_loop");
  if (!loop) {
    file_fail("ArithmeticException", zxv_string("/ by zero"), zxv_null());
  }
  int now = fmod(u_num(u_get(self, "_clock"), "time"), loop);
  for (int i = 0; i < zxv_length(times); i++) {
    int time = u_int(times, i);
    if (now <= time) {
      return i;
    }
    now -= time;
  }
  animated_fail(zxv_string("Could not determine current animation frame in "
                           "AnimatedTiledMapTile.  This should never happen."));
  return 0;
}

static zx_value animated_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op <= ANIMATED_Y) {
    int index = animated_index(self);
    zx_value frame = u_at(u_get(self, "_frames"), index);
    if (op <= ANIMATED_FRAME) {
      return op == ANIMATED_INDEX ? zxv_number(index) : frame;
    }
    return op == ANIMATED_REGION ? zxv_method0(frame, "getTextureRegion")
           : op == ANIMATED_X    ? zxv_method0(frame, "getOffsetX")
                                 : zxv_method0(frame, "getOffsetY");
  }
  if (op == ANIMATED_NO_REGION || op == ANIMATED_NO_OFFSET) {
    animated_fail(op == ANIMATED_NO_REGION
                      ? zxv_string("Cannot set the texture region of "
                                   "AnimatedTiledMapTile.")
                      : zxv_string("Cannot set offset of AnimatedTiledMapTile."));
  }
  if (op == ANIMATED_TIMES || op == ANIMATED_FRAMES) {
    return u_get(self, op == ANIMATED_TIMES ? "_times" : "_frames");
  }
  if (op == ANIMATED_SET_TIMES) {
    zx_value times = u_at(args, 0);
    int count = zxv_length(times), have = zxv_length(u_get(self, "_times"));
    double loop = 0;
    if (count != have) {
      char text[128];
      snprintf(text, sizeof text,
               "Cannot set %d frame intervals. The given int[] must have a size of %d.",
               count, have);
      animated_fail(zxv_string(text));
    }
    for (int i = 0; i < count; i++) {
      loop += zxv_as_number(u_at(times, i));
    }
    u_set(self, "_times", times);
    u_number(self, "_loop", gdx_i32(loop));
    return zxv_undefined();
  }
  const char *key = op == ANIMATED_OBJECTS ? "_objects" : "_properties";
  zx_value held = u_get(self, key);
  if (u_is_null(held)) {
    held = op == ANIMATED_OBJECTS
               ? zxv_call0(zxv_import("./contracts.c", "MapObjects"))
               : zxv_call0(zxv_import("./contracts.c", "MapProperties"));
    u_set(self, key, held);
  }
  return held;
}

static zx_value animated_field(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  const char *key = u_int(binding, 1) ? "_blend" : "_id";
  if (!u_int(binding, 2)) {
    return u_get(self, key);
  }
  u_set(self, key,
        u_int(binding, 1) ? u_at(args, 0) : gdx_field_number(u_at(args, 0), 1));
  return zxv_undefined();
}

static zx_value animated_new(zx_value clock, zx_value args) {
  zx_value first = u_at(args, 0), tiles = u_at(args, 1), frames = zxv_array(),
           times = zxv_array();
  int steady = zxv_is_number(first), count = u_num(tiles, "size");
  int listed = steady ? count : (int)u_num(first, "size");
  double loop = 0;
  if (listed > count) {
    file_fail("ArrayIndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  for (int i = 0; i < count; i++) {
    zxv_append(frames,
               i < listed ? zxv_method1(tiles, "get", zxv_number(i)) : zxv_null());
  }
  for (int i = 0; i < listed; i++) {
    int time = steady ? (int)((float)zxv_as_number(first) * 1000.0f)
                      : (int)zxv_as_number(zxv_method1(first, "get", zxv_number(i)));
    zxv_append(times, zxv_number(time));
    loop += time;
  }
  zx_value self = zxv_record("_frames", frames, "_times", times, "_loop",
                             zxv_number(gdx_i32(loop)), "_id", zxv_number(0), "_clock",
                             clock, "_objects", zxv_null(), "_properties", zxv_null());
  u_set(self, "_blend", u_get(zxv_import("./contracts.c", "BlendMode"), "ALPHA"));

  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    const struct {
      const char *name;
      int op;
    } methods[] = {{"getCurrentFrameIndex", ANIMATED_INDEX},
                   {"getCurrentFrame", ANIMATED_FRAME},
                   {"getTextureRegion", ANIMATED_REGION},
                   {"setTextureRegion", ANIMATED_NO_REGION},
                   {"getOffsetX", ANIMATED_X},
                   {"setOffsetX", ANIMATED_NO_OFFSET},
                   {"getOffsetY", ANIMATED_Y},
                   {"setOffsetY", ANIMATED_NO_OFFSET},
                   {"getAnimationIntervals", ANIMATED_TIMES},
                   {"setAnimationIntervals", ANIMATED_SET_TIMES},
                   {"getFrameTiles", ANIMATED_FRAMES},
                   {"getProperties", ANIMATED_PROPERTIES},
                   {"getObjects", ANIMATED_OBJECTS}};

    static const char *const fields[] = {"getId", "setId", "getBlendMode",
                                         "setBlendMode"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i].name, animated_call, methods[i].op, 0);
    }
    for (int i = 0; i < 4; i++) {
      gdx_share(shared, fields[i], animated_field, i / 2, i % 2);
    }
    gdx_implement(shared, MAP_TILED "TiledMapTile");
    gdx_identify(shared, ANIMATED_TILE);
  }
  zxv_set_prototype(self, shared);

  return self;
}

static zx_value animated_class(void) {
  zx_value now = zxv_method0(zxv_import("./math.c", "TimeUtils"), "millis"),
           clock = zxv_record("start", now, "time", zxv_number(0)),
           type = gdx_register(zxv_bind(animated_new, clock), ANIMATED_TILE, 0, NULL);
  u_set(type, "updateAnimationBaseTime", zxv_bind(animated_tick, clock));
  return type;
}
#endif
