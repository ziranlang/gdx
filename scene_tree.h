#ifndef GDX_SCENE_TREE_H
#define GDX_SCENE_TREE_H
#define TREE_NAME SCENE_BASE "ui.Tree"

/* Nodes hold the hierarchy while a tree's actor list holds only the rows that
 * are currently expanded, in display order. Node methods are looked up on the
 * node so a subclass can replace its height, value or selectability. */
static int tree_size(zx_value nodes) {
  return u_num(nodes, "size");
}

static zx_value node_tree(zx_value node) {
  zx_value actor = u_get(node, "_actor");
  if (u_is_null(actor)) {
    contract_error("NullPointerException");
  }
  zx_value parent = u_get(actor, "parent");
  return u_is_null(parent) || u_is_undefined(u_get(parent, "_rootNodes")) ? zxv_null()
                                                                          : parent;
}

static int node_row(zx_value node) {
  return zxv_as_number(zxv_method0(u_get(node, "_actor"), "getZIndex"));
}

static int node_expanded(zx_value node) {
  return zxv_truth(u_get(node, "_expanded"));
}

static int node_count(zx_value node) {
  int count = 1;
  zx_value nodes = u_get(node, "_children");
  for (int i = 0; node_expanded(node) && i < tree_size(nodes); i++) {
    count += node_count(scene_child(nodes, i));
  }
  return count;
}

/* Shows a node and its open children at a row and tells how many rows that took. */
static int node_attach(zx_value node, zx_value tree, int row) {
  return zxv_as_number(zxv_method2(node, "addToTree", tree, zxv_number(row)));
}

static void node_detach(zx_value node, zx_value tree, int row) {
  zxv_method2(node, "removeFromTree", tree, zxv_number(row));
}

static zx_value node_add_rows(zx_value unused, zx_value args) {
  zx_value node = hook_self(args), tree = u_at(args, 1);
  int row = u_int(args, 2);
  zxv_method2(tree, "addActorAt", zxv_number(row), u_get(node, "_actor"));
  int next = row + 1;
  zx_value nodes = u_get(node, "_children");
  for (int i = 0; node_expanded(node) && i < tree_size(nodes); i++) {
    next += node_attach(scene_child(nodes, i), tree, next);
  }
  return zxv_number(next - row);
}

static zx_value node_remove_rows(zx_value unused, zx_value args) {
  zx_value node = hook_self(args), tree = u_at(args, 1);
  int row = u_int(args, 2);
  zxv_method2(tree, "removeActorAt", zxv_number(row), zxv_boolean(1));
  zx_value nodes = u_get(node, "_children");
  for (int i = 0; node_expanded(node) && i < tree_size(nodes); i++) {
    node_detach(scene_child(nodes, i), tree, row);
  }
  return zxv_undefined();
}

static void tree_rows(zx_value nodes, zx_value tree, int row, int attach) {
  for (int i = 0; i < tree_size(nodes); i++) {
    if (attach) {
      row += node_attach(scene_child(nodes, i), tree, row);
    } else {
      node_detach(scene_child(nodes, i), tree, row);
    }
  }
}

/* A row goes before its next sibling, or after every row its previous sibling
 * currently shows. */
static int tree_slot(zx_value nodes, int index, int first) {
  if (index == 0) {
    return first;
  }
  if (index < tree_size(nodes) - 1) {
    return node_row(scene_child(nodes, index + 1));
  }
  zx_value before = scene_child(nodes, index - 1);
  return node_row(before) + node_count(before);
}

static void node_expand(zx_value node, int expanded) {
  if (expanded == node_expanded(node)) {
    return;
  }
  u_set(node, "_expanded", zxv_boolean(expanded));
  zx_value nodes = u_get(node, "_children");
  if (tree_size(nodes)) {
    zx_value tree = node_tree(node);
    if (!u_is_null(tree)) {
      tree_rows(nodes, tree, node_row(node) + 1, expanded);
    }
  }
}

static void node_insert(zx_value self, int index, zx_value child) {
  zx_value nodes = u_get(self, "_children");
  u_set(child, "_parent", self);
  zxv_method2(nodes, "insert", zxv_number(index), child);
  if (node_expanded(self)) {
    zx_value tree = node_tree(self);
    if (!u_is_null(tree)) {
      node_attach(child, tree, tree_slot(nodes, index, node_row(self) + 1));
    }
  }
}

