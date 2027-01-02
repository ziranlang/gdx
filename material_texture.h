#ifndef GDX_MATERIAL_TEXTURE_H
#define GDX_MATERIAL_TEXTURE_H

/* A descriptor owns its sampling settings, but keeps the texture by reference. */
static const char *descriptor_fields[] = {"texture", "minFilter", "magFilter", "uWrap",
                                          "vWrap"};
static const char *uv_fields[] = {"offsetU", "offsetV", "scaleU", "scaleV", "uvIndex"};

static void descriptor_set(zx_value self, zx_value args, int copy) {
  zx_value first = u_at(args, 0);
  if (copy && u_is_null(first)) {
    record_null();
  }
  for (int i = 0; i < u_count(descriptor_fields); i++) {
    const char *key = descriptor_fields[i];
    u_set(self, key,
          copy                  ? u_get(first, key)
          : i < gdx_count(args) ? u_at(args, i)
                                : zxv_null());
  }
}

static int descriptor_component(zx_value self, int i) {
  zx_value value = u_get(self, descriptor_fields[i ? i - 1 : 0]);
  if (u_is_null(value)) {
    return 0;
  }
  if (i >= 2) {
    return gdx_i32(zxv_as_number(zxv_method0(value, "getGLEnum")));
  }
  if (!u_is_function(u_get(value, "getTextureObjectHandle")) ||
      u_is_undefined(u_get(value, "glTarget"))) {
    json_error("UnsupportedOperationException");
  }
  return gdx_i32(i ? zxv_as_number(zxv_method0(value, "getTextureObjectHandle"))
                   : u_num(value, "glTarget"));
}

static int descriptor_compare(zx_value self, zx_value other) {
  if (u_is_null(other)) {
    record_null();
  }
  if (zxv_equal(self, other)) {
    return 0;
  }
  for (int i = 0; i < 6; i++) {
    if (i >= 2 && zxv_equal(u_get(self, descriptor_fields[i - 1]),
                            u_get(other, descriptor_fields[i - 1]))) {
      continue;
    }
    int d =
        gdx_i32((double)descriptor_component(self, i) - descriptor_component(other, i));
    if (d || i >= 2) {
      return d;
    }
  }
  return 0;
}

static uint32_t descriptor_hash(zx_value self) {
  uint64_t hash = 0;
  for (int i = 0; i < 6; i++) {
    hash = 811u * hash + (uint64_t)(int64_t)descriptor_component(self, i);
  }
  return (uint32_t)(hash ^ (hash >> 32));
}

static zx_value descriptor_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), other = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == 0) {
    descriptor_set(self, args, gdx_count(args) == 1);
    return zxv_undefined();
  }
  if (op == 1) {
    return zxv_number((int32_t)descriptor_hash(self));
  }
  if (op == 2) {
    return zxv_number(descriptor_compare(self, other));
  }
  if (!u_is_object(other) || !zxv_truth(u_get(other, "__textureDescriptor"))) {
    return zxv_boolean(0);
  }
  for (int i = 0; i < u_count(descriptor_fields); i++) {
    const char *key = descriptor_fields[i];
    if (!zxv_equal(u_get(self, key), u_get(other, key))) {
      return zxv_boolean(0);
    }
  }
  return zxv_boolean(1);
}

static zx_value descriptor_new(zx_value binding, zx_value args) {
  zx_value self = zxv_record("__textureDescriptor", zxv_boolean(1));
  descriptor_set(self, args, 0);

  zx_value shared;
  if (gdx_class(self, "descriptor", 0, &shared)) {
    static const char *const methods[] = {"set", "hashCode", "compareTo", "equals"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], descriptor_method, i, 0);
    }
    gdx_identify(shared, "com.badlogic.gdx.graphics.g3d.utils.TextureDescriptor");
  }

  return self;
}

static zx_value material_region(zx_value self, zx_value args) {
  zx_value region = u_at(args, 0);
  if (u_is_null(region)) {
    record_null();
  }
  u_set(u_get(self, "textureDescription"), "texture",
        zxv_method0(region, "getTexture"));
  u_set(self, "offsetU", zxv_method0(region, "getU"));
  u_set(self, "offsetV", zxv_method0(region, "getV"));
  u_number(self, "scaleU",
           zxv_as_number(zxv_method0(region, "getU2")) - u_num(self, "offsetU"));
  u_number(self, "scaleV",
           zxv_as_number(zxv_method0(region, "getV2")) - u_num(self, "offsetV"));
  return zxv_undefined();
}

static void material_texture(zx_value self, zx_value args, int copy, int cube) {
  zx_value first = u_at(args, 0),
           source = copy ? u_get(first, "textureDescription") : u_at(args, 1);
  zx_value desc = descriptor_new(zxv_undefined(), zxv_array());
  u_set(self, "textureDescription", desc);
  int n = zxv_length(args);
  zx_value methods;
  if (gdx_class(self, "material_texture", cube, &methods)) {
    if (!cube) {
      gdx_share_self(methods, "set", material_region);
    }
  }
  if (!cube) {
    for (int i = 0; i < 5; i++) {
      const char *key = uv_fields[i];
      zx_value value = copy        ? u_get(first, key)
                       : n > i + 2 ? u_at(args, i + 2)
                                   : zxv_number(i == 2 || i == 3);
      gdx_number_field(self, key, i == 4, value);
    }
  }
  if (!copy && n == 1) {
    return;
  }
  if (copy || n > 2 ||
      (u_is_object(source) && zxv_truth(u_get(source, "__textureDescriptor")))) {
    descriptor_set(desc, zxv_list(source), 1);
  } else if (!cube && u_is_object(source) &&
             u_is_function(u_get(source, "getTexture"))) {
    material_region(self, zxv_list(source));
  } else {
    u_set(desc, "texture", source);
  }
}

static uint32_t material_light_hash(zx_value lights, uint32_t h, int kind) {
  static const uint32_t factors[] = {1229, 1231, 1237};
  for (int i = 0; i < u_num(lights, "size"); i++) {
    zx_value light = zxv_method1(lights, "get", zxv_number(i));
    h *= factors[kind - MA_DIRECTIONAL];
    if (!u_is_null(light)) {
      if (u_is_function(u_get(light, "hashCode"))) {
        h += (uint32_t)gdx_i32(zxv_as_number(zxv_method0(light, "hashCode")));
      } else {
        /* The built-in light classes inherit Object.hashCode. Use the same
         * per-object identity token as libGDX collections. */
        static unsigned next = 0;
        if (u_is_undefined(u_get(light, "__gdxIdentityHash"))) {
          u_number(light, "__gdxIdentityHash", ++next);
        }
        h += (uint32_t)u_num(light, "__gdxIdentityHash");
      }
    }
  }
  return h;
}
#endif
