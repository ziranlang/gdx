#ifndef GDX_SCENE_HOOK_TABLE_H
#define GDX_SCENE_HOOK_TABLE_H

/* The methods of each kind of actor that a subclass may replace. */
static void scene_hooks_fill(void) {
  actor_hooks = zxv_array();
  HOOK(actor_hooks, "positionChanged", hook_nothing, 0);
  HOOK(actor_hooks, "sizeChanged", hook_nothing, 0);
  HOOK(actor_hooks, "scaleChanged", hook_nothing, 0);
  HOOK(actor_hooks, "rotationChanged", hook_nothing, 0);
  HOOK(actor_hooks, "setStage", actor_enter, 1);
  HOOK(actor_hooks, "setParent", actor_adopt, 1);
  HOOK(actor_hooks, "drawDebugBounds", actor_debug_bounds, 1);
  group_hooks = zxv_array();
  HOOK(group_hooks, "computeTransform", group_compute, 0);
  HOOK(group_hooks, "applyTransform", group_apply, 2);
  HOOK(group_hooks, "resetTransform", group_reset, 1);
  HOOK(group_hooks, "drawChildren", group_draw_children, 2);
  HOOK(group_hooks, "drawDebugChildren", group_debug_children, 1);
  HOOK(group_hooks, "childrenChanged", hook_nothing, 0);
  widget_hooks = zxv_array();
  HOOK(widget_hooks, "sizeChanged", widget_resized, 0);
  widget_group_hooks = zxv_array();
  HOOK(widget_group_hooks, "sizeChanged", widget_resized, 0);
  HOOK(widget_group_hooks, "childrenChanged", widget_children, 0);
  table_hooks = zxv_array();
  HOOK(table_hooks, "drawBackground", table_art_background, 4);
  stage_hooks = zxv_array();
  HOOK(stage_hooks, "actorRemoved", stage_removed, 1);
  HOOK(stage_hooks, "isInsideViewport", stage_inside, 2);
  selection_hooks = zxv_array();
  HOOK(selection_hooks, "changed", selection_changed, 0);
}

static void action_hooks_fill(void) {
  temporal_hooks = zxv_array();
  HOOK(temporal_hooks, "begin", hook_nothing, 0);
  HOOK(temporal_hooks, "end", hook_nothing, 0);
  HOOK(temporal_hooks, "update", hook_nothing, 1);
  relative_hooks = zxv_array();
  HOOK(relative_hooks, "begin", relative_begin, 0);
  HOOK(relative_hooks, "end", hook_nothing, 0);
  HOOK(relative_hooks, "update", relative_update, 1);
  HOOK(relative_hooks, "updateRelative", hook_nothing, 1);
  timed_hooks = zxv_array();
  HOOK(timed_hooks, "begin", action_begin, 0);
  HOOK(timed_hooks, "end", hook_nothing, 0);
  HOOK(timed_hooks, "update", action_update, 1);
  shifted_hooks = zxv_array();
  HOOK(shifted_hooks, "begin", relative_begin, 0);
  HOOK(shifted_hooks, "end", hook_nothing, 0);
  HOOK(shifted_hooks, "update", relative_update, 1);
  HOOK(shifted_hooks, "updateRelative", action_shift, 1);
  delegate_hooks = zxv_array();
  HOOK(delegate_hooks, "delegate", composition_delegate, 1);
}

static void control_hooks_fill(void) {
  button_group_hooks = zxv_array();
  HOOK(button_group_hooks, "canCheck", button_may_check, 2);
  skin_hooks = zxv_array();
  HOOK(skin_hooks, "getJsonLoader", skin_file_loader, 1);
  button_hooks = zxv_array();
  HOOK(button_hooks, "getBackgroundDrawable", button_background, 0);
  text_button_hooks = zxv_array();
  HOOK(text_button_hooks, "newLabel", text_button_label_new, 2);
  HOOK(text_button_hooks, "getFontColor", text_button_color, 0);
  image_button_hooks = zxv_array();
  HOOK(image_button_hooks, "newImage", image_button_image, 0);
  HOOK(image_button_hooks, "getImageDrawable", image_button_art, 0);
  HOOK(image_button_hooks, "updateImage", image_button_update, 0);
  bar_hooks = zxv_array();
  HOOK(bar_hooks, "getBackgroundDrawable", bar_get_background, 0);
  HOOK(bar_hooks, "getKnobDrawable", bar_knob, 0);
  HOOK(bar_hooks, "getKnobBeforeDrawable", bar_knob_before, 0);
  HOOK(bar_hooks, "getKnobAfterDrawable", bar_knob_after, 0);
  HOOK(bar_hooks, "getKnobPosition", bar_position, 0);
  HOOK(bar_hooks, "round", bar_rounded, 1);
  HOOK(bar_hooks, "clamp", bar_clamped, 1);
  slider_hooks = zxv_array();
  HOOK(slider_hooks, "snap", slider_snap, 1);
  list_hooks = zxv_array();
  HOOK(list_hooks, "drawBackground", list_background, 2);
  HOOK(list_hooks, "drawSelection", list_selection, 6);
  HOOK(list_hooks, "drawItem", list_item, 7);
  label_hooks = zxv_array();
  HOOK(label_hooks, "computePrefSize", label_compute, 1);
  HOOK(label_hooks, "getBitmapFontCache", label_cache, 0);
  split_hooks = zxv_array();
  HOOK(split_hooks, "clampSplitAmount", pane_clamp, 0);
}

