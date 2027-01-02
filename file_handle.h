#ifndef GDX_FILE_HANDLE_H
#define GDX_FILE_HANDLE_H
#include "file_paths.h"
#include "default_font.h"

/* libGDX 1.14.2 FileHandle (Apache-2.0). A program has no classpath: only the font of
 * libGDX itself is found there, also when an internal file is missing. */
#define FILE_HANDLE_NAME "com.badlogic.gdx.files.FileHandle"
#define FILE_STREAM_NAME "com.badlogic.gdx.files.FileHandleStream"
#define FILE_LAYOUT "Error reading layout file: "

/* Ordinals of FileType. */
enum { FILES_CLASSPATH, FILES_INTERNAL, FILES_EXTERNAL, FILES_ABSOLUTE, FILES_LOCAL };

static zx_value file_type_value(int type) {
  static const char *const names[] = {"Classpath", "Internal", "External", "Absolute",
                                      "Local"};
  return u_get(zxv_import("./contracts.c", "FileType"), names[type]);
}

static int file_type(zx_value self) {
  return zxv_as_number(zxv_method0(u_get(self, "__type"), "ordinal"));
}

/* A subclass can replace the path by a file. */
static zx_value file_text(zx_value self) {
  zx_value path = u_get(self, "__path");
  return zxv_is_string(path) ? path : file_path_of(path);
}

static zx_value file_external_root(void) {
  zx_value home = zxv_call0(zxv_import("ziran/process/os", "homedir"));
  return zxv_ends_with(home, zxv_string("/")) ? home
                                              : zxv_concat(home, zxv_string("/"));
}

static zx_value file_local_root(void) {
  return zxv_concat(
      zxv_call1(zxv_import("ziran/process/path", "resolve"), zxv_string(".")),
      zxv_string("/"));
}

/* Where the system finds the file. */
static zx_value file_real(zx_value self) {
  int type = file_type(self);
  if (type != FILES_EXTERNAL && type != FILES_LOCAL) {
    return file_text(self);
  }
  return file_path_join(
      file_path_clean(type == FILES_LOCAL ? file_local_root() : file_external_root()),
      file_text(self));
}

static zx_value file_slashes(zx_value path) {
  return zxv_method1(zxv_method1(path, "split", zxv_string("\\")), "join",
                     zxv_string("/"));
}

static void file_gdx(const char *text, zx_value subject, zx_value cause) {
  file_fail("GdxRuntimeException", zxv_concat(zxv_string(text), subject), cause);
}

/* "path (Type)" */
static zx_value file_label(zx_value self) {
  zx_value text = zxv_concat(file_text(self), zxv_string(" ("));
  text = zxv_concat(text, zxv_method0(u_get(self, "__type"), "toString"));
  return zxv_concat(text, zxv_string(")"));
}

static void file_refuse(zx_value self, const char *classpath, const char *internal) {
  int type = file_type(self);
  if (type == FILES_CLASSPATH) {
    file_gdx(classpath, file_text(self), zxv_null());
  }
  if (type == FILES_INTERNAL && internal) {
    file_gdx(internal, file_text(self), zxv_null());
  }
}

static zx_value file_handle(zx_value path, zx_value type);

static zx_value file_child(zx_value self, zx_value name) {
  zx_value path = file_text(self);
  return file_handle(zxv_length(path) ? file_path_join(path, name) : file_path_of(name),
                     u_get(self, "__type"));
}

static zx_value file_contents(zx_value self) {
  int type = file_type(self);
  zx_value path = file_real(self);
  if (type == FILES_CLASSPATH ||
      ((type == FILES_INTERNAL || type == FILES_LOCAL) && !file_exists(path))) {
    zx_value own = type == FILES_LOCAL ? zxv_null() : default_font_file(path);
    if (!u_is_null(own)) {
      return own;
    }
    file_gdx("File not found: ", file_label(self), zxv_null());
  }
  zx_value result = file_try(zxv_list(zxv_import("ziran/process/fs", "readFileSync"),
                                      path, zxv_string("latin1")));
  if (!zxv_truth(u_at(result, 0))) {
    file_gdx(file_is_directory(path) ? "Cannot open a stream to a directory: "
                                     : "Error reading file: ",
             file_label(self), u_at(result, 1));
  }
  return u_at(result, 1);
}