static void node_remove(zx_value self, zx_value child) {
  if (zxv_truth(zxv_method2(u_get(self, "_children"), "removeValue", child,
                            zxv_boolean(1))) &&
      node_expanded(self)) {
    zx_value tree = node_tree(self);
    if (!u_is_null(tree)) {
      node_detach(child, tree, node_row(child));
    }
  }
}

static int tree_equal(zx_value a, zx_value b) {
  zx_value equals =
      zxv_value_type(a) == ZXV_OBJECT ? u_get(a, "equals") : zxv_undefined();
  return u_is_function(equals) ? zxv_truth(zxv_method1(a, "equals", b))
                               : zxv_equal(a, b);
}

static zx_value tree_find(zx_value nodes, zx_value value) {
  for (int i = 0; i < tree_size(nodes); i++) {
    zx_value node = scene_child(nodes, i);
    if (tree_equal(value, u_get(node, "_value"))) {
      return node;
    }
  }
  for (int i = 0; i < tree_size(nodes); i++) {
    zx_value found = tree_find(u_get(scene_child(nodes, i), "_children"), value);
    if (!u_is_null(found)) {
      return found;
    }
  }
  return zxv_null();
}

/* libGDX lists every expanded node, deepest first, although its helper returns
 * a flag that suggests ancestors of expanded nodes would be left out. */
static void tree_expanded(zx_value nodes, zx_value values) {
  for (int i = 0; i < tree_size(nodes); i++) {
    zx_value node = scene_child(nodes, i);
    if (node_expanded(node)) {
      tree_expanded(u_get(node, "_children"), values);
      zxv_method1(values, "add", u_get(node, "_value"));
    }
  }
}

static void tree_restore(zx_value self, zx_value values) {
  for (int i = 0; i < tree_size(values); i++) {
    zx_value node = zxv_method1(self, "findNode", scene_child(values, i));
    if (!u_is_null(node)) {
      zxv_method1(node, "setExpanded", zxv_boolean(1));
      zxv_method0(node, "expandTo");
    }
  }
}

static void tree_expand_all(zx_value nodes, int expanded) {
  for (int i = 0; i < tree_size(nodes); i++) {
    zx_value node = scene_child(nodes, i);
    if (expanded) {
      zxv_method0(node, "expandAll");
    } else {
      zxv_method1(node, "setExpanded", zxv_boolean(0));
      tree_expand_all(u_get(node, "_children"), 0);
    }
  }
}

static void node_required(zx_value value, const char *message) {
  if (u_is_null(value) || u_is_undefined(value)) {
    bar_invalid(zxv_string(message));
  }
}

static int node_within(zx_value node, zx_value ancestor) {
  while (!u_is_null(node)) {
    if (zxv_equal(node, ancestor)) {
      return 1;
    }
    node = u_get(node, "_parent");
  }
  return 0;
}

enum {
  TN_EXPAND,
  TN_ADD,
  TN_ADD_ALL,
  TN_INSERT,
  TN_REMOVE,
  TN_CLEAR,
  TN_TREE,
  TN_ACTOR,
  TN_HAS,
  TN_UPDATE,
  TN_LEVEL,
  TN_FIND,
  TN_COLLAPSE_ALL,
  TN_EXPAND_ALL,
  TN_EXPAND_TO,
  TN_VALUES,
  TN_RESTORE,
  TN_ASCENDANT,
  TN_DESCENDANT
};

