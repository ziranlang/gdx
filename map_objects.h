#ifndef GDX_MAP_OBJECTS_H
#define GDX_MAP_OBJECTS_H

enum {
  OBJ_RECT,
  OBJ_CIRCLE,
  OBJ_ELLIPSE,
  OBJ_POINT,
  OBJ_POLYGON,
  OBJ_POLYLINE,
  OBJ_TEXT,
  OBJ_TEXTURE
};

static const char *map_shape_type(int kind) {
  const char *types[] = {"com.badlogic.gdx.maps.objects.RectangleMapObject",
                         "com.badlogic.gdx.maps.objects.CircleMapObject",
                         "com.badlogic.gdx.maps.objects.EllipseMapObject",
                         "com.badlogic.gdx.maps.objects.PointMapObject",
                         "com.badlogic.gdx.maps.objects.PolygonMapObject",
                         "com.badlogic.gdx.maps.objects.PolylineMapObject",
                         "com.badlogic.gdx.maps.objects.TextMapObject",
                         "com.badlogic.gdx.maps.objects.TextureMapObject"};
  return types[kind];
}

enum { OBJ_REF, OBJ_FLOAT, OBJ_INT };

static zx_value object_property(zx_value binding, zx_value args) {
  zx_value state = u_at(binding, 0);
  int type = u_int(binding, 1);
  if (type < 0) {
    return u_at(state, 0);
  }
  zx_value value = u_at(args, 0);
  if (type != OBJ_REF) {
    value = gdx_field_number(value, type == OBJ_FLOAT ? 0 : 1);
  }
  zxv_set(state, zxv_number(0), value);
  return zxv_undefined();
}

static void object_accessors(zx_value self, const char *get, const char *set, int type,
                             zx_value initial) {
  zx_value state = zxv_list(initial);
  u_set(self, get, u_bind(object_property, state, -1, 0));
  u_set(self, set, u_bind(object_property, state, type, 0));
}

static void map_text_fields(zx_value self, zx_value rectangle, zx_value text) {
  const char *bounds[] = {"getX", "getY", "getWidth", "getHeight"};
  for (int i = 0; i < 4; i++) {
    u_set(self, bounds[i], u_get(rectangle, bounds[i]));
  }
  object_accessors(self, "getText", "setText", OBJ_REF, text);
  object_accessors(self, "getRotation", "setRotation", OBJ_FLOAT, zxv_number(0));
  object_accessors(self, "getPixelSize", "setPixelSize", OBJ_INT, zxv_number(16));
  object_accessors(self, "getFontFamily", "setFontFamily", OBJ_REF, zxv_string(""));
  object_accessors(self, "getHorizontalAlign", "setHorizontalAlign", OBJ_REF,
                   zxv_string("left"));
  object_accessors(self, "getVerticalAlign", "setVerticalAlign", OBJ_REF,
                   zxv_string("top"));
  const char *flags[] = {"isBold",      "setBold",      "isItalic",    "setItalic",
                         "isUnderline", "setUnderline", "isStrikeout", "setStrikeout",
                         "isKerning",   "setKerning",   "isWrap",      "setWrap"};
  for (int i = 0; i < 12; i += 2) {
    object_accessors(self, flags[i], flags[i + 1], OBJ_REF, zxv_boolean(i >= 8));
  }
}

static void map_texture_fields(zx_value self, zx_value region) {
  const char *pairs[] = {"getX",        "setX",       "getY",       "setY",
                         "getOriginX",  "setOriginX", "getOriginY", "setOriginY",
                         "getScaleX",   "setScaleX",  "getScaleY",  "setScaleY",
                         "getRotation", "setRotation"};
  for (int i = 0; i < 14; i += 2) {
    object_accessors(self, pairs[i], pairs[i + 1], OBJ_FLOAT,
                     zxv_number(i == 8 || i == 10 ? 1 : 0));
  }
  object_accessors(self, "getTextureRegion", "setTextureRegion", OBJ_REF, region);
}

static zx_value map_shape_new(zx_value binding, zx_value args) {
  zx_value self = map_object_new(binding, args), first = u_at(args, 0);
  int kind = zxv_as_number(binding), empty = u_is_undefined(first);
  map_type(self, map_shape_type(kind));
  if (kind == OBJ_TEXTURE) {
    map_texture_fields(self, empty ? zxv_null() : first);
    return self;
  }
  if (kind == OBJ_POLYGON || kind == OBJ_POLYLINE) {
    int line = kind == OBJ_POLYLINE;
    zx_value path = empty ? zxv_array() : first;
    if (zxv_is_array(path)) {
      zx_value ctor =
          line ? zxv_import("./gdx.c", "Polyline") : zxv_import("./gdx.c", "Polygon");
      path = zxv_call1(ctor, path);
    }
    if (line) {
      object_accessors(self, "getPolyline", "setPolyline", OBJ_REF, path);
    } else {
      object_accessors(self, "getPolygon", "setPolygon", OBJ_REF, path);
    }
    return self;
  }
  zx_value zero = zxv_number(0), one = zxv_number(1);
  zx_value x = empty ? zero : first, y = empty ? zero : u_at(args, 1);
  zx_value width = empty ? one : u_at(args, 2), height = empty ? one : u_at(args, 3);
  if (kind == OBJ_POINT) {
    zx_value point = zxv_call2(zxv_import("./gdx.c", "Vector2"), x, y);
    u_set(self, "getPoint", zxv_bind(contract_constant, point));
  } else if (kind == OBJ_CIRCLE) {
    zx_value circle =
        zxv_call(zxv_import("./geometry.c", "Circle"), zxv_list(x, y, width));
    u_set(self, "getCircle", zxv_bind(contract_constant, circle));
  } else if (kind == OBJ_ELLIPSE) {
    zx_value ellipse =
        zxv_call(zxv_import("./geometry.c", "Ellipse"), zxv_list(x, y, width, height));
    u_set(self, "getEllipse", zxv_bind(contract_constant, ellipse));
  } else {
    zx_value rect =
        zxv_call(zxv_import("./gdx.c", "Rectangle"), zxv_list(x, y, width, height));
    u_set(self, "getRectangle", zxv_bind(contract_constant, rect));
    if (kind == OBJ_TEXT) {
      map_text_fields(self, rect, empty ? zxv_string("") : u_at(args, 4));
    }
  }
  return self;
}
#endif
