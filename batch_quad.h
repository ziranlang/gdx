#ifndef GDX_BATCH_QUAD_H
#define GDX_BATCH_QUAD_H

/* Four corners, counter clockwise from the lower left, with texture positions. */
typedef struct {
  float x[4], y[4], u[4], v[4];
  double color;
} Quad;

static void quad_place(Quad *q, float x, float y, float ox, float oy, float width,
                       float height, float sx, float sy, float degrees) {
  float left = -ox, low = -oy, right = width - ox, high = height - oy;
  if (sx != 1 || sy != 1) {
    left *= sx;
    low *= sy;
    right *= sx;
    high *= sy;
  }
  float px[4] = {left, left, right, right}, py[4] = {low, high, high, low};
  if (degrees != 0) {
    float cosine = gdx_sin(degrees, 1, 1), sine = gdx_sin(degrees, 1, 0);
    for (int i = 0; i < 3; i++) {
      float turned = cosine * px[i] - sine * py[i];
      py[i] = sine * px[i] + cosine * py[i];
      px[i] = turned;
    }
    px[3] = px[0] + (px[2] - px[1]);
    py[3] = py[2] - (py[1] - py[0]);
  }
  float dx = x + ox, dy = y + oy;
  for (int i = 0; i < 4; i++) {
    q->x[i] = px[i] + dx;
    q->y[i] = py[i] + dy;
  }
}

static void quad_map(Quad *q, float u, float v, float u2, float v2) {
  for (int i = 0; i < 4; i++) {
    q->u[i] = i < 2 ? u : u2;
    q->v[i] = i == 1 || i == 2 ? v2 : v;
  }
}

static void quad_pixels(Quad *q, zx_value texture, zx_value args, int at, int flips) {
  float wide = 1.0f / (float)zxv_as_number(zxv_method0(texture, "getWidth")),
        tall = 1.0f / (float)zxv_as_number(zxv_method0(texture, "getHeight"));
  int x = u_int(args, at), y = u_int(args, at + 1), w = u_int(args, at + 2),
      h = u_int(args, at + 3);
  float u = x * wide, v = (y + h) * tall, u2 = (x + w) * wide, v2 = y * tall;
  int fx = flips && zxv_truth(u_at(args, at + 4)),
      fy = flips && zxv_truth(u_at(args, at + 5));
  quad_map(q, fx ? u2 : u, fy ? v2 : v, fx ? u : u2, fy ? v : v2);
}

static int quad_is_region(zx_value image) {
  return !u_is_undefined(u_get(image, "regionWidth"));
}

/* Reads one draw call with "n" arguments and returns its texture. "adjusted" keeps
 * libGDX's behavior for whole textures under a CpuSpriteBatch transform, where the
 * source rectangle is one pixel rather than the texture. */
static zx_value quad_read(Quad *q, zx_value args, int n, int adjusted) {
  zx_value image = u_at(args, 0);
  int region = quad_is_region(image), turned = n == 16 || (region && n >= 10);
  float p[10] = {0};
  for (int i = 1; i < n && i < 10; i++) {
    p[i] = u_at_number(args, i);
  }
  float width = p[3], height = p[4];
  if (n == 3) {
    width = zxv_as_number(region ? zxv_method0(image, "getRegionWidth")
                                 : zxv_method0(image, "getWidth"));
    height = zxv_as_number(region ? zxv_method0(image, "getRegionHeight")
                                  : zxv_method0(image, "getHeight"));
  } else if (n == 7) {
    width = u_int(args, 5);
    height = u_int(args, 6);
  } else if (n == 10 && !region) {
    width = u_int(args, 3);
    height = u_int(args, 4);
  }
  if (turned) {
    quad_place(q, p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9]);
  } else {
    quad_place(q, p[1], p[2], 0, 0, width, height, 1, 1, 0);
  }
  if (region) {
    float u = u_num(image, "u"), v = u_num(image, "v"), u2 = u_num(image, "u2"),
          v2 = u_num(image, "v2");
    quad_map(q, u, v2, u2, v);
    if (n == 11) {
      int turn = zxv_truth(u_at(args, 10));
      for (int i = 0; i < 4; i++) {
        q->u[i] = (i == 0 || i == 3) == turn ? u2 : u;
        q->v[i] = (i < 2) == turn ? v2 : v;
      }
    }
    return u_get(image, "texture");
  }
  if (n == 7) {
    quad_pixels(q, image, args, 3, 0);
  } else if (n == 11) {
    quad_pixels(q, image, args, 5, 1);
  } else if (n == 16) {
    quad_pixels(q, image, args, 10, 1);
  } else if (n == 9 || n == 10) {
    quad_map(q, p[5], p[6], p[7], p[8]);
  } else if (adjusted) {
    zx_value one = zxv_number(1), zero = zxv_number(0);
    quad_pixels(q, image, zxv_list(zero, one, one, zero), 0, 0);
  } else {
    quad_map(q, 0, 1, 1, 0);
  }
  return image;
}