static zx_value node_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0), nodes = u_get(self, "_children");
  int op = u_int(binding, 1);
  switch (op) {
  case TN_EXPAND:
    node_expand(self, zxv_truth(a));
    break;
  case TN_ADD:
    zxv_method2(self, "insert", zxv_number(tree_size(nodes)), a);
    break;
  case TN_ADD_ALL:
    for (int i = 0, n = tree_size(a); i < n; i++) {
      zxv_method2(self, "insert", zxv_number(tree_size(nodes)), scene_child(a, i));
    }
    break;
  case TN_INSERT:
    node_insert(self, u_int(args, 0), u_at(args, 1));
    break;
  case TN_REMOVE: {
    if (zxv_length(args)) {
      node_remove(self, a);
      break;
    }
    zx_value tree = node_tree(self), parent = u_get(self, "_parent");
    if (!u_is_null(tree)) {
      zxv_method1(tree, "remove", self);
    } else if (!u_is_null(parent)) {
      zxv_method1(parent, "remove", self);
    }
    break;
  }
  case TN_CLEAR:
  case TN_UPDATE:
    if (node_expanded(self)) {
      zx_value tree = node_tree(self);
      if (!u_is_null(tree)) {
        tree_rows(nodes, tree, node_row(self) + 1, 0);
        if (op == TN_UPDATE) {
          tree_rows(nodes, tree, node_row(self) + 1, 1);
        }
      }
    }
    if (op == TN_CLEAR) {
      zxv_method0(nodes, "clear");
    }
    break;
  case TN_TREE:
    return node_tree(self);
  case TN_ACTOR: {
    zx_value next = scene_actor_ref(a);
    if (!u_is_null(u_get(self, "_actor"))) {
      zx_value tree = node_tree(self);
      if (!u_is_null(tree)) {
        zx_value row = zxv_number(node_row(self));
        zxv_method2(tree, "removeActorAt", row, zxv_boolean(1));
        zxv_method2(tree, "addActorAt", row, next);
      }
    }
    u_set(self, "_actor", next);
    break;
  }
  case TN_HAS:
    return zxv_boolean(tree_size(nodes) > 0);
  case TN_LEVEL: {
    int level = 0;
    zx_value node = self;
    do {
      level++;
      node = zxv_method0(node, "getParent");
    } while (!u_is_null(node));
    return zxv_number(level);
  }
  case TN_FIND:
    node_required(a, "value cannot be null.");
    return tree_equal(a, u_get(self, "_value")) ? self : tree_find(nodes, a);
  case TN_COLLAPSE_ALL:
  case TN_EXPAND_ALL:
    zxv_method1(self, "setExpanded", zxv_boolean(op == TN_EXPAND_ALL));
    tree_expand_all(nodes, op == TN_EXPAND_ALL);
    break;
  case TN_EXPAND_TO:
    for (zx_value node = u_get(self, "_parent"); !u_is_null(node);
         node = u_get(node, "_parent")) {
      zxv_method1(node, "setExpanded", zxv_boolean(1));
    }
    break;
  case TN_VALUES:
    if (node_expanded(self)) {
      tree_expanded(nodes, a);
      zxv_method1(a, "add", u_get(self, "_value"));
    }
    break;
  case TN_RESTORE:
    tree_restore(self, a);
    break;
  case TN_ASCENDANT:
  case TN_DESCENDANT:
    node_required(a, "node cannot be null.");
    return zxv_boolean(op == TN_ASCENDANT ? node_within(a, self)
                                          : node_within(self, a));
  }
  return zxv_undefined();
}

static zx_value node_new(zx_value binding, zx_value args) {
  zx_value self = zxv_object(), actor = zxv_null();
  if (zxv_length(args) && !u_is_undefined(u_at(args, 0))) {
    actor = scene_actor_ref(u_at(args, 0));
    node_required(actor, "actor cannot be null.");
  }
  u_set(self, "_actor", actor);
  u_set(self, "_parent", zxv_null());
  u_set(
      self, "_children",
      zxv_call2(zxv_import("./collections.c", "Array"), zxv_boolean(1), zxv_number(0)));
  u_set(self, "_expanded", zxv_boolean(0));
  u_set(self, "_selectable", zxv_boolean(1));
  u_set(self, "_icon", zxv_null());
  u_set(self, "_value", zxv_null());
  u_number(self, "_height", 0);

  zx_value methods;
  if (gdx_class(self, "node", 0, &methods)) {
    static const char *const names[] = {"setExpanded",
                                        "add",
                                        "addAll",
                                        "insert",
                                        "remove",
                                        "clearChildren",
                                        "getTree",
                                        "setActor",
                                        "hasChildren",
                                        "updateChildren",
                                        "getLevel",
                                        "findNode",
                                        "collapseAll",
                                        "expandAll",
                                        "expandTo",
                                        "findExpandedValues",
                                        "restoreExpandedValues",
                                        "isAscendantOf",
                                        "isDescendantOf"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], node_method, i, 0);
    }
    scene_share_read(methods, "_actor", "getActor");
    scene_share_read(methods, "_parent", "getParent");
    scene_share_read(methods, "_children", "getChildren");
    scene_share_read(methods, "_expanded", "isExpanded");
    scene_share_read(methods, "_height", "getHeight");
    scene_share_property(methods, "_selectable", "isSelectable", "setSelectable", 4);
    scene_share_property(methods, "_icon", "getIcon", "setIcon", 5);
    scene_share_property(methods, "_value", "getValue", "setValue", 5);
    hook_share(methods, node_hooks);
    gdx_identify(methods, TREE_NAME ".Node");
  }

  return self;
}

