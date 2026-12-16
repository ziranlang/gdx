#include <string.h>
#include "value.h"

/* Headless libGDX model/style records. Public values and copy ownership are
 * represented by core portable objects/arrays; rendering stays in host providers. */
typedef struct {
  const char *name;
  int type;
  double initial;
  int nested;
} GdxRecordField;

typedef struct {
  const char *name;
  const GdxRecordField *fields;
  int count;
  const char *const *positional;
  int arguments;
} GdxRecordType;

static zx_value record_value(int kind, zx_value args);

static void record_null(void) {
  zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
}

#include "records_vertex.h"

static zx_value constants_ModelTexture(void) {
  zx_value result = zxv_object();
  u_set(result, "USAGE_UNKNOWN", zxv_number(0));
  u_set(result, "USAGE_NONE", zxv_number(1));
  u_set(result, "USAGE_DIFFUSE", zxv_number(2));
  u_set(result, "USAGE_EMISSIVE", zxv_number(3));
  u_set(result, "USAGE_AMBIENT", zxv_number(4));
  u_set(result, "USAGE_SPECULAR", zxv_number(5));
  u_set(result, "USAGE_SHININESS", zxv_number(6));
  u_set(result, "USAGE_NORMAL", zxv_number(7));
  u_set(result, "USAGE_BUMP", zxv_number(8));
  u_set(result, "USAGE_TRANSPARENCY", zxv_number(9));
  u_set(result, "USAGE_REFLECTION", zxv_number(10));
  return result;
}

static zx_value record_color(zx_value args) {
  return zxv_call(zxv_import("./color.c", "Color"), args);
}