/* The rest of a stream's bytes, for a stream of ours or one that a program made. */
static zx_value file_drain(zx_value context, zx_value args) {
  zx_value input = u_at(context, 0), chunk = zxv_array(), text = zxv_string("");
  gdx_extend(chunk, 4096, zxv_number(0));
  for (;;) {
    int count = zxv_as_number(zxv_method3(input, "read", chunk, zxv_number(0),
                                          zxv_number(zxv_length(chunk))));
    if (count == -1) {
      return text;
    }
    unsigned short *units = file_units(count);
    for (int i = 0; i < count; i++) {
      units[i] = (unsigned short)(u_int(chunk, i) & 255);
    }
    text = zxv_concat(text, file_take_units(units, count));
  }
}

/* Reads everything through read(), which a program may have replaced. */
static zx_value file_bytes(zx_value self, const char *error) {
  zx_value input = gdx_invoke(self, "read", zxv_array());
  zx_value result = zxv_protect(zxv_bind(file_drain, zxv_list(input)));
  file_close_quietly(input);
  if (!zxv_truth(u_at(result, 0))) {
    file_gdx(error, file_slashes(file_text(self)), u_at(result, 1));
  }
  return u_at(result, 1);
}

static zx_value file_charset_run(zx_value name, zx_value args) {
  return zxv_number(file_charset(name));
}

static FileCharset file_charset_or(zx_value self, const char *error, zx_value subject,
                                   zx_value name) {
  zx_value result = zxv_protect(zxv_bind(file_charset_run, name));
  if (!zxv_truth(u_at(result, 0))) {
    file_gdx(error, subject, u_at(result, 1));
  }
  return (FileCharset)(int)zxv_as_number(u_at(result, 1));
}

static zx_value file_reader(zx_value self, zx_value args) {
  int sized = zxv_is_number(u_at(args, 0));
  zx_value name = file_slashes(file_text(self)), charset = u_at(args, sized);
  zx_value bytes = file_bytes(self, "Error reading file: ");
  FileCharset kind = file_charset_or(self, "Error reading file: ", name, charset);
  if (sized && u_int(args, 0) <= 0) {
    file_fail("IllegalArgumentException", zxv_string("Buffer size <= 0"), zxv_null());
  }
  return file_input(file_decode(bytes, kind), 1, sized);
}

static zx_value file_read_into(zx_value self, zx_value args) {
  zx_value into = u_at(args, 0), input = gdx_invoke(self, "read", zxv_array());
  int offset = u_int(args, 1), size = u_int(args, 2), at = 0;
  for (;;) {
    zx_value result = file_try(zxv_list(
        u_get(input, "read"), into, zxv_number(offset + at), zxv_number(size - at)));
    if (!zxv_truth(u_at(result, 0))) {
      file_close_quietly(input);
      zxv_throw(u_at(result, 1));
    }
    int count = zxv_as_number(u_at(result, 1));
    if (count <= 0) {
      break;
    }
    at += count;
  }
  file_close_quietly(input);
  /* Upstream subtracts the offset as well. */
  return zxv_number(at - offset);
}

static zx_value file_open(zx_value self, zx_value append) {
  file_refuse(
      self, "Cannot write to a classpath file: ", "Cannot write to an internal file: ");
  gdx_invoke(gdx_invoke(self, "parent", zxv_array()), "mkdirs", zxv_array());
  zx_value path = file_real(self),
           result = file_try(zxv_list(zxv_import("ziran/process/fs", "openSync"), path,
                                      zxv_string(zxv_truth(append) ? "a" : "w")));
  if (!zxv_truth(u_at(result, 0))) {
    file_gdx(file_is_directory(path) ? "Cannot open a stream to a directory: "
                                     : "Error writing file: ",
             file_label(self), u_at(result, 1));
  }
  return u_at(result, 1);
}