static float tree_marker(zx_value self) {
  zx_value style = u_get(self, "_style");
  static const char *const names[] = {"plus", "minus", "plusOver", "minusOver"};
  float width = 0;
  for (int i = 0; i < 4; i++) {
    zx_value art = u_get(style, names[i]);
    if (i < 2 && u_is_null(art)) {
      contract_error("NullPointerException");
    }
    width = fmaxf(width, label_edge(art, "getMinWidth"));
  }
  return width;
}

static void tree_measure(zx_value self, zx_value nodes, float indent, float *size) {
  float gap = u_num(self, "_ySpacing"),
        spacing = (float)u_num(self, "_iconLeft") + (float)u_num(self, "_iconRight");
  for (int i = 0; i < tree_size(nodes); i++) {
    zx_value node = scene_child(nodes, i), actor = u_get(node, "_actor"),
             icon = u_get(node, "_icon");
    float width = indent + size[2] + pane_size(actor, 0, 1),
          height = pane_size(actor, 1, 1);
    if (!u_is_null(icon)) {
      width += spacing + label_edge(icon, "getMinWidth");
      height = fmaxf(height, label_edge(icon, "getMinHeight"));
    }
    u_number(node, "_height", height);
    size[0] = fmaxf(size[0], width);
    size[1] += height + gap;
    if (node_expanded(node)) {
      tree_measure(self, u_get(node, "_children"),
                   indent + (float)u_num(self, "_indent"), size);
    }
  }
}

static void tree_compute(zx_value self) {
  if (zxv_truth(u_get(self, "_sizeInvalid"))) {
    u_set(self, "_sizeInvalid", zxv_boolean(0));
    float marker = tree_marker(self), size[] = {marker, 0, marker};
    tree_measure(self, u_get(self, "_rootNodes"), 0, size);
    u_number(self, "_prefWidth",
             size[0] + ((float)u_num(self, "_left") + (float)u_num(self, "_right")));
    u_number(self, "_prefHeight", size[1]);
  }
}

static float tree_place(zx_value self, zx_value nodes, float indent, float y,
                        float marker) {
  float left = u_num(self, "_iconLeft"),
        spacing = left + (float)u_num(self, "_iconRight");
  for (int i = 0; i < tree_size(nodes); i++) {
    zx_value node = scene_child(nodes, i), actor = u_get(node, "_actor"),
             icon = u_get(node, "_icon");
    float x = indent + marker;
    x += u_is_null(icon) ? left : spacing + label_edge(icon, "getMinWidth");
    if (u_is_function(u_get(actor, "pack"))) {
      zxv_method0(actor, "pack");
    }
    y -= (float)zxv_as_number(zxv_method0(node, "getHeight"));
    zxv_method2(actor, "setPosition", zxv_number(x), zxv_number(y));
    y -= (float)u_num(self, "_ySpacing");
    if (node_expanded(node)) {
      y = tree_place(self, u_get(node, "_children"),
                     indent + (float)u_num(self, "_indent"), y, marker);
    }
  }
  return y;
}

enum {
  TREE_BACKGROUND,
  TREE_ICONS,
  TREE_SELECTION,
  TREE_OVER,
  TREE_ICON,
  TREE_MARKER,
  TREE_MARKER_ART
};

/* Arguments are the tree, the node and the left edge of its icon. */
static zx_value tree_marker_art(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), node = u_at(args, 1), style = u_get(self, "_style"),
           game = zxv_import("./game.c", "Gdx");
  int open = node_expanded(node);
  if (zxv_equal(node, u_get(self, "_overNode")) &&
      zxv_equal(zxv_method0(u_get(game, "app"), "getType"),
                u_get(zxv_import("./contracts.c", "ApplicationType"), "Desktop")) &&
      (!zxv_truth(u_get(u_get(self, "_selection"), "multiple")) ||
       (!selection_modifier(129, 130) && !selection_modifier(59, 60)))) {
    zx_value point =
        zxv_call2(zxv_import("./gdx.c", "Vector2"),
                  zxv_method0(u_get(game, "input"), "getX"), zxv_number(0));
    zxv_method1(self, "screenToLocalCoordinates", point);
    float x = (float)u_num(point, "x") + (float)u_num(self, "x");
    zx_value art = u_get(style, open ? "minusOver" : "plusOver");
    if (x >= 0 && x < u_at_number(args, 2) && !u_is_null(art)) {
      return art;
    }
  }
  return u_get(style, open ? "minus" : "plus");
}

/* Arguments are the tree, the node, a drawable, the batch and the place. */
static zx_value tree_fill(zx_value unused, zx_value args) {
  list_art(u_at(args, 3), u_at(args, 2), u_at_number(args, 4), u_at_number(args, 5),
           u_at_number(args, 6), u_at_number(args, 7));
  return zxv_undefined();
}