static const GdxRecordField fields_Glyph[] = {
    {"id", 1, 0.0, -1},      {"srcX", 1, 0.0, -1},     {"srcY", 1, 0.0, -1},
    {"width", 1, 0.0, -1},   {"height", 1, 0.0, -1},   {"u", 0, 0.0, -1},
    {"v", 0, 0.0, -1},       {"u2", 0, 0.0, -1},       {"v2", 0, 0.0, -1},
    {"xoffset", 1, 0.0, -1}, {"yoffset", 1, 0.0, -1},  {"xadvance", 1, 0.0, -1},
    {"kerning", 5, 0, -1},   {"fixedWidth", 4, 0, -1}, {"page", 1, 0.0, -1},
};
static const GdxRecordField fields_ModelAnimation[] = {
    {"id", 5, 0, -1},
    {"nodeAnimations", 8, 0, -1},
};
static const GdxRecordField fields_ModelData[] = {
    {"id", 5, 0, -1},        {"version", 9, 0, -1}, {"meshes", 8, 0, -1},
    {"materials", 8, 0, -1}, {"nodes", 8, 0, -1},   {"animations", 8, 0, -1},
};
static const GdxRecordField fields_ModelMaterial[] = {
    {"id", 5, 0, -1},         {"type", 5, 0, -1},        {"ambient", 6, 0, -1},
    {"diffuse", 6, 0, -1},    {"specular", 6, 0, -1},    {"emissive", 6, 0, -1},
    {"reflection", 6, 0, -1}, {"shininess", 0, 0.0, -1}, {"opacity", 0, 1.0, -1},
    {"textures", 5, 0, -1},
};
static const GdxRecordField fields_ModelMesh[] = {
    {"id", 5, 0, -1},
    {"attributes", 5, 0, -1},
    {"vertices", 5, 0, -1},
    {"parts", 5, 0, -1},
};
static const GdxRecordField fields_ModelMeshPart[] = {
    {"id", 5, 0, -1},
    {"indices", 5, 0, -1},
    {"primitiveType", 1, 0.0, -1},
};
static const GdxRecordField fields_ModelNode[] = {
    {"id", 5, 0, -1},       {"translation", 5, 0, -1}, {"rotation", 5, 0, -1},
    {"scale", 5, 0, -1},    {"meshId", 5, 0, -1},      {"parts", 5, 0, -1},
    {"children", 5, 0, -1},
};
static const GdxRecordField fields_ModelNodeAnimation[] = {
    {"nodeId", 5, 0, -1},
    {"translation", 5, 0, -1},
    {"rotation", 5, 0, -1},
    {"scaling", 5, 0, -1},
};
static const GdxRecordField fields_ModelNodeKeyframe[] = {
    {"keytime", 0, 0.0, -1},
    {"value", 5, 0, -1},
};
static const GdxRecordField fields_ModelNodePart[] = {
    {"materialId", 5, 0, -1},
    {"meshPartId", 5, 0, -1},
    {"bones", 5, 0, -1},
    {"uvMapping", 5, 0, -1},
};
static const GdxRecordField fields_ModelTexture[] = {
    {"id", 5, 0, -1},        {"fileName", 5, 0, -1}, {"uvTranslation", 5, 0, -1},
    {"uvScaling", 5, 0, -1}, {"usage", 1, 0.0, -1},
};
static const GdxRecordField fields_ServerSocketHints[] = {
    {"backlog", 1, 16.0, -1},
    {"performancePrefConnectionTime", 1, 0.0, -1},
    {"performancePrefLatency", 1, 1.0, -1},
    {"performancePrefBandwidth", 1, 0.0, -1},
    {"reuseAddress", 4, 1, -1},
    {"acceptTimeout", 1, 5000.0, -1},
    {"receiveBufferSize", 1, 4096.0, -1},
};
static const GdxRecordField fields_SocketHints[] = {
    {"connectTimeout", 1, 5000.0, -1},
    {"performancePrefConnectionTime", 1, 0.0, -1},
    {"performancePrefLatency", 1, 1.0, -1},
    {"performancePrefBandwidth", 1, 0.0, -1},
    {"trafficClass", 1, 20.0, -1},
    {"keepAlive", 4, 1, -1},
    {"tcpNoDelay", 4, 1, -1},
    {"sendBufferSize", 1, 4096.0, -1},
    {"receiveBufferSize", 1, 4096.0, -1},
    {"linger", 4, 0, -1},
    {"lingerDuration", 1, 0.0, -1},
    {"socketTimeout", 1, 0.0, -1},
};
static const GdxRecordField fields_ButtonStyle[] = {
    {"up", 5, 0, -1},
    {"down", 5, 0, -1},
    {"over", 5, 0, -1},
    {"focused", 5, 0, -1},
    {"disabled", 5, 0, -1},
    {"checked", 5, 0, -1},
    {"checkedOver", 5, 0, -1},
    {"checkedDown", 5, 0, -1},
    {"checkedFocused", 5, 0, -1},
    {"pressedOffsetX", 0, 0.0, -1},
    {"pressedOffsetY", 0, 0.0, -1},
    {"unpressedOffsetX", 0, 0.0, -1},
    {"unpressedOffsetY", 0, 0.0, -1},
    {"checkedOffsetX", 0, 0.0, -1},
    {"checkedOffsetY", 0, 0.0, -1},
};
static const char *const positional_ButtonStyle[] = {"up", "down", "checked"};
static const GdxRecordField fields_CheckBoxStyle[] = {
    {"checkboxOn", 5, 0, -1},
    {"checkboxOff", 5, 0, -1},
    {"checkboxOnOver", 5, 0, -1},
    {"checkboxOver", 5, 0, -1},
    {"checkboxOnDisabled", 5, 0, -1},
    {"checkboxOffDisabled", 5, 0, -1},
    {"font", 5, 0, -1},
    {"fontColor", 6, 0, -1},
    {"downFontColor", 6, 0, -1},
    {"overFontColor", 6, 0, -1},
    {"focusedFontColor", 6, 0, -1},
    {"disabledFontColor", 6, 0, -1},
    {"checkedFontColor", 6, 0, -1},
    {"checkedDownFontColor", 6, 0, -1},
    {"checkedOverFontColor", 6, 0, -1},
    {"checkedFocusedFontColor", 6, 0, -1},
    {"up", 5, 0, -1},
    {"down", 5, 0, -1},
    {"over", 5, 0, -1},
    {"focused", 5, 0, -1},
    {"disabled", 5, 0, -1},
    {"checked", 5, 0, -1},
    {"checkedOver", 5, 0, -1},
    {"checkedDown", 5, 0, -1},
    {"checkedFocused", 5, 0, -1},
    {"pressedOffsetX", 0, 0.0, -1},
    {"pressedOffsetY", 0, 0.0, -1},
    {"unpressedOffsetX", 0, 0.0, -1},
    {"unpressedOffsetY", 0, 0.0, -1},
    {"checkedOffsetX", 0, 0.0, -1},
    {"checkedOffsetY", 0, 0.0, -1},
};
static const char *const positional_CheckBoxStyle[] = {"checkboxOff", "checkboxOn",
                                                       "font", "fontColor"};
