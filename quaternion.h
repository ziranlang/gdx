#ifndef GDX_QUATERNION_H
#define GDX_QUATERNION_H
#include "axis_rotation.h"
#include "float_text.h"

/* Keep libGDX's single precision boundaries, including the tolerance on the
 * squared length and its wrap of negative whole turns to positive 2 pi. */
static ZxQuatf quat_read(zx_value value) {
  if (u_is_null(value)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  return (ZxQuatf){u_num(value, "x"), u_num(value, "y"), u_num(value, "z"),
                   u_num(value, "w")};
}

static ZxQuatf quat_args(zx_value args, int index) {
  if (!zxv_is_number(u_at(args, index))) {
    return quat_read(u_at(args, index));
  }
  return (ZxQuatf){u_at_number(args, index), u_at_number(args, index + 1),
                   u_at_number(args, index + 2), u_at_number(args, index + 3)};
}

static zx_value quat_store(zx_value self, ZxQuatf q) {
  u_number(self, "x", q.x);
  u_number(self, "y", q.y);
  u_number(self, "z", q.z);
  u_number(self, "w", q.w);
  return self;
}

static ZxQuatf quat_axis(zx_value args, int radians) {
  ZxQuatf a = quat_args(args, 0);
  float angle = u_is_object(u_at(args, 0)) ? u_at_number(args, 1) : a.w;
  return quat_rotation(a, radians ? angle : angle * (GDX_PI / 180));
}

static ZxQuatf quat_euler(zx_value args, int radians) {
  float scale = radians ? 1.0f : GDX_PI / 180;
  float yaw = (float)u_at_number(args, 0) * scale / 2;
  float pitch = (float)u_at_number(args, 1) * scale / 2;
  float roll = (float)u_at_number(args, 2) * scale / 2;
  float sy = sin(yaw), cy = cos(yaw), sp = sin(pitch), cp = cos(pitch), sr = sin(roll),
        cr = cos(roll);
  return (ZxQuatf){cy * sp * cr + sy * cp * sr, sy * cp * cr - cy * sp * sr,
                   cy * cp * sr - sy * sp * cr, cy * cp * cr + sy * sp * sr};
}

static void quat_matrix(zx_value dst, ZxQuatf q) {
  if (u_is_null(dst)) {
    zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
  }
  ZxMat3f m = zx_quatf_matrix(q);
  /* A short destination sees the writes preceding the first invalid index. */
  for (int row = 0; row < 4; ++row) {
    for (int col = 0; col < 4; ++col) {
      int index = row + 4 * col;
      if (index >= zxv_length(dst)) {
        zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
      }
      float value = row < 3 && col < 3 ? m.v[row + 3 * col] : row == col;
      zxv_set(dst, zxv_number(index), zxv_number(value));
    }
  }
}

enum {
  Q_SET,
  Q_COPY,
  Q_IDT,
  Q_IS_IDENTITY,
  Q_NOR,
  Q_CONJUGATE,
  Q_AXIS,
  Q_AXIS_RAD,
  Q_EULER,
  Q_EULER_RAD,
  Q_MUL,
  Q_MUL_LEFT,
  Q_ADD,
  Q_LEN,
  Q_LEN2,
  Q_DOT,
  Q_TRANSFORM,
  Q_MATRIX,
  Q_EQUALS,
  Q_HASH,
  Q_POLE,
  Q_YAW,
  Q_YAW_RAD,
  Q_PITCH,
  Q_PITCH_RAD,
  Q_ROLL,
  Q_ROLL_RAD,
  Q_ANGLE,
  Q_ANGLE_RAD,
  Q_AXIS_ANGLE,
  Q_AXIS_ANGLE_RAD,
  Q_CROSS,
  Q_EXP,
  Q_SLERP,
  Q_TWIST,
  Q_AROUND,
  Q_AROUND_RAD,
  Q_AXES,
  Q_FROM_MATRIX,
  Q_TEXT
};

static zx_value quat_new(zx_value context, zx_value args);

static zx_value quat_angles(zx_value self, ZxQuatf q, int op, zx_value axis) {
  float test = q.y * q.x + q.z * q.w;
  int pole = test > .499f ? 1 : test < -.499f ? -1 : 0;
  float angle;
  if (op == Q_POLE) {
    return zxv_number(pole);
  }
  if (op == Q_YAW || op == Q_YAW_RAD) {
    angle = pole ? 0
                 : gdx_atan2(2 * (q.y * q.w + q.x * q.z),
                             1 - 2 * (q.y * q.y + q.x * q.x), 0, 0);
  } else if (op == Q_PITCH || op == Q_PITCH_RAD) {
    float v = 2 * (q.w * q.x - q.z * q.y);
    angle = pole ? pole * GDX_PI / 2 : asin(v < -1 ? -1 : v > 1 ? 1 : v);
  } else if (op == Q_ROLL || op == Q_ROLL_RAD) {
    angle = pole ? pole * 2 * gdx_atan2(q.y, q.w, 0, 0)
                 : gdx_atan2(2 * test, 1 - 2 * (q.x * q.x + q.z * q.z), 0, 0);
  } else {
    if (op == Q_AXIS_ANGLE || op == Q_AXIS_ANGLE_RAD) {
      if (q.w > 1) {
        q = quat_unit(q);
        quat_store(self, q);
      }
      double s = sqrt(1 - q.w * q.w);
      if (s < .000001f) {
        s = 1;
      }
      u_number(axis, "x", (float)(q.x / s));
      u_number(axis, "y", (float)(q.y / s));
      u_number(axis, "z", (float)(q.z / s));
    } else if (q.w > 1) {
      q.w /= (float)sqrt(zx_quatf_dot(q, q));
    }
    angle = 2 * acos(q.w);
  }
  int degrees = op == Q_YAW || op == Q_PITCH || op == Q_ROLL || op == Q_ANGLE ||
                op == Q_AXIS_ANGLE;
  return zxv_number(degrees ? angle * (180 / GDX_PI) : angle);
}

/* The libGDX two-pose overload does a linear blend near parallel inputs.
 * The array overloads raise each entry to its weight and multiply in order. */
static ZxQuatf quat_power(ZxQuatf q, float alpha) {
  float norm = sqrt(zx_quatf_dot(q, q));
  float magnitude = pow(norm, alpha), theta = acos(q.w / norm);
  float coefficient = fabs(theta) < .001
                          ? magnitude * alpha / norm
                          : magnitude * sin(alpha * theta) / (norm * sin(theta));
  return quat_unit((ZxQuatf){q.x * coefficient, q.y * coefficient, q.z * coefficient,
                             magnitude * cos(alpha * theta)});
}

static ZxQuatf quat_slerp(ZxQuatf q, ZxQuatf end, float b) {
  float dot = zx_quatf_dot(q, end), magnitude = fabs(dot);
  float a = 1 - b;
  if (1 - magnitude > 0.1) {
    float angle = acos(magnitude), inv = 1.0f / (float)sin(angle);
    a = (float)sin(a * angle) * inv;
    b = (float)sin(b * angle) * inv;
  }
  if (dot < 0) {
    b = -b;
  }
  return (ZxQuatf){a * q.x + b * end.x, a * q.y + b * end.y, a * q.z + b * end.z,
                   a * q.w + b * end.w};
}

static zx_value quat_blend(zx_value self, ZxQuatf q, zx_value other, zx_value weight) {
  if (zxv_is_array(other)) {
    int size = zxv_length(other), weighted = !u_is_undefined(weight);
    if (!size) {
      zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
    }
    for (int i = 0; i < size; ++i) {
      ZxQuatf value = quat_read(u_at(other, i));
      if (!i) {
        quat_store(self, value);
      }
      if (weighted && u_is_null(weight)) {
        zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
      }
      if (weighted && i >= zxv_length(weight)) {
        zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
      }
      float exponent = weighted ? u_at_number(weight, i) : 1.0f / size;
      ZxQuatf term = quat_power(value, exponent);
      q = i ? zx_quatf_product(q, term) : term;
      /* A later array entry may itself refer to the receiver. */
      quat_store(self, q);
    }
    return quat_store(self, quat_unit(q));
  }
  return quat_store(self, quat_slerp(q, quat_read(other), u_value_number(weight)));
}

static zx_value quat_project(zx_value self, ZxQuatf q, zx_value args, int op) {
  ZxQuatf axis = quat_args(args, 0);
  float d = q.x * axis.x + q.y * axis.y + q.z * axis.z;
  ZxQuatf t = {axis.x * d, axis.y * d, axis.z * d, q.w};
  if (op == Q_TWIST) {
    int index = u_is_object(u_at(args, 0)) ? 1 : 3;
    zx_value swing = u_at(args, index), twist = u_at(args, index + 1);
    t = quat_unit(t);
    if (d < 0) {
      t = (ZxQuatf){-t.x, -t.y, -t.z, -t.w};
    }
    quat_store(twist, t);
    ZxQuatf inv = zx_quatf_conjugate(t);
    quat_store(swing, inv);
    quat_store(swing, zx_quatf_product(quat_read(self), inv));
    return zxv_undefined();
  }
  float n = zx_quatf_dot(t, t);
  if (fabs(n) <= .000001f) {
    return zxv_number(0);
  }
  float ratio = (d < 0 ? -q.w : q.w) / sqrt(n);
  float angle = 2 * acos(ratio < -1 ? -1 : ratio > 1 ? 1 : ratio);
  return zxv_number(op == Q_AROUND ? angle * (180 / GDX_PI) : angle);
}

static ZxQuatf quat_basis(ZxMat3f m, int normalize) {
  /* libGDX normalizes each input row independently. A zero row retains the
   * resulting NaN, as on the JVM. */
  if (normalize) {
    for (int i = 0; i < 3; ++i) {
      float x = m.v[i], y = m.v[i + 3], z = m.v[i + 6];
      float inv = 1.0f / (float)sqrt(x * x + y * y + z * z);
      m.v[i] *= inv;
      m.v[i + 3] *= inv;
      m.v[i + 6] *= inv;
    }
  }
  return zx_quatf_from_matrix(m);
}

static ZxQuatf quat_cross(zx_value args) {
  ZxQuatf a = quat_args(args, 0),
          b = quat_args(args, u_is_object(u_at(args, 0)) ? 1 : 3);
  float d = a.x * b.x + a.y * b.y + a.z * b.z;
  ZxQuatf axis = {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x,
                  0};
  return quat_rotation(axis, acos(d < -1 ? -1 : d > 1 ? 1 : d));
}

static zx_value quat_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), is_static = u_int(binding, 2);
  ZxQuatf q = is_static ? quat_args(args, 0) : quat_read(self);
  switch (op) {
  case Q_TEXT: {
    zx_value text = zxv_concat(zxv_string("["), gdx_float_text(q.x));
    text = zxv_concat(text, zxv_concat(zxv_string("|"), gdx_float_text(q.y)));
    text = zxv_concat(text, zxv_concat(zxv_string("|"), gdx_float_text(q.z)));
    text = zxv_concat(text, zxv_concat(zxv_string("|"), gdx_float_text(q.w)));
    return zxv_concat(text, zxv_string("]"));
  }
  case Q_AXES: {
    int offset = zxv_is_number(first) ? 0 : 1;
    ZxMat3f m;
    for (int row = 0; row < 3; ++row) {
      for (int col = 0; col < 3; ++col) {
        m.v[3 * col + row] = u_at_number(args, offset + 3 * row + col);
      }
    }
    return quat_store(self, quat_basis(m, offset && zxv_truth(first)));
  }
  case Q_FROM_MATRIX: {
    int flag = !u_is_object(first);
    zx_value matrix = flag ? u_at(args, 1) : first;
    zx_value values = u_get(matrix, "val");
    ZxMat3f m = gdx_is_matrix4(matrix) ? gdx_mat4_basis(values) : gdx_mat3_read(values);
    return quat_store(self, quat_basis(m, flag && zxv_truth(first)));
  }
  case Q_CROSS:
    return quat_store(self, quat_cross(args));
  case Q_EXP:
    return quat_store(self, quat_power(q, u_value_number(first)));
  case Q_SLERP:
    return quat_blend(self, q, first, u_at(args, 1));
  case Q_TWIST:
  case Q_AROUND:
  case Q_AROUND_RAD:
    return quat_project(self, q, args, op);
  case Q_SET:
    return quat_store(self, u_is_object(first) && zxv_is_number(u_at(args, 1))
                                ? quat_axis(args, 0)
                                : quat_args(args, 0));
  case Q_COPY:
    return quat_store(quat_new(zxv_undefined(), zxv_array()), q);
  case Q_IDT:
    return quat_store(self, (ZxQuatf){0, 0, 0, 1});
  case Q_IS_IDENTITY: {
    float tol = u_is_undefined(first) ? .000001f : u_value_number(first);
    return zxv_boolean(fabs(q.x) <= tol && fabs(q.y) <= tol && fabs(q.z) <= tol &&
                       fabs(q.w - 1) <= tol);
  }
  case Q_NOR:
    return quat_store(self, quat_unit(q));
  case Q_CONJUGATE:
    return quat_store(self, zx_quatf_conjugate(q));
  case Q_AXIS:
  case Q_AXIS_RAD:
    return quat_store(self, quat_axis(args, op == Q_AXIS_RAD));
  case Q_EULER:
  case Q_EULER_RAD:
    return quat_store(self, quat_euler(args, op == Q_EULER_RAD));
  case Q_MUL:
    if (zxv_is_number(first) && u_is_undefined(u_at(args, 1))) {
      float s = u_value_number(first);
      return quat_store(self, (ZxQuatf){q.x * s, q.y * s, q.z * s, q.w * s});
    }
    return quat_store(self, zx_quatf_product(q, quat_args(args, 0)));
  case Q_MUL_LEFT:
    return quat_store(self, zx_quatf_product(quat_args(args, 0), q));
  case Q_ADD: {
    ZxQuatf r = quat_args(args, 0);
    return quat_store(self, (ZxQuatf){q.x + r.x, q.y + r.y, q.z + r.z, q.w + r.w});
  }
  case Q_LEN:
    return zxv_number((float)sqrt(zx_quatf_dot(q, q)));
  case Q_LEN2:
    return zxv_number(zx_quatf_dot(q, q));
  case Q_DOT:
    return zxv_number(zx_quatf_dot(q, quat_args(args, is_static ? 4 : 0)));
  case Q_TRANSFORM: {
    ZxQuatf p =
        zx_quatf_transform(q, u_num(first, "x"), u_num(first, "y"), u_num(first, "z"));
    u_number(first, "x", p.x);
    u_number(first, "y", p.y);
    u_number(first, "z", p.z);
    return first;
  }
  case Q_MATRIX:
    quat_matrix(first, q);
    return zxv_undefined();
  case Q_HASH: {
    uint32_t h = 31u + gdx_float_bits(q.w);
    h = 31u * h + gdx_float_bits(q.x);
    h = 31u * h + gdx_float_bits(q.y);
    return zxv_number(gdx_i32(31u * h + gdx_float_bits(q.z)));
  }
  case Q_EQUALS: {
    if (!gdx_is_quaternion(first)) {
      return zxv_boolean(0);
    }
    ZxQuatf b = quat_read(first);
    return zxv_boolean(gdx_float_bits(q.x) == gdx_float_bits(b.x) &&
                       gdx_float_bits(q.y) == gdx_float_bits(b.y) &&
                       gdx_float_bits(q.z) == gdx_float_bits(b.z) &&
                       gdx_float_bits(q.w) == gdx_float_bits(b.w));
  }
  default:
    return quat_angles(self, q, op, first);
  }
}

