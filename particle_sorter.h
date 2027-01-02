#ifndef GDX_PARTICLE_SORTER_H
#define GDX_PARTICLE_SORTER_H

/* ParticleSorter of libGDX 1.14.2 (Apache-2.0), and the render data that it reads. */
#define SORTER PARTICLES "ParticleSorter"

enum { PS_CAPACITY, PS_SORT, PS_CAMERA, PS_QSORT };

static void sorter_reserve(zx_value self, int distance, int capacity) {
  if (zxv_as_number(u_get(self, "__capacity")) >= capacity) {
    return;
  }
  u_number(self, "__capacity", capacity);
  zx_value indices = zxv_array();
  for (int i = 0; i < capacity; i++) {
    u_push(indices, zxv_number(distance ? 0 : i));
  }
  u_set(self, "__indices", indices);
  if (distance) {
    u_set(self, "__distances", channel_storage(CH_FLOAT, capacity, zxv_null()));
    u_set(self, "__offsets", channel_storage(CH_INT, capacity, zxv_null()));
  }
}

static void sorter_swap(zx_value list, int a, int b) {
  zx_value held = u_at(list, a);
  zxv_set(list, zxv_number(a), u_at(list, b));
  zxv_set(list, zxv_number(b), held);
}

static void sorter_quick(zx_value distances, zx_value indices, int from, int to) {
  while (from < to) {
    if (from < 0 || to >= zxv_length(distances)) {
      px_throw("ArrayIndexOutOfBoundsException", zxv_null());
    }
    if (to - from <= 8) {
      for (int i = from; i <= to; i++) {
        for (int j = i;
             j > from && u_at_number(distances, j - 1) > u_at_number(distances, j);
             j--) {
          sorter_swap(distances, j, j - 1);
          sorter_swap(indices, j, j - 1);
        }
      }
      return;
    }
    double pivot = u_at_number(distances, from);
    int next = from + 1;
    for (int j = next; j <= to; j++) {
      if (pivot > u_at_number(distances, j)) {
        if (j > next) {
          sorter_swap(distances, j, next);
          sorter_swap(indices, j, next);
        }
        next++;
      }
    }
    sorter_swap(distances, from, next - 1);
    sorter_swap(indices, from, next - 1);
    sorter_quick(distances, indices, from, next - 2);
    from = next;
  }
}

static zx_value sorter_sort(zx_value self, zx_value list) {
  zx_value view = u_get(u_get(u_get(self, "camera"), "view"), "val"),
           distances = u_get(self, "__distances"), indices = u_get(self, "__indices"),
           offsets = u_get(self, "__offsets");
  float x = u_at_number(view, 2), y = u_at_number(view, 6), z = u_at_number(view, 10);
  int count = 0;
  for (int i = 0; i < u_num(list, "size"); i++) {
    zx_value entry = u_at(u_get(list, "items"), i),
             channel = u_get(entry, "positionChannel"), data = u_get(channel, "data");
    int size = u_num(u_get(u_get(entry, "controller"), "particles"), "size"),
        stride = u_num(channel, "strideSize");
    for (int k = 0; k < size; k++, count++) {
      int at = k * stride;
      channel_check(distances, count);
      channel_check(data, at + 2);
      float a = x * (float)u_at_number(data, at),
            b = y * (float)u_at_number(data, at + 1),
            c = z * (float)u_at_number(data, at + 2);
      zxv_set(distances, zxv_number(count), zxv_number((float)((float)(a + b) + c)));
      zxv_set(indices, zxv_number(count), zxv_number(count));
    }
  }
  sorter_quick(distances, indices, 0, count - 1);
  for (int i = 0; i < count; i++) {
    zxv_set(offsets, u_at(indices, i), zxv_number(i));
  }
  return u_is_undefined(offsets) ? zxv_null() : offsets;
}

static zx_value sorter_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), distance = u_int(binding, 2);
  switch (op) {
  case PS_CAPACITY:
    sorter_reserve(self, distance, u_int(args, 0));
    break;
  case PS_SORT:
    return distance ? sorter_sort(self, u_at(args, 0)) : u_get(self, "__indices");
  case PS_CAMERA:
    u_set(self, "camera", u_at(args, 0));
    break;
  case PS_QSORT:
    sorter_quick(u_get(self, "__distances"), u_get(self, "__indices"), u_int(args, 0),
                 u_int(args, 1));
    break;
  }
  return zxv_undefined();
}

static zx_value sorter_new(zx_value distance, zx_value args) {
  zx_value self = zxv_record("camera", zxv_null(), "__capacity", zxv_number(0),
                             "__indices", zxv_null());

  int far = zxv_as_number(distance);
  zx_value methods;
  if (gdx_class(self, "sorter", far, &methods)) {
    static const char *const names[] = {"ensureCapacity", "sort", "setCamera", "qsort"};
    for (int i = 0; i < u_count(names) - !far; i++) {
      gdx_share(methods, names[i], sorter_method, i, far);
    }
    gdx_implement(methods, SORTER);
    gdx_identify(methods, far ? SORTER ".Distance" : SORTER ".None");
  }

  return self;
}

static zx_value sorter_class(void) {
  zx_value type = gdx_register(zxv_object(), SORTER, GDX_DEFAULT_CTOR, NULL);
  u_set(type, "None",
        gdx_register(zxv_bind(sorter_new, zxv_number(0)), SORTER ".None",
                     GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, SORTER));
  u_set(type, "Distance",
        gdx_register(zxv_bind(sorter_new, zxv_number(1)), SORTER ".Distance",
                     GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR, SORTER));
  return type;
}

#define RENDERERS PARTICLES "renderers."

static zx_value render_data_new(zx_value kind, zx_value args) {
  static const char *const classes[] = {RENDERERS "ParticleControllerRenderData",
                                        RENDERERS "BillboardControllerRenderData",
                                        RENDERERS "PointSpriteControllerRenderData",
                                        RENDERERS "ModelInstanceControllerRenderData"};
  int which = zxv_as_number(kind);
  zx_value self = zxv_record("controller", zxv_null(), "positionChannel", zxv_null(),
                             "colorChannel", zxv_null(), "scaleChannel", zxv_null(),
                             "rotationChannel", zxv_null());
  u_set(self, which == 3 ? "modelInstanceChannel" : "regionChannel", zxv_null());
  gdx_implement(self, classes[0]);
  return gdx_identify(self, classes[which]);
}

static zx_value render_data_class(int kind, const char *name) {
  return gdx_register(zxv_bind(render_data_new, zxv_number(kind)), name,
                      kind ? GDX_DEFAULT_CTOR : 0,
                      kind ? RENDERERS "ParticleControllerRenderData" : NULL);
}
#endif
