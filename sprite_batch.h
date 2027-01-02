#ifndef GDX_SPRITE_BATCH_H
#define GDX_SPRITE_BATCH_H
#define G2D "com.badlogic.gdx.graphics.g2d."

/* SpriteBatch, CpuSpriteBatch and PolygonSpriteBatch collect textured vertices and
 * draw them when the texture, a matrix, the blending or the shader changes. */
enum { BATCH_SPRITE, BATCH_CPU, BATCH_POLYGON };

static int batch_kind(zx_value self) {
  return u_num(self, "kind");
}

static int batch_drawing(zx_value self) {
  return zxv_truth(u_get(self, "drawing"));
}

static zx_value batch_program(zx_value self) {
  zx_value custom = u_get(self, "customShader");
  return u_is_null(custom) ? u_get(self, "shader") : custom;
}

static void batch_matrices(zx_value self) {
  zx_value program = batch_program(self);
  tint_combine(self);
  zxv_method2(program, "setUniformMatrix", zxv_string("u_projTrans"),
              u_get(self, "combined"));
  zxv_method2(program, "setUniformi", zxv_string("u_texture"), zxv_number(0));
}

static void batch_render(zx_value self, int count) {
  if (!count) {
    return;
  }
  zx_value program = batch_program(self), data = u_get(self, "data"),
           indices = u_get(self, "indices"), elements = zxv_number(34963),
           last = zxv_number(0);
  int client = zxv_truth(u_get(self, "client")),
      polygon = batch_kind(self) == BATCH_POLYGON;
  if (client) {
    u_set(self, "clientData", data);
    last = polygon ? indices
                   : zxv_method2(indices, "slice", zxv_number(0), zxv_number(count));
  } else {
    imm_gl("glBindBuffer", zxv_list(zxv_number(34962), u_get(self, "vertexBuffer")));
    mesh_upload(34962, data, zxv_length(data) * 4, 35048);
  }
  imm_attributes(self, program, 1);
  if (!client) {
    imm_gl("glBindBuffer", zxv_list(elements, u_get(self, "indexBuffer")));
    if (polygon) {
      mesh_upload(34963, indices, count * 2, 35048);
    }
  }
  imm_gl("glDrawElements",
         zxv_list(zxv_number(4), zxv_number(count), zxv_number(5123), last));
  imm_attributes(self, program, 0);
  if (!client) {
    imm_gl("glBindBuffer", zxv_list(zxv_number(34962), zxv_number(0)));
    imm_gl("glBindBuffer", zxv_list(elements, zxv_number(0)));
  }
}

static void batch_flush(zx_value self) {
  int used = zxv_length(u_get(self, "data")),
      polygon = batch_kind(self) == BATCH_POLYGON;
  if (!used) {
    return;
  }
  const char *most = polygon ? "maxTrianglesInBatch" : "maxSpritesInBatch";
  int size = polygon ? zxv_length(u_get(self, "indices")) : used / 20;
  zx_value blend = zxv_list(zxv_number(3042));
  u_number(self, "renderCalls", u_num(self, "renderCalls") + 1);
  u_number(self, "totalRenderCalls", u_num(self, "totalRenderCalls") + 1);
  if (size > u_num(self, most)) {
    u_number(self, most, size);
  }
  zxv_method0(u_get(self, "lastTexture"), "bind");
  if (zxv_truth(u_get(self, "blending"))) {
    zx_value functions = u_get(self, "functions");
    imm_gl("glEnable", blend);
    if (u_at_number(functions, 0) != -1) {
      imm_gl("glBlendFuncSeparate", functions);
    }
  } else {
    imm_gl("glDisable", blend);
  }
  batch_render(self, polygon ? size : size * 6);
  u_set(self, "data", zxv_array());
  if (polygon) {
    u_set(self, "indices", zxv_array());
  }
}

static void batch_need(zx_value self, const char *name, const char *action) {
  if (!batch_drawing(self)) {
    shape_error("IllegalStateException",
                zxv_concat(zxv_string(name), zxv_string(action)));
  }
}

