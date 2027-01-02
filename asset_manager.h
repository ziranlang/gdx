#ifndef GDX_ASSET_MANAGER_H
#define GDX_ASSET_MANAGER_H
#include "async_tasks.h"

/* AssetManager and AssetLoadingTask from libGDX 1.14.2 (Apache-2.0). */
#define ASSETS_NAME "com.badlogic.gdx.assets."
#define MANAGER_NAME ASSETS_NAME "AssetManager"
#define DESCRIPTOR_NAME ASSETS_NAME "AssetDescriptor"
#define PARAMETERS_NAME ASSETS_NAME "AssetLoaderParameters"
#define ASSET_LOADERS ASSETS_NAME "loaders."

static void asset_fail(const char *before, zx_value name, const char *after) {
  file_fail("GdxRuntimeException",
            zxv_concat(zxv_string(before), zxv_concat(name, zxv_string(after))),
            zxv_null());
}

/* What tells two classes apart: the name of a known class, or the class itself. */
static zx_value asset_kind(zx_value type) {
  if (file_absent(type)) {
    return zxv_null();
  }
  zx_value info = gdx_class_info(type);
  if (!u_is_undefined(info)) {
    return u_get(info, "name");
  }
  if (u_is_function(u_get(type, "getName"))) {
    return zxv_method0(type, "getName");
  }
  return u_is_function(type) && u_is(u_get(type, "name"), "String")
             ? zxv_string("java.lang.String")
             : type;
}

static zx_value asset_type_name(zx_value type, int simple) {
  zx_value kind = asset_kind(type);
  if (!zxv_is_string(kind)) {
    return zxv_to_string(u_get(type, "name"));
  }
  int at = zxv_length(kind);
  while (simple && at && zxv_char_code(kind, at - 1) != '.' &&
         zxv_char_code(kind, at - 1) != '$') {
    at--;
  }
  return simple ? zxv_units(kind, at, zxv_length(kind) - at) : kind;
}