static zx_value file_writer(zx_value self, zx_value append, zx_value charset) {
  zx_value file = file_open(self, append), name = file_label(self);
  FileCharset kind = file_charset_or(self, "Error writing file: ", name, charset);
  return file_output(file, zxv_number(kind));
}

static zx_value file_copy_run(zx_value context, zx_value args) {
  zx_value self = u_at(context, 0), input = u_at(context, 1),
           output = gdx_invoke(self, "write", zxv_list(u_at(context, 2)));
  u_push(context, output);
  zx_value bytes = file_drain(zxv_list(input), zxv_array());
  zxv_method1(output, "write", file_signed_bytes(bytes, 0));
  return zxv_undefined();
}

static void file_write_stream(zx_value self, zx_value input, zx_value append) {
  zx_value context = zxv_list(self, input, append),
           result = zxv_protect(zxv_bind(file_copy_run, context));
  file_close_quietly(input);
  file_close_quietly(u_at(context, 3));
  if (!zxv_truth(u_at(result, 0))) {
    file_gdx("Error stream writing to file: ", file_label(self), u_at(result, 1));
  }
}

static zx_value file_write_text(zx_value context, zx_value args) {
  zx_value writer = file_writer(u_at(context, 0), u_at(context, 2), u_at(context, 3));
  zx_value result = file_try(zxv_list(u_get(writer, "write"), u_at(context, 1)));
  file_close_quietly(writer);
  if (!zxv_truth(u_at(result, 0))) {
    zxv_throw(u_at(result, 1));
  }
  return zxv_undefined();
}

static zx_value file_write_bytes(zx_value self, zx_value args) {
  int part = zxv_is_number(u_at(args, 1));
  zx_value output = gdx_invoke(self, "write", zxv_list(u_at(args, part ? 3 : 1)));
  zx_value call = zxv_list(u_get(output, "write"), u_at(args, 0));
  if (part) {
    u_push(call, u_at(args, 1));
    u_push(call, u_at(args, 2));
  }
  zx_value result = file_try(call);
  file_close_quietly(output);
  if (!zxv_truth(u_at(result, 0))) {
    zx_value error = u_at(result, 1);
    if (!u_is_undefined(u_get(error, "syscall"))) {
      file_gdx("Error writing file: ", file_label(self), error);
    }
    zxv_throw(error);
  }
  return zxv_undefined();
}

/* A suffix, a FileFilter, or a FilenameFilter, whose accept() takes two values. */
static int file_accepts(zx_value self, zx_value filter, zx_value name, zx_value child) {
  if (u_is_undefined(filter)) {
    return 1;
  }
  if (zxv_is_string(filter)) {
    return zxv_ends_with(name, filter);
  }
  return file_passes(filter, file_real(self), name, file_real(child));
}

static zx_value file_list(zx_value self, zx_value filter) {
  file_refuse(self, "Cannot list a classpath directory: ", NULL);
  zx_value names = file_names(file_real(self)), handles = zxv_array();
  if (u_is_null(names)) {
    return handles;
  }
  if (u_is_null(filter)) {
    file_fail("NullPointerException", zxv_null(), zxv_null());
  }
  for (int i = 0; i < (int)zxv_length(names); i++) {
    zx_value name = u_at(names, i), child = gdx_invoke(self, "child", zxv_list(name));
    if (file_accepts(self, filter, name, child)) {
      u_push(handles, child);
    }
  }
  return handles;
}

static zx_value file_name_of(zx_value handle) {
  return zxv_method0(handle, "name");
}

static int file_asks(zx_value handle, const char *question) {
  return zxv_truth(gdx_invoke(handle, question, zxv_array()));
}

static zx_value file_copy_one(zx_value context, zx_value args) {
  zx_value from = u_at(context, 0), to = u_at(context, 1);
  file_write_stream(to, gdx_invoke(from, "read", zxv_array()), zxv_boolean(0));
  return zxv_undefined();
}

