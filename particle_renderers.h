#ifndef GDX_PARTICLE_RENDERERS_H
#define GDX_PARTICLE_RENDERERS_H

/* Renderers hand the channels of a controller to a batch. */
#define BATCHES PARTICLES "batches."

static const char *renderer_batch(int kind) {
  return kind == K_BILLBOARD ? BATCHES "BillboardParticleBatch"
         : kind == K_POINT   ? BATCHES "PointSpriteParticleBatch"
                             : BATCHES "ModelInstanceParticleBatch";
}

static void renderer_channel(zx_value self, zx_value data, const char *field,
                             const char *name, const char *start) {
  zx_value first = zxv_method0(pc_channel(start), "get");
  u_set(data, field,
        zxv_method2(pc_particles(self), "addChannel", pc_channel(name), first));
}

static void instance_place(zx_value data, int i) {
  zx_value model = pc_present(u_at(pc_data(data, "modelInstanceChannel"), i)),
           places = pc_data(data, "positionChannel"), list = zxv_array();
  int at = i * pc_stride(data, "positionChannel");
  for (int k = 0; k < 3; k++) {
    u_push(list, zxv_number(pc_at(places, at + k)));
  }
  int turned = u_is_object(u_get(data, "rotationChannel"));
  for (int k = 0; k < 4; k++) {
    float part = k == 3;
    if (turned) {
      part = pc_at(pc_data(data, "rotationChannel"),
                   i * pc_stride(data, "rotationChannel") + k);
    }
    u_push(list, zxv_number(part));
  }
  float size = 1;
  if (u_is_object(u_get(data, "scaleChannel"))) {
    size = pc_at(pc_data(data, "scaleChannel"), i);
  }
  for (int k = 0; k < 3; k++) {
    u_push(list, zxv_number(size));
  }
  gdx_invoke(u_get(model, "transform"), "set", list);
  if (!u_is_object(u_get(data, "colorChannel"))) {
    return;
  }
  zx_value material = zxv_method1(u_get(model, "materials"), "get", zxv_number(0)),
           colors = pc_data(data, "colorChannel"),
           diffuse = zxv_method1(
               material, "get",
               u_get(zxv_import("./records.c", "ColorAttribute"), "Diffuse")),
           blend = zxv_method1(
               material, "get",
               u_get(zxv_import("./records.c", "BlendingAttribute"), "Type")),
           color = u_get(pc_present(diffuse), "color");
  at = i * pc_stride(data, "colorChannel");
  u_number(color, "r", pc_at(colors, at));
  u_number(color, "g", pc_at(colors, at + 1));
  u_number(color, "b", pc_at(colors, at + 2));
  if (u_is_object(blend)) {
    u_number(blend, "opacity", pc_at(colors, at + 3));
  }
}

static void renderer_draw(zx_value self) {
  zxv_method1(pc_present(u_get(self, "batch")), "draw", u_get(self, "renderData"));
}

static zx_value renderer_hook(zx_value self, int kind, int op, zx_value args) {
  zx_value data = u_get(self, "renderData");
  if (op == PC_SET && !u_is_null(data)) {
    u_set(data, "controller", u_at(args, 0));
  }
  if (kind == K_CHILDREN) {
    if (op == PC_INIT) {
      child_channel(self);
    } else if (op == PC_UPDATE) {
      for (int i = 0, n = pc_size(self); i < n; i++) {
        zxv_method0(pc_present(u_at(pc_data(self, "__children"), i)), "draw");
      }
    }
  } else if (op == PC_ALLOCATE && kind != K_RENDERER) {
    u_set(data, "positionChannel",
          zxv_method1(pc_particles(self), "addChannel", pc_channel("Position")));
    if (kind != K_INSTANCE) {
      renderer_channel(self, data, "regionChannel", "TextureRegion",
                       "TextureRegionInitializer");
      renderer_channel(self, data, "colorChannel", "Color", "ColorInitializer");
      renderer_channel(self, data, "scaleChannel", "Scale", "ScaleInitializer");
      renderer_channel(self, data, "rotationChannel", "Rotation2D",
                       "Rotation2dInitializer");
    }
  } else if (op == PC_INIT && kind == K_INSTANCE) {
    static const char *const fields[] = {"modelInstanceChannel", "colorChannel",
                                         "scaleChannel", "rotationChannel"};
    static const char *const names[] = {"ModelInstance", "Color", "Scale",
                                        "Rotation3D"};
    for (int i = 0; i < u_count(fields); i++) {
      u_set(data, fields[i],
            zxv_method1(pc_particles(self), "getChannel", pc_channel(names[i])));
    }
  } else if (op == PC_UPDATE) {
    if (kind == K_INSTANCE) {
      for (int i = 0, n = pc_size(self); i < n; i++) {
        instance_place(data, i);
      }
    }
    renderer_draw(self);
  }
  return zxv_undefined();
}