/* Selects a texture and makes room for more vertices and triangles. */
static void batch_room(zx_value self, zx_value texture, int vertices, int triangles) {
  if (!zxv_equal(texture, u_get(self, "lastTexture"))) {
    batch_flush(self);
    u_set(self, "lastTexture", texture);
  } else if (zxv_length(u_get(self, "data")) + vertices > u_num(self, "limit") ||
             (batch_kind(self) == BATCH_POLYGON &&
              zxv_length(u_get(self, "indices")) + triangles >
                  u_num(self, "indexLimit"))) {
    batch_flush(self);
  }
}

static void batch_fit(zx_value self) {
  if (zxv_length(u_get(self, "data")) > u_num(self, "limit") ||
      (batch_kind(self) == BATCH_POLYGON &&
       zxv_length(u_get(self, "indices")) > u_num(self, "indexLimit"))) {
    shape_error("ArrayIndexOutOfBoundsException", zxv_string("The batch is too small"));
  }
}

static void batch_copy(zx_value self, zx_value source, int from, int count) {
  zx_value data = u_get(self, "data"), adjust = u_get(self, "adjust");
  if (from < 0 || count < 0 || from + count > zxv_length(source)) {
    shape_error("ArrayIndexOutOfBoundsException", zxv_string("Batch vertices"));
  }
  int moved = zxv_truth(u_get(self, "adjusting"));
  float m[6] = {0};
  static const char *const fields[] = {"m00", "m01", "m02", "m10", "m11", "m12"};
  for (int i = 0; moved && i < 6; i++) {
    m[i] = u_num(adjust, fields[i]);
  }
  for (int i = 0; i < count; i++) {
    if (moved && i % 5 < 2) {
      int at = from + i - i % 5, row = i % 5 * 3;
      float x = u_at_number(source, at), y = u_at_number(source, at + 1);
      u_push(data, zxv_number((float)(m[row] * x + m[row + 1] * y + m[row + 2])));
    } else {
      u_push(data, u_at(source, from + i));
    }
  }
}

static void batch_vertices(zx_value self, zx_value args) {
  zx_value texture = u_at(args, 0), source = u_at(args, 1);
  int from = u_int(args, 2), count = u_int(args, 3), limit = u_num(self, "limit");
  if (batch_kind(self) != BATCH_POLYGON) {
    if (!zxv_equal(texture, u_get(self, "lastTexture"))) {
      batch_room(self, texture, 0, 0);
    }
    do {
      int room = limit - zxv_length(u_get(self, "data"));
      if (!room) {
        batch_flush(self);
        room = limit;
      }
      int part = room < count ? room : count;
      batch_copy(self, source, from, part);
      from += part;
      count -= part;
    } while (count > 0);
    return;
  }
  int whole = u_num(self, "indexLimit") / 6 * 20, part = count,
      switched = !zxv_equal(texture, u_get(self, "lastTexture"));
  zx_value indices = u_get(self, "indices");
  if (switched || zxv_length(indices) + count / 20 * 6 > u_num(self, "indexLimit") ||
      zxv_length(u_get(self, "data")) + count > limit) {
    if (switched) {
      batch_room(self, texture, 0, 0);
    } else {
      batch_flush(self);
    }
    limit -= limit % 20;
    part = part < limit ? part : limit;
    part = part < whole ? part : whole;
  }
  int vertex = zxv_length(u_get(self, "data")) / 5;
  if (!part && count) {
    shape_error("ArrayIndexOutOfBoundsException", zxv_string("The batch is too small"));
  }
  for (;;) {
    mesh_quads(u_get(self, "indices"), vertex, part / 20);
    batch_copy(self, source, from, part);
    count -= part;
    if (!count) {
      break;
    }
    from += part;
    batch_flush(self);
    vertex = 0;
    if (part > count) {
      part = count < whole ? count : whole;
    }
  }
}

static void batch_triangles(zx_value self, zx_value source, int from, int count,
                            int vertex) {
  zx_value indices = u_get(self, "indices");
  if (from < 0 || from + count > zxv_length(source)) {
    shape_error("ArrayIndexOutOfBoundsException", zxv_string("Batch triangles"));
  }
  for (int i = from; i < from + count; i++) {
    u_push(indices, zxv_number((short)(u_int(source, i) + vertex)));
  }
}