static void file_copy_file(zx_value from, zx_value to) {
  zx_value result = zxv_protect(zxv_bind(file_copy_one, zxv_list(from, to)));
  if (!zxv_truth(u_at(result, 0))) {
    zx_value text = zxv_concat(file_label(from), zxv_string("\nTo destination: "));
    file_gdx("Error copying source file: ", zxv_concat(text, file_label(to)),
             u_at(result, 1));
  }
}

static void file_copy_directory(zx_value from, zx_value to) {
  gdx_invoke(to, "mkdirs", zxv_array());
  zx_value files = gdx_invoke(from, "list", zxv_array());
  for (int i = 0; i < (int)zxv_length(files); i++) {
    zx_value source = u_at(files, i),
             target = gdx_invoke(to, "child", zxv_list(file_name_of(source)));
    if (file_asks(source, "isDirectory")) {
      file_copy_directory(source, target);
    } else {
      file_copy_file(source, target);
    }
  }
}

static void file_copy(zx_value self, zx_value to) {
  if (!file_asks(self, "isDirectory")) {
    if (file_asks(to, "isDirectory")) {
      to = gdx_invoke(to, "child", zxv_list(file_name_of(self)));
    }
    file_copy_file(self, to);
    return;
  }
  if (file_asks(to, "exists")) {
    if (!file_asks(to, "isDirectory")) {
      file_gdx("Destination exists but is not a directory: ",
               file_slashes(file_text(to)), zxv_null());
    }
  } else {
    gdx_invoke(to, "mkdirs", zxv_array());
    if (!file_asks(to, "isDirectory")) {
      file_gdx("Destination directory cannot be created: ", file_slashes(file_text(to)),
               zxv_null());
    }
  }
  file_copy_directory(self, gdx_invoke(to, "child", zxv_list(file_name_of(self))));
}

static void file_move(zx_value self, zx_value to) {
  file_refuse(self, "Cannot move a classpath file: ", "Cannot move an internal file: ");
  if (file_type(self) != FILES_LOCAL &&
      file_worked(zxv_list(zxv_import("ziran/process/fs", "renameSync"),
                           file_real(self), file_real(to)))) {
    return;
  }
  gdx_invoke(self, "copyTo", zxv_list(to));
  gdx_invoke(self, "delete", zxv_array());
  if (file_asks(self, "exists") && file_asks(self, "isDirectory")) {
    gdx_invoke(self, "deleteDirectory", zxv_array());
  }
}

/* The part of a name after its last dot, or before it. */
static zx_value file_dotted(zx_value text, int after) {
  int at = file_last(text, '.'), count = zxv_length(text);
  if (at < 0) {
    return after ? zxv_string("") : text;
  }
  return after ? zxv_units(text, at + 1, count - at - 1) : zxv_units(text, 0, at);
}

enum {
  HANDLE_PATH,
  HANDLE_TEXT,
  HANDLE_NAME,
  HANDLE_EXTENSION,
  HANDLE_STEM,
  HANDLE_PATH_STEM,
  HANDLE_TYPE,
  HANDLE_FILE,
  HANDLE_READ,
  HANDLE_READER,
  HANDLE_READ_STRING,
  HANDLE_READ_BYTES,
  HANDLE_WRITE,
  HANDLE_WRITER,
  HANDLE_WRITE_STRING,
  HANDLE_WRITE_BYTES,
  HANDLE_LIST,
  HANDLE_IS_DIRECTORY,
  HANDLE_CHILD,
  HANDLE_SIBLING,
  HANDLE_PARENT,
  HANDLE_MKDIRS,
  HANDLE_EXISTS,
  HANDLE_DELETE,
  HANDLE_DELETE_DIRECTORY,
  HANDLE_EMPTY_DIRECTORY,
  HANDLE_COPY,
  HANDLE_MOVE,
  HANDLE_LENGTH,
  HANDLE_MODIFIED,
  HANDLE_EQUALS,
  HANDLE_HASH,
  HANDLE_MAP,
  HANDLE_COUNT
};

