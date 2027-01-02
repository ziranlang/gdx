#ifndef GDX_REGULAR_EMITTER_H
#define GDX_REGULAR_EMITTER_H

static const char *const emitter_values[] = {
    "delayValue", "durationValue", "lifeOffsetValue", "lifeValue", "emissionValue"};
static const char *const emitter_state[] = {
    "emission",       "emissionDiff",  "emissionDelta", "lifeOffset",
    "lifeOffsetDiff", "life",          "lifeDiff",      "duration",
    "delay",          "durationTimer", "delayTimer"};

static void emitter_start(zx_value self) {
  zx_value state = u_get(self, "__state"), delay = u_get(self, "delayValue"),
           emission = u_get(self, "emissionValue"), life = u_get(self, "lifeValue"),
           offset = u_get(self, "lifeOffsetValue");
  u_number(state, "delay", zxv_truth(u_get(delay, "active")) ? pc_low(delay) : 0);
  u_number(state, "delayTimer", 0);
  u_number(state, "durationTimer", 0);
  float duration = pc_low(u_get(self, "durationValue"));
  u_number(state, "duration", duration);
  u_number(self, "percent", 0.0f / duration);
  int from = pc_int(pc_low(emission)), to = pc_int(pc_high(emission));
  u_number(state, "emission", from);
  u_number(state, "emissionDiff",
           pc_relative(emission) ? to : gdx_i32((double)to - from));
  from = pc_int(pc_low(life));
  to = pc_int(pc_high(life));
  u_number(state, "life", from);
  u_number(state, "lifeDiff", pc_relative(life) ? to : gdx_i32((double)to - from));
  from = zxv_truth(u_get(offset, "active")) ? pc_int(pc_low(offset)) : 0;
  to = pc_int(pc_high(offset));
  u_number(state, "lifeOffset", from);
  u_number(state, "lifeOffsetDiff",
           pc_relative(offset) ? to : gdx_i32((double)to - from));
}

static void emitter_activate(zx_value self, int first, int count) {
  zx_value state = u_get(self, "__state");
  float percent = u_num(self, "percent");
  int total = u_num(state, "life");
  total += pc_int((float)u_num(state, "lifeDiff") *
                  pc_scale(u_get(self, "lifeValue"), percent));
  int left = total,
      offset = pc_int((float)u_num(state, "lifeOffset") +
                      (float)u_num(state, "lifeOffsetDiff") *
                          pc_scale(u_get(self, "lifeOffsetValue"), percent));
  if (offset > 0) {
    if (offset >= left) {
      offset = left - 1;
    }
    left -= offset;
  }
  float part = 1 - (float)left / (float)total;
  zx_value data = pc_data(self, "__life");
  int stride = pc_stride(self, "__life");
  for (int i = first * stride, end = i + count * stride; i < end; i += stride) {
    pc_put(data, i, left);
    pc_put(data, i + 1, total);
    pc_put(data, i + 2, part);
  }
}

static void emitter_add(zx_value self, int count) {
  zx_value controller = u_get(self, "controller"), particles = pc_particles(self);
  int size = u_num(particles, "size"),
      room = (int)u_num(self, "maxParticleCount") - size;
  count = count < room ? count : room;
  if (count > 0) {
    zxv_method2(controller, "activateParticles", zxv_number(size), zxv_number(count));
    u_number(particles, "size", (int)u_num(particles, "size") + count);
  }
}

static void emitter_emit(zx_value self, zx_value state, float elapsed) {
  int pending = pc_int((float)u_num(state, "emissionDelta") + elapsed);
  float rate = (float)u_num(state, "emission") +
               (float)u_num(state, "emissionDiff") *
                   pc_scale(u_get(self, "emissionValue"), u_num(self, "percent"));
  if (rate > 0) {
    rate = 1000 / rate;
    if ((float)pending >= rate) {
      int count = pc_int((float)pending / rate),
          room = (int)u_num(self, "maxParticleCount") - pc_size(self);
      count = count < room ? count : room;
      pending = pc_int((float)pending - (float)count * rate);
      pending = pc_int(fmodf((float)pending, rate));
      u_number(state, "emissionDelta", pending);
      emitter_add(self, count);
      pending = u_num(state, "emissionDelta");
    }
  }
  u_number(state, "emissionDelta", pending);
  int least = u_num(self, "minParticleCount"), size = pc_size(self);
  if (size < least) {
    emitter_add(self, least - size);
  }
}