static void batch_polygon(zx_value self, zx_value args, int n) {
  zx_value shape = u_at(args, 0), points = zxv_method0(shape, "getVertices"),
           uv = zxv_method0(shape, "getTextureCoords"),
           triangles = zxv_method0(shape, "getTriangles"),
           region = zxv_method0(shape, "getRegion");
  int count = zxv_length(points), corners = zxv_length(triangles);
  batch_room(self, u_get(region, "texture"), count * 5 / 2, corners);
  zx_value data = u_get(self, "data"), packed = u_get(self, "packed");
  batch_triangles(self, triangles, 0, corners, zxv_length(data) / 5);
  float p[10] = {0};
  for (int i = 1; i < n; i++) {
    p[i] = u_at_number(args, i);
  }
  float width = u_num(region, "regionWidth"), height = u_num(region, "regionHeight");
  float sx = n == 3 ? 1 : p[n == 5 ? 3 : 5] / width,
        sy = n == 3 ? 1 : p[n == 5 ? 4 : 6] / height;
  float cosine = gdx_sin(p[9], 1, 1), sine = gdx_sin(p[9], 1, 0), wx = p[1] + p[3],
        wy = p[2] + p[4];
  for (int i = 0; i < count; i += 2) {
    float x = u_at_number(points, i), y = u_at_number(points, i + 1);
    if (n < 10) {
      x = x * sx + p[1];
      y = y * sy + p[2];
    } else {
      float fx = (x * sx - p[3]) * p[7], fy = (y * sy - p[4]) * p[8];
      x = cosine * fx - sine * fy + wx;
      y = sine * fx + cosine * fy + wy;
    }
    u_push(data, zxv_number(x));
    u_push(data, zxv_number(y));
    u_push(data, packed);
    u_push(data, u_at(uv, i));
    u_push(data, u_at(uv, i + 1));
  }
  batch_fit(self);
}

static void batch_quad(zx_value self, zx_value args, int n, int adjusting) {
  Quad q;
  zx_value image = u_at(args, 0), texture = image;
  if (n == 4) {
    zx_value t = u_at(args, 3);
    float width = u_at_number(args, 1), height = u_at_number(args, 2),
          m00 = u_num(t, "m00"), m01 = u_num(t, "m01"), m02 = u_num(t, "m02"),
          m10 = u_num(t, "m10"), m11 = u_num(t, "m11"), m12 = u_num(t, "m12");
    float x[4] = {m02, m01 * height + m02, m00 * width + m01 * height + m02,
                  m00 * width + m02};
    float y[4] = {m12, m11 * height + m12, m10 * width + m11 * height + m12,
                  m10 * width + m12};
    for (int i = 0; i < 4; i++) {
      q.x[i] = x[i];
      q.y[i] = y[i];
    }
    quad_map(&q, u_num(image, "u"), u_num(image, "v2"), u_num(image, "u2"),
             u_num(image, "v"));
    texture = u_get(image, "texture");
  } else {
    texture = quad_read(&q, args, n, adjusting);
  }
  q.color = zxv_as_number(u_get(self, "packed"));
  batch_room(self, texture, 20, 6);
  zx_value data = u_get(self, "data"), corners = adjusting ? zxv_array() : data;
  if (batch_kind(self) == BATCH_POLYGON) {
    mesh_quads(u_get(self, "indices"), zxv_length(data) / 5, 1);
  }
  for (int i = 0; i < 4; i++) {
    quad_push(corners, &q, i);
  }
  if (adjusting) {
    batch_copy(self, corners, 0, 20);
  }
  batch_fit(self);
}

static zx_value batch_draw(zx_value self, zx_value args) {
  int n = zxv_length(args), kind = batch_kind(self),
      adjusting = zxv_truth(u_get(self, "adjusting"));
  while (n && u_is_undefined(u_at(args, n - 1))) {
    n--;
  }
  zx_value image = u_at(args, 0), second = u_at(args, 1);
  int list = zxv_is_array(second);
  if (kind == BATCH_CPU && list && u_int(args, 3) % 20) {
    shape_error("GdxRuntimeException", zxv_string("invalid vertex count"));
  }
  batch_need(self,
             adjusting               ? "CpuSpriteBatch"
             : kind == BATCH_POLYGON ? "PolygonSpriteBatch"
                                     : "SpriteBatch",
             ".begin must be called before draw.");
  if (list && n == 7) {
    int count = u_int(args, 3), corners = u_int(args, 6);
    batch_room(self, image, count, corners);
    batch_triangles(self, u_at(args, 4), u_int(args, 5), corners,
                    zxv_length(u_get(self, "data")) / 5);
    batch_copy(self, second, u_int(args, 2), count);
    batch_fit(self);
  } else if (list) {
    batch_vertices(self, args);
  } else if (kind == BATCH_POLYGON && u_is_function(u_get(image, "getTextureCoords"))) {
    batch_polygon(self, args, n);
  } else {
    batch_quad(self, args, n, adjusting);
  }
  return zxv_undefined();
}