static zx_value tree_icon(zx_value unused, zx_value args) {
  zx_value art = u_at(args, 2);
  list_art(u_at(args, 3), art, u_at_number(args, 4), u_at_number(args, 5),
           label_edge(art, "getMinWidth"), label_edge(art, "getMinHeight"));
  return zxv_undefined();
}

static void tree_art(zx_value self, int hook, zx_value node, zx_value art,
                     zx_value batch, float x, float y, float height) {
  float rest = height - label_edge(art, "getMinHeight");
  hook_call(self, tree_hooks, hook,
            zxv_list(node, art, batch, zxv_number(x),
                     zxv_number(y + (float)floor((double)(rest / 2) + 0.5))));
}

static zx_value tree_background(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), batch = u_at(args, 1),
           bg = u_get(u_get(self, "_style"), "background");
  if (!u_is_null(bg)) {
    list_tint(batch, u_get(self, "color"), u_at_number(args, 2));
    list_art(batch, bg, u_num(self, "x"), u_num(self, "y"), u_num(self, "_width"),
             u_num(self, "_height"));
  }
  return zxv_undefined();
}

/* Arguments are the tree, the batch, its color in four parts, the parent or null, the
 * nodes, where they start and the width of the markers. */
static zx_value tree_icons(zx_value unused, zx_value args) {
  zx_value self = hook_self(args), batch = u_at(args, 1), nodes = u_at(args, 7),
           area = u_get(self, "cullingArea"), style = u_get(self, "_style"),
           selection = u_get(self, "_selection");
  float x = u_num(self, "x"), y = u_num(self, "y"), gap = u_num(self, "_ySpacing"),
        width = u_num(self, "_width"), indent = u_at_number(args, 8), edge = x + indent,
        left = edge + (float)u_at_number(args, 9) + (float)u_num(self, "_iconLeft");
  float row = 0;
  for (int i = 0; i < tree_size(nodes); i++) {
    zx_value node = scene_child(nodes, i), actor = u_get(node, "_actor"),
             icon = u_get(node, "_icon"), children = u_get(node, "_children");
    row = u_num(actor, "y");
    float height = u_num(node, "_height"), bottom = 0;
    int shown = 1;
    if (!u_is_null(area)) {
      bottom = u_num(area, "y");
      shown = row + height >= bottom && row <= bottom + (float)u_num(area, "height");
    }
    if (shown) {
      zx_value fill = u_get(style, "selection");
      int hook = TREE_SELECTION;
      if (u_is_null(fill) || !zxv_truth(zxv_method1(selection, "contains", node))) {
        fill = zxv_equal(node, u_get(self, "_overNode")) ? u_get(style, "over")
                                                         : zxv_null();
        hook = TREE_OVER;
      }
      if (!u_is_null(fill)) {
        hook_call(self, tree_hooks, hook,
                  zxv_list(node, fill, batch, zxv_number(x),
                           zxv_number(y + row - gap / 2), zxv_number(width),
                           zxv_number(height + gap)));
      }
      if (!u_is_null(icon)) {
        list_tint(batch, u_get(actor, "color"), u_at_number(args, 5));
        tree_art(self, TREE_ICON, node, icon, batch, left, y + row, height);
        draw_send(batch, "setColor",
                  zxv_list(u_at(args, 2), u_at(args, 3), u_at(args, 4), u_at(args, 5)));
      }
      if (tree_size(children)) {
        zx_value art = zxv_method2(self, "getExpandIcon", node, zxv_number(left));
        tree_art(self, TREE_MARKER, node, art, batch, edge, y + row, height);
      }
    } else if (row < bottom) {
      break;
    }
    if (node_expanded(node) && tree_size(children)) {
      hook_call(self, tree_hooks, TREE_ICONS,
                zxv_list(batch, u_at(args, 2), u_at(args, 3), u_at(args, 4),
                         u_at(args, 5), node, children,
                         zxv_number(indent + (float)u_num(self, "_indent")),
                         u_at(args, 9)));
    }
  }
  return zxv_number(row);
}

static zx_value tree_draw(zx_value self, zx_value args) {
  zx_value batch = u_at(args, 0), color = u_get(self, "color");
  float alpha = (float)u_num(color, "a") * (float)u_at_number(args, 1);
  hook_call(self, tree_hooks, TREE_BACKGROUND, args);
  zx_value call = zxv_list(batch, u_get(color, "r"), u_get(color, "g"),
                           u_get(color, "b"), zxv_number(alpha));
  draw_send(batch, "setColor",
            zxv_list(u_at(call, 1), u_at(call, 2), u_at(call, 3), u_at(call, 4)));
  u_push(call, zxv_null());
  u_push(call, u_get(self, "_rootNodes"));
  u_push(call, u_get(self, "_left"));
  u_push(call, zxv_number(tree_marker(self)));
  hook_call(self, tree_hooks, TREE_ICONS, call);
  return group_draw(self, args);
}

