#ifndef GDX_PARTICLE_INFLUENCERS_H
#define GDX_PARTICLE_INFLUENCERS_H

/* Influencers of sizes, places, colors, pictures, models and child controllers. */
static void size_activate(zx_value self, int kind, int first, int count) {
  zx_value value = u_get(self, "value"), sizes = pc_data(self, "__values"),
           range = pc_data(self, "__range");
  int stride = pc_stride(self, "__values"), step = pc_stride(self, "__range");
  float factor = 1;
  if (kind == K_SCALE) {
    factor = u_num(u_get(u_get(self, "controller"), "scale"), "x");
  }
  for (int n = 0; n < count; n++) {
    int at = (first + n) * step;
    pc_range(value, range, at, factor);
    pc_put(sizes, (first + n) * stride, pc_blend(value, range, at, 0));
  }
}

static zx_value size_hook(zx_value self, int kind, int op, zx_value args) {
  if (op == PC_ALLOCATE) {
    if (kind == K_SIMPLE) {
      px_throw("NullPointerException", zxv_null());
    }
    pc_add(self, "__values", "Scale");
    pc_add_shared(self, "__range", "Interpolation");
    pc_add(self, "__life", "Life");
  } else if (op == PC_ACTIVATE) {
    size_activate(self, kind, u_int(args, 0), u_int(args, 1));
  } else if (op == PC_UPDATE) {
    zx_value value = u_get(self, "value"), sizes = pc_data(self, "__values"),
             range = pc_data(self, "__range"), life = pc_data(self, "__life");
    int stride = pc_stride(self, "__values"), step = pc_stride(self, "__range"),
        beat = pc_stride(self, "__life");
    for (int i = 0, n = pc_size(self); i < n; i++) {
      pc_put(sizes, i * stride,
             pc_blend(value, range, i * step, pc_at(life, i * beat + 2)));
    }
  }
  return zxv_undefined();
}

static zx_value spawn_hook(zx_value self, int op, zx_value args) {
  zx_value shape = u_get(self, "spawnShapeValue");
  if (op == PC_INIT) {
    zxv_method0(shape, "init");
  } else if (op == PC_START) {
    zxv_method0(shape, "start");
  } else if (op == PC_ALLOCATE) {
    pc_add(self, "__places", "Position");
    pc_add(self, "__turns", "Rotation3D");
  } else if (op == PC_ACTIVATE) {
    zx_value controller = u_get(self, "controller"), place = pc_vector(),
             transform = u_get(controller, "transform"),
             places = pc_data(self, "__places"), turns = pc_data(self, "__turns");
    int first = u_int(args, 0), count = u_int(args, 1),
        stride = pc_stride(self, "__places"), step = pc_stride(self, "__turns");
    for (int i = first; i < first + count; i++) {
      zxv_method2(shape, "spawn", place,
                  u_get(u_get(controller, "emitter"), "percent"));
      zxv_method1(place, "mul", transform);
      pc_put(places, i * stride, u_num(place, "x"));
      pc_put(places, i * stride + 1, u_num(place, "y"));
      pc_put(places, i * stride + 2, u_num(place, "z"));
    }
    for (int i = first; i < first + count; i++) {
      pc_put_turn(turns, i * step, pc_turn(transform));
    }
  }
  return zxv_undefined();
}

static zx_value color_hook(zx_value self, int kind, int op, zx_value args) {
  if (op == PC_ALLOCATE) {
    pc_add(self, "__colors", "Color");
    if (kind == K_COLOR_SINGLE) {
      pc_add_shared(self, "__range", "Interpolation");
      pc_add(self, "__life", "Life");
    }
    return zxv_undefined();
  }
  if (kind == K_COLOR || (op != PC_ACTIVATE && op != PC_UPDATE) ||
      (kind == K_COLOR_RANDOM && op == PC_UPDATE)) {
    return zxv_undefined();
  }
  zx_value colors = pc_data(self, "__colors");
  int stride = pc_stride(self, "__colors"),
      first = op == PC_UPDATE ? 0 : u_int(args, 0),
      count = op == PC_UPDATE ? pc_size(self) : u_int(args, 1);
  if (kind == K_COLOR_RANDOM) {
    zx_value random = pc_random();
    for (int i = first; i < first + count; i++) {
      for (int k = 0; k < 4; k++) {
        pc_put(colors, i * stride + k, gdx_draw(random));
      }
    }
    return zxv_undefined();
  }
  zx_value alpha = u_get(self, "alphaValue"), color = u_get(self, "colorValue"),
           range = pc_data(self, "__range"), life = pc_data(self, "__life");
  int step = pc_stride(self, "__range"), beat = pc_stride(self, "__life");
  for (int i = first; i < first + count; i++) {
    float percent = pc_at(life, i * beat + 2);
    if (op == PC_ACTIVATE) {
      float start = pc_low(alpha), diff = pc_high(alpha) - start;
      zxv_method3(color, "getColor", zxv_number(0), colors, zxv_number(i * stride));
      pc_put(colors, i * stride + 3, start + diff * pc_scale(alpha, percent));
      pc_put(range, i * step, start);
      pc_put(range, i * step + 1, diff);
    } else {
      zxv_method3(color, "getColor", zxv_number(percent), colors,
                  zxv_number(i * stride));
      pc_put(colors, i * stride + 3, pc_blend(alpha, range, i * step, percent));
    }
  }
  return zxv_undefined();
}