static const GdxRecordField fields_ImageButtonStyle[] = {
    {"imageUp", 5, 0, -1},
    {"imageDown", 5, 0, -1},
    {"imageOver", 5, 0, -1},
    {"imageDisabled", 5, 0, -1},
    {"imageChecked", 5, 0, -1},
    {"imageCheckedDown", 5, 0, -1},
    {"imageCheckedOver", 5, 0, -1},
    {"up", 5, 0, -1},
    {"down", 5, 0, -1},
    {"over", 5, 0, -1},
    {"focused", 5, 0, -1},
    {"disabled", 5, 0, -1},
    {"checked", 5, 0, -1},
    {"checkedOver", 5, 0, -1},
    {"checkedDown", 5, 0, -1},
    {"checkedFocused", 5, 0, -1},
    {"pressedOffsetX", 0, 0.0, -1},
    {"pressedOffsetY", 0, 0.0, -1},
    {"unpressedOffsetX", 0, 0.0, -1},
    {"unpressedOffsetY", 0, 0.0, -1},
    {"checkedOffsetX", 0, 0.0, -1},
    {"checkedOffsetY", 0, 0.0, -1},
};
static const char *const positional_ImageButtonStyle[] = {
    "up", "down", "checked", "imageUp", "imageDown", "imageChecked"};
static const GdxRecordField fields_ImageTextButtonStyle[] = {
    {"imageUp", 5, 0, -1},
    {"imageDown", 5, 0, -1},
    {"imageOver", 5, 0, -1},
    {"imageDisabled", 5, 0, -1},
    {"imageChecked", 5, 0, -1},
    {"imageCheckedDown", 5, 0, -1},
    {"imageCheckedOver", 5, 0, -1},
    {"font", 5, 0, -1},
    {"fontColor", 6, 0, -1},
    {"downFontColor", 6, 0, -1},
    {"overFontColor", 6, 0, -1},
    {"focusedFontColor", 6, 0, -1},
    {"disabledFontColor", 6, 0, -1},
    {"checkedFontColor", 6, 0, -1},
    {"checkedDownFontColor", 6, 0, -1},
    {"checkedOverFontColor", 6, 0, -1},
    {"checkedFocusedFontColor", 6, 0, -1},
    {"up", 5, 0, -1},
    {"down", 5, 0, -1},
    {"over", 5, 0, -1},
    {"focused", 5, 0, -1},
    {"disabled", 5, 0, -1},
    {"checked", 5, 0, -1},
    {"checkedOver", 5, 0, -1},
    {"checkedDown", 5, 0, -1},
    {"checkedFocused", 5, 0, -1},
    {"pressedOffsetX", 0, 0.0, -1},
    {"pressedOffsetY", 0, 0.0, -1},
    {"unpressedOffsetX", 0, 0.0, -1},
    {"unpressedOffsetY", 0, 0.0, -1},
    {"checkedOffsetX", 0, 0.0, -1},
    {"checkedOffsetY", 0, 0.0, -1},
};
static const char *const positional_ImageTextButtonStyle[] = {"up", "down", "checked",
                                                              "font"};
static const GdxRecordField fields_LabelStyle[] = {
    {"font", 5, 0, -1},
    {"fontColor", 6, 0, -1},
    {"background", 5, 0, -1},
};
static const char *const positional_LabelStyle[] = {"font", "fontColor"};
static const GdxRecordField fields_ListStyle[] = {
    {"font", 5, 0, -1},
    {"fontColorSelected", 6, 1, -1},
    {"fontColorUnselected", 6, 1, -1},
    {"selection", 5, 0, -1},
    {"down", 5, 0, -1},
    {"over", 5, 0, -1},
    {"background", 5, 0, -1},
};
static const char *const positional_ListStyle[] = {"font", "fontColorSelected",
                                                   "fontColorUnselected", "selection"};
