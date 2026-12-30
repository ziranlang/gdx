#ifndef GDX_GL_VERTICES_H
#define GDX_GL_VERTICES_H

/* Interleaved vertices for the drawing batches. An owner keeps "attributes" and
 * "size", its floats per vertex. With "clientData" the driver gets the floats and
 * a byte position instead of an offset into the bound buffer. */
static void shape_error(const char *name, zx_value message) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message));
}

static zx_value imm_gl(const char *method, zx_value args) {
  zx_value driver = u_get(zxv_import("./services.c", "services"), "gl20");
  if (u_is_null(driver) || u_is_undefined(driver)) {
    shape_error("NullPointerException", zxv_string("Gdx.gl20 is null"));
  }
  return zxv_call_receiver(u_get(driver, method), driver, args);
}

static void imm_attribute(zx_value self, zx_value name, int count, int type) {
  int size = u_num(self, "size");
  u_push(u_get(self, "attributes"),
         zxv_list(name, zxv_number(count), zxv_number(type), zxv_boolean(type == 5121),
                  zxv_number(size * 4)));
  u_number(self, "size", size + (type == 5121 ? 1 : count));
}

static void imm_attributes(zx_value self, zx_value shader, int bind) {
  zx_value list = u_get(self, "attributes");
  zx_value stride = zxv_number(u_num(self, "size") * 4);
  for (int i = 0; i < zxv_length(list); i++) {
    zx_value item = u_at(list, i), name = u_at(item, 0);
    if (!bind) {
      zxv_method1(shader, "disableVertexAttribute", name);
      continue;
    }
    zx_value location = zxv_method1(shader, "getAttributeLocation", name);
    if (zxv_as_number(location) < 0) {
      continue;
    }
    zxv_method1(shader, "enableVertexAttribute", location);
    zx_value offset = u_at(item, 4), client = u_get(self, "clientData");
    if (!u_is_undefined(client)) {
      offset = zxv_record("data", client, "position", offset);
    }
    zxv_call(u_get(shader, "setVertexAttribute"),
             zxv_list(location, u_at(item, 1), u_at(item, 2), u_at(item, 3), stride,
                      offset));
  }
}
#endif