static const char *const aspect_fields[] = {"u", "v", "u2", "v2", "halfInvAspectRatio"};

static void aspect_read(zx_value self, zx_value region) {
  u_set(self, "u", zxv_method0(region, "getU"));
  u_set(self, "v", zxv_method0(region, "getV"));
  u_set(self, "u2", zxv_method0(region, "getU2"));
  u_set(self, "v2", zxv_method0(region, "getV2"));
  float high = zxv_as_number(zxv_method0(region, "getRegionHeight")),
        wide = zxv_as_number(zxv_method0(region, "getRegionWidth"));
  u_number(self, "halfInvAspectRatio", 0.5f * (high / wide));
}

static zx_value aspect_set(zx_value self, zx_value args) {
  zx_value from = pc_present(u_at(args, 0));
  if (!u_is_undefined(u_get(from, "halfInvAspectRatio"))) {
    for (int i = 0; i < u_count(aspect_fields); i++) {
      u_set(self, aspect_fields[i], u_get(from, aspect_fields[i]));
    }
    u_set(self, "imageName", u_get(from, "imageName"));
  } else {
    aspect_read(self, from);
    if (component_is(from, "com.badlogic.gdx.graphics.g2d.TextureAtlas.AtlasRegion")) {
      u_set(self, "imageName", u_get(from, "name"));
    }
  }
  return zxv_undefined();
}

static zx_value aspect_update(zx_value self, zx_value args) {
  zx_value name = u_get(self, "imageName");
  if (!u_is_null(name)) {
    aspect_read(self,
                pc_present(zxv_method1(pc_present(u_at(args, 0)), "findRegion", name)));
  }
  return zxv_undefined();
}

static zx_value aspect_new(zx_value unused, zx_value args) {
  zx_value self = zxv_object();
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    for (int i = 0; i < u_count(aspect_fields); i++) {
      gdx_share_number(methods, aspect_fields[i], 0);
    }
    gdx_share_self(methods, "set", aspect_set);
    gdx_share_self(methods, "updateUV", aspect_update);
    gdx_identify(methods, INFLUENCERS "RegionInfluencer.AspectTextureRegion");
  }
  zxv_set_prototype(self, methods);
  for (int i = 0; i < u_count(aspect_fields); i++) {
    zxv_set(self, zxv_string(aspect_fields[i]), gdx_field_number(zxv_number(0), 0));
  }
  u_set(self, "imageName", zxv_null());

  if (gdx_count(args)) {
    aspect_set(self, args);
  }
  return self;
}

static void region_put(zx_value self, int particle, zx_value region) {
  zx_value data = pc_data(self, "__regions");
  int at = particle * pc_stride(self, "__regions");
  pc_present(region);
  for (int i = 0; i < 4; i++) {
    pc_put(data, at + i, u_num(region, aspect_fields[i]));
  }
  pc_put(data, at + 4, 0.5f);
  pc_put(data, at + 5, u_num(region, aspect_fields[4]));
}

static zx_value region_hook(zx_value self, int kind, int op, zx_value args) {
  zx_value regions = u_get(self, "regions");
  if (op == PC_ALLOCATE) {
    pc_add(self, "__regions", "TextureRegion");
    if (kind == K_REGION_ANIMATED) {
      pc_add(self, "__life", "Life");
    }
  } else if (op == PC_INIT && kind == K_REGION_SINGLE) {
    zx_value region = pc_item(regions, 0);
    int most = u_num(u_get(u_get(self, "controller"), "emitter"), "maxParticleCount");
    for (int i = 0; i < most; i++) {
      region_put(self, i, region);
    }
  } else if (op == PC_ACTIVATE && kind == K_REGION_RANDOM) {
    for (int i = 0; i < u_int(args, 1); i++) {
      region_put(self, u_int(args, 0) + i, zxv_method0(regions, "random"));
    }
  } else if (op == PC_UPDATE && kind == K_REGION_ANIMATED) {
    zx_value life = pc_data(self, "__life");
    int stride = pc_stride(self, "__life"), last = (int)u_num(regions, "size") - 1;
    for (int i = 0, n = pc_size(self); i < n; i++) {
      int index = pc_int(pc_at(life, i * stride + 2) * (float)last);
      region_put(self, i, zxv_method1(regions, "get", zxv_number(index)));
    }
  }
  return zxv_undefined();
}

