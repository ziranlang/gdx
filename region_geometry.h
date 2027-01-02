#ifndef GDX_REGION_GEOMETRY_H
#define GDX_REGION_GEOMETRY_H

#define REGION_CLASS "com.badlogic.gdx.graphics.g2d.TextureRegion"
#define SPRITE_CLASS "com.badlogic.gdx.graphics.g2d.Sprite"

static zx_value region_new(zx_value binding, zx_value args);

static float region_extent(zx_value self, int axis) {
  zx_value texture = u_get(self, "texture");
  if (u_is_null(texture)) {
    contract_error("NullPointerException");
  }
  return zxv_as_number(axis ? zxv_method0(texture, "getHeight")
                            : zxv_method0(texture, "getWidth"));
}

static int region_round(float value) {
  if (isnan(value)) {
    return 0;
  }
  if (value >= 2147483648.0) {
    return INT32_MAX;
  }
  if (value <= -2147483648.0) {
    return INT32_MIN;
  }
  return (int)floor((double)value + 0.5);
}

static int region_origin(zx_value self, int axis) {
  return region_round((float)u_num(self, axis ? "v" : "u") * region_extent(self, axis));
}

/* The Sprite override writes the original UVs to the vertices, before the
 * half-texel inset used by TextureRegion for a one-pixel sample. */
static void region_sprite_uv(zx_value self, int axis, float lo, float hi) {
  zx_value vertices = u_get(self, "_vertices");
  if (u_is_undefined(vertices)) {
    return;
  }
  for (int i = 0; i < 4; i++) {
    int high = axis ? (i == 0 || i == 3) : i >= 2;
    zxv_set(vertices, zxv_number(i * 5 + 3 + axis), zxv_number(high ? hi : lo));
  }
}

static void region_coordinates(zx_value self, float u, float v, float u2, float v2) {
  float tw = region_extent(self, 0), th = region_extent(self, 1);
  int width = region_round(fabsf(u2 - u) * tw),
      height = region_round(fabsf(v2 - v) * th);
  u_number(self, "regionWidth", width);
  u_number(self, "regionHeight", height);
  region_sprite_uv(self, 0, u, u2);
  region_sprite_uv(self, 1, v, v2);
  if (width == 1 && height == 1) {
    u += 0.25f / tw;
    u2 -= 0.25f / tw;
    v += 0.25f / th;
    v2 -= 0.25f / th;
  }
  u_number(self, "u", u);
  u_number(self, "v", v);
  u_number(self, "u2", u2);
  u_number(self, "v2", v2);
}

static void region_pixels(zx_value self, int x, int y, int width, int height) {
  float iw = 1.0f / region_extent(self, 0), ih = 1.0f / region_extent(self, 1);
  region_coordinates(self, x * iw, y * ih, gdx_i32((double)x + width) * iw,
                     gdx_i32((double)y + height) * ih);
  u_number(self, "regionWidth",
           width == INT32_MIN ? width
           : width < 0        ? -width
                              : width);
  u_number(self, "regionHeight",
           height == INT32_MIN ? height
           : height < 0        ? -height
                               : height);
}

/* Four numbers of which one is a fraction are texture coordinates, not pixels. */
static int region_fraction(zx_value args, int at) {
  for (int i = at; i < at + 4; i++) {
    double value = u_at_number(args, i);
    if (value != floor(value)) {
      return 1;
    }
  }
  return 0;
}

static void region_area(zx_value self, zx_value args, int at) {
  if (region_fraction(args, at)) {
    region_coordinates(self, u_at_number(args, at), u_at_number(args, at + 1),
                       u_at_number(args, at + 2), u_at_number(args, at + 3));
  } else {
    region_pixels(self, u_int(args, at), u_int(args, at + 1), u_int(args, at + 2),
                  u_int(args, at + 3));
  }
}

static zx_value region_set(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0);
  int n = zxv_length(args);
  if (n == 4) {
    region_area(self, args, 0);
  } else if (u_is_null(first)) {
    contract_error("NullPointerException");
  } else if (u_is_function(u_get(first, "getRegionWidth"))) {
    u_set(self, "texture", u_get(first, "texture"));
    if (n == 1) {
      region_coordinates(self, u_num(first, "u"), u_num(first, "v"), u_num(first, "u2"),
                         u_num(first, "v2"));
    } else {
      int x = gdx_i32((double)region_origin(first, 0) + u_int(args, 1));
      int y = gdx_i32((double)region_origin(first, 1) + u_int(args, 2));
      region_pixels(self, x, y, u_int(args, 3), u_int(args, 4));
    }
  } else {
    u_set(self, "texture", first);
    if (n == 1) {
      region_pixels(self, 0, 0, region_extent(self, 0), region_extent(self, 1));
    } else if (n == 3) {
      region_pixels(self, 0, 0, u_int(args, 1), u_int(args, 2));
    } else {
      region_area(self, args, 1);
    }
  }
  return zxv_undefined();
}

