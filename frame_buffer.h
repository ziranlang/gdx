#ifndef GDX_FRAME_BUFFER_H
#define GDX_FRAME_BUFFER_H
#include "frame_builder.h"

/* Frame buffers from libGDX 1.14.2 (Apache-2.0). Fields that start with _ belong to
 * this file. */
enum {
  FRAME = 36160,
  RENDER = 36161,
  COLOR_POINT = 36064,
  DEPTH_POINT = 36096,
  STENCIL_POINT = 36128,
  PACKED_POINT = 33306,
  FRAME_COMPLETE = 36053,
  FRAME_UNSUPPORTED = 36061
};

static zx_value frame_groups;
static int frame_default = 0, frame_default_known = 0;

static void frame_fail(const char *name, const char *text) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", zxv_string(text), "cause",
                       zxv_null()));
}

static zx_value frame_gl(const char *name, zx_value args) {
  zx_value driver = u_get(services, "gl20");
  if (u_is_null(driver) || u_is_undefined(driver)) {
    frame_fail("GdxRuntimeException", "A GL driver is required");
  }
  return gdx_invoke(driver, name, args);
}

static void frame_gl30(const char *name, zx_value args) {
  gdx_invoke(u_get(services, "gl30"), name, args);
}

static void frame_gl2(const char *name, double first, double second) {
  frame_gl(name, zxv_list(zxv_number(first), zxv_number(second)));
}

static int frame_flag(zx_value object, const char *name) {
  return zxv_truth(u_get(object, name));
}

static int frame_app(const char *type) {
  zx_value value = gdx_invoke(u_get(services, "app"), "getType", zxv_array());
  return u_is(gdx_invoke(value, "name", zxv_array()), type);
}

static zx_value frame_graphics(const char *name, zx_value args) {
  return gdx_invoke(u_get(services, "graphics"), name, args);
}

static int frame_extension(const char *name) {
  return zxv_truth(frame_graphics("supportsExtension", zxv_list(zxv_string(name))));
}

static int frame_modern(void) {
  return zxv_truth(frame_graphics("isGL30Available", zxv_array()));
}

static int frame_packs(void) {
  return frame_extension("GL_OES_packed_depth_stencil") ||
         frame_extension("GL_EXT_packed_depth_stencil");
}

static int frame_size(zx_value array) {
  return (int)u_num(array, "size");
}

static zx_value frame_item(zx_value array, int i) {
  return zxv_method1(array, "get", zxv_number(i));
}

static zx_value frame_specs(zx_value self) {
  return u_get(u_get(self, "_builder"), "textureAttachmentSpecs");
}

static int frame_is_color(zx_value spec) {
  return !frame_flag(spec, "isDepth") && !frame_flag(spec, "isStencil");
}

static void frame_check(zx_value builder) {
  const char *kind = "GdxRuntimeException";
  zx_value specs = u_get(builder, "textureAttachmentSpecs");
  int packed = frame_flag(builder, "hasPackedStencilDepthRenderBuffer"),
      modern = frame_modern();
  if (u_num(builder, "samples") > 0) {
    if (!modern) {
      frame_fail(kind, "Framebuffer multisample requires GLES 3.0+");
    }
    if (frame_size(specs) > 0) {
      frame_fail(kind, "Framebuffer multisample with texture attachments not yet "
                       "supported");
    }
  }
  if (!modern) {
    if (!frame_packs() && packed) {
      frame_fail(kind, "Packed Stencil/Render render buffers are not available on GLES "
                       "2.0");
    }
    if (frame_size(specs) > 1) {
      frame_fail(kind, "Multiple render targets not available on GLES 2.0");
    }
    for (int i = 0; i < frame_size(specs); i++) {
      zx_value spec = frame_item(specs, i);
      if (frame_flag(spec, "isDepth")) {
        frame_fail(kind,
                   "Depth texture FrameBuffer Attachment not available on GLES 2.0");
      }
      if (frame_flag(spec, "isStencil")) {
        frame_fail(kind,
                   "Stencil texture FrameBuffer Attachment not available on GLES 2.0");
      }
      if (frame_flag(spec, "isFloat") && !frame_extension("OES_texture_float")) {
        frame_fail(kind,
                   "Float texture FrameBuffer Attachment not available on GLES 2.0");
      }
    }
  }
  if (packed && (frame_flag(builder, "hasDepthRenderBuffer") ||
                 frame_flag(builder, "hasStencilRenderBuffer"))) {
    frame_fail(kind,
               "Frame buffer couldn't be constructed: packed stencil depth buffer "
               "cannot be specified together with separated depth or stencil "
               "buffer");
  }
}

