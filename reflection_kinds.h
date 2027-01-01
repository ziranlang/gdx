#ifndef GDX_REFLECTION_KINDS_H
#define GDX_REFLECTION_KINDS_H

/* The public interfaces and abstract classes of libGDX 1.14.2, in com.badlogic.gdx. A
 * class on ZX is a constructor, which does not tell. */
static const char *const reflect_interface_names[] = {
    "Application",
    "ApplicationListener",
    "ApplicationLogger",
    "assets.AssetErrorListener",
    "assets.AssetLoaderParameters.LoadedCallback",
    "assets.loaders.FileHandleResolver",
    "Audio",
    "audio.AudioDevice",
    "audio.AudioRecorder",
    "audio.Music",
    "audio.Music.OnCompletionListener",
    "audio.Sound",
    "Files",
    "Graphics",
    "graphics.CubemapData",
    "graphics.Cursor",
    "graphics.g2d.Batch",
    "graphics.g2d.PixmapPacker.PackStrategy",
    "graphics.g2d.PolygonBatch",
    "graphics.g3d.decals.GroupPlug",
    "graphics.g3d.decals.GroupStrategy",
    "graphics.g3d.environment.ShadowMap",
    "graphics.g3d.ModelCache.MeshPool",
    "graphics.g3d.particles.batches.ParticleBatch",
    "graphics.g3d.particles.ParallelArray.ChannelInitializer",
    "graphics.g3d.particles.ResourceData.Configurable",
    "graphics.g3d.RenderableProvider",
    "graphics.g3d.Shader",
    "graphics.g3d.shaders.BaseShader.Setter",
    "graphics.g3d.shaders.BaseShader.Validator",
    "graphics.g3d.utils.AnimationController.AnimationListener",
    "graphics.g3d.utils.MeshPartBuilder",
    "graphics.g3d.utils.RenderableSorter",
    "graphics.g3d.utils.ShaderProvider",
    "graphics.g3d.utils.TextureBinder",
    "graphics.g3d.utils.TextureProvider",
    "graphics.GL20",
    "graphics.GL30",
    "graphics.GL31",
    "graphics.GL32",
    "graphics.GL32.DebugProc",
    "graphics.glutils.ImmediateModeRenderer",
    "graphics.glutils.IndexData",
    "graphics.glutils.InstanceData",
    "graphics.glutils.VertexData",
    "graphics.Pixmap.DownloadPixmapResponseListener",
    "graphics.profiling.GLErrorListener",
    "graphics.Texture3DData",
    "graphics.TextureArrayData",
    "graphics.TextureData",
    "Input",
    "Input.InputStringValidator",
    "Input.KeyboardHeightObserver",
    "Input.TextInputListener",
    "input.GestureDetector.GestureListener",
    "input.NativeInputConfiguration.NativeInputCloseCallback",
    "InputProcessor",
    "input.RemoteInput.RemoteInputListener",
    "input.TextInputWrapper",
    "LifecycleListener",
    "maps.ImageResolver",
    "maps.MapRenderer",
    "maps.tiled.AtlasTmjMapLoader.AtlasResolver",
    "maps.tiled.AtlasTmxMapLoader.AtlasResolver",
    "maps.tiled.TiledMapRenderer",
    "maps.tiled.TiledMapTile",
    "math.Octree.Collider",
    "math.Path",
    "math.Shape2D",
    "math.Vector",
    "Net",
    "Net.HttpMethods",
    "Net.HttpResponse",
    "Net.HttpResponseListener",
    "net.HttpRequestHeader",
    "net.HttpResponseHeader",
    "net.ServerSocket",
    "net.Socket",
    "Preferences",
    "scenes.scene2d.actions.FinishableAction",
    "scenes.scene2d.EventListener",
    "scenes.scene2d.ui.Styleable",
    "scenes.scene2d.ui.TextField.OnscreenKeyboard",
    "scenes.scene2d.ui.TextField.TextFieldFilter",
    "scenes.scene2d.ui.TextField.TextFieldListener",
    "scenes.scene2d.utils.Cullable",
    "scenes.scene2d.utils.Disableable",
    "scenes.scene2d.utils.Drawable",
    "scenes.scene2d.utils.Layout",
    "scenes.scene2d.utils.TransformDrawable",
    "Screen",
    "utils.ArraySupplier",
    "utils.async.AsyncTask",
    "utils.BaseJsonReader",
    "utils.Clipboard",
    "utils.compression.ICodeProgress",
    "utils.DefaultPool.PoolSupplier",
    "utils.Disposable",
    "utils.Json.Serializable",
    "utils.Json.Serializer",
    "utils.JsonMatcher.Processor",
    "utils.Pool.Poolable",
    "utils.Predicate"};

