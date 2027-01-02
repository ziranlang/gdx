#ifndef GDX_EFFECT_FILES_H
#define GDX_EFFECT_FILES_H
#include "text_lines.h"
#include "texture_load.h"

/* Reading a particle effect and its images from files. */
enum { LINES_READ, LINES_MARK, LINES_RESET };

static zx_value lines_method(zx_value binding, zx_value args) {
  zx_value reader = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == LINES_READ) {
    return text_next(reader);
  }
  u_set(reader, op == LINES_MARK ? "marked" : "at",
        u_get(reader, op == LINES_MARK ? "at" : "marked"));
  return zxv_undefined();
}

static zx_value effect_reader(zx_value file) {
  zx_value reader = text_reader(file);

  u_number(reader, "marked", 0);
  zx_value methods;
  if (gdx_class(reader, "effect_reader", 0, &methods)) {
    static const char *const names[] = {"readLine", "mark", "reset"};
    for (int i = 0; i < 3; i++) {
      gdx_share(methods, names[i], lines_method, i, 0);
    }
  }

  return reader;
}

static zx_value effect_emit(zx_value context, zx_value none) {
  return zxv_call1(u_at(context, 0), u_at(context, 1));
}

static void effect_read(zx_value self, zx_value emitters, zx_value file) {
  if (u_is_null(file)) {
    record_null();
  }
  zx_value reader = effect_reader(file);
  zxv_method0(emitters, "clear");
  do {
    zx_value made =
        zxv_protect(zxv_bind(effect_emit, zxv_list(u_get(self, "_type"), reader)));
    zx_value error = u_at(made, 1);
    if (!zxv_truth(u_at(made, 0))) {
      if (u_is_object(error) && u_is(u_get(error, "name"), "IOException")) {
        zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message",
                             zxv_concat(zxv_string("Error loading effect: "),
                                        zxv_method0(file, "toString")),
                             "cause", error));
      }
      zxv_throw(error);
    }
    zxv_method1(emitters, "add", error);
  } while (!u_is_null(text_next(reader)));
}

/* Emitters that name the same file share one sprite. */
static void effect_folder(zx_value self, zx_value emitters, zx_value folder) {
  zx_value loaded = zxv_call0(zxv_import("./collections.c", "ObjectMap"));
  u_set(self, "_owns", zxv_boolean(1));
  for (int i = 0; i < u_num(emitters, "size"); i++) {
    zx_value emitter = effect_emitter(emitters, i),
             paths = zxv_method0(emitter, "getImagePaths"), sprites;
    if (!u_num(paths, "size")) {
      continue;
    }
    sprites = zxv_call0(zxv_import("./collections.c", "Array"));
    for (int j = 0; j < u_num(paths, "size"); j++) {
      zx_value name = effect_name(effect_emitter(paths, j)),
               sprite = zxv_method1(loaded, "get", name);
      if (u_is_null(sprite)) {
        zx_value texture = load_texture(gdx_invoke(folder, "child", zxv_list(name)));
        sprite = zxv_call1(zxv_import("./contracts.c", "Sprite"), texture);
        zxv_method2(loaded, "put", name, sprite);
      }
      zxv_method1(sprites, "add", sprite);
    }
    zxv_method1(emitter, "setSprites", sprites);
  }
}

static void effect_dispose(zx_value self, zx_value emitters) {
  for (int i = 0; zxv_truth(u_get(self, "_owns")) && i < u_num(emitters, "size"); i++) {
    zx_value sprites = zxv_method0(effect_emitter(emitters, i), "getSprites");
    for (int j = 0; j < u_num(sprites, "size"); j++) {
      zxv_method0(zxv_method0(effect_emitter(sprites, j), "getTexture"), "dispose");
    }
  }
}
#endif
