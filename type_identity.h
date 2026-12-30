#ifndef GDX_TYPE_IDENTITY_H
#define GDX_TYPE_IDENTITY_H

static zx_value gdx_marker(zx_value name) {
  return zxv_concat(zxv_concat(zxv_string("[[java:"), name), zxv_string("]]"));
}

static zx_value gdx_identify(zx_value value, const char *name) {
  /* Superclass and interface markers precede the concrete type. PoolManager
   * dispatches by exact class, so a base-class pool must not accept a subtype. */
  zx_value key = zxv_string(name);
  zxv_set(value, gdx_marker(key), zxv_boolean(1));
  u_set(value, "__gdxConcreteClass", key);
  return value;
}

#endif