static const GdxRecordField fields_ProgressBarStyle[] = {
    {"background", 5, 0, -1}, {"disabledBackground", 5, 0, -1},
    {"knob", 5, 0, -1},       {"disabledKnob", 5, 0, -1},
    {"knobBefore", 5, 0, -1}, {"disabledKnobBefore", 5, 0, -1},
    {"knobAfter", 5, 0, -1},  {"disabledKnobAfter", 5, 0, -1},
};
static const char *const positional_ProgressBarStyle[] = {"background", "knob"};
static const GdxRecordField fields_ScrollPaneStyle[] = {
    {"background", 5, 0, -1},  {"corner", 5, 0, -1},  {"hScroll", 5, 0, -1},
    {"hScrollKnob", 5, 0, -1}, {"vScroll", 5, 0, -1}, {"vScrollKnob", 5, 0, -1},
};
static const char *const positional_ScrollPaneStyle[] = {
    "background", "hScroll", "hScrollKnob", "vScroll", "vScrollKnob"};
static const GdxRecordField fields_SelectBoxStyle[] = {
    {"font", 5, 0, -1},           {"fontColor", 6, 1, -1},
    {"overFontColor", 6, 0, -1},  {"disabledFontColor", 6, 0, -1},
    {"background", 5, 0, -1},     {"scrollStyle", 7, 0, 20},
    {"listStyle", 7, 0, 18},      {"backgroundOver", 5, 0, -1},
    {"backgroundOpen", 5, 0, -1}, {"backgroundDisabled", 5, 0, -1},
};
static const char *const positional_SelectBoxStyle[] = {
    "font", "fontColor", "background", "scrollStyle", "listStyle"};
static const GdxRecordField fields_SliderStyle[] = {
    {"backgroundOver", 5, 0, -1}, {"backgroundDown", 5, 0, -1},
    {"knobOver", 5, 0, -1},       {"knobDown", 5, 0, -1},
    {"knobBeforeOver", 5, 0, -1}, {"knobBeforeDown", 5, 0, -1},
    {"knobAfterOver", 5, 0, -1},  {"knobAfterDown", 5, 0, -1},
    {"background", 5, 0, -1},     {"disabledBackground", 5, 0, -1},
    {"knob", 5, 0, -1},           {"disabledKnob", 5, 0, -1},
    {"knobBefore", 5, 0, -1},     {"disabledKnobBefore", 5, 0, -1},
    {"knobAfter", 5, 0, -1},      {"disabledKnobAfter", 5, 0, -1},
};
static const char *const positional_SliderStyle[] = {"background", "knob"};
static const GdxRecordField fields_SplitPaneStyle[] = {
    {"handle", 5, 0, -1},
};
static const char *const positional_SplitPaneStyle[] = {"handle"};
static const GdxRecordField fields_TextButtonStyle[] = {
    {"font", 5, 0, -1},
    {"fontColor", 6, 0, -1},
    {"downFontColor", 6, 0, -1},
    {"overFontColor", 6, 0, -1},
    {"focusedFontColor", 6, 0, -1},
    {"disabledFontColor", 6, 0, -1},
    {"checkedFontColor", 6, 0, -1},
    {"checkedDownFontColor", 6, 0, -1},
    {"checkedOverFontColor", 6, 0, -1},
    {"checkedFocusedFontColor", 6, 0, -1},
    {"up", 5, 0, -1},
    {"down", 5, 0, -1},
    {"over", 5, 0, -1},
    {"focused", 5, 0, -1},
    {"disabled", 5, 0, -1},
    {"checked", 5, 0, -1},
    {"checkedOver", 5, 0, -1},
    {"checkedDown", 5, 0, -1},
    {"checkedFocused", 5, 0, -1},
    {"pressedOffsetX", 0, 0.0, -1},
    {"pressedOffsetY", 0, 0.0, -1},
    {"unpressedOffsetX", 0, 0.0, -1},
    {"unpressedOffsetY", 0, 0.0, -1},
    {"checkedOffsetX", 0, 0.0, -1},
    {"checkedOffsetY", 0, 0.0, -1},
};
static const char *const positional_TextButtonStyle[] = {"up", "down", "checked",
                                                         "font"};
static const GdxRecordField fields_TextFieldStyle[] = {
    {"font", 5, 0, -1},
    {"fontColor", 6, 0, -1},
    {"focusedFontColor", 6, 0, -1},
    {"disabledFontColor", 6, 0, -1},
    {"background", 5, 0, -1},
    {"focusedBackground", 5, 0, -1},
    {"disabledBackground", 5, 0, -1},
    {"cursor", 5, 0, -1},
    {"selection", 5, 0, -1},
    {"messageFont", 5, 0, -1},
    {"messageFontColor", 6, 0, -1},
};
static const char *const positional_TextFieldStyle[] = {"font", "fontColor", "cursor",
                                                        "selection", "background"};
