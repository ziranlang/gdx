#ifndef GDX_EXCEPTIONS_H
#define GDX_EXCEPTIONS_H

/* The exception types that a program creates itself. The ones that libGDX throws are
 * plain records with the same name, message and cause. */
static const char *exception_names[] = {
    "com.badlogic.gdx.utils.GdxRuntimeException",
    "com.badlogic.gdx.utils.SerializationException",
    "com.badlogic.gdx.utils.reflect.ReflectionException"};

enum { EXCEPTION_GDX, EXCEPTION_SERIALIZATION, EXCEPTION_REFLECTION };

enum {
  EXCEPTION_MESSAGE,
  EXCEPTION_CAUSE,
  EXCEPTION_TEXT,
  EXCEPTION_CAUSED,
  EXCEPTION_TRACE
};

static zx_value exception_text(zx_value error) {
  zx_value write = u_is_object(error) ? u_get(error, "toString") : zxv_undefined();
  return u_is_function(write) ? zxv_call_receiver(write, error, zxv_array())
                              : zxv_to_string(error);
}

static zx_value exception_cause(zx_value error) {
  zx_value cause = u_is_object(error) ? u_get(error, "cause") : zxv_null();
  return u_is_undefined(cause) || zxv_equal(cause, error) ? zxv_null() : cause;
}

static zx_value exception_simple(zx_value type) {
  zx_value name = u_get(type, "getSimpleName");
  return u_is_function(name) ? zxv_call_receiver(name, type, zxv_array())
                             : u_get(type, "name");
}

static zx_value exception_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0),
           message = u_get(self, "message"), trace = u_get(self, "__trace");
  switch (u_int(binding, 1)) {
  case EXCEPTION_MESSAGE:
    if (u_is_undefined(trace)) {
      return message;
    }
    message = zxv_to_string(message);
    if (zxv_length(message)) {
      message = zxv_concat(message, zxv_string("\n"));
    }
    return zxv_concat(message, zxv_concat(zxv_string("Serialization trace:"), trace));
  case EXCEPTION_CAUSE:
    return u_get(self, "cause");
  case EXCEPTION_TEXT: {
    zx_value name = u_get(self, "__gdxConcreteClass"),
             shown = gdx_invoke(self, "getMessage", zxv_array());
    return u_is_null(shown) ? name
                            : zxv_concat(name, zxv_concat(zxv_string(": "), shown));
  }
  case EXCEPTION_CAUSED: {
    /* A class from outside libGDX has no marker, only a name. */
    zx_value info = gdx_class_info(first), known = zxv_boolean(!u_is_undefined(info)),
             name = zxv_truth(known) ? gdx_info_simple(info) : exception_simple(first);
    for (zx_value cause = exception_cause(self); !u_is_null(cause);
         cause = exception_cause(cause)) {
      if (u_is_object(cause) &&
          (zxv_equal(u_get(cause, "name"), name) ||
           (zxv_truth(known) && zxv_truth(zxv_get(cause, gdx_info_marker(info)))))) {
        return zxv_boolean(1);
      }
    }
    return zxv_boolean(0);
  }
  }
  if (u_is_null(first)) {
    zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException"), "message",
                         zxv_string("info cannot be null.")));
  }
  trace = u_is_undefined(trace) ? zxv_string("") : trace;
  u_set(self, "__trace", zxv_concat(trace, zxv_concat(zxv_string("\n"), first)));
  return zxv_undefined();
}

static zx_value exception_new(zx_value context, zx_value args) {
  int kind = zxv_as_number(context);
  zx_value message = u_at(args, 0), cause = u_at(args, 1);
  if (u_is_undefined(cause) && !u_is_undefined(message) && !u_is_null(message) &&
      !zxv_is_string(message)) {
    cause = message;
    message = kind == EXCEPTION_SERIALIZATION ? zxv_string("") : exception_text(cause);
  }
  const char *full = exception_names[kind], *name = full;
  for (int i = 0; full[i]; i++) {
    if (full[i] == '.') {
      name = full + i + 1;
    }
  }
  zx_value self = zxv_record("name", zxv_string(name), "message",
                             u_is_undefined(message) ? zxv_null() : message, "cause",
                             u_is_undefined(cause) ? zxv_null() : cause);

  zx_value methods;
  if (gdx_class(self, "exception", kind, &methods)) {
    static const char *const names[] = {"getMessage", "getCause", "toString",
                                        "causedBy", "addTrace"};
    for (int i = 0; i < (kind == EXCEPTION_SERIALIZATION ? 5 : 3); i++) {
      gdx_share(methods, names[i], exception_call, i, 0);
    }
  }

  return gdx_identify(self, full);
}

static zx_value exception_class(int kind) {
  return gdx_register(zxv_bind(exception_new, zxv_number(kind)), exception_names[kind],
                      kind == EXCEPTION_GDX ? 0 : GDX_DEFAULT_CTOR, NULL);
}
#endif
