#ifndef GDX_RECORDS_TILED_DRAWABLE_H
#define GDX_RECORDS_TILED_DRAWABLE_H
#define TILED_CLASS DRAWABLE_PACKAGE "TiledDrawable"

/* libGDX 1.14.2 TiledDrawable (Apache-2.0). Each axis has two optional
 * cropped edges and a run of full tiles. Center alignment keeps an odd run. */
typedef struct {
  float start, span, tile, texture, before, after, uv0, uv1;
  int count, centered;
} TileAxis;

static void tile_axis(TileAxis *axis, int start, int end) {
  axis->before = 0;
  axis->after = 0;
  axis->count = (int)(axis->span / axis->tile);
  axis->centered = !start && !end && !axis->count;
  if (start) {
    axis->after = axis->span - axis->tile * axis->count;
  } else if (end) {
    axis->before = axis->span - axis->tile * axis->count;
  } else if (axis->count) {
    if (!(axis->count % 2)) {
      axis->count--;
    }
    axis->before = axis->after = (axis->span - axis->tile * axis->count) * 0.5f;
  } else {
    axis->count = 1;
  }
}

typedef struct {
  float pos, size, uv0, uv1;
} TileSpan;

static void tile_span(TileAxis *a, int part, int index, float direction,
                      TileSpan *out) {
  out->pos = a->start;
  out->uv0 = a->uv0;
  out->uv1 = a->uv1;
  if (part < 0) {
    out->size = a->before;
    out->uv0 = a->uv1 - direction * a->before / a->texture;
  } else if (part > 0) {
    out->size = a->after;
    out->pos += a->span - a->after;
    out->uv1 = a->uv0 + direction * a->after / a->texture;
  } else if (a->centered) {
    out->size = a->span;
    float offset = 0.5f * (a->uv1 - a->uv0) * (1 - a->span / a->tile);
    out->uv0 += offset;
    out->uv1 -= offset;
  } else {
    out->pos += a->before + index * a->tile;
    out->size = a->tile;
  }
}

static void tile_block(zx_value batch, zx_value texture, TileAxis *x, TileAxis *y,
                       int column, int row) {
  if ((column < 0 && x->before <= 0) || (column > 0 && x->after <= 0) ||
      (row < 0 && y->before <= 0) || (row > 0 && y->after <= 0)) {
    return;
  }
  for (int i = 0; i < (column ? 1 : x->count); i++) {
    TileSpan w;
    tile_span(x, column, i, 1, &w);
    for (int j = 0; j < (row ? 1 : y->count); j++) {
      TileSpan h;
      tile_span(y, row, j, -1, &h);
      zxv_call_receiver(u_get(batch, "draw"), batch,
                        zxv_list(texture, zxv_number(w.pos), zxv_number(h.pos),
                                 zxv_number(w.size), zxv_number(h.size),
                                 zxv_number(w.uv0), zxv_number(h.uv0),
                                 zxv_number(w.uv1), zxv_number(h.uv1)));
    }
  }
}

static zx_value tile_draw(zx_value self, zx_value args) {
  int instance = !u_is_null(self);
  if (instance && zxv_length(args) > 5) {
    zxv_throw(zxv_record("name", zxv_string("UnsupportedOperationException")));
  }
  zx_value batch = u_at(args, 0),
           region = instance ? zxv_method0(self, "getRegion") : u_at(args, 1);
  if (u_is_null(region)) {
    record_null();
  }
  zx_value texture = zxv_method0(region, "getTexture");
  float scale = instance ? u_num(self, "tileScale") : u_at_number(args, 6);
  int align = instance ? u_num(self, "tileAlign") : u_int(args, 7),
      offset = instance ? 1 : 2;
  TileAxis x, y;
  x.start = u_at_number(args, offset);
  y.start = u_at_number(args, offset + 1);
  x.span = u_at_number(args, offset + 2);
  y.span = u_at_number(args, offset + 3);
  x.tile = (float)zxv_as_number(zxv_method0(region, "getRegionWidth")) * scale;
  y.tile = (float)zxv_as_number(zxv_method0(region, "getRegionHeight")) * scale;
  if (x.tile <= 0 || y.tile <= 0) {
    zxv_throw(zxv_record("name", zxv_string("IllegalArgumentException")));
  }
  x.texture = (float)zxv_as_number(zxv_method0(texture, "getWidth")) * scale;
  y.texture = (float)zxv_as_number(zxv_method0(texture, "getHeight")) * scale;
  x.uv0 = zxv_as_number(zxv_method0(region, "getU"));
  x.uv1 = zxv_as_number(zxv_method0(region, "getU2"));
  y.uv0 = zxv_as_number(zxv_method0(region, "getV2"));
  y.uv1 = zxv_as_number(zxv_method0(region, "getV"));
  tile_axis(&x, align & 8, align & 16);
  tile_axis(&y, (align & 4) && !(align & 2), align & 2);
  zx_value old = zxv_undefined();
  if (instance) {
    old = zxv_method0(batch, "getPackedColor");
    zxv_method1(
        batch, "setColor",
        zxv_method1(zxv_method0(batch, "getColor"), "mul", u_get(self, "tileColor")));
  }
  for (int column = -1; column <= 1; column++) {
    for (int row = -1; row <= 1; row++) {
      tile_block(batch, texture, &x, &y, column, row);
    }
  }
  if (instance) {
    zxv_method1(batch, "setPackedColor", old);
  }
  return zxv_undefined();
}

static zx_value tile_new(zx_value binding, zx_value args);

static zx_value tile_property(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == 5) {
    zx_value copy = tile_new(zxv_null(), zxv_list(self));
    zxv_method1(u_get(copy, "tileColor"), "set", u_at(args, 0));
    zxv_method1(copy, "setPadding", self);
    return copy;
  }
  const char *key = op < 2 ? "tileScale" : op < 4 ? "tileAlign" : "tileColor";
  if (op % 2) {
    u_set(self, key, u_at(args, 0));
    return zxv_undefined();
  }
  return u_get(self, key);
}

static zx_value tile_new(zx_value binding, zx_value args) {
  zx_value self = drawable_wrap(zxv_number(DRAW_REGION), args);
  u_number(self, "tileScale", 1);
  u_number(self, "tileAlign", 12);
  zx_value color = zxv_import("./color.c", "Color");
  u_set(self, "tileColor", zxv_call1(color, u_get(color, "WHITE")));

  zx_value methods;
  if (gdx_class(self, "tile", 0, &methods)) {
    static const char *const names[] = {"getScale", "setScale", "getAlign",
                                        "setAlign", "getColor", "tint"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], tile_property, i, 0);
    }
    gdx_share_self(methods, "draw", tile_draw);
    gdx_identify(methods, TILED_CLASS);
  }

  return self;
}

static zx_value tile_class(void) {
  zx_value ctor =
      gdx_register(zxv_bind(tile_new, zxv_null()), TILED_CLASS, GDX_DEFAULT_CTOR,
                   DRAWABLE_PACKAGE "TextureRegionDrawable");
  u_set(ctor, "draw", zxv_bind(tile_draw, zxv_null()));
  return ctor;
}
#endif