static const char *const reflect_abstract_names[] = {
    "assets.loaders.AssetLoader",
    "assets.loaders.AsynchronousAssetLoader",
    "assets.loaders.ModelLoader",
    "assets.loaders.SynchronousAssetLoader",
    "files.FileHandleStream",
    "graphics.g3d.Attribute",
    "graphics.g3d.particles.batches.BufferedParticleBatch",
    "graphics.g3d.particles.ParallelArray.Channel",
    "graphics.g3d.particles.renderers.ParticleControllerRenderer",
    "graphics.GLTexture",
    "graphics.glutils.GLFrameBuffer",
    "graphics.glutils.GLFrameBuffer.GLFrameBufferBuilder",
    "graphics.profiling.GLInterceptor",
    "maps.tiled.BaseTiledMapLoader",
    "maps.tiled.BaseTmjMapLoader",
    "maps.tiled.BaseTmxMapLoader",
    "maps.tiled.renderers.BatchTiledMapRenderer",
    "scenes.scene2d.actions.EventAction",
    "scenes.scene2d.utils.DragAndDrop.Source",
    "scenes.scene2d.utils.DragAndDrop.Target"};

/* These have a public constructor without parameters. */
static const char *const reflect_abstract_makers[] = {
    "AbstractGraphics",
    "AbstractInput",
    "ApplicationAdapter",
    "Game",
    "graphics.Camera",
    "graphics.g3d.decals.PluggableGroupStrategy",
    "graphics.g3d.environment.BaseLight",
    "graphics.g3d.particles.emitters.Emitter",
    "graphics.g3d.particles.influencers.ColorInfluencer",
    "graphics.g3d.particles.influencers.DynamicsModifier",
    "graphics.g3d.particles.influencers.DynamicsModifier.Angular",
    "graphics.g3d.particles.influencers.DynamicsModifier.Strength",
    "graphics.g3d.particles.influencers.Influencer",
    "graphics.g3d.particles.influencers.ModelInfluencer",
    "graphics.g3d.particles.influencers.ParticleControllerInfluencer",
    "graphics.g3d.particles.influencers.RegionInfluencer",
    "graphics.g3d.particles.influencers.SimpleInfluencer",
    "graphics.g3d.particles.ParticleControllerComponent",
    "graphics.g3d.particles.ParticleSorter",
    "graphics.g3d.particles.renderers.ParticleControllerRenderData",
    "graphics.g3d.particles.values.MeshSpawnShapeValue",
    "graphics.g3d.particles.values.PrimitiveSpawnShapeValue",
    "graphics.g3d.particles.values.SpawnShapeValue",
    "graphics.g3d.shaders.BaseShader",
    "graphics.g3d.shaders.BaseShader.GlobalSetter",
    "graphics.g3d.shaders.BaseShader.LocalSetter",
    "graphics.g3d.utils.BaseShaderProvider",
    "math.Interpolation",
    "scenes.scene2d.Action",
    "scenes.scene2d.actions.DelegateAction",
    "scenes.scene2d.actions.RelativeTemporalAction",
    "scenes.scene2d.actions.TemporalAction",
    "scenes.scene2d.ui.Tree.Node",
    "scenes.scene2d.ui.Value",
    "scenes.scene2d.utils.ChangeListener",
    "scenes.scene2d.utils.FocusListener",
    "utils.FlushablePool",
    "utils.Json.ReadOnlySerializer",
    "utils.Pool",
    "utils.Scaling",
    "utils.Timer.Task",
    "utils.viewport.Viewport"};

#define REFLECT_ROOT "com.badlogic.gdx."
#define REFLECT_ANNOTATION REFLECT_ROOT "utils.Null"

