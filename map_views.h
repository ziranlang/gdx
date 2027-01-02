#ifndef GDX_MAP_VIEWS_H
#define GDX_MAP_VIEWS_H
#include "map_renderer.h"

enum {
  VIEW_GET_MAP,
  VIEW_SET_MAP,
  VIEW_UNIT,
  VIEW_BATCH,
  VIEW_BOUNDS,
  VIEW_SET,
  VIEW_RENDER,
  VIEW_LAYER,
  VIEW_OBJECTS,
  VIEW_OBJECT,
  VIEW_IMAGE,
  VIEW_TILES,
  VIEW_BEGIN,
  VIEW_END,
  VIEW_DISPOSE,
  VIEW_INVALIDATE,
  VIEW_CACHED,
  VIEW_OVER,
  VIEW_LARGEST,
  VIEW_BLENDING,
  VIEW_CACHE,
  VIEW_SIDE,
  VIEW_SET_SIDE,
  VIEW_AXIS,
  VIEW_SET_AXIS,
  VIEW_EVEN,
  VIEW_SET_EVEN
};

static int view_is(zx_value value, const char *type) {
  return zxv_truth(zxv_get(
      value, gdx_marker(zxv_concat(zxv_string(MAP_PACKAGE), zxv_string(type)))));
}

/* A cache reaches further than the view, so small moves do not fill it again. */
static void view_check_cache(zx_value self) {
  zx_value more = u_get(self, "_more");
  MapArea view = map_area(u_get(self, "viewBounds")),
          held = map_area(u_get(self, "cacheBounds"));
  float slack = 0.00001f;
  if ((zxv_truth(u_at(more, 0)) && view.x < held.x - slack) ||
      (zxv_truth(u_at(more, 1)) && view.y < held.y - slack) ||
      (zxv_truth(u_at(more, 2)) && view.x + view.width > held.x + held.width + slack) ||
      (zxv_truth(u_at(more, 3)) &&
       view.y + view.height > held.y + held.height + slack)) {
    u_set(self, "cached", zxv_boolean(0));
  }
}

static void view_set(zx_value self, int kind, zx_value args) {
  zx_value first = u_at(args, 0), bounds = u_get(self, "viewBounds");
  int cached = kind == DRAW_CACHED, camera = gdx_count(args) == 1;
  float unit = u_num(self, "unitScale"),
        wide = cached ? (float)u_num(self, "_wide") * unit : 0,
        tall = cached ? (float)u_num(self, "_tall") * unit : 0;
  zxv_method1(u_get(self, cached ? "_cache" : "batch"), "setProjectionMatrix",
              camera ? u_get(first, "combined") : first);
  if (camera) {
    float zoom = u_num(first, "zoom"),
          width = (float)u_num(first, "viewportWidth") * zoom,
          height = (float)u_num(first, "viewportHeight") * zoom;
    zx_value at = u_get(first, "position"), up = u_get(first, "up");
    if (cached) {
      float extra = u_num(self, "_wide"), more = u_num(self, "_tall");
      width += extra * 2 * unit;
      height += more * 2 * unit;
    } else {
      float ux = fabsf((float)u_num(up, "x")), uy = fabsf((float)u_num(up, "y"));
      float across = width * uy + height * ux;
      height = height * uy + width * ux;
      width = across;
    }
    map_area_set(bounds, (float)u_num(at, "x") - width / 2,
                 (float)u_num(at, "y") - height / 2, width, height);
  } else {
    float x = map_num(u_at(args, 1)), y = map_num(u_at(args, 2)),
          width = map_num(u_at(args, 3)), height = map_num(u_at(args, 4));
    if (cached) {
      x -= wide;
      y -= tall;
      width += (float)u_num(self, "_wide") * 2 * unit;
      height += (float)u_num(self, "_tall") * 2 * unit;
    }
    map_area_set(bounds, x, y, width, height);
  }
  if (cached) {
    view_check_cache(self);
  }
}

static zx_value view_layers(zx_value self) {
  return zxv_method0(map_need(u_get(self, "map")), "getLayers");
}

static zx_value view_layer_at(zx_value layers, int i) {
  return map_need(zxv_method1(layers, "get", zxv_number(i)));
}

static void view_layer(zx_value self, zx_value layer) {
  if (!zxv_truth(zxv_method0(layer, "isVisible"))) {
    return;
  }
  if (view_is(layer, "MapGroupLayer")) {
    zx_value layers = zxv_method0(layer, "getLayers");
    for (int i = 0; i < zxv_as_number(zxv_method0(layers, "size")); i++) {
      zx_value child = view_layer_at(layers, i);
      if (zxv_truth(zxv_method0(child, "isVisible"))) {
        gdx_invoke(self, "renderMapLayer", zxv_list(child));
      }
    }
    return;
  }
  gdx_invoke(self,
             view_is(layer, "tiled.TiledMapTileLayer")    ? "renderTileLayer"
             : view_is(layer, "tiled.TiledMapImageLayer") ? "renderImageLayer"
                                                          : "renderObjects",
             zxv_list(layer));
}

