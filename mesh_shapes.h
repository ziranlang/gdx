#ifndef GDX_MESH_SHAPES_H
#define GDX_MESH_SHAPES_H
#include "angles.h"

/* Shape builders submit to the public MeshPartBuilder interface. In particular,
 * the returned vertex indices belong to the caller, even for the first face. */
static zx_value shape_send(zx_value target, const char *method, zx_value args) {
  return zxv_call_receiver(u_get(target, method), target, args);
}

static zx_value shape_xyz(float x, float y, float z) {
  return zxv_call3(zxv_import("./vector3.c", "Vector3"), zxv_number(x), zxv_number(y),
                   zxv_number(z));
}

/* The corners of the faces, which the shapes use again like those of libGDX. */
enum { SHAPE_VERTEX = 4, SHAPE_FIRST, SHAPE_LAST, SHAPE_INFOS };

static zx_value shape_corner(int index) {
  static zx_value infos[SHAPE_INFOS];
  if (zxv_value_type(infos[index]) != ZXV_OBJECT) {
    infos[index] = vertex_info_new(zxv_null(), zxv_array());
  }
  u_set(infos[index], "hasColor", zxv_boolean(0));
  return infos[index];
}

static void shape_copy(zx_value to, zx_value from) {
  u_set(to, "x", u_get(from, "x"));
  u_set(to, "y", u_get(from, "y"));
  u_set(to, "z", u_get(from, "z"));
}

static zx_value shape_set(zx_value info, zx_value point, zx_value normal, float u,
                          float v) {
  zx_value on = zxv_boolean(1), uv = u_get(info, "uv");
  u_set(info, "hasPosition", on);
  u_set(info, "hasNormal", on);
  u_set(info, "hasUV", on);
  shape_copy(u_get(info, "position"), point);
  shape_copy(u_get(info, "normal"), normal);
  u_number(uv, "x", u);
  u_number(uv, "y", v);
  return info;
}

static zx_value shape_info(zx_value point, zx_value normal, float u, float v) {
  return shape_set(shape_corner(SHAPE_VERTEX), point, normal, u, v);
}

static void shape_quad(zx_value target, int a, int b, int c, int d) {
  shape_send(target, "rect",
             zxv_list(zxv_number((int16_t)a), zxv_number((int16_t)b),
                      zxv_number((int16_t)c), zxv_number((int16_t)d)));
}

static zx_value shape_lerp(zx_value result, zx_value from, zx_value to,
                           float fraction) {
  zxv_method1(result, "set", from);
  return zxv_method2(result, "lerp", to, zxv_number(fraction));
}

static void shape_patch(zx_value target, zx_value args) {
  int count = zxv_length(args), nu = u_int(args, count - 2),
      nv = u_int(args, count - 1);
  if (nu < 1 || nv < 1) {
    zx_value msg = zxv_concat(zxv_string("divisionsU and divisionV must be > 0, u,v: "),
                              zxv_to_string(zxv_number(nu)));
    msg = zxv_concat(zxv_concat(msg, zxv_string(", ")), zxv_to_string(zxv_number(nv)));
    zxv_throw(zxv_record("name", zxv_string("GdxRuntimeException"), "message", msg));
  }
  zx_value corners[4];
  zx_value normal = count == 17 ? builder_point(args, 12, 3) : u_at(args, 4);
  for (int i = 0; i < 4; i++) {
    zx_value point = count == 17 ? builder_point(args, 3 * i, 3) : u_at(args, i);
    corners[i] =
        count == 6 ? point
                   : shape_set(shape_corner(i), point, normal, i == 1 || i == 2, i < 2);
  }
  zxv_method1(target, "ensureVertices", zxv_number(gdx_i32((1.0 + nu) * (1.0 + nv))));
  zxv_method1(target, "ensureRectangleIndices", zxv_number(gdx_i32((double)nu * nv)));
  zx_value a = shape_corner(SHAPE_FIRST), b = shape_corner(SHAPE_LAST),
           v = shape_corner(SHAPE_VERTEX);
  for (int x = 0; x <= nu; x++) {
    shape_lerp(a, corners[0], corners[1], (float)x / nu);
    shape_lerp(b, corners[3], corners[2], (float)x / nu);
    for (int y = 0; y <= nv; y++) {
      int id = zxv_as_number(
          zxv_method1(target, "vertex", shape_lerp(v, a, b, (float)y / nv)));
      if (x && y) {
        shape_quad(target, id - nv - 2, id - 1, id, id - nv - 1);
      }
    }
  }
}

