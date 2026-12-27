#ifndef GDX_ATLAS_VALUES_H
#define GDX_ATLAS_VALUES_H

static zx_value asset_find(zx_value self, zx_value args) {
  zx_value names = u_get(self, "names"), name = u_at(args, 0);
  if (u_is_null(names)) {
    return zxv_null();
  }
  for (int i = 0; i < zxv_length(names); i++) {
    if (u_is_null(name)) {
      zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
    }
    if (zxv_equal(name, u_at(names, i))) {
      zx_value values = u_get(self, "values");
      if (u_is_null(values)) {
        zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
      }
      if (i >= zxv_length(values)) {
        zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
      }
      return u_at(values, i);
    }
  }
  return zxv_null();
}

#endif
