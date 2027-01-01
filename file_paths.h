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

#define JAVA_FILE "java.io.File"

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

/* A filter with one value gets a file, one with two the directory and a name. */
static int file_passes(zx_value filter, zx_value path, zx_value name, zx_value child) {
  if (file_absent(filter)) {
    return 1;
  }
  zx_value accept = u_is_function(filter) ? filter : u_get(filter, "accept");
  zx_value args = u_num(accept, "length") == 2 ? zxv_list(file_object(path), name)
                                               : zxv_list(file_object(child));
  return zxv_truth(zxv_call_receiver(accept, filter, args));
}

/* The names or the files of a directory that pass, or null. */
static zx_value file_entries(zx_value path, zx_value filter, int files) {
  zx_value names = file_names(path), found = zxv_array();
  for (int i = 0; !u_is_null(names) && i < (int)zxv_length(names); i++) {
    zx_value name = u_at(names, i);
    zx_value child = zxv_length(path) ? file_path_join(path, name) : name;
    if (file_passes(filter, path, name, child)) {
      u_push(found, files ? file_object(child) : name);
    }
  }
  return u_is_null(names) ? names : found;
}

/* Without "." and "..", which the JDK resolves in names that nothing has too. */
static zx_value file_canonical(zx_value path) {
  return zxv_call1(zxv_import("ziran/process/path", "resolve"), file_absolute(path));
}

static int file_create(zx_value path) {
  zx_value file = file_try(
      zxv_list(zxv_import("ziran/process/fs", "openSync"), path, zxv_string("wx")));
  if (zxv_truth(u_at(file, 0))) {
    zxv_call1(zxv_import("ziran/process/fs", "closeSync"), u_at(file, 1));
    return 1;
  }
  if (!file_exists(path)) {
    file_fail("IOException", zxv_string("No such file or directory"), zxv_null());
  }
  return 0;
}

static int file_rename(zx_value path, zx_value target) {
  return file_exists(path) &&
         file_worked(zxv_list(zxv_import("ziran/process/fs", "renameSync"), path,
                              file_path_of(target)));
}

static int file_allows(zx_value path, int mode) {
  return file_worked(
      zxv_list(zxv_import("ziran/process/fs", "accessSync"), path, zxv_number(mode)));
}

static int file_make_directory(zx_value path) {
  return zxv_length(path) && !file_exists(path) &&
         file_worked(zxv_list(zxv_import("ziran/process/fs", "mkdirSync"), path));
}

static int file_compare(zx_value a, zx_value b) {
  int n = zxv_length(a), m = zxv_length(b);
  for (int i = 0; i < n && i < m; i++) {
    int difference = zxv_char_code(a, i) - zxv_char_code(b, i);
    if (difference) {
      return difference;
    }
  }
  return n - m;
}

static int file_hash(zx_value path) {
  unsigned hash = 0;
  for (int i = 0; i < zxv_length(path); i++) {
    hash = hash * 31 + zxv_char_code(path, i);
  }
  return (int)(hash ^ 1234321);
}

static int file_is_file(zx_value path) {
  zx_value status = file_status(path, 1);
  return !u_is_undefined(status) && zxv_truth(zxv_method0(status, "isFile"));
}

static int file_hidden(zx_value path) {
  zx_value name = file_path_name(path);
  return zxv_length(name) && zxv_char_code(name, 0) == '.';
}

static int file_same(zx_value path, zx_value other) {
  return u_is_object(other) && u_is_function(u_get(other, "getPath")) &&
         zxv_equal(zxv_method0(other, "getPath"), path);
}

static zx_value file_or_null(zx_value path) {
  return u_is_null(path) ? path : file_object(path);
}

/* clang-format off */
#define FILE_METHODS(M)                                                                \
  M(getPath, path)                                                                     \
  M(toString, path)                                                                    \
  M(getName, file_path_name(path))                                                     \
  M(getParent, file_path_parent(path))                                                 \
  M(getParentFile, file_or_null(file_path_parent(path)))                               \
  M(getAbsolutePath, file_absolute(path))                                              \
  M(getAbsoluteFile, file_object(file_absolute(path)))                                 \
  M(getCanonicalPath, file_canonical(path))                                            \
  M(getCanonicalFile, file_object(file_canonical(path)))                               \
  M(isAbsolute, zxv_boolean(zxv_length(path) && zxv_char_code(path, 0) == '/'))        \
  M(exists, zxv_boolean(file_exists(path)))                                            \
  M(isDirectory, zxv_boolean(file_is_directory(path)))                                 \
  M(isFile, zxv_boolean(file_is_file(path)))                                           \
  M(isHidden, zxv_boolean(file_hidden(path)))                                          \
  M(canRead, zxv_boolean(file_allows(path, 4)))                                        \
  M(canWrite, zxv_boolean(file_allows(path, 2)))                                       \
  M(canExecute, zxv_boolean(file_allows(path, 1)))                                     \
  M(length, zxv_number(file_size(path)))                                               \
  M(lastModified, zxv_number(file_modified(path)))                                     \
  M(delete, zxv_boolean(file_delete(path)))                                            \
  M(mkdir, zxv_boolean(file_make_directory(path)))                                     \
  M(mkdirs, zxv_boolean(file_make_directories(path)))                                  \
  M(createNewFile, zxv_boolean(file_create(path)))                                     \
  M(renameTo, zxv_boolean(file_rename(path, other)))                                   \
  M(list, file_entries(path, other, 0))                                                \
  M(listFiles, file_entries(path, other, 1))                                           \
  M(equals, zxv_boolean(file_same(path, other)))                                       \
  M(hashCode, zxv_number(file_hash(path)))                                             \
  M(compareTo, zxv_number(file_compare(path, file_path_of(other))))
/* clang-format on */

#define FILE_ENTRY(name, value) FILE_ENTRY_##name,
#define FILE_NAME(name, value) #name,
#define FILE_ANSWER(name, value)                                                       \
  case FILE_ENTRY_##name:                                                              \
    return value;

enum { FILE_METHODS(FILE_ENTRY) };

static const char *const file_object_names[] = {FILE_METHODS(FILE_NAME)};

static zx_value file_object_call(zx_value binding, zx_value args) {
  zx_value path = u_at(binding, 0), other = u_at(args, 0);
  switch (u_int(binding, 1)) { FILE_METHODS(FILE_ANSWER) }
  return path;
}

static zx_value file_object(zx_value path) {
  zx_value self = zxv_object();
  for (int i = 0; i < u_count(file_object_names); i++) {
    u_set(self, file_object_names[i], u_bind(file_object_call, path, i, 0));
  }
  return gdx_identify(self, JAVA_FILE);
}

/* new File(path), and new File(parent, child) with a path or a file as the parent. */
static zx_value file_object_new(zx_value context, zx_value args) {
  zx_value first = u_at(args, 0);
  if (u_is_undefined(u_at(args, 1))) {
    return file_object(file_path_of(first));
  }
  return file_object(file_absent(first)
                         ? file_path_clean(u_at(args, 1))
                         : file_path_join(file_path_of(first), u_at(args, 1)));
}

static zx_value file_object_class(void) {
  zx_value type = gdx_register(zxv_bind(file_object_new, zxv_null()), JAVA_FILE, 0, 0);
  u_set(type, "separator", zxv_string("/"));
  u_set(type, "separatorChar", zxv_number('/'));
  u_set(type, "pathSeparator", zxv_string(":"));
  u_set(type, "pathSeparatorChar", zxv_number(':'));
  return type;
}
#endif
