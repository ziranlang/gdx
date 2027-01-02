#ifndef GDX_PARTICLE_DYNAMICS_H
#define GDX_PARTICLE_DYNAMICS_H

/* Forces and turns that move 3D particles, and the influencer that sums them. */
static float pc_wave(const char *name, float degrees) {
  return zxv_as_number(gdx_invoke(zxv_import("./math.c", "MathUtils"), name,
                                  zxv_list(zxv_number(degrees))));
}

static void modifier_allocate(zx_value self, int kind) {
  if (kind == K_FACE) {
    pc_add(self, "__turns", "Rotation3D");
    pc_add(self, "__forces", "Acceleration");
    return;
  }
  pc_add(self, "__life", "Life");
  if (kind >= K_STRENGTH) {
    pc_add_shared(self, "__strength", "Interpolation");
  }
  if (kind >= K_ANGULAR) {
    pc_add_shared(self, "__angles", "Interpolation4");
  }
  if (kind == K_SPIN) {
    pc_add(self, "__spins", "AngularVelocity2D");
  } else if (kind == K_TUMBLE) {
    pc_add(self, "__turns", "Rotation3D");
    pc_add(self, "__forces", "AngularVelocity3D");
  } else if (kind > K_STRENGTH && kind != K_ANGULAR) {
    pc_add(self, "__forces", "Acceleration");
  }
  if (kind == K_CENTRIPETAL || kind == K_TANGENT) {
    pc_add(self, "__places", "Position");
  }
}

static void modifier_activate(zx_value self, int kind, int first, int count) {
  if (kind < K_STRENGTH) {
    return;
  }
  zx_value data = pc_data(self, "__strength");
  int stride = pc_stride(self, "__strength");
  for (int i = first; i < first + count; i++) {
    pc_range(u_get(self, "strengthValue"), data, i * stride, 1);
  }
  if (kind < K_ANGULAR) {
    return;
  }
  data = pc_data(self, "__angles");
  stride = pc_stride(self, "__angles");
  for (int i = first; i < first + count; i++) {
    pc_range(u_get(self, "thetaValue"), data, i * stride, 1);
    pc_range(u_get(self, "phiValue"), data, i * stride + 2, 1);
  }
}

static void face_update(zx_value self) {
  zx_value turns = pc_data(self, "__turns"), forces = pc_data(self, "__forces"),
           z = pc_vector(), y = pc_vector(), x = pc_vector(),
           up = u_get(zxv_import("./vector3.c", "Vector3"), "Y"),
           turn = zxv_call0(zxv_import("./math.c", "Quaternion"));
  int step = pc_stride(self, "__turns"), stride = pc_stride(self, "__forces");
  for (int i = 0, n = pc_size(self); i < n; i++) {
    int at = i * stride;
    pc_set3(z, pc_at(forces, at), pc_at(forces, at + 1), pc_at(forces, at + 2));
    zxv_method0(z, "nor");
    zxv_method1(y, "set", z);
    zxv_method1(y, "crs", up);
    zxv_method0(y, "nor");
    zxv_method1(y, "crs", z);
    zxv_method0(y, "nor");
    zxv_method1(x, "set", y);
    zxv_method1(x, "crs", z);
    zxv_method0(x, "nor");
    zx_value axes = zxv_list(zxv_boolean(0));
    static const char *const names[] = {"x", "y", "z"};
    for (int k = 0; k < 3; k++) {
      u_push(axes, u_get(x, names[k]));
      u_push(axes, u_get(y, names[k]));
      u_push(axes, u_get(z, names[k]));
    }
    gdx_invoke(turn, "setFromAxes", axes);
    pc_put_turn(turns, i * step, turn);
  }
}

static void modifier_aim(zx_value self, zx_value aim, int i, float percent) {
  zx_value angles = pc_data(self, "__angles");
  int at = i * pc_stride(self, "__angles");
  float phi = pc_blend(u_get(self, "phiValue"), angles, at + 2, percent),
        theta = pc_blend(u_get(self, "thetaValue"), angles, at, percent);
  float across = pc_wave("cosDeg", theta), along = pc_wave("sinDeg", theta),
        high = pc_wave("cosDeg", phi), wide = pc_wave("sinDeg", phi);
  pc_set3(aim, across * wide, high, along * wide);
}

static void pc_scl(zx_value vector, float factor) {
  zxv_method1(vector, "scl", zxv_number(factor));
}