/* Rendering to float textures needs an extension of WebGL 2. */
static void frame_check_float(void) {
  if (frame_modern() && frame_app("WebGL") &&
      !frame_extension("EXT_color_buffer_float")) {
    frame_fail("GdxRuntimeException",
               "Extension EXT_color_buffer_float not supported!");
  }
}

static zx_value frame_texture(zx_value self, zx_value spec) {
  zx_value builder = u_get(self, "_builder"), width = u_get(builder, "width"),
           height = u_get(builder, "height"), texture, data;
  zx_value filters = zxv_import("./contracts.c", "TextureFilter");
  zx_value filter = u_get(filters, "Linear");
  int kind = u_num(self, "_kind"), smooth = 1;
  if (kind == FRAME_FLOAT) {
    data = zxv_invoke_values(zxv_import("./pixmaps.c", "FloatTextureData"),
                             zxv_list(width, height, u_get(spec, "internalFormat"),
                                      u_get(spec, "format"), u_get(spec, "type"),
                                      u_get(spec, "isGpuOnly")));
    if (!frame_app("Desktop") && !frame_app("Applet")) {
      filter = u_get(filters, "Nearest");
    }
  } else {
    data = zxv_invoke_values(zxv_import("./game.c", "GLOnlyTextureData"),
                             zxv_list(width, height, zxv_number(0),
                                      u_get(spec, "internalFormat"),
                                      u_get(spec, "format"), u_get(spec, "type")));
    smooth = kind == FRAME_CUBE || !frame_flag(spec, "isDepth") || !frame_app("WebGL");
  }
  if (kind == FRAME_CUBE) {
    texture = zxv_invoke_values(zxv_import("./textures.c", "Cubemap"),
                                zxv_list(data, data, data, data, data, data));
  } else {
    texture = zxv_call1(zxv_import("./game.c", "Texture"), data);
  }
  if (smooth) {
    zxv_method2(texture, "setFilter", filter, filter);
  }
  zx_value wrap = u_get(zxv_import("./contracts.c", "TextureWrap"), "ClampToEdge");
  zxv_method2(texture, "setWrap", wrap, wrap);
  return texture;
}

static void frame_attach_target(int point, zx_value target, zx_value texture) {
  frame_gl("glFramebufferTexture2D",
           zxv_list(zxv_number(FRAME), zxv_number(point), target,
                    zxv_method0(texture, "getTextureObjectHandle"), zxv_number(0)));
}

static void frame_attach(int point, zx_value texture) {
  frame_attach_target(point, zxv_number(3553), texture);
}

static void frame_attach_render(int point, zx_value handle) {
  frame_gl("glFramebufferRenderbuffer",
           zxv_list(zxv_number(FRAME), zxv_number(point), zxv_number(RENDER), handle));
}

static zx_value frame_storage(zx_value self, zx_value format) {
  zx_value builder = u_get(self, "_builder"), kind = zxv_number(RENDER),
           samples = u_get(builder, "samples"), width = u_get(builder, "width"),
           height = u_get(builder, "height");
  zx_value handle = frame_gl("glGenRenderbuffer", zxv_array());
  frame_gl("glBindRenderbuffer", zxv_list(kind, handle));
  if (zxv_as_number(samples) > 0) {
    frame_gl30("glRenderbufferStorageMultisample",
               zxv_list(kind, samples, format, width, height));
  } else {
    frame_gl("glRenderbufferStorage", zxv_list(kind, format, width, height));
  }
  return handle;
}

static const char *frame_handles[] = {"_depth", "_stencil", "_packed"};
static const char *frame_wants[] = {"hasDepthRenderBuffer", "hasStencilRenderBuffer",
                                    "hasPackedStencilDepthRenderBuffer"};

