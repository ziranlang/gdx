#ifndef GDX_SPRITE_CACHE_H
#define GDX_SPRITE_CACHE_H

/* SpriteCache keeps static vertices in one buffer. "limit" marks its filled part and
 * "position" the next vertex while a cache is being defined. */
enum {
  CACHE_BEGIN,
  CACHE_END,
  CACHE_CLEAR,
  CACHE_ADD,
  CACHE_START,
  CACHE_STOP,
  CACHE_DRAW,
  CACHE_DISPOSE,
  CACHE_SET_PROJECTION,
  CACHE_SET_TRANSFORM,
  CACHE_SET_SHADER,
  CACHE_SHADER
};

static void cache_state(const char *message) {
  shape_error("IllegalStateException", zxv_string(message));
}

static zx_value cache_at(zx_value caches, int id) {
  if (id < 0 || id >= zxv_length(caches)) {
    zx_value text = zxv_concat(zxv_string("index can't be >= size: "),
                               zxv_to_string(zxv_number(id)));
    shape_error("IndexOutOfBoundsException",
                zxv_concat(zxv_concat(text, zxv_string(" >= ")),
                           zxv_to_string(zxv_number(zxv_length(caches)))));
  }
  return u_at(caches, id);
}

static void cache_open(zx_value self, zx_value args) {
  zx_value caches = u_get(self, "caches"), id = u_at(args, 0);
  if (batch_drawing(self)) {
    cache_state("end must be called before beginCache");
  }
  if (!u_is_null(u_get(self, "current"))) {
    cache_state("endCache must be called before begin.");
  }
  u_set(self, "dirty", zxv_boolean(1));
  if (!u_is_undefined(id)) {
    zx_value cache = cache_at(caches, zxv_as_number(id));
    if (zxv_as_number(id) != zxv_length(caches) - 1) {
      u_set(self, "current", cache);
      u_set(self, "position", u_get(cache, "offset"));
      return;
    }
    zxv_method0(caches, "pop");
    u_set(self, "limit", u_get(cache, "offset"));
  }
  zx_value limit = u_get(self, "limit"),
           cache = zxv_record("id", zxv_number(zxv_length(caches)), "offset", limit,
                              "textures", zxv_null(), "most", zxv_number(0));
  u_push(caches, cache);
  u_set(self, "current", cache);
  u_set(self, "position", limit);
  u_set(self, "limit", u_get(self, "capacity"));
}

static zx_value cache_close(zx_value self) {
  zx_value cache = u_get(self, "current"), caches = u_get(self, "caches");
  if (u_is_null(cache)) {
    cache_state("beginCache must be called before endCache.");
  }
  int count = u_num(self, "position") - u_num(cache, "offset");
  if (u_is_null(u_get(cache, "textures"))) {
    u_number(cache, "most", count);
    u_set(self, "limit", u_get(self, "position"));
  } else {
    int most = u_num(cache, "most");
    if (count > most) {
      zx_value text = zxv_string("If a cache is not the last created, it cannot be "
                                 "redefined with more entries "
                                 "than when it was first created: ");
      text = zxv_concat(zxv_concat(text, zxv_to_string(zxv_number(count))),
                        zxv_string(" ("));
      text = zxv_concat(zxv_concat(text, zxv_to_string(zxv_number(most))),
                        zxv_string(" max)"));
      shape_error("GdxRuntimeException", text);
    }
    zx_value last = u_at(caches, zxv_length(caches) - 1);
    u_number(self, "limit", u_num(last, "offset") + u_num(last, "most"));
  }
  u_set(cache, "textures", u_get(self, "textures"));
  u_set(cache, "counts", u_get(self, "counts"));
  u_set(self, "textures", zxv_array());
  u_set(self, "counts", zxv_array());
  u_set(self, "current", zxv_null());
  u_number(self, "position", 0);
  u_set(self, "dirty", zxv_boolean(1));
  return u_get(cache, "id");
}

static void cache_put(zx_value self, zx_value texture, zx_value source, int from,
                      int length) {
  zx_value textures = u_get(self, "textures"), counts = u_get(self, "counts"),
           data = u_get(self, "data");
  if (u_is_null(u_get(self, "current"))) {
    cache_state("beginCache must be called before add.");
  }
  int count = length / (zxv_truth(u_get(self, "indexed")) ? 20 : 30) * 6,
      last = zxv_length(textures) - 1, at = u_num(self, "position");
  if (last < 0 || !zxv_equal(u_at(textures, last), texture)) {
    u_push(textures, texture);
    u_push(counts, zxv_number(count));
  } else {
    zxv_set(counts, zxv_number(last), zxv_number(u_at_number(counts, last) + count));
  }
  if (from < 0 || length < 0 || from + length > zxv_length(source)) {
    shape_error("IndexOutOfBoundsException", zxv_string("Sprite cache vertices"));
  }
  if (at + length > u_num(self, "limit")) {
    shape_error("BufferOverflowException", zxv_null());
  }
  for (int i = 0; i < length; i++) {
    if (at + i < zxv_length(data)) {
      zxv_set(data, zxv_number(at + i), u_at(source, from + i));
    } else {
      u_push(data, u_at(source, from + i));
    }
  }
  u_number(self, "position", at + length);
}