static zx_value region_add(zx_value self, zx_value args) {
  zx_value items = pc_spread(args), regions = u_get(self, "regions");
  for (int i = 0; i < zxv_length(items); i++) {
    zxv_method1(regions, "add", aspect_new(zxv_null(), zxv_list(u_at(items, i))));
  }
  return zxv_undefined();
}

static zx_value region_name(zx_value self, zx_value args) {
  u_set(self, "atlasName", u_at(args, 0));
  return zxv_undefined();
}

static zx_value region_clear(zx_value self, zx_value args) {
  u_set(self, "atlasName", zxv_null());
  zxv_method0(u_get(self, "regions"), "clear");
  return zxv_undefined();
}

static void region_make(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0),
           regions = zxv_call2(zxv_import("./collections.c", "Array"), zxv_boolean(0),
                               zxv_number(zxv_is_number(first) ? u_int(args, 0) : 1));
  u_set(self, "atlasName", zxv_null());
  u_set(self, "regions", regions);
  zx_value methods;
  if (gdx_class(self, "region", 0, &methods)) {
    gdx_share_self(methods, "add", region_add);
    gdx_share_self(methods, "clear", region_clear);
    gdx_share_self(methods, "setAtlasName", region_name);
  }

  if (!gdx_count(args)) {
    zx_value whole = aspect_new(zxv_null(), zxv_array());
    u_number(whole, "u2", 1);
    u_number(whole, "v2", 1);
    u_number(whole, "halfInvAspectRatio", 0.5);
    zxv_method1(regions, "add", whole);
  } else if (!u_is_undefined(u_get(first, "regions")) &&
             component_is(first, component_names[K_REGION])) {
    zx_value from = u_get(first, "regions");
    for (int i = 0; i < u_num(from, "size"); i++) {
      zxv_method1(regions, "add", aspect_new(zxv_null(), zxv_list(pc_item(from, i))));
    }
  } else if (component_is(first, "com.badlogic.gdx.graphics.Texture")) {
    region_add(
        self, zxv_list(zxv_call1(zxv_import("./contracts.c", "TextureRegion"), first)));
  } else if (!zxv_is_number(first)) {
    region_add(self, args);
  }
}

static zx_value pool_take(zx_value self) {
  zx_value pool = u_get(self, "__pool");
  return zxv_length(pool) ? zxv_method0(pool, "pop") : zxv_undefined();
}

static zx_value model_instance(zx_value model) {
  return zxv_call1(zxv_import("./records.c", "ModelInstance"), model);
}

static zx_value model_hook(zx_value self, int kind, int op, zx_value args) {
  zx_value models = u_get(self, "models");
  if (op == PC_ALLOCATE) {
    pc_add(self, "__models", "ModelInstance");
  } else if (op == PC_INIT && kind == K_MODEL_SINGLE) {
    zx_value first = zxv_method0(models, "first"), data = pc_data(self, "__models");
    int most = u_num(u_get(u_get(self, "controller"), "emitter"), "maxParticleCount");
    for (int i = 0; i < most; i++) {
      channel_check(data, i);
      zxv_set(data, zxv_number(i), model_instance(first));
    }
  } else if (kind == K_MODEL_RANDOM && op == PC_INIT) {
    u_set(self, "__pool", zxv_array());
  } else if (kind == K_MODEL_RANDOM && (op == PC_ACTIVATE || op == PC_KILL)) {
    zx_value data = pc_data(self, "__models");
    for (int i = u_int(args, 0), end = i + u_int(args, 1); i < end; i++) {
      channel_check(data, i);
      zx_value item = op == PC_ACTIVATE ? pool_take(self) : u_at(data, i);
      if (op == PC_KILL) {
        if (u_is_null(item)) {
          px_throw("IllegalArgumentException", zxv_string("object cannot be null."));
        }
        u_push(u_get(self, "__pool"), item);
        item = zxv_null();
      } else if (u_is_undefined(item)) {
        item = model_instance(zxv_method0(models, "random"));
      }
      zxv_set(data, zxv_number(i), item);
    }
  }
  return zxv_undefined();
}