static void emitter_age(zx_value self, float elapsed) {
  zx_value particles = pc_particles(self), data = pc_data(self, "__life");
  int before = u_num(particles, "size"), stride = pc_stride(self, "__life");
  for (int i = 0, k = 0; i < (int)u_num(particles, "size");) {
    float left = pc_at(data, k) - elapsed;
    pc_put(data, k, left);
    if (left <= 0) {
      zxv_method1(particles, "removeElement", zxv_number(i));
      continue;
    }
    pc_put(data, k + 2, 1 - left / pc_at(data, k + 1));
    i++;
    k += stride;
  }
  int size = u_num(particles, "size");
  if (size < before) {
    zxv_method2(u_get(self, "controller"), "killParticles", zxv_number(size),
                zxv_number(before - size));
  }
}

static void emitter_update(zx_value self) {
  zx_value state = u_get(self, "__state"), controller = u_get(self, "controller"),
           mode = u_get(self, "__mode");
  float elapsed = (float)u_num(controller, "deltaTime") * 1000,
        waited = u_num(state, "delayTimer");
  if (waited < (float)u_num(state, "delay")) {
    u_number(state, "delayTimer", waited + elapsed);
  } else {
    zx_value modes = zxv_import("./contracts.c", "EmissionMode");
    int emit = !zxv_equal(mode, u_get(modes, "Disabled"));
    float ran = u_num(state, "durationTimer"), duration = u_num(state, "duration");
    if (ran < duration) {
      ran += elapsed;
      u_number(state, "durationTimer", ran);
      u_number(self, "percent", ran / duration);
    } else if (zxv_truth(u_get(self, "__continuous")) &&
               zxv_equal(mode, u_get(modes, "Enabled"))) {
      zxv_method0(controller, "start");
    } else {
      emit = 0;
    }
    if (emit) {
      emitter_emit(self, state, elapsed);
    }
  }
  emitter_age(self, elapsed);
}

static void emitter_load(zx_value self, zx_value from) {
  pc_present(from);
  u_set(self, "minParticleCount", u_get(from, "minParticleCount"));
  u_set(self, "maxParticleCount", u_get(from, "maxParticleCount"));
  zx_value other = u_get(from, "__state");
  if (u_is_undefined(other) || u_is_undefined(u_get(self, "__state"))) {
    return;
  }
  for (int i = 0; i < u_count(emitter_values); i++) {
    zxv_method1(u_get(self, emitter_values[i]), "load", u_get(from, emitter_values[i]));
  }
  for (int i = 0; i < u_count(emitter_state); i++) {
    u_set(u_get(self, "__state"), emitter_state[i], u_get(other, emitter_state[i]));
  }
  u_set(self, "__continuous", u_get(from, "__continuous"));
}

static zx_value emitter_hook(zx_value self, int kind, int op, zx_value args) {
  if (op == PC_INIT || op == PC_END) {
    u_number(pc_particles(self), "size", 0);
  }
  if (kind != K_REGULAR) {
    return zxv_undefined();
  }
  zx_value state = u_get(self, "__state");
  switch (op) {
  case PC_INIT:
    u_number(state, "emissionDelta", 0);
    u_set(state, "durationTimer", u_get(state, "duration"));
    break;
  case PC_ALLOCATE:
    pc_add(self, "__life", "Life");
    break;
  case PC_START:
    emitter_start(self);
    break;
  case PC_ACTIVATE:
    emitter_activate(self, u_int(args, 0), u_int(args, 1));
    break;
  case PC_UPDATE:
    emitter_update(self);
    break;
  }
  return zxv_undefined();
}

enum {
  EM_LEAST,
  EM_MOST,
  EM_SET_LEAST,
  EM_SET_MOST,
  EM_SET_BOTH,
  EM_DONE,
  EM_VALUE,
  EM_CONTINUOUS,
  EM_SET_CONTINUOUS,
  EM_MODE,
  EM_SET_MODE,
  EM_PART
};

