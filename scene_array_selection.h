#ifndef GDX_SCENE_ARRAY_SELECTION_H
#define GDX_SCENE_ARRAY_SELECTION_H

static zx_value array_selection_validate(zx_value self, zx_value args) {
  zx_value array = u_get(self, "itemsArray"), set = u_get(self, "selected");
  if (!u_num(array, "size")) {
    return zxv_method0(self, "clear");
  }
  int changed = 0;
  zx_value iterator = zxv_method0(set, "iterator");
  while (zxv_truth(zxv_method0(iterator, "hasNext"))) {
    zx_value item = zxv_method0(iterator, "next");
    if (!zxv_truth(zxv_method2(array, "contains", item, zxv_boolean(0)))) {
      zxv_method0(iterator, "remove");
      changed = 1;
    }
  }
  if (zxv_truth(u_get(self, "required")) && !u_num(set, "size")) {
    zxv_method1(self, "set", zxv_method0(array, "first"));
  } else if (changed) {
    zxv_method0(self, "changed");
  }
  return zxv_undefined();
}

static zx_value array_selection_choose(zx_value self, zx_value args) {
  zx_value item = u_at(args, 0);
  selection_item(item);
  if (zxv_truth(u_get(self, "disabled"))) {
    return zxv_undefined();
  }
  if (!zxv_truth(u_get(self, "rangeSelect")) || !zxv_truth(u_get(self, "multiple"))) {
    return selection_mutate(self, SEL_CHOOSE, item);
  }
  zx_value array = u_get(self, "itemsArray"), set = u_get(self, "selected");
  zx_value start = u_get(self, "rangeStart");
  if (u_num(set, "size") && selection_modifier(59, 60) && !u_is_null(start)) {
    int from = zxv_as_number(zxv_method2(array, "indexOf", start, zxv_boolean(0)));
    if (from >= 0) {
      int to = zxv_as_number(zxv_method2(array, "indexOf", item, zxv_boolean(0)));
      zx_value old = zxv_call1(zxv_import("./collections.c", "OrderedSet"), set);
      if (!selection_modifier(129, 130)) {
        zxv_method1(set, "clear", zxv_number(8));
      }
      for (int i = from < to ? from : to; i <= (from > to ? from : to); i++) {
        zxv_method1(set, "add", zxv_method1(array, "get", zxv_number(i)));
      }
      if (zxv_truth(zxv_method0(self, "fireChangeEvent"))) {
        zxv_method0(set, "clear");
        zxv_method1(set, "addAll", old);
      } else {
        zxv_method0(self, "changed");
      }
      u_set(self, "rangeStart", start);
      return zxv_undefined();
    }
  }
  selection_mutate(self, SEL_CHOOSE, item);
  u_set(self, "rangeStart", item);
  return zxv_undefined();
}

static zx_value array_selection_new(zx_value binding, zx_value args) {
  zx_value self = selection_new(binding, args);
  u_set(self, "itemsArray", u_at(args, 0));
  u_set(self, "rangeStart", zxv_null());
  u_set(self, "rangeSelect", zxv_boolean(1));

  zx_value methods;
  if (gdx_class(self, "array_selection", 0, &methods)) {
    gdx_share_self(methods, "choose", array_selection_choose);
    gdx_share_self(methods, "validate", array_selection_validate);
    scene_share_property(methods, "rangeSelect", "getRangeSelect", "setRangeSelect", 4);
    gdx_identify(methods, SCENE_BASE "utils.ArraySelection");
  }

  return self;
}
#endif
