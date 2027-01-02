#ifndef GDX_MODEL_BATCH_H
#define GDX_MODEL_BATCH_H

/* Shader providers keep the shaders that they made and reuse the first one that
 * can draw a renderable. */
enum { PROVIDER_BASE, PROVIDER_DEFAULT, PROVIDER_DEPTH };

static zx_value provider_shader(zx_value self, zx_value renderable) {
  zx_value wanted = u_get(draw_need(renderable), "shader"),
           list = u_get(self, "shaders"), asked = zxv_list(renderable);
  if (!u_is_null(wanted) && zxv_truth(gdx_invoke(wanted, "canRender", asked))) {
    return wanted;
  }
  zx_value made = u_get(list, "items");
  for (int i = 0; i < u_num(list, "size"); i++) {
    zx_value shader = u_at(made, i);
    if (zxv_truth(gdx_invoke(shader, "canRender", asked))) {
      return shader;
    }
  }
  zx_value shader = gdx_invoke(self, "createShader", asked);
  if (!zxv_truth(gdx_invoke(shader, "canRender", asked))) {
    draw_fail("unable to provide a shader for this renderable");
  }
  gdx_invoke(shader, "init", zxv_array());
  zxv_method1(list, "add", shader);
  return shader;
}

static zx_value provider_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), list = u_get(self, "shaders");
  int op = u_int(binding, 1);
  if (op == 0) {
    return provider_shader(self, u_at(args, 0));
  }
  if (op == 2) {
    return default_new(zxv_list(u_get(self, "_shared"), u_get(self, "_kind")),
                       zxv_list(u_at(args, 0), u_get(self, "config")));
  }
  for (int i = 0; i < u_num(list, "size"); i++) {
    gdx_invoke(u_at(u_get(list, "items"), i), "dispose", zxv_array());
  }
  zxv_method0(list, "clear");
  return zxv_undefined();
}

/* The sources are texts or files. A config comes alone and may be null. */
static zx_value provider_new(zx_value binding, zx_value args) {
  zx_value shared = u_at(binding, 0), config = u_at(args, 0),
           self =
               zxv_record("shaders", zxv_call0(zxv_import("./collections.c", "Array")));
  int kind = u_int(binding, 1), count = gdx_count(args);
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share(methods, "getShader", provider_method, 0, 0);
    gdx_share(methods, "dispose", provider_method, 1, 0);
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_implement(methods, G3D_UTILS "ShaderProvider");
    gdx_identify(methods, G3D_UTILS "BaseShaderProvider");
    gdx_share(methods, "createShader", provider_method, 2, 0);
  }
  zxv_set_prototype(self, methods);

  if (kind == PROVIDER_BASE) {
    return self;
  }
  int type = kind == PROVIDER_DEPTH ? SHADER_DEPTH : SHADER_DEFAULT;
  if (count == 2) {
    zx_value sources = zxv_array();
    for (int i = 0; i < 2; i++) {
      zx_value source = u_at(args, i);
      u_push(sources, u_is_object(source) ? zxv_method0(source, "readString") : source);
    }
    config = shader_default_config(type, sources);
  } else if (!count || u_is_null(config)) {
    config = shader_default_config(type, zxv_array());
  }
  u_set(self, "config", config);
  u_set(self, "_shared", shared);
  u_number(self, "_kind", type);

  return gdx_identify(self, kind == PROVIDER_DEPTH ? G3D_UTILS "DepthShaderProvider"
                                                   : G3D_UTILS "DefaultShaderProvider");
}

/* Opaque parts come first and near to far, blended parts last and far to near. */
static zx_value sorter_place(zx_value renderable) {
  zx_value world = u_get(renderable, "worldTransform"),
           center = u_get(u_get(renderable, "meshPart"), "center"),
           out = zxv_call0(zxv_import("./vector3.c", "Vector3"));
  zxv_method1(out, "set", center);
  return zxv_method1(out, "mul", world);
}

static zx_value sorter_middle(zx_value renderable) {
  zx_value world = u_get(renderable, "worldTransform"),
           center = u_get(u_get(renderable, "meshPart"), "center");
  int zero = zxv_truth(zxv_method0(center, "isZero"));
  if (!zero && zxv_truth(zxv_method0(world, "hasRotationOrScaling"))) {
    return sorter_place(renderable);
  }
  zx_value out = zxv_call0(zxv_import("./vector3.c", "Vector3"));
  zxv_method1(world, "getTranslation", out);
  return zero ? out : zxv_method1(out, "add", center);
}

static int sorter_blended(zx_value renderable) {
  zx_value held =
      attribute_value(draw_need(u_get(renderable, "material")), blending_type());
  return !u_is_null(held) && zxv_truth(u_get(held, "blended"));
}

/* A Java cast from float to int keeps to the limits of an int. */
static double draw_int(float value) {
  return value != value            ? 0
         : value >= 2147483648.0f  ? 2147483647
         : value <= -2147483648.0f ? -2147483648.0
                                   : u_trunc(value);
}

