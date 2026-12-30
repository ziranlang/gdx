#ifndef GDX_PACK_STRATEGIES_H
#define GDX_PACK_STRATEGIES_H

/* Where the next image goes on a page, from PixmapPacker in libGDX 1.14.2 (Apache-2.0).
 */
#define PACKER_NAME "com.badlogic.gdx.graphics.g2d.PixmapPacker"

static zx_value packer_page(zx_value packer);

enum { PACK_GUILLOTINE, PACK_SKYLINE };

static int packer_size(zx_value list) {
  return (int)u_num(list, "size");
}

static zx_value packer_item(zx_value list, int i) {
  return zxv_method1(list, "get", zxv_number(i));
}

static int packer_measure(zx_value pixmap, int vertical) {
  return (int)zxv_as_number(vertical ? zxv_method0(pixmap, "getHeight")
                                     : zxv_method0(pixmap, "getWidth"));
}

static zx_value pack_node(int x, int y, int width, int height) {
  return zxv_record("x", zxv_number(x), "y", zxv_number(y), "width", zxv_number(width),
                    "height", zxv_number(height), "full", zxv_boolean(0), "left",
                    zxv_null(), "right", zxv_null());
}

/* Cuts the first free area that is large enough until it fits the image exactly. */
static zx_value pack_insert(zx_value node, int width, int height) {
  int full = zxv_truth(u_get(node, "full"));
  zx_value left = u_get(node, "left"), right = u_get(node, "right");
  if (!full && !u_is_null(left)) {
    zx_value found = pack_insert(left, width, height);
    return u_is_null(found) ? pack_insert(right, width, height) : found;
  }
  int w = u_num(node, "width"), h = u_num(node, "height"), x = u_num(node, "x"),
      y = u_num(node, "y");
  if (!full && w == width && h == height) {
    return node;
  }
  if (full || w < width || h < height) {
    return zxv_null();
  }
  if (w - width > h - height) {
    left = pack_node(x, y, width, h);
    right = pack_node(x + width, y, w - width, h);
  } else {
    left = pack_node(x, y, w, height);
    right = pack_node(x, y + height, w, h - height);
  }
  u_set(node, "left", left);
  u_set(node, "right", right);
  return pack_insert(left, width, height);
}

static zx_value pack_guillotine_page(zx_value packer) {
  zx_value page = packer_page(packer);
  int padding = u_num(packer, "_padding");
  u_set(page, "_root",
        pack_node(padding, padding, (int)u_num(packer, "_width") - padding * 2,
                  (int)u_num(packer, "_height") - padding * 2));
  zxv_method1(u_get(packer, "_pages"), "add", page);
  return page;
}

static zx_value pack_guillotine(zx_value packer, zx_value bounds) {
  zx_value pages = u_get(packer, "_pages"), page;
  int padding = u_num(packer, "_padding");
  page = packer_size(pages) ? zxv_method0(pages, "peek") : pack_guillotine_page(packer);
  int width = (int)u_num(bounds, "width") + padding,
      height = (int)u_num(bounds, "height") + padding;
  zx_value node = pack_insert(u_get(page, "_root"), width, height);
  if (u_is_null(node)) {
    u_number(bounds, "width", width);
    u_number(bounds, "height", height);
    page = pack_guillotine_page(packer);
    node = pack_insert(u_get(page, "_root"), width, height);
  }
  if (u_is_null(node)) {
    contract_error("NullPointerException");
  }
  u_set(node, "full", zxv_boolean(1));
  zxv_call(u_get(bounds, "set"),
           zxv_list(u_get(node, "x"), u_get(node, "y"), zxv_number(width - padding),
                    zxv_number(height - padding)));
  return page;
}

static zx_value pack_row(int x, int y, int height) {
  return zxv_record("x", zxv_number(x), "y", zxv_number(y), "height",
                    zxv_number(height));
}

