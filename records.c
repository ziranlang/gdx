#include <string.h>
#include "value.h"
#include "type_registry.h"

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
  const char *class_name;
  int parent;
  int modifiers;
} GdxRecordType;

static zx_value record_value(int kind, zx_value args);

static void record_null(void) {
  zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
}

#include "records_vertex.h"
#include "records_assets.h"
#include "particle_emitter.h"
#include "particle_effect.h"
#include "json_tree.h"
#include "vertex_layout.h"
#include "json_output.h"
#include "json_matcher.h"
#include "json_types.h"
#include "base64_coder.h"
#include "input_processors.h"
#include "http_request.h"
#include "input_config.h"
#include "material_attribute.h"
#include "attribute_set.h"
#include "shader_inputs.h"
#include "model_parts.h"
#include "model_nodes.h"
#include "model_instance.h"
#include "xml_element.h"
#include "xml_reader.h"
#include "xml_writer.h"
#include "ubjson.h"
#include "properties_text.h"
#include "performance_group.h"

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
    {"Glyph", fields_Glyph, 15, NULL, 0,
     "com.badlogic.gdx.graphics.g2d.BitmapFont.Glyph", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"ModelAnimation", fields_ModelAnimation, 2, NULL, 0,
     "com.badlogic.gdx.graphics.g3d.model.data.ModelAnimation", -1, GDX_DEFAULT_CTOR},
    {"ModelData", fields_ModelData, 6, NULL, 0,
     "com.badlogic.gdx.graphics.g3d.model.data.ModelData", -1, GDX_DEFAULT_CTOR},
    {"ModelMaterial", fields_ModelMaterial, 10, NULL, 0,
     "com.badlogic.gdx.graphics.g3d.model.data.ModelMaterial", -1, GDX_DEFAULT_CTOR},
    {"ModelMesh", fields_ModelMesh, 4, NULL, 0,
     "com.badlogic.gdx.graphics.g3d.model.data.ModelMesh", -1, GDX_DEFAULT_CTOR},
    {"ModelMeshPart", fields_ModelMeshPart, 3, NULL, 0,
     "com.badlogic.gdx.graphics.g3d.model.data.ModelMeshPart", -1, GDX_DEFAULT_CTOR},
    {"ModelNode", fields_ModelNode, 7, NULL, 0,
     "com.badlogic.gdx.graphics.g3d.model.data.ModelNode", -1, GDX_DEFAULT_CTOR},
    {"ModelNodeAnimation", fields_ModelNodeAnimation, 4, NULL, 0,
     "com.badlogic.gdx.graphics.g3d.model.data.ModelNodeAnimation", -1,
     GDX_DEFAULT_CTOR},
    {"ModelNodeKeyframe", fields_ModelNodeKeyframe, 2, NULL, 0,
     "com.badlogic.gdx.graphics.g3d.model.data.ModelNodeKeyframe", -1,
     GDX_DEFAULT_CTOR},
    {"ModelNodePart", fields_ModelNodePart, 4, NULL, 0,
     "com.badlogic.gdx.graphics.g3d.model.data.ModelNodePart", -1, GDX_DEFAULT_CTOR},
    {"ModelTexture", fields_ModelTexture, 5, NULL, 0,
     "com.badlogic.gdx.graphics.g3d.model.data.ModelTexture", -1, GDX_DEFAULT_CTOR},
    {"ServerSocketHints", fields_ServerSocketHints, 7, NULL, 0,
     "com.badlogic.gdx.net.ServerSocketHints", -1, GDX_DEFAULT_CTOR},
    {"SocketHints", fields_SocketHints, 12, NULL, 0, "com.badlogic.gdx.net.SocketHints",
     -1, GDX_DEFAULT_CTOR},
    {"ButtonStyle", fields_ButtonStyle, 15, positional_ButtonStyle, 3,
     "com.badlogic.gdx.scenes.scene2d.ui.Button.ButtonStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"CheckBoxStyle", fields_CheckBoxStyle, 31, positional_CheckBoxStyle, 4,
     "com.badlogic.gdx.scenes.scene2d.ui.CheckBox.CheckBoxStyle", 24,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"ImageButtonStyle", fields_ImageButtonStyle, 22, positional_ImageButtonStyle, 6,
     "com.badlogic.gdx.scenes.scene2d.ui.ImageButton.ImageButtonStyle", 13,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"ImageTextButtonStyle", fields_ImageTextButtonStyle, 32,
     positional_ImageTextButtonStyle, 4,
     "com.badlogic.gdx.scenes.scene2d.ui.ImageTextButton.ImageTextButtonStyle", 24,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"LabelStyle", fields_LabelStyle, 3, positional_LabelStyle, 2,
     "com.badlogic.gdx.scenes.scene2d.ui.Label.LabelStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"ListStyle", fields_ListStyle, 7, positional_ListStyle, 4,
     "com.badlogic.gdx.scenes.scene2d.ui.List.ListStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"ProgressBarStyle", fields_ProgressBarStyle, 8, positional_ProgressBarStyle, 2,
     "com.badlogic.gdx.scenes.scene2d.ui.ProgressBar.ProgressBarStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"ScrollPaneStyle", fields_ScrollPaneStyle, 6, positional_ScrollPaneStyle, 5,
     "com.badlogic.gdx.scenes.scene2d.ui.ScrollPane.ScrollPaneStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"SelectBoxStyle", fields_SelectBoxStyle, 10, positional_SelectBoxStyle, 5,
     "com.badlogic.gdx.scenes.scene2d.ui.SelectBox.SelectBoxStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"SliderStyle", fields_SliderStyle, 16, positional_SliderStyle, 2,
     "com.badlogic.gdx.scenes.scene2d.ui.Slider.SliderStyle", 19,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"SplitPaneStyle", fields_SplitPaneStyle, 1, positional_SplitPaneStyle, 1,
     "com.badlogic.gdx.scenes.scene2d.ui.SplitPane.SplitPaneStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"TextButtonStyle", fields_TextButtonStyle, 25, positional_TextButtonStyle, 4,
     "com.badlogic.gdx.scenes.scene2d.ui.TextButton.TextButtonStyle", 13,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"TextFieldStyle", fields_TextFieldStyle, 11, positional_TextFieldStyle, 5,
     "com.badlogic.gdx.scenes.scene2d.ui.TextField.TextFieldStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"TextTooltipStyle", fields_TextTooltipStyle, 3, positional_TextTooltipStyle, 2,
     "com.badlogic.gdx.scenes.scene2d.ui.TextTooltip.TextTooltipStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"TouchpadStyle", fields_TouchpadStyle, 2, positional_TouchpadStyle, 2,
     "com.badlogic.gdx.scenes.scene2d.ui.Touchpad.TouchpadStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"TreeStyle", fields_TreeStyle, 7, positional_TreeStyle, 3,
     "com.badlogic.gdx.scenes.scene2d.ui.Tree.TreeStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
    {"WindowStyle", fields_WindowStyle, 4, positional_WindowStyle, 3,
     "com.badlogic.gdx.scenes.scene2d.ui.Window.WindowStyle", -1,
     GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC},
};

enum { GLYPH_PAGE_SIZE = 512, GLYPH_PAGES = 65536 / GLYPH_PAGE_SIZE };

static zx_value glyph_array(int length, zx_value initial) {
  zx_value values = zxv_array();
  gdx_extend(values, length, initial);
  return values;
}

static zx_value glyph_kerning(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), pages = u_get(self, "kerning");
  int writing = u_int(binding, 1);
  int ch = gdx_i32(u_at_number(args, 0));
  if (!writing) {
    ch = (uint16_t)ch;
  }
  if (u_is_null(pages)) {
    if (!writing) {
      return zxv_number(0);
    }
    pages = glyph_array(GLYPH_PAGES, zxv_null());
    u_set(self, "kerning", pages);
  }
  /* Callers can replace either array with a shorter one. */
  int index = ch / GLYPH_PAGE_SIZE, offset = ch % GLYPH_PAGE_SIZE;
  if (ch < 0 || index >= zxv_length(pages)) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
    return zxv_undefined();
  }
  zx_value page = u_at(pages, index);
  if (u_is_null(page)) {
    if (!writing) {
      return zxv_number(0);
    }
    page = glyph_array(GLYPH_PAGE_SIZE, zxv_number(0));
    zxv_set(pages, zxv_number(index), page);
  }
  if (offset >= zxv_length(page)) {
    zxv_throw(zxv_record("name", zxv_string("ArrayIndexOutOfBoundsException")));
    return zxv_undefined();
  }
  if (!writing) {
    return u_at(page, offset);
  }
  zxv_set(page, zxv_number(offset), gdx_field_number(u_at(args, 1), 3));
  return zxv_undefined();
}

static zx_value glyph_text(zx_value self, zx_value args) {
  return zxv_char((uint16_t)gdx_i32(u_num(self, "id")));
}

static zx_value model_add_mesh(zx_value self, zx_value args) {
  zx_value meshes = u_get(self, "meshes"), mesh = u_at(args, 0);
  int size = u_num(meshes, "size");
  for (int i = 0; i < size; i++) {
    zx_value other = u_at(u_get(meshes, "items"), i);
    if (u_is_null(other) || u_is_null(mesh)) {
      record_null();
      return zxv_undefined();
    }
    zx_value id = u_get(other, "id");
    if (u_is_null(id)) {
      record_null();
      return zxv_undefined();
    }
    if (zxv_equal(id, u_get(mesh, "id"))) {
      zx_value message = zxv_concat(zxv_string("Mesh with id '"), id);
      message = zxv_concat(message, zxv_string("' already in model"));
      zxv_throw(
          zxv_record("name", zxv_string("GdxRuntimeException"), "message", message));
      return zxv_undefined();
    }
  }
  return zxv_method1(meshes, "add", mesh);
}

static void record_share(zx_value methods, int kind) {
  const GdxRecordType *type = &record_types[kind];
  if (strcmp(type->name, "Glyph") == 0) {
    gdx_share(methods, "getKerning", glyph_kerning, 0, 0);
    gdx_share(methods, "setKerning", glyph_kerning, 1, 0);
    gdx_share_self(methods, "toString", glyph_text);
  } else if (strcmp(type->name, "ModelData") == 0) {
    gdx_share_self(methods, "addMesh", model_add_mesh);
  }
  for (int i = 0; i < type->count; i++) {
    if (type->fields[i].type <= 4) {
      gdx_share_number(methods, type->fields[i].name, type->fields[i].type);
    }
  }
  for (int id = kind; id >= 0; id = record_types[id].parent) {
    zxv_set(methods, gdx_marker(zxv_string(record_types[id].class_name)),
            zxv_boolean(1));
  }
  u_set(methods, "__gdxConcreteClass", zxv_string(type->class_name));
}