static zx_value frame_part_format(zx_value builder, int part) {
  zx_value spec = part == 0   ? u_get(builder, "depthRenderBufferSpec")
                  : part == 1 ? u_get(builder, "stencilRenderBufferSpec")
                              : u_get(builder, "packedStencilDepthRenderBufferSpec");
  return u_get(spec, "internalFormat");
}

/* Some drivers want depth and stencil in one buffer. */
static int frame_repack(zx_value self) {
  zx_value builder = u_get(self, "_builder");
  for (int i = 0; i < 3; i++) {
    if (frame_flag(builder, frame_wants[i])) {
      frame_gl("glDeleteRenderbuffer", zxv_list(u_get(self, frame_handles[i])));
      u_number(self, frame_handles[i], 0);
    }
  }
  zx_value handle = frame_storage(self, zxv_number(35056));
  u_set(self, "_packed", handle);
  u_set(self, "_hasPacked", zxv_boolean(1));
  frame_gl2("glBindRenderbuffer", RENDER, 0);
  frame_attach_render(DEPTH_POINT, handle);
  frame_attach_render(STENCIL_POINT, handle);
  return (int)zxv_as_number(
      frame_gl("glCheckFramebufferStatus", zxv_list(zxv_number(FRAME))));
}

static void frame_release_textures(zx_value self) {
  zx_value textures = u_get(self, "_textures");
  for (int i = 0; i < frame_size(textures); i++) {
    zxv_method0(frame_item(textures, i), "dispose");
  }
}

static void frame_reject(zx_value self, int result) {
  zx_value builder = u_get(self, "_builder");
  frame_release_textures(self);
  if (frame_flag(self, "_hasPacked")) {
    frame_gl("glDeleteBuffer", zxv_list(u_get(self, "_packed")));
  } else {
    for (int i = 0; i < 2; i++) {
      if (frame_flag(builder, frame_wants[i])) {
        frame_gl("glDeleteRenderbuffer", zxv_list(u_get(self, frame_handles[i])));
      }
    }
  }
  frame_gl("glDeleteFramebuffer", zxv_list(u_get(self, "_frame")));
  char text[96];
  const char *reason = result == 36054   ? "incomplete attachment"
                       : result == 36057 ? "incomplete dimensions"
                       : result == 36055 ? "missing attachment"
                       : result == FRAME_UNSUPPORTED
                           ? "unsupported combination of formats"
                       : result == 36182 ? "multisample mismatch"
                                         : NULL;
  if (reason) {
    snprintf(text, sizeof text, "Frame buffer couldn't be constructed: %s", reason);
  } else {
    snprintf(text, sizeof text,
             "Frame buffer couldn't be constructed: unknown error %d", result);
  }
  frame_fail("IllegalStateException", text);
}

/* The textures and color buffers. Gives the number of color attachments. */
static int frame_build_colors(zx_value self, int many) {
  zx_value textures = u_get(self, "_textures"), specs = frame_specs(self);
  zx_value buffers = u_get(u_get(self, "_builder"), "colorRenderBufferSpecs");
  int colors = 0;
  for (int i = 0; i < frame_size(specs); i++) {
    zx_value spec = frame_item(specs, i), texture = frame_texture(self, spec);
    zxv_method1(textures, "add", texture);
    if (!many) {
      frame_gl("glBindTexture",
               zxv_list(u_get(texture, "glTarget"),
                        zxv_method0(texture, "getTextureObjectHandle")));
    } else if (frame_is_color(spec)) {
      frame_attach(COLOR_POINT + colors++, texture);
    } else {
      frame_attach(frame_flag(spec, "isDepth") ? DEPTH_POINT : STENCIL_POINT, texture);
    }
  }
  for (int i = 0; i < frame_size(buffers); i++) {
    zx_value handle =
        frame_storage(self, u_get(frame_item(buffers, i), "internalFormat"));
    frame_attach_render(COLOR_POINT + colors++, handle);
    u_push(u_get(self, "_colors"), handle);
  }
  return colors;
}

