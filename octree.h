#ifndef GDX_OCTREE_H
#define GDX_OCTREE_H

/* libGDX 1.14.2 Octree (Apache-2.0). A collider decides what lies in a node,
 * so an object can be in several children and results are sets. */
#define OCTREE_NAME "com.badlogic.gdx.math.Octree"

enum { SHAPE_BOX, SHAPE_FRUSTUM, SHAPE_RAY, SHAPES };

typedef struct {
  zx_value tree, collider, calls;
  int limit;
} OctreeUse;

static OctreeUse octree_use(zx_value tree) {
  return (OctreeUse){tree, u_get(tree, "__collider"), u_get(tree, "__calls"),
                     (int)u_num(tree, "__limit")};
}

/* A Java class keeps each overload under its name and parameter types, such as
 * intersects$$Ray$$Tile. Other languages have one method for all shapes. */
static zx_value octree_calls(zx_value collider) {
  const char *prefix[] = {"intersects$$BoundingBox$$", "intersects$$Frustum$$",
                          "intersects$$Ray$$"};
  zx_value one = u_get(collider, "intersects"), calls = zxv_array();
  for (int i = 0; i < SHAPES; i++) {
    zx_value call = one, type = collider;
    while (!u_is_function(call) && !u_is_null(type)) {
      zx_value keys = zxv_keys(type);
      for (int k = 0; k < zxv_length(keys); k++) {
        if (zxv_truth(
                zxv_method1(u_at(keys, k), "startsWith", zxv_string(prefix[i])))) {
          call = zxv_get(collider, u_at(keys, k));
          break;
        }
      }
      type = zxv_get_prototype(type);
    }
    u_push(calls, call);
  }
  return calls;
}

static zx_value octree_hits(OctreeUse *use, int kind, zx_value shape, zx_value object) {
  return zxv_call_receiver(u_at(use->calls, kind), use->collider,
                           zxv_list(shape, object));
}

static zx_value octree_node(ZxMathVec3 lo, ZxMathVec3 hi, int level) {
  zx_value bounds =
      bounds_new(zxv_undefined(), zxv_list(v3_new_value(lo), v3_new_value(hi)));
  return zxv_record("bounds", bounds, "level", zxv_number(level), "items", zxv_array(),
                    "children", zxv_null());
}

static void octree_add(OctreeUse *use, zx_value node, zx_value object);

static void octree_add_children(OctreeUse *use, zx_value children, zx_value object) {
  for (int i = 0; i < 8; i++) {
    octree_add(use, u_at(children, i), object);
  }
}

static void octree_split(OctreeUse *use, zx_value node) {
  /* Upper half first, then around y, as upstream numbers the children. */
  static const int corners[8][3] = {{0, 1, 1}, {1, 1, 1}, {1, 1, 0}, {0, 1, 0},
                                    {0, 0, 1}, {1, 0, 1}, {1, 0, 0}, {0, 0, 0}};
  zx_value bounds = u_get(node, "bounds"), items = u_get(node, "items"),
           children = zxv_array();
  ZxMathVec3 lo = v3_coords(u_get(bounds, "min")), hi = v3_coords(u_get(bounds, "max"));
  float mx = (float)hi.x + (float)lo.x, my = (float)hi.y + (float)lo.y,
        mz = (float)hi.z + (float)lo.z;
  mx *= .5f;
  my *= .5f;
  mz *= .5f;
  for (int i = 0; i < 8; i++) {
    const int *c = corners[i];
    ZxMathVec3 a = zx_vec3(c[0] ? mx : lo.x, c[1] ? my : lo.y, c[2] ? mz : lo.z);
    ZxMathVec3 b = zx_vec3(c[0] ? hi.x : mx, c[1] ? hi.y : my, c[2] ? hi.z : mz);
    u_push(children, octree_node(a, b, u_int(zxv_list(u_get(node, "level")), 0) - 1));
  }
  u_set(node, "children", children);
  u_set(node, "items", zxv_array());
  for (int i = 0; i < 8; i++) {
    for (int k = 0; k < zxv_length(items); k++) {
      octree_add(use, u_at(children, i), u_at(items, k));
    }
  }
}

static void octree_add(OctreeUse *use, zx_value node, zx_value object) {
  if (!zxv_truth(octree_hits(use, SHAPE_BOX, u_get(node, "bounds"), object))) {
    return;
  }
  zx_value items = u_get(node, "items");
  if (u_is_null(u_get(node, "children"))) {
    if ((int)zxv_length(items) < use->limit || u_num(node, "level") <= 0) {
      u_push(items, object);
      return;
    }
    octree_split(use, node);
  }
  octree_add_children(use, u_get(node, "children"), object);
}

static void octree_all(zx_value node, zx_value out) {
  zx_value children = u_get(node, "children"), items = u_get(node, "items");
  for (int i = 0; i < 8 && !u_is_null(children); i++) {
    octree_all(u_at(children, i), out);
  }
  for (int i = 0; i < zxv_length(items); i++) {
    zxv_method1(out, "add", u_at(items, i));
  }
}

