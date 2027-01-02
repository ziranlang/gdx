#ifndef GDX_CHANNEL_INITIALIZERS_H
#define GDX_CHANNEL_INITIALIZERS_H

/* The first values that ParticleChannels gives to each particle of a channel. */
static zx_value initializer_run(zx_value kind, zx_value args) {
  static const float starts[][6] = {
      {0, 0, 1, 1, 0.5f, 0.5f}, {1}, {1}, {1, 0}, {0, 0, 0, 1}};
  static const int widths[] = {6, 1, 1, 2, 4};
  zx_value channel = u_at(args, 0), data = u_get(channel, "data");
  int which = zxv_as_number(kind), length = zxv_length(data),
      filled = which == 1 || which == 2,
      step = filled ? 1 : u_num(channel, "strideSize");
  for (int i = 0; i < length; i += step) {
    for (int k = 0; k < widths[which]; k++) {
      /* Upstream sets x, y and z of a rotation in one statement, z first. */
      if (i + (which == 4 && k < 2 ? 2 : k) >= length) {
        zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
      }
      zxv_set(data, zxv_number(i + k), zxv_number(starts[which][k]));
    }
  }
  return zxv_undefined();
}

static const char *const initializer_names[] = {
    PARTICLE_CHANNELS_CLASS ".TextureRegionInitializer",
    PARTICLE_CHANNELS_CLASS ".ColorInitializer",
    PARTICLE_CHANNELS_CLASS ".ScaleInitializer",
    PARTICLE_CHANNELS_CLASS ".Rotation2dInitializer",
    PARTICLE_CHANNELS_CLASS ".Rotation3dInitializer"};

static zx_value initializer_new(zx_value kind, zx_value args) {
  zx_value self = zxv_record("init", zxv_bind(initializer_run, kind));
  gdx_implement(self, "com.badlogic.gdx.graphics.g3d.particles.ParallelArray."
                      "ChannelInitializer");
  return gdx_identify(self, initializer_names[(int)zxv_as_number(kind)]);
}

static zx_value initializer_shared(zx_value type, zx_value args) {
  zx_value held = u_get(type, "__instance");
  if (u_is_undefined(held)) {
    held = initializer_new(u_get(type, "__kind"), args);
    u_set(type, "__instance", held);
  }
  return held;
}

static void channel_initializers(zx_value channels) {
  static const char *const names[] = {"TextureRegionInitializer", "ColorInitializer",
                                      "ScaleInitializer", "Rotation2dInitializer",
                                      "Rotation3dInitializer"};
  for (int i = 0; i < u_count(names); i++) {
    zx_value type =
        gdx_register(zxv_bind(initializer_new, zxv_number(i)), initializer_names[i],
                     GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, NULL);
    u_number(type, "__kind", i);
    u_set(type, "get", zxv_bind(initializer_shared, type));
    u_set(channels, names[i], type);
  }
}
#endif