/* A CpuSpriteBatch moves vertices itself, so changing its transform does not flush. */
static int batch_same_transform(zx_value matrix, zx_value other) {
  zx_value a = u_get(matrix, "val"), b = u_get(other, "val");
  static const int at[] = {0, 1, 4, 5, 12, 13};
  static const char *const fields[] = {"m00", "m10", "m01", "m11", "m02", "m12"};
  for (int i = 0; i < 6; i++) {
    double value = u_is_undefined(b) ? u_num(other, fields[i]) : u_at_number(b, at[i]);
    if (u_at_number(a, at[i]) != value) {
      return 0;
    }
  }
  return 1;
}

static int batch_is_identity(zx_value matrix) {
  zx_value v = u_get(matrix, "val");
  return u_at_number(v, 0) == 1 && u_at_number(v, 1) == 0 && u_at_number(v, 4) == 0 &&
         u_at_number(v, 5) == 1 && u_at_number(v, 12) == 0 && u_at_number(v, 13) == 0;
}

static void batch_cpu_transform(zx_value self, zx_value next) {
  zx_value real = u_get(self, "transform"), adjust = u_get(self, "adjust");
  if (batch_same_transform(real, next)) {
    u_set(self, "adjusting", zxv_boolean(0));
  } else if (batch_drawing(self)) {
    zxv_method1(u_get(self, "virtual"), "setAsAffine", next);
    u_set(self, "adjusting", zxv_boolean(1));
    if (zxv_truth(u_get(self, "identity"))) {
      zxv_method1(adjust, "set", next);
    } else {
      zx_value other = zxv_call0(zxv_import("./math.c", "Affine2"));
      zxv_method1(other, "set", next);
      zxv_method1(adjust, "set", real);
      zxv_method0(adjust, "inv");
      zxv_method1(adjust, "mul", other);
    }
  } else {
    zxv_method1(real, "setAsAffine", next);
    u_set(self, "identity", zxv_boolean(batch_is_identity(real)));
  }
}

static void batch_set_matrix(zx_value self, zx_value target, zx_value value) {
  int drawing = batch_drawing(self);
  if (drawing) {
    batch_flush(self);
  }
  zxv_method1(target, "set", value);
  if (drawing) {
    batch_matrices(self);
  }
}

static zx_value batch_cpu_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int adjusting = zxv_truth(u_get(self, "adjusting"));
  if (!u_int(binding, 1)) {
    return u_get(self, adjusting ? "virtual" : "transform");
  }
  batch_flush(self);
  if (adjusting) {
    zx_value next = u_get(self, "virtual");
    int identity = batch_is_identity(next);
    u_set(self, "identity", zxv_boolean(identity));
    if (!identity && zxv_as_number(zxv_method0(next, "det")) == 0) {
      shape_error("GdxRuntimeException",
                  zxv_string("Transform matrix is singular, can't sync"));
    }
    u_set(self, "adjusting", zxv_boolean(0));
    batch_set_matrix(self, u_get(self, "transform"), next);
  }
  return zxv_undefined();
}

enum {
  BATCH_BEGIN,
  BATCH_END,
  BATCH_FLUSH,
  BATCH_DISPOSE,
  BATCH_BLEND_ON,
  BATCH_BLEND_OFF,
  BATCH_BLENDING,
  BATCH_FUNCTION,
  BATCH_FUNCTIONS,
  BATCH_SET_SHADER,
  BATCH_SHADER,
  BATCH_SET_PROJECTION,
  BATCH_SET_TRANSFORM,
  BATCH_SOURCE
};