static void modifier_update(zx_value self, int kind) {
  zx_value controller = u_get(self, "controller"),
           transform = u_get(controller, "transform"), life = pc_data(self, "__life"),
           strengths = pc_data(self, "__strength"), aim = pc_vector(),
           from = pc_vector(), center = pc_vector(), turn = zxv_null();
  int global = zxv_truth(u_get(self, "isGlobal")), beat = pc_stride(self, "__life"),
      step = pc_stride(self, "__strength"),
      placed = kind == K_CENTRIPETAL || kind == K_TANGENT;
  if (!global && placed) {
    zxv_method1(transform, "getTranslation", center);
  }
  if (!global && kind >= K_POLAR) {
    turn = pc_turn(transform);
  }
  for (int i = 0, n = pc_size(self); i < n; i++) {
    float percent = pc_at(life, i * beat + 2),
          strength =
              pc_blend(u_get(self, "strengthValue"), strengths, i * step, percent);
    if (kind == K_SPIN) {
      pc_move(pc_data(self, "__spins"), i * pc_stride(self, "__spins"), strength);
      continue;
    }
    if (kind >= K_ANGULAR) {
      modifier_aim(self, aim, i, percent);
    }
    if (placed) {
      zx_value places = pc_data(self, "__places");
      int at = i * pc_stride(self, "__places");
      pc_set3(from, pc_at(places, at), pc_at(places, at + 1), pc_at(places, at + 2));
      zxv_method1(from, "sub", center);
    }
    if (kind == K_TUMBLE) {
      pc_scl(aim, strength * (GDX_PI / 180));
    } else if (kind == K_CENTRIPETAL) {
      aim = zxv_method0(from, "nor");
      pc_scl(aim, strength);
    } else if (kind == K_BROWNIAN) {
      zx_value random = pc_random();
      float x = -1 + gdx_draw(random) * 2, y = -1 + gdx_draw(random) * 2,
            z = -1 + gdx_draw(random) * 2;
      pc_set3(aim, x, y, z);
      zxv_method0(aim, "nor");
      pc_scl(aim, strength);
    } else if (kind == K_POLAR) {
      zxv_method0(aim, "nor");
      pc_scl(aim, strength);
      if (!global) {
        zxv_method1(aim, "mul", turn);
      }
    } else if (kind == K_TANGENT) {
      if (!global) {
        zxv_method1(aim, "mul", turn);
      }
      zxv_method1(aim, "crs", from);
      zxv_method0(aim, "nor");
      pc_scl(aim, strength);
    }
    zx_value forces = pc_data(self, "__forces");
    int at = i * pc_stride(self, "__forces");
    pc_move(forces, at, u_num(aim, "x"));
    pc_move(forces, at + 1, u_num(aim, "y"));
    pc_move(forces, at + 2, u_num(aim, "z"));
  }
}

static zx_value modifier_hook(zx_value self, int kind, int op, zx_value args) {
  if (op == PC_ALLOCATE) {
    modifier_allocate(self, kind);
  } else if (op == PC_ACTIVATE) {
    modifier_activate(self, kind, u_int(args, 0), u_int(args, 1));
  } else if (op == PC_UPDATE && kind == K_FACE) {
    face_update(self);
  } else if (op == PC_UPDATE && kind > K_STRENGTH && kind != K_ANGULAR) {
    modifier_update(self, kind);
  }
  return zxv_undefined();
}

static void dynamics_allocate(zx_value self) {
  pc_find(self, "__forces", "Acceleration");
  if (u_is_object(u_get(self, "__forces"))) {
    pc_add(self, "__places", "Position");
    pc_add(self, "__before", "PreviousPosition");
  }
  pc_find(self, "__spins", "AngularVelocity2D");
  int flat = u_is_object(u_get(self, "__spins"));
  if (!flat) {
    pc_find(self, "__spins", "AngularVelocity3D");
  }
  int solid = !flat && u_is_object(u_get(self, "__spins"));
  if (flat || solid) {
    pc_add(self, "__turns", flat ? "Rotation2D" : "Rotation3D");
  }
  u_number(self, "__turning", flat ? 2 : solid ? 3 : 0);
}