static zx_value record_value(int kind, zx_value args) {
  const GdxRecordType *type = &record_types[kind];
  zx_value self = zxv_object(), methods;
  if (gdx_class(self, "record", kind, &methods)) {
    record_share(methods, kind);
  }

  u_number(self, "__gdxRecord", kind);
  for (int i = 0; i < type->count; i++) {
    const GdxRecordField *field = &type->fields[i];
    zx_value initial = zxv_null();
    if (field->type <= 4) {
      u_number(self, field->name, field->initial);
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

static zx_value record_class(int kind) {
  const GdxRecordType *type = &record_types[kind];
  const char *parent = type->parent < 0 ? NULL : record_types[type->parent].class_name;
  return gdx_register(zxv_bind(record_constructor, zxv_number(kind)), type->class_name,
                      type->modifiers, parent);
}

static zx_value base_draw(zx_value self, zx_value args) {
  /* The base class has no content to submit. */
  return zxv_undefined();
}

static const char *drawable_fields[] = {"leftWidth",    "rightWidth", "topHeight",
                                        "bottomHeight", "minWidth",   "minHeight",
                                        "name"};

static zx_value drawable_size(zx_value self, zx_value width, zx_value height) {
  zxv_method1(self, "setMinWidth", width);
  zxv_method1(self, "setMinHeight", height);
  return zxv_undefined();
}

/* setPadding with four numbers, one number or another drawable. */
static zx_value drawable_pad(zx_value self, zx_value args) {
  static const char *const get[] = {"getTopHeight", "getLeftWidth", "getBottomHeight",
                                    "getRightWidth"};
  static const char *const set[] = {"setTopHeight", "setLeftWidth", "setBottomHeight",
                                    "setRightWidth"};
  zx_value source = u_at(args, 0), padding[4];
  if (u_is_null(source)) {
    record_null();
  }
  for (int i = 0; i < 4; i++) {
    padding[i] = zxv_length(args) == 4 ? u_at(args, i)
                 : zxv_is_number(source)
                     ? source
                     : zxv_call_this(u_get(source, get[i]), source, zxv_array());
  }
  for (int i = 0; i < 4; i++) {
    zxv_call_this(u_get(self, set[i]), self, zxv_list(padding[i]));
  }
  return zxv_undefined();
}

static zx_value drawable_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == 15) {
    return drawable_size(self, u_at(args, 0), u_at(args, 1));
  }
  if (op == 16) {
    return drawable_pad(self, args);
  }
  if (op == 14) {
    zx_value name = u_get(self, "name");
    return u_is_null(name) ? gdx_simple_name(self) : name;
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

  for (int i = 0; i < 7; i++) {
    u_set(self, drawable_fields[i], i == 6 ? zxv_null() : zxv_number(0));
  }
  static zx_value shared;
  if (gdx_new_methods(&shared)) {
    static const char *const methods[] = {
        "getLeftWidth", "setLeftWidth", "getRightWidth",   "setRightWidth",
        "getTopHeight", "setTopHeight", "getBottomHeight", "setBottomHeight",
        "getMinWidth",  "setMinWidth",  "getMinHeight",    "setMinHeight",
        "getName",      "setName",      "toString",        "setMinSize",
        "setPadding"};
    for (int i = 0; i < u_count(methods); i++) {
      gdx_share(shared, methods[i], drawable_method, i, 0);
    }
    gdx_share_self(shared, "draw", base_draw);
    gdx_identify(shared, "com.badlogic.gdx.scenes.scene2d.utils.Drawable");
    gdx_identify(shared, "com.badlogic.gdx.scenes.scene2d.utils.BaseDrawable");
  }
  zxv_set_prototype(self, shared);

  if (!u_is_undefined(source)) {
    if (u_is_null(source)) {
      record_null();
    }
    static const char *const getters[] = {
        "getLeftWidth", "getRightWidth", "getTopHeight", "getBottomHeight",
        "getMinWidth",  "getMinHeight",  "getName"};
    for (int i = 0; i < 7; i++) {
      zx_value getter = u_get(source, getters[i]);
      if (!u_is_undefined(getter)) {
        u_set(self, drawable_fields[i], zxv_call0(getter));
      }
    }
  }

  return self;
}

#include "records_drawable.h"
#include "records_tiled_drawable.h"
#include "vertex_data.h"
#include "mesh_builder.h"
#include "mesh_data.h"
#include "glyph_runs.h"
#include "bitmap_font.h"
#include "font_file.h"
#include "model_build.h"

/* The methods with a body in the interface Drawable. */
static zx_value drawable_min_size(zx_value unused, zx_value args) {
  return drawable_size(u_at(args, 0), u_at(args, 1), u_at(args, 2));
}

static zx_value drawable_padding(zx_value unused, zx_value args) {
  return drawable_pad(u_at(args, 0), zxv_method1(args, "slice", zxv_number(1)));
}

static void zx_module_init(void) {
  zxv_type_source(
      "export type Colors = object;\n"
      "export type PatchShapeBuilder = object;\n"
      "export type BoxShapeBuilder = object;\n"
      "export type SphereShapeBuilder = object;\n"
      "export type EllipseShapeBuilder = object;\n"
      "export type CylinderShapeBuilder = object;\n"
      "export type ConeShapeBuilder = object;\n"
      "export type CapsuleShapeBuilder = object;\n"
      "export type ArrowShapeBuilder = object;\n"
      "export type Base64Coder = object;\n"
      "export type PropertiesUtils = object;\n"
      "export type HttpParametersUtils = object;\n"
      "export type Processor = JsonProcessor;\n"
      "export interface Particle extends Sprite { life: number; currentLife: number; "
      "xScale: number; xScaleDiff: number; yScale: number; yScaleDiff: number; "
      "rotation: number; rotationDiff: number; velocity: number; velocityDiff: number; "
      "angle: number; angleDiff: number; angleCos: number; angleSin: number; "
      "transparency: number; transparencyDiff: number; wind: number; windDiff: number; "
      "gravity: number; gravityDiff: number; frame: number; tint: number[]; }\n"

      "import type { FloatArray } from \"./arrays.c\";\n"
      "import type { IntArray } from \"./arrays.c\";\n"
      "import type { GdxArray } from \"./collections.c\";\n"
      "import type { OnLoaded } from \"./assets.c\";\n"
      "import type { ByteBuffer, FloatBuffer, ShortBuffer } from \"./buffers.c\";\n"
      "import type { ObjectMap } from \"./collections.c\";\n"
      "import type { SnapshotArray } from \"./collections.c\";\n"
      "import type { Color } from \"./color.c\";\n"
      "import type { NinePatch } from \"./contracts.c\";\n"
      "import type { OnscreenKeyboardType } from \"./contracts.c\";\n"
      "import type { OutputType } from \"./contracts.c\";\n"
      "import type { SpawnEllipseSide } from \"./contracts.c\";\n"
      "import type { SpawnShape } from \"./contracts.c\";\n"
      "import type { Sprite } from \"./contracts.c\";\n"
      "import type { SpriteMode } from \"./contracts.c\";\n"
      "import type { TextureFilter } from \"./contracts.c\";\n"
      "import type { TextureRegion } from \"./contracts.c\";\n"
      "import type { TextureWrap } from \"./contracts.c\";\n"
      "import type { Format, ImageFormat, WrapState, ValueType, TokenType } from "
      "\"./contracts.c\";\n"
      "import type { Texture } from \"./game.c\";\n"
      "import type { GLTexture } from \"./game.c\";\n"
      "import type { Shader } from \"./rendering.c\";\n"
      "import type { ShadowMap } from \"./framebuffers.c\";\n"
      "import type { Cubemap } from \"./textures.c\";\n"
      "import type { TextureData, CubemapData } from \"./pixmaps.c\";\n"
      "import type { Vector2 } from \"./gdx.c\";\n"
      "import type { Matrix4 } from \"./math.c\";\n"
      "import type { Quaternion } from \"./math.c\";\n"
      "import type { PerformanceCounter } from \"./math.c\";\n"
      "import type { BoundingBox } from \"./vector3.c\";\n"
      "import type { Vector3 } from \"./vector3.c\";\n"
      "import type { ShaderProgram } from \"./contracts.c\"; import type { FileHandle "
      "} "
      "from \"./files.c\";\n"
      "interface CounterValues {readonly mean:{getWindowSize():number;"
      "getMean():number;}|null;readonly count:number;readonly total:number;"
      "readonly latest:number;readonly value:number;readonly average:number;"
      "readonly min:number;readonly max:number;}\n"
      "interface TimedCounter { readonly name:string; readonly "
      "time:CounterValues; readonly load:CounterValues; current:number; "
      "valid:boolean; tick(delta?:number):void; start():void; stop():void; "
      "reset():void; }\n"
      "interface CounterList {readonly size:number;"
      "get(index:number):TimedCounter;first():TimedCounter;"
      "peek():TimedCounter;}\n"
      "interface CounterText {append(text:string):unknown;"
      "setLength(length:number):void;}\n"
      "export interface PerformanceCounters { readonly "
      "counters:GdxArray<PerformanceCounter>; "
      "add(name:string,windowSize?:number):PerformanceCounter; "
      "tick(delta?:number):void; toString<T extends CounterText>(out:T):T; }\n"
      "export declare const PerformanceCounters:{new():PerformanceCounters;};\n"
      "interface FontColorMap "
      "{size:number;get(key:string):Color|null;put(key:string,color:Color|null):Color|"
      "null;remove(key:string):Color|null;clear():void;}\n"
      "export declare const "
      "Colors:{getColors():ObjectMap<string,Color>;get(key:string):Color|null;put(key:"
      "string,"
      "color:Color|null):Color|null;reset():void;};\n"
      "interface FontTexture {getWidth():number;getHeight():number;dispose():void;}\n"
      "interface FontRegion extends RegionSource {getU():number;getV():number;"
      "getTexture():FontTexture;}\n"
      "interface ReadonlyFontPages "
      "{size:number;get(i:number):FontRegion;first():FontRegion;} interface FontPages "
      "extends ReadonlyFontPages {add(region:FontRegion):void;}\n"
      "interface FontBatch "
      "{draw(texture:any,vertices:number[],offset:number,count:number):void;}\n"
      "interface FontColor {\n"
      " getColor():Color;setColor(color:Color):void;setColor(r:number,g:number,b:"
      "number,a:number):void;\n"
      " usesIntegerPositions():boolean;setUseIntegerPositions(integer:boolean):void;\n"
      "}\n"
      "export interface BitmapFont extends FontColor {\n"
      " getData():BitmapFontData;getRegion(index?:number):TextureRegion;getRegions():"
      "GdxArray<TextureRegion>;\n"
      " getCache():BitmapFontCache;newFontCache():BitmapFontCache;isFlipped():boolean;"
      "ownsTexture():boolean;\n"
      " setOwnsTexture(owns:boolean):void;dispose():void;setFixedWidthGlyphs(text:"
      "string):void;toString():string;\n"
      " getScaleX():number;getScaleY():number;getLineHeight():number;getSpaceXadvance()"
      ":number;\n"
      " getXHeight():number;getCapHeight():number;getAscent():number;getDescent():"
      "number;\n"
      " draw(batch:FontBatch,text:string,x:number,y:number):GlyphLayout;\n"
      " draw(batch:FontBatch,text:string,x:number,y:number,width:number,align:number,"
      "wrap:boolean):GlyphLayout;\n"
      " draw(batch:FontBatch,text:string,x:number,y:number,start:number,end:number,"
      "width:number,align:number,wrap:boolean,truncate?:string|null):GlyphLayout;\n"
      " draw(batch:FontBatch,layout:GlyphLayout,x:number,y:number):void;\n"
      "}\n"
      "export declare const "
      "BitmapFont:{new(data:BitmapFontData,regions:FontRegion|ReadonlyFontPages|null,"
      "integer:boolean):BitmapFont;new(flip?:boolean):BitmapFont;"
      "new(fontFile:FileHandle,flip?:boolean):BitmapFont;"
      "new(fontFile:FileHandle,region:FontRegion|null,flip?:boolean):BitmapFont;"
      "new(fontFile:FileHandle,imageFile:FileHandle,flip:boolean,integer?:boolean):"
      "BitmapFont;};\n"
      "/** A font whose letters stay sharp at any size. Draw it with the shader of "
      "createDistanceFieldShader. */\n"
      "export interface DistanceFieldFont extends BitmapFont { "
      "getDistanceFieldSmoothing():number; setDistanceFieldSmoothing(smoothing:number):"
      "void; }\n"
      "export declare const DistanceFieldFont: { "
      "new(data:BitmapFontData,regions:FontRegion|ReadonlyFontPages|null,"
      "integer:boolean):DistanceFieldFont; "
      "new(fontFile:FileHandle,flip?:boolean):DistanceFieldFont; "
      "new(fontFile:FileHandle,region:FontRegion|null,flip?:boolean):"
      "DistanceFieldFont; "
      "new(fontFile:FileHandle,imageFile:FileHandle,flip:boolean,integer?:boolean):"
      "DistanceFieldFont; createDistanceFieldShader():ShaderProgram; };\n"
      "export interface BitmapFontCache extends FontColor {\n"
      " getFont():BitmapFont;getLayouts():GdxArray<GlyphLayout>;getPageCount():number;"
      "\n"
      " getVertices(page?:number):number[]|null;getVertexCount(page:number):number;\n"
      " getX():number;getY():number;setPosition(x:number,y:number):void;translate(dx:"
      "number,dy:number):void;\n"
      " setColors(color:Color|number):void;setColors(color:Color|number,start:number,"
      "end:number):void;\n"
      " setColors(r:number,g:number,b:number,a:number):void;setAlphas(alpha:number):"
      "void;tint(color:Color):void;\n"
      " setText(text:string,x:number,y:number):GlyphLayout;\n"
      " setText(text:string,x:number,y:number,width:number,align:number,wrap:boolean):"
      "GlyphLayout;\n"
      " setText(text:string,x:number,y:number,start:number,end:number,width:number,"
      "align:number,wrap:boolean,truncate?:string|null):GlyphLayout;\n"
      " addText(text:string,x:number,y:number):GlyphLayout;\n"
      " addText(text:string,x:number,y:number,width:number,align:number,wrap:boolean):"
      "GlyphLayout;\n"
      " addText(text:string,x:number,y:number,start:number,end:number,width:number,"
      "align:number,wrap:boolean,truncate?:string|null):GlyphLayout;\n"
      " clear():void;setText(layout:GlyphLayout,x:number,y:number):void;addText(layout:"
      "GlyphLayout,x:number,y:number):void;\n"
      " draw(batch:FontBatch,alpha?:number):void;draw(batch:FontBatch,start:number,end:"
      "number):void;\n"
      "}\n"
      "export declare const "
      "BitmapFontCache:{new(font:BitmapFont,integer?:boolean):BitmapFontCache;};\n"
      "interface GlyphNumbers "
      "{size:number;items:number[];add(n:number):void;get(index:number):number;clear():"
      "void;}\n"
      "export interface GlyphRun "
      "{glyphs:GdxArray<Glyph>;xAdvances:FloatArray;x:number;y:number;width:number;"
      "wrapState:WrapState|null;reset():void;toString():string;}"
      "\n"
      "export declare const GlyphRun:{new():GlyphRun;};\n"
      "export interface GlyphLayout {readonly runs:GdxArray<GlyphRun>;readonly "
      "colors:IntArray;glyphCount:number;width:number;height:number;reset():void;"
      "toString():string;\n"
      " setText(font:BitmapFont,text:string):void;\n"
      " setText(font:BitmapFont,text:string,color:Color,width:number,align:number,wrap:"
      "boolean):void;\n"
      " setText(font:BitmapFont,text:string,start:number,end:number,color:Color,width:"
      "number,align:number,wrap:boolean,truncate:string|null):void;\n"
      " setText(font:BitmapFont,text:string,start:number,end:number,color:Color,width:"
      "number,align:number,wrap:boolean,justify:{ordinal():number},truncate:string|"
      "null):void;\n"
      "}\n"
      "export declare const GlyphLayout:{new():GlyphLayout;\n"
      " new(font:BitmapFont,text:string):GlyphLayout;\n"
      " new(font:BitmapFont,text:string,color:Color,width:number,align:number,wrap:"
      "boolean):GlyphLayout;\n"
      " new(font:BitmapFont,text:string,start:number,end:number,color:Color,width:"
      "number,align:number,wrap:boolean,truncate:string|null):GlyphLayout;\n"
      "};\n"
      "export interface BitmapFontData {\n"
      " name:string|null;imagePaths:string[]|null;fontFile:FileHandle;flipped:boolean;"
      "markupEnabled:boolean;\n"
      " padTop:number;padRight:number;padBottom:number;padLeft:number;lineHeight:"
      "number;capHeight:number;ascent:number;descent:number;down:number;\n"
      " blankLineScale:number;scaleX:number;scaleY:number;cursorX:number;spaceXadvance:"
      "number;xHeight:number;\n"
      " readonly "
      "glyphs:((Glyph|null)[]|null)[];missingGlyph:Glyph|null;breakChars:number[]|null;"
      "xChars:number[];capChars:number[];\n"
      " setGlyphRegion(glyph:Glyph,region:FontRegion):void;\n"
      " getGlyph(ch:number):Glyph|null;setGlyph(ch:number,glyph:Glyph|null):void;"
      "getFirstGlyph():Glyph;hasGlyph(ch:number):boolean;\n"
      " isWhitespace(ch:number):boolean;isBreakChar(ch:number):boolean;getWrapIndex("
      "glyphs:GdxArray<Glyph>,start:number):number;\n"
      " getGlyphs(run:GlyphRun,text:string,start:number,end:number,last:Glyph|null):"
      "void;\n"
      " setScale(scale:number):void;setScale(x:number,y:number):void;scale(amount:"
      "number):void;setLineHeight(height:number):void;\n"
      " getImagePath(index:number):string;getImagePaths():string[]|null;getFontFile():"
      "FileHandle;load(fontFile:FileHandle,flip:boolean):void;toString():string;\n"
      "}\n"
      "export declare const BitmapFontData:{new():BitmapFontData;"
      "new(fontFile:FileHandle,flip:boolean):BitmapFontData;};\n"
      "interface MeshBounds {min:LightVector; max:LightVector;}\n"
      "interface MeshMatrix {readonly val:number[];}\n"
      "export interface Mesh {\n"
      " getNumVertices():number; getMaxVertices():number; getNumIndices():number;\n"
      " getMaxIndices():number; getVertexSize():number; isInstanced():boolean;\n"
      " getVertexAttributes():VertexAttributes; "
      "getVertexAttribute(usage:number):VertexAttribute|null;\n"
      " setVertices(src:number[],offset?:number,count?:number):Mesh;\n"
      " setIndices(src:number[],offset?:number,count?:number):Mesh;\n"
      " updateVertices(dst:number,src:number[],offset?:number,count?:number):Mesh;\n"
      " getVertices(out:number[]):number[]; "
      "getVertices(start:number,out:number[]):number[];\n"
      " getVertices(start:number,count:number,out:number[],offset?:number):number[];\n"
      " getIndices(out:number[],offset?:number):void; "
      "getIndices(start:number,out:number[],offset:number):void;\n"
      " getIndices(start:number,count:number,out:number[],offset:number):void;\n"
      " calculateBoundingBox():BoundingBox; "
      "calculateBoundingBox(out:MeshBounds):void;\n"
      " calculateBoundingBox<T extends "
      "MeshBounds>(out:T,start:number,count:number,matrix?:WorldMatrix|null):T;\n"
      " extendBoundingBox<T extends "
      "MeshBounds>(out:T,start:number,count:number,matrix?:WorldMatrix|null):T;\n"
      " calculateRadius(center:LightVector,start?:number,count?:number,matrix?:"
      "WorldMatrix|null):number;\n"
      " calculateRadius(x:number,y:number,z:number,start?:number,count?:number,matrix?:"
      "WorldMatrix|null):number;\n"
      " calculateRadiusSquared(x:number,y:number,z:number,start:number,count:number,"
      "matrix:WorldMatrix|null):number;\n"
      " scale(x:number,y:number,z:number):void; "
      "transform(matrix:WorldMatrix,start?:number,count?:number):void;\n"
      " transformUV(matrix:MeshMatrix):void; dispose():void;\n"
      " enableInstancedRendering(isStatic:boolean,maxInstances:number,"
      "layout:VertexAttributes|VertexAttribute[]):Mesh;\n"
      " enableInstancedRendering(isStatic:boolean,maxInstances:number,"
      "...attributes:VertexAttribute[]):Mesh; disableInstancedRendering():Mesh;\n"
      " setInstanceData(src:number[],offset?:number,count?:number):Mesh; "
      "setInstanceData(src:FloatBuffer,count?:number):Mesh;\n"
      " updateInstanceData(dst:number,src:number[]|FloatBuffer,offset?:number,"
      "count?:number):Mesh;\n"
      " getInstancedAttributes():VertexAttributes|null; getIndexData():IndexData;\n"
      " setAutoBind(autoBind:boolean):void; bind(shader:MeshShader,locations?:"
      "number[]|null,instanceLocations?:number[]|null):void;\n"
      " unbind(shader:MeshShader,locations?:number[]|null,instanceLocations?:"
      "number[]|null):void;\n"
      " render(shader:MeshShader,primitiveType:number):void; "
      "render(shader:MeshShader,primitiveType:number,offset:number,count:number,"
      "autoBind?:boolean):void;\n"
      " getVerticesBuffer(forWriting?:boolean):FloatBuffer; "
      "getIndicesBuffer(forWriting?:boolean):ShortBuffer;\n"
      " copy(isStatic:boolean,removeDuplicates?:boolean,usage?:number[]|null):Mesh;\n"
      "}\n"
      "export interface MeshBuffer { capacity():number; position():number; "
      "position(value:number):this; limit():number; limit(value:number):this; "
      "mark():this; reset():this; clear():this; flip():this; rewind():this; "
      "remaining():number; hasRemaining():boolean; get():number; "
      "get(index:number):number; "
      "get(target:number[],offset?:number,count?:number):this; "
      "put(value:number):this; put(index:number,value:number):this; "
      "put(source:number[],offset?:number,count?:number):this; }\n"
      "export interface MeshBytes extends MeshBuffer { "
      "asFloatBuffer():MeshBuffer; asShortBuffer():MeshBuffer; }\n"
      "export interface MeshShader { getAttributeLocation(name:string):number; "
      "enableVertexAttribute(key:string|number):void; "
      "disableVertexAttribute(key:string|number):void; "
      "setVertexAttribute(key:string|number,size:number,type:number,"
      "normalize:boolean,stride:number,offset:any):void; }\n"
      "export interface MeshStorage extends Disposable { invalidate():void; }\n"
      "export interface VertexData extends MeshStorage { "
      "getBuffer(forWriting?:boolean):FloatBuffer; getNumVertices():number; "
      "getNumMaxVertices():number; getAttributes():VertexAttributes; "
      "setVertices(src:number[],offset:number,count:number):void; "
      "updateVertices(dst:number,src:number[],offset:number,count:number):void; "
      "bind(shader:MeshShader,locations?:number[]|null):void; "
      "unbind(shader:MeshShader,locations?:number[]|null):void; }\n"
      "export interface InstanceData extends MeshStorage { "
      "getBuffer(forWriting?:boolean):FloatBuffer; getNumInstances():number; "
      "getNumMaxInstances():number; getAttributes():VertexAttributes; "
      "setInstanceData(src:number[],offset:number,count:number):void; "
      "setInstanceData(src:FloatBuffer,count:number):void; "
      "updateInstanceData(dst:number,src:number[]|FloatBuffer,offset:number,"
      "count:number):void; "
      "bind(shader:MeshShader,locations?:number[]|null):void; "
      "unbind(shader:MeshShader,locations?:number[]|null):void; }\n"
      "export interface IndexData extends MeshStorage { "
      "getBuffer(forWriting?:boolean):ShortBuffer; getNumIndices():number; "
      "getNumMaxIndices():number; "
      "setIndices(src:number[],offset:number,count:number):void; "
      "setIndices(src:ShortBuffer):void; "
      "updateIndices(dst:number,src:number[],offset:number,count:number):void; "
      "bind():void; unbind():void; }\n"
      "export declare const VertexData:object; export declare const IndexData:object; "
      "export declare const InstanceData:object;\n"
      "export interface VertexArray extends VertexData {} "
      "export declare const VertexArray:{ "
      "new(count:number,layout:VertexAttributes|VertexAttribute[]):VertexArray; "
      "new(count:number,...attributes:VertexAttribute[]):VertexArray; };\n"
      "export interface VertexBufferObject extends VertexData {} "
      "export declare const VertexBufferObject:{ "
      "new(isStatic:boolean,count:number,layout:VertexAttributes|VertexAttribute[]):"
      "VertexBufferObject; "
      "new(isStatic:boolean,count:number,...attributes:VertexAttribute[]):"
      "VertexBufferObject; };\n"
      "export interface VertexBufferObjectSubData extends VertexData { "
      "getBufferHandle():number; } "
      "export declare const VertexBufferObjectSubData:{ "
      "new(isStatic:boolean,count:number,layout:VertexAttributes|VertexAttribute[]):"
      "VertexBufferObjectSubData; "
      "new(isStatic:boolean,count:number,...attributes:VertexAttribute[]):"
      "VertexBufferObjectSubData; };\n"
      "export interface VertexBufferObjectWithVAO extends VertexData {} "
      "export declare const VertexBufferObjectWithVAO:{ "
      "new(isStatic:boolean,size:number|ByteBuffer,layout:VertexAttributes|"
      "VertexAttribute[]):"
      "VertexBufferObjectWithVAO; "
      "new(isStatic:boolean,count:number,...attributes:VertexAttribute[]):"
      "VertexBufferObjectWithVAO; };\n"
      "export interface InstanceBufferObject extends InstanceData {} "
      "export declare const InstanceBufferObject:{ "
      "new(isStatic:boolean,count:number,layout:VertexAttributes|VertexAttribute[]):"
      "InstanceBufferObject; "
      "new(isStatic:boolean,count:number,...attributes:VertexAttribute[]):"
      "InstanceBufferObject; };\n"
      "export interface InstanceBufferObjectSubData extends InstanceData { "
      "getBufferHandle():number; } "
      "export declare const InstanceBufferObjectSubData:{ "
      "new(isStatic:boolean,count:number,layout:VertexAttributes|VertexAttribute[]):"
      "InstanceBufferObjectSubData; "
      "new(isStatic:boolean,count:number,...attributes:VertexAttribute[]):"
      "InstanceBufferObjectSubData; };\n"
      "export interface IndexArray extends IndexData {} "
      "export declare const IndexArray:{ new(count:number):IndexArray; };\n"
      "export interface IndexBufferObject extends IndexData {} "
      "export declare const IndexBufferObject:{ new(count:number):IndexBufferObject; "
      "new(isStatic:boolean,size:number|ByteBuffer):IndexBufferObject; };\n"
      "export interface IndexBufferObjectSubData extends IndexData {} "
      "export declare const IndexBufferObjectSubData:{ "
      "new(count:number):IndexBufferObjectSubData; "
      "new(isStatic:boolean,count:number):IndexBufferObjectSubData; };\n"
      "export declare const Mesh:{\n"
      " new(isStatic:boolean,maxVertices:number,maxIndices:number,layout:"
      "VertexAttributes|VertexAttribute[]):Mesh;\n"
      " new(isStatic:boolean,maxVertices:number,maxIndices:number,...attributes:"
      "VertexAttribute[]):Mesh;\n"
      " new(staticVertices:boolean,staticIndices:boolean,maxVertices:number,"
      "maxIndices:number,layout:VertexAttributes|VertexAttribute[]):Mesh;\n"
      " invalidateAllMeshes(app:unknown):void;\n"
      " new(kind:unknown,isStatic:boolean,maxVertices:number,maxIndices:number,layout:"
      "VertexAttributes|VertexAttribute[]):Mesh;\n"
      " new(kind:unknown,isStatic:boolean,maxVertices:number,maxIndices:number,..."
      "attributes:VertexAttribute[]):Mesh;\n"
      " transform(matrix:WorldMatrix,vertices:number[],stride:number,offset:number,"
      "dimensions:number,start:number,count:number):void;\n"
      " transformUV(matrix:MeshMatrix,vertices:number[],stride:number,offset:number,"
      "start:number,count:number):void;\n"
      " getManagedStatus():string; clearAllMeshes(app:unknown):void;\n"
      "};\n"
      "export interface Validator { "
      "validate(shader:unknown,id:number,renderable:Renderable|null):boolean; }\n"
      "export declare const Validator:object;\n"
      "export interface Uniform extends Validator { readonly alias:string|null; "
      "readonly materialMask:number; readonly environmentMask:number; readonly "
      "overallMask:number; }\n"
      "export declare const Uniform: { new(alias:string|null):Uniform; "
      "new(alias:string|null,overallMask:number):Uniform; "
      "new(alias:string|null,materialMask:number,environmentMask:number):Uniform; "
      "new(alias:string|null,materialMask:number,environmentMask:number,overallMask:"
      "number):Uniform; };\n"
      "export interface Inputs {} export declare const Inputs: { new():Inputs; "
      "readonly projTrans:Uniform; readonly viewTrans:Uniform; readonly "
      "projViewTrans:Uniform; readonly cameraPosition:Uniform; readonly "
      "cameraDirection:Uniform; readonly cameraUp:Uniform; readonly "
      "cameraNearFar:Uniform; readonly worldTrans:Uniform; readonly "
      "viewWorldTrans:Uniform; readonly projViewWorldTrans:Uniform; readonly "
      "normalMatrix:Uniform; readonly bones:Uniform; readonly shininess:Uniform; "
      "readonly opacity:Uniform; readonly diffuseColor:Uniform; readonly "
      "diffuseTexture:Uniform; readonly diffuseUVTransform:Uniform; readonly "
      "specularColor:Uniform; readonly specularTexture:Uniform; readonly "
      "specularUVTransform:Uniform; readonly emissiveColor:Uniform; readonly "
      "emissiveTexture:Uniform; readonly emissiveUVTransform:Uniform; readonly "
      "reflectionColor:Uniform; readonly reflectionTexture:Uniform; readonly "
      "reflectionUVTransform:Uniform; readonly normalTexture:Uniform; readonly "
      "normalUVTransform:Uniform; readonly ambientTexture:Uniform; readonly "
      "ambientUVTransform:Uniform; readonly alphaTest:Uniform; readonly "
      "ambientCube:Uniform; readonly dirLights:Uniform; readonly pointLights:Uniform; "
      "readonly spotLights:Uniform; readonly environmentCubemap:Uniform; };\n"
      "interface BuilderBounds {getCorner000(out:VertexPoint):LightVector;} "
      "export declare const PatchShapeBuilder:{ new():object; "
      "build(target:MeshPartBuilder, v0:VertexInfo, v1:VertexInfo, "
      "v2:VertexInfo, v3:VertexInfo, v4:number, v5:number):void; "
      "build(target:MeshPartBuilder, v0:LightVector, v1:LightVector, "
      "v2:LightVector, v3:LightVector, v4:LightVector, v5:number, "
      "v6:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number, v9:number, "
      "v10:number, v11:number, v12:number, v13:number, v14:number, v15:number, "
      "v16:number):void; "
      "}; "
      "export declare const BoxShapeBuilder:{ new():object; "
      "build(target:MeshPartBuilder, v0:LightVector, v1:LightVector, "
      "v2:LightVector, v3:LightVector, v4:LightVector, v5:LightVector, "
      "v6:LightVector, v7:LightVector):void; "
      "build(target:MeshPartBuilder, v0:VertexInfo, v1:VertexInfo, "
      "v2:VertexInfo, v3:VertexInfo, v4:VertexInfo, v5:VertexInfo, "
      "v6:VertexInfo, v7:VertexInfo):void; "
      "build(target:MeshPartBuilder, v0:WorldMatrix):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number):void; "
      "build(target:MeshPartBuilder, v0:BuilderBounds):void; "
      "}; "
      "export declare const SphereShapeBuilder:{ new():object; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number):void; "
      "build(target:MeshPartBuilder, v0:WorldMatrix, v1:number, v2:number, "
      "v3:number, v4:number, v5:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number):void; "
      "build(target:MeshPartBuilder, v0:WorldMatrix, v1:number, v2:number, "
      "v3:number, v4:number, v5:number, v6:number, v7:number, v8:number, "
      "v9:number):void; "
      "}; "
      "export declare const EllipseShapeBuilder:{ new():object; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number, v9:number, "
      "v10:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:LightVector, "
      "v3:LightVector):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:LightVector, "
      "v3:LightVector, v4:LightVector, v5:LightVector):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:LightVector, "
      "v3:LightVector, v4:number, v5:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:LightVector, "
      "v3:LightVector, v4:LightVector, v5:LightVector, v6:number, "
      "v7:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number, v9:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number, v9:number, "
      "v10:number, v11:number, v12:number, v13:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number, v9:number, "
      "v10:number, v11:number, v12:number, v13:number, v14:number, "
      "v15:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, "
      "v3:LightVector, v4:LightVector):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, "
      "v3:LightVector, v4:LightVector, v5:LightVector, v6:LightVector):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, "
      "v3:LightVector, v4:LightVector, v5:number, v6:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, "
      "v3:LightVector, v4:LightVector, v5:LightVector, v6:LightVector, "
      "v7:number, v8:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number, v9:number, "
      "v10:number, v11:number, v12:number, v13:number, v14:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number, v9:number, "
      "v10:number, v11:number, v12:number, v13:number, v14:number, v15:number, "
      "v16:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:LightVector, v6:LightVector):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number, v9:number, "
      "v10:number, v11:number, v12:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number, v9:number, "
      "v10:number, v11:number, v12:number, v13:number, v14:number, v15:number, "
      "v16:number, v17:number, v18:number):void; "
      "}; "
      "export declare const CylinderShapeBuilder:{ new():object; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, "
      "v3:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:boolean):void; "
      "}; "
      "export declare const ConeShapeBuilder:{ new():object; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, "
      "v3:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number):void; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:boolean):void; "
      "}; "
      "export declare const ArrowShapeBuilder:{ new():object; "
      "build(target:MeshPartBuilder,"
      "x1:number,y1:number,z1:number,x2:number,y2:number,z2:number,capLength:number,"
      "stemThickness:number,divisions:number):void; }; "
      "export declare const CapsuleShapeBuilder:{ new():object; "
      "build(target:MeshPartBuilder, v0:number, v1:number, v2:number):void; "
      "}; "
      "interface BuilderUV "
      "{getU():number;getV():number;getU2():number;getV2():number;} export "
      "interface MeshPartBuilder { getAttributes():VertexAttributes|null; "
      "getMeshPart():MeshPart|null; getPrimitiveType():number; "
      "setColor(tint:Color|null):void; "
      "setColor(r:number,g:number,b:number,a:number):void; "
      "setUVRange(region:BuilderUV|null):void; "
      "setUVRange(u:number,v:number,u2:number,v2:number):void; getVertexTransform<T "
      "extends WorldMatrix>(out:T):T; setVertexTransform(m:WorldMatrix|null):void; "
      "isVertexTransformationEnabled():boolean; "
      "setVertexTransformationEnabled(enabled:boolean):void; "
      "ensureVertices(n:number):void; ensureIndices(n:number):void; "
      "ensureCapacity(vertices:number,indices:number):void; "
      "ensureTriangleIndices(n:number):void; ensureRectangleIndices(n:number):void; "
      "vertex(info:VertexInfo):number; "
      "vertex(pos:LightVector,nor:LightVector|null,col:Color|null,uv:VertexUV|null):"
      "number; "
      "vertex(values:number[]):number; vertex(...values:number[]):number; "
      "addMesh(mesh:Mesh|MeshPart):void; "
      "addMesh(mesh:Mesh,start:number,count:number):void; "
      "lastIndex():number; addMesh(vertices:number[],indices:number[]):void; "
      "addMesh(vertices:number[],indices:number[],start:number,count:number):void; "
      "line(p0:number,p1:number):void; line(p0:VertexInfo,p1:VertexInfo):void; "
      "line(p0:LightVector,p1:LightVector):void; "
      "line(p0:LightVector,c0:Color,p1:LightVector,c1:Color):void; "
      "line(v0:number,v1:number,v2:number,v3:number,v4:number,v5:number):void; "
      "triangle(p0:number,p1:number,p2:number):void; "
      "triangle(p0:VertexInfo,p1:VertexInfo,p2:VertexInfo):void; "
      "triangle(p0:LightVector,p1:LightVector,p2:LightVector):void; "
      "triangle(p0:LightVector,c0:Color,p1:LightVector,c1:Color,p2:LightVector,c2:"
      "Color):void; "
      "rect(p0:number,p1:number,p2:number,p3:number):void; "
      "rect(p0:VertexInfo,p1:VertexInfo,p2:VertexInfo,p3:VertexInfo):void; "
      "rect(p0:LightVector,p1:LightVector,p2:LightVector,p3:LightVector,p4:LightVector)"
      ":void; "
      "rect(v0:number,v1:number,v2:number,v3:number,v4:number,v5:number,v6:number,v7:"
      "number,v8:number,v9:number,v10:number,v11:number,v12:number,v13:number,v14:"
      "number):void; "
      "index(i0:number):void; index(i0:number,i1:number):void; "
      "index(i0:number,i1:number,i2:number):void; "
      "index(i0:number,i1:number,i2:number,i3:number):void; "
      "index(i0:number,i1:number,i2:number,i3:number,i4:number,i5:number):void; "
      "index(i0:number,i1:number,i2:number,i3:number,i4:number,i5:number,i6:number,i7:"
      "number):void; "
      "patch(v0:VertexInfo, v1:VertexInfo, v2:VertexInfo, v3:VertexInfo, "
      "v4:number, v5:number):void; "
      "patch(v0:LightVector, v1:LightVector, v2:LightVector, v3:LightVector, "
      "v4:LightVector, v5:number, v6:number):void; "
      "patch(v0:number, v1:number, v2:number, v3:number, v4:number, v5:number, "
      "v6:number, v7:number, v8:number, v9:number, v10:number, v11:number, "
      "v12:number, v13:number, v14:number, v15:number, v16:number):void; "
      "box(v0:LightVector, v1:LightVector, v2:LightVector, v3:LightVector, "
      "v4:LightVector, v5:LightVector, v6:LightVector, v7:LightVector):void; "
      "box(v0:VertexInfo, v1:VertexInfo, v2:VertexInfo, v3:VertexInfo, "
      "v4:VertexInfo, v5:VertexInfo, v6:VertexInfo, v7:VertexInfo):void; "
      "box(v0:WorldMatrix):void; "
      "box(v0:number, v1:number, v2:number):void; "
      "box(v0:number, v1:number, v2:number, v3:number, v4:number, "
      "v5:number):void; "
      "sphere(v0:number, v1:number, v2:number, v3:number, v4:number):void; "
      "sphere(v0:WorldMatrix, v1:number, v2:number, v3:number, v4:number, "
      "v5:number):void; "
      "sphere(v0:number, v1:number, v2:number, v3:number, v4:number, v5:number, "
      "v6:number, v7:number, v8:number):void; "
      "sphere(v0:WorldMatrix, v1:number, v2:number, v3:number, v4:number, "
      "v5:number, v6:number, v7:number, v8:number, v9:number):void; "
      "circle(v0:number, v1:number, v2:LightVector, v3:LightVector):void; "
      "circle(v0:number, v1:number, v2:LightVector, v3:LightVector, "
      "v4:LightVector, v5:LightVector):void; "
      "circle(v0:number, v1:number, v2:LightVector, v3:LightVector, v4:number, "
      "v5:number):void; "
      "circle(v0:number, v1:number, v2:LightVector, v3:LightVector, "
      "v4:LightVector, v5:LightVector, v6:number, v7:number):void; "
      "circle(v0:number, v1:number, v2:number, v3:number, v4:number, v5:number, "
      "v6:number, v7:number):void; "
      "circle(v0:number, v1:number, v2:number, v3:number, v4:number, v5:number, "
      "v6:number, v7:number, v8:number, v9:number):void; "
      "circle(v0:number, v1:number, v2:number, v3:number, v4:number, v5:number, "
      "v6:number, v7:number, v8:number, v9:number, v10:number, v11:number, "
      "v12:number, v13:number):void; "
      "circle(v0:number, v1:number, v2:number, v3:number, v4:number, v5:number, "
      "v6:number, v7:number, v8:number, v9:number, v10:number, v11:number, "
      "v12:number, v13:number, v14:number, v15:number):void; "
      "ellipse(v0:number, v1:number, v2:number, v3:number, "
      "v4:number, v5:number, v6:number, v7:number, v8:number, v9:number, "
      "v10:number):void; "
      "ellipse(v0:number, v1:number, v2:number, v3:LightVector, "
      "v4:LightVector):void; "
      "ellipse(v0:number, v1:number, v2:number, v3:LightVector, v4:LightVector, "
      "v5:LightVector, v6:LightVector):void; "
      "ellipse(v0:number, v1:number, v2:number, v3:LightVector, v4:LightVector, "
      "v5:number, v6:number):void; "
      "ellipse(v0:number, v1:number, v2:number, v3:LightVector, v4:LightVector, "
      "v5:LightVector, v6:LightVector, v7:number, v8:number):void; "
      "ellipse(v0:number, v1:number, v2:number, v3:number, v4:number, v5:number, "
      "v6:number, v7:number, v8:number):void; "
      "ellipse(v0:number, v1:number, v2:number, v3:number, v4:number, v5:number, "
      "v6:number, v7:number, v8:number, v9:number, v10:number, v11:number, "
      "v12:number, v13:number, v14:number):void; "
      "ellipse(v0:number, v1:number, v2:number, v3:number, v4:number, v5:number, "
      "v6:number, v7:number, v8:number, v9:number, v10:number, v11:number, "
      "v12:number, v13:number, v14:number, v15:number, v16:number):void; "
      "ellipse(v0:number, v1:number, v2:number, v3:number, v4:number, "
      "v5:LightVector, v6:LightVector):void; "
      "ellipse(v0:number, v1:number, v2:number, v3:number, v4:number, v5:number, "
      "v6:number, v7:number, v8:number, v9:number, v10:number, v11:number, "
      "v12:number):void; "
      "ellipse(v0:number, v1:number, v2:number, v3:number, v4:number, v5:number, "
      "v6:number, v7:number, v8:number, v9:number, v10:number, v11:number, "
      "v12:number, v13:number, v14:number, v15:number, v16:number, v17:number, "
      "v18:number):void; "
      "cylinder(v0:number, v1:number, v2:number, v3:number):void; "
      "cylinder(v0:number, v1:number, v2:number, v3:number, v4:number, "
      "v5:number):void; "
      "cylinder(v0:number, v1:number, v2:number, v3:number, v4:number, "
      "v5:number, v6:boolean):void; "
      "cone(v0:number, v1:number, v2:number, v3:number):void; "
      "cone(v0:number, v1:number, v2:number, v3:number, v4:number, "
      "v5:number):void; "
      "arrow(x1:number,y1:number,z1:number,x2:number,y2:number,z2:number,"
      "capLength:number,stemThickness:number,divisions:number):void; "
      "capsule(v0:number, v1:number, v2:number):void; "
      "} export declare const MeshPartBuilder:object; export interface MeshBuilder "
      "extends MeshPartBuilder { "
      "begin(layout:VertexAttributes|number,primitive?:number):void; clear():void; "
      "end(mesh?:Mesh):Mesh; "
      "part(id:string,primitive:number,part?:MeshPart):MeshPart; "
      "getFloatsPerVertex():number; getNumVertices():number; "
      "getNumIndices():number; getVertices(out:number[],offset:number):void; "
      "getIndices(out:number[],offset:number):void; "
      "ensureTriangles(count:number,triangles?:number):void; "
      "ensureRectangles(count:number,rectangles?:number):void; } export declare "
      "const MeshBuilder:{new():MeshBuilder; readonly MAX_VERTICES:number;readonly "
      "MAX_INDEX:number;createAttributes(usage:number):VertexAttributes;}; "
      "\n",
      "export interface VertexLayoutIterator { hasNext(): boolean; next(): "
      "VertexAttribute; remove(): void; } export interface VertexAttributes { "
      "readonly vertexSize: number; size(): number; get(index: number): "
      "VertexAttribute; findByUsage(usage: number): VertexAttribute | null; "
      "getOffset(usage: number, missing?: number): number; getMask(): number; "
      "getMaskWithSizePacked(): number; getBoneWeights(): number; "
      "getTextureCoordinates(): number; hashCode(): number; toString(): "
      "string; equals(other: unknown): boolean; compareTo(other: "
      "VertexAttributes): number; iterator(): VertexLayoutIterator; } export "
      "declare const VertexAttributes: { new (...attributes: "
      "VertexAttribute[]): VertexAttributes; new (attributes: "
      "VertexAttribute[]): VertexAttributes; }; "
      "interface JsonSink "
      "{write(data:string|number|number[],offset?:number,count?:number):void;close():"
      "void;flush():void;} "
      "interface JsonBuffer {append(value:unknown):this; "
      "toString():string;length():number;setLength(n:number):void;} interface "
      "JsonOutput "
      "{object(name?:string):this;array(name?:string):this;name(name:string):this;set("
      "name:string,value:unknown):this;value(value:unknown):this;valueFloat(value:"
      "number):"
      "this;valueDouble(value:number):this;valueLong(value:number|bigint):this;"
      "setLong(name:string,value:number|bigint):this;setFloat(name:string,value:number)"
      ":this;"
      "setDouble(name:string,value:number):this;json(text:string):"
      "this;json(name:string,text:string):this;pop():this;"
      "setQuoteLongValues(quote:boolean):void;setOutputType(mode:{"
      "quoteName(name:string):string;quoteValue(value:unknown):string}):void;} "
      "export interface JsonString extends "
      "JsonOutput{getBuffer():JsonBuffer;reset():void;toString():string;close():this;} "
      "export declare const "
      "JsonString:{new(initialBufferSize?:number):JsonString}; export "
      "interface JsonWriter extends "
      "JsonOutput{getWriter():JsonSink;setWriter(writer:JsonSink):void;write(chars:"
      "number[],offset:number,length:number):void;close():void;flush():void;append("
      "text:string|number|null,start?:number,end?:number):this;} "
      "export declare const JsonWriter:{new(writer:JsonSink):JsonWriter}; "
      "export interface CharMap "
      "{getEncodingMap():number[];getDecodingMap():number[];} export declare "
      "const CharMap:{new(char63:number,char64:number):CharMap}; export "
      "declare const Base64Coder:{readonly regularMap:CharMap;readonly "
      "urlsafeMap:CharMap; "
      "encodeString(text:string,urlsafe?:boolean):string;decodeString(text:string,"
      "urlsafe?:boolean):string; "
      "encode(bytes:number[],option?:number|number[]|CharMap):number[];encode(bytes:"
      "number[],offset:number,length:number,map:number[]|CharMap):number[]; "
      "decode(chars:string|number[],map?:CharMap|number[]):number[];decode(chars:"
      "number[],offset:number,length:number,map:number[]|CharMap):number[]; "
      "encodeLines(bytes:number[]):string; "
      "encodeLines(bytes:number[],offset:number,length:number,lineLength:number,"
      "separator:string,map:CharMap|number[]):string; "
      "decodeLines(text:string,map?:number[]|CharMap):number[];}; "
      "export interface InputProcessor { keyDown(arg0:number):boolean; "
      "keyUp(arg0:number):boolean; keyTyped(arg0:number):boolean; "
      "touchDown(arg0:number, arg1:number, arg2:number, arg3:number):boolean; "
      "touchUp(arg0:number, arg1:number, arg2:number, arg3:number):boolean; "
      "touchCancelled(arg0:number, arg1:number, arg2:number, "
      "arg3:number):boolean; touchDragged(arg0:number, arg1:number, "
      "arg2:number):boolean; mouseMoved(arg0:number, arg1:number):boolean; "
      "scrolled(arg0:number, arg1:number):boolean; } export interface "
      "InputEventQueue { keyDown(arg0:number, time:number):boolean; "
      "keyUp(arg0:number, time:number):boolean; keyTyped(arg0:number, "
      "time:number):boolean; touchDown(arg0:number, arg1:number, arg2:number, "
      "arg3:number, time:number):boolean; touchUp(arg0:number, arg1:number, "
      "arg2:number, arg3:number, time:number):boolean; "
      "touchDragged(arg0:number, arg1:number, arg2:number, "
      "time:number):boolean; mouseMoved(arg0:number, arg1:number, "
      "time:number):boolean; scrolled(arg0:number, arg1:number, "
      "time:number):boolean; "
      "drain(processor:InputProcessor|null):void;getCurrentEventTime():number; "
      "} export interface InputAdapter extends InputProcessor {} export "
      "interface ProcessorList "
      "{size:number;get(index:number):InputProcessor;first():InputProcessor;peek():"
      "InputProcessor; "
      "add(processor:InputProcessor):void;clear():void;} export interface "
      "InputMultiplexer extends InputProcessor { "
      "addProcessor(processor:InputProcessor):void;addProcessor(index:number,processor:"
      "InputProcessor):void; "
      "removeProcessor(processor:InputProcessor|number):void;size():number;clear():"
      "void; "
      "setProcessors(processors:ProcessorList|InputProcessor[]):void;setProcessors(..."
      "processors:InputProcessor[]):void;getProcessors():SnapshotArray<InputProcessor>;"
      "} "
      "export declare const InputAdapter:{new():InputAdapter}; export declare "
      "const InputEventQueue:{new():InputEventQueue}; export declare const "
      "InputMultiplexer:{new(...processors:InputProcessor[]):InputMultiplexer;new("
      "processors:InputProcessor[]):InputMultiplexer}; "
      "export interface HttpHeaders {get(key:string):string|null; "
      "put(key:string, value:string):string|null; "
      "containsKey(key:string):boolean; remove(key:string):string|null; "
      "size():number; clear():void} export interface HttpRequest { "
      "getMethod():string|null; setMethod(value:string):void; "
      "getUrl():string|null; setUrl(value:string):void; "
      "getHeaders():HttpHeaders; setHeader(name:string,value:string):void; "
      "getContent():string|null; setContent(value:string):void; "
      "setContent(stream:unknown,length:number):void; "
      "getContentStream():any; getContentLength():number; "
      "getTimeOut():number; setTimeOut(value:number):void; "
      "getFollowRedirects():boolean; setFollowRedirects(value:boolean):void; "
      "getIncludeCredentials():boolean; "
      "setIncludeCredentials(value:boolean):void; reset():void; } export "
      "declare const HttpRequest: {new(method?:string):HttpRequest}; export "
      "interface HttpRequestBuilder {newRequest():this; "
      "method(method:string):this; url(url:string):this; "
      "timeout(timeout:number):this; content(body:string):this; "
      "content(stream:unknown,length:number):this; "
      "header(name:string,value:string):this; "
      "followRedirects(follow:boolean):this; "
      "includeCredentials(include:boolean):this; build():HttpRequest; "
      "formEncodedContent(content:unknown):this; jsonContent(content:unknown):this; "
      "basicAuthentication(username:string|null,password:string|null):this} export "
      "declare const HttpParametersUtils: {defaultEncoding:string; "
      "nameValueSeparator:string; parameterSeparator:string; "
      "convertHttpParameters(parameters:unknown):string}; export "
      "declare const HttpRequestBuilder: {new():HttpRequestBuilder; baseUrl:string; "
      "defaultTimeout:number; json:any}; "
      "interface RenderablePool { obtain():Renderable; } export interface "
      "ModelInstance { readonly model:Model; transform:Matrix4|null; "
      "userData:unknown; readonly nodes:GdxArray<Node>; readonly "
      "materials:GdxArray<Material>; readonly animations:GdxArray<Animation>; "
      "copy():ModelInstance; "
      "copyAnimation(source:Animation,shareKeyframes?:boolean):void; "
      "copyAnimations(source:GdxArray<Animation>,shareKeyframes?:boolean):void; "
      "getRenderable(out:Renderable,node?:Node,part?:NodePart):Renderable; "
      "getRenderables(out:GdxArray<Renderable>,pool:RenderablePool):void; "
      "calculateTransforms():void; "
      "calculateBoundingBox(out:ModelBounds):BoundingBox; "
      "extendBoundingBox(out:ModelBounds):BoundingBox; "
      "getAnimation(id:string,ignoreCase?:boolean):Animation|null; "
      "getMaterial(id:string,ignoreCase?:boolean):Material|null; "
      "getNode(id:string,recursive?:boolean,ignoreCase?:boolean):Node|null; } "
      "export declare const ModelInstance:{ defaultShareKeyframes:boolean; "
      "new(model:Model):ModelInstance; new(model:Model, "
      "transform:WorldMatrix|null):ModelInstance; "
      "new(model:Model,position:LightVector):ModelInstance; "
      "new(model:Model,x:number,y:number,z:number):ModelInstance; "
      "new(model:Model,ids:string[]):ModelInstance; "
      "new(model:Model,...ids:string[]):ModelInstance; "
      "new(model:Model,ids:GdxArray<string>):ModelInstance; "
      "new(model:Model,transform:WorldMatrix|null,ids:string[]):ModelInstance; "
      "new(model:Model,transform:WorldMatrix|null,...ids:string[]):ModelInstance; "
      "new(model:Model,transform:WorldMatrix|null,ids:GdxArray<string>,"
      "shareKeyframes?:boolean):ModelInstance; "
      "new(source:ModelInstance,transform?:WorldMatrix|null,shareKeyframes?:boolean):"
      "ModelInstance;new(model:Model,id:string,merge:boolean):ModelInstance; "
      "new(model:Model,id:string,parent:boolean,merge:boolean):ModelInstance; "
      "new(model:Model,id:string,recursive:boolean,parent:boolean,merge:boolean):"
      "ModelInstance; "
      "new(model:Model,transform:WorldMatrix|null,id:string,merge:boolean):"
      "ModelInstance; "
      "new(model:Model,transform:WorldMatrix|null,id:string,parent:boolean,merge:"
      "boolean):ModelInstance; "
      "new(model:Model,transform:WorldMatrix|null,id:string,recursive:boolean,parent:"
      "boolean,merge:boolean,share?:boolean):ModelInstance; "
      "}; "
      "interface NodeRotation { x:number; y:number; z:number; w:number; "
      "set(x:number,y:number,z:number,w:number):NodeRotation; } interface "
      "ModelBounds { inf():ModelBounds; isValid():boolean; } interface "
      "NodeChildren { iterator():NodeCursor; } interface NodeCursor { "
      "hasNext():boolean; next():Node; } export interface Node { id:string|null; "
      "inheritTransform:boolean; isAnimated:boolean; readonly translation:Vector3; "
      "readonly scale:Vector3; readonly rotation:Quaternion; readonly "
      "localTransform:Matrix4; readonly "
      "globalTransform:Matrix4; parts:GdxArray<NodePart>; "
      "calculateLocalTransform():Matrix4; "
      "calculateWorldTransform():Matrix4; "
      "calculateTransforms(recursive:boolean):void; "
      "calculateBoneTransforms(recursive:boolean):void; "
      "calculateBoundingBox(out:ModelBounds,transform?:boolean):BoundingBox; "
      "extendBoundingBox(out:ModelBounds,transform?:boolean):BoundingBox; "
      "attachTo(parent:Node):void; detach():void; hasChildren():boolean; "
      "getChildCount():number; getChild(index:number):Node; "
      "getChild(id:string,recursive:boolean,ignoreCase:boolean):Node|null; "
      "addChild(child:Node):number; insertChild(index:number,child:Node):number; "
      "addChildren(nodes:GdxArray<Node>|NodeChildren):number; "
      "insertChildren(index:number,nodes:GdxArray<Node>|NodeChildren):number; "
      "removeChild(child:Node):boolean; getChildren():NodeChildren; "
      "getParent():Node|null; hasParent():boolean; copy():Node; } export declare "
      "const Node:{ new():Node; "
      "getNode(nodes:GdxArray<Node>,id:string,recursive:boolean,ignoreCase:boolean):"
      "Node|null; "
      "}; export interface Disposable { dispose():void; } "
      "export declare const Disposable:object; interface "
      "ManagedObjects { iterator():ManagedCursor; } interface ManagedCursor { "
      "hasNext():boolean; next():Disposable; } export interface Model { readonly "
      "materials:GdxArray<Material>; readonly nodes:GdxArray<Node>; readonly "
      "animations:GdxArray<Animation>; readonly meshes:GdxArray<Mesh>; "
      "readonly meshParts:GdxArray<MeshPart>; "
      "manageDisposable(item:Disposable):void; "
      "getManagedDisposables():ManagedObjects; dispose():void; "
      "calculateTransforms():void; "
      "calculateBoundingBox(out:ModelBounds):BoundingBox; "
      "extendBoundingBox(out:ModelBounds):BoundingBox; "
      "getAnimation(id:string,ignoreCase?:boolean):Animation|null; "
      "getMaterial(id:string,ignoreCase?:boolean):Material|null; "
      "getNode(id:string,recursive?:boolean,ignoreCase?:boolean):Node|null; } "
      "export declare const Model:{ new():Model; "
      "new(data:ModelData,provider?:any):Model; }; "
      "interface VertexPoint extends LightVector { "
      "set(x:number,y:number,z:number):VertexPoint; "
      "set(value:LightVector):VertexPoint; } interface VertexUV { x:number; "
      "y:number; } interface WorldMatrix { readonly val:number[]; "
      "setTranslation(x:number,y:number,z:number):WorldMatrix; "
      "set(source:any):WorldMatrix; mul(other:any):WorldMatrix; idt():WorldMatrix; "
      "scl(x:number,y?:number,z?:number):WorldMatrix; "
      "rotate(x:number,y:number,z:number,degrees:number):WorldMatrix; } export "
      "interface "
      "MeshPart { id:string|null; mesh:Mesh|null; offset:number; size:number; "
      "primitiveType:number; radius:number; readonly center:Vector3; readonly "
      "halfExtents:Vector3; update():void; "
      "render(shader:MeshShader,autoBind?:boolean):void; "
      "set(source:MeshPart):MeshPart; "
      "set(id:string|null,mesh:unknown,offset:number,size:number,type:number):MeshPart;"
      " "
      "equals(other:unknown):boolean; } export declare const MeshPart:{ "
      "new(source?:MeshPart):MeshPart; "
      "new(id:string|null,mesh:unknown,offset:number,size:number,type:number):MeshPart;"
      " "
      "}; export interface Renderable { readonly meshPart:MeshPart; readonly "
      "worldTransform:Matrix4; material:Material|null; "
      "environment:Environment|null; bones:(Matrix4|null)[]|null; shader:Shader|null; "
      "userData:unknown; set(source:Renderable):Renderable; } export interface "
      "NodePart { meshPart:MeshPart|null; material:Material|null; "
      "enabled:boolean; bones:(Matrix4|null)[]|null; invBoneBindTransforms:any; "
      "copy():NodePart; setRenderable(out:Renderable):Renderable; } export "
      "declare const NodePart:{ new():NodePart; "
      "new(meshPart:MeshPart|null,material:Material|null):NodePart; }; export "
      "interface NodeKeyframe<T> { keytime:number; readonly value:T; } export "
      "declare const NodeKeyframe:{ new<T>(time:number,value:T):NodeKeyframe<T>; "
      "}; export interface NodeAnimation { node:Node|null; "
      "translation:GdxArray<NodeKeyframe<any>>|null; "
      "scaling:GdxArray<NodeKeyframe<any>>|null; "
      "rotation:GdxArray<NodeKeyframe<any>>|null; } export interface Animation { "
      "id:string|null; duration:number; nodeAnimations:GdxArray<NodeAnimation>; } "
      "export interface VertexInfo { readonly position:Vector3; readonly "
      "normal:Vector3; readonly color:Color; readonly uv:Vector2; "
      "hasPosition:boolean; hasNormal:boolean; hasColor:boolean; hasUV:boolean; "
      "reset():void; set(other:VertexInfo|null):VertexInfo; "
      "set(position:LightVector|null,normal:LightVector|null,color:Color|null,uv:"
      "VertexUV|null):VertexInfo; "
      "setPos(v:LightVector|null):VertexInfo; "
      "setPos(x:number,y:number,z:number):VertexInfo; "
      "setNor(v:LightVector|null):VertexInfo; "
      "setNor(x:number,y:number,z:number):VertexInfo; "
      "setCol(c:Color|null):VertexInfo; "
      "setCol(r:number,g:number,b:number,a:number):VertexInfo; "
      "setUV(v:VertexUV|null):VertexInfo; setUV(u:number,v:number):VertexInfo; "
      "lerp(target:VertexInfo,alpha:number):VertexInfo; } export declare const "
      "NodeAnimation:{new():NodeAnimation;}; export declare const "
      "Animation:{new():Animation;}; export declare const "
      "Renderable:{new():Renderable;}; export declare const "
      "VertexInfo:{new():VertexInfo;}; "
      "interface AttributeIterator { hasNext():boolean; next():Attribute; "
      "remove():void; } export interface Attributes { getMask():number; "
      "get(type:number): Attribute|null; "
      "get(out:GdxArray<Attribute>,type:number):GdxArray<Attribute>; "
      "get(cls:unknown,type:number):Attribute|null; has(type:number):boolean; "
      "clear():void; size():number; sort():void; remove(type:number):void; "
      "set(...values:Attribute[]):void; "
      "set(values:Attribute[]|GdxArray<Attribute>|Attributes):void; "
      "same(other:Attributes|null,compareValues?:boolean):boolean; "
      "compare(a:Attribute,b:Attribute):number; iterator():AttributeIterator; "
      "attributesHash():number; hashCode():number; equals(other:unknown):boolean; "
      "compareTo(other:Attributes):number; } export declare const Attributes:{ "
      "new():Attributes; }; export interface Material extends Attributes { "
      "id:string; copy():Material; } export declare const Material:{ "
      "new():Material; new(id:string):Material; "
      "new(values:Attribute[]|GdxArray<Attribute>|Material):Material; "
      "new(id:string,values:Attribute[]|GdxArray<Attribute>|Material):Material; "
      "new(...values:Attribute[]):Material; "
      "new(id:string,...values:Attribute[]):Material; "
      "}; export interface BaseLight<T = any> { readonly color:Color; "
      "setColor(color:Color):BaseLight; "
      "setColor(r:number,g:number,b:number,a:number):BaseLight; } export "
      "interface "
      "Environment extends Attributes { shadowMap:ShadowMap|null; "
      "add(lights:BaseLight|BaseLight[]|GdxArray<BaseLight>):Environment; "
      "add(...lights:BaseLight[]):Environment; "
      "remove(type:number):void; "
      "remove(lights:BaseLight|BaseLight[]|GdxArray<BaseLight>):Environment; "
      "remove(...lights:BaseLight[]):Environment; } "
      "export declare const Environment:{new():Environment;}; "
      "interface MaterialTexture { getWidth():number; getHeight():number; } "
      "interface LightVector { x:number; y:number; z:number; } "
      "interface DirectionalSource { readonly color:Color; readonly "
      "direction:LightVector; } "
      "interface PointSource { readonly color:Color; readonly position:Vector3; "
      "intensity:number; } "
      "interface SpotSource extends PointSource { readonly direction:LightVector; "
      "cutoffAngle:number; exponent:number; } "
      "interface TextureSetting { getGLEnum():number; } interface MaterialRegion "
      "{ getTexture():unknown; getU(): number; getV():number; getU2():number; "
      "getV2():number; } export interface TextureDescriptor<T = any> { "
      "texture:GLTexture|null; "
      "minFilter:TextureFilter|null; magFilter:TextureFilter|null; "
      "uWrap:TextureWrap|null; vWrap:TextureWrap|null; "
      "set(other:TextureDescriptor):void; "
      "set(texture:GLTexture|null,min:TextureSetting|null,mag:TextureSetting|"
      "null,u:"
      "TextureSetting|null,v:TextureSetting|null):void; "
      "hashCode():number; compareTo(other:TextureDescriptor):number; "
      "equals(other:unknown):boolean; } export declare const TextureDescriptor:{ "
      "new<T>(texture?:MaterialTexture|null):TextureDescriptor<T>; "
      "new<T>(texture:MaterialTexture|null,min:TextureSetting|null,mag:TextureSetting|"
      "null,u:"
      "TextureSetting|null,v:TextureSetting|null):TextureDescriptor<T>; "
      "}; export interface DirectionalLightsAttribute extends Attribute { "
      "readonly lights:GdxArray<DirectionalSource|null>; "
      "copy():DirectionalLightsAttribute; } export "
      "declare const DirectionalLightsAttribute: { "
      "new(source:DirectionalLightsAttribute):DirectionalLightsAttribute; "
      "new():DirectionalLightsAttribute; is(mask:number):boolean; readonly "
      "Type:number; readonly Alias:string; }; export interface "
      "PointLightsAttribute extends Attribute { readonly "
      "lights:GdxArray<PointSource|null>; "
      "copy():PointLightsAttribute; } export declare const PointLightsAttribute: "
      "{ new(source:PointLightsAttribute):PointLightsAttribute; "
      "new():PointLightsAttribute; is(mask:number):boolean; readonly Type:number; "
      "readonly Alias:string; }; export interface SpotLightsAttribute extends "
      "Attribute { readonly lights:GdxArray<SpotSource|null>; "
      "copy():SpotLightsAttribute; } "
      "export declare const SpotLightsAttribute: { "
      "new(source:SpotLightsAttribute):SpotLightsAttribute; "
      "new():SpotLightsAttribute; is(mask:number):boolean; readonly Type:number; "
      "readonly Alias:string; }; export interface TextureAttribute extends "
      "Attribute { readonly textureDescription:TextureDescriptor; offsetU:number; "
      "offsetV:number; scaleU:number; scaleV:number; uvIndex:number; "
      "set(region:MaterialRegion):void; copy():TextureAttribute; } export declare "
      "const TextureAttribute: { new(source:TextureAttribute):TextureAttribute; "
      "new(type:number,source?:TextureDescriptor|MaterialTexture|MaterialRegion|null):"
      "TextureAttribute; "
      "new(type:number,source:TextureDescriptor,offsetU:number,offsetV:number,scaleU:"
      "number,scaleV:number,uvIndex?:number):TextureAttribute; "
      "is(mask:number):boolean; readonly Diffuse:number; readonly "
      "DiffuseAlias:string; "
      "createDiffuse(source:MaterialTexture|MaterialRegion|null):TextureAttribute; "
      "readonly Specular:number; readonly SpecularAlias:string; "
      "createSpecular(source:MaterialTexture|MaterialRegion|null):TextureAttribute; "
      "readonly Bump:number; "
      "readonly BumpAlias:string; "
      "createBump(source:MaterialTexture|MaterialRegion|null):TextureAttribute; "
      "readonly Normal:number; readonly NormalAlias:string; "
      "createNormal(source:MaterialTexture|MaterialRegion|null):TextureAttribute; "
      "readonly Ambient:number; "
      "readonly AmbientAlias:string; "
      "createAmbient(source:MaterialTexture|MaterialRegion|null):TextureAttribute; "
      "readonly Emissive:number; "
      "readonly EmissiveAlias:string; "
      "createEmissive(source:MaterialTexture|MaterialRegion|null):TextureAttribute; "
      "readonly "
      "Reflection:number; readonly ReflectionAlias:string; "
      "createReflection(source:MaterialTexture|MaterialRegion|null):TextureAttribute; "
      "}; export interface "
      "CubemapAttribute extends Attribute { readonly "
      "textureDescription:TextureDescriptor; copy():CubemapAttribute; } export "
      "declare const CubemapAttribute: { "
      "new(source:CubemapAttribute):CubemapAttribute; "
      "new(type:number,source?:TextureDescriptor|MaterialTexture|null):"
      "CubemapAttribute; "
      "is(mask:number):boolean; readonly EnvironmentMap:number; readonly "
      "EnvironmentMapAlias:string; }; "
      "export interface Attribute { readonly type:number; copy():Attribute; "
      "hashCode():number; compareTo(other:Attribute):number; toString():string; "
      "equals(other:unknown):boolean; } export declare const Attribute:{ "
      "new(type:number):Attribute; register(alias:string):number; "
      "getAttributeType(alias:string):number; "
      "getAttributeAlias(type:number):string|null; }; export interface "
      "ColorAttribute extends Attribute { readonly color:Color; "
      "copy():ColorAttribute; } export declare const ColorAttribute: { "
      "new(type:number):ColorAttribute; "
      "new(type:number,color:Color|null):ColorAttribute; "
      "new(type:number,r:number,g:number,b:number,a:number):ColorAttribute; "
      "new(source:ColorAttribute):ColorAttribute; is(mask:number):boolean; "
      "readonly Diffuse:number; readonly DiffuseAlias:string; "
      "createDiffuse(color:Color|null):ColorAttribute; "
      "createDiffuse(r:number,g:number,b:number,a:number):ColorAttribute; "
      "readonly Specular:number; readonly SpecularAlias:string; "
      "createSpecular(color:Color|null):ColorAttribute; "
      "createSpecular(r:number,g:number,b:number,a:number):ColorAttribute; "
      "readonly Ambient:number; readonly AmbientAlias:string; "
      "createAmbient(color:Color|null):ColorAttribute; "
      "createAmbient(r:number,g:number,b:number,a:number):ColorAttribute; "
      "readonly Emissive:number; readonly EmissiveAlias:string; "
      "createEmissive(color:Color|null):ColorAttribute; "
      "createEmissive(r:number,g:number,b:number,a:number):ColorAttribute; "
      "readonly Reflection:number; readonly ReflectionAlias:string; "
      "createReflection(color:Color|null):ColorAttribute; "
      "createReflection(r:number,g:number,b:number,a:number):ColorAttribute; "
      "readonly AmbientLight:number; readonly AmbientLightAlias:string; "
      "createAmbientLight(color:Color|null):ColorAttribute; "
      "createAmbientLight(r:number,g:number,b:number,a:number):ColorAttribute; "
      "readonly Fog:number; readonly FogAlias:string; "
      "createFog(color:Color|null):ColorAttribute; "
      "createFog(r:number,g:number,b:number,a:number):ColorAttribute; }; export "
      "interface FloatAttribute extends Attribute { value:number; "
      "copy():FloatAttribute; } export declare const FloatAttribute: { "
      "new(type:number,value?:number):FloatAttribute; readonly Shininess:number; "
      "readonly ShininessAlias:string; "
      "createShininess(value:number):FloatAttribute; readonly AlphaTest:number; "
      "readonly AlphaTestAlias:string; "
      "createAlphaTest(value:number):FloatAttribute; }; export interface "
      "IntAttribute extends Attribute { value:number; copy():IntAttribute; } "
      "export declare const IntAttribute: { "
      "new(type:number,value?:number):IntAttribute; readonly CullFace:number; "
      "readonly CullFaceAlias:string; createCullFace(value:number):IntAttribute; "
      "}; export interface BlendingAttribute extends Attribute { blended:boolean; "
      "sourceFunction:number; destFunction:number; opacity:number; "
      "copy():BlendingAttribute; } export declare const BlendingAttribute: { "
      "new():BlendingAttribute; new(opacity:number):BlendingAttribute; "
      "new(source:BlendingAttribute|null):BlendingAttribute; "
      "new(blended:boolean,opacity:number):BlendingAttribute; "
      "new(source:number,dest:number,opacity?:number):BlendingAttribute; "
      "new(blended:boolean,source:number,dest:number,opacity:number):BlendingAttribute;"
      " "
      "readonly Type:number; readonly Alias:string; is(mask:number):boolean; }; "
      "export interface DepthTestAttribute extends Attribute { depthFunc:number; "
      "depthRangeNear:number; depthRangeFar:number; depthMask:boolean; "
      "copy():DepthTestAttribute; } export declare const DepthTestAttribute: { "
      "new():DepthTestAttribute; new(mask:boolean):DepthTestAttribute; "
      "new(func:number,mask?:boolean):DepthTestAttribute; "
      "new(source:DepthTestAttribute):DepthTestAttribute; "
      "new(func:number,near:number,far:number,mask?:boolean):DepthTestAttribute; "
      "new(type:number,func:number,near:number,far:number,mask:boolean):"
      "DepthTestAttribute; "
      "readonly Type:number; readonly Alias:string; is(mask:number):boolean; }; "
      "export declare const InputStringValidator: object;\n"
      "export declare const NativeInputCloseCallback: object;\n"
      "export declare const TextInputWrapper: object;\n"
      "export interface TextInputWrapper { getText(): string; "
      "getSelectionStart(): number; getSelectionEnd():number; "
      "writeResults(text:string,start:number,end:number):void; } export "
      "interface InputStringValidator { validate(value:string):boolean; } "
      "export interface NativeInputCloseCallback { "
      "onClose(confirmativeAction:boolean):boolean; } export interface "
      "NativeInputConfiguration { getType(): OnscreenKeyboardType|null; setType(type: "
      "AssetEnum|null):NativeInputConfiguration; "
      "isPreventCorrection():boolean; "
      "setPreventCorrection(prevent:boolean):NativeInputConfiguration; "
      "getTextInputWrapper():TextInputWrapper|null;setTextInputWrapper(wrapper:"
      "TextInputWrapper|null):NativeInputConfiguration; "
      "isMultiLine():boolean;setMultiLine(multiLine:boolean):NativeInputConfiguration; "
      "getMaxLength():number;setMaxLength(maxLength:number):NativeInputConfiguration; "
      "getValidator():InputStringValidator|null;setValidator(validator:"
      "InputStringValidator|null):NativeInputConfiguration; "
      "getPlaceholder():string|null;setPlaceholder(placeholder:string|null):"
      "NativeInputConfiguration; "
      "isMaskInput():boolean;setMaskInput(mask:boolean):NativeInputConfiguration; "
      "isShowUnmaskButton():boolean;setShowUnmaskButton(show:boolean):"
      "NativeInputConfiguration; "
      "getAutoComplete():string[]|null; "
      "setAutoComplete(values:string[]|null):NativeInputConfiguration; "
      "getCloseCallback():NativeInputCloseCallback|null; "
      "setCloseCallback(callback:NativeInputCloseCallback|null):"
      "NativeInputConfiguration; "
      "validate():void; } export declare const "
      "NativeInputConfiguration:{new():NativeInputConfiguration;}; "
      "export interface ElementAttributes {size: number; get(key: string): "
      "string | null; put(key: string, value: string): string | null; "
      "containsKey(key: string): boolean; remove(key: string): string | null; "
      "clear(): void; } export interface Element { getName():string; "
      "getParent(): Element | null; getChildren(): GdxArray<Element> | null; "
      "getChild(index:number):Element; getChildCount():number; "
      "addChild(child:Element):void; removeChild(child:number|Element):void; "
      "replaceChild(child:Element, replacement:Element):void; remove():void; "
      "getChildByName(name:string):Element|null; "
      "getChildByNameRecursive(name:string):Element|null; "
      "hasChild(name:string):boolean; hasChildRecursive(name:string):boolean; "
      "getChildrenByName(name:string):GdxArray<Element>; "
      "getChildrenByNameRecursively(name:string):GdxArray<Element>; "
      "getText():string|null;setText(text:string|null):void; "
      "getAttributes():ObjectMap<string,string>|null;hasAttribute(name:string):boolean;"
      "setAttribute(name:string,value:string):void; "
      "getAttribute(name:string,defaultValue?:string):string; "
      "getAttribute(name:string,defaultValue:string|null):string|null; "
      "get(name:string,defaultValue?:string):string;get(name:string,defaultValue:"
      "string|null):string|null; "
      "getBoolean(name:string,defaultValue?:boolean):boolean; "
      "getBooleanAttribute(name:string,defaultValue?:boolean):boolean; "
      "getFloat(name:string,defaultValue?:number):number; "
      "getFloatAttribute(name:string,defaultValue?:number):number; "
      "getInt(name:string,defaultValue?:number):number; "
      "getIntAttribute(name:string,defaultValue?:number):number; "
      "toString(indent?:string):string; } export declare const Element: { "
      "new(name:string, parent: Element|null):Element; }; "
      "export interface JsonIterator { hasNext(): boolean; next(): JsonValue; "
      "remove(): void; iterator(): JsonIterator; } export interface JsonValue "
      "{ name: string | null; parent: JsonValue | null; child: JsonValue | "
      "null; last: JsonValue | null; prev: JsonValue | null; next: JsonValue | "
      "null; size: number; get(key: string | number): JsonValue | null; "
      "getIgnoreCase(name: string): JsonValue | null; require(key: string | "
      "number): JsonValue; has(name: string): boolean; getChild(name: string): "
      "JsonValue | null; hasChild(name: string): boolean; iterator(name?: "
      "string): JsonIterator; remove(): void; remove(key: string | number): "
      "JsonValue | null; replace(other: JsonValue): void; setChild(value: "
      "JsonValue): void; setChild(name: string, value: JsonValue): void; "
      "addChild(value: JsonValue): void; addChild(name: string, value: "
      "JsonValue): void; addChildFirst(value: JsonValue): void; setName(name: "
      "string | null): void; setNext(value: JsonValue | null): void; "
      "setPrev(value: JsonValue | null): void; set(value: string | null | "
      "boolean | JsonValue): void; set(value: number, spelling: string | "
      "null): void; setNull(): void; type(): ValueType; setType(type: ValueType | "
      "null): void; nameEquals(value: string | null): boolean; "
      "equalsString(value: string | null): boolean; isEmpty(): boolean; "
      "prettyPrint(output: AssetEnum, columns: number): string; prettyPrint(output: "
      "AssetEnum, writer: JsonSink): void; prettyPrint(settings: "
      "PrettyPrintSettings): string; toString(): string | null; "
      "notEmpty(): boolean; trace(): string; toJson(output: AssetEnum): string "
      "| null; toJson(output: AssetEnum, writer: JsonSink): void; isObject(): boolean; "
      "isArray(): boolean; isString(): boolean; "
      "isDouble(): boolean; isLong(): boolean; isBoolean(): boolean; isNull(): "
      "boolean; isNumber(): boolean; isValue(): boolean; asString(): string | "
      "null; asStringArray(): (string | null)[]; getString(key: string | "
      "number): string | null; getString(name: string, defaultValue: string | "
      "null): string | null; asFloat(): number; asFloatArray(): number[]; "
      "getFloat(key: string | number): number; getFloat(name: string, "
      "defaultValue: number): number; asDouble(): number; asDoubleArray(): "
      "number[]; getDouble(key: string | number): number; getDouble(name: "
      "string, defaultValue: number): number; asLong(): number; asLongArray(): "
      "number[]; getLong(key: string | number): number; getLong(name: string, "
      "defaultValue: number): number; asInt(): number; asIntArray(): number[]; "
      "getInt(key: string | number): number; getInt(name: string, "
      "defaultValue: number): number; asBoolean(): boolean; asBooleanArray(): "
      "boolean[]; getBoolean(key: string | number): boolean; getBoolean(name: "
      "string, defaultValue: boolean): boolean; asByte(): number; "
      "asByteArray(): number[]; getByte(key: string | number): number; "
      "getByte(name: string, defaultValue: number): number; asShort(): number; "
      "asShortArray(): number[]; getShort(key: string | number): number; "
      "getShort(name: string, defaultValue: number): number; asChar(): number; "
      "asCharArray(): number[]; getChar(key: string | number): number; "
      "getChar(name: string, defaultValue: number): number; setDouble(value: "
      "number, spelling?: string | null): void; } export declare "
      "const JsonValue: { new(value: JsonValue | AssetEnum | string | null | "
      "boolean | number): JsonValue; new(value: number, spelling: string | "
      "null): JsonValue; ofDouble(value: number, spelling?: string | null): "
      "JsonValue; }; export declare const JsonIterator: {new(value: "
      "JsonValue): JsonIterator}; " JSON_READER_TYPES
      "export interface ParticleEmitter { duration: number; durationTimer: "
      "number; getX(): number; getY(): number; setPosition(x: number, y: "
      "number): void; isComplete(): boolean; getPercentComplete(): number; "
      "getAllowCompletion(): boolean; allowCompletion(): void; flipY(): void; "
      "scaleSize(x: number, y?: number): void; scaleMotion(scale: number): "
      "void; matchSize(template: ParticleEmitter): void; matchXSize(template: "
      "ParticleEmitter): void; matchYSize(template: ParticleEmitter): void; "
      "matchMotion(template: ParticleEmitter): void; isAttached(): boolean; "
      "setAttached(value: boolean): void; isContinuous(): boolean; "
      "setContinuous(value: boolean): void; isAligned(): boolean; "
      "setAligned(value: boolean): void; isAdditive(): boolean; "
      "setAdditive(value: boolean): void; cleansUpBlendFunction(): boolean; "
      "setCleansUpBlendFunction(value: boolean): void; isBehind(): boolean; "
      "setBehind(value: boolean): void; isPremultipliedAlpha(): boolean; "
      "setPremultipliedAlpha(value: boolean): void; getMinParticleCount(): "
      "number; setMinParticleCount(value: number): void; "
      "getMaxParticleCount(): number; setMaxParticleCount(value: number): "
      "void; getName(): string | null; setName(value: string | null): void; "
      "getSpriteMode(): SpriteMode; setSpriteMode(value: AssetEnum): void; "
      "getImagePaths(): GdxArray<string>; setImagePaths(value: "
      "GdxArray<string>): void; getDelay(): RangedNumericValue; "
      "getDuration(): RangedNumericValue; getLife(): ScaledNumericValue; "
      "getLifeOffset(): ScaledNumericValue; getEmission(): "
      "ScaledNumericValue; getXScale(): ScaledNumericValue; getYScale(): "
      "ScaledNumericValue; getRotation(): ScaledNumericValue; getVelocity(): "
      "ScaledNumericValue; getAngle(): ScaledNumericValue; getWind(): "
      "ScaledNumericValue; getGravity(): ScaledNumericValue; "
      "getTransparency(): ScaledNumericValue; getTint(): GradientColorValue; "
      "getXOffsetValue(): RangedNumericValue; getYOffsetValue(): "
      "RangedNumericValue; getSpawnWidth(): ScaledNumericValue; "
      "getSpawnHeight(): ScaledNumericValue; getSpawnShape(): "
      "SpawnShapeValue; addParticle(): void; addParticles(count: number): void; "
      "update(delta: number): void; draw(batch: any, delta?: number): void; "
      "start(): void; reset(start?: boolean): void; getSprites(): GdxArray<Sprite>; "
      "setSprites(sprites: GdxArray<any>): void; preAllocateParticles(): void; "
      "setFlip(flipX: boolean, flipY: boolean): void; getBoundingBox(): any; "
      "getActiveCount(): number; newParticle(sprite: any): any; getParticles(): "
      "any[]; save(output: TextWriter): void; load(reader: LineReader): void; } "
      "export declare const ParticleEmitter: { new(source?: ParticleEmitter | "
      "LineReader): ParticleEmitter; }; export declare const Particle: { "
      "new(sprite: any): any; }; export interface LineReader { readLine(): any; } "
      "export interface TextWriter { write(text: string): unknown; } "
      "export interface ParticleEffect { start(): void; update(delta: number): "
      "void; draw(batch: any, delta?: number): void; allowCompletion(): void; "
      "isComplete(): boolean; reset(resetScaling?: boolean, start?: boolean): "
      "void; setDuration(duration: number): void; setPosition(x: number, y: "
      "number): void; setFlip(flipX: boolean, flipY: boolean): void; flipY(): "
      "void; getEmitters(): GdxArray<ParticleEmitter>; findEmitter(name: string | "
      "null): any; preAllocateParticles(): void; save(output: "
      "TextWriter): void; loadEmitterImages(source: any, prefix?: string | null): "
      "void; loadEmitters(effectFile: FileHandle): void; load(effectFile: "
      "FileHandle, images: any, atlasPrefix?: string | null): void; dispose(): void; "
      "getBoundingBox(): any; scaleEffect(size: number, "
      "motion?: number): void; scaleEffect(x: number, y: number, motion: number): "
      "void; setEmittersCleanUpBlendFunction(enabled: boolean): void; } export "
      "declare const ParticleEffect: { new(source?: ParticleEffect): "
      "ParticleEffect; }; export interface PooledEffect extends ParticleEffect { "
      "free(): void; } export declare const PooledEffect: object; export interface "
      "ParticleEffectPool { readonly max: number; peak: number; obtain(): "
      "PooledEffect; free(effect: PooledEffect): void; fill(count: number): void; "
      "freeAll(effects: GdxArray<PooledEffect>): void; clear(): void; getFree(): "
      "number; } export declare const ParticleEffectPool: { new(effect: "
      "ParticleEffect, initialCapacity: number, max: number): ParticleEffectPool; "
      "}; export interface "
      "ParticleValue { save(output: TextWriter): void; load(reader: LineReader): "
      "void; isActive(): boolean; isAlwaysActive(): boolean; "
      "setActive(value: boolean): void; setAlwaysActive(value: boolean): "
      "void; load(other: ParticleValue): void; } export declare const "
      "ParticleValue: { new(): ParticleValue; }; export interface "
      "NumericValue extends ParticleValue { getValue(): number; "
      "setValue(value: number): void; } export declare const NumericValue: { "
      "new(): NumericValue; }; export interface RangedNumericValue extends "
      "ParticleValue { set(other: RangedNumericValue): void; scale(factor: "
      "number): void; newLowValue(): number; setLow(min: number, max?: "
      "number): void; setLowMin(value: number): void; getLowMin(): number; "
      "setLowMax(value: number): void; getLowMax(): number; } export declare "
      "const RangedNumericValue: { new(): RangedNumericValue; }; export "
      "interface ScaledNumericValue extends RangedNumericValue { "
      "isRelative(): boolean; setRelative(value: boolean): void; "
      "getScale(percent: number): number; newHighValue(): number; "
      "setHigh(min: number, max?: number): void; setHighMin(value: number): "
      "void; getHighMin(): number; setHighMax(value: number): void; "
      "getHighMax(): number; getScaling(): number[]; setScaling(values: "
      "number[]): void; getTimeline(): number[]; setTimeline(values: "
      "number[]): void; } export declare const ScaledNumericValue: { new(): "
      "ScaledNumericValue; }; export interface IndependentScaledNumericValue "
      "extends ScaledNumericValue { isIndependent(): boolean; "
      "setIndependent(value: boolean): void; } export declare const "
      "IndependentScaledNumericValue: { new(): IndependentScaledNumericValue; "
      "}; export interface GradientColorValue extends ParticleValue { "
      "getColor(percent: number): number[]; getColors(): number[]; "
      "setColors(values: number[]): void; getTimeline(): number[]; "
      "setTimeline(values: number[]): void; } export declare const "
      "GradientColorValue: { new(): GradientColorValue; }; export interface "
      "SpawnShapeValue extends ParticleValue { isEdges(): boolean; "
      "setEdges(value: boolean): void; getShape(): SpawnShape; setShape(value: "
      "AssetEnum): void; getSide(): SpawnEllipseSide; setSide(value: AssetEnum): "
      "void; } export declare const SpawnShapeValue: { new(): "
      "SpawnShapeValue; }; "
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      ""
      "export interface Glyph { id: number; srcX: number; srcY: "
      "number; width: number; height: number; u: number; v: number; u2: "
      "number; v2: number; xoffset: number; yoffset: number; xadvance: "
      "number; kerning: (number[] | null)[] | null; fixedWidth: boolean; page: number; "
      "getKerning(ch: number): number; setKerning(ch: number, value: number): void; "
      "toString(): string; } "
      "export interface GlyphConstructor { new (): Glyph; } export interface "
      "ModelAnimation { id: string | null; nodeAnimations: GdxArray<any> | "
      "null; } export interface ModelAnimationConstructor { new (): "
      "ModelAnimation; } export interface ModelData { id: string | null; "
      "version: number[]; meshes: GdxArray<ModelMesh | null>; materials: "
      "GdxArray<any>; "
      "nodes: GdxArray<any>; animations: GdxArray<any>; addMesh(mesh: ModelMesh | "
      "null): void; } export interface "
      "ModelDataConstructor { new (): ModelData; } export interface "
      "ModelMaterial { id: string | null; type: any; ambient: Color | null; "
      "diffuse: Color | null; specular: Color | null; emissive: Color | null; "
      "reflection: Color | null; shininess: number; opacity: number; "
      "textures: GdxArray<ModelTexture> | null; } export interface "
      "ModelMaterialConstructor { new (): ModelMaterial; } export interface "
      "ModelMesh { id: string | null; attributes: any[] | null; vertices: "
      "any[] | null; parts: any[] | null; } export interface "
      "ModelMeshConstructor { new (): ModelMesh; } export interface "
      "ModelMeshPart { id: string | null; indices: any[] | null; "
      "primitiveType: number; } export interface ModelMeshPartConstructor { "
      "new (): ModelMeshPart; } export interface ModelNode { id: string | "
      "null; translation: any; rotation: any; scale: any; meshId: string | "
      "null; parts: any[] | null; children: any[] | null; } export interface "
      "ModelNodeConstructor { new (): ModelNode; } export interface "
      "ModelNodeAnimation { nodeId: string | null; translation: GdxArray<any> "
      "| null; rotation: GdxArray<any> | null; scaling: GdxArray<any> | null; "
      "} export interface ModelNodeAnimationConstructor { new (): "
      "ModelNodeAnimation; } export interface ModelNodeKeyframe<T = any> { keytime: "
      "number; value: any; } export interface ModelNodeKeyframeConstructor { "
      "new <T = any>(): ModelNodeKeyframe<T>; } export interface ModelNodePart { "
      "materialId: string | null; meshPartId: string | null; bones: any; "
      "uvMapping: any[] | null; } export interface ModelNodePartConstructor { "
      "new (): ModelNodePart; } export interface ModelTexture { id: string | "
      "null; fileName: string | null; uvTranslation: any; uvScaling: any; "
      "usage: number; } export interface ModelTextureConstructor { new (): "
      "ModelTexture; readonly USAGE_UNKNOWN: number; readonly USAGE_NONE: "
      "number; readonly USAGE_DIFFUSE: number; readonly USAGE_EMISSIVE: "
      "number; readonly USAGE_AMBIENT: number; readonly USAGE_SPECULAR: "
      "number; readonly USAGE_SHININESS: number; readonly USAGE_NORMAL: "
      "number; readonly USAGE_BUMP: number; readonly USAGE_TRANSPARENCY: "
      "number; readonly USAGE_REFLECTION: number; } export interface "
      "ServerSocketHints { backlog: number; performancePrefConnectionTime: "
      "number; performancePrefLatency: number; performancePrefBandwidth: "
      "number; reuseAddress: boolean; acceptTimeout: number; "
      "receiveBufferSize: number; } export interface "
      "ServerSocketHintsConstructor { new (): ServerSocketHints; } export "
      "interface SocketHints { connectTimeout: number; "
      "performancePrefConnectionTime: number; performancePrefLatency: number; "
      "performancePrefBandwidth: number; trafficClass: number; keepAlive: "
      "boolean; tcpNoDelay: boolean; sendBufferSize: number; "
      "receiveBufferSize: number; linger: boolean; lingerDuration: number; "
      "socketTimeout: number; } export interface SocketHintsConstructor { new "
      "(): SocketHints; } export interface ButtonStyle { up: any; down: any; "
      "over: any; focused: any; disabled: any; checked: any; checkedOver: "
      "any; checkedDown: any; checkedFocused: any; pressedOffsetX: number; "
      "pressedOffsetY: number; unpressedOffsetX: number; unpressedOffsetY: "
      "number; checkedOffsetX: number; checkedOffsetY: number; } export "
      "interface ButtonStyleConstructor { new (): ButtonStyle; new (arg0: "
      "any, arg1: any, arg2: any): ButtonStyle; new (arg0: ButtonStyle | "
      "null): ButtonStyle; } export interface CheckBoxStyle { checkboxOn: "
      "any; checkboxOff: any; checkboxOnOver: any; checkboxOver: any; "
      "checkboxOnDisabled: any; checkboxOffDisabled: any; font: any; "
      "fontColor: Color | null; downFontColor: Color | null; overFontColor: "
      "Color | null; focusedFontColor: Color | null; disabledFontColor: Color "
      "| null; checkedFontColor: Color | null; checkedDownFontColor: Color | "
      "null; checkedOverFontColor: Color | null; checkedFocusedFontColor: "
      "Color | null; up: any; down: any; over: any; focused: any; disabled: "
      "any; checked: any; checkedOver: any; checkedDown: any; checkedFocused: "
      "any; pressedOffsetX: number; pressedOffsetY: number; unpressedOffsetX: "
      "number; unpressedOffsetY: number; checkedOffsetX: number; "
      "checkedOffsetY: number; } export interface CheckBoxStyleConstructor { "
      "new (): CheckBoxStyle; new (arg0: any, arg1: any, arg2: any, arg3: "
      "Color | null): CheckBoxStyle; new (arg0: CheckBoxStyle | null): "
      "CheckBoxStyle; } export interface ImageButtonStyle { imageUp: any; "
      "imageDown: any; imageOver: any; imageDisabled: any; imageChecked: any; "
      "imageCheckedDown: any; imageCheckedOver: any; up: any; down: any; "
      "over: any; focused: any; disabled: any; checked: any; checkedOver: "
      "any; checkedDown: any; checkedFocused: any; pressedOffsetX: number; "
      "pressedOffsetY: number; unpressedOffsetX: number; unpressedOffsetY: "
      "number; checkedOffsetX: number; checkedOffsetY: number; } export "
      "interface ImageButtonStyleConstructor { new (arg0: ButtonStyle | "
      "null): ImageButtonStyle; new (arg0: ImageButtonStyle | null): "
      "ImageButtonStyle; new ( arg0: any, arg1: any, arg2: any, arg3: any, "
      "arg4: any, arg5: any ): ImageButtonStyle; new (): ImageButtonStyle; } "
      "export interface ImageTextButtonStyle { imageUp: any; imageDown: any; "
      "imageOver: any; imageDisabled: any; imageChecked: any; "
      "imageCheckedDown: any; imageCheckedOver: any; font: any; fontColor: "
      "Color | null; downFontColor: Color | null; overFontColor: Color | "
      "null; focusedFontColor: Color | null; disabledFontColor: Color | null; "
      "checkedFontColor: Color | null; checkedDownFontColor: Color | null; "
      "checkedOverFontColor: Color | null; checkedFocusedFontColor: Color | "
      "null; up: any; down: any; over: any; focused: any; disabled: any; "
      "checked: any; checkedOver: any; checkedDown: any; checkedFocused: any; "
      "pressedOffsetX: number; pressedOffsetY: number; unpressedOffsetX: "
      "number; unpressedOffsetY: number; checkedOffsetX: number; "
      "checkedOffsetY: number; } export interface "
      "ImageTextButtonStyleConstructor { new (arg0: TextButtonStyle | null): "
      "ImageTextButtonStyle; new (arg0: ImageTextButtonStyle | null): "
      "ImageTextButtonStyle; new (arg0: any, arg1: any, arg2: any, arg3: "
      "any): ImageTextButtonStyle; new (): ImageTextButtonStyle; } export "
      "interface LabelStyle { font: any; fontColor: Color | null; background: "
      "any; } export interface LabelStyleConstructor { new (): LabelStyle; "
      "new (arg0: any, arg1: Color | null): LabelStyle; new (arg0: LabelStyle "
      "| null): LabelStyle; } export interface ListStyle { font: any; "
      "fontColorSelected: Color | null; fontColorUnselected: Color | null; "
      "selection: any; down: any; over: any; background: any; } export "
      "interface ListStyleConstructor { new (): ListStyle; new (arg0: any, "
      "arg1: Color | null, arg2: Color | null, arg3: any): ListStyle; new "
      "(arg0: ListStyle | null): ListStyle; } export interface "
      "ProgressBarStyle { background: any; disabledBackground: any; knob: "
      "any; disabledKnob: any; knobBefore: any; disabledKnobBefore: any; "
      "knobAfter: any; disabledKnobAfter: any; } export interface "
      "ProgressBarStyleConstructor { new (): ProgressBarStyle; new (arg0: "
      "any, arg1: any): ProgressBarStyle; new (arg0: ProgressBarStyle | "
      "null): ProgressBarStyle; } export interface ScrollPaneStyle { "
      "background: any; corner: any; hScroll: any; hScrollKnob: any; vScroll: "
      "any; vScrollKnob: any; } export interface ScrollPaneStyleConstructor { "
      "new (): ScrollPaneStyle; new (arg0: any, arg1: any, arg2: any, arg3: "
      "any, arg4: any): ScrollPaneStyle; new (arg0: ScrollPaneStyle | null): "
      "ScrollPaneStyle; } export interface SelectBoxStyle { font: any; "
      "fontColor: Color | null; overFontColor: Color | null; "
      "disabledFontColor: Color | null; background: any; scrollStyle: "
      "ScrollPaneStyle | null; listStyle: ListStyle | null; backgroundOver: "
      "any; backgroundOpen: any; backgroundDisabled: any; } export interface "
      "SelectBoxStyleConstructor { new (): SelectBoxStyle; new ( arg0: any, "
      "arg1: Color | null, arg2: any, arg3: ScrollPaneStyle | null, arg4: "
      "ListStyle | null ): SelectBoxStyle; new (arg0: SelectBoxStyle | null): "
      "SelectBoxStyle; } export interface SliderStyle { backgroundOver: any; "
      "backgroundDown: any; knobOver: any; knobDown: any; knobBeforeOver: "
      "any; knobBeforeDown: any; knobAfterOver: any; knobAfterDown: any; "
      "background: any; disabledBackground: any; knob: any; disabledKnob: "
      "any; knobBefore: any; disabledKnobBefore: any; knobAfter: any; "
      "disabledKnobAfter: any; } export interface SliderStyleConstructor { "
      "new (): SliderStyle; new (arg0: any, arg1: any): SliderStyle; new "
      "(arg0: SliderStyle | null): SliderStyle; } export interface "
      "SplitPaneStyle { handle: any; } export interface "
      "SplitPaneStyleConstructor { new (): SplitPaneStyle; new (arg0: any): "
      "SplitPaneStyle; new (arg0: SplitPaneStyle | null): SplitPaneStyle; } "
      "export interface TextButtonStyle { font: any; fontColor: Color | null; "
      "downFontColor: Color | null; overFontColor: Color | null; "
      "focusedFontColor: Color | null; disabledFontColor: Color | null; "
      "checkedFontColor: Color | null; checkedDownFontColor: Color | null; "
      "checkedOverFontColor: Color | null; checkedFocusedFontColor: Color | "
      "null; up: any; down: any; over: any; focused: any; disabled: any; "
      "checked: any; checkedOver: any; checkedDown: any; checkedFocused: any; "
      "pressedOffsetX: number; pressedOffsetY: number; unpressedOffsetX: "
      "number; unpressedOffsetY: number; checkedOffsetX: number; "
      "checkedOffsetY: number; } export interface TextButtonStyleConstructor "
      "{ new (): TextButtonStyle; new (arg0: any, arg1: any, arg2: any, arg3: "
      "any): TextButtonStyle; new (arg0: TextButtonStyle | null): "
      "TextButtonStyle; } export interface TextFieldStyle { font: any; "
      "fontColor: Color | null; focusedFontColor: Color | null; "
      "disabledFontColor: Color | null; background: any; focusedBackground: "
      "any; disabledBackground: any; cursor: any; selection: any; "
      "messageFont: any; messageFontColor: Color | null; } export interface "
      "TextFieldStyleConstructor { new (): TextFieldStyle; new (arg0: any, "
      "arg1: Color | null, arg2: any, arg3: any, arg4: any): TextFieldStyle; "
      "new (arg0: TextFieldStyle | null): TextFieldStyle; } export interface "
      "TextTooltipStyle { label: LabelStyle | null; background: any; "
      "wrapWidth: number; } export interface TextTooltipStyleConstructor { "
      "new (): TextTooltipStyle; new (arg0: LabelStyle | null, arg1: any): "
      "TextTooltipStyle; new (arg0: TextTooltipStyle | null): "
      "TextTooltipStyle; } export interface TouchpadStyle { background: any; "
      "knob: any; } export interface TouchpadStyleConstructor { new (): "
      "TouchpadStyle; new (arg0: any, arg1: any): TouchpadStyle; new (arg0: "
      "TouchpadStyle | null): TouchpadStyle; } export interface TreeStyle { "
      "plus: any; minus: any; plusOver: any; minusOver: any; over: any; "
      "selection: any; background: any; } export interface "
      "TreeStyleConstructor { new (): TreeStyle; new (arg0: any, arg1: any, "
      "arg2: any): TreeStyle; new (arg0: TreeStyle | null): TreeStyle; } "
      "export interface WindowStyle { background: any; titleFont: any; "
      "titleFontColor: Color | null; stageBackground: any; } export interface "
      "WindowStyleConstructor { new (): WindowStyle; new (arg0: any, arg1: "
      "Color | null, arg2: any): WindowStyle; new (arg0: WindowStyle | null): "
      "WindowStyle; } export interface Drawable { "
      "draw(batch:unknown,x:number,y:number,w:number,h:number):void;getLeftWidth(): "
      "number; "
      "setLeftWidth(value: number): void; getRightWidth(): number; "
      "setRightWidth(value: number): void; getTopHeight(): number; "
      "setTopHeight(value: number): void; getBottomHeight(): number; "
      "setBottomHeight(value: number): void; getMinWidth(): number; "
      "setMinWidth(value: number): void; getMinHeight(): number; "
      "setMinHeight(value: number): void; setMinSize(width: number, height: number): "
      "void; "
      "setPadding(padding: number | Drawable): void; setPadding(top: number, left: "
      "number, "
      "bottom: number, right: number): void; } export interface BaseDrawable extends "
      "Drawable { getName(): string | null; "
      "setName(name: string | null): void; toString(): string; } export "
      "interface BaseDrawableConstructor { new (): BaseDrawable; new "
      "(drawable: Drawable): BaseDrawable; } "
      "export interface TransformDrawable extends Drawable "
      "{draw(batch:unknown,x:number,y:number,w:number,h:number):void;draw(batch:"
      "unknown,x:number,y:number,ox:number,oy:number,w:number,h:number,sx:number,sy:"
      "number,rotation:number):void;} "
      "export declare const Drawable:object; export declare const "
      "TransformDrawable:object; "
      "interface DrawableColor "
      "{r:number;g:number;b:number;a:number;toFloatBits():number;} interface "
      "PatchSource "
      "{getTotalWidth():number;getTotalHeight():number;getColor():Color;"
      "getPadLeft():"
      "number;} "
      "interface SpriteSource "
      "{getWidth():number;getHeight():number;getColor():Color;getRotation():"
      "number;"
      "getScaleX():number;getVertices():number[];} "
      "interface RegionSource "
      "{getRegionWidth():number;getRegionHeight():number;getTexture():unknown;} "
      "interface DrawableTexture "
      "{getWidth():number;getHeight():number;dispose():void;} "
      "interface DrawableBase extends TransformDrawable "
      "{getName():string|null;setName(name:string|null):void;toString():string;} "
      "export interface NinePatchDrawable extends DrawableBase "
      "{getPatch():NinePatch|null;setPatch(patch:PatchSource|null):void;tint(color:"
      "Color):NinePatchDrawable;} "
      "export interface SpriteDrawable extends DrawableBase "
      "{getSprite():Sprite|null;setSprite(sprite:SpriteSource):void;tint(color:"
      "Color):SpriteDrawable;} "
      "export interface TiledDrawable extends DrawableBase "
      "{getRegion():TextureRegion|null;setRegion(region:RegionSource|null):void;tint("
      "color:Color):TiledDrawable;getColor():Color;getScale():number;setScale(value:"
      "number):void;getAlign():number;setAlign(value:number):void;} export declare "
      "const "
      "TiledDrawable:{new(value?:RegionSource|TextureRegionDrawable|TiledDrawable):"
      "TiledDrawable;draw(batch:unknown,region:RegionSource,x:number,y:number,w:number,"
      "h:number,scale:number,align:number):void;}; "
      "export interface TextureRegionDrawable extends DrawableBase "
      "{getRegion():TextureRegion|null;setRegion(region:RegionSource|null):void;tint("
      "color:Color):SpriteDrawable;} "
      "export declare const "
      "NinePatchDrawable:{new():NinePatchDrawable;new(value:NinePatchDrawable|"
      "PatchSource|null):NinePatchDrawable;}; "
      "export declare const "
      "SpriteDrawable:{new():SpriteDrawable;new(value:SpriteDrawable|SpriteSource):"
      "SpriteDrawable;}; "
      "export declare const "
      "TextureRegionDrawable:{new():TextureRegionDrawable;new(value:"
      "TextureRegionDrawable|RegionSource|DrawableTexture|null):TextureRegionDrawable;}"
      "; "
      "export interface "
      "VertexAttribute { readonly usage: number; readonly numComponents: "
      "number; readonly type: number; readonly normalized: boolean; offset: "
      "number; alias: string | null; unit: number; copy(): VertexAttribute; "
      "equals(other: unknown): boolean; getKey(): number; getSizeInBytes(): "
      "number; hashCode(): number; } export interface "
      "VertexAttributeConstructor { new ( usage: number, components: number, "
      "alias: string | null, unit?: number ): VertexAttribute; new ( usage: "
      "number, components: number, type: number, normalized: boolean, alias: "
      "string | null, unit?: number ): VertexAttribute; Position(): "
      "VertexAttribute; TexCoords(unit: number): VertexAttribute; Normal(): "
      "VertexAttribute; ColorPacked(): VertexAttribute; ColorUnpacked(): "
      "VertexAttribute; Tangent(): VertexAttribute; Binormal(): "
      "VertexAttribute; BoneWeight(unit: number): VertexAttribute; } export "
      "declare const VertexAttribute: VertexAttributeConstructor; export "
      "declare const Glyph: GlyphConstructor; export declare const "
      "ModelAnimation: ModelAnimationConstructor; export declare const "
      "ModelData: ModelDataConstructor; export declare const ModelMaterial: "
      "ModelMaterialConstructor; export declare const ModelMesh: "
      "ModelMeshConstructor; export declare const ModelMeshPart: "
      "ModelMeshPartConstructor; export declare const ModelNode: "
      "ModelNodeConstructor; export declare const ModelNodeAnimation: "
      "ModelNodeAnimationConstructor; export declare const ModelNodeKeyframe: "
      "ModelNodeKeyframeConstructor; export declare const ModelNodePart: "
      "ModelNodePartConstructor; export declare const ModelTexture: "
      "ModelTextureConstructor; export declare const ServerSocketHints: "
      "ServerSocketHintsConstructor; export declare const SocketHints: "
      "SocketHintsConstructor; export declare const ButtonStyle: "
      "ButtonStyleConstructor; export declare const CheckBoxStyle: "
      "CheckBoxStyleConstructor; export declare const ImageButtonStyle: "
      "ImageButtonStyleConstructor; export declare const "
      "ImageTextButtonStyle: ImageTextButtonStyleConstructor; export declare "
      "const LabelStyle: LabelStyleConstructor; export declare const "
      "ListStyle: ListStyleConstructor; export declare const "
      "ProgressBarStyle: ProgressBarStyleConstructor; export declare const "
      "ScrollPaneStyle: ScrollPaneStyleConstructor; export declare const "
      "SelectBoxStyle: SelectBoxStyleConstructor; export declare const "
      "SliderStyle: SliderStyleConstructor; export declare const "
      "SplitPaneStyle: SplitPaneStyleConstructor; export declare const "
      "TextButtonStyle: TextButtonStyleConstructor; export declare const "
      "TextFieldStyle: TextFieldStyleConstructor; export declare const "
      "TextTooltipStyle: TextTooltipStyleConstructor; export declare const "
      "TouchpadStyle: TouchpadStyleConstructor; export declare const "
      "TreeStyle: TreeStyleConstructor; export declare const WindowStyle: "
      "WindowStyleConstructor; export declare const BaseDrawable: "
      "BaseDrawableConstructor; "
      "interface AssetEnum { name(): string; ordinal(): number; toString(): "
      "string; } interface AssetResources { size: number; } export interface "
      "TextureParameter { format: Format | null; genMipMaps: boolean; "
      "magFilter: TextureFilter | null; minFilter: TextureFilter | null; texture: "
      "Texture | null; textureData: TextureData | null; wrapU: TextureWrap | null; "
      "wrapV: TextureWrap "
      "| null; loadedCallback: OnLoaded | null; } export declare const "
      "TextureParameter: "
      "{ new(): TextureParameter; }; export interface CubemapParameter { "
      "cubemap: Cubemap | null; cubemapData: CubemapData | null; format: Format | "
      "null; "
      "magFilter: TextureFilter | null; minFilter: TextureFilter | null; wrapU: "
      "TextureWrap | null; wrapV: TextureWrap | null; loadedCallback: OnLoaded | null; "
      "} "
      "export declare const CubemapParameter: { new(): CubemapParameter; }; "
      "export interface BitmapFontParameter { atlasName: string | null; "
      "bitmapFontData: BitmapFontData | null; flip: boolean; genMipMaps: boolean; "
      "magFilter: "
      "TextureFilter | null; minFilter: TextureFilter | null; loadedCallback: OnLoaded "
      "| null; "
      "} "
      "export declare const BitmapFontParameter: { new(): BitmapFontParameter; "
      "}; export interface TextureAtlasParameter { flip: boolean; "
      "loadedCallback: OnLoaded | null; } export declare const "
      "TextureAtlasParameter: { "
      "new(flip?: boolean): TextureAtlasParameter; }; export interface "
      "ParticleEffectParameter { atlasFile: string | null; atlasPrefix: string | "
      "null; imagesDir: FileHandle | null; loadedCallback: OnLoaded | null; } "
      "export declare "
      "const "
      "ParticleEffectParameter: { new(): ParticleEffectParameter; }; export "
      "interface ShaderProgramParameter { fragmentFile: string | null; "
      "logOnCompileFailure: boolean; prependFragmentCode: string | null; "
      "prependVertexCode: string | null; vertexFile: string | null; "
      "loadedCallback: OnLoaded | null; } export declare const "
      "ShaderProgramParameter: { "
      "new(): ShaderProgramParameter; }; export interface ModelParameters { "
      "textureParameter: TextureParameter; loadedCallback: OnLoaded | null; } "
      "export "
      "declare const ModelParameters: { new(): ModelParameters; }; export "
      "interface ObjLoaderParameters { flipV: boolean; textureParameter: "
      "TextureParameter; loadedCallback: OnLoaded | null; } export declare const "
      "ObjLoaderParameters: { new(flipV?: boolean): ObjLoaderParameters; }; "
      "export interface SkinParameter { readonly resources: ObjectMap<string,any> | "
      "null; readonly textureAtlasPath: string | null; loadedCallback: OnLoaded | "
      "null; "
      "} export declare const SkinParameter: { new(): SkinParameter; "
      "new(resources: AssetResources): SkinParameter; new(textureAtlasPath: "
      "string | null,resources?: AssetResources | null): SkinParameter; }; "
      "export interface PolygonRegionParameters { readerBuffer: number; "
      "textureExtensions: string[]; texturePrefix: string | null; "
      "loadedCallback: OnLoaded | null; } export declare const "
      "PolygonRegionParameters: "
      "{ new(): PolygonRegionParameters; }; export interface Parameters { "
      "convertObjectToTileSpace: boolean; flipY: boolean; forceTextureFilters: "
      "boolean; generateMipMaps: boolean; projectFilePath: string | null; "
      "textureMagFilter: TextureFilter | null; textureMinFilter: TextureFilter | null; "
      "loadedCallback: OnLoaded | null; } export declare const Parameters: { "
      "new(): "
      "Parameters; }; export interface SaveParameters { format: ImageFormat | null; "
      "magFilter: TextureFilter | null; minFilter: TextureFilter | null; "
      "useIndexes: boolean; } export declare const SaveParameters: { new(): "
      "SaveParameters; }; export interface Page { format: Format | null; "
      "height: number; magFilter: TextureFilter | null; minFilter: TextureFilter | "
      "null; "
      "name: string | null; pma: boolean; texture: Texture | null; textureFile: "
      "FileHandle | null; uWrap: TextureWrap | null; useMipMaps: boolean; vWrap: "
      "TextureWrap | "
      "null; width: number; } export declare const Page: { new(): Page; }; "
      "export interface Region { degrees: number; flip: boolean; height: number; "
      "index: number; left: number; name: string | null; names: string[] | null; "
      "offsetX: number; offsetY: number; originalHeight: number; originalWidth: "
      "number; page: Page | null; rotate: boolean; top: number; values: "
      "number[][] | null; width: number; findValue(name: string): number[] | "
      "null; } export declare const Region: { new(): Region; }; export interface "
      "Bounds { height: number; width: number; x: number; y: number; set(x: "
      "number,y: number,width: number,height: number): void; } export declare "
      "const Bounds: { new(): Bounds; new(x: number, y: number, width: number, "
      "height: number): Bounds; }; export interface Resolution { readonly "
      "folder: string | null; readonly portraitHeight: number; readonly "
      "portraitWidth: number; } export declare const Resolution: { "
      "new(portraitWidth: number, portraitHeight: number, folder: string): "
      "Resolution; }; export interface BufferFormat { readonly a: number; "
      "readonly b: number; readonly coverageSampling: boolean; readonly depth: "
      "number; readonly g: number; readonly r: number; readonly samples: number; "
      "readonly stencil: number; toString(): string; } export declare const "
      "BufferFormat: { new(r: number, g: number, b: number, a: number, depth: "
      "number, stencil: number, samples: number, coverageSampling: boolean): "
      "BufferFormat; }; export interface PrettyPrintSettings { outputType: "
      "OutputType | null; singleLineColumns: number; wrapNumericArrays: boolean; "
      "} export declare const PrettyPrintSettings: { new(): PrettyPrintSettings; "
      "}; export interface Config { defaultCullFace: number; defaultDepthFunc: "
      "number; fragmentShader: string | null; ignoreUnimplemented: boolean; "
      "numBoneWeights: number; numBones: number; numDirectionalLights: number; "
      "numPointLights: number; numSpotLights: number; vertexShader: string | "
      "null; } export declare const Config: { new(): Config; new(vertexShader: "
      "string | null, fragmentShader: string | null): Config; };"
      "export declare const InputProcessor: {}; export declare const BaseLight: {};\n");
  zx_value particle_scratch =
      zxv_list(zxv_number(0), zxv_number(0), zxv_number(0), zxv_number(0));
  zx_value emitter = gdx_register(zxv_bind(emitter_new, particle_scratch),
                                  EMITTER_CLASS, GDX_DEFAULT_CTOR, 0);
  zxv_export("ParticleEmitter", emitter);
  zxv_export("Particle",
             gdx_register(zxv_bind(particle_new, zxv_null()), EMITTER_CLASS ".Particle",
                          GDX_STATIC | GDX_MEMBER,
                          "com.badlogic.gdx.graphics.g2d.Sprite"));
  zxv_export("ParticleEffect", gdx_register(zxv_bind(effect_new, emitter), EFFECT_CLASS,
                                            GDX_DEFAULT_CTOR, 0));
  zxv_export("ParticleEffectPool",
             gdx_register(zxv_bind(effect_pool_new, emitter), EFFECT_POOL, 0,
                          "com.badlogic.gdx.utils.Pool"));
  zxv_export("PooledEffect", gdx_register(zxv_object(), EFFECT_POOL ".PooledEffect",
                                          GDX_MEMBER, EFFECT_CLASS));
  zxv_export("ParticleValue", particle_class(particle_scratch, PV_BASE));
  zxv_export("NumericValue", particle_class(particle_scratch, PV_NUMERIC));
  zxv_export("RangedNumericValue", particle_class(particle_scratch, PV_RANGE));
  zxv_export("ScaledNumericValue", particle_class(particle_scratch, PV_SCALED));
  zxv_export("IndependentScaledNumericValue",
             particle_class(particle_scratch, PV_INDEPENDENT));
  zxv_export("GradientColorValue", particle_class(particle_scratch, PV_GRADIENT));
  zxv_export("SpawnShapeValue", particle_class(particle_scratch, PV_SHAPE));
  zx_value registry = material_registry();
  zxv_export(
      "Attribute",
      gdx_register(registry, "com.badlogic.gdx.graphics.g3d.Attribute", 0, NULL));
  zx_value shaderColor = material_class(registry, MA_COLOR);
  zxv_export("ColorAttribute",
             gdx_register(shaderColor,
                          "com.badlogic.gdx.graphics.g3d.attributes.ColorAttribute", 0,
                          "com.badlogic.gdx.graphics.g3d.Attribute"));
  zx_value shaderFloat = material_class(registry, MA_FLOAT);
  zxv_export("FloatAttribute",
             gdx_register(shaderFloat,
                          "com.badlogic.gdx.graphics.g3d.attributes.FloatAttribute", 0,
                          "com.badlogic.gdx.graphics.g3d.Attribute"));
  zxv_export("IntAttribute",
             gdx_register(material_class(registry, MA_INT),
                          "com.badlogic.gdx.graphics.g3d.attributes.IntAttribute", 0,
                          "com.badlogic.gdx.graphics.g3d.Attribute"));
  zx_value shaderBlending = material_class(registry, MA_BLEND);
  zxv_export("BlendingAttribute",
             gdx_register(shaderBlending,
                          "com.badlogic.gdx.graphics.g3d.attributes.BlendingAttribute",
                          GDX_DEFAULT_CTOR, "com.badlogic.gdx.graphics.g3d.Attribute"));
  zxv_export("DepthTestAttribute",
             gdx_register(material_class(registry, MA_DEPTH),
                          "com.badlogic.gdx.graphics.g3d.attributes.DepthTestAttribute",
                          GDX_DEFAULT_CTOR, "com.badlogic.gdx.graphics.g3d.Attribute"));
  zxv_export("TextureDescriptor",
             gdx_register(zxv_bind(descriptor_new, zxv_undefined()),
                          "com.badlogic.gdx.graphics.g3d.utils.TextureDescriptor",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("DirectionalLightsAttribute",
             gdx_register(
                 material_class(registry, MA_DIRECTIONAL),
                 "com.badlogic.gdx.graphics.g3d.attributes.DirectionalLightsAttribute",
                 GDX_DEFAULT_CTOR, "com.badlogic.gdx.graphics.g3d.Attribute"));
  zxv_export(
      "PointLightsAttribute",
      gdx_register(material_class(registry, MA_POINT),
                   "com.badlogic.gdx.graphics.g3d.attributes.PointLightsAttribute",
                   GDX_DEFAULT_CTOR, "com.badlogic.gdx.graphics.g3d.Attribute"));
  zxv_export(
      "SpotLightsAttribute",
      gdx_register(material_class(registry, MA_SPOT),
                   "com.badlogic.gdx.graphics.g3d.attributes.SpotLightsAttribute",
                   GDX_DEFAULT_CTOR, "com.badlogic.gdx.graphics.g3d.Attribute"));
  zx_value shaderTexture = material_class(registry, MA_TEXTURE);
  zxv_export("TextureAttribute",
             gdx_register(shaderTexture,
                          "com.badlogic.gdx.graphics.g3d.attributes.TextureAttribute",
                          0, "com.badlogic.gdx.graphics.g3d.Attribute"));
  zxv_export("CubemapAttribute",
             gdx_register(material_class(registry, MA_CUBEMAP),
                          "com.badlogic.gdx.graphics.g3d.attributes.CubemapAttribute",
                          0, "com.badlogic.gdx.graphics.g3d.Attribute"));
  zxv_export("Validator", gdx_register(zxv_object(), GDX_SHADERS "BaseShader.Validator",
                                       GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("Uniform",
             gdx_register(zxv_bind(uniform_new, zxv_null()),
                          GDX_SHADERS "BaseShader.Uniform", GDX_MEMBER | GDX_STATIC,
                          GDX_SHADERS "BaseShader.Validator"));
  zxv_export("Inputs",
             shader_inputs_class(zxv_list(shaderFloat, shaderBlending, shaderColor,
                                          shaderTexture, zxv_array())));
  zxv_export("Attributes", gdx_register(u_bind(attributes_new, registry, AS_BASE, 0),
                                        "com.badlogic.gdx.graphics.g3d.Attributes",
                                        GDX_DEFAULT_CTOR, NULL));
  zxv_export("Material",
             gdx_register(u_bind(attributes_new, registry, AS_MATERIAL, 0),
                          "com.badlogic.gdx.graphics.g3d.Material", GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.graphics.g3d.Attributes"));
  zxv_export("Environment",
             gdx_register(u_bind(attributes_new, registry, AS_ENVIRONMENT, 0),
                          "com.badlogic.gdx.graphics.g3d.Environment", GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.graphics.g3d.Attributes"));
  zxv_export("MeshPart", gdx_register(zxv_bind(mesh_part_new, zxv_null()),
                                      "com.badlogic.gdx.graphics.g3d.model.MeshPart",
                                      GDX_DEFAULT_CTOR, NULL));
  zxv_export("NodeAnimation",
             gdx_register(zxv_bind(node_animation_new, zxv_null()),
                          "com.badlogic.gdx.graphics.g3d.model.NodeAnimation",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("NodeKeyframe",
             gdx_register(zxv_bind(node_keyframe_new, zxv_null()),
                          "com.badlogic.gdx.graphics.g3d.model.NodeKeyframe", 0, NULL));
  zxv_export("Animation", gdx_register(zxv_bind(model_animation_new, zxv_null()),
                                       "com.badlogic.gdx.graphics.g3d.model.Animation",
                                       GDX_DEFAULT_CTOR, NULL));
  zxv_export("NodePart", gdx_register(zxv_bind(node_part_new, zxv_null()),
                                      "com.badlogic.gdx.graphics.g3d.model.NodePart",
                                      GDX_DEFAULT_CTOR, NULL));
  zxv_export("Renderable", gdx_register(zxv_bind(renderable_new, zxv_null()),
                                        "com.badlogic.gdx.graphics.g3d.Renderable",
                                        GDX_DEFAULT_CTOR, NULL));
  zxv_export("MeshPartBuilder",
             gdx_register(zxv_object(), BUILDER_PACKAGE "MeshPartBuilder", 0, NULL));
  zx_value mesh = mesh_data_class();
  zxv_export("Mesh", mesh);
  zxv_export("MeshBuilder", builder_class(mesh));
  zxv_export("VertexData", data_interface(GLUTILS_NAME "VertexData"));
  zxv_export("IndexData", data_interface(GLUTILS_NAME "IndexData"));
  zxv_export("InstanceData", data_interface(GLUTILS_NAME "InstanceData"));
  zxv_export("VertexArray",
             vertex_data_class(DATA_ARRAY, 0, GLUTILS_NAME "VertexArray"));
  zxv_export("VertexBufferObject",
             vertex_data_class(DATA_OBJECT, 0, GLUTILS_NAME "VertexBufferObject"));
  zxv_export("VertexBufferObjectSubData",
             vertex_data_class(DATA_SUB, 0, GLUTILS_NAME "VertexBufferObjectSubData"));
  zxv_export("VertexBufferObjectWithVAO",
             vertex_data_class(DATA_VAO, 0, GLUTILS_NAME "VertexBufferObjectWithVAO"));
  zxv_export("InstanceBufferObject",
             vertex_data_class(DATA_OBJECT, 1, GLUTILS_NAME "InstanceBufferObject"));
  zxv_export(
      "InstanceBufferObjectSubData",
      vertex_data_class(DATA_SUB, 1, GLUTILS_NAME "InstanceBufferObjectSubData"));
  zxv_export("IndexArray", index_data_class(DATA_ARRAY, GLUTILS_NAME "IndexArray"));
  zxv_export("IndexBufferObject",
             index_data_class(DATA_OBJECT, GLUTILS_NAME "IndexBufferObject"));
  zxv_export("IndexBufferObjectSubData",
             index_data_class(DATA_SUB, GLUTILS_NAME "IndexBufferObjectSubData"));
  zxv_export(
      "PatchShapeBuilder",
      gdx_register(
          shape_class(
              SHAPE_PATCH,
              "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.PatchShapeBuilder"),
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.PatchShapeBuilder",
          GDX_DEFAULT_CTOR,
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.BaseShapeBuilder"));
  zxv_export(
      "BoxShapeBuilder",
      gdx_register(
          shape_class(
              SHAPE_BOX,
              "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.BoxShapeBuilder"),
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.BoxShapeBuilder",
          GDX_DEFAULT_CTOR,
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.BaseShapeBuilder"));
  zxv_export(
      "SphereShapeBuilder",
      gdx_register(
          shape_class(
              SHAPE_SPHERE,
              "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.SphereShapeBuilder"),
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.SphereShapeBuilder",
          GDX_DEFAULT_CTOR,
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.BaseShapeBuilder"));
  zxv_export(
      "EllipseShapeBuilder",
      gdx_register(
          shape_class(
              SHAPE_ELLIPSE,
              "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.EllipseShapeBuilder"),
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.EllipseShapeBuilder",
          GDX_DEFAULT_CTOR,
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.BaseShapeBuilder"));
  zxv_export(
      "CylinderShapeBuilder",
      gdx_register(
          shape_class(
              SHAPE_CYLINDER,
              "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.CylinderShapeBuilder"),
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.CylinderShapeBuilder",
          GDX_DEFAULT_CTOR,
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.BaseShapeBuilder"));
  zxv_export(
      "ConeShapeBuilder",
      gdx_register(
          shape_class(
              SHAPE_CONE,
              "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.ConeShapeBuilder"),
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.ConeShapeBuilder",
          GDX_DEFAULT_CTOR,
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.BaseShapeBuilder"));
  zxv_export(
      "ArrowShapeBuilder",
      gdx_register(
          shape_class(
              SHAPE_ARROW,
              "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.ArrowShapeBuilder"),
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.ArrowShapeBuilder",
          GDX_DEFAULT_CTOR,
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.BaseShapeBuilder"));
  zxv_export(
      "CapsuleShapeBuilder",
      gdx_register(
          shape_class(
              SHAPE_CAPSULE,
              "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.CapsuleShapeBuilder"),
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.CapsuleShapeBuilder",
          GDX_DEFAULT_CTOR,
          "com.badlogic.gdx.graphics.g3d.utils.shapebuilders.BaseShapeBuilder"));
  zxv_export(
      "VertexInfo",
      gdx_register(zxv_bind(vertex_info_new, zxv_null()),
                   "com.badlogic.gdx.graphics.g3d.utils.MeshPartBuilder.VertexInfo",
                   GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, NULL));
  zxv_export("Node", gdx_register(model_node_class(),
                                  "com.badlogic.gdx.graphics.g3d.model.Node",
                                  GDX_DEFAULT_CTOR, NULL));
  zxv_export("Model", gdx_register(zxv_bind(model_new, zxv_null()),
                                   "com.badlogic.gdx.graphics.g3d.Model",
                                   GDX_DEFAULT_CTOR, NULL));
  zxv_export("ModelInstance",
             gdx_register(instance_class(),
                          "com.badlogic.gdx.graphics.g3d.ModelInstance", 0, NULL));
  zx_value json_value = zxv_bind(json_new, zxv_null());
  u_set(json_value, "ofDouble", zxv_bind(json_of_double, zxv_null()));
  zxv_export("JsonValue", gdx_register(json_value, JSON_VALUE_NAME, 0, NULL));
  zxv_export("JsonIterator", gdx_register(zxv_bind(json_iterator_new, zxv_null()),
                                          JSON_ITERATOR_NAME, GDX_MEMBER, NULL));
  zxv_export("BaseJsonReader", gdx_register(zxv_object(), JSON_BASE_NAME, 0, NULL));
  zxv_export("JsonReader", gdx_register(zxv_bind(json_reader_new, zxv_null()),
                                        JSON_READER_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("JsonToken", gdx_register(zxv_object(), JSON_TOKEN_NAME,
                                       GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("JsonSkimmer", gdx_register(zxv_bind(json_skimmer_new, zxv_null()),
                                         JSON_SKIMMER_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("JsonMatcher",
             gdx_register(zxv_bind(json_matcher_new, zxv_null()), JSON_MATCHER_NAME,
                          GDX_DEFAULT_CTOR, JSON_SKIMMER_NAME));
  zxv_export("Processor", gdx_register(zxv_object(), JSON_PROCESSOR_NAME,
                                       GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("Element", gdx_register(zxv_bind(xml_new, zxv_null()),
                                     "com.badlogic.gdx.utils.XmlReader.Element",
                                     GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("XmlReader", gdx_register(zxv_bind(xml_reader_new, zxv_null()),
                                       XML_READER_NAME, 0, NULL));
  zxv_export("XmlWriter", gdx_register(zxv_bind(xml_writer_new, zxv_null()),
                                       XML_WRITER_NAME, 0, NULL));
  zxv_export("UBJsonReader",
             gdx_register(zxv_bind(ub_reader_new, zxv_null()), UBJSON_NAME "Reader",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("UBJsonWriter", gdx_register(zxv_bind(ub_writer_new, zxv_null()),
                                          UBJSON_NAME "Writer", 0, NULL));
  zxv_export("PropertiesUtils", properties_class());
  zxv_export("InputStringValidator",
             gdx_register(zxv_object(), "com.badlogic.gdx.Input.InputStringValidator",
                          GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("NativeInputCloseCallback",
             gdx_register(zxv_object(),
                          "com.badlogic.gdx.input.NativeInputConfiguration."
                          "NativeInputCloseCallback",
                          GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "TextInputWrapper",
      gdx_register(zxv_object(), "com.badlogic.gdx.input.TextInputWrapper", 0, NULL));
  zxv_export("NativeInputConfiguration",
             gdx_register(zxv_bind(input_config_new, zxv_null()),
                          "com.badlogic.gdx.input.NativeInputConfiguration",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("HttpRequest",
             gdx_register(zxv_bind(http_request_new, zxv_null()),
                          "com.badlogic.gdx.Net.HttpRequest",
                          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, NULL));
  zx_value base64Coder =
      gdx_register(coder_type(), "com.badlogic.gdx.utils.Base64Coder", 0, NULL);
  zx_value formParameters = http_parameters_class();
  zxv_export("HttpParametersUtils", formParameters);
  zxv_export("HttpRequestBuilder",
             gdx_register(http_builder_type(formParameters, base64Coder),
                          "com.badlogic.gdx.net.HttpRequestBuilder", GDX_DEFAULT_CTOR,
                          NULL));
  zxv_export("InputProcessor",
             gdx_register(zxv_object(), "com.badlogic.gdx.InputProcessor", 0, NULL));
  zxv_export("BaseLight",
             gdx_register(zxv_object(),
                          "com.badlogic.gdx.graphics.g3d.environment.BaseLight", 0,
                          NULL));
  zxv_export("InputAdapter",
             gdx_register(zxv_bind(ip_new, zxv_number(IP_ADAPTER)),
                          "com.badlogic.gdx.InputAdapter", GDX_DEFAULT_CTOR, NULL));
  zxv_export("InputMultiplexer",
             gdx_register(zxv_bind(ip_new, zxv_number(IP_MULTIPLEXER)),
                          "com.badlogic.gdx.InputMultiplexer", GDX_DEFAULT_CTOR, NULL));
  zxv_export("InputEventQueue",
             gdx_register(zxv_bind(ip_new, zxv_number(IP_QUEUE)),
                          "com.badlogic.gdx.InputEventQueue", GDX_DEFAULT_CTOR, NULL));
  zxv_export("Disposable",
             gdx_register(zxv_object(), "com.badlogic.gdx.utils.Disposable", 0, NULL));
  zxv_export("Base64Coder", base64Coder);
  zxv_export("CharMap", gdx_register(zxv_bind(coder_map, zxv_null()),
                                     "com.badlogic.gdx.utils.Base64Coder.CharMap",
                                     GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("JsonWriter", gdx_register(zxv_bind(json_output_new, zxv_boolean(1)),
                                        "com.badlogic.gdx.utils.JsonWriter", 0, NULL));
  zxv_export("JsonString",
             gdx_register(zxv_bind(json_output_new, zxv_boolean(0)),
                          "com.badlogic.gdx.utils.JsonString", GDX_DEFAULT_CTOR, NULL));
  zxv_export("VertexAttributes",
             gdx_register(zxv_bind(vertex_layout_new, zxv_null()),
                          "com.badlogic.gdx.graphics.VertexAttributes", 0, NULL));
  zxv_export(
      "TextureParameter",
      gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_TEXTURE)),
                   "com.badlogic.gdx.assets.loaders.TextureLoader.TextureParameter",
                   GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
                   "com.badlogic.gdx.assets.AssetLoaderParameters"));
  zxv_export(
      "CubemapParameter",
      gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_CUBEMAP)),
                   "com.badlogic.gdx.assets.loaders.CubemapLoader.CubemapParameter",
                   GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
                   "com.badlogic.gdx.assets.AssetLoaderParameters"));
  zxv_export("BitmapFontParameter",
             gdx_register(
                 zxv_bind(asset_constructor, zxv_number(ASSET_FONT)),
                 "com.badlogic.gdx.assets.loaders.BitmapFontLoader.BitmapFontParameter",
                 GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
                 "com.badlogic.gdx.assets.AssetLoaderParameters"));
  zxv_export(
      "TextureAtlasParameter",
      gdx_register(
          zxv_bind(asset_constructor, zxv_number(ASSET_ATLAS)),
          "com.badlogic.gdx.assets.loaders.TextureAtlasLoader.TextureAtlasParameter",
          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
          "com.badlogic.gdx.assets.AssetLoaderParameters"));
  zxv_export("ParticleEffectParameter",
             gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_PARTICLE)),
                          "com.badlogic.gdx.assets.loaders.ParticleEffectLoader."
                          "ParticleEffectParameter",
                          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.assets.AssetLoaderParameters"));
  zxv_export(
      "ShaderProgramParameter",
      gdx_register(
          zxv_bind(asset_constructor, zxv_number(ASSET_SHADER)),
          "com.badlogic.gdx.assets.loaders.ShaderProgramLoader.ShaderProgramParameter",
          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
          "com.badlogic.gdx.assets.AssetLoaderParameters"));
  zxv_export("ModelParameters",
             gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_MODEL)),
                          "com.badlogic.gdx.assets.loaders.ModelLoader.ModelParameters",
                          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.assets.AssetLoaderParameters"));
  zxv_export(
      "ObjLoaderParameters",
      gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_OBJ)),
                   "com.badlogic.gdx.graphics.g3d.loader.ObjLoader.ObjLoaderParameters",
                   GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
                   "com.badlogic.gdx.assets.loaders.ModelLoader.ModelParameters"));
  zxv_export("SkinParameter",
             gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_SKIN)),
                          "com.badlogic.gdx.assets.loaders.SkinLoader.SkinParameter",
                          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.assets.AssetLoaderParameters"));
  zxv_export(
      "PolygonRegionParameters",
      gdx_register(
          zxv_bind(asset_constructor, zxv_number(ASSET_POLYGON)),
          "com.badlogic.gdx.graphics.g2d.PolygonRegionLoader.PolygonRegionParameters",
          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
          "com.badlogic.gdx.assets.AssetLoaderParameters"));
  zxv_export("Parameters",
             gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_TILED)),
                          "com.badlogic.gdx.maps.tiled.BaseTiledMapLoader.Parameters",
                          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.assets.AssetLoaderParameters"));
  zxv_export("SaveParameters",
             gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_SAVE)),
                          "com.badlogic.gdx.graphics.g2d.PixmapPackerIO.SaveParameters",
                          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, NULL));
  zxv_export("Page", gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_PAGE)),
                                  GDX_ATLAS_ENTRY "Page",
                                  GDX_DEFAULT_CTOR | GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("Region",
             gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_REGION)),
                          GDX_ATLAS_ENTRY "Region",
                          GDX_DEFAULT_CTOR | GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("Bounds",
             gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_BOUNDS)),
                          "com.badlogic.gdx.graphics.g2d.PixmapPacker.Bounds",
                          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, NULL));
  zxv_export(
      "Resolution",
      gdx_register(
          zxv_bind(asset_constructor, zxv_number(ASSET_RESOLUTION)),
          "com.badlogic.gdx.assets.loaders.resolvers.ResolutionFileResolver.Resolution",
          GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("BufferFormat",
             gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_BUFFER)),
                          "com.badlogic.gdx.Graphics.BufferFormat",
                          GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("PrettyPrintSettings",
             gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_PRETTY)),
                          JSON_SETTINGS_NAME,
                          GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("Config",
             gdx_register(zxv_bind(asset_constructor, zxv_number(ASSET_CONFIG)),
                          "com.badlogic.gdx.graphics.g3d.shaders.DefaultShader.Config",
                          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, NULL));
  zxv_export("VertexAttribute",
             gdx_register(vertex_class(), "com.badlogic.gdx.graphics.VertexAttribute",
                          0, NULL));

  zx_value ctor_Glyph = record_class(0);
  zxv_export("Glyph", ctor_Glyph);
  glyph_free_runs = zxv_array();
  zxv_export("Colors", glyph_colors_type());
  zxv_export("BitmapFont", gdx_register(zxv_bind(bitmap_new, zxv_boolean(0)),
                                        BITMAP_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("DistanceFieldFont", distance_class());
  zxv_export("BitmapFontCache", gdx_register(zxv_bind(font_cache_new, zxv_null()),
                                             FONT_CACHE_NAME, 0, NULL));
  zxv_export("GlyphLayout", glyph_poolable_class(zxv_bind(glyph_layout_new, zxv_null()),
                                                 GLYPH_LAYOUT_NAME, GDX_DEFAULT_CTOR));
  zxv_export("GlyphRun",
             glyph_poolable_class(zxv_bind(glyph_run_new, zxv_null()), GLYPH_RUN_NAME,
                                  GDX_DEFAULT_CTOR | GDX_STATIC | GDX_MEMBER));
  zxv_export("BitmapFontData",
             gdx_register(zxv_bind(font_from_file, zxv_null()), FONT_DATA_NAME,
                          GDX_DEFAULT_CTOR | GDX_STATIC | GDX_MEMBER, NULL));
  zx_value ctor_ModelAnimation = record_class(1);
  zxv_export("ModelAnimation", ctor_ModelAnimation);
  zx_value ctor_ModelData = record_class(2);
  zxv_export("ModelData", ctor_ModelData);
  zx_value ctor_ModelMaterial = record_class(3);
  zxv_export("ModelMaterial", ctor_ModelMaterial);
  zx_value ctor_ModelMesh = record_class(4);
  zxv_export("ModelMesh", ctor_ModelMesh);
  zx_value ctor_ModelMeshPart = record_class(5);
  zxv_export("ModelMeshPart", ctor_ModelMeshPart);
  zx_value ctor_ModelNode = record_class(6);
  zxv_export("ModelNode", ctor_ModelNode);
  zx_value ctor_ModelNodeAnimation = record_class(7);
  zxv_export("ModelNodeAnimation", ctor_ModelNodeAnimation);
  zx_value ctor_ModelNodeKeyframe = record_class(8);
  zxv_export("ModelNodeKeyframe", ctor_ModelNodeKeyframe);
  zx_value ctor_ModelNodePart = record_class(9);
  zxv_export("ModelNodePart", ctor_ModelNodePart);
  zx_value ctor_ModelTexture = record_class(10);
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
  zxv_export("ModelTexture", ctor_ModelTexture);
  zx_value ctor_ServerSocketHints = record_class(11);
  zxv_export("ServerSocketHints", ctor_ServerSocketHints);
  zx_value ctor_SocketHints = record_class(12);
  zxv_export("SocketHints", ctor_SocketHints);
  zx_value ctor_ButtonStyle = record_class(13);
  zxv_export("ButtonStyle", ctor_ButtonStyle);
  zx_value ctor_CheckBoxStyle = record_class(14);
  zxv_export("CheckBoxStyle", ctor_CheckBoxStyle);
  zx_value ctor_ImageButtonStyle = record_class(15);
  zxv_export("ImageButtonStyle", ctor_ImageButtonStyle);
  zx_value ctor_ImageTextButtonStyle = record_class(16);
  zxv_export("ImageTextButtonStyle", ctor_ImageTextButtonStyle);
  zx_value ctor_LabelStyle = record_class(17);
  zxv_export("LabelStyle", ctor_LabelStyle);
  zx_value ctor_ListStyle = record_class(18);
  zxv_export("ListStyle", ctor_ListStyle);
  zx_value ctor_ProgressBarStyle = record_class(19);
  zxv_export("ProgressBarStyle", ctor_ProgressBarStyle);
  zx_value ctor_ScrollPaneStyle = record_class(20);
  zxv_export("ScrollPaneStyle", ctor_ScrollPaneStyle);
  zx_value ctor_SelectBoxStyle = record_class(21);
  zxv_export("SelectBoxStyle", ctor_SelectBoxStyle);
  zx_value ctor_SliderStyle = record_class(22);
  zxv_export("SliderStyle", ctor_SliderStyle);
  zx_value ctor_SplitPaneStyle = record_class(23);
  zxv_export("SplitPaneStyle", ctor_SplitPaneStyle);
  zx_value ctor_TextButtonStyle = record_class(24);
  zxv_export("TextButtonStyle", ctor_TextButtonStyle);
  zx_value ctor_TextFieldStyle = record_class(25);
  zxv_export("TextFieldStyle", ctor_TextFieldStyle);
  zx_value ctor_TextTooltipStyle = record_class(26);
  zxv_export("TextTooltipStyle", ctor_TextTooltipStyle);
  zx_value ctor_TouchpadStyle = record_class(27);
  zxv_export("TouchpadStyle", ctor_TouchpadStyle);
  zx_value ctor_TreeStyle = record_class(28);
  zxv_export("TreeStyle", ctor_TreeStyle);
  zx_value ctor_WindowStyle = record_class(29);
  zxv_export("WindowStyle", ctor_WindowStyle);
  /* Methods with a body, for the classes of a Java program that leave them out. They
   * get the object before the arguments. */
  zx_value drawable = gdx_register(zxv_object(), DRAWABLE_PACKAGE "Drawable", 0, NULL);
  u_set(drawable, "$default$setMinSize",
        zxv_bind_receiver(drawable_min_size, zxv_null(),
                          zxv_string("$default$setMinSize"), zxv_number(0)));
  u_set(drawable, "$default$setPadding",
        zxv_bind_receiver(drawable_padding, zxv_null(),
                          zxv_string("$default$setPadding"), zxv_number(0)));
  zxv_export("Drawable", drawable);
  zxv_export("TransformDrawable",
             gdx_register(zxv_object(), DRAWABLE_PACKAGE "TransformDrawable", 0,
                          DRAWABLE_PACKAGE "Drawable"));
  zxv_export("BaseDrawable",
             gdx_register(zxv_bind(drawable_constructor, zxv_undefined()),
                          DRAWABLE_PACKAGE "BaseDrawable", GDX_DEFAULT_CTOR,
                          DRAWABLE_PACKAGE "Drawable"));
  zxv_export("NinePatchDrawable", drawable_class(DRAW_PATCH));
  zxv_export("SpriteDrawable", drawable_class(DRAW_SPRITE));
  zxv_export("TiledDrawable", tile_class());
  zxv_export("TextureRegionDrawable", drawable_class(DRAW_REGION));
  zxv_export("PerformanceCounters",
             gdx_register(zxv_bind(counters_new, zxv_null()), COUNTERS_NAME,
                          GDX_DEFAULT_CTOR, NULL));
}