static int octree_remove(OctreeUse *use, zx_value node, zx_value object) {
  zx_value children = u_get(node, "children"), items = u_get(node, "items");
  if (u_is_null(children)) {
    for (int i = 0; i < zxv_length(items); i++) {
      if (zxv_equal(u_at(items, i), object)) {
        zxv_method2(items, "splice", zxv_number(i), zxv_number(1));
        return 1;
      }
    }
    return 0;
  }
  int removed = 0;
  for (int i = 0; i < 8; i++) {
    removed |= octree_remove(use, u_at(children, i), object);
  }
  if (removed) {
    zx_value left = zxv_call0(zxv_import("./collections.c", "ObjectSet"));
    octree_all(node, left);
    if (u_num(left, "size") <= use->limit) {
      zx_value kept = zxv_method0(zxv_method0(left, "iterator"), "toArray");
      u_set(node, "items", zxv_method0(u_get(kept, "items"), "slice"));
      u_number(u_get(node, "items"), "length", u_num(kept, "size"));
      u_set(node, "children", zxv_null());
    }
  }
  return removed;
}

static void octree_query(OctreeUse *use, zx_value node, zx_value shape, int frustum,
                         zx_value out) {
  zx_value bounds = u_get(node, "bounds");
  if (!zxv_truth(frustum ? ix3_frustum(shape, bounds)
                         : zxv_method1(shape, "intersects", bounds))) {
    return;
  }
  zx_value children = u_get(node, "children"), items = u_get(node, "items");
  if (!u_is_null(children)) {
    for (int i = 0; i < 8; i++) {
      octree_query(use, u_at(children, i), shape, frustum, out);
    }
    return;
  }
  for (int i = 0; i < zxv_length(items); i++) {
    if (zxv_truth(octree_hits(use, frustum ? SHAPE_FRUSTUM : SHAPE_BOX, shape,
                              u_at(items, i)))) {
      zxv_method1(out, "add", u_at(items, i));
    }
  }
}

static void octree_ray(OctreeUse *use, zx_value node, zx_value ray, zx_value hit) {
  zx_value entry = v3_new_value(zx_vec3(0, 0, 0));
  ZxMathVec3 origin = v3_coords(u_get(ray, "origin")),
             dir = v3_coords(u_get(ray, "direction"));
  if (!zxv_truth(ix3_box(zxv_list(ray, u_get(node, "bounds"), entry), origin, dir))) {
    return;
  }
  ZxMathVec3 offset = ix3_sub(v3_coords(entry), origin);
  if (vector_float_dot(offset, offset) >= u_num(hit, "maxDistanceSq")) {
    return;
  }
  zx_value children = u_get(node, "children"), items = u_get(node, "items");
  for (int i = 0; i < 8 && !u_is_null(children); i++) {
    octree_ray(use, u_at(children, i), ray, hit);
  }
  for (int i = 0; i < zxv_length(items); i++) {
    zx_value item = u_at(items, i);
    float distance = zxv_as_number(octree_hits(use, SHAPE_RAY, ray, item));
    if (u_is_null(u_get(hit, "geometry")) || distance < u_num(hit, "distance")) {
      u_set(hit, "geometry", item);
      u_number(hit, "distance", distance);
    }
  }
}

static void octree_boxes(zx_value node, zx_value out) {
  zx_value children = u_get(node, "children");
  for (int i = 0; i < 8 && !u_is_null(children); i++) {
    octree_boxes(u_at(children, i), out);
  }
  zxv_method1(out, "add", u_get(node, "bounds"));
}

enum { OT_ADD, OT_REMOVE, OT_UPDATE, OT_ALL, OT_QUERY, OT_RAY, OT_BOXES };

static zx_value octree_method(zx_value binding, zx_value args) {
  zx_value first = u_at(args, 0), second = u_at(args, 1);
  OctreeUse use = octree_use(u_at(binding, 0));
  zx_value root = u_get(use.tree, "__root");
  int op = u_int(binding, 1);
  switch (op) {
  case OT_REMOVE:
  case OT_UPDATE:
    octree_remove(&use, root, first);
    if (op == OT_REMOVE) {
      break;
    }
  case OT_ADD:
    octree_add(&use, root, first);
    break;
  case OT_ALL:
    octree_all(root, first);
    return first;
  case OT_QUERY:
    octree_query(&use, root, first, !u_is_undefined(u_get(first, "planePoints")),
                 second);
    return second;
  case OT_RAY:
    u_set(second, "distance", u_get(second, "maxDistanceSq"));
    octree_ray(&use, root, first, second);
    return u_get(second, "geometry");
  case OT_BOXES:
    octree_boxes(root, first);
    return first;
  }
  return zxv_undefined();
}

static zx_value octree_new(zx_value context, zx_value args) {
  ZxMathVec3 a = v3_coords(u_at(args, 0)), b = v3_coords(u_at(args, 1));
  ZxMathVec3 lo = zx_vec3(fmin(a.x, b.x), fmin(a.y, b.y), fmin(a.z, b.z));
  ZxMathVec3 hi = zx_vec3(fmax(a.x, b.x), fmax(a.y, b.y), fmax(a.z, b.z));
  zx_value self = zxv_record("__root", octree_node(lo, hi, u_int(args, 2)), "__limit",
                             zxv_number(u_int(args, 3)), "__collider", u_at(args, 4),
                             "__calls", octree_calls(u_at(args, 4)));
  const char *names[] = {"add",   "remove",  "update",       "getAll",
                         "query", "rayCast", "getNodesBoxes"};
  for (int i = 0; i <= OT_BOXES; i++) {
    u_set(self, names[i], u_bind(octree_method, self, i, 0));
  }
  return gdx_identify(self, OCTREE_NAME);
}

static zx_value octree_hit(zx_value context, zx_value args) {
  return gdx_identify(zxv_record("geometry", zxv_null(), "distance", zxv_number(0),
                                 "maxDistanceSq", zxv_number(FLT_MAX)),
                      OCTREE_NAME ".RayCastResult");
}
#endif