static void frame_build(zx_value self) {
  zx_value builder = u_get(self, "_builder"), textures = u_get(self, "_textures");
  zx_value buffers = zxv_import("./buffers.c", "BufferUtils");
  int count = frame_size(frame_specs(self)), many = count > 1;
  frame_check(builder);
  if (!frame_default_known) {
    frame_default_known = 1;
    if (frame_app("iOS")) {
      zx_value known = zxv_method1(buffers, "newIntBuffer", zxv_number(16));
      frame_gl("glGetIntegerv", zxv_list(zxv_number(36006), known));
      frame_default = zxv_as_number(zxv_method1(known, "get", zxv_number(0)));
    }
  }
  u_set(self, "_frame", frame_gl("glGenFramebuffer", zxv_array()));
  frame_gl("glBindFramebuffer", zxv_list(zxv_number(FRAME), u_get(self, "_frame")));
  for (int i = 0; i < 3; i++) {
    if (frame_flag(builder, frame_wants[i])) {
      u_set(self, frame_handles[i], frame_storage(self, frame_part_format(builder, i)));
    }
  }
  if (frame_flag(builder, frame_wants[2])) {
    u_set(self, "_hasPacked", zxv_boolean(1));
  }
  int colors = frame_build_colors(self, many);
  if (many || u_num(builder, "samples") > 0) {
    zx_value draws = zxv_method1(buffers, "newIntBuffer", zxv_number(colors));
    for (int i = 0; i < colors; i++) {
      zxv_method1(draws, "put", zxv_number(COLOR_POINT + i));
    }
    zxv_method1(draws, "position", zxv_number(0));
    u_set(self, "_draws", draws);
    frame_gl30("glDrawBuffers", zxv_list(zxv_number(colors), draws));
  } else if (count > 0) {
    zx_value texture = zxv_method0(textures, "first");
    int sides = u_num(self, "_kind") == FRAME_CUBE ? 6 : 0;
    for (int i = 0; i < sides; i++) {
      frame_attach_target(COLOR_POINT, zxv_number(34069 + i), texture);
    }
    if (!sides) {
      frame_attach(COLOR_POINT, texture);
    }
  }
  static const int points[] = {DEPTH_POINT, STENCIL_POINT, PACKED_POINT};
  for (int i = 0; i < 3; i++) {
    if (frame_flag(builder, frame_wants[i])) {
      frame_attach_render(points[i], u_get(self, frame_handles[i]));
    }
  }
  frame_gl2("glBindRenderbuffer", RENDER, 0);
  for (int i = 0; i < frame_size(textures); i++) {
    frame_gl("glBindTexture",
             zxv_list(u_get(frame_item(textures, i), "glTarget"), zxv_number(0)));
  }
  int result = (int)zxv_as_number(
      frame_gl("glCheckFramebufferStatus", zxv_list(zxv_number(FRAME))));
  if (result == FRAME_UNSUPPORTED && frame_flag(builder, frame_wants[0]) &&
      frame_flag(builder, frame_wants[1]) && frame_packs()) {
    result = frame_repack(self);
  }
  frame_gl2("glBindFramebuffer", FRAME, frame_default);
  if (result != FRAME_COMPLETE) {
    frame_reject(self, result);
  }
}

static zx_value frame_group(zx_value app, int make) {
  for (int i = 0; i < zxv_length(frame_groups); i++) {
    if (zxv_equal(u_at(u_at(frame_groups, i), 0), app)) {
      return u_at(u_at(frame_groups, i), 1);
    }
  }
  zx_value list = make ? zxv_array() : zxv_null();
  if (make) {
    u_push(frame_groups, zxv_list(app, list));
  }
  return list;
}

/* Every build puts the buffer in the list of its app again. */
static void frame_start(zx_value self) {
  frame_build(self);
  u_push(frame_group(u_get(services, "app"), 1), self);
}

static void frame_dispose(zx_value self) {
  frame_release_textures(self);
  frame_gl("glDeleteRenderbuffer", zxv_list(u_get(self, "_packed")));
  frame_gl("glDeleteRenderbuffer", zxv_list(u_get(self, "_depth")));
  frame_gl("glDeleteRenderbuffer", zxv_list(u_get(self, "_stencil")));
  frame_gl("glDeleteFramebuffer", zxv_list(u_get(self, "_frame")));
  zx_value list = frame_group(u_get(services, "app"), 0);
  double at = u_is_null(list) ? -1 : zxv_index(list, self, 0);
  if (at >= 0) {
    zxv_splice(list, at, 1, zxv_undefined());
  }
}