static void shape_box_indexed(zx_value target, zx_value points[], int info) {
  zxv_method1(target, "ensureVertices", zxv_number(8));
  static const int order[] = {0, 2, 3, 1, 4, 6, 7, 5};
  zx_value ids[8];
  for (int i = 0; i < 8; i++) {
    int at = order[i];
    zx_value v = points[at];
    if (!info) {
      zx_value item = vertex_info_new(zxv_null(), zxv_array());
      v = zxv_method1(item, "setPos", v);
    }
    ids[at] = zxv_method1(target, "vertex", v);
  }
  int primitive = zxv_as_number(zxv_method0(target, "getPrimitiveType"));
  int faces = primitive == 0 || primitive == 1 ? 2 : 6;
  shape_send(target, primitive == 1 ? "ensureIndices" : "ensureRectangleIndices",
             zxv_list(zxv_number(primitive == 1 ? 24 : faces)));
  static const int quads[] = {0, 2, 3, 1, 6, 4, 5, 7, 0, 1, 5, 4,
                              6, 7, 3, 2, 6, 2, 0, 4, 3, 7, 5, 1};
  for (int i = 0; i < faces; i++) {
    zx_value args = zxv_array();
    for (int j = 0; j < 4; j++) {
      u_push(args, ids[quads[4 * i + j]]);
    }
    shape_send(target, "rect", args);
  }
  if (primitive == 1) {
    shape_send(
        target, "index",
        zxv_list(ids[0], ids[4], ids[1], ids[5], ids[3], ids[7], ids[2], ids[6]));
  }
}

static void shape_box(zx_value target, zx_value args) {
  int count = zxv_length(args);
  zx_value first = u_at(args, 0), points[8];
  if (count == 1 && u_is_function(u_get(first, "getCorner000"))) {
    static const char *const get[] = {"getCorner000", "getCorner010", "getCorner100",
                                      "getCorner110", "getCorner001", "getCorner011",
                                      "getCorner101", "getCorner111"};
    zx_value corners = zxv_array();
    for (int i = 0; i < 8; i++) {
      u_push(corners, shape_send(first, get[i], zxv_list(model_vec3())));
    }
    shape_send(target, "box", corners);
    return;
  }
  for (int i = 0; i < 8; i++) {
    if (count == 8) {
      points[i] = u_at(args, i);
      continue;
    }
    float x = i & 2 ? 0.5f : -0.5f, y = i & 1 ? 0.5f : -0.5f, z = i & 4 ? 0.5f : -0.5f;
    if (count == 1) {
      points[i] = zxv_method1(shape_xyz(x, y, z), "mul", first);
    } else {
      x *= (float)u_at_number(args, count - 3);
      y *= (float)u_at_number(args, count - 2);
      z *= (float)u_at_number(args, count - 1);
      if (count == 6) {
        x += (float)u_at_number(args, 0);
        y += (float)u_at_number(args, 1);
        z += (float)u_at_number(args, 2);
      }
      points[i] = shape_xyz(x, y, z);
    }
  }
  int info = !u_is_undefined(u_get(points[0], "hasPosition"));
  if (info || !((int)zxv_as_number(
                    zxv_method0(zxv_method0(target, "getAttributes"), "getMask")) &
                (8 | 16 | 128 | 256))) {
    shape_box_indexed(target, points, info);
    return;
  }
  zxv_method1(target, "ensureVertices", zxv_number(24));
  zxv_method1(target, "ensureRectangleIndices", zxv_number(6));
  static const int faces[] = {0, 1, 3, 2, 5, 4, 6, 7, 4, 0, 2, 6,
                              1, 5, 7, 3, 4, 5, 1, 0, 2, 3, 7, 6};
  static const int across[] = {4, 1, 2};
  for (int axis = 0; axis < 3; axis++) {
    int bit = across[axis];
    zx_value norm = shape_lerp(model_vec3(), points[0], points[7 - bit], 0.5f);
    zxv_method1(norm, "sub", shape_lerp(model_vec3(), points[bit], points[7], 0.5f));
    zxv_method0(norm, "nor");
    for (int side = 0; side < 2; side++) {
      if (side) {
        zxv_method1(norm, "scl", zxv_number(-1));
      }
      int k = axis * 8 + side * 4;
      shape_send(target, "rect",
                 zxv_list(points[faces[k]], points[faces[k + 1]], points[faces[k + 2]],
                          points[faces[k + 3]], norm));
    }
  }
}