/* Returns the row position after these nodes, or -1 once a node is found. */
static float tree_locate(zx_value self, zx_value nodes, float y, float row,
                         zx_value *found) {
  float gap = u_num(self, "_ySpacing");
  for (int i = 0; i < tree_size(nodes); i++) {
    zx_value node = scene_child(nodes, i);
    float height = u_num(node, "_height");
    row -= (float)zxv_as_number(zxv_method0(node, "getHeight")) - height;
    if (y >= row - height - gap && y < row) {
      *found = node;
      return -1;
    }
    row -= height + gap;
    if (node_expanded(node)) {
      row = tree_locate(self, u_get(node, "_children"), y, row, found);
      if (row == -1) {
        return -1;
      }
    }
  }
  return row;
}

static zx_value tree_at(zx_value self, zx_value y) {
  zx_value found = zxv_null();
  tree_locate(self, u_get(self, "_rootNodes"), u_value_number(y),
              u_num(self, "_height"), &found);
  return found;
}

static void tree_select(zx_value self, zx_value nodes, float low, float high) {
  for (int i = 0; i < tree_size(nodes); i++) {
    zx_value node = scene_child(nodes, i);
    float y = u_num(u_get(node, "_actor"), "y");
    if (y < low) {
      break;
    }
    if (!zxv_truth(zxv_method0(node, "isSelectable"))) {
      continue;
    }
    if (y <= high) {
      zxv_method1(u_get(self, "_selection"), "add", node);
    }
    if (node_expanded(node)) {
      tree_select(self, u_get(node, "_children"), low, high);
    }
  }
}

static zx_value tree_clicked(zx_value self, zx_value args) {
  zx_value node = tree_at(self, u_at(args, 2)), selection = u_get(self, "_selection"),
           nodes = u_get(self, "_rootNodes"),
           down = zxv_method0(u_get(self, "_click"), "getTouchDownY");
  if (u_is_null(node) || !zxv_equal(node, tree_at(self, down))) {
    return zxv_undefined();
  }
  int multiple = zxv_truth(u_get(selection, "multiple"));
  if (multiple && zxv_truth(zxv_method0(selection, "notEmpty")) &&
      selection_modifier(59, 60)) {
    zx_value start = u_get(selection, "rangeStart");
    if (u_is_null(start)) {
      start = node;
    }
    if (!selection_modifier(129, 130)) {
      zxv_method0(selection, "clear");
    }
    float a = u_num(u_get(start, "_actor"), "y"), b = u_num(u_get(node, "_actor"), "y");
    tree_select(self, nodes, a > b ? b : a, a > b ? a : b);
    if (a <= b) {
      zxv_method0(zxv_method0(zxv_method0(selection, "items"), "orderedItems"),
                  "reverse");
    }
    zxv_method0(selection, "fireChangeEvent");
    u_set(selection, "rangeStart", start);
    return zxv_undefined();
  }
  if (tree_size(u_get(node, "_children")) &&
      (!multiple || !selection_modifier(129, 130))) {
    zx_value icon = u_get(node, "_icon");
    float x = u_num(u_get(node, "_actor"), "x");
    if (!u_is_null(icon)) {
      x -= (float)u_num(self, "_iconRight") + label_edge(icon, "getMinWidth");
    }
    if ((float)u_at_number(args, 1) < x) {
      zxv_method1(node, "setExpanded", zxv_boolean(!node_expanded(node)));
      return zxv_undefined();
    }
  }
  if (zxv_truth(zxv_method0(node, "isSelectable"))) {
    zxv_method1(selection, "choose", node);
    if (!zxv_truth(zxv_method0(selection, "isEmpty"))) {
      u_set(selection, "rangeStart", node);
    }
  }
  return zxv_undefined();
}

static zx_value tree_hover(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), other = u_at(args, 4);
  int op = u_int(binding, 1);
  if (op == INPUT_MOUSE) {
    zxv_method1(self, "setOverNode", tree_at(self, u_at(args, 2)));
    return zxv_boolean(0);
  }
  zxv_call(u_at(binding, 2), args);
  if (op == INPUT_ENTER) {
    zxv_method1(self, "setOverNode", tree_at(self, u_at(args, 2)));
  } else if (u_is_null(other) || u_is_undefined(other) ||
             !zxv_truth(zxv_method1(other, "isDescendantOf", self))) {
    zxv_method1(self, "setOverNode", zxv_null());
  }
  return zxv_undefined();
}