static zx_value frame_unbind(zx_value context, zx_value args) {
  frame_gl2("glBindFramebuffer", FRAME, frame_default);
  return zxv_undefined();
}

static void frame_blit(zx_value self, zx_value target, int bits) {
  zx_value from = u_get(self, "_builder"), to = u_get(target, "_builder"),
           zero = zxv_number(0);
  frame_gl30("glBlitFramebuffer",
             zxv_list(zero, zero, u_get(from, "width"), u_get(from, "height"), zero,
                      zero, u_get(to, "width"), u_get(to, "height"), zxv_number(bits),
                      zxv_number(9728)));
}

static void frame_draw_buffers(zx_value buffer) {
  frame_gl30("glDrawBuffers", zxv_list(zxv_method0(buffer, "limit"), buffer));
}

/* A driver may refuse a draw buffer without the ones before it, so those get NONE. */
static void frame_transfer(zx_value self, zx_value target, int bits) {
  zx_value buffers = zxv_import("./buffers.c", "BufferUtils"),
           draws = u_get(self, "_transfer"), specs = frame_specs(target);
  if (u_is_null(draws)) {
    zx_value most = zxv_method1(buffers, "newIntBuffer", zxv_number(1));
    frame_gl("glGetIntegerv", zxv_list(zxv_number(36063), most));
    most = zxv_method1(most, "get", zxv_number(0));
    draws = zxv_method1(buffers, "newIntBuffer", most);
    u_set(self, "_transfer", draws);
  }
  zx_value from = u_get(self, "_builder"), to = u_get(target, "_builder");
  if (u_num(from, "width") != u_num(to, "width") ||
      u_num(from, "height") != u_num(to, "height")) {
    frame_fail("IllegalArgumentException",
               "source and destination frame buffers must have same size.");
  }
  frame_gl2("glBindFramebuffer", 36008, u_num(self, "_frame"));
  frame_gl2("glBindFramebuffer", 36009, u_num(target, "_frame"));
  if (bits & 0x4000) {
    int colors = 0;
    for (int i = 0; i < frame_size(specs); i++) {
      colors += frame_is_color(frame_item(specs, i));
    }
    zxv_method0(draws, "clear");
    for (int at = 0; at < colors; at++) {
      frame_gl30("glReadBuffer", zxv_list(zxv_number(COLOR_POINT + at)));
      for (int i = 0; i < colors; i++) {
        zxv_method1(draws, "put", zxv_number(at == i ? COLOR_POINT + i : 0));
      }
      zxv_method0(draws, "flip");
      frame_draw_buffers(draws);
      frame_blit(self, target, bits);
      bits = 0x4000;
    }
  }
  if (bits != 0x4000) {
    frame_blit(self, target, bits);
  }
  if (!u_is_null(u_get(target, "_draws"))) {
    frame_draw_buffers(u_get(target, "_draws"));
  }
  frame_gl2("glBindFramebuffer", 36008, 0);
  frame_gl2("glBindFramebuffer", 36009, 0);
}

/* What both buffers have in common. */
static int frame_shared_bits(zx_value self, zx_value target) {
  zx_value builder = u_get(self, "_builder"), specs = frame_specs(target);
  int bits = 0, packed = frame_flag(builder, frame_wants[2]);
  for (int i = 0; i < frame_size(specs); i++) {
    zx_value spec = frame_item(specs, i);
    if (frame_flag(spec, "isDepth") &&
        (packed || frame_flag(builder, frame_wants[0]))) {
      bits |= 0x100;
    } else if (frame_flag(spec, "isStencil") &&
               (packed || frame_flag(builder, frame_wants[1]))) {
      bits |= 0x400;
    } else if (zxv_length(u_get(self, "_colors")) > 0) {
      bits |= 0x4000;
    }
  }
  return bits;
}

