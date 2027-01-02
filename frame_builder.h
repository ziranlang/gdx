#ifndef GDX_FRAME_BUILDER_H
#define GDX_FRAME_BUILDER_H

/* What a frame buffer consists of, from GLFrameBuffer in libGDX 1.14.2 (Apache-2.0). */
#define FRAMES "com.badlogic.gdx.graphics.glutils."
#define FRAME_NAME FRAMES "GLFrameBuffer"

typedef enum { FRAME_PLAIN, FRAME_FLOAT, FRAME_CUBE } FrameKind;

static zx_value frame_new(int kind, zx_value builder);

static zx_value frame_texture_spec(zx_value args, const char *flag) {
  static const char *const flags[] = {"isFloat", "isGpuOnly", "isDepth", "isStencil"};
  zx_value spec = zxv_record("internalFormat", u_at(args, 0), "format", u_at(args, 1),
                             "type", u_at(args, 2));
  for (int i = 0; i < u_count(flags); i++) {
    u_set(spec, flags[i], zxv_boolean(0));
  }
  if (flag) {
    u_set(spec, flag, zxv_boolean(1));
  }
  return spec;
}

enum {
  ADD_COLOR,
  ADD_BASIC_COLOR,
  ADD_FLOAT,
  ADD_DEPTH,
  ADD_STENCIL,
  ADD_DEPTH_BUFFER,
  ADD_COLOR_BUFFER,
  ADD_STENCIL_BUFFER,
  ADD_PACKED_BUFFER,
  ADD_BASIC_DEPTH,
  ADD_BASIC_STENCIL,
  ADD_BASIC_PACKED,
  BUILDER_BUILD
};

static const char *builder_methods[] = {"addColorTextureAttachment",
                                        "addBasicColorTextureAttachment",
                                        "addFloatAttachment",
                                        "addDepthTextureAttachment",
                                        "addStencilTextureAttachment",
                                        "addDepthRenderBuffer",
                                        "addColorRenderBuffer",
                                        "addStencilRenderBuffer",
                                        "addStencilDepthPackedRenderBuffer",
                                        "addBasicDepthRenderBuffer",
                                        "addBasicStencilRenderBuffer",
                                        "addBasicStencilDepthPackedRenderBuffer",
                                        "build"};

/* One render buffer of each of these kinds, with the flag that says it is there. */
static zx_value builder_buffer(zx_value self, int op, zx_value format) {
  int kind = (op - ADD_DEPTH_BUFFER) % 4;
  static const char *const specs[] = {"depthRenderBufferSpec", "",
                                      "stencilRenderBufferSpec",
                                      "packedStencilDepthRenderBufferSpec"};
  static const char *const flags[] = {"hasDepthRenderBuffer", "",
                                      "hasStencilRenderBuffer",
                                      "hasPackedStencilDepthRenderBuffer"};
  u_set(self, specs[kind], zxv_record("internalFormat", format));
  u_set(self, flags[kind], zxv_boolean(1));
  return self;
}

static zx_value builder_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), spec;
  zx_value textures = u_get(self, "textureAttachmentSpecs");
  int op = u_int(binding, 1);
  switch (op) {
  case ADD_BASIC_COLOR: {
    zx_value types = zxv_import("./contracts.c", "Format");
    first = zxv_method1(types, "toGlFormat", first);
    args = zxv_list(first, first, zxv_method1(types, "toGlType", u_at(args, 0)));
    spec = frame_texture_spec(args, NULL);
    break;
  }
  case ADD_COLOR:
    spec = frame_texture_spec(args, NULL);
    break;
  case ADD_FLOAT:
    spec = frame_texture_spec(args, "isFloat");
    u_set(spec, "isGpuOnly", u_at(args, 3));
    break;
  case ADD_DEPTH:
    spec =
        frame_texture_spec(zxv_list(first, zxv_number(6402), u_at(args, 1)), "isDepth");
    break;
  case ADD_STENCIL:
    spec = frame_texture_spec(zxv_list(first, zxv_number(36128), u_at(args, 1)),
                              "isStencil");
    break;
  case ADD_COLOR_BUFFER:
    textures = u_get(self, "colorRenderBufferSpecs");
    spec = zxv_record("internalFormat", first);
    break;
  case ADD_BASIC_DEPTH:
    return builder_buffer(self, ADD_DEPTH_BUFFER, zxv_number(33189));
  case ADD_BASIC_STENCIL:
    return builder_buffer(self, ADD_STENCIL_BUFFER, zxv_number(36168));
  case ADD_BASIC_PACKED:
    return builder_buffer(self, ADD_PACKED_BUFFER, zxv_number(35056));
  case BUILDER_BUILD:
    return frame_new(u_num(self, "_kind"), self);
  default:
    return builder_buffer(self, op, first);
  }
  zxv_method1(textures, "add", spec);
  return self;
}

static const char *builder_names[] = {FRAME_NAME ".FrameBufferBuilder",
                                      FRAME_NAME ".FloatFrameBufferBuilder",
                                      FRAME_NAME ".FrameBufferCubemapBuilder"};

static zx_value builder_new(zx_value kind, zx_value args) {
  zx_value samples = u_at(args, 2), list = zxv_import("./collections.c", "Array");
  zx_value self =
      zxv_record("_kind", kind, "width", u_at(args, 0), "height", u_at(args, 1),
                 "samples", u_is_undefined(samples) ? zxv_number(0) : samples);
  u_set(self, "textureAttachmentSpecs", zxv_call0(list));
  u_set(self, "colorRenderBufferSpecs", zxv_call0(list));
  static const char *const specs[] = {"stencilRenderBufferSpec",
                                      "depthRenderBufferSpec",
                                      "packedStencilDepthRenderBufferSpec"};
  static const char *const flags[] = {"hasStencilRenderBuffer", "hasDepthRenderBuffer",
                                      "hasPackedStencilDepthRenderBuffer"};
  for (int i = 0; i < u_count(specs); i++) {
    u_set(self, specs[i], zxv_null());
    u_set(self, flags[i], zxv_boolean(0));
  }
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    for (int i = 0; i < u_count(builder_methods); i++) {
      gdx_share(methods, builder_methods[i], builder_call, i, 0);
    }
    gdx_implement(methods, FRAME_NAME ".GLFrameBufferBuilder");
  }
  zxv_set_prototype(self, methods);

  return gdx_identify(self, builder_names[(int)zxv_as_number(kind)]);
}

static zx_value builder_class(int kind) {
  return gdx_register(zxv_bind(builder_new, zxv_number(kind)), builder_names[kind],
                      GDX_MEMBER | GDX_STATIC, FRAME_NAME ".GLFrameBufferBuilder");
}
#endif