static void view_fill_cache(zx_value self) {
  zx_value cache = u_get(self, "_cache"), layers = view_layers(self);
  if (zxv_truth(u_get(self, "cached"))) {
    return;
  }
  u_set(self, "cached", zxv_boolean(1));
  zxv_method0(cache, "clear");
  MapArea view = map_area(u_get(self, "viewBounds"));
  float over = u_num(self, "_over"), wide = view.width * over,
        tall = view.height * over;
  map_area_set(u_get(self, "cacheBounds"), view.x - wide, view.y - tall,
               view.width + wide * 2, view.height + tall * 2);
  for (int i = 0; i < zxv_as_number(zxv_method0(layers, "getCount")); i++) {
    zx_value layer = view_layer_at(layers, i);
    zxv_method0(cache, "beginCache");
    if (view_is(layer, "tiled.TiledMapTileLayer")) {
      gdx_invoke(self, "renderTileLayer", zxv_list(layer));
    } else if (view_is(layer, "tiled.TiledMapImageLayer")) {
      gdx_invoke(self, "renderImageLayer", zxv_list(layer));
    }
    zxv_method0(cache, "endCache");
  }
}

static void view_render_cached(zx_value self, zx_value chosen) {
  zx_value cache = u_get(self, "_cache"), layers = view_layers(self),
           gl = u_get(zxv_import("./services.c", "services"), "gl");
  int blending = zxv_truth(u_get(self, "_blending")), all = u_is_undefined(chosen);
  view_fill_cache(self);
  if (blending) {
    zxv_method1(gl, "glEnable", zxv_number(3042));
    zxv_method2(gl, "glBlendFunc", zxv_number(770), zxv_number(771));
  }
  zxv_method0(cache, "begin");
  int count =
      all ? (int)zxv_as_number(zxv_method0(layers, "getCount")) : zxv_length(chosen);
  for (int i = 0; i < count; i++) {
    int at = all ? i : u_int(chosen, i);
    zx_value layer = view_layer_at(layers, at);
    if (zxv_truth(zxv_method0(layer, "isVisible"))) {
      zxv_method1(cache, "draw", zxv_number(at));
      gdx_invoke(self, "renderObjects", zxv_list(layer));
    }
  }
  zxv_method0(cache, "end");
  if (blending) {
    zxv_method1(gl, "glDisable", zxv_number(3042));
  }
}

static void view_render(zx_value self, int kind, zx_value chosen) {
  if (kind == DRAW_CACHED) {
    view_render_cached(self, chosen);
    return;
  }
  gdx_invoke(self, "beginRender", zxv_array());
  zx_value layers = view_layers(self);
  int all = u_is_undefined(chosen);
  int count =
      all ? (int)zxv_as_number(zxv_method0(layers, "getCount")) : zxv_length(chosen);
  for (int i = 0; i < count; i++) {
    zx_value layer = view_layer_at(layers, all ? i : u_int(chosen, i));
    gdx_invoke(self, "renderMapLayer", zxv_list(layer));
  }
  gdx_invoke(self, "endRender", zxv_array());
}

static void view_objects(zx_value self, zx_value layer) {
  zx_value cursor = zxv_method0(zxv_method0(layer, "getObjects"), "iterator");
  while (zxv_truth(zxv_method0(cursor, "hasNext"))) {
    gdx_invoke(self, "renderObject", zxv_list(zxv_method0(cursor, "next")));
  }
}

static void view_tiles(zx_value self, int kind, zx_value layer) {
  MapDraw d = map_draw(self, kind, layer);
  if (kind == DRAW_ISOMETRIC) {
    map_isometric(&d);
  } else if (kind == DRAW_STAGGERED) {
    map_staggered(&d);
  } else if (kind == DRAW_HEXAGONAL) {
    map_hexagonal(&d);
  } else {
    map_orthogonal(&d);
  }
}