static zx_value emitter_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           state = u_get(self, "__state");
  float waited = 0, delay = 0, ran = 0, duration = 0;
  if (!u_is_undefined(state)) {
    waited = u_num(state, "delayTimer");
    delay = u_num(state, "delay");
    ran = u_num(state, "durationTimer");
    duration = u_num(state, "duration");
  }
  switch (u_int(binding, 1)) {
  case EM_LEAST:
    return u_get(self, "minParticleCount");
  case EM_MOST:
    return u_get(self, "maxParticleCount");
  case EM_SET_LEAST:
    u_set(self, "minParticleCount", first);
    break;
  case EM_SET_MOST:
    u_set(self, "maxParticleCount", first);
    break;
  case EM_SET_BOTH:
    zxv_method1(self, "setMinParticleCount", first);
    zxv_method1(self, "setMaxParticleCount", u_at(args, 1));
    break;
  case EM_DONE:
    if (u_is_undefined(state)) {
      return zxv_boolean((float)u_num(self, "percent") >= 1);
    }
    return zxv_boolean(!(waited < delay) && ran >= duration && pc_size(self) == 0);
  case EM_VALUE:
    return u_get(self, emitter_values[u_int(binding, 2)]);
  case EM_CONTINUOUS:
    return u_get(self, "__continuous");
  case EM_SET_CONTINUOUS:
    u_set(self, "__continuous", first);
    break;
  case EM_MODE:
    return u_get(self, "__mode");
  case EM_SET_MODE:
    u_set(self, "__mode", first);
    break;
  case EM_PART: {
    float part = ran / duration;
    return zxv_number(waited < delay ? 0 : part > 1 ? 1 : part);
  }
  }
  return zxv_undefined();
}

static void emitter_make(zx_value self, int kind, zx_value args) {
  zx_value methods;
  if (gdx_class(self, "emitter", 0, &methods)) {
    static const char *const names[] = {"getMinParticleCount", "getMaxParticleCount",
                                        "setMinParticleCount", "setMaxParticleCount",
                                        "setParticleCount",    "isComplete"};
    gdx_share_number(methods, "minParticleCount", 1);
    gdx_share_number(methods, "maxParticleCount", 1);
    gdx_share_number(methods, "percent", 0);
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], emitter_method, i, 0);
    }
  }
  zxv_set(self, zxv_string("minParticleCount"), gdx_field_number(zxv_number(0), 1));
  zxv_set(self, zxv_string("maxParticleCount"), gdx_field_number(zxv_number(4), 1));
  zxv_set(self, zxv_string("percent"), gdx_field_number(zxv_number(0), 0));

  if (kind == K_REGULAR) {
    zx_value state = zxv_object();
    for (int i = 0; i < u_count(emitter_state); i++) {
      u_number(state, emitter_state[i], 0);
    }
    u_set(self, "__state", state);
    static const char *const getters[] = {"getDelay", "getDuration", "getLifeOffset",
                                          "getLife", "getEmission"};
    for (int i = 0; i < u_count(emitter_values); i++) {
      zx_value value = pc_value(i < 2 ? "RangedNumericValue" : "ScaledNumericValue");
      if (i == 1 || i > 2) {
        zxv_method1(value, "setActive", zxv_boolean(1));
      }
      u_set(self, emitter_values[i], value);
      u_set(self, getters[i], u_bind(emitter_method, self, EM_VALUE, i));
    }
    u_set(self, "__continuous", zxv_boolean(1));
    u_set(self, "__mode",
          u_get(zxv_import("./contracts.c", "EmissionMode"), "Enabled"));
    static const char *const more[] = {"isContinuous", "setContinuous",
                                       "getEmissionMode", "setEmissionMode",
                                       "getPercentComplete"};
    for (int i = 0; i < u_count(more); i++) {
      u_set(self, more[i], u_bind(emitter_method, self, EM_CONTINUOUS + i, 0));
    }
  }
  if (gdx_count(args)) {
    emitter_load(self, u_at(args, 0));
  }
}
#endif