static void pane_hooks_fill(void) {
  scroll_hooks = zxv_array();
  HOOK(scroll_hooks, "scrollX", scroll_put_x, 1);
  HOOK(scroll_hooks, "scrollY", scroll_put_y, 1);
  HOOK(scroll_hooks, "visualScrollX", scroll_see_x, 1);
  HOOK(scroll_hooks, "visualScrollY", scroll_see_y, 1);
  HOOK(scroll_hooks, "addCaptureListener", scroll_add_capture, 1);
  HOOK(scroll_hooks, "getFlickScrollListener", scroll_flick, 0);
  HOOK(scroll_hooks, "addScrollListener", scroll_add_wheel, 0);
  HOOK(scroll_hooks, "getMouseWheelX", scroll_wheel_x, 0);
  HOOK(scroll_hooks, "getMouseWheelY", scroll_wheel_y, 0);
  HOOK(scroll_hooks, "smoothScroll", scroll_smooth, 2);
  HOOK(scroll_hooks, "drawScrollBars", scroll_draw_bars, 5);
  select_hooks = zxv_array();
  HOOK(select_hooks, "getBackgroundDrawable", select_background, 0);
  HOOK(select_hooks, "getFontColor", select_color, 0);
  HOOK(select_hooks, "drawItem", select_item, 6);
  HOOK(select_hooks, "newScrollPane", select_pane_make, 0);
  HOOK(select_hooks, "onShow", select_on_show, 2);
  HOOK(select_hooks, "onHide", select_on_hide, 1);
  HOOK(select_hooks, "setStage", select_enter, 1);
  select_pane_hooks = zxv_array();
  HOOK(select_pane_hooks, "newList", select_list_new, 0);
  HOOK(select_pane_hooks, "setStage", select_pane_enter, 1);
  tree_hooks = zxv_array();
  HOOK(tree_hooks, "drawBackground", tree_background, 2);
  HOOK(tree_hooks, "drawIcons", tree_icons, 9);
  HOOK(tree_hooks, "drawSelection", tree_fill, 7);
  HOOK(tree_hooks, "drawOver", tree_fill, 7);
  HOOK(tree_hooks, "drawIcon", tree_icon, 5);
  HOOK(tree_hooks, "drawExpandIcon", tree_icon, 5);
  HOOK(tree_hooks, "getExpandIcon", tree_marker_art, 2);
  node_hooks = zxv_array();
  HOOK(node_hooks, "addToTree", node_add_rows, 2);
  HOOK(node_hooks, "removeFromTree", node_remove_rows, 2);
  window_hooks = zxv_array();
  HOOK(window_hooks, "newLabel", window_label_new, 2);
  HOOK(window_hooks, "drawBackground", window_background, 4);
  HOOK(window_hooks, "drawStageBackground", window_stage_art, 6);
  dialog_hooks = zxv_array();
  HOOK(dialog_hooks, "setStage", dialog_stage, 1);
  particle_hooks = zxv_array();
  HOOK(particle_hooks, "scaleChanged", particle_actor_scaled, 0);
}

static void field_hooks_fill(void) {
  field_hooks = zxv_array();
  HOOK(field_hooks, "initialize", field_initialize, 0);
  HOOK(field_hooks, "createInputListener", field_create_listener, 0);
  HOOK(field_hooks, "letterUnderCursor", field_letter, 1);
  HOOK(field_hooks, "isWordCharacter", field_word_character, 1);
  HOOK(field_hooks, "wordUnderCursor", field_word, 1);
  HOOK(field_hooks, "calculateOffsets", field_update_offsets, 0);
  HOOK(field_hooks, "getBackgroundDrawable", field_background, 0);
  HOOK(field_hooks, "getTextY", field_text_y, 2);
  HOOK(field_hooks, "drawBackground", field_draw_background, 6);
  HOOK(field_hooks, "drawSelection", field_draw_selection, 5);
  HOOK(field_hooks, "drawText", field_draw_text, 4);
  HOOK(field_hooks, "drawMessageText", field_draw_message, 5);
  HOOK(field_hooks, "drawCursor", field_draw_cursor, 5);
  HOOK(field_hooks, "updateDisplayText", field_update_display, 0);
  HOOK(field_hooks, "moveCursor", field_move, 2);
  HOOK(field_hooks, "continueCursor", field_continue, 2);
  area_hooks = zxv_array();
  HOOK(area_hooks, "initialize", area_initialize, 0);
  HOOK(area_hooks, "createInputListener", area_create_listener, 0);
  HOOK(area_hooks, "letterUnderCursor", area_letter, 1);
  HOOK(area_hooks, "sizeChanged", area_resized, 0);
  HOOK(area_hooks, "getTextY", area_text_y, 2);
  HOOK(area_hooks, "drawSelection", area_draw_selection, 5);
  HOOK(area_hooks, "drawText", area_draw_text, 4);
  HOOK(area_hooks, "drawCursor", area_draw_cursor, 5);
  HOOK(area_hooks, "calculateOffsets", area_offsets, 0);
  HOOK(area_hooks, "moveCursor", area_move, 2);
  HOOK(area_hooks, "continueCursor", area_continue, 2);
  field_listener_hooks = zxv_array();
  HOOK(field_listener_hooks, "setCursorPosition", listener_cursor, 2);
  HOOK(field_listener_hooks, "goHome", listener_home, 1);
  HOOK(field_listener_hooks, "goEnd", listener_end, 1);
  HOOK(field_listener_hooks, "scheduleKeyRepeatTask", listener_repeat, 1);
  HOOK(field_listener_hooks, "checkFocusTraversal", listener_traverse, 1);
  area_listener_hooks = zxv_array();
  HOOK(area_listener_hooks, "setCursorPosition", area_cursor, 2);
  HOOK(area_listener_hooks, "goHome", area_home, 1);
  HOOK(area_listener_hooks, "goEnd", area_end, 1);
  HOOK(area_listener_hooks, "checkFocusTraversal", area_traverse, 1);
}

#endif