static zx_value view_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1), kind = u_int(binding, 2);
  switch (op) {
  case VIEW_GET_MAP:
    return u_get(self, "map");
  case VIEW_UNIT:
    return u_get(self, "unitScale");
  case VIEW_BATCH:
    return u_get(self, "batch");
  case VIEW_BOUNDS:
    return u_get(self, "viewBounds");
  case VIEW_CACHED:
    return u_get(self, "cached");
  case VIEW_CACHE:
    return u_get(self, "_cache");
  case VIEW_SIDE:
    return u_get(self, "_side");
  case VIEW_AXIS:
    return u_get(self, "_axisX");
  case VIEW_EVEN:
    return u_get(self, "_even");
  case VIEW_SET_MAP:
    u_set(self, "map", first);
    break;
  case VIEW_SET:
    view_set(self, kind, args);
    break;
  case VIEW_RENDER:
    view_render(self, kind, first);
    break;
  case VIEW_LAYER:
    view_layer(self, first);
    break;
  case VIEW_OBJECTS:
    view_objects(self, first);
    break;
  case VIEW_IMAGE: {
    MapDraw d = map_draw(self, kind, first);
    map_image_layer(&d);
    break;
  }
  case VIEW_TILES:
    view_tiles(self, kind, first);
    break;
  case VIEW_BEGIN:
    zxv_method0(zxv_import("./maps.c", "AnimatedTiledMapTile"),
                "updateAnimationBaseTime");
    zxv_method0(u_get(self, "batch"), "begin");
    break;
  case VIEW_END:
    zxv_method0(u_get(self, "batch"), "end");
    break;
  case VIEW_DISPOSE:
    if (kind == DRAW_CACHED) {
      zxv_method0(u_get(self, "_cache"), "dispose");
    } else if (zxv_truth(u_get(self, "_owns"))) {
      zxv_method0(u_get(self, "batch"), "dispose");
    }
    break;
  case VIEW_INVALIDATE:
    u_set(self, "cached", zxv_boolean(0));
    break;
  case VIEW_OVER:
    u_set(self, "_over", gdx_field_number(first, 0));
    break;
  case VIEW_LARGEST:
    u_set(self, "_wide", gdx_field_number(first, 0));
    u_set(self, "_tall", gdx_field_number(u_at(args, 1), 0));
    break;
  case VIEW_BLENDING:
    u_set(self, "_blending", first);
    break;
  case VIEW_SET_SIDE:
    u_set(self, "_side", gdx_field_number(first, 0));
    break;
  case VIEW_SET_AXIS:
    u_set(self, "_axisX", first);
    break;
  case VIEW_SET_EVEN:
    u_set(self, "_even", first);
    break;
  default:
    break;
  }
  return zxv_undefined();
}

/* How the hexagons of a map lie, from its properties. */
static void view_hexagons(zx_value self, zx_value map) {
  zx_value properties = zxv_method0(map_need(map), "getProperties"),
           axis = zxv_method1(properties, "get", zxv_string("staggeraxis")),
           index = zxv_method1(properties, "get", zxv_string("staggerindex"));
  int across = u_is_null(axis) || u_is(axis, "x"), even = u_is(index, "even");
  if (!across && (int)map_property(self, "height") % 2 == 0) {
    even = !even;
  }
  zx_value side = zxv_method1(properties, "get", zxv_string("hexsidelength"));
  float length = 0;
  if (!u_is_null(side)) {
    length = map_num(side);
  } else {
    side = zxv_method1(properties, "get",
                       across ? zxv_string("tilewidth") : zxv_string("tileheight"));
    zx_value layers = zxv_method0(map, "getLayers");
    if (!u_is_null(side)) {
      length = 0.5f * map_num(side);
    } else if (zxv_as_number(zxv_method0(layers, "size")) > 0) {
      zx_value layer = view_layer_at(layers, 0);
      if (!view_is(layer, "tiled.TiledMapTileLayer")) {
        file_fail("ClassCastException", zxv_null(), zxv_null());
      }
      length = 0.5f * map_ask(layer, across ? "getTileWidth" : "getTileHeight");
    }
  }
  u_set(self, "_axisX", zxv_boolean(across));
  u_set(self, "_even", zxv_boolean(even));
  u_number(self, "_side", length);
}

enum { FOR_ALL, FOR_BATCH, FOR_CACHE, FOR_HEXAGONS };