static zx_value sorter_compare(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0), second = u_at(args, 1);
  int blended = sorter_blended(first);
  if (blended != sorter_blended(second)) {
    return zxv_number(blended ? 1 : -1);
  }
  zx_value eye = u_get(draw_need(u_get(self, "_camera")), "position");
  float near = zxv_as_number(zxv_method1(eye, "dst2", sorter_middle(first)));
  float far = zxv_as_number(zxv_method1(eye, "dst2", sorter_middle(second)));
  float apart = gdx_i32(draw_int(1000.0f * near) - draw_int(1000.0f * far));
  int result = apart < 0 ? -1 : apart > 0;
  return zxv_number(blended ? -result : result);
}

/* ModelCache joins parts, so its sorter puts equal layouts and materials together. */
static zx_value cache_compare(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0), second = u_at(args, 1);
  zx_value result = zxv_method1(draw_layout(first), "compareTo", draw_layout(second));
  if (zxv_as_number(result) != 0) {
    return result;
  }
  result =
      zxv_method1(u_get(first, "material"), "compareTo", u_get(second, "material"));
  if (zxv_as_number(result) != 0) {
    return result;
  }
  return zxv_number(u_num(u_get(first, "meshPart"), "primitiveType") -
                    u_num(u_get(second, "meshPart"), "primitiveType"));
}

static zx_value sorter_sort(zx_value self, zx_value args) {
  u_set(self, "_camera", u_at(args, 0));
  zxv_method1(draw_need(u_at(args, 1)), "sort", self);
  return zxv_undefined();
}

static zx_value sorter_new(zx_value cached, zx_value args) {
  int cache = zxv_truth(cached);
  zx_value self = zxv_record("_camera", zxv_null());
  zx_value methods;
  if (gdx_class(self, "sorter", cache, &methods)) {
    gdx_share_self(methods, "sort", sorter_sort);
    if (cache) {
      gdx_share_self(methods, "compare", cache_compare);
    } else {
      gdx_share_self(methods, "compare", sorter_compare);
    }
    gdx_implement(methods, G3D_UTILS "RenderableSorter");
    gdx_identify(methods,
                 cache ? G3D "ModelCache.Sorter" : G3D_UTILS "DefaultRenderableSorter");
  }

  return self;
}

/* A pool that clears what the last frame left in a renderable. */
static zx_value renderable_make(zx_value context, zx_value args) {
  return zxv_call0(zxv_import("./records.c", "Renderable"));
}

static zx_value renderable_obtain(zx_value pool, zx_value args) {
  zx_value item = zxv_method0(pool, "_obtain"), none = zxv_null();
  static const char *const keys[] = {"environment", "material", "shader", "userData"};
  for (int i = 0; i < u_count(keys); i++) {
    u_set(item, keys[i], none);
  }
  gdx_invoke(
      u_get(item, "meshPart"), "set",
      zxv_list(zxv_string(""), none, zxv_number(0), zxv_number(0), zxv_number(0)));
  return item;
}

static zx_value renderable_pool(int cleared) {
  zx_value pool = zxv_call0(zxv_import("./collections.c", "FlushablePool"));
  u_set(pool, "newObject", zxv_bind(renderable_make, zxv_null()));
  zx_value methods;
  if (gdx_class(pool, "renderable_pool", cleared, &methods)) {
    if (cleared) {
      gdx_share_again(methods, "_obtain", "obtain");
      gdx_share_self(methods, "obtain", renderable_obtain);
    }
  }

  return pool;
}

/* A Java Iterable has iterator(), and a ZX array works as well. */
static zx_value draw_list(zx_value source) {
  if (zxv_is_array(source)) {
    return source;
  }
  if (!u_is_object(source) || !u_is_function(u_get(source, "iterator"))) {
    return zxv_null();
  }
  zx_value items = zxv_array(), iterator = zxv_method0(source, "iterator");
  while (zxv_truth(gdx_invoke(iterator, "hasNext", zxv_array()))) {
    u_push(items, gdx_invoke(iterator, "next", zxv_array()));
  }
  return items;
}

enum {
  MODEL_BEGIN,
  MODEL_CAMERA,
  MODEL_GET_CAMERA,
  MODEL_OWNS,
  MODEL_CONTEXT,
  MODEL_PROVIDER,
  MODEL_SORTER,
  MODEL_FLUSH,
  MODEL_END,
  MODEL_RENDER,
  MODEL_DISPOSE
};

static void model_flush(zx_value self) {
  zx_value list = u_get(self, "_renderables"), camera = u_get(self, "_camera"),
           current = zxv_null(), context = u_get(self, "_context");
  gdx_invoke(u_get(self, "_sorter"), "sort", zxv_list(camera, list));
  for (int i = 0; i < u_num(list, "size"); i++) {
    zx_value item = draw_item(list, i), shader = u_get(item, "shader");
    if (!zxv_equal(current, shader)) {
      if (!u_is_null(current)) {
        gdx_invoke(current, "end", zxv_array());
      }
      current = shader;
      gdx_invoke(draw_need(current), "begin", zxv_list(camera, context));
    }
    gdx_invoke(draw_need(current), "render", zxv_list(item));
  }
  if (!u_is_null(current)) {
    gdx_invoke(current, "end", zxv_array());
  }
  zxv_method0(u_get(self, "_pool"), "flush");
  zxv_method0(list, "clear");
}