enum {
  FRAME_TEXTURE,
  FRAME_TEXTURES,
  FRAME_DISPOSE,
  FRAME_BIND,
  FRAME_BEGIN,
  FRAME_END,
  FRAME_TRANSFER,
  FRAME_HANDLE,
  FRAME_DEPTH,
  FRAME_COLOR,
  FRAME_STENCIL,
  FRAME_HEIGHT,
  FRAME_WIDTH,
  FRAME_NEXT,
  FRAME_SIDE
};

static zx_value frame_side(zx_value self) {
  int side = u_num(self, "_side");
  zx_value sides = zxv_import("./contracts.c", "CubemapSide");
  return side < 0 ? zxv_null() : u_at(zxv_method0(sides, "values"), side);
}

static zx_value frame_next(zx_value self) {
  int side = u_num(self, "_side");
  if (side == 5) {
    return zxv_boolean(0);
  }
  u_number(self, "_side", side + 1);
  frame_attach_target(COLOR_POINT, zxv_number(34070 + side),
                      zxv_method0(u_get(self, "_textures"), "first"));
  return zxv_boolean(1);
}

static zx_value frame_color(zx_value self, int index) {
  zx_value colors = u_get(self, "_colors");
  if (index >= zxv_length(colors)) {
    char text[80];
    snprintf(text, sizeof text, "index can't be >= size: %d >= %d", index,
             (int)zxv_length(colors));
    frame_fail("IndexOutOfBoundsException", text);
  }
  return u_at(colors, index);
}

static zx_value frame_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), builder = u_get(self, "_builder"),
           first = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case FRAME_TEXTURE:
    return zxv_method0(u_get(self, "_textures"), "first");
  case FRAME_TEXTURES:
    return u_get(self, "_textures");
  case FRAME_DISPOSE:
    frame_dispose(self);
    break;
  case FRAME_BIND:
    u_number(self, "_side", -1);
    frame_gl("glBindFramebuffer", zxv_list(zxv_number(FRAME), u_get(self, "_frame")));
    break;
  case FRAME_BEGIN:
    gdx_invoke(self, "bind", zxv_array());
    frame_gl("glViewport", zxv_list(zxv_number(0), zxv_number(0),
                                    u_get(builder, "width"), u_get(builder, "height")));
    break;
  case FRAME_END:
    if (!gdx_count(args)) {
      args = zxv_list(zxv_number(0), zxv_number(0),
                      frame_graphics("getBackBufferWidth", zxv_array()),
                      frame_graphics("getBackBufferHeight", zxv_array()));
    }
    frame_unbind(zxv_null(), zxv_null());
    frame_gl("glViewport", args);
    break;
  case FRAME_TRANSFER:
    frame_transfer(self, first,
                   gdx_count(args) > 1 ? u_int(args, 1)
                                       : frame_shared_bits(self, first));
    break;
  case FRAME_HANDLE:
    return u_get(self, "_frame");
  case FRAME_DEPTH:
    return u_get(self, "_depth");
  case FRAME_COLOR:
    return frame_color(self, u_int(args, 0));
  case FRAME_STENCIL:
    return u_get(self, "_stencil");
  case FRAME_HEIGHT:
    return u_get(builder, "height");
  case FRAME_WIDTH:
    return u_get(builder, "width");
  case FRAME_NEXT:
    return frame_next(self);
  case FRAME_SIDE:
    return frame_side(self);
  }
  return zxv_undefined();
}

static const char *frame_names[] = {FRAMES "FrameBuffer", FRAMES "FloatFrameBuffer",
                                    FRAMES "FrameBufferCubemap"};