static const char *file_handle_methods[] = {"path",
                                            "toString",
                                            "name",
                                            "extension",
                                            "nameWithoutExtension",
                                            "pathWithoutExtension",
                                            "type",
                                            "file",
                                            "read",
                                            "reader",
                                            "readString",
                                            "readBytes",
                                            "write",
                                            "writer",
                                            "writeString",
                                            "writeBytes",
                                            "list",
                                            "isDirectory",
                                            "child",
                                            "sibling",
                                            "parent",
                                            "mkdirs",
                                            "exists",
                                            "delete",
                                            "deleteDirectory",
                                            "emptyDirectory",
                                            "copyTo",
                                            "moveTo",
                                            "length",
                                            "lastModified",
                                            "equals",
                                            "hashCode",
                                            "map"};

/* A direct buffer that holds what the file has now. */
static zx_value file_map(zx_value self, zx_value mode) {
  int readonly = u_is_undefined(mode) || u_is(mode, "READ_ONLY");
  if (!readonly && !u_is(mode, "PRIVATE")) {
    file_gdx("Unsupported mapping mode: ", mode, zxv_null());
  }
  zx_value path = file_real(self);
  if (file_type(self) == FILES_CLASSPATH) {
    file_gdx("Cannot map a classpath file: ", file_slashes(file_text(self)),
             zxv_null());
  }
  if (!file_exists(path) || file_is_directory(path)) {
    file_gdx("Error memory mapping file: ", file_label(self), zxv_null());
  }
  zx_value bytes = file_contents(self);
  zx_value buffer = zxv_method1(zxv_import("./buffers.c", "BufferUtils"),
                                "newByteBuffer", zxv_number(zxv_length(bytes)));
  for (int i = 0; i < zxv_length(bytes); i++) {
    zxv_method2(buffer, "put", zxv_number(i),
                zxv_number((int8_t)zxv_char_code(bytes, i)));
  }
  u_set(u_get(buffer, "_storage"), "readOnly", zxv_boolean(readonly));
  return buffer;
}

static zx_value file_read_string(zx_value self, zx_value charset) {
  zx_value bytes = file_bytes(self, FILE_LAYOUT);
  return file_decode(bytes, file_charset_or(self, FILE_LAYOUT,
                                            file_slashes(file_text(self)), charset));
}

static zx_value file_handle_write(zx_value self, zx_value args) {
  zx_value first = u_at(args, 0);
  if (u_is_object(first)) {
    file_write_stream(self, first, u_at(args, 1));
    return zxv_undefined();
  }
  zx_value file = file_open(self, first);
  if (!u_is_undefined(u_at(args, 1)) && u_int(args, 1) <= 0) {
    zxv_call1(zxv_import("ziran/process/fs", "closeSync"), file);
    file_fail("IllegalArgumentException", zxv_string("Buffer size <= 0"), zxv_null());
  }
  return file_output(file, zxv_null());
}

static zx_value file_sibling(zx_value self, zx_value name) {
  zx_value path = file_text(self), parent = file_path_parent(path);
  if (!zxv_length(path)) {
    file_gdx("Cannot get the sibling of the root.", zxv_string(""), zxv_null());
  }
  return file_handle(u_is_null(parent) ? file_path_of(name)
                                       : file_path_join(parent, name),
                     u_get(self, "__type"));
}

static zx_value file_handle_change(zx_value self, int op, zx_value args) {
  switch (op) {
  case HANDLE_MKDIRS:
    file_refuse(self, "Cannot mkdirs with a classpath file: ",
                "Cannot mkdirs with an internal file: ");
    file_make_directories(file_real(self));
    return zxv_undefined();
  case HANDLE_COPY:
    file_copy(self, u_at(args, 0));
    return zxv_undefined();
  case HANDLE_MOVE:
    file_move(self, u_at(args, 0));
    return zxv_undefined();
  }
  file_refuse(self,
              "Cannot delete a classpath file: ", "Cannot delete an internal file: ");
  if (op == HANDLE_EMPTY_DIRECTORY) {
    file_delete_tree(file_real(self), 1, zxv_truth(u_at(args, 0)));
    return zxv_undefined();
  }
  return zxv_boolean(op == HANDLE_DELETE ? file_delete(file_real(self))
                                         : file_delete_tree(file_real(self), 0, 0));
}

