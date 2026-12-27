#ifndef GDX_REFLECTION_H
#define GDX_REFLECTION_H

static zx_value reflected_class(zx_value token) {
  if (u_is_null(token)) {
    contract_error("NullPointerException");
  }
  zx_value info = u_get(token, "__gdxClass");
  if (u_is_undefined(info) && u_is_function(u_get(token, "getName"))) {
    zx_value name = zxv_call_receiver(u_get(token, "getName"), token, zxv_array());
    info = zxv_get(gdx_class_table(), name);
  }
  if (u_is_undefined(info)) {
    contract_error("ReflectionException");
  }
  return info;
}

static zx_value reflect_method(zx_value context, zx_value args) {
  zx_value info = reflected_class(u_at(args, 0)), other = u_at(args, 1);
  int flags = u_num(info, "flags");
  switch ((int)zxv_as_number(context)) {
  case 0:
    return u_get(info, "simple");
  case 1:
    return zxv_boolean((flags & GDX_ENUM) != 0);
  case 2:
    return zxv_boolean((flags & GDX_MEMBER) != 0);
  case 3:
    return zxv_boolean((flags & GDX_STATIC) != 0);
  case 4:
    return flags & GDX_ENUM ? zxv_method0(u_get(info, "class"), "values") : zxv_null();
  case 5:
    return zxv_boolean(u_is_object(other) &&
                       zxv_truth(zxv_get(other, u_get(info, "marker"))));
  case 6: {
    zx_value cursor = reflected_class(other);
    while (!u_is_undefined(cursor)) {
      if (zxv_equal(cursor, info) ||
          zxv_equal(u_get(cursor, "interfaceName"), u_get(info, "name"))) {
        return zxv_boolean(1);
      }
      zx_value parent = u_get(cursor, "parent");
      if (u_is_null(parent)) {
        break;
      }
      cursor = zxv_get(gdx_class_table(), parent);
    }
    return zxv_boolean(0);
  }
  case 7:
    if (!(flags & GDX_DEFAULT_CTOR)) {
      contract_error("ReflectionException");
    }
    return zxv_call0(u_get(info, "class"));
  }
  return zxv_undefined();
}

static zx_value class_reflection(void) {
  zx_value api = zxv_object();
  const char *methods[] = {"getSimpleName",    "isEnum",           "isMemberClass",
                           "isStaticClass",    "getEnumConstants", "isInstance",
                           "isAssignableFrom", "newInstance"};
  for (int i = 0; i < u_count(methods); i++) {
    u_set(api, methods[i], zxv_bind(reflect_method, zxv_number(i)));
  }
  return api;
}
#endif
