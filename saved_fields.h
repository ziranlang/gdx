#ifndef GDX_SAVED_FIELDS_H
#define GDX_SAVED_FIELDS_H

/* The file that includes this one has the table, "saved_fields". */
static zx_value saved_type(const char *name) {
  if (!name) {
    return zxv_null();
  }
  zx_value info = zxv_get(gdx_class_table(), zxv_string(name));
  return u_is_undefined(info) ? zxv_string(name) : u_get(info, "class");
}

/* The values of a curve are in a record of their own. */
static zx_value saved_holder(zx_value self, const char *field) {
  zx_value data = u_get(self, "__particleValue");
  return u_is_undefined(data) || u_is_undefined(u_get(data, field)) ? self : data;
}

static void saved_io(zx_value self, int read, zx_value args) {
  zx_value json = u_at(args, 0), data = u_at(args, 1);
  for (int i = 0; i < u_count(saved_fields); i++) {
    const SavedField *row = &saved_fields[i];
    zx_value held = saved_holder(self, row->field), key = zxv_string(row->key),
             type = saved_type(row->type), part = saved_type(row->part), value;
    if (!zxv_truth(zxv_get(self, gdx_marker(zxv_string(row->owner))))) {
      continue;
    }
    if (!read) {
      value = u_get(held, row->field);
      if (row->flags & SAVED_OPEN) {
        gdx_invoke(json, "writeValue", zxv_list(key, value, type, part));
      } else {
        gdx_invoke(json, "writeValue", zxv_list(key, value));
      }
      continue;
    }
    value = gdx_invoke(json, "readValue", zxv_list(key, type, part, data));
    if (row->flags & SAVED_ADD) {
      if (row->flags & SAVED_CLEAR) {
        zxv_method0(u_get(held, row->field), "clear");
      }
      zxv_method1(u_get(held, row->field), "addAll", value);
      continue;
    }
    if (u_is_null(value) && (row->flags & SAVED_PLAIN)) {
      zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
    }
    u_set(held, row->field, row->flags & SAVED_PLAIN ? gdx_unbox(value) : value);
  }
}
#endif