static zx_value renderer_fits(zx_value binding, zx_value args) {
  int kind = u_int(binding, 1);
  zx_value batch = u_at(args, 0);
  return zxv_boolean(kind != K_CHILDREN && u_is_object(batch) &&
                     component_is(batch, renderer_batch(kind)));
}

static zx_value renderer_batch_set(zx_value self, zx_value args) {
  int fits = zxv_truth(zxv_method1(self, "isCompatible", u_at(args, 0)));
  if (fits) {
    u_set(self, "batch", u_at(args, 0));
  }
  return zxv_boolean(fits);
}

static void renderer_make(zx_value self, int kind, zx_value args) {
  int which = kind == K_BILLBOARD ? 1 : kind == K_POINT ? 2 : 3;
  u_set(self, "batch", zxv_null());
  u_set(self, "renderData",
        kind == K_CHILDREN || kind == K_RENDERER
            ? zxv_null()
            : render_data_new(zxv_number(which), zxv_array()));
  zx_value methods;
  if (gdx_class(self, "renderer", kind, &methods)) {
    if (kind != K_RENDERER) {
      gdx_share(methods, "isCompatible", renderer_fits, kind, 0);
    }
    gdx_share_self(methods, "setBatch", renderer_batch_set);
  }

  if (gdx_count(args)) {
    renderer_batch_set(self, args);
  }
}

enum { MB_BEGIN, MB_DRAW, MB_END, MB_SAVE, MB_LOAD, MB_COUNT, MB_COLLECT };

static zx_value model_batch_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), held = u_get(self, "__held");
  switch (u_int(binding, 1)) {
  case MB_BEGIN:
    u_set(self, "__held", zxv_array());
    u_number(self, "__count", 0);
    break;
  case MB_DRAW: {
    u_push(held, first);
    zx_value controller = pc_present(u_get(pc_present(first), "controller")),
             particles = pc_present(u_get(controller, "particles"));
    u_number(self, "__count", u_num(self, "__count") + u_num(particles, "size"));
    break;
  }
  case MB_COUNT:
    return u_get(self, "__count");
  case MB_COLLECT:
    for (int i = 0; i < zxv_length(held); i++) {
      zx_value data = pc_present(u_at(held, i)),
               particles = u_get(u_get(data, "controller"), "particles");
      for (int k = 0; k < u_num(particles, "size"); k++) {
        zxv_method2(pc_present(u_at(pc_data(data, "modelInstanceChannel"), k)),
                    "getRenderables", first, u_at(args, 1));
      }
    }
    break;
  }
  return zxv_undefined();
}

static zx_value model_batch_new(zx_value unused, zx_value args) {
  zx_value self = zxv_record("__held", zxv_array(), "__count", zxv_number(0));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "begin", "draw", "end", "save", "load", "getBufferedCount", "getRenderables"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], model_batch_method, i, 0);
    }
    gdx_implement(methods, BATCHES "ParticleBatch");
    gdx_implement(methods, CONFIGURABLE);
    gdx_implement(methods, "com.badlogic.gdx.graphics.g3d.RenderableProvider");
    gdx_identify(methods, BATCHES "ModelInstanceParticleBatch");
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