static const GdxRecordField fields_TextTooltipStyle[] = {
    {"label", 7, 0, 17},
    {"background", 5, 0, -1},
    {"wrapWidth", 0, 0.0, -1},
};
static const char *const positional_TextTooltipStyle[] = {"label", "background"};
static const GdxRecordField fields_TouchpadStyle[] = {
    {"background", 5, 0, -1},
    {"knob", 5, 0, -1},
};
static const char *const positional_TouchpadStyle[] = {"background", "knob"};
static const GdxRecordField fields_TreeStyle[] = {
    {"plus", 5, 0, -1},       {"minus", 5, 0, -1}, {"plusOver", 5, 0, -1},
    {"minusOver", 5, 0, -1},  {"over", 5, 0, -1},  {"selection", 5, 0, -1},
    {"background", 5, 0, -1},
};
static const char *const positional_TreeStyle[] = {"plus", "minus", "selection"};
static const GdxRecordField fields_WindowStyle[] = {
    {"background", 5, 0, -1},
    {"titleFont", 5, 0, -1},
    {"titleFontColor", 6, 1, -1},
    {"stageBackground", 5, 0, -1},
};
static const char *const positional_WindowStyle[] = {"titleFont", "titleFontColor",
                                                     "background"};
static const GdxRecordType record_types[] = {
    {"Glyph", fields_Glyph, 15, NULL, 0},
    {"ModelAnimation", fields_ModelAnimation, 2, NULL, 0},
    {"ModelData", fields_ModelData, 6, NULL, 0},
    {"ModelMaterial", fields_ModelMaterial, 10, NULL, 0},
    {"ModelMesh", fields_ModelMesh, 4, NULL, 0},
    {"ModelMeshPart", fields_ModelMeshPart, 3, NULL, 0},
    {"ModelNode", fields_ModelNode, 7, NULL, 0},
    {"ModelNodeAnimation", fields_ModelNodeAnimation, 4, NULL, 0},
    {"ModelNodeKeyframe", fields_ModelNodeKeyframe, 2, NULL, 0},
    {"ModelNodePart", fields_ModelNodePart, 4, NULL, 0},
    {"ModelTexture", fields_ModelTexture, 5, NULL, 0},
    {"ServerSocketHints", fields_ServerSocketHints, 7, NULL, 0},
    {"SocketHints", fields_SocketHints, 12, NULL, 0},
    {"ButtonStyle", fields_ButtonStyle, 15, positional_ButtonStyle, 3},
    {"CheckBoxStyle", fields_CheckBoxStyle, 31, positional_CheckBoxStyle, 4},
    {"ImageButtonStyle", fields_ImageButtonStyle, 22, positional_ImageButtonStyle, 6},
    {"ImageTextButtonStyle", fields_ImageTextButtonStyle, 32,
     positional_ImageTextButtonStyle, 4},
    {"LabelStyle", fields_LabelStyle, 3, positional_LabelStyle, 2},
    {"ListStyle", fields_ListStyle, 7, positional_ListStyle, 4},
    {"ProgressBarStyle", fields_ProgressBarStyle, 8, positional_ProgressBarStyle, 2},
    {"ScrollPaneStyle", fields_ScrollPaneStyle, 6, positional_ScrollPaneStyle, 5},
    {"SelectBoxStyle", fields_SelectBoxStyle, 10, positional_SelectBoxStyle, 5},
    {"SliderStyle", fields_SliderStyle, 16, positional_SliderStyle, 2},
    {"SplitPaneStyle", fields_SplitPaneStyle, 1, positional_SplitPaneStyle, 1},
    {"TextButtonStyle", fields_TextButtonStyle, 25, positional_TextButtonStyle, 4},
    {"TextFieldStyle", fields_TextFieldStyle, 11, positional_TextFieldStyle, 5},
    {"TextTooltipStyle", fields_TextTooltipStyle, 3, positional_TextTooltipStyle, 2},
    {"TouchpadStyle", fields_TouchpadStyle, 2, positional_TouchpadStyle, 2},
    {"TreeStyle", fields_TreeStyle, 7, positional_TreeStyle, 3},
    {"WindowStyle", fields_WindowStyle, 4, positional_WindowStyle, 3},
};

