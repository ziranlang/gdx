#ifndef GDX_AMBIENT_H
#define GDX_AMBIENT_H

/* AmbientCubemap stores red, green, blue per face in +X,-X,+Y,-Y,+Z,-Z
 * order. SphericalHarmonics uses nine triples and shares only the setters. */
enum {
  AMBIENT_SET,
  AMBIENT_ADD,
  AMBIENT_CLEAR,
  AMBIENT_CLAMP,
  AMBIENT_GET,
  AMBIENT_TEXT
};

static void ambient_copy(zx_value data, zx_value source) {
  light_require(source);
  for (int i = 0; i < zxv_length(data); i++) {
    if (i >= zxv_length(source)) {
      zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
      return;
    }
    zxv_set(data, zxv_number(i), zxv_number((float)u_at_number(source, i)));
  }
}

static void ambient_accumulate(zx_value data, float *color, ZxMathVec3 direction) {
  float x = direction.x, y = direction.y, z = direction.z;
  float squares[] = {x * x, y * y, z * z};
  float length2 = squares[0] + squares[1] + squares[2];
  if (length2 == 0) {
    return;
  }
  float weight = 1.0f / length2 * (length2 + 1);
  int faces[] = {x > 0 ? 0 : 3, y > 0 ? 6 : 9, z > 0 ? 12 : 15};
  for (int axis = 0; axis < 3; axis++) {
    for (int c = 0; c < 3; c++) {
      int i = faces[axis] + c;
      float v = (float)u_at_number(data, i) + squares[axis] * (color[c] * weight);
      zxv_set(data, zxv_number(i), zxv_number(v));
    }
  }
}

static zx_value ambient_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), data = u_get(self, "data"), first = u_at(args, 0);
  int op = u_int(binding, 1), n = zxv_length(args), size = zxv_length(data);
  if (op == AMBIENT_GET) {
    int side = u_int(args, 1);
    if (side < 0 || side >= 6) {
      zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
    }
    light_require(first);
    int i = 3 * side;
    return gdx_invoke(
        first, "set",
        zxv_list(u_at(data, i), u_at(data, i + 1), u_at(data, i + 2), zxv_number(1)));
  }
  if (op == AMBIENT_TEXT) {
    zx_value result = zxv_string("");
    for (int i = 0; i < size; i++) {
      result = zxv_concat(result, gdx_float_text((float)u_at_number(data, i)));
      result = zxv_concat(result, zxv_string(i % 3 == 2 ? "\n" : ", "));
    }
    return result;
  }
  if (op == AMBIENT_CLEAR || op == AMBIENT_CLAMP) {
    for (int i = 0; i < size; i++) {
      float value = op == AMBIENT_CLEAR ? 0 : u_at_number(data, i);
      zxv_set(data, zxv_number(i), zxv_number(value < 0 ? 0 : value > 1 ? 1 : value));
    }
    return self;
  }
  light_require(first);
  if (op == AMBIENT_SET && n == 1 &&
      (zxv_is_array(first) || !u_is_undefined(u_get(first, "data")))) {
    ambient_copy(data, zxv_is_array(first) ? first : u_get(first, "data"));
    return self;
  }
  int components = zxv_is_number(first) ? 3 : 1;
  static const char *const keys[] = {"r", "g", "b"};
  float color[3];
  for (int i = 0; i < 3; i++) {
    color[i] = components == 3 ? u_at_number(args, i) : u_num(first, keys[i]);
  }
  if (n == components) {
    for (int i = 0; i < size; i++) {
      float old = op == AMBIENT_ADD ? u_at_number(data, i) : 0;
      zxv_set(data, zxv_number(i), zxv_number(old + color[i % 3]));
    }
    return self;
  }
  zx_value point = u_at(args, components);
  light_require(point);
  ZxMathVec3 direction;
  if (zxv_is_number(point)) {
    direction =
        zx_vec3(u_at_number(args, components), u_at_number(args, components + 1),
                u_at_number(args, components + 2));
  } else if (n == components + 1) {
    direction = v3_coords(point);
  } else {
    zx_value target = u_at(args, components + 1);
    light_require(target);
    direction = zx_vec3_sub(v3_coords(target), v3_coords(point));
    if (n == components + 3) {
      float distance = zxv_as_number(zxv_method1(target, "dst", point));
      float intensity = (float)u_at_number(args, components + 2) / (1 + distance);
      for (int i = 0; i < 3; i++) {
        color[i] *= intensity;
      }
    }
  }
  ambient_accumulate(data, color, direction);
  return self;
}

static zx_value ambient_new(zx_value binding, zx_value args) {
  int size = zxv_as_number(binding);
  zx_value self = zxv_object(), data = zxv_array();
  gdx_extend(data, size, zxv_number(0));
  if (gdx_count(args)) {
    zx_value first = u_at(args, 0);
    light_require(first);
    zx_value source = zxv_is_array(first) ? first : u_get(first, "data");
    if (zxv_length(source) != size) {
      zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                           zxv_string("Incorrect array size")));
    }
    ambient_copy(data, source);
  }
  u_set(self, "data", data);

  zx_value shared;
  if (gdx_class(self, "ambient", size, &shared)) {
    static const char *const methods[] = {"set",   "add",      "clear",
                                          "clamp", "getColor", "toString"};
    for (int i = 0; i < (size == 18 ? 6 : 1); i++) {
      gdx_share(shared, methods[i], ambient_method, i, 0);
    }
  }

  return gdx_identify(
      self, zxv_as_number(binding) == 18
                ? "com.badlogic.gdx.graphics.g3d.environment.AmbientCubemap"
                : "com.badlogic.gdx.graphics.g3d.environment.SphericalHarmonics");
}
#endif