enum {
  TR_STYLE,
  TR_ADD,
  TR_INSERT,
  TR_REMOVE,
  TR_CLEAR,
  TR_INVALIDATE,
  TR_LAYOUT,
  TR_AT,
  TR_SELECTED,
  TR_SELECTED_VALUE,
  TR_UPDATE,
  TR_OVER_VALUE,
  TR_PADDING,
  TR_ICON_SPACING,
  TR_WIDTH,
  TR_HEIGHT,
  TR_VALUES,
  TR_RESTORE,
  TR_FIND,
  TR_COLLAPSE_ALL,
  TR_EXPAND_ALL
};

static zx_value tree_insert(zx_value self, int index, zx_value node) {
  zx_value nodes = u_get(self, "_rootNodes"), parent = u_get(node, "_parent");
  if (!u_is_null(parent)) {
    zxv_method1(parent, "remove", node);
    u_set(node, "_parent", zxv_null());
  } else {
    int old = zxv_as_number(zxv_method2(nodes, "indexOf", node, zxv_boolean(1)));
    if (old == index && old != -1) {
      return zxv_undefined();
    }
    if (old != -1) {
      index -= old < index;
      zxv_method1(nodes, "removeIndex", zxv_number(old));
      int row = node_row(node);
      if (row != -1) {
        node_detach(node, self, row);
      }
    }
  }
  zxv_method2(nodes, "insert", zxv_number(index), node);
  node_attach(node, self, tree_slot(nodes, index, 0));
  return zxv_undefined();
}

static zx_value tree_value(zx_value node) {
  return u_is_null(node) ? node : zxv_method0(node, "getValue");
}

static zx_value tree_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), a = u_at(args, 0),
           nodes = u_get(self, "_rootNodes"), selection = u_get(self, "_selection");
  int op = u_int(binding, 1);
  switch (op) {
  case TR_STYLE:
    u_set(self, "_style", a);
    if (u_num(self, "_indent") == 0) {
      u_number(self, "_indent", tree_marker(self));
    }
    break;
  case TR_ADD:
    zxv_method2(self, "insert", zxv_number(tree_size(nodes)), a);
    break;
  case TR_INSERT:
    return tree_insert(self, u_int(args, 0), u_at(args, 1));
  case TR_REMOVE: {
    zx_value parent = u_get(a, "_parent");
    if (!u_is_null(parent)) {
      zxv_method1(parent, "remove", a);
    } else if (zxv_truth(zxv_method2(nodes, "removeValue", a, zxv_boolean(1)))) {
      int row = node_row(a);
      if (row != -1) {
        node_detach(a, self, row);
      }
    }
    break;
  }
  case TR_CLEAR:
    zxv_call(u_at(binding, 2), args);
    zxv_method1(self, "setOverNode", zxv_null());
    zxv_method0(nodes, "clear");
    zxv_method0(selection, "clear");
    break;
  case TR_INVALIDATE:
    zxv_call(u_at(binding, 2), args);
    u_set(self, "_sizeInvalid", zxv_boolean(1));
    break;
  case TR_LAYOUT:
    tree_compute(self);
    tree_place(self, nodes, u_num(self, "_left"),
               (float)u_num(self, "_height") - (float)u_num(self, "_ySpacing") / 2,
               tree_marker(self));
    break;
  case TR_AT:
    return tree_at(self, a);
  case TR_SELECTED:
  case TR_SELECTED_VALUE: {
    zx_value node = zxv_method0(selection, "first");
    return op == TR_SELECTED ? node : tree_value(node);
  }
  case TR_UPDATE:
    for (int i = 0; i < tree_size(nodes); i++) {
      zx_value node = scene_child(nodes, i);
      int row = node_row(node);
      if (row != -1) {
        node_detach(node, self, row);
      }
    }
    tree_rows(nodes, self, 0, 1);
    break;
  case TR_OVER_VALUE:
    return tree_value(u_get(self, "_overNode"));
  case TR_PADDING:
  case TR_ICON_SPACING:
    u_number(self, op == TR_PADDING ? "_left" : "_iconLeft",
             (float)u_at_number(args, 0));
    u_number(self, op == TR_PADDING ? "_right" : "_iconRight",
             (float)u_at_number(args, zxv_length(args) > 1));
    break;
  case TR_WIDTH:
  case TR_HEIGHT:
    tree_compute(self);
    return u_get(self, op == TR_WIDTH ? "_prefWidth" : "_prefHeight");
  case TR_VALUES:
    tree_expanded(nodes, a);
    break;
  case TR_RESTORE:
    tree_restore(self, a);
    break;
  case TR_FIND:
    node_required(a, "value cannot be null.");
    return tree_find(nodes, a);
  case TR_COLLAPSE_ALL:
  case TR_EXPAND_ALL:
    tree_expand_all(nodes, op == TR_EXPAND_ALL);
    break;
  }
  return zxv_undefined();
}