static zx_value record_value(int kind, zx_value args) {
  const GdxRecordType *type = &record_types[kind];
  zx_value self = zxv_object(), storage = zxv_object();
  u_number(self, "__gdxRecord", kind);
  for (int i = 0; i < type->count; i++) {
    const GdxRecordField *field = &type->fields[i];
    zx_value initial = zxv_null();
    if (field->type <= 4) {
      gdx_number_field(self, storage, field->name, field->type,
                       zxv_number(field->initial));
    } else {
      if (field->type == 6 && field->initial == 1) {
        initial = record_color(
            zxv_list(zxv_number(1), zxv_number(1), zxv_number(1), zxv_number(1)));
      }
      if (field->type == 8) {
        initial = zxv_call0(zxv_import("./collections.c", "Array"));
      }
      if (field->type == 9) {
        initial = zxv_list(zxv_number(0), zxv_number(0));
      }
      u_set(self, field->name, initial);
    }
  }
  int count = zxv_length(args);
  while (count > 0 && u_is_undefined(u_at(args, count - 1))) {
    count--;
  }
  /* Dynamic frontends can omit trailing nullable arguments. A drawable is
   * positional state; only a style record (or a null copy source) selects
   * the one-argument copy overload. */
  if (count == 1 && type->arguments &&
      ((u_is_null(u_at(args, 0)) && type->arguments != 1) ||
       (u_is_object(u_at(args, 0)) &&
        !u_is_undefined(u_get(u_at(args, 0), "__gdxRecord"))))) {
    zx_value source = u_at(args, 0);
    if (u_is_null(source)) {
      record_null();
    }
    for (int i = 0; i < type->count; i++) {
      const GdxRecordField *field = &type->fields[i];
      zx_value value = u_get(source, field->name);
      if (u_is_undefined(value)) {
        continue; /* copying the declared base style */
      }
      if (field->type == 6) {
        if (u_is_null(value)) {
          if (field->initial == 1 && strcmp(type->name, "WindowStyle") != 0) {
            record_null();
          }
          continue;
        }
        value = record_color(zxv_list(value));
      }
      if (field->type == 7) {
        value = record_value(field->nested, zxv_list(value));
      }
      u_set(self, field->name, value);
    }
  } else if (count > 0 && type->arguments) {
    for (int i = 0; i < type->arguments; i++) {
      const char *name = type->positional[i];
      zx_value value = u_at(args, i);
      for (int j = 0; j < type->count; j++) {
        if (strcmp(name, type->fields[j].name) == 0 && type->fields[j].type == 6 &&
            type->fields[j].initial == 1) {
          if (u_is_null(value)) {
            record_null();
          }
          value = record_color(zxv_list(value));
        }
      }
      u_set(self, name, value);
    }
  }
  return self;
}

static zx_value record_constructor(zx_value binding, zx_value args) {
  return record_value((int)zxv_as_number(binding), args);
}

static const char *drawable_fields[] = {"leftWidth",    "rightWidth", "topHeight",
                                        "bottomHeight", "minWidth",   "minHeight",
                                        "name"};

static zx_value drawable_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == 14) {
    zx_value name = u_get(self, "name");
    return u_is_null(name) ? zxv_string("BaseDrawable") : name;
  }
  if (op % 2) {
    u_set(self, drawable_fields[op / 2],
          op / 2 == 6 ? u_at(args, 0) : zxv_number((float)u_at_number(args, 0)));
    return zxv_undefined();
  }
  return u_get(self, drawable_fields[op / 2]);
}