static zx_value quat_new(zx_value context, zx_value args) {
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"set",
                                        "cpy",
                                        "idt",
                                        "isIdentity",
                                        "nor",
                                        "conjugate",
                                        "setFromAxis",
                                        "setFromAxisRad",
                                        "setEulerAngles",
                                        "setEulerAnglesRad",
                                        "mul",
                                        "mulLeft",
                                        "add",
                                        "len",
                                        "len2",
                                        "dot",
                                        "transform",
                                        "toMatrix",
                                        "equals",
                                        "hashCode",
                                        "getGimbalPole",
                                        "getYaw",
                                        "getYawRad",
                                        "getPitch",
                                        "getPitchRad",
                                        "getRoll",
                                        "getRollRad",
                                        "getAngle",
                                        "getAngleRad",
                                        "getAxisAngle",
                                        "getAxisAngleRad",
                                        "setFromCross",
                                        "exp",
                                        "slerp",
                                        "getSwingTwist",
                                        "getAngleAround",
                                        "getAngleAroundRad",
                                        "setFromAxes",
                                        "setFromMatrix",
                                        "toString"};
    u_set(methods, "[[java:com.badlogic.gdx.math.Quaternion]]", zxv_boolean(1));
    for (int i = 0; i <= Q_TEXT; ++i) {
      gdx_share(methods, names[i], quat_method, i, 0);
    }
    gdx_share_number(methods, "x", GDX_FLOAT);
    gdx_share_number(methods, "y", GDX_FLOAT);
    gdx_share_number(methods, "z", GDX_FLOAT);
    gdx_share_number(methods, "w", GDX_FLOAT);
    gdx_identify(methods, "com.badlogic.gdx.math.Quaternion");
  }

  zx_value zero = zxv_number(0),
           self = zxv_record("x", zero, "y", zero, "z", zero, "w", zxv_number(1));
  zxv_set_prototype(self, methods);

  return u_is_undefined(u_at(args, 0)) ? self : gdx_invoke(self, "set", args);
}

static zx_value quat_constructor(void) {
  zx_value ctor = zxv_bind(quat_new, zxv_undefined());
  u_set(ctor, "len", u_bind(quat_method, zxv_undefined(), Q_LEN, 1));
  u_set(ctor, "len2", u_bind(quat_method, zxv_undefined(), Q_LEN2, 1));
  u_set(ctor, "dot", u_bind(quat_method, zxv_undefined(), Q_DOT, 1));
  return ctor;
}
#endif