static int reflect_listed(zx_value name, const char *const *names, int count) {
  int skip = (int)strlen(REFLECT_ROOT), size = zxv_length(name);
  if (size <= skip) {
    return 0;
  }
  zx_value own = zxv_units(name, skip, size - skip);
  for (int i = 0; i < count; i++) {
    if (u_is(own, names[i])) {
      return 1;
    }
  }
  return 0;
}

/* The classes outside libGDX that have a literal or a name in a program. */
static const char *const reflect_plain_names[] = {"boolean",
                                                  "byte",
                                                  "char",
                                                  "short",
                                                  "int",
                                                  "long",
                                                  "float",
                                                  "double",
                                                  "java.lang.Object",
                                                  "java.lang.String",
                                                  "java.lang.Boolean",
                                                  "java.lang.Byte",
                                                  "java.lang.Short",
                                                  "java.lang.Character",
                                                  "java.lang.Integer",
                                                  "java.lang.Long",
                                                  "java.lang.Float",
                                                  "java.lang.Double",
                                                  "java.lang.Deprecated",
                                                  "java.lang.annotation.Documented",
                                                  "java.lang.annotation.Target"};

enum { REFLECT_PRIMITIVES = 8 };

static int reflect_plain(zx_value name) {
  for (int i = 0; i < u_count(reflect_plain_names); i++) {
    if (u_is(name, reflect_plain_names[i])) {
      return i;
    }
  }
  return -1;
}

static int reflect_is_array(zx_value name) {
  return zxv_char_code(name, 0) == '[';
}

/* The name of an array's elements, from "[I" or "[Ljava.lang.String;". */
static zx_value reflect_element(zx_value name) {
  int size = zxv_length(name);
  if (zxv_char_code(name, 1) == '[') {
    return zxv_units(name, 1, size - 1);
  }
  if (zxv_char_code(name, 1) == 'L') {
    return zxv_units(name, 2, size - 3);
  }
  const char *codes = "ZBCSIJFD";
  for (int i = 0; i < REFLECT_PRIMITIVES && size == 2; i++) {
    if (codes[i] == zxv_char_code(name, 1)) {
      return zxv_string(reflect_plain_names[i]);
    }
  }
  return zxv_null();
}

/* The name that Java prints, with a dollar sign before a nested class. */
static zx_value reflect_binary(zx_value name) {
  zx_value out = zxv_string("");
  int start = 0, size = zxv_length(name), nested = 0;
  for (int i = 0; i <= size; i++) {
    if (i < size && zxv_char_code(name, i) != '.') {
      continue;
    }
    if (start) {
      out = zxv_concat(out, zxv_string(nested ? "$" : "."));
    }
    int first = zxv_char_code(name, start);
    nested = nested || (first >= 'A' && first <= 'Z');
    out = zxv_concat(out, zxv_units(name, start, i - start));
    start = i + 1;
  }
  return out;
}

static zx_value reflect_same(zx_value value, zx_value args) {
  return value;
}

/* What is known about the class NAME, or undefined. A class of libGDX is known once its
 * module is imported. */
static zx_value reflect_named(zx_value name) {
  zx_value dotted = zxv_method2(name, "replaceAll", zxv_string("$"), zxv_string("."));
  zx_value info = zxv_get(gdx_class_table(), dotted), simple = name;
  if (!u_is_undefined(info)) {
    return info;
  }
  if (!zxv_length(name)) {
    return zxv_undefined();
  }
  if (reflect_is_array(name)) {
    zx_value element = reflect_element(name),
             part = u_is_null(element) ? zxv_undefined() : reflect_named(element);
    if (u_is_undefined(part)) {
      return zxv_undefined();
    }
    simple = zxv_concat(gdx_info_simple(part), zxv_string("[]"));
  } else if (reflect_plain(name) < 0) {
    return zxv_undefined();
  } else if (reflect_plain(name) >= REFLECT_PRIMITIVES) {
    simple = zxv_method0(zxv_method1(name, "split", zxv_string(".")), "pop");
  }
  zx_value token = zxv_record("getName", zxv_bind(reflect_same, name));
  info = zxv_record("class", token, "name", name, "simple", simple, "flags",
                    zxv_number(0), "marker", gdx_marker(name), "parent", zxv_null());
  u_set(token, "__gdxClass", info);
  zxv_set(gdx_class_table(), name, info);
  return info;
}
#endif
