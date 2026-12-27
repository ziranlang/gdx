#ifndef GDX_AXIS_ROTATION_H
#define GDX_AXIS_ROTATION_H
#include "angles.h"
#include "../math/ziran_quaternion.h"

static ZxQuatf quat_unit(ZxQuatf q) {
  float n = zx_quatf_dot(q, q);
  if (n != 0 && !(fabs(n - 1) <= 0.000001f)) {
    float length = sqrt(n);
    return (ZxQuatf){q.x / length, q.y / length, q.z / length, q.w / length};
  }
  return q;
}

static ZxQuatf quat_rotation(ZxQuatf a, float angle) {
  float length = sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
  if (!length) {
    return (ZxQuatf){0, 0, 0, 1};
  }
  float inv = 1.0f / length;
  float turn = GDX_PI * 2;
  float wrapped =
      angle < 0 ? turn - (float)fmod(-angle, turn) : (float)fmod(angle, turn);
  float s = sin(wrapped / 2);
  return quat_unit(
      (ZxQuatf){inv * a.x * s, inv * a.y * s, inv * a.z * s, cos(wrapped / 2)});
}

#endif