/* The arguments after the source are an environment, a shader or both. */
static void model_render(zx_value self, zx_value source, zx_value args) {
  zx_value list = u_get(self, "_renderables"), provider = u_get(self, "_provider"),
           many = draw_list(draw_need(source));
  if (!u_is_undefined(u_get(source, "worldTransform")) &&
      !u_is_undefined(u_get(source, "meshPart"))) {
    u_set(source, "shader", gdx_invoke(provider, "getShader", zxv_list(source)));
    zxv_method1(list, "add", source);
    return;
  }
  if (!u_is_null(many)) {
    for (int i = 0; i < zxv_length(many); i++) {
      model_render(self, u_at(many, i), args);
    }
    return;
  }
  int first = u_num(list, "size");
  gdx_invoke(source, "getRenderables", zxv_list(list, u_get(self, "_pool")));
  for (int i = first; i < u_num(list, "size"); i++) {
    zx_value item = draw_item(list, i);
    for (int k = 1; k < gdx_count(args); k++) {
      zx_value extra = u_at(args, k);
      int shader = u_is_object(extra) && u_is_function(u_get(extra, "canRender"));
      if (!u_is_null(extra)) {
        u_set(item, shader ? "shader" : "environment", extra);
      } else if (gdx_count(args) == 3) {
        u_set(item, k == 2 ? "shader" : "environment", extra);
      }
    }
    u_set(item, "shader", gdx_invoke(provider, "getShader", zxv_list(item)));
  }
}

static zx_value model_batch_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           context = u_get(self, "_context");
  int own = zxv_truth(u_get(self, "_own")), op = u_int(binding, 1);
  switch (op) {
  case MODEL_BEGIN:
    if (!u_is_null(u_get(self, "_camera"))) {
      draw_fail("Call end() first.");
    }
    u_set(self, "_camera", first);
    if (own) {
      gdx_invoke(context, "begin", zxv_array());
    }
    break;
  case MODEL_CAMERA:
    if (u_is_null(u_get(self, "_camera"))) {
      draw_fail("Call begin() first.");
    }
    if (u_num(u_get(self, "_renderables"), "size") > 0) {
      model_flush(self);
    }
    u_set(self, "_camera", first);
    break;
  case MODEL_GET_CAMERA:
    return u_get(self, "_camera");
  case MODEL_OWNS:
    return u_get(self, "_own");
  case MODEL_CONTEXT:
    return context;
  case MODEL_PROVIDER:
    return u_get(self, "_provider");
  case MODEL_SORTER:
    return u_get(self, "_sorter");
  case MODEL_FLUSH:
    model_flush(self);
    break;
  case MODEL_END:
    model_flush(self);
    if (own) {
      gdx_invoke(context, "end", zxv_array());
    }
    u_set(self, "_camera", zxv_null());
    break;
  case MODEL_RENDER:
    model_render(self, first, args);
    break;
  case MODEL_DISPOSE:
    gdx_invoke(u_get(self, "_provider"), "dispose", zxv_array());
    break;
  }
  return zxv_undefined();
}

/* The overloads leave out any of the context, the provider and the sorter. */
static zx_value model_batch_new(zx_value shared, zx_value args) {
  zx_value context = zxv_null(), provider = context, sorter = context,
           first = u_at(args, 0);
  int files = u_is_object(first) && u_is_function(u_get(first, "readString"));
  zx_value made = zxv_list(shared, zxv_number(PROVIDER_DEFAULT));
  if (zxv_is_string(first) || files) {
    provider = provider_new(made, args);
  } else {
    for (int i = 0; i < gdx_count(args); i++) {
      zx_value item = u_at(args, i);
      if (!u_is_object(item)) {
        continue;
      }
      if (u_is_function(u_get(item, "getShader"))) {
        provider = item;
      } else if (u_is_function(u_get(item, "sort"))) {
        sorter = item;
      } else {
        context = item;
      }
    }
  }
  zx_value self =
      zxv_record("_camera", zxv_null(), "_own", zxv_boolean(u_is_null(context)),
                 "_renderables", draw_array(), "_pool", renderable_pool(1));
  u_set(self, "_sorter",
        u_is_null(sorter) ? sorter_new(zxv_boolean(0), zxv_array()) : sorter);
  if (u_is_null(context)) {
    zx_value binder =
        binder_new(zxv_null(), zxv_list(zxv_number(BINDER_RECENT), zxv_number(1)));
    context = context_new(zxv_null(), zxv_list(binder));
  }
  u_set(self, "_context", context);
  u_set(self, "_provider",
        u_is_null(provider) ? provider_new(made, zxv_array()) : provider);

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"begin",
                                        "setCamera",
                                        "getCamera",
                                        "ownsRenderContext",
                                        "getRenderContext",
                                        "getShaderProvider",
                                        "getRenderableSorter",
                                        "flush",
                                        "end",
                                        "render",
                                        "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], model_batch_method, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(methods, G3D "ModelBatch");
  }
  zxv_set_prototype(self, methods);

  return self;
}
#endif