static void dynamics_activate(zx_value self, int first, int count) {
  if (u_is_object(u_get(self, "__forces"))) {
    zx_value places = pc_data(self, "__places"), before = pc_data(self, "__before");
    int stride = pc_stride(self, "__places");
    for (int i = first; i < first + count; i++) {
      for (int k = 0; k < 3; k++) {
        pc_put(before, i * stride + k, pc_at(places, i * stride + k));
      }
    }
  }
  int turning = u_num(self, "__turning");
  if (turning) {
    zx_value turns = pc_data(self, "__turns");
    int stride = pc_stride(self, "__turns"), one = turning == 2 ? 0 : 3;
    for (int i = first; i < first + count; i++) {
      for (int k = 0; k < stride; k++) {
        pc_put(turns, i * stride + k, k == one);
      }
    }
  }
}

static void dynamics_clear(zx_value self, const char *field, int size) {
  zx_value data = pc_data(self, field);
  for (int i = 0, end = size * pc_stride(self, field); i < end; i++) {
    pc_put(data, i, 0);
  }
}

static void dynamics_turn(zx_value self, int turning, int size, float time) {
  zx_value turns = pc_data(self, "__turns"), spins = pc_data(self, "__spins"),
           spin = zxv_call0(zxv_import("./math.c", "Quaternion"));
  int stride = pc_stride(self, "__turns"), step = pc_stride(self, "__spins");
  for (int i = 0; i < size; i++) {
    int at = i * stride;
    if (turning == 2) {
      float angle = pc_at(spins, i) * time;
      if (angle != 0) {
        float across = pc_wave("cosDeg", angle), along = pc_wave("sinDeg", angle),
              x = pc_at(turns, at), y = pc_at(turns, at + 1);
        pc_put(turns, at, x * across - y * along);
        pc_put(turns, at + 1, y * across + x * along);
      }
      continue;
    }
    zx_value held = zxv_array();
    for (int k = 0; k < 4; k++) {
      u_push(held, zxv_number(pc_at(turns, at + k)));
    }
    gdx_invoke(spin, "set",
               zxv_list(zxv_number(pc_at(spins, i * step)),
                        zxv_number(pc_at(spins, i * step + 1)),
                        zxv_number(pc_at(spins, i * step + 2)), zxv_number(0)));
    gdx_invoke(spin, "mul", held);
    zxv_method1(spin, "mul", zxv_number(0.5f * time));
    gdx_invoke(spin, "add", held);
    zxv_method0(spin, "nor");
    pc_put_turn(turns, at, spin);
  }
}

static void dynamics_update(zx_value self, zx_value parts, int count) {
  zx_value controller = u_get(self, "controller");
  int size = pc_size(self), turning = u_num(self, "__turning"),
      pushed = u_is_object(u_get(self, "__forces"));
  if (pushed) {
    dynamics_clear(self, "__forces", size);
  }
  if (turning) {
    dynamics_clear(self, "__spins", size);
  }
  for (int i = 0; i < count; i++) {
    zxv_method0(pc_item(parts, i), "update");
  }
  if (pushed) {
    zx_value places = pc_data(self, "__places"), before = pc_data(self, "__before"),
             forces = pc_data(self, "__forces");
    int stride = pc_stride(self, "__places");
    float square = u_num(controller, "deltaTimeSqr");
    for (int i = 0; i < size; i++) {
      for (int k = i * stride; k < i * stride + 3; k++) {
        float at = pc_at(places, k);
        pc_put(places, k, 2 * at - pc_at(before, k) + pc_at(forces, k) * square);
        pc_put(before, k, at);
      }
    }
  }
  if (turning) {
    dynamics_turn(self, turning, size, u_num(controller, "deltaTime"));
  }
}

static zx_value dynamics_hook(zx_value self, int op, zx_value args) {
  zx_value parts = u_get(self, "velocities");
  int count = u_num(parts, "size");
  if (op == PC_UPDATE) {
    dynamics_update(self, parts, count);
    return zxv_undefined();
  }
  if (op == PC_ACTIVATE) {
    dynamics_activate(self, u_int(args, 0), u_int(args, 1));
  }
  for (int i = 0; i < count; i++) {
    zx_value part = pc_present(pc_item(parts, i));
    if (op == PC_ALLOCATE) {
      zxv_method0(part, "allocateChannels");
    } else if (op == PC_INIT) {
      zxv_method0(part, "init");
    } else if (op == PC_SET) {
      zxv_method1(part, "set", u_at(args, 0));
    } else if (op == PC_ACTIVATE) {
      zxv_method2(part, "activateParticles", u_at(args, 0), u_at(args, 1));
    }
  }
  if (op == PC_ALLOCATE) {
    dynamics_allocate(self);
  }
  return zxv_undefined();
}
#endif
