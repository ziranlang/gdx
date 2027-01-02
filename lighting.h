#ifndef GDX_LIGHTING_H
#define GDX_LIGHTING_H

/* Environment light vectors and colors are final Java fields. Setters update
 * their contents so references previously returned to a client stay live. */
enum { LIGHT_DIRECTIONAL = 1, LIGHT_POINT, LIGHT_SPOT };

enum {
  LIGHT_SET,
  LIGHT_COLOR,
  LIGHT_DIRECTION,
  LIGHT_POSITION,
  LIGHT_INTENSITY,
  LIGHT_CUTOFF,
  LIGHT_EXPONENT,
  LIGHT_TARGET,
  LIGHT_EQUALS
};

static void light_require(zx_value value) {
  if (u_is_null(value)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
}

static int light_matches(zx_value self, zx_value other, int kind) {
  if (zxv_equal(self, other)) {
    return 1;
  }
  if (!u_is_object(other) ||
      !zxv_equal(u_get(self, "lightType"), u_get(other, "lightType"))) {
    return 0;
  }
  static const char *const fields[] = {"color", "direction", "position"};
  for (int i = 0; i < 3; i++) {
    if ((i == 1 && kind == LIGHT_POINT) || (i == 2 && kind == LIGHT_DIRECTIONAL)) {
      continue;
    }
    if (!zxv_truth(
            zxv_method1(u_get(self, fields[i]), "equals", u_get(other, fields[i])))) {
      return 0;
    }
  }
  if (kind == LIGHT_DIRECTIONAL) {
    return 1;
  }
  if (kind == LIGHT_POINT) {
    return u_num(self, "intensity") == u_num(other, "intensity");
  }
  static const char *const numbers[] = {"intensity", "cutoffAngle", "exponent"};
  for (int i = 0; i < 3; i++) {
    float diff = (float)u_num(self, numbers[i]) - (float)u_num(other, numbers[i]);
    if (!(fabs(diff) <= 0.000001f)) {
      return 0;
    }
  }
  return 1;
}

static void light_assign(zx_value self, zx_value args, int kind) {
  int n = zxv_length(args), copy = n == 1, index = 0;
  zx_value first = u_at(args, 0), color = u_get(self, "color");
  if (copy) {
    light_require(first);
  }
  if (zxv_is_number(first)) {
    gdx_invoke(color, "set",
               zxv_list(first, u_at(args, 1), u_at(args, 2), zxv_number(1)));
    index = 3;
  } else {
    if (!u_is_null(first)) {
      zxv_method1(color, "set", copy ? u_get(first, "color") : first);
    }
    index = 1;
  }
  static const char *const vectors[] = {"position", "direction"};
  for (int i = 0; i < 2; i++) {
    if ((!i && kind == LIGHT_DIRECTIONAL) || (i && kind == LIGHT_POINT)) {
      continue;
    }
    zx_value vector = u_get(self, vectors[i]);
    zx_value source = copy ? u_get(first, vectors[i]) : u_at(args, index++);
    if (u_is_null(source)) {
      continue;
    }
    if (zxv_is_number(source)) {
      zxv_method3(vector, "set", source, u_at(args, index), u_at(args, index + 1));
      index += 2;
    } else {
      zxv_method1(vector, "set", source);
    }
    if (i) {
      zxv_method0(vector, "nor");
    }
  }
  int count = kind == LIGHT_SPOT ? 3 : kind == LIGHT_POINT ? 1 : 0;
  static const char *const keys[] = {"intensity", "cutoffAngle", "exponent"};
  for (int i = 0; i < count; i++) {
    u_set(self, keys[i], copy ? u_get(first, keys[i]) : u_at(args, index + i));
  }
}

static zx_value light_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int kind = u_int(binding, 1), op = u_int(binding, 2);
  if (op == LIGHT_EQUALS) {
    return zxv_boolean(light_matches(self, first, kind));
  }
  if (op == LIGHT_SET) {
    light_assign(self, args, kind);
  } else if (op == LIGHT_TARGET) {
    light_require(first);
    zx_value direction = u_get(self, "direction");
    zxv_method1(direction, "set", first);
    zxv_method1(direction, "sub", u_get(self, "position"));
    zxv_method0(direction, "nor");
  } else if (op <= LIGHT_POSITION) {
    light_require(first);
    const char *field = op == LIGHT_COLOR       ? "color"
                        : op == LIGHT_DIRECTION ? "direction"
                                                : "position";
    gdx_invoke(u_get(self, field), "set", args);
  } else {
    u_set(self,
          op == LIGHT_INTENSITY ? "intensity"
          : op == LIGHT_CUTOFF  ? "cutoffAngle"
                                : "exponent",
          first);
  }
  return self;
}

static zx_value light_new(zx_value binding, zx_value args) {
  int kind = zxv_as_number(binding);
  zx_value self = zxv_object(), zero = zxv_number(0);
  u_set(self, "lightType", binding);
  u_set(self, "color",
        zxv_call(zxv_import("./color.c", "Color"),
                 zxv_list(zero, zero, zero, zxv_number(1))));
  zx_value methods;
  if (gdx_class(self, "light", kind, &methods)) {
    static const char *const classes[] = {
        NULL, "com.badlogic.gdx.graphics.g3d.environment.DirectionalLight",
        "com.badlogic.gdx.graphics.g3d.environment.PointLight",
        "com.badlogic.gdx.graphics.g3d.environment.SpotLight"};
    gdx_share(methods, "setColor", light_method, kind, LIGHT_COLOR);
    gdx_share(methods, "set", light_method, kind, LIGHT_SET);
    gdx_share(methods, "equals", light_method, kind, LIGHT_EQUALS);
    if (kind != LIGHT_POINT) {
      gdx_share(methods, "setDirection", light_method, kind, LIGHT_DIRECTION);
    }
    if (kind != LIGHT_DIRECTIONAL) {
      gdx_share(methods, "setPosition", light_method, kind, LIGHT_POSITION);
      gdx_share(methods, "setIntensity", light_method, kind, LIGHT_INTENSITY);
    }
    if (kind == LIGHT_SPOT) {
      gdx_share(methods, "setCutoffAngle", light_method, kind, LIGHT_CUTOFF);
      gdx_share(methods, "setExponent", light_method, kind, LIGHT_EXPONENT);
      gdx_share(methods, "setTarget", light_method, kind, LIGHT_TARGET);
    }
    gdx_implement(methods, "com.badlogic.gdx.graphics.g3d.environment.BaseLight");
    gdx_identify(methods, classes[kind]);
  }

  if (kind != LIGHT_POINT) {
    u_set(self, "direction", v3_new_value(zx_vec3(0, 0, 0)));
  }
  if (kind != LIGHT_DIRECTIONAL) {
    u_set(self, "position", v3_new_value(zx_vec3(0, 0, 0)));
    gdx_number_field(self, "intensity", 0, zero);
  }
  if (kind == LIGHT_SPOT) {
    gdx_number_field(self, "cutoffAngle", 0, zero);
    gdx_number_field(self, "exponent", 0, zero);
  }

  return self;
}
#endif