/* Actor.remove() detaches the tree itself. remove(node) detaches a node. */
static zx_value tree_remove(zx_value binding, zx_value args) {
  return zxv_call(u_at(binding, zxv_length(args) > 0), args);
}

static zx_value tree_new(zx_value binding, zx_value args) {
  zx_value self = widget_new(zxv_list(u_at(binding, 0), zxv_number(1)), zxv_array()),
           click = zxv_call0(u_at(binding, 1)),
           selection = selection_new(zxv_null(), zxv_array());
  u_set(selection, "rangeStart", zxv_null());
  u_set(selection, "keepsRange", zxv_boolean(1));
  u_set(selection, "actor", self);
  u_set(selection, "multiple", zxv_boolean(1));
  u_set(self, "_selection", selection);
  u_set(self, "_click", click);
  u_set(self, "_rootNodes", zxv_call0(zxv_import("./collections.c", "Array")));
  u_set(self, "_overNode", zxv_null());
  u_set(self, "_sizeInvalid", zxv_boolean(1));
  static const char *const numbers[] = {"_left", "_right", "_indent", "_iconLeft",
                                        "_iconRight"};
  for (int i = 0; i < u_count(numbers); i++) {
    u_number(self, numbers[i], i < 3 ? 0 : 2);
  }
  u_number(self, "_ySpacing", 4);

  static const char *const names[] = {"setStyle",
                                      "add",
                                      "insert",
                                      "remove",
                                      "clearChildren",
                                      "invalidate",
                                      "layout",
                                      "getNodeAt",
                                      "getSelectedNode",
                                      "getSelectedValue",
                                      "updateRootNodes",
                                      "getOverValue",
                                      "setPadding",
                                      "setIconSpacing",
                                      "getPrefWidth",
                                      "getPrefHeight",
                                      "findExpandedValues",
                                      "restoreExpandedValues",
                                      "findNode",
                                      "collapseAll",
                                      "expandAll"};
  zx_value remove = u_get(self, "remove");
  for (int i = 0; i < u_count(names); i++) {
    zx_value base = u_get(self, names[i]);
    u_set(self, names[i], zxv_bind(tree_method, zxv_list(self, zxv_number(i), base)));
  }
  u_set(self, "remove", zxv_bind(tree_remove, zxv_list(remove, u_get(self, "remove"))));
  zx_value methods;
  if (gdx_class(self, "tree", 0, &methods)) {
    gdx_share_self(methods, "draw", tree_draw);
    gdx_implement(methods, SCENE_BASE "ui.Styleable");
    scene_share_read(methods, "_style", "getStyle");
    scene_share_read(methods, "_selection", "getSelection");
    scene_share_read(methods, "_click", "getClickListener");
    scene_share_read(methods, "_rootNodes", "getRootNodes");
    scene_share_read(methods, "_rootNodes", "getNodes");
    scene_share_property(methods, "_overNode", "getOverNode", "setOverNode", 5);
    scene_share_property(methods, "_indent", "getIndentSpacing", "setIndentSpacing", 0);
    scene_share_property(methods, "_ySpacing", "getYSpacing", "setYSpacing", 0);
    hook_share(methods, tree_hooks);
    gdx_identify(methods, TREE_NAME);
  }

  u_set(click, "clicked", zxv_bind(tree_clicked, self));
  int hover[] = {INPUT_MOUSE, INPUT_ENTER, INPUT_EXIT};
  for (int i = 0; i < 3; i++) {
    const char *name = input_methods[hover[i]];
    u_set(
        click, name,
        zxv_bind(tree_hover, zxv_list(self, zxv_number(hover[i]), u_get(click, name))));
  }
  zxv_method1(self, "addListener", click);
  zxv_method1(self, "setStyle", skin_style(args, 0, TREE_NAME ".TreeStyle", "default"));

  return self;
}
#endif