static zx_value frame_new(int kind, zx_value builder) {
  zx_value zero = zxv_number(0), none = zxv_null();
  zx_value self = zxv_record("_kind", zxv_number(kind), "_builder", builder, "_frame",
                             zero, "_depth", zero, "_stencil", zero, "_packed", zero);
  u_set(self, "_textures", zxv_call0(zxv_import("./collections.c", "Array")));
  u_set(self, "_colors", zxv_array());
  u_set(self, "_draws", none);
  u_set(self, "_transfer", none);
  u_set(self, "_hasPacked", zxv_boolean(0));
  /* A cube starts at its first side, also before the first bind. */
  u_number(self, "_side", 0);

  zx_value methods;
  if (gdx_class(self, "frame", kind, &methods)) {
    static const char *const names[] = {"getColorBufferTexture",
                                        "getTextureAttachments",
                                        "dispose",
                                        "bind",
                                        "begin",
                                        "end",
                                        "transfer",
                                        "getFramebufferHandle",
                                        "getDepthBufferHandle",
                                        "getColorBufferHandle",
                                        "getStencilBufferHandle",
                                        "getHeight",
                                        "getWidth",
                                        "nextSide",
                                        "getSide"};
    for (int i = 0; i < u_count(names) - (kind == FRAME_CUBE ? 0 : 2); i++) {
      gdx_share(methods, names[i], frame_call, i, 0);
    }
    gdx_implement(methods, FRAME_NAME);
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    if (kind == FRAME_FLOAT) {
      gdx_implement(methods, frame_names[FRAME_PLAIN]);
    }
    gdx_identify(methods, frame_names[kind]);
  }

  frame_start(self);
  if (kind == FRAME_FLOAT) {
    frame_check_float();
  }
  return self;
}

static zx_value frame_make(zx_value context, zx_value args) {
  int kind = zxv_as_number(context), floats = kind == FRAME_FLOAT;
  if (floats) {
    frame_check_float();
  }
  zx_value builder =
      builder_new(context, zxv_list(u_at(args, !floats), u_at(args, !floats + 1)));
  if (floats) {
    gdx_invoke(builder, "addFloatAttachment",
               zxv_list(zxv_number(34836), zxv_number(6408), zxv_number(5126),
                        zxv_boolean(0)));
  } else {
    zxv_method1(builder, "addBasicColorTextureAttachment", u_at(args, 0));
  }
  if (zxv_truth(u_at(args, floats ? 2 : 3))) {
    zxv_method0(builder, "addBasicDepthRenderBuffer");
  }
  if (!floats && zxv_truth(u_at(args, 4))) {
    zxv_method0(builder, "addBasicStencilRenderBuffer");
  }
  return frame_new(kind, builder);
}

enum { FRAMES_INVALIDATE, FRAMES_CLEAR, FRAMES_STATUS };

static zx_value frames_call(zx_value op, zx_value args) {
  zx_value app = u_at(args, 0);
  switch ((int)zxv_as_number(op)) {
  case FRAMES_INVALIDATE: {
    zx_value list = frame_group(app, 0);
    if (u_is_null(u_get(services, "gl20")) || u_is_null(list)) {
      break;
    }
    /* A build adds the buffer to the list of the current app, so a fixed count ends. */
    for (int i = 0, n = zxv_length(list); i < n; i++) {
      frame_start(u_at(list, i));
    }
    break;
  }
  case FRAMES_CLEAR:
    for (int i = 0; i < zxv_length(frame_groups); i++) {
      if (zxv_equal(u_at(u_at(frame_groups, i), 0), app)) {
        zxv_splice(frame_groups, i, 1, zxv_undefined());
        break;
      }
    }
    break;
  case FRAMES_STATUS: {
    zx_value text = zxv_string("Managed buffers/app: { ");
    for (int i = 0; i < zxv_length(frame_groups); i++) {
      zx_value count = zxv_number(zxv_length(u_at(u_at(frame_groups, i), 1)));
      text = zxv_concat(zxv_concat(text, zxv_to_string(count)), zxv_string(" "));
    }
    text = zxv_concat(text, zxv_string("}"));
    if (gdx_count(args)) {
      gdx_invoke(app, "append", zxv_list(text));
      return app;
    }
    return text;
  }
  }
  return zxv_undefined();
}

static zx_value frame_class(int kind) {
  zx_value type = zxv_bind(frame_make, zxv_number(kind));
  static const char *const names[] = {"invalidateAllFrameBuffers",
                                      "clearAllFrameBuffers", "getManagedStatus"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(type, names[i], zxv_bind(frames_call, zxv_number(i)));
  }
  u_set(type, "unbind", zxv_bind(frame_unbind, zxv_null()));
  return type;
}
#endif