/* The lowest row that fits, or the last row made higher, or a new row. */
static zx_value pack_find_row(zx_value rows, int width, int height, int right,
                              int bottom) {
  zx_value best = zxv_null();
  int last = zxv_length(rows) - 1;
  for (int i = 0; i < last; i++) {
    zx_value row = u_at(rows, i);
    if (u_num(row, "x") + width < right && u_num(row, "y") + height < bottom &&
        height <= u_num(row, "height") &&
        (u_is_null(best) || u_num(row, "height") < u_num(best, "height"))) {
      best = row;
    }
  }
  if (!u_is_null(best)) {
    return best;
  }
  zx_value row = u_at(rows, last);
  int y = u_num(row, "y"), tall = u_num(row, "height");
  if (y + height >= bottom) {
    return best;
  }
  if (u_num(row, "x") + width < right) {
    u_number(row, "height", tall > height ? tall : height);
    return row;
  }
  if (y + tall + height < bottom) {
    best = pack_row(0, y + tall, height);
    u_push(rows, best);
  }
  return best;
}

static zx_value pack_skyline(zx_value packer, zx_value bounds) {
  zx_value pages = u_get(packer, "_pages");
  int padding = u_num(packer, "_padding");
  int width = (int)u_num(bounds, "width") + padding,
      height = (int)u_num(bounds, "height") + padding;
  for (int i = 0; i < packer_size(pages); i++) {
    zx_value page = packer_item(pages, i);
    zx_value row = pack_find_row(u_get(page, "_rows"), width, height,
                                 (int)u_num(packer, "_width") - padding * 2,
                                 (int)u_num(packer, "_height") - padding * 2);
    if (!u_is_null(row)) {
      u_set(bounds, "x", u_get(row, "x"));
      u_set(bounds, "y", u_get(row, "y"));
      u_number(row, "x", u_num(row, "x") + width);
      return page;
    }
  }
  zx_value page = packer_page(packer);
  u_set(page, "_rows", zxv_list(pack_row(padding + width, padding, height)));
  zxv_method1(pages, "add", page);
  u_number(bounds, "x", padding);
  u_number(bounds, "y", padding);
  return page;
}

static int pack_rank(zx_value pixmap, int kind) {
  int width = packer_measure(pixmap, 0), height = packer_measure(pixmap, 1);
  return kind == PACK_GUILLOTINE && width > height ? width : height;
}

static zx_value pack_compare(zx_value kind, zx_value args) {
  return zxv_number(pack_rank(u_at(args, 0), (int)zxv_as_number(kind)) -
                    pack_rank(u_at(args, 1), (int)zxv_as_number(kind)));
}

static zx_value pack_sort(zx_value kind, zx_value args) {
  zx_value compare = zxv_record("compare", zxv_bind(pack_compare, kind));
  return gdx_invoke(u_at(args, 0), "sort", zxv_list(compare));
}

static zx_value pack_place(zx_value kind, zx_value args) {
  return zxv_truth(kind) ? pack_skyline(u_at(args, 0), u_at(args, 2))
                         : pack_guillotine(u_at(args, 0), u_at(args, 2));
}

static const char *pack_names[] = {PACKER_NAME ".GuillotineStrategy",
                                   PACKER_NAME ".SkylineStrategy"};

static zx_value pack_new(zx_value kind, zx_value args) {
  zx_value self =
      zxv_record("sort", zxv_bind(pack_sort, kind), "pack", zxv_bind(pack_place, kind));
  gdx_implement(self, PACKER_NAME ".PackStrategy");
  return gdx_identify(self, pack_names[(int)zxv_as_number(kind)]);
}

static zx_value pack_class(int kind) {
  return gdx_register(zxv_bind(pack_new, zxv_number(kind)), pack_names[kind],
                      GDX_MEMBER | GDX_STATIC | GDX_DEFAULT_CTOR,
                      PACKER_NAME ".PackStrategy");
}
#endif