static void batch_functions(zx_value self, zx_value args, int together) {
  zx_value next = zxv_array(), old = u_get(self, "functions");
  int same = 1;
  for (int i = 0; i < 4; i++) {
    u_push(next, zxv_number(u_int(args, together ? i % 2 : i)));
    same = same && zxv_equal(u_at(next, i), u_at(old, i));
  }
  if (!same) {
    batch_flush(self);
    u_set(self, "functions", next);
  }
}

static zx_value batch_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), polygon = batch_kind(self) == BATCH_POLYGON,
      blending = zxv_truth(u_get(self, "blending"));
  const char *name = polygon ? "PolygonSpriteBatch" : "SpriteBatch";
  if (op == BATCH_BEGIN) {
    if (batch_drawing(self)) {
      shape_error("IllegalStateException",
                  zxv_concat(zxv_string(name),
                             zxv_string(".end must be called before begin.")));
    }
    u_number(self, "renderCalls", 0);
    imm_gl("glDepthMask", zxv_list(zxv_boolean(0)));
    zxv_method0(batch_program(self), "bind");
    batch_matrices(self);
    u_set(self, "drawing", zxv_boolean(1));
  } else if (op == BATCH_END) {
    batch_need(self, name, ".begin must be called before end.");
    batch_flush(self);
    u_set(self, "lastTexture", zxv_null());
    u_set(self, "drawing", zxv_boolean(0));
    imm_gl("glDepthMask", zxv_list(zxv_boolean(1)));
    if (blending) {
      imm_gl("glDisable", zxv_list(zxv_number(3042)));
    }
  } else if (op == BATCH_FLUSH) {
    batch_flush(self);
  } else if (op == BATCH_DISPOSE) {
    mesh_dispose(self);
    if (zxv_truth(u_get(self, "owns"))) {
      zxv_method0(u_get(self, "shader"), "dispose");
    }
  } else if (op == BATCH_BLEND_ON || op == BATCH_BLEND_OFF) {
    if (blending != (op == BATCH_BLEND_ON)) {
      batch_flush(self);
      u_set(self, "blending", zxv_boolean(op == BATCH_BLEND_ON));
    }
  } else if (op == BATCH_BLENDING) {
    return zxv_boolean(blending);
  } else if (op == BATCH_FUNCTION || op == BATCH_FUNCTIONS) {
    batch_functions(self, args, op == BATCH_FUNCTION);
  } else if (op == BATCH_SET_SHADER) {
    if (!polygon && zxv_equal(first, u_get(self, "customShader"))) {
      return zxv_undefined();
    }
    int drawing = batch_drawing(self);
    if (drawing) {
      batch_flush(self);
    }
    u_set(self, "customShader", first);
    if (drawing) {
      zxv_method0(batch_program(self), "bind");
      batch_matrices(self);
    }
  } else if (op == BATCH_SHADER) {
    return batch_program(self);
  } else if (op == BATCH_SET_TRANSFORM && batch_kind(self) == BATCH_CPU) {
    batch_cpu_transform(self, first);
  } else if (op == BATCH_SET_PROJECTION || op == BATCH_SET_TRANSFORM) {
    batch_set_matrix(
        self, u_get(self, op == BATCH_SET_PROJECTION ? "projection" : "transform"),
        first);
  } else {
    return u_at(u_get(self, "functions"), op - BATCH_SOURCE);
  }
  return zxv_undefined();
}

/* libGDX draws polygons from client memory on GL20 and sprites from buffers, unless
 * SpriteBatch.overrideVertexType chooses. A GL30 driver always needs buffers. */
static int batch_client(zx_value statics, int polygon) {
  zx_value types = zxv_import("./contracts.c", "VertexDataType"),
           gl30 = u_get(zxv_import("./services.c", "services"), "gl30"),
           type = u_get(statics, "overrideVertexType"),
           array = u_get(types, "VertexArray");
  int modern = !u_is_null(gl30) && !u_is_undefined(gl30);
  if (polygon) {
    return !modern;
  }
  if (u_is_null(type)) {
    if (modern) {
      return 0;
    }
    type = u_get(statics, "defaultVertexDataType");
  }
  if (!zxv_equal(type, array) && !zxv_equal(type, u_get(types, "VertexBufferObject"))) {
    shape_error("GdxRuntimeException",
                zxv_string("A batch supports VertexArray and VertexBufferObject data"));
  }
  return zxv_equal(type, array);
}

