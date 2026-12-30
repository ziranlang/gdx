#ifndef GDX_FILE_PATHS_H
#define GDX_FILE_PATHS_H
#include "file_streams.h"

/* java.io.File on a POSIX system: a path without doubled or trailing slashes, and
 * questions that answer false or 0 where a system call fails. */
static zx_value file_path_clean(zx_value text) {
  int count = zxv_length(text), used = 0;
  unsigned short *units = file_units(count);
  for (int i = 0; i < count; i++) {
    int unit = zxv_char_code(text, i);
    if (unit != '/' || !used || units[used - 1] != '/') {
      units[used++] = unit;
    }
  }
  if (used > 1 && units[used - 1] == '/') {
    used--;
  }
  return file_take_units(units, used);
}

/* new File(parent, child), where an empty parent is the root directory. */
static zx_value file_path_join(zx_value parent, zx_value child) {
  if (file_absent(child)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  child = file_path_clean(child);
  int slash = zxv_length(child) && zxv_char_code(child, 0) == '/';
  if (!zxv_length(child) || u_is(child, "/")) {
    return zxv_length(parent) ? parent : zxv_string("/");
  }
  if (!zxv_length(parent) || u_is(parent, "/")) {
    return slash ? child : zxv_concat(zxv_string("/"), child);
  }
  return zxv_concat(slash ? parent : zxv_concat(parent, zxv_string("/")), child);
}

static int file_last(zx_value text, int unit) {
  int at = (int)zxv_length(text) - 1;
  while (at >= 0 && zxv_char_code(text, at) != unit) {
    at--;
  }
  return at;
}

static zx_value file_path_name(zx_value path) {
  int at = file_last(path, '/');
  return zxv_units(path, at + 1, zxv_length(path) - at - 1);
}

static zx_value file_path_parent(zx_value path) {
  int at = file_last(path, '/');
  if (at > 0) {
    return zxv_units(path, 0, at);
  }
  return at == 0 && zxv_length(path) > 1 ? zxv_string("/") : zxv_null();
}

static zx_value file_apply(zx_value request, zx_value args) {
  zx_value rest = zxv_method1(request, "slice", zxv_number(1));
  return zxv_call_receiver(u_at(request, 0), zxv_undefined(), rest);
}

/* Runs a file system call and returns whether it worked, and then its result. */
static zx_value file_try(zx_value request) {
  return zxv_protect(zxv_bind(file_apply, request));
}

/* Undefined when nothing is at PATH. An empty path names nothing. */
static zx_value file_status(zx_value path, int follow) {
  if (!zxv_length(path)) {
    return zxv_undefined();
  }
  zx_value result =
      file_try(zxv_list(follow ? zxv_import("ziran/process/fs", "statSync")
                               : zxv_import("ziran/process/fs", "lstatSync"),
                        path));
  return zxv_truth(u_at(result, 0)) ? u_at(result, 1) : zxv_undefined();
}

static int file_exists(zx_value path) {
  return !u_is_undefined(file_status(path, 1));
}

static int file_status_directory(zx_value status) {
  return !u_is_undefined(status) && zxv_truth(zxv_method0(status, "isDirectory"));
}

static int file_is_directory(zx_value path) {
  return file_status_directory(file_status(path, 1));
}

/* The names in a directory, or null. */
static zx_value file_names(zx_value path) {
  if (!zxv_length(path)) {
    return zxv_null();
  }
  zx_value result =
      file_try(zxv_list(zxv_import("ziran/process/fs", "readdirSync"), path));
  return zxv_truth(u_at(result, 0)) ? u_at(result, 1) : zxv_null();
}

static int file_worked(zx_value request) {
  return zxv_truth(u_at(file_try(request), 0));
}

static int file_make_directories(zx_value path) {
  if (!zxv_length(path) || file_exists(path)) {
    return 0;
  }
  return file_worked(zxv_list(zxv_import("ziran/process/fs", "mkdirSync"), path,
                              zxv_record("recursive", zxv_boolean(1))));
}

/* A file, a link or an empty directory. */
static int file_delete(zx_value path) {
  zx_value status = zxv_length(path) ? file_status(path, 0) : zxv_undefined();
  if (u_is_undefined(status)) {
    return 0;
  }
  if (!file_status_directory(status)) {
    return file_worked(zxv_list(zxv_import("ziran/process/fs", "unlinkSync"), path));
  }
  zx_value names = file_names(path);
  if (u_is_null(names) || zxv_length(names)) {
    return 0;
  }
  return file_worked(zxv_list(zxv_import("ziran/process/fs", "rmSync"), path,
                              zxv_record("recursive", zxv_boolean(1))));
}

/* Upstream empties the target of a linked directory. This removes only the link. */
static int file_delete_tree(zx_value path, int contents, int keep) {
  zx_value names = file_names(path);
  for (int i = 0; !u_is_null(names) && i < (int)zxv_length(names); i++) {
    zx_value child = file_path_join(path, u_at(names, i));
    if (file_status_directory(file_status(child, 0))) {
      file_delete_tree(child, keep, keep);
    } else {
      file_delete(child);
    }
  }
  return contents ? 1 : file_delete(path);
}

enum {
  FILE_PATH,
  FILE_NAME,
  FILE_PARENT,
  FILE_PARENT_FILE,
  FILE_ABSOLUTE,
  FILE_IS_ABSOLUTE,
  FILE_EXISTS,
  FILE_IS_DIRECTORY,
  FILE_IS_FILE,
  FILE_LENGTH,
  FILE_MODIFIED,
  FILE_DELETE,
  FILE_MKDIRS,
  FILE_LIST,
  FILE_EQUALS,
  FILE_TEXT
};

static zx_value file_object(zx_value path);

static double file_size(zx_value path) {
  zx_value status = file_status(path, 1);
  return u_is_undefined(status) ? 0 : u_num(status, "size");
}

static double file_modified(zx_value path) {
  zx_value status = file_status(path, 1);
  return u_is_undefined(status) ? 0 : floor(u_num(status, "mtimeMs"));
}

static zx_value file_absolute(zx_value path) {
  return zxv_length(path) && zxv_char_code(path, 0) == '/'
             ? path
             : file_path_join(zxv_call1(zxv_import("ziran/process/path", "resolve"),
                                        zxv_string(".")),
                              path);
}

/* The path of a java.io.File or of a string. */
static zx_value file_path_of(zx_value value) {
  if (file_absent(value)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  return zxv_is_string(value) ? file_path_clean(value) : zxv_method0(value, "getPath");
}

static zx_value file_object_call(zx_value binding, zx_value args) {
  zx_value path = u_at(binding, 0), other = u_at(args, 0);
  switch (u_int(binding, 1)) {
  case FILE_NAME:
    return file_path_name(path);
  case FILE_PARENT:
    return file_path_parent(path);
  case FILE_PARENT_FILE:
    path = file_path_parent(path);
    return u_is_null(path) ? path : file_object(path);
  case FILE_ABSOLUTE:
    return file_absolute(path);
  case FILE_IS_ABSOLUTE:
    return zxv_boolean(zxv_length(path) && zxv_char_code(path, 0) == '/');
  case FILE_EXISTS:
    return zxv_boolean(file_exists(path));
  case FILE_IS_DIRECTORY:
    return zxv_boolean(file_is_directory(path));
  case FILE_IS_FILE: {
    zx_value status = file_status(path, 1);
    return zxv_boolean(!u_is_undefined(status) &&
                       zxv_truth(zxv_method0(status, "isFile")));
  }
  case FILE_LENGTH:
    return zxv_number(file_size(path));
  case FILE_MODIFIED:
    return zxv_number(file_modified(path));
  case FILE_DELETE:
    return zxv_boolean(file_delete(path));
  case FILE_MKDIRS:
    return zxv_boolean(file_make_directories(path));
  case FILE_LIST:
    return file_names(path);
  case FILE_EQUALS:
    return zxv_boolean(u_is_object(other) && u_is_function(u_get(other, "getPath")) &&
                       zxv_equal(zxv_method0(other, "getPath"), path));
  }
  return path;
}

static zx_value file_object(zx_value path) {
  zx_value self = zxv_object();
  const char *names[] = {
      "getPath",         "getName",    "getParent",    "getParentFile",
      "getAbsolutePath", "isAbsolute", "exists",       "isDirectory",
      "isFile",          "length",     "lastModified", "delete",
      "mkdirs",          "list",       "equals",       "toString"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(file_object_call, path, i, 0));
  }
  return self;
}
#endif
