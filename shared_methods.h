#ifndef GDX_SHARED_METHODS_H
#define GDX_SHARED_METHODS_H
#include "value.h"

/* ---- Methods that all objects of a class share ----
 *
 * The objects of a class have one parent, which holds the methods: a new object then
 * costs only its fields. The functions are those of u_bind() and get the object that
 * they are called on in the same place.
 *
 *   static zx_value ray_methods(void) {
 *     static zx_value methods;
 *     if (gdx_new_methods(&methods)) {
 *       gdx_share(methods, "cpy", ray_method, RAY_COPY, 0);
 *     }
 *     return methods;
 *   }
 *
 *   zxv_set_prototype(self, ray_methods());
 *
 * Public number fields of a Java class are ordinary fields of the object. The parent
 * says which numbers they hold, with GDX_FLOAT and so on, and every store into them
 * from any language then rounds or narrows the value. */
enum { GDX_FLOAT, GDX_INT, GDX_SHORT, GDX_BYTE, GDX_BOOLEAN };

/* The same for a function of zxv_bind() that gets the object itself. */
#define gdx_share_self(methods, name, function)                                        \
  zxv_set(                                                                             \
      (methods), zxv_string(name),                                                     \
      zxv_bind_receiver(function, zxv_undefined(), zxv_string(name), zxv_undefined()))

/* The method OTHER under the name NAME too. It can be one of a base class. */
#define gdx_share_again(methods, name, other)                                          \
  zxv_set((methods), zxv_string(name),                                                 \
          zxv_property_get(methods, zxv_string(other), zxv_undefined()))

/* A method around the present one of the same name, which it gets after FIRST. */
#define gdx_share_over(methods, name, function, first)                                 \
  gdx_share_with(                                                                      \
      methods, name, function,                                                         \
      zxv_list(zxv_number(first),                                                      \
               zxv_property_get(methods, zxv_string(name), zxv_undefined())))

/* The same for a function that gets the object before the values of the list CONTEXT.
 */
#define gdx_share_with(methods, name, function, context)                               \
  zxv_set((methods), zxv_string(name),                                                 \
          zxv_bind_receiver(function, context, zxv_string(name), zxv_undefined()))

#define gdx_share(methods, name, function, first, second)                              \
  zxv_set((methods), zxv_string(name),                                                 \
          zxv_bind_receiver(function, zxv_list(zxv_number(first), zxv_number(second)), \
                            zxv_string(name), zxv_undefined()))

/* Makes the object for the methods of a class the first time. */
#define gdx_new_methods(methods)                                                       \
  (zxv_value_type(*(methods)) != ZXV_OBJECT && gdx_make_methods(methods))

static int gdx_make_methods(zx_value *methods) {
  *methods = zxv_record("[[Numbers]]", zxv_object(), "[[Classes]]", zxv_object());
  return 1;
}

/* Gives OBJECT the class NAME, number VARIANT of it, over the class that it has. Gives
 * its methods, and says whether the caller must fill them in: a new one starts with
 * what the class under it has. */
static int gdx_class(zx_value object, const char *name, int variant,
                     zx_value *methods) {
  static zx_value roots;
  zx_value base = zxv_get_prototype(object), key = zxv_string(name);
  int over = u_is_object(base) && u_is_object(u_get(base, "[[Classes]]"));
  if (!over && !u_is_object(roots)) {
    roots = zxv_object();
  }
  zx_value classes = over ? u_get(base, "[[Classes]]") : roots;
  zx_value variants = zxv_get(classes, key);
  if (!zxv_is_array(variants)) {
    variants = zxv_array();
    zxv_set(classes, key, variants);
  }
  zx_value known = u_at(variants, variant);
  int fresh = !u_is_object(known);
  if (fresh) {
    zx_value numbers = zxv_object();
    if (over) {
      zx_value held = u_get(base, "[[Numbers]]"), fields = zxv_keys(held);
      for (int i = 0; i < zxv_length(fields); i++) {
        zxv_set(numbers, u_at(fields, i), zxv_get(held, u_at(fields, i)));
      }
    }
    known = zxv_record("[[Numbers]]", numbers, "[[Classes]]", zxv_object());
    if (over) {
      zxv_set_prototype(known, base);
    }
    zxv_set(variants, zxv_number(variant), known);
  }
  zxv_set_prototype(object, known);
  *methods = known;
  return fresh;
}

/* The mark of the class of a program that OBJECT belongs to. The marks of the classes
 * here are in their methods. */
static zx_value gdx_class_mark(zx_value object) {
  zx_value keys = zxv_own_keys(object), start = zxv_string("[[java:");
  for (int i = zxv_length(keys); i--;) {
    zx_value key = u_at(keys, i);
    if (zxv_is_string(key) && zxv_length(key) > 9 &&
        zxv_equal(zxv_units(key, 0, 7), start)) {
      return key;
    }
  }
  return zxv_null();
}

/* Whether getClass() of two objects of one class here gives the same class: one of them
 * can belong to a class of the program that extends it. */
static int gdx_same_class(zx_value a, zx_value b) {
  return zxv_equal(gdx_class_mark(a), gdx_class_mark(b));
}

static void gdx_share_number(zx_value methods, const char *field, int holds) {
  u_number(u_get(methods, "[[Numbers]]"), field, holds);
}

/* A number field of OBJECT, for a class that decides by object which fields it has. */
static void gdx_number_field(zx_value object, const char *name, int holds,
                             zx_value initial) {
  zx_value numbers = u_get(zxv_get_prototype(object), "[[Numbers]]");
  if (u_is_undefined(u_get(numbers, name))) {
    u_number(numbers, name, holds);
  }
  u_set(object, name, initial);
}
#endif