static int file_handle_equals(zx_value self, zx_value other) {
  return u_is_object(other) &&
         zxv_truth(u_get(other, "[[java:" FILE_HANDLE_NAME "]]")) &&
         zxv_equal(u_get(self, "__type"), u_get(other, "__type")) &&
         zxv_equal(file_slashes(file_text(self)), file_slashes(file_text(other)));
}

static zx_value file_handle_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0), path = file_text(self);
  int op = u_int(binding, 1);
  switch (op) {
  case HANDLE_PATH:
  case HANDLE_TEXT:
    return file_slashes(path);
  case HANDLE_NAME:
    return file_path_name(path);
  case HANDLE_EXTENSION:
    return file_dotted(file_path_name(path), 1);
  case HANDLE_STEM:
    return file_dotted(file_path_name(path), 0);
  case HANDLE_PATH_STEM:
    return file_dotted(file_slashes(path), 0);
  case HANDLE_TYPE:
    return u_get(self, "__type");
  case HANDLE_FILE:
    return file_object(file_real(self));
  case HANDLE_READ: {
    zx_value bytes = file_contents(self);
    if (!u_is_undefined(first) && u_int(args, 0) <= 0) {
      file_fail("IllegalArgumentException", zxv_string("Buffer size <= 0"), zxv_null());
    }
    return file_input(bytes, 0, !u_is_undefined(first));
  }
  case HANDLE_READER:
    return file_reader(self, args);
  case HANDLE_READ_STRING:
    return file_read_string(self, first);
  case HANDLE_READ_BYTES:
    return u_is_undefined(first)
               ? file_signed_bytes(file_bytes(self, "Error reading file: "), 0)
               : file_read_into(self, args);
  case HANDLE_WRITE:
    return file_handle_write(self, args);
  case HANDLE_WRITER:
    return file_writer(self, first, u_at(args, 1));
  case HANDLE_WRITE_STRING: {
    zx_value result = zxv_protect(
        zxv_bind(file_write_text, zxv_list(self, first, u_at(args, 1), u_at(args, 2))));
    if (!zxv_truth(u_at(result, 0))) {
      file_gdx("Error writing file: ", file_label(self), u_at(result, 1));
    }
    return zxv_undefined();
  }
  case HANDLE_WRITE_BYTES:
    return file_write_bytes(self, args);
  case HANDLE_LIST:
    return file_list(self, first);
  case HANDLE_IS_DIRECTORY:
    return zxv_boolean(file_type(self) != FILES_CLASSPATH &&
                       file_is_directory(file_real(self)));
  case HANDLE_CHILD:
    return file_child(self, first);
  case HANDLE_SIBLING:
    return file_sibling(self, first);
  case HANDLE_PARENT: {
    zx_value parent = file_path_parent(path);
    if (u_is_null(parent)) {
      parent = zxv_string(file_type(self) == FILES_ABSOLUTE ? "/" : "");
    }
    return file_handle(parent, u_get(self, "__type"));
  }
  case HANDLE_EXISTS:
    return zxv_boolean(
        (file_type(self) != FILES_CLASSPATH && file_exists(file_real(self))) ||
        (file_type(self) <= FILES_INTERNAL && !u_is_null(default_font_file(path))));
  case HANDLE_LENGTH:
    if (file_type(self) == FILES_CLASSPATH ||
        (file_type(self) == FILES_INTERNAL && !file_exists(path))) {
      return zxv_number(zxv_length(file_contents(self)));
    }
    return zxv_number(file_size(file_real(self)));
  case HANDLE_MODIFIED:
    return zxv_number(file_modified(file_real(self)));
  case HANDLE_EQUALS:
    return zxv_boolean(file_handle_equals(self, first));
  case HANDLE_HASH:
    return zxv_number(
        gdx_i32((37.0 + file_type(self)) * 67 +
                (double)gdx_java_string_hash(file_slashes(file_text(self)))));
  case HANDLE_MAP:
    return file_map(self, first);
  }
  return file_handle_change(self, op, args);
}