static zx_value drawable_constructor(zx_value binding, zx_value args) {
  zx_value self = zxv_object(), source = u_at(args, 0);
  const char *methods[] = {"getLeftWidth",    "setLeftWidth",    "getRightWidth",
                           "setRightWidth",   "getTopHeight",    "setTopHeight",
                           "getBottomHeight", "setBottomHeight", "getMinWidth",
                           "setMinWidth",     "getMinHeight",    "setMinHeight",
                           "getName",         "setName",         "toString"};
  for (int i = 0; i < 7; i++) {
    u_set(self, drawable_fields[i], i == 6 ? zxv_null() : zxv_number(0));
  }
  for (int i = 0; i < 15; i++) {
    u_set(self, methods[i], u_bind(drawable_method, self, i, 0));
  }
  if (!u_is_undefined(source)) {
    if (u_is_null(source)) {
      record_null();
    }
    const char *getters[] = {"getLeftWidth",    "getRightWidth", "getTopHeight",
                             "getBottomHeight", "getMinWidth",   "getMinHeight",
                             "getName"};
    for (int i = 0; i < 7; i++) {
      zx_value getter = u_get(source, getters[i]);
      if (!u_is_undefined(getter)) {
        u_set(self, drawable_fields[i], zxv_call0(getter));
      }
    }
  }
  return self;
}