static void cache_quad(zx_value self, zx_value texture, zx_value corners) {
  int indexed = zxv_truth(u_get(self, "indexed"));
  static const int order[] = {0, 1, 2, 2, 3, 0};
  zx_value list = indexed ? corners : zxv_array();
  for (int i = 0; !indexed && i < 30; i++) {
    u_push(list, u_at(corners, order[i / 5] * 5 + i % 5));
  }
  cache_put(self, texture, list, 0, indexed ? 20 : 30);
}

static void cache_add(zx_value self, zx_value args) {
  int n = zxv_length(args);
  zx_value image = u_at(args, 0), corners = zxv_array();
  while (n && u_is_undefined(u_at(args, n - 1))) {
    n--;
  }
  if (n == 1) {
    cache_quad(self, zxv_method0(image, "getTexture"),
               zxv_method0(image, "getVertices"));
    return;
  }
  if (n == 4) {
    cache_put(self, image, u_at(args, 1), u_int(args, 2), u_int(args, 3));
    return;
  }
  Quad q;
  zx_value texture = quad_read(&q, args, n, 0);
  q.color = zxv_as_number(n == 10 && !quad_is_region(image) ? u_at(args, 9)
                                                            : u_get(self, "packed"));
  for (int i = 0; i < 4; i++) {
    quad_push(corners, &q, i);
  }
  cache_quad(self, texture, corners);
}

static void cache_start(zx_value self) {
  if (batch_drawing(self)) {
    cache_state("end must be called before begin.");
  }
  if (!u_is_null(u_get(self, "current"))) {
    cache_state("endCache must be called before begin");
  }
  zx_value program = batch_program(self), both = u_get(self, "combined");
  u_number(self, "renderCalls", 0);
  tint_combine(self);
  imm_gl("glDepthMask", zxv_list(zxv_boolean(0)));
  zxv_method0(program, "bind");
  if (u_is_null(u_get(self, "customShader"))) {
    zxv_method2(program, "setUniformMatrix", zxv_string("u_projectionViewMatrix"),
                both);
  } else {
    zxv_method2(program, "setUniformMatrix", zxv_string("u_proj"),
                u_get(self, "projection"));
    zxv_method2(program, "setUniformMatrix", zxv_string("u_trans"),
                u_get(self, "transform"));
    zxv_method2(program, "setUniformMatrix", zxv_string("u_projTrans"), both);
  }
  zxv_method2(program, "setUniformi", zxv_string("u_texture"), zxv_number(0));
  imm_gl("glBindBuffer", zxv_list(zxv_number(34962), u_get(self, "vertexBuffer")));
  if (zxv_truth(u_get(self, "dirty"))) {
    int limit = u_num(self, "limit");
    mesh_upload(
        34962,
        zxv_method2(u_get(self, "data"), "slice", zxv_number(0), zxv_number(limit)),
        limit * 4, 35044);
    u_set(self, "dirty", zxv_boolean(0));
  }
  imm_attributes(self, program, 1);
  if (zxv_truth(u_get(self, "indexed"))) {
    zx_value indices = u_get(self, "indices");
    imm_gl("glBindBuffer", zxv_list(zxv_number(34963), u_get(self, "indexBuffer")));
    if (!zxv_truth(u_get(self, "uploaded"))) {
      mesh_upload(34963, indices, zxv_length(indices) * 2, 35044);
      u_set(self, "uploaded", zxv_boolean(1));
    }
  }
  u_set(self, "drawing", zxv_boolean(1));
}

static void cache_stop(zx_value self) {
  if (!batch_drawing(self)) {
    cache_state("begin must be called before end.");
  }
  u_set(self, "drawing", zxv_boolean(0));
  imm_gl("glDepthMask", zxv_list(zxv_boolean(1)));
  imm_attributes(self, batch_program(self), 0);
  imm_gl("glBindBuffer", zxv_list(zxv_number(34962), zxv_number(0)));
  if (zxv_truth(u_get(self, "indexed"))) {
    imm_gl("glBindBuffer", zxv_list(zxv_number(34963), zxv_number(0)));
  }
}