/* The class of a loaded thing, as asset_kind tells it. */
static zx_value asset_class_of(zx_value asset) {
  if (file_absent(asset)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  if (zxv_is_string(asset)) {
    return zxv_string("java.lang.String");
  }
  zx_value name = u_get(asset, "__gdxConcreteClass");
  if (zxv_is_string(name)) {
    return name;
  }
  if (u_is_function(u_get(asset, "getClass"))) {
    return asset_kind(zxv_method0(asset, "getClass"));
  }
  return asset_kind(u_get(asset, "constructor"));
}

static zx_value asset_map(void) {
  return zxv_call0(zxv_import("./collections.c", "ObjectMap"));
}

static zx_value asset_list(void) {
  return zxv_call0(zxv_import("./collections.c", "Array"));
}

static zx_value descriptor_text(zx_value self, zx_value args) {
  return zxv_concat(
      zxv_to_string(u_get(self, "fileName")),
      zxv_concat(zxv_string(", "), asset_type_name(u_get(self, "type"), 0)));
}

static zx_value descriptor_new(zx_value context, zx_value args) {
  zx_value name = u_at(args, 0), params = u_at(args, 2),
           file = zxv_is_string(name) || file_absent(name) ? zxv_null() : name;
  zx_value self = zxv_record(
      "fileName", u_is_null(file) ? name : zxv_method0(file, "path"), "type",
      u_at(args, 1), "params", file_absent(params) ? zxv_null() : params, "file", file);
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "toString", descriptor_text);
    gdx_identify(methods, DESCRIPTOR_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* What a loader needs: a file of a class that this package has. */
static zx_value asset_describe(zx_value file, const char *type, zx_value params) {
  zx_value info = zxv_get(gdx_class_table(), zxv_string(type));
  return descriptor_new(zxv_null(), zxv_list(file, u_get(info, "class"), params));
}

enum {
  MANAGER_LOAD,
  MANAGER_GET,
  MANAGER_GET_ALL,
  MANAGER_CONTAINS,
  MANAGER_UNLOAD,
  MANAGER_CONTAINS_ASSET,
  MANAGER_FILE_NAME,
  MANAGER_IS_LOADED,
  MANAGER_GET_LOADER,
  MANAGER_SET_LOADER,
  MANAGER_UPDATE,
  MANAGER_FINISHED,
  MANAGER_FINISH,
  MANAGER_FINISH_ASSET,
  MANAGER_LOADED_COUNT,
  MANAGER_QUEUED_COUNT,
  MANAGER_PROGRESS,
  MANAGER_LISTENER,
  MANAGER_DISPOSE,
  MANAGER_CLEAR,
  MANAGER_LOGGER,
  MANAGER_SET_LOGGER,
  MANAGER_REFERENCES,
  MANAGER_SET_REFERENCES,
  MANAGER_DIAGNOSTICS,
  MANAGER_NAMES,
  MANAGER_DEPENDENCIES,
  MANAGER_TYPE,
  MANAGER_RESOLVER
};

static zx_value manager_type(zx_value self, zx_value name) {
  return zxv_method1(u_get(self, "_types"), "get", name);
}

static zx_value manager_group(zx_value self, zx_value type) {
  zx_value group = zxv_method1(u_get(self, "_assets"), "get", asset_kind(type));
  return u_is_undefined(group) ? zxv_null() : group;
}

static zx_value manager_held(zx_value self, zx_value name, zx_value type) {
  zx_value group = manager_group(self, type);
  return u_is_null(group) ? group : zxv_method1(group, "get", name);
}

static zx_value manager_required(zx_value self, zx_value name) {
  zx_value type = manager_type(self, name);
  if (u_is_null(type)) {
    asset_fail("Asset not loaded: ", name, "");
  }
  return manager_held(self, name, type);
}

static void manager_say(zx_value self, const char *level, const char *text,
                        zx_value subject) {
  gdx_invoke(u_get(self, "_log"), level,
             zxv_list(u_is_undefined(subject)
                          ? zxv_string(text)
                          : zxv_concat(zxv_string(text),
                                       zxv_is_string(subject)
                                           ? subject
                                           : descriptor_text(subject, zxv_array()))));
}

static int manager_loaded(zx_value self, zx_value name) {
  return !file_absent(name) &&
         zxv_truth(zxv_method1(u_get(self, "_types"), "containsKey", name));
}

static void manager_tell(zx_value self, zx_value asset) {
  zx_value params = u_get(asset, "params"),
           heard = u_is_null(params) ? params : u_get(params, "loadedCallback");
  if (!file_absent(heard)) {
    zx_value args = zxv_list(self, u_get(asset, "fileName"), u_get(asset, "type"));
    if (u_is_function(heard)) {
      zxv_invoke_values(heard, args);
    } else {
      gdx_invoke(heard, "finishedLoading", args);
    }
  }
}

static zx_value manager_loader(zx_value self, zx_value type, zx_value name) {
  zx_value loaders = zxv_method1(u_get(self, "_loaders"), "get", asset_kind(type)),
           result = zxv_null();
  if (file_absent(loaders)) {
    return result;
  }
  int longest = -1, any = file_absent(name);
  for (int i = 0; i < zxv_length(loaders); i++) {
    zx_value pair = u_at(loaders, i), key = u_at(pair, 0);
    if (any ? !zxv_length(key)
            : (int)zxv_length(key) > longest &&
                  zxv_truth(zxv_method1(name, "endsWith", key))) {
      longest = zxv_length(key);
      result = u_at(pair, 1);
    }
  }
  return result;
}

static void manager_set_loader(zx_value self, zx_value args) {
  int suffixed = gdx_count(args) > 2;
  zx_value type = u_at(args, 0), loader = u_at(args, suffixed ? 2 : 1),
           suffix = suffixed ? u_at(args, 1) : zxv_null();
  if (file_absent(type) || file_absent(loader)) {
    file_fail("IllegalArgumentException",
              zxv_string(file_absent(type) ? "type cannot be null."
                                           : "loader cannot be null."),
              zxv_null());
  }
  zx_value all = u_get(self, "_loaders"), kind = asset_kind(type),
           loaders = zxv_method1(all, "get", kind);
  if (u_is_undefined(loaders)) {
    loaders = zxv_array();
    zxv_method2(all, "set", kind, loaders);
  }
  zx_value own = asset_class_of(loader);
  manager_say(
      self, "debug", "Loader set: ",
      zxv_concat(asset_type_name(type, 1),
                 zxv_concat(zxv_string(" -> "),
                            zxv_is_string(own)
                                ? zxv_method0(
                                      zxv_method1(own, "split", zxv_string(".")), "pop")
                                : zxv_to_string(u_get(own, "name")))));
  suffix = file_absent(suffix) ? zxv_string("") : suffix;
  for (int i = 0; i < zxv_length(loaders); i++) {
    if (zxv_equal(u_at(u_at(loaders, i), 0), suffix)) {
      zxv_method2(loaders, "splice", zxv_number(i), zxv_number(1));
      break;
    }
  }
  u_push(loaders, zxv_list(suffix, loader));
}

static void manager_other_type(zx_value name, const char *place, zx_value wanted,
                               zx_value found) {
  zx_value types =
      zxv_concat(asset_type_name(wanted, 1),
                 zxv_concat(zxv_string(", found: "),
                            zxv_concat(asset_type_name(found, 1), zxv_string(")"))));
  zx_value text =
      zxv_concat(zxv_string(place),
                 zxv_concat(zxv_string(", but has different type (expected: "), types));
  asset_fail("Asset with name '", zxv_concat(name, zxv_concat(zxv_string("' "), text)),
             "");
}

static void manager_load(zx_value self, zx_value name, zx_value type, zx_value params) {
  if (u_is_null(manager_loader(self, type, name))) {
    asset_fail("No loader for type: ", asset_type_name(type, 1), "");
  }
  zx_value queue = u_get(self, "_queue"), tasks = u_get(self, "_tasks"),
           kind = asset_kind(type);
  if (!zxv_length(queue)) {
    u_number(self, "_loaded", 0);
    u_number(self, "_toLoad", 0);
    u_number(self, "_peak", 0);
  }
  for (int i = 0; i < zxv_length(queue); i++) {
    zx_value item = u_at(queue, i);
    if (zxv_equal(u_get(item, "fileName"), name) &&
        !zxv_equal(asset_kind(u_get(item, "type")), kind)) {
      manager_other_type(name, "already in preload queue", type, u_get(item, "type"));
    }
  }
  for (int i = 0; i < zxv_length(tasks); i++) {
    zx_value item = u_get(u_at(tasks, i), "asset");
    if (zxv_equal(u_get(item, "fileName"), name) &&
        !zxv_equal(asset_kind(u_get(item, "type")), kind)) {
      manager_other_type(name, "already in task list", type, u_get(item, "type"));
    }
  }
  zx_value other = manager_type(self, name);
  if (!u_is_null(other) && !zxv_equal(asset_kind(other), kind)) {
    manager_other_type(name, "already loaded", type, other);
  }
  u_number(self, "_toLoad", u_num(self, "_toLoad") + 1);
  zx_value asset = descriptor_new(zxv_null(), zxv_list(name, type, params));
  u_push(queue, asset);
  manager_say(self, "debug", "Queued: ", asset);
}

/* One more use of a loaded asset, and of all that it depends on. */
static void manager_retain(zx_value self, zx_value name, int own) {
  if (own) {
    zx_value held = manager_required(self, name);
    u_number(held, "refCount", u_num(held, "refCount") + 1);
  }
  zx_value needs = zxv_method1(u_get(self, "_needs"), "get", name);
  for (int i = 0; !u_is_null(needs) && i < u_num(needs, "size"); i++) {
    manager_retain(self, zxv_method1(needs, "get", zxv_number(i)), 1);
  }
}

static void manager_add_task(zx_value self, zx_value asset) {
  zx_value type = u_get(asset, "type"),
           loader = manager_loader(self, type, u_get(asset, "fileName"));
  if (u_is_null(loader)) {
    asset_fail("No loader for type: ", asset_type_name(type, 1), "");
  }
  u_push(u_get(self, "_tasks"),
         zxv_record("asset", asset, "loader", loader, "start", zxv_number(zxv_now()),
                    "ready", zxv_boolean(0), "needs", zxv_null(), "asked", zxv_null(),
                    "read", zxv_null(), "done", zxv_boolean(0), "cancel",
                    zxv_boolean(0), "result", zxv_null()));
  u_number(self, "_peak", u_num(self, "_peak") + 1);
}

static void manager_inject(zx_value self, zx_value parent, zx_value needs) {
  zx_value seen = zxv_new_set(zxv_undefined()), all = u_get(self, "_needs");
  for (int i = 0; i < u_num(needs, "size"); i++) {
    zx_value asset = zxv_method1(needs, "get", zxv_number(i)),
             name = u_get(asset, "fileName");
    if (zxv_truth(zxv_method1(seen, "has", name))) {
      continue;
    }
    zxv_method1(seen, "add", name);
    zx_value list = zxv_method1(all, "get", parent);
    if (u_is_null(list)) {
      list = asset_list();
      zxv_method2(all, "put", parent, list);
    }
    zxv_method1(list, "add", name);
    if (manager_loaded(self, name)) {
      manager_say(self, "debug", "Dependency already loaded: ", asset);
      manager_retain(self, name, 1);
    } else {
      manager_say(self, "info", "Loading dependency: ", asset);
      manager_add_task(self, asset);
    }
  }
}

static zx_value task_ask(zx_value self, zx_value task, const char *method) {
  zx_value asset = u_get(task, "asset"), loader = u_get(task, "loader"),
           name = u_get(asset, "fileName"), file = u_get(asset, "file");
  if (file_absent(file)) {
    file = gdx_invoke(loader, "resolve", zxv_list(name));
    u_set(asset, "file", file);
  }
  zx_value args = zxv_list(name, file, u_get(asset, "params"));
  if (strcmp(method, "getDependencies")) {
    args = zxv_list(self, name, file, u_get(asset, "params"));
  }
  zx_value result = gdx_invoke(loader, method, args);
  return u_is_undefined(result) ? zxv_null() : result;
}

/* Asks a loader what an asset needs, once per name and type. Says if there is any. */
static int task_needs(zx_value self, zx_value task) {
  zx_value needs = task_ask(self, task, "getDependencies");
  u_set(task, "needs", needs);
  if (u_is_null(needs)) {
    return 0;
  }
  for (int i = 0; i < u_num(needs, "size"); i++) {
    zx_value one = zxv_method1(needs, "get", zxv_number(i));
    for (int j = u_num(needs, "size") - 1; j > i; j--) {
      zx_value two = zxv_method1(needs, "get", zxv_number(j));
      if (zxv_equal(u_get(one, "fileName"), u_get(two, "fileName")) &&
          zxv_equal(asset_kind(u_get(one, "type")), asset_kind(u_get(two, "type")))) {
        zxv_method1(needs, "removeIndex", zxv_number(j));
      }
    }
  }
  manager_inject(self, u_get(u_get(task, "asset"), "fileName"), needs);
  return 1;
}

/* What a task leaves to the executor: its needs first, then reading its file. */
static zx_value task_call(zx_value state, zx_value args) {
  zx_value self = u_at(state, 0), task = u_at(state, 1);
  if (zxv_truth(u_get(task, "cancel"))) {
    return zxv_null();
  }
  if (zxv_truth(u_get(task, "ready")) || !task_needs(self, task)) {
    task_ask(self, task, "loadAsync");
    u_set(task, "done", zxv_boolean(1));
  }
  return zxv_null();
}

static void task_result(zx_value result, const char *text, zx_value task) {
  zx_value tried = zxv_protect(u_get(result, "get"));
  if (!zxv_truth(u_at(tried, 0))) {
    file_fail("GdxRuntimeException",
              zxv_concat(zxv_string(text), u_get(u_get(task, "asset"), "fileName")),
              u_at(tried, 1));
  }
}

static int task_update(zx_value self, zx_value task) {
  zx_value run = zxv_bind(task_call, zxv_list(self, task)),
           executor = u_get(self, "_executor"), result = zxv_null();
  if (zxv_truth(u_get(u_get(task, "loader"),
                      "[[java:" ASSET_LOADERS "SynchronousAssetLoader]]"))) {
    if (zxv_truth(u_get(task, "ready"))) {
      result = task_ask(self, task, "load");
    } else {
      u_set(task, "ready", zxv_boolean(1));
      if (!task_needs(self, task)) {
        result = task_ask(self, task, "load");
      }
    }
  } else if (!zxv_truth(u_get(task, "ready"))) {
    zx_value asked = u_get(task, "asked");
    if (u_is_null(asked)) {
      u_set(task, "asked", zxv_method1(executor, "submit", run));
    } else {
      task_result(asked, "Couldn't load dependencies of asset: ", task);
      u_set(task, "ready", zxv_boolean(1));
      if (zxv_truth(u_get(task, "done"))) {
        result = task_ask(self, task, "loadSync");
      }
    }
  } else if (u_is_null(u_get(task, "read")) && !zxv_truth(u_get(task, "done"))) {
    u_set(task, "read", zxv_method1(executor, "submit", run));
  } else {
    if (!zxv_truth(u_get(task, "done"))) {
      task_result(u_get(task, "read"), "Couldn't load asset: ", task);
    }
    result = task_ask(self, task, "loadSync");
  }
  u_set(task, "result", result);
  return !u_is_null(result);
}

static void manager_unload(zx_value self, zx_value name) {
  zx_value tasks = u_get(self, "_tasks"), queue = u_get(self, "_queue");
  if (zxv_length(tasks)) {
    zx_value task = u_at(tasks, 0), loader = u_get(task, "loader");
    if (zxv_equal(u_get(u_get(task, "asset"), "fileName"), name)) {
      manager_say(self, "info", "Unload (from tasks): ", name);
      u_set(task, "cancel", zxv_boolean(1));
      if (zxv_truth(
              u_get(loader, "[[java:" ASSET_LOADERS "AsynchronousAssetLoader]]"))) {
        task_ask(self, task, "unloadAsync");
      }
      return;
    }
  }
  zx_value type = manager_type(self, name);
  for (int i = 0; i < zxv_length(queue); i++) {
    zx_value asset = u_at(queue, i);
    if (zxv_equal(u_get(asset, "fileName"), name)) {
      u_number(self, "_toLoad", u_num(self, "_toLoad") - 1);
      zxv_method2(queue, "splice", zxv_number(i), zxv_number(1));
      manager_say(self, "info", "Unload (from queue): ", name);
      if (!u_is_null(type)) {
        manager_tell(self, asset);
      }
      return;
    }
  }
  zx_value held = manager_required(self, name);
  u_number(held, "refCount", u_num(held, "refCount") - 1);
  if (u_num(held, "refCount") <= 0) {
    zx_value asset = u_get(held, "object");
    manager_say(self, "info", "Unload (dispose): ", name);
    if (u_is_object(asset) && u_is_function(u_get(asset, "dispose"))) {
      gdx_invoke(asset, "dispose", zxv_array());
    }
    zxv_method1(u_get(self, "_types"), "remove", name);
    zxv_method1(manager_group(self, type), "remove", name);
  } else {
    manager_say(self, "info", "Unload (decrement): ", name);
  }
  zx_value all = u_get(self, "_needs"), needs = zxv_method1(all, "get", name);
  for (int i = 0; !u_is_null(needs) && i < u_num(needs, "size"); i++) {
    zx_value need = zxv_method1(needs, "get", zxv_number(i));
    if (manager_loaded(self, need)) {
      manager_unload(self, need);
    }
  }
  if (u_num(held, "refCount") <= 0) {
    zxv_method1(all, "remove", name);
  }
}

static void manager_next(zx_value self) {
  zx_value asset = zxv_method0(u_get(self, "_queue"), "shift"),
           name = u_get(asset, "fileName");
  if (manager_loaded(self, name)) {
    manager_say(self, "debug", "Already loaded: ", asset);
    manager_retain(self, name, 1);
    manager_tell(self, asset);
    u_number(self, "_loaded", u_num(self, "_loaded") + 1);
  } else {
    manager_say(self, "info", "Loading: ", asset);
    manager_add_task(self, asset);
  }
}

static void manager_add(zx_value self, zx_value asset, zx_value value) {
  zx_value name = u_get(asset, "fileName"), type = u_get(asset, "type"),
           group = manager_group(self, type);
  zxv_method2(u_get(self, "_types"), "put", name, type);
  if (u_is_null(group)) {
    group = asset_map();
    zxv_method2(u_get(self, "_assets"), "set", asset_kind(type), group);
    u_push(u_get(self, "_groups"), group);
  }
  zxv_method2(group, "put", name,
              zxv_record("object", value, "refCount", zxv_number(1)));
}

/* A turn of the newest task. */
static int manager_step(zx_value self) {
  zx_value tasks = u_get(self, "_tasks"), task = u_at(tasks, zxv_length(tasks) - 1),
           asset = u_get(task, "asset");
  int complete = zxv_truth(u_get(task, "cancel"));
  if (!complete) {
    complete = task_update(self, task);
  }
  if (!complete) {
    return 0;
  }
  if (zxv_length(tasks) == 1) {
    u_number(self, "_loaded", u_num(self, "_loaded") + 1);
    u_number(self, "_peak", 0);
  }
  zxv_method0(tasks, "pop");
  if (!zxv_truth(u_get(task, "cancel"))) {
    manager_add(self, asset, u_get(task, "result"));
    manager_tell(self, asset);
    double spent = (zxv_now() - u_num(task, "start")) * 1000;
    manager_say(
        self, "debug", "Loaded: ",
        zxv_concat(zxv_to_string(zxv_number(spent)),
                   zxv_concat(zxv_string("ms "), descriptor_text(asset, zxv_array()))));
  }
  return 1;
}

static zx_value manager_turn(zx_value self, zx_value args) {
  zx_value queue = u_get(self, "_queue"), tasks = u_get(self, "_tasks");
  if (!zxv_length(tasks)) {
    while (zxv_length(queue) && !zxv_length(tasks)) {
      manager_next(self);
    }
    if (!zxv_length(tasks)) {
      return zxv_boolean(1);
    }
  }
  return zxv_boolean(manager_step(self) && !zxv_length(queue) && !zxv_length(tasks));
}

static void asset_wrap(zx_value error) {
  file_fail("GdxRuntimeException", asset_error_text(error), error);
}

static int manager_update(zx_value self) {
  zx_value tried = zxv_protect(zxv_bind(manager_turn, self));
  if (zxv_truth(u_at(tried, 0))) {
    return zxv_truth(u_at(tried, 1));
  }
  zx_value error = u_at(tried, 1), tasks = u_get(self, "_tasks"),
           heard = u_get(self, "_heard");
  gdx_invoke(u_get(self, "_log"), "error",
             zxv_list(zxv_string("Error loading asset."), error));
  if (!zxv_length(tasks)) {
    asset_wrap(error);
  }
  zx_value task = zxv_method0(tasks, "pop"), needs = u_get(task, "needs");
  if (zxv_truth(u_get(task, "ready")) && !u_is_null(needs)) {
    for (int i = 0; i < u_num(needs, "size"); i++) {
      manager_unload(self, u_get(zxv_method1(needs, "get", zxv_number(i)), "fileName"));
    }
  }
  zxv_method1(tasks, "splice", zxv_number(0));
  if (file_absent(heard)) {
    asset_wrap(error);
  }
  zx_value told = zxv_list(u_get(task, "asset"), error);
  if (u_is_function(heard)) {
    zxv_invoke_values(heard, told);
  } else {
    gdx_invoke(heard, "error", told);
  }
  return !zxv_length(u_get(self, "_queue"));
}

static zx_value manager_get(zx_value self, zx_value args) {
  zx_value name = u_at(args, 0), type = u_at(args, 1), required = u_at(args, 2);
  if (!zxv_is_string(name) && !file_absent(name)) {
    type = u_get(name, "type");
    name = u_get(name, "fileName");
  } else if (file_absent(type) || zxv_equal(type, zxv_boolean(zxv_truth(type)))) {
    required = type;
    type = manager_type(self, name);
  }
  zx_value held = u_is_null(type) ? type : manager_held(self, name, type);
  if (!u_is_null(held)) {
    return u_get(held, "object");
  }
  if (u_is_undefined(required) || zxv_truth(required)) {
    asset_fail("Asset not loaded: ", zxv_to_string(name), "");
  }
  return zxv_null();
}

static int manager_waits(zx_value asset, zx_value name, zx_value type) {
  return zxv_equal(u_get(asset, "fileName"), name) &&
         (u_is_undefined(type) ||
          zxv_equal(asset_kind(u_get(asset, "type")), asset_kind(type)));
}

static int manager_has(zx_value self, zx_value name, zx_value type) {
  if (!zxv_is_string(name) && !file_absent(name)) {
    return manager_loaded(self, u_get(name, "fileName"));
  }
  return u_is_undefined(type) ? manager_loaded(self, name)
                              : !u_is_null(manager_held(self, name, type));
}

static int manager_contains(zx_value self, zx_value name, zx_value type) {
  zx_value tasks = u_get(self, "_tasks"), queue = u_get(self, "_queue");
  if (zxv_length(tasks) && manager_waits(u_get(u_at(tasks, 0), "asset"), name, type)) {
    return 1;
  }
  for (int i = 0; i < zxv_length(queue); i++) {
    if (manager_waits(u_at(queue, i), name, type)) {
      return 1;
    }
  }
  return manager_has(self, name, type);
}

static int asset_same(zx_value held, zx_value asset) {
  zx_value object = u_get(held, "object"),
           equals = u_is_object(asset) ? u_get(asset, "equals") : zxv_undefined();
  return zxv_equal(object, asset) ||
         (u_is_function(equals) &&
          zxv_truth(zxv_call_receiver(equals, asset, zxv_list(object))));
}

/* The name under which an asset is held, in one group of assets or in all of them. */
static zx_value manager_find(zx_value group, zx_value asset) {
  zx_value names = zxv_method0(zxv_method0(group, "keys"), "toArray");
  for (int i = 0; i < u_num(names, "size"); i++) {
    zx_value name = zxv_method1(names, "get", zxv_number(i));
    if (asset_same(zxv_method1(group, "get", name), asset)) {
      return name;
    }
  }
  return zxv_null();
}

static zx_value manager_names(zx_value self) {
  return zxv_method0(zxv_method0(u_get(self, "_types"), "keys"), "toArray");
}

static void manager_finish(zx_value self) {
  manager_say(self, "debug", "Waiting for loading to complete...", zxv_undefined());
  while (!manager_update(self)) {
  }
  manager_say(self, "debug", "Loading complete.", zxv_undefined());
}

static void manager_clear(zx_value self) {
  zxv_method1(u_get(self, "_queue"), "splice", zxv_number(0));
  manager_finish(self);
  zx_value all = u_get(self, "_needs"), types = u_get(self, "_types");
  while (u_num(types, "size") > 0) {
    zx_value counts = zxv_new_set(zxv_undefined()), names = manager_names(self);
    for (int i = 0; i < u_num(names, "size"); i++) {
      zx_value needs =
          zxv_method1(all, "get", zxv_method1(names, "get", zxv_number(i)));
      for (int j = 0; !u_is_null(needs) && j < u_num(needs, "size"); j++) {
        zxv_method1(counts, "add", zxv_method1(needs, "get", zxv_number(j)));
      }
    }
    for (int i = 0; i < u_num(names, "size"); i++) {
      zx_value name = zxv_method1(names, "get", zxv_number(i));
      if (!zxv_truth(zxv_method1(counts, "has", name))) {
        manager_unload(self, name);
      }
    }
  }
  u_set(self, "_assets", zxv_new_map(zxv_undefined()));
  u_set(self, "_groups", zxv_array());
  zxv_method1(types, "clear", zxv_number(51));
  zxv_method1(all, "clear", zxv_number(51));
  u_number(self, "_loaded", 0);
  u_number(self, "_toLoad", 0);
  u_number(self, "_peak", 0);
}

static zx_value manager_report(zx_value self) {
  zx_value names = manager_names(self), out = zxv_string("");
  for (int i = 0; i < u_num(names, "size"); i++) {
    zx_value name = zxv_method1(names, "get", zxv_number(i)),
             needs = zxv_method1(u_get(self, "_needs"), "get", name),
             parts = zxv_list(
                 zxv_string(i ? "\n" : ""), name, zxv_string(", "),
                 asset_type_name(manager_type(self, name), 1), zxv_string(", refs: "),
                 zxv_to_string(u_get(manager_required(self, name), "refCount")));
    if (!u_is_null(needs)) {
      u_push(parts, zxv_string(", deps: ["));
      for (int j = 0; j < u_num(needs, "size"); j++) {
        u_push(parts, zxv_method1(needs, "get", zxv_number(j)));
        u_push(parts, zxv_string(","));
      }
      u_push(parts, zxv_string("]"));
    }
    for (int j = 0; j < zxv_length(parts); j++) {
      out = zxv_concat(out, u_at(parts, j));
    }
  }
  return out;
}

static zx_value manager_wait_for(zx_value self, zx_value name) {
  name = zxv_is_string(name) ? name : u_get(name, "fileName");
  manager_say(self, "debug", "Waiting for asset to be loaded: ", name);
  for (;;) {
    zx_value type = manager_type(self, name);
    if (!u_is_null(type)) {
      manager_say(self, "debug", "Asset loaded: ", name);
      return u_get(manager_held(self, name, type), "object");
    }
    if (manager_update(self) && !manager_loaded(self, name)) {
      asset_fail("Asset not loaded: ", name, "");
    }
  }
}

static float manager_progress(zx_value self) {
  float loaded = u_num(self, "_loaded"), wanted = u_num(self, "_toLoad"),
        peak = u_num(self, "_peak");
  if (wanted == 0) {
    return 1;
  }
  if (peak > 0) {
    loaded += (peak - (float)zxv_length(u_get(self, "_tasks"))) / peak;
  }
  return loaded / wanted < 1 ? loaded / wanted : 1;
}

static zx_value manager_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), second = u_at(args, 1);
  zx_value nothing = zxv_undefined();
  switch (u_int(binding, 1)) {
  case MANAGER_LOAD:
    if (zxv_is_string(first)) {
      manager_load(self, first, second, u_at(args, 2));
    } else {
      manager_load(self, u_get(first, "fileName"), u_get(first, "type"),
                   u_get(first, "params"));
    }
    return nothing;
  case MANAGER_GET:
    return manager_get(self, args);
  case MANAGER_GET_ALL: {
    zx_value group = manager_group(self, first);
    if (!u_is_null(group)) {
      zx_value held = zxv_method0(zxv_method0(group, "values"), "toArray");
      for (int i = 0; i < u_num(held, "size"); i++) {
        zxv_method1(second, "add",
                    u_get(zxv_method1(held, "get", zxv_number(i)), "object"));
      }
    }
    return second;
  }
  case MANAGER_CONTAINS:
    return zxv_boolean(manager_contains(self, first, second));
  case MANAGER_UNLOAD:
    manager_unload(self, first);
    return nothing;
  case MANAGER_CONTAINS_ASSET: {
    zx_value group = zxv_method1(u_get(self, "_assets"), "get", asset_class_of(first));
    return zxv_boolean(!file_absent(group) && !u_is_null(manager_find(group, first)));
  }
  case MANAGER_FILE_NAME: {
    zx_value groups = u_get(self, "_groups"), found = zxv_null();
    for (int i = 0; u_is_null(found) && i < zxv_length(groups); i++) {
      found = manager_find(u_at(groups, i), first);
    }
    return found;
  }
  case MANAGER_IS_LOADED:
    return zxv_boolean(manager_has(self, first, second));
  case MANAGER_GET_LOADER:
    return manager_loader(self, first, second);
  case MANAGER_SET_LOADER:
    manager_set_loader(self, args);
    return nothing;
  case MANAGER_UPDATE: {
    int done = manager_update(self);
    double end = zxv_now() + (zxv_is_number(first) ? zxv_as_number(first) / 1000 : 0);
    while (!u_is_undefined(first) && !done && zxv_now() <= end) {
      done = manager_update(self);
    }
    return zxv_boolean(done);
  }
  case MANAGER_FINISHED:
    return zxv_boolean(!zxv_length(u_get(self, "_queue")) &&
                       !zxv_length(u_get(self, "_tasks")));
  case MANAGER_FINISH:
    manager_finish(self);
    return nothing;
  case MANAGER_FINISH_ASSET:
    return manager_wait_for(self, first);
  case MANAGER_LOADED_COUNT:
    return u_get(u_get(self, "_types"), "size");
  case MANAGER_QUEUED_COUNT:
    return zxv_number(zxv_length(u_get(self, "_queue")) +
                      zxv_length(u_get(self, "_tasks")));
  case MANAGER_PROGRESS:
    return zxv_number(manager_progress(self));
  case MANAGER_LISTENER:
    u_set(self, "_heard", first);
    return nothing;
  case MANAGER_DISPOSE:
    manager_say(self, "debug", "Disposing.", nothing);
    zxv_method0(self, "clear");
    zxv_method0(u_get(self, "_executor"), "dispose");
    return nothing;
  case MANAGER_CLEAR:
    manager_clear(self);
    return nothing;
  case MANAGER_LOGGER:
    return u_get(self, "_log");
  case MANAGER_SET_LOGGER:
    u_set(self, "_log", first);
    return nothing;
  case MANAGER_REFERENCES:
    return u_get(manager_required(self, first), "refCount");
  case MANAGER_SET_REFERENCES:
    u_set(manager_required(self, first), "refCount", second);
    return nothing;
  case MANAGER_DIAGNOSTICS:
    return manager_report(self);
  case MANAGER_NAMES:
    return manager_names(self);
  case MANAGER_DEPENDENCIES:
    return zxv_method1(u_get(self, "_needs"), "get", first);
  case MANAGER_TYPE:
    return manager_type(self, first);
  }
  return u_get(self, "_resolver");
}
#endif