static void zx_module_init(void) {
  zxv_types("./records.types.d.ts");
  zxv_export("VertexAttribute", vertex_class(), "VertexAttributeConstructor");

  zx_value ctor_Glyph = zxv_bind(record_constructor, zxv_number(0));
  zxv_export("Glyph", ctor_Glyph, "GlyphConstructor");
  zx_value ctor_ModelAnimation = zxv_bind(record_constructor, zxv_number(1));
  zxv_export("ModelAnimation", ctor_ModelAnimation, "ModelAnimationConstructor");
  zx_value ctor_ModelData = zxv_bind(record_constructor, zxv_number(2));
  zxv_export("ModelData", ctor_ModelData, "ModelDataConstructor");
  zx_value ctor_ModelMaterial = zxv_bind(record_constructor, zxv_number(3));
  zxv_export("ModelMaterial", ctor_ModelMaterial, "ModelMaterialConstructor");
  zx_value ctor_ModelMesh = zxv_bind(record_constructor, zxv_number(4));
  zxv_export("ModelMesh", ctor_ModelMesh, "ModelMeshConstructor");
  zx_value ctor_ModelMeshPart = zxv_bind(record_constructor, zxv_number(5));
  zxv_export("ModelMeshPart", ctor_ModelMeshPart, "ModelMeshPartConstructor");
  zx_value ctor_ModelNode = zxv_bind(record_constructor, zxv_number(6));
  zxv_export("ModelNode", ctor_ModelNode, "ModelNodeConstructor");
  zx_value ctor_ModelNodeAnimation = zxv_bind(record_constructor, zxv_number(7));
  zxv_export("ModelNodeAnimation", ctor_ModelNodeAnimation,
             "ModelNodeAnimationConstructor");
  zx_value ctor_ModelNodeKeyframe = zxv_bind(record_constructor, zxv_number(8));
  zxv_export("ModelNodeKeyframe", ctor_ModelNodeKeyframe,
             "ModelNodeKeyframeConstructor");
  zx_value ctor_ModelNodePart = zxv_bind(record_constructor, zxv_number(9));
  zxv_export("ModelNodePart", ctor_ModelNodePart, "ModelNodePartConstructor");
  zx_value ctor_ModelTexture = zxv_bind(record_constructor, zxv_number(10));
  zx_value texture = constants_ModelTexture();
  u_set(ctor_ModelTexture, "USAGE_UNKNOWN", u_get(texture, "USAGE_UNKNOWN"));
  u_set(ctor_ModelTexture, "USAGE_NONE", u_get(texture, "USAGE_NONE"));
  u_set(ctor_ModelTexture, "USAGE_DIFFUSE", u_get(texture, "USAGE_DIFFUSE"));
  u_set(ctor_ModelTexture, "USAGE_EMISSIVE", u_get(texture, "USAGE_EMISSIVE"));
  u_set(ctor_ModelTexture, "USAGE_AMBIENT", u_get(texture, "USAGE_AMBIENT"));
  u_set(ctor_ModelTexture, "USAGE_SPECULAR", u_get(texture, "USAGE_SPECULAR"));
  u_set(ctor_ModelTexture, "USAGE_SHININESS", u_get(texture, "USAGE_SHININESS"));
  u_set(ctor_ModelTexture, "USAGE_NORMAL", u_get(texture, "USAGE_NORMAL"));
  u_set(ctor_ModelTexture, "USAGE_BUMP", u_get(texture, "USAGE_BUMP"));
  u_set(ctor_ModelTexture, "USAGE_TRANSPARENCY", u_get(texture, "USAGE_TRANSPARENCY"));
  u_set(ctor_ModelTexture, "USAGE_REFLECTION", u_get(texture, "USAGE_REFLECTION"));
  zxv_export("ModelTexture", ctor_ModelTexture, "ModelTextureConstructor");
  zx_value ctor_ServerSocketHints = zxv_bind(record_constructor, zxv_number(11));
  zxv_export("ServerSocketHints", ctor_ServerSocketHints,
             "ServerSocketHintsConstructor");
  zx_value ctor_SocketHints = zxv_bind(record_constructor, zxv_number(12));
  zxv_export("SocketHints", ctor_SocketHints, "SocketHintsConstructor");
  zx_value ctor_ButtonStyle = zxv_bind(record_constructor, zxv_number(13));
  zxv_export("ButtonStyle", ctor_ButtonStyle, "ButtonStyleConstructor");
  zx_value ctor_CheckBoxStyle = zxv_bind(record_constructor, zxv_number(14));
  zxv_export("CheckBoxStyle", ctor_CheckBoxStyle, "CheckBoxStyleConstructor");
  zx_value ctor_ImageButtonStyle = zxv_bind(record_constructor, zxv_number(15));
  zxv_export("ImageButtonStyle", ctor_ImageButtonStyle, "ImageButtonStyleConstructor");
  zx_value ctor_ImageTextButtonStyle = zxv_bind(record_constructor, zxv_number(16));
  zxv_export("ImageTextButtonStyle", ctor_ImageTextButtonStyle,
             "ImageTextButtonStyleConstructor");
  zx_value ctor_LabelStyle = zxv_bind(record_constructor, zxv_number(17));
  zxv_export("LabelStyle", ctor_LabelStyle, "LabelStyleConstructor");
  zx_value ctor_ListStyle = zxv_bind(record_constructor, zxv_number(18));
  zxv_export("ListStyle", ctor_ListStyle, "ListStyleConstructor");
  zx_value ctor_ProgressBarStyle = zxv_bind(record_constructor, zxv_number(19));
  zxv_export("ProgressBarStyle", ctor_ProgressBarStyle, "ProgressBarStyleConstructor");
  zx_value ctor_ScrollPaneStyle = zxv_bind(record_constructor, zxv_number(20));
  zxv_export("ScrollPaneStyle", ctor_ScrollPaneStyle, "ScrollPaneStyleConstructor");
  zx_value ctor_SelectBoxStyle = zxv_bind(record_constructor, zxv_number(21));
  zxv_export("SelectBoxStyle", ctor_SelectBoxStyle, "SelectBoxStyleConstructor");
  zx_value ctor_SliderStyle = zxv_bind(record_constructor, zxv_number(22));
  zxv_export("SliderStyle", ctor_SliderStyle, "SliderStyleConstructor");
  zx_value ctor_SplitPaneStyle = zxv_bind(record_constructor, zxv_number(23));
  zxv_export("SplitPaneStyle", ctor_SplitPaneStyle, "SplitPaneStyleConstructor");
  zx_value ctor_TextButtonStyle = zxv_bind(record_constructor, zxv_number(24));
  zxv_export("TextButtonStyle", ctor_TextButtonStyle, "TextButtonStyleConstructor");
  zx_value ctor_TextFieldStyle = zxv_bind(record_constructor, zxv_number(25));
  zxv_export("TextFieldStyle", ctor_TextFieldStyle, "TextFieldStyleConstructor");
  zx_value ctor_TextTooltipStyle = zxv_bind(record_constructor, zxv_number(26));
  zxv_export("TextTooltipStyle", ctor_TextTooltipStyle, "TextTooltipStyleConstructor");
  zx_value ctor_TouchpadStyle = zxv_bind(record_constructor, zxv_number(27));
  zxv_export("TouchpadStyle", ctor_TouchpadStyle, "TouchpadStyleConstructor");
  zx_value ctor_TreeStyle = zxv_bind(record_constructor, zxv_number(28));
  zxv_export("TreeStyle", ctor_TreeStyle, "TreeStyleConstructor");
  zx_value ctor_WindowStyle = zxv_bind(record_constructor, zxv_number(29));
  zxv_export("WindowStyle", ctor_WindowStyle, "WindowStyleConstructor");
  zxv_export("BaseDrawable", zxv_bind(drawable_constructor, zxv_undefined()),
             "BaseDrawableConstructor");
}