static void cache_draw(zx_value self, zx_value args) {
  if (!batch_drawing(self)) {
    cache_state("SpriteCache.begin must be called before draw.");
  }
  zx_value cache = cache_at(u_get(self, "caches"), u_int(args, 0)),
           textures = u_get(cache, "textures"), counts = u_get(cache, "counts"),
           triangles = zxv_number(4);
  int indexed = zxv_truth(u_get(self, "indexed")), total = zxv_length(textures),
      part = !u_is_undefined(u_at(args, 1)), room = part ? u_int(args, 2) * 6 : 0,
      offset = (int)u_num(cache, "offset") / (indexed ? 20 : 30) * 6 +
               (part ? u_int(args, 1) * 6 : 0);
  for (int i = 0; i < total; i++) {
    int count = u_at_number(counts, i);
    zxv_method0(u_at(textures, i), "bind");
    if (part && count > room) {
      i = total;
      count = room;
    } else {
      room -= count;
    }
    if (count && indexed) {
      int most = zxv_length(u_get(self, "indices"));
      if (count + offset > most) {
        shape_error("GdxRuntimeException",
                    zxv_string("Mesh attempting to access memory outside of the index "
                               "buffer"));
      }
      imm_gl("glDrawElements", zxv_list(triangles, zxv_number(count), zxv_number(5123),
                                        zxv_number(offset * 2)));
    } else if (count) {
      imm_gl("glDrawArrays",
             zxv_list(triangles, zxv_number(offset), zxv_number(count)));
    }
    offset += count;
  }
  u_number(self, "renderCalls", u_num(self, "renderCalls") + total);
  u_number(self, "totalRenderCalls", u_num(self, "totalRenderCalls") + total);
}

static zx_value cache_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == CACHE_BEGIN) {
    cache_open(self, args);
  } else if (op == CACHE_END) {
    return cache_close(self);
  } else if (op == CACHE_CLEAR) {
    u_set(self, "caches", zxv_array());
    u_number(self, "position", 0);
    u_number(self, "limit", 0);
    u_set(self, "dirty", zxv_boolean(1));
  } else if (op == CACHE_ADD) {
    cache_add(self, args);
  } else if (op == CACHE_START) {
    cache_start(self);
  } else if (op == CACHE_STOP) {
    cache_stop(self);
  } else if (op == CACHE_DRAW) {
    cache_draw(self, args);
  } else if (op == CACHE_DISPOSE) {
    mesh_dispose(self);
    if (!u_is_null(u_get(self, "shader"))) {
      zxv_method0(u_get(self, "shader"), "dispose");
    }
  } else if (op == CACHE_SET_SHADER) {
    u_set(self, "customShader", first);
  } else if (op == CACHE_SHADER) {
    return u_get(self, "customShader");
  } else {
    if (batch_drawing(self)) {
      cache_state("Can't set the matrix within begin/end.");
    }
    zxv_method1(u_get(self, op == CACHE_SET_PROJECTION ? "projection" : "transform"),
                "set", first);
  }
  return zxv_undefined();
}

static zx_value cache_new(zx_value unused, zx_value args) {
  int n = zxv_length(args);
  while (n && u_is_undefined(u_at(args, n - 1))) {
    n--;
  }
  int size = n ? u_int(args, 0) : 1000, indexed = n && zxv_truth(u_at(args, n - 1));
  zx_value shader = n > 2 ? u_at(args, 1) : batch_shader("u_projectionViewMatrix", 0);
  if (indexed && size > 8191) {
    shape_error("IllegalArgumentException",
                zxv_concat(zxv_string("Can't have more than 8191 sprites per batch: "),
                           zxv_to_string(zxv_number(size))));
  }
  zx_value self = zxv_record("shader", shader, "caches", zxv_array(), "current",
                             zxv_null(), "textures", zxv_array(), "counts", zxv_array(),
                             "indexed", zxv_boolean(indexed && size));
  mesh_init(self, 0);
  tint_init(self);
  if (indexed) {
    mesh_quads(u_get(self, "indices"), 0, size);
  }
  u_number(self, "capacity", size * (indexed ? 20 : 30));
  u_number(self, "position", 0);
  u_number(self, "limit", 0);
  u_set(self, "dirty", zxv_boolean(0));

  zx_value methods;
  if (gdx_class(self, "cache", 0, &methods)) {
    static const char *const names[] = {"beginCache",
                                        "endCache",
                                        "clear",
                                        "add",
                                        "begin",
                                        "end",
                                        "draw",
                                        "dispose",
                                        "setProjectionMatrix",
                                        "setTransformMatrix",
                                        "setShader",
                                        "getCustomShader"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], cache_method, i, 0);
    }
    gdx_identify(methods, G2D "SpriteCache");
  }

  return self;
}
#endif