static zx_value view_new(zx_value context, zx_value args) {
  int kind = zxv_as_number(context), cached = kind == DRAW_CACHED;
  zx_value map = u_at(args, 0), second = u_at(args, 1), third = u_at(args, 2),
           area = zxv_import("./gdx.c", "Rectangle");
  int scaled = zxv_is_number(second);
  zx_value batch = scaled || cached ? third : second, vertices = zxv_array();
  for (int i = 0; i < 20; i++) {
    zxv_append(vertices, zxv_number(0));
  }
  zx_value self = zxv_record("map", map, "unitScale",
                             scaled ? gdx_field_number(second, 0) : zxv_number(1),
                             "viewBounds", zxv_call0(area), "_vertices", vertices);
  if (cached) {
    zx_value size = u_is_undefined(third) ? zxv_number(2000) : third;
    u_set(self, "_cache",
          zxv_call2(zxv_import("./batches.c", "SpriteCache"), size, zxv_boolean(1)));
    u_set(self, "cacheBounds", zxv_call0(area));
    u_set(self, "cached", zxv_boolean(0));
    u_set(self, "_blending", zxv_boolean(0));
    u_set(self, "_more", zxv_array());
    u_number(self, "_over", 0.5);
    u_number(self, "_wide", 0);
    u_number(self, "_tall", 0);
  } else {
    int owns = u_is_undefined(batch);
    u_set(self, "batch",
          owns ? zxv_call0(zxv_import("./batches.c", "SpriteBatch")) : batch);
    u_set(self, "_owns", zxv_boolean(owns));
  }
  if (kind == DRAW_HEXAGONAL) {
    view_hexagons(self, map);
  } else if (kind == DRAW_ISOMETRIC) {
    u_set(self, "_inverse", map_iso_inverse());
  }

  const struct {
    const char *name;
    int op, group;
  } methods[] = {{"setView", VIEW_SET, FOR_ALL},
                 {"render", VIEW_RENDER, FOR_ALL},
                 {"renderObjects", VIEW_OBJECTS, FOR_ALL},
                 {"renderObject", VIEW_OBJECT, FOR_ALL},
                 {"renderImageLayer", VIEW_IMAGE, FOR_ALL},
                 {"dispose", VIEW_DISPOSE, FOR_ALL},
                 {"getMap", VIEW_GET_MAP, FOR_BATCH},
                 {"setMap", VIEW_SET_MAP, FOR_BATCH},
                 {"getUnitScale", VIEW_UNIT, FOR_BATCH},
                 {"getBatch", VIEW_BATCH, FOR_BATCH},
                 {"getViewBounds", VIEW_BOUNDS, FOR_BATCH},
                 {"renderMapLayer", VIEW_LAYER, FOR_BATCH},
                 {"beginRender", VIEW_BEGIN, FOR_BATCH},
                 {"endRender", VIEW_END, FOR_BATCH},
                 {"invalidateCache", VIEW_INVALIDATE, FOR_CACHE},
                 {"isCached", VIEW_CACHED, FOR_CACHE},
                 {"setOverCache", VIEW_OVER, FOR_CACHE},
                 {"setMaxTileSize", VIEW_LARGEST, FOR_CACHE},
                 {"setBlending", VIEW_BLENDING, FOR_CACHE},
                 {"getSpriteCache", VIEW_CACHE, FOR_CACHE},
                 {"getHexSideLength", VIEW_SIDE, FOR_HEXAGONS},
                 {"setHexSideLength", VIEW_SET_SIDE, FOR_HEXAGONS},
                 {"isStaggerAxisX", VIEW_AXIS, FOR_HEXAGONS},
                 {"setStaggerAxisX", VIEW_SET_AXIS, FOR_HEXAGONS},
                 {"isStaggerIndexEven", VIEW_EVEN, FOR_HEXAGONS},
                 {"setStaggerIndexEven", VIEW_SET_EVEN, FOR_HEXAGONS}};

  for (int i = 0; i < u_count(methods); i++) {
    int group = methods[i].group;
    if (group == FOR_ALL || (group == FOR_BATCH && !cached) ||
        (group == FOR_CACHE && cached) ||
        (group == FOR_HEXAGONS && kind == DRAW_HEXAGONAL)) {
      u_set(self, methods[i].name, u_bind(view_call, self, methods[i].op, kind));
    }
  }
  zx_value shared;
  if (gdx_class(self, "view", kind, &shared)) {
    if (kind != DRAW_BATCH) {
      gdx_share(shared, "renderTileLayer", view_call, VIEW_TILES, kind);
    }
    gdx_implement(shared, MAP_PACKAGE "MapRenderer");
    gdx_implement(shared, MAP_PACKAGE "tiled.TiledMapRenderer");
    gdx_implement(shared, "com.badlogic.gdx.utils.Disposable");
    gdx_identify(shared, renderer_names[kind]);
  }

  if (!cached) {
    gdx_implement(self, renderer_names[DRAW_BATCH]);
  }
  return self;
}

static zx_value view_class(int kind) {
  return gdx_register(
      zxv_bind(view_new, zxv_number(kind)), renderer_names[kind], 0,
      kind == DRAW_BATCH || kind == DRAW_CACHED ? NULL : renderer_names[DRAW_BATCH]);
}
#endif
