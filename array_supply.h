#ifndef GDX_ARRAY_SUPPLY_H
#define GDX_ARRAY_SUPPLY_H

/* libGDX containers accept an ArraySupplier or a class for their backing
 * array. A portable array has no component type, so a class only gives the
 * length. A supplier is called and its array becomes the storage. */
static int array_type(zx_value value) {
  return u_is_function(value) || (u_is_object(value) && !zxv_is_array(value) &&
                                  u_is_undefined(u_get(value, "size")) &&
                                  (u_is_function(u_get(value, "get")) ||
                                   u_is_function(u_get(value, "getName")) ||
                                   !u_is_undefined(u_get(value, "__gdxClass"))));
}

static zx_value array_nulls(int size) {
  if (size < 0) {
    gdx_raise("NegativeArraySizeException", "#", size, 0, 0);
  }
  zx_value items = zxv_array();
  for (int i = 0; i < size; i++) {
    u_push(items, zxv_null());
  }
  return items;
}

static zx_value array_supply(zx_value type, int size) {
  /* A class has a prototype or a registered name. An arrow function has
   * neither. */
  int named = u_is_function(u_get(type, "getName")) ||
              !u_is_undefined(u_get(type, "__gdxClass"));
  if (named || (u_is_function(type) && u_is_object(u_get(type, "prototype")))) {
    return array_nulls(size);
  }
  zx_value length = zxv_number(size),
           items = u_is_function(type)
                       ? zxv_call1(type, length)
                       : zxv_call_receiver(u_get(type, "get"), type, zxv_list(length));
  if (u_is_null(items)) {
    map_error("NullPointerException");
  }
  for (int i = 0; i < zxv_length(items); i++) {
    if (u_is_undefined(u_at(items, i))) {
      zxv_set(items, zxv_number(i), zxv_null());
    }
  }
  return items;
}

static zx_value array_supplier_get(zx_value binding, zx_value args) {
  return array_nulls(u_int(args, 0));
}

static zx_value array_supplier_object(zx_value any, zx_value args) {
  return any;
}

static zx_value array_supplier_class(void) {
  zx_value type = zxv_object(), any = zxv_object();
  u_set(any, "get", zxv_bind(array_supplier_get, zxv_null()));
  gdx_implement(any, GDX_UTIL "ArraySupplier");
  u_set(type, "ANY", any);
  u_set(type, "object", zxv_bind(array_supplier_object, any));
  return gdx_register(type, GDX_UTIL "ArraySupplier", 0, NULL);
}
#endif