static zx_value child_make(zx_value self) {
  zx_value made =
      zxv_method0(pc_present(zxv_method0(u_get(self, "templates"), "random")), "copy");
  zxv_method0(made, "init");
  return made;
}

static void child_drain(zx_value self) {
  zx_value pool = u_get(self, "__pool");
  while (zxv_length(pool)) {
    zxv_method0(zxv_method0(pool, "pop"), "dispose");
  }
}

static void child_dispose(zx_value self) {
  if (u_is_null(u_get(self, "controller"))) {
    return;
  }
  for (int i = 0, n = pc_size(self); i < n; i++) {
    zx_value data = pc_data(self, "__children");
    channel_check(data, i);
    if (!u_is_null(u_at(data, i))) {
      zxv_method0(u_at(data, i), "dispose");
      zxv_set(data, zxv_number(i), zxv_null());
    }
  }
}

static zx_value child_hook(zx_value self, int kind, int op, zx_value args) {
  int random = kind == K_CHILD_RANDOM;
  if (op == PC_ALLOCATE) {
    pc_add(self, "__children", "ParticleController");
  } else if (op == PC_DISPOSE) {
    if (random) {
      child_drain(self);
    }
    child_dispose(self);
  } else if (op == PC_END) {
    for (int i = 0, n = pc_size(self); i < n; i++) {
      zx_value data = pc_data(self, "__children");
      channel_check(data, i);
      zxv_method0(pc_present(u_at(data, i)), "end");
    }
  } else if (op == PC_INIT && kind == K_CHILD_SINGLE) {
    zx_value first = zxv_method0(u_get(self, "templates"), "first"),
             data = pc_data(self, "__children");
    for (int i = 0, n = u_num(pc_particles(self), "capacity"); i < n; i++) {
      zx_value made = zxv_method0(pc_present(first), "copy");
      zxv_method0(made, "init");
      zxv_set(data, zxv_number(i), made);
    }
  } else if (op == PC_INIT && random) {
    child_drain(self);
    int most = u_num(u_get(u_get(self, "controller"), "emitter"), "maxParticleCount");
    for (int i = 0; i < most; i++) {
      u_push(u_get(self, "__pool"), child_make(self));
    }
  } else if (kind != K_CHILD && (op == PC_ACTIVATE || op == PC_KILL)) {
    zx_value data = pc_data(self, "__children");
    for (int i = u_int(args, 0), end = i + u_int(args, 1); i < end; i++) {
      channel_check(data, i);
      zx_value child = u_at(data, i);
      if (op == PC_ACTIVATE) {
        if (random) {
          child = pool_take(self);
          child = u_is_undefined(child) ? child_make(self) : child;
        }
        zxv_method0(pc_present(child), "start");
      } else {
        zxv_method0(pc_present(child), "end");
        if (random) {
          u_push(u_get(self, "__pool"), child);
          child = zxv_null();
        }
      }
      zxv_set(data, zxv_number(i), child);
    }
  }
  return zxv_undefined();
}

static zx_value child_channel(zx_value self) {
  pc_find(self, "__children", "ParticleController");
  if (u_is_null(u_get(self, "__children"))) {
    px_throw("GdxRuntimeException",
             zxv_string("ParticleController channel not found, specify an influencer "
                        "which will allocate it please."));
  }
  return zxv_undefined();
}

static zx_value finalizer_hook(zx_value self, int op) {
  if (op == PC_ALLOCATE) {
    pc_add(self, "__places", "Position");
  } else if (op == PC_INIT) {
    child_channel(self);
    pc_find(self, "__sizes", "Scale");
    pc_find(self, "__turns", "Rotation3D");
  } else if (op == PC_UPDATE) {
    zx_value places = pc_data(self, "__places");
    int sized = u_is_object(u_get(self, "__sizes")),
        turned = u_is_object(u_get(self, "__turns"));
    for (int i = 0, n = pc_size(self); i < n; i++) {
      int at = i * pc_stride(self, "__places");
      zx_value child = u_at(pc_data(self, "__children"), i), list = zxv_array();
      for (int k = 0; k < 3; k++) {
        u_push(list, zxv_number(pc_at(places, at + k)));
      }
      for (int k = 0; k < 4; k++) {
        u_push(list, zxv_number(turned ? pc_at(pc_data(self, "__turns"),
                                               i * pc_stride(self, "__turns") + k)
                                       : k == 3));
      }
      u_push(list, zxv_number(sized ? pc_at(pc_data(self, "__sizes"), i) : 1));
      gdx_invoke(pc_present(child), "setTransform", list);
      zxv_method0(child, "update");
    }
  }
  return zxv_undefined();
}
#endif