static zx_value batch_new(zx_value context, zx_value args) {
  zx_value statics = u_at(context, 0);
  int kind = u_int(context, 1), n = zxv_length(args), polygon = kind == BATCH_POLYGON;
  while (n && u_is_undefined(u_at(args, n - 1))) {
    n--;
  }
  int size = n         ? u_int(args, 0)
             : polygon ? 2000
                       : 1000,
      triangles = polygon && n > 2 ? u_int(args, 1) : size * 2;
  zx_value shader = n > 1 ? u_at(args, n - 1) : zxv_null();
  if (size > (polygon ? 32767 : 8191)) {
    zx_value text =
        zxv_string(polygon ? "Can't have more than 32767 vertices per batch: "
                           : "Can't have more than 8191 sprites per batch: ");
    shape_error("IllegalArgumentException",
                zxv_concat(text, zxv_to_string(zxv_number(size))));
  }
  zx_value self = zxv_record("kind", zxv_number(kind), "lastTexture", zxv_null(),
                             "adjusting", zxv_boolean(0), "blending", zxv_boolean(1));
  u_set(self, "functions",
        zxv_list(zxv_number(770), zxv_number(771), zxv_number(770), zxv_number(771)));
  u_number(self, "limit", size * (polygon ? 5 : 20));
  u_number(self, "indexLimit", polygon ? triangles * 3 : size * 6);
  u_number(self, polygon ? "maxTrianglesInBatch" : "maxSpritesInBatch", 0);
  mesh_init(self, batch_client(statics, polygon));
  tint_init(self);
  u_set(self, "owns", zxv_boolean(u_is_null(shader)));
  u_set(self, "shader", u_is_null(shader) ? batch_shader("u_projTrans", 1) : shader);
  if (!polygon) {
    zx_value indices = u_get(self, "indices"), target = zxv_number(34963);
    mesh_quads(indices, 0, size);
    if (!zxv_truth(u_get(self, "client"))) {
      imm_gl("glBindBuffer", zxv_list(target, u_get(self, "indexBuffer")));
      mesh_upload(34963, indices, size * 12, 35048);
      imm_gl("glBindBuffer", zxv_list(target, zxv_number(0)));
    }
  }

  zx_value methods;
  if (gdx_class(self, "batch", 0, &methods)) {
    static const char *const names[] = {"begin",
                                        "end",
                                        "flush",
                                        "dispose",
                                        "enableBlending",
                                        "disableBlending",
                                        "isBlendingEnabled",
                                        "setBlendFunction",
                                        "setBlendFunctionSeparate",
                                        "setShader",
                                        "getShader",
                                        "setProjectionMatrix",
                                        "setTransformMatrix",
                                        "getBlendSrcFunc",
                                        "getBlendDstFunc",
                                        "getBlendSrcFuncAlpha",
                                        "getBlendDstFuncAlpha"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], batch_method, i, 0);
    }
    gdx_share_self(methods, "draw", batch_draw);
    gdx_implement(methods, G2D "Batch");
    gdx_identify(methods, G2D "SpriteBatch");
  }

  if (polygon) {
    gdx_implement(self, G2D "PolygonBatch");
    return gdx_identify(self, G2D "PolygonSpriteBatch");
  }

  if (kind == BATCH_CPU) {
    u_set(self, "virtual", zxv_call0(zxv_import("./math.c", "Matrix4")));
    u_set(self, "adjust", zxv_call0(zxv_import("./math.c", "Affine2")));
    u_set(self, "identity", zxv_boolean(1));
    u_set(self, "getTransformMatrix", u_bind(batch_cpu_method, self, 0, 0));
    u_set(self, "flushAndSyncTransformMatrix", u_bind(batch_cpu_method, self, 1, 0));
    gdx_identify(self, G2D "CpuSpriteBatch");
  }
  return self;
}

static zx_value batch_default_shader(zx_value unused, zx_value args) {
  return batch_shader("u_projTrans", 1);
}
#endif