static void quad_push(zx_value data, const Quad *q, int i) {
  u_push(data, zxv_number(q->x[i]));
  u_push(data, zxv_number(q->y[i]));
  u_push(data, zxv_number(q->color));
  u_push(data, zxv_number(q->u[i]));
  u_push(data, zxv_number(q->v[i]));
}

/* The tint and matrices every batch and cache keeps. */
enum {
  TINT_SET,
  TINT_GET,
  TINT_SET_PACKED,
  TINT_PACKED,
  TINT_PROJECTION,
  TINT_TRANSFORM,
  TINT_DRAWING
};

static zx_value tint_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), color = u_get(self, "color"), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == TINT_SET) {
    gdx_invoke(color, "set", args);
    u_set(self, "packed",
          u_is_object(first) ? zxv_method0(first, "toFloatBits")
                             : zxv_method0(color, "toFloatBits"));
    return zxv_undefined();
  }
  if (op == TINT_SET_PACKED) {
    zx_value bits =
        zxv_method1(zxv_import("./color.c", "NumberUtils"), "floatToIntColor", first);
    zxv_method2(zxv_import("./color.c", "Color"), "abgr8888ToColor", color, bits);
    u_set(self, "packed", first);
    return zxv_undefined();
  }
  return op == TINT_GET          ? color
         : op == TINT_PACKED     ? u_get(self, "packed")
         : op == TINT_PROJECTION ? u_get(self, "projection")
         : op == TINT_TRANSFORM  ? u_get(self, "transform")
                                 : u_get(self, "drawing");
}

static void tint_init(zx_value self) {
  zx_value matrix = zxv_import("./math.c", "Matrix4"), one = zxv_number(1),
           zero = zxv_number(0),
           graphics = u_get(zxv_import("./services.c", "services"), "graphics");
  u_set(self, "color",
        zxv_call(zxv_import("./color.c", "Color"), zxv_list(one, one, one, one)));
  u_set(self, "packed", zxv_method0(u_get(self, "color"), "toFloatBits"));
  u_set(self, "projection", zxv_call0(matrix));
  u_set(self, "transform", zxv_call0(matrix));
  u_set(self, "combined", zxv_call0(matrix));
  gdx_invoke(u_get(self, "projection"), "setToOrtho2D",
             zxv_list(zero, zero, zxv_method0(graphics, "getWidth"),
                      zxv_method0(graphics, "getHeight")));
  u_set(self, "customShader", zxv_null());
  u_set(self, "drawing", zxv_boolean(0));
  u_set(self, "data", zxv_array());
  u_number(self, "renderCalls", 0);
  u_number(self, "totalRenderCalls", 0);

  zx_value methods;
  if (gdx_class(self, "tint_init", 0, &methods)) {
    static const char *const names[] = {"setColor",
                                        "getColor",
                                        "setPackedColor",
                                        "getPackedColor",
                                        "getProjectionMatrix",
                                        "getTransformMatrix",
                                        "isDrawing"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], tint_method, i, 0);
    }
  }
}

static void tint_combine(zx_value self) {
  zx_value both = u_get(self, "combined");
  zxv_method1(both, "set", u_get(self, "projection"));
  zxv_method1(both, "mul", u_get(self, "transform"));
}

/* Vertex and index storage. Client data has no buffer objects. */
static void mesh_init(zx_value self, int client) {
  u_set(self, "attributes", zxv_array());
  u_number(self, "size", 0);
  imm_attribute(self, zxv_string("a_position"), 2, 5126);
  imm_attribute(self, zxv_string("a_color"), 4, 5121);
  imm_attribute(self, zxv_string("a_texCoord0"), 2, 5126);
  u_set(self, "client", zxv_boolean(client));
  u_set(self, "indices", zxv_array());
  if (!client) {
    u_set(self, "vertexBuffer", imm_gl("glGenBuffer", zxv_array()));
    u_set(self, "indexBuffer", imm_gl("glGenBuffer", zxv_array()));
  }
}

static void mesh_quads(zx_value indices, int vertex, int count) {
  static const int order[] = {0, 1, 2, 2, 3, 0};
  for (int i = 0; i < count * 6; i++) {
    u_push(indices, zxv_number((short)(vertex + i / 6 * 4 + order[i % 6])));
  }
}

static void mesh_upload(int target, zx_value values, int bytes, int usage) {
  imm_gl("glBufferData",
         zxv_list(zxv_number(target), zxv_number(bytes), values, zxv_number(usage)));
}

static void mesh_dispose(zx_value self) {
  if (zxv_truth(u_get(self, "client"))) {
    return;
  }
  static const int targets[] = {34962, 34963};
  static const char *const buffers[] = {"vertexBuffer", "indexBuffer"};
  for (int i = 0; i < 2; i++) {
    imm_gl("glBindBuffer", zxv_list(zxv_number(targets[i]), zxv_number(0)));
    imm_gl("glDeleteBuffer", zxv_list(u_get(self, buffers[i])));
    u_number(self, buffers[i], 0);
  }
}
#endif