static zx_value region_pixel_field(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), axis = op % 2;
  if (op < 2) {
    return zxv_number(region_origin(self, axis));
  }
  float start = u_num(self, axis ? "v" : "u"), end = u_num(self, axis ? "v2" : "u2");
  float value = (float)u_int(args, 0) / region_extent(self, axis);
  int high = op >= 4 && start <= end;
  if (op >= 4) {
    value += high ? start : end;
  }
  const char *method = axis ? (high ? "setV2" : "setV") : (high ? "setU2" : "setU");
  return gdx_invoke(self, method, zxv_list(zxv_number(value)));
}

static zx_value region_scroll(zx_value self, zx_value args) {
  zx_value vertices = u_get(self, "_vertices");
  for (int axis = 0; axis < 2; axis++) {
    float amount = u_at_number(args, axis);
    if (amount == 0) {
      continue;
    }
    const char *lo = axis ? "v" : "u", *hi = axis ? "v2" : "u2";
    float size = region_extent(self, axis), start = u_num(self, lo);
    float span = ((float)u_num(self, hi) - start) * size;
    if (!u_is_undefined(vertices)) {
      start = u_at_number(vertices, axis ? 9 : 3);
      span = u_num(self, axis ? "height" : "width");
    }
    start = fmod((float)(start + amount), 1);
    float end = start + span / size;
    u_number(self, lo, start);
    u_number(self, hi, end);
    region_sprite_uv(self, axis, start, end);
  }
  return zxv_undefined();
}

static zx_value region_split(zx_value self, zx_value args) {
  int offset = 0;
  if (u_is_null(self)) {
    self = region_new(zxv_null(), zxv_list(u_at(args, 0)));
    offset = 1;
  }
  int x = region_origin(self, 0), y = region_origin(self, 1);
  int tw = u_int(args, offset), th = u_int(args, offset + 1);
  if (!tw || !th) {
    contract_error("ArithmeticException");
  }
  int rows = (int)u_num(self, "regionHeight") / th,
      cols = (int)u_num(self, "regionWidth") / tw;
  if (rows < 0 || cols < 0) {
    contract_error("NegativeArraySizeException");
  }
  zx_value result = zxv_array();
  for (int row = 0; row < rows; row++) {
    zx_value line = zxv_array();
    for (int col = 0; col < cols; col++) {
      zx_value rect =
          zxv_list(u_get(self, "texture"), zxv_number(x + col * tw),
                   zxv_number(y + row * th), zxv_number(tw), zxv_number(th));
      u_push(line, region_new(zxv_null(), rect));
    }
    u_push(result, line);
  }
  return result;
}

/* setRegion() for four floats, which are texture coordinates even if they are whole. */
static zx_value region_set_coordinates(zx_value self, zx_value args) {
  region_coordinates(self, u_at_number(args, 0), u_at_number(args, 1),
                     u_at_number(args, 2), u_at_number(args, 3));
  return zxv_undefined();
}

/* new TextureRegion(texture, u, v, u2, v2) */
static zx_value region_of_coordinates(zx_value binding, zx_value args) {
  (void)binding;
  zx_value self = region_new(zxv_null(), zxv_array());
  u_set(self, "texture", u_at(args, 0));
  region_set_coordinates(
      self, zxv_list(u_at(args, 1), u_at(args, 2), u_at(args, 3), u_at(args, 4)));
  return self;
}

static void region_geometry(zx_value self, zx_value args) {
  zx_value methods;
  if (gdx_class(self, "region_geometry", 0, &methods)) {
    static const char *const names[] = {"getRegionX",     "getRegionY",
                                        "setRegionX",     "setRegionY",
                                        "setRegionWidth", "setRegionHeight"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], region_pixel_field, i, 0);
    }
    gdx_share_self(methods, "setRegion", region_set);
    gdx_share_self(methods, "setRegionFloat", region_set_coordinates);
    gdx_share_self(methods, "scroll", region_scroll);
    gdx_share_self(methods, "split", region_split);
  }

  if (!u_is_undefined(u_at(args, 0))) {
    if (zxv_length(args) == 1 && u_is_null(u_at(args, 0))) {
      zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                           zxv_string("texture cannot be null.")));
    }
    region_set(self, args);
  }
}
#endif