static void shape_sphere(zx_value target, zx_value args) {
  int first = !zxv_is_number(u_at(args, 0)), angles = zxv_length(args) > first + 5;
  zx_value transform = first ? u_at(args, 0) : model_matrix(),
           normal = zxv_call0(zxv_import("./math.c", "Matrix3"));
  zxv_method1(normal, "set", transform);
  float x = (float)u_at_number(args, first) * 0.5f,
        y = (float)u_at_number(args, first + 1) * 0.5f,
        z = (float)u_at_number(args, first + 2) * 0.5f;
  int nu = u_int(args, first + 3), nv = u_int(args, first + 4);
  float a = angles ? u_at_number(args, first + 5) : 0,
        b = angles ? u_at_number(args, first + 6) : 360,
        c = angles ? u_at_number(args, first + 7) : 0,
        d = angles ? u_at_number(args, first + 8) : 180;
  float rad = GDX_PI / 180.0f, du = rad * (b - a) / nu, dv = rad * (d - c) / nv;
  int top = fabs(c) <= 0.000001f, bottom = fabs(d - 180.0f) <= 0.000001f;
  zxv_method1(target, "ensureVertices", zxv_number(gdx_i32((1.0 + nu) * (1.0 + nv))));
  zxv_method1(target, "ensureRectangleIndices", zxv_number(nu));
  zx_value previous = zxv_array();
  for (int iv = 0; iv <= nv; iv++) {
    float theta = rad * c + dv * iv, t = gdx_sin(theta, 0, 0),
          h = gdx_sin(theta, 0, 1) * y;
    zx_value row = zxv_array();
    for (int iu = 0; iu <= nu; iu++) {
      float phi = rad * a + du * iu;
      float tex =
          1 - (1.0f / nu) * ((iv == 0 && top) || (iv == nv && bottom) ? iu - 0.5f : iu);
      zx_value pos =
          shape_xyz(gdx_sin(phi, 0, 1) * x * t, h, gdx_sin(phi, 0, 0) * z * t);
      zx_value nor = zxv_method0(pos, "cpy");
      zxv_method1(nor, "mul", normal);
      zxv_method0(nor, "nor");
      zxv_method1(pos, "mul", transform);
      zx_value id =
          zxv_method1(target, "vertex", shape_info(pos, nor, tex, (1.0f / nv) * iv));
      if (iv && iu) {
        zx_value left = u_at(row, iu - 1), above = u_at(previous, iu),
                 diagonal = u_at(previous, iu - 1);
        if (iv == 1 && top) {
          zxv_method3(target, "triangle", id, left, above);
        } else if (iv == nv && bottom) {
          zxv_method3(target, "triangle", id, diagonal, above);
        } else {
          shape_send(target, "rect", zxv_list(id, left, diagonal, above));
        }
      }
      u_push(row, id);
    }
    previous = row;
  }
}

#include "mesh_round.h"

enum {
  SHAPE_PATCH,
  SHAPE_BOX,
  SHAPE_SPHERE,
  SHAPE_ELLIPSE,
  SHAPE_CYLINDER,
  SHAPE_CONE,
  SHAPE_CAPSULE,
  SHAPE_ARROW
};

static zx_value shape_build(zx_value binding, zx_value args) {
  int op = u_int(binding, 1);
  zx_value target = u_at(binding, 0);
  if (u_is_null(target)) {
    target = u_at(args, 0);
    args = zxv_method1(args, "slice", zxv_number(1));
  }
  if (u_is_null(target)) {
    record_null();
  }
  if (op == SHAPE_PATCH) {
    shape_patch(target, args);
  } else if (op == SHAPE_BOX) {
    shape_box(target, args);
  } else if (op == SHAPE_ELLIPSE) {
    shape_ellipse(target, args);
  } else if (op == SHAPE_CYLINDER || op == SHAPE_CONE) {
    shape_frustum(target, args, op == SHAPE_CONE);
  } else if (op == SHAPE_CAPSULE) {
    shape_capsule(target, args);
  } else if (op == SHAPE_ARROW) {
    shape_arrow(target, args);
  } else {
    shape_sphere(target, args);
  }
  return zxv_undefined();
}

static zx_value shape_new(zx_value name, zx_value args) {
  zx_value self = zxv_object();
  gdx_implement(self, BUILDER_PACKAGE "shapebuilders.BaseShapeBuilder");
  zxv_set(self, gdx_marker(name), zxv_boolean(1));
  u_set(self, "__gdxConcreteClass", name);
  return self;
}

static zx_value shape_class(int op, const char *name) {
  zx_value type = zxv_bind(shape_new, zxv_string(name));
  u_set(type, "build", u_bind(shape_build, zxv_null(), op, 0));
  return type;
}
#endif