static zx_value file_handle(zx_value path, zx_value type) {
  zx_value self = zxv_record("__path", path, "__type", type);
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    for (int i = 0; i < HANDLE_COUNT; i++) {
      gdx_share(methods, file_handle_methods[i], file_handle_call, i, 0);
    }
    gdx_identify(methods, FILE_HANDLE_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value file_handle_new(zx_value context, zx_value args) {
  return file_handle(file_path_of(u_at(args, 0)), file_type_value(FILES_ABSOLUTE));
}

/* tempFile() and tempDirectory() use /tmp, the default java.io.tmpdir. */
static zx_value file_temporary(zx_value directory, zx_value args) {
  zx_value prefix = u_at(args, 0);
  if (zxv_length(prefix) < 3) {
    zx_value text = zxv_concat(zxv_string("Prefix string \""), prefix);
    file_fail("IllegalArgumentException",
              zxv_concat(text, zxv_string("\" too short: length must be at least 3")),
              zxv_null());
  }
  zx_value name = zxv_concat(file_path_name(prefix), zxv_random_id());
  zx_value path =
      file_path_join(zxv_string("/tmp"), zxv_concat(name, zxv_string(".tmp")));
  zx_value result =
      zxv_truth(directory)
          ? file_try(zxv_list(zxv_import("ziran/process/fs", "mkdirSync"), path))
          : file_try(zxv_list(zxv_import("ziran/process/fs", "openSync"), path,
                              zxv_string("wx")));
  if (!zxv_truth(u_at(result, 0))) {
    file_gdx("Unable to create temp file.", zxv_string(""), u_at(result, 1));
  }
  if (!zxv_truth(directory)) {
    zxv_call1(zxv_import("ziran/process/fs", "closeSync"), u_at(result, 1));
  }
  return file_handle(path, file_type_value(FILES_ABSOLUTE));
}

static zx_value file_unsupported(zx_value context, zx_value args) {
  file_fail("UnsupportedOperationException", zxv_null(), zxv_null());
  return zxv_undefined();
}

/* write(boolean) is refused, and write(InputStream, boolean) reports that. */
static zx_value file_stream_write(zx_value self, zx_value args) {
  if (!u_is_object(u_at(args, 0))) {
    return file_unsupported(self, args);
  }
  file_write_stream(self, u_at(args, 0), u_at(args, 1));
  return zxv_undefined();
}

static zx_value file_answer(zx_value value, zx_value args) {
  return value;
}

/* A program assigns read() or write() to make a stream-backed file. */
static zx_value file_stream_new(zx_value context, zx_value args) {
  zx_value self = file_handle_new(context, args);
  static const char *const refused[] = {
      "child",  "sibling",         "parent",        "read",
      "list",   "mkdirs",          "delete",        "copyTo",
      "moveTo", "deleteDirectory", "emptyDirectory"};
  for (int i = 0; i < u_count(refused); i++) {
    u_set(self, refused[i], zxv_bind(file_unsupported, zxv_null()));
  }
  zx_value methods;
  if (gdx_class(self, "file_stream", 0, &methods)) {
    gdx_share_self(methods, "write", file_stream_write);
    gdx_identify(methods, FILE_STREAM_NAME);
  }

  u_set(self, "isDirectory", zxv_bind(file_answer, zxv_boolean(0)));
  u_set(self, "exists", zxv_bind(file_answer, zxv_boolean(1)));
  u_set(self, "length", zxv_bind(file_answer, zxv_number(0)));
  return self;
}

static zx_value file_handle_class(void) {
  zx_value type =
      gdx_register(zxv_bind(file_handle_new, zxv_null()), FILE_HANDLE_NAME, 0, NULL);
  u_set(type, "tempFile", zxv_bind(file_temporary, zxv_boolean(0)));
  u_set(type, "tempDirectory", zxv_bind(file_temporary, zxv_boolean(1)));
  return type;
}
#endif
