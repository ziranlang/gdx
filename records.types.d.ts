import type { Color } from "./color";
import type { GdxArray } from "./collections";

export interface Glyph {
  id: number;
  srcX: number;
  srcY: number;
  width: number;
  height: number;
  u: number;
  v: number;
  u2: number;
  v2: number;
  xoffset: number;
  yoffset: number;
  xadvance: number;
  kerning: any[] | null;
  fixedWidth: boolean;
  page: number;
}

export interface GlyphConstructor {
  new (): Glyph;
}

export interface ModelAnimation {
  id: string | null;
  nodeAnimations: GdxArray<any> | null;
}

export interface ModelAnimationConstructor {
  new (): ModelAnimation;
}

export interface ModelData {
  id: string | null;
  version: number[];
  meshes: GdxArray<any>;
  materials: GdxArray<any>;
  nodes: GdxArray<any>;
  animations: GdxArray<any>;
}

export interface ModelDataConstructor {
  new (): ModelData;
}

export interface ModelMaterial {
  id: string | null;
  type: any;
  ambient: Color | null;
  diffuse: Color | null;
  specular: Color | null;
  emissive: Color | null;
  reflection: Color | null;
  shininess: number;
  opacity: number;
  textures: GdxArray<any> | null;
}

export interface ModelMaterialConstructor {
  new (): ModelMaterial;
}

export interface ModelMesh {
  id: string | null;
  attributes: any[] | null;
  vertices: any[] | null;
  parts: any[] | null;
}

export interface ModelMeshConstructor {
  new (): ModelMesh;
}

export interface ModelMeshPart {
  id: string | null;
  indices: any[] | null;
  primitiveType: number;
}

export interface ModelMeshPartConstructor {
  new (): ModelMeshPart;
}

export interface ModelNode {
  id: string | null;
  translation: any;
  rotation: any;
  scale: any;
  meshId: string | null;
  parts: any[] | null;
  children: any[] | null;
}

export interface ModelNodeConstructor {
  new (): ModelNode;
}

export interface ModelNodeAnimation {
  nodeId: string | null;
  translation: GdxArray<any> | null;
  rotation: GdxArray<any> | null;
  scaling: GdxArray<any> | null;
}

export interface ModelNodeAnimationConstructor {
  new (): ModelNodeAnimation;
}

export interface ModelNodeKeyframe {
  keytime: number;
  value: any;
}

export interface ModelNodeKeyframeConstructor {
  new (): ModelNodeKeyframe;
}

export interface ModelNodePart {
  materialId: string | null;
  meshPartId: string | null;
  bones: any;
  uvMapping: any[] | null;
}

export interface ModelNodePartConstructor {
  new (): ModelNodePart;
}

export interface ModelTexture {
  id: string | null;
  fileName: string | null;
  uvTranslation: any;
  uvScaling: any;
  usage: number;
}

export interface ModelTextureConstructor {
  new (): ModelTexture;
  readonly USAGE_UNKNOWN: number;
  readonly USAGE_NONE: number;
  readonly USAGE_DIFFUSE: number;
  readonly USAGE_EMISSIVE: number;
  readonly USAGE_AMBIENT: number;
  readonly USAGE_SPECULAR: number;
  readonly USAGE_SHININESS: number;
  readonly USAGE_NORMAL: number;
  readonly USAGE_BUMP: number;
  readonly USAGE_TRANSPARENCY: number;
  readonly USAGE_REFLECTION: number;
}

export interface ServerSocketHints {
  backlog: number;
  performancePrefConnectionTime: number;
  performancePrefLatency: number;
  performancePrefBandwidth: number;
  reuseAddress: boolean;
  acceptTimeout: number;
  receiveBufferSize: number;
}

export interface ServerSocketHintsConstructor {
  new (): ServerSocketHints;
}

export interface SocketHints {
  connectTimeout: number;
  performancePrefConnectionTime: number;
  performancePrefLatency: number;
  performancePrefBandwidth: number;
  trafficClass: number;
  keepAlive: boolean;
  tcpNoDelay: boolean;
  sendBufferSize: number;
  receiveBufferSize: number;
  linger: boolean;
  lingerDuration: number;
  socketTimeout: number;
}

export interface SocketHintsConstructor {
  new (): SocketHints;
}

export interface ButtonStyle {
  up: any;
  down: any;
  over: any;
  focused: any;
  disabled: any;
  checked: any;
  checkedOver: any;
  checkedDown: any;
  checkedFocused: any;
  pressedOffsetX: number;
  pressedOffsetY: number;
  unpressedOffsetX: number;
  unpressedOffsetY: number;
  checkedOffsetX: number;
  checkedOffsetY: number;
}

export interface ButtonStyleConstructor {
  new (): ButtonStyle;
  new (arg0: any, arg1: any, arg2: any): ButtonStyle;
  new (arg0: ButtonStyle | null): ButtonStyle;
}

export interface CheckBoxStyle {
  checkboxOn: any;
  checkboxOff: any;
  checkboxOnOver: any;
  checkboxOver: any;
  checkboxOnDisabled: any;
  checkboxOffDisabled: any;
  font: any;
  fontColor: Color | null;
  downFontColor: Color | null;
  overFontColor: Color | null;
  focusedFontColor: Color | null;
  disabledFontColor: Color | null;
  checkedFontColor: Color | null;
  checkedDownFontColor: Color | null;
  checkedOverFontColor: Color | null;
  checkedFocusedFontColor: Color | null;
  up: any;
  down: any;
  over: any;
  focused: any;
  disabled: any;
  checked: any;
  checkedOver: any;
  checkedDown: any;
  checkedFocused: any;
  pressedOffsetX: number;
  pressedOffsetY: number;
  unpressedOffsetX: number;
  unpressedOffsetY: number;
  checkedOffsetX: number;
  checkedOffsetY: number;
}

export interface CheckBoxStyleConstructor {
  new (): CheckBoxStyle;
  new (arg0: any, arg1: any, arg2: any, arg3: Color | null): CheckBoxStyle;
  new (arg0: CheckBoxStyle | null): CheckBoxStyle;
}

export interface ImageButtonStyle {
  imageUp: any;
  imageDown: any;
  imageOver: any;
  imageDisabled: any;
  imageChecked: any;
  imageCheckedDown: any;
  imageCheckedOver: any;
  up: any;
  down: any;
  over: any;
  focused: any;
  disabled: any;
  checked: any;
  checkedOver: any;
  checkedDown: any;
  checkedFocused: any;
  pressedOffsetX: number;
  pressedOffsetY: number;
  unpressedOffsetX: number;
  unpressedOffsetY: number;
  checkedOffsetX: number;
  checkedOffsetY: number;
}

export interface ImageButtonStyleConstructor {
  new (arg0: ButtonStyle | null): ImageButtonStyle;
  new (arg0: ImageButtonStyle | null): ImageButtonStyle;
  new (
    arg0: any,
    arg1: any,
    arg2: any,
    arg3: any,
    arg4: any,
    arg5: any
  ): ImageButtonStyle;
  new (): ImageButtonStyle;
}

export interface ImageTextButtonStyle {
  imageUp: any;
  imageDown: any;
  imageOver: any;
  imageDisabled: any;
  imageChecked: any;
  imageCheckedDown: any;
  imageCheckedOver: any;
  font: any;
  fontColor: Color | null;
  downFontColor: Color | null;
  overFontColor: Color | null;
  focusedFontColor: Color | null;
  disabledFontColor: Color | null;
  checkedFontColor: Color | null;
  checkedDownFontColor: Color | null;
  checkedOverFontColor: Color | null;
  checkedFocusedFontColor: Color | null;
  up: any;
  down: any;
  over: any;
  focused: any;
  disabled: any;
  checked: any;
  checkedOver: any;
  checkedDown: any;
  checkedFocused: any;
  pressedOffsetX: number;
  pressedOffsetY: number;
  unpressedOffsetX: number;
  unpressedOffsetY: number;
  checkedOffsetX: number;
  checkedOffsetY: number;
}

export interface ImageTextButtonStyleConstructor {
  new (arg0: TextButtonStyle | null): ImageTextButtonStyle;
  new (arg0: ImageTextButtonStyle | null): ImageTextButtonStyle;
  new (arg0: any, arg1: any, arg2: any, arg3: any): ImageTextButtonStyle;
  new (): ImageTextButtonStyle;
}

export interface LabelStyle {
  font: any;
  fontColor: Color | null;
  background: any;
}

export interface LabelStyleConstructor {
  new (): LabelStyle;
  new (arg0: any, arg1: Color | null): LabelStyle;
  new (arg0: LabelStyle | null): LabelStyle;
}

export interface ListStyle {
  font: any;
  fontColorSelected: Color | null;
  fontColorUnselected: Color | null;
  selection: any;
  down: any;
  over: any;
  background: any;
}

export interface ListStyleConstructor {
  new (): ListStyle;
  new (arg0: any, arg1: Color | null, arg2: Color | null, arg3: any): ListStyle;
  new (arg0: ListStyle | null): ListStyle;
}

export interface ProgressBarStyle {
  background: any;
  disabledBackground: any;
  knob: any;
  disabledKnob: any;
  knobBefore: any;
  disabledKnobBefore: any;
  knobAfter: any;
  disabledKnobAfter: any;
}

export interface ProgressBarStyleConstructor {
  new (): ProgressBarStyle;
  new (arg0: any, arg1: any): ProgressBarStyle;
  new (arg0: ProgressBarStyle | null): ProgressBarStyle;
}

export interface ScrollPaneStyle {
  background: any;
  corner: any;
  hScroll: any;
  hScrollKnob: any;
  vScroll: any;
  vScrollKnob: any;
}

export interface ScrollPaneStyleConstructor {
  new (): ScrollPaneStyle;
  new (arg0: any, arg1: any, arg2: any, arg3: any, arg4: any): ScrollPaneStyle;
  new (arg0: ScrollPaneStyle | null): ScrollPaneStyle;
}

export interface SelectBoxStyle {
  font: any;
  fontColor: Color | null;
  overFontColor: Color | null;
  disabledFontColor: Color | null;
  background: any;
  scrollStyle: ScrollPaneStyle | null;
  listStyle: ListStyle | null;
  backgroundOver: any;
  backgroundOpen: any;
  backgroundDisabled: any;
}

export interface SelectBoxStyleConstructor {
  new (): SelectBoxStyle;
  new (
    arg0: any,
    arg1: Color | null,
    arg2: any,
    arg3: ScrollPaneStyle | null,
    arg4: ListStyle | null
  ): SelectBoxStyle;
  new (arg0: SelectBoxStyle | null): SelectBoxStyle;
}

export interface SliderStyle {
  backgroundOver: any;
  backgroundDown: any;
  knobOver: any;
  knobDown: any;
  knobBeforeOver: any;
  knobBeforeDown: any;
  knobAfterOver: any;
  knobAfterDown: any;
  background: any;
  disabledBackground: any;
  knob: any;
  disabledKnob: any;
  knobBefore: any;
  disabledKnobBefore: any;
  knobAfter: any;
  disabledKnobAfter: any;
}

export interface SliderStyleConstructor {
  new (): SliderStyle;
  new (arg0: any, arg1: any): SliderStyle;
  new (arg0: SliderStyle | null): SliderStyle;
}

export interface SplitPaneStyle {
  handle: any;
}

export interface SplitPaneStyleConstructor {
  new (): SplitPaneStyle;
  new (arg0: any): SplitPaneStyle;
  new (arg0: SplitPaneStyle | null): SplitPaneStyle;
}

export interface TextButtonStyle {
  font: any;
  fontColor: Color | null;
  downFontColor: Color | null;
  overFontColor: Color | null;
  focusedFontColor: Color | null;
  disabledFontColor: Color | null;
  checkedFontColor: Color | null;
  checkedDownFontColor: Color | null;
  checkedOverFontColor: Color | null;
  checkedFocusedFontColor: Color | null;
  up: any;
  down: any;
  over: any;
  focused: any;
  disabled: any;
  checked: any;
  checkedOver: any;
  checkedDown: any;
  checkedFocused: any;
  pressedOffsetX: number;
  pressedOffsetY: number;
  unpressedOffsetX: number;
  unpressedOffsetY: number;
  checkedOffsetX: number;
  checkedOffsetY: number;
}

export interface TextButtonStyleConstructor {
  new (): TextButtonStyle;
  new (arg0: any, arg1: any, arg2: any, arg3: any): TextButtonStyle;
  new (arg0: TextButtonStyle | null): TextButtonStyle;
}

export interface TextFieldStyle {
  font: any;
  fontColor: Color | null;
  focusedFontColor: Color | null;
  disabledFontColor: Color | null;
  background: any;
  focusedBackground: any;
  disabledBackground: any;
  cursor: any;
  selection: any;
  messageFont: any;
  messageFontColor: Color | null;
}

export interface TextFieldStyleConstructor {
  new (): TextFieldStyle;
  new (arg0: any, arg1: Color | null, arg2: any, arg3: any, arg4: any): TextFieldStyle;
  new (arg0: TextFieldStyle | null): TextFieldStyle;
}

export interface TextTooltipStyle {
  label: LabelStyle | null;
  background: any;
  wrapWidth: number;
}

export interface TextTooltipStyleConstructor {
  new (): TextTooltipStyle;
  new (arg0: LabelStyle | null, arg1: any): TextTooltipStyle;
  new (arg0: TextTooltipStyle | null): TextTooltipStyle;
}

export interface TouchpadStyle {
  background: any;
  knob: any;
}

export interface TouchpadStyleConstructor {
  new (): TouchpadStyle;
  new (arg0: any, arg1: any): TouchpadStyle;
  new (arg0: TouchpadStyle | null): TouchpadStyle;
}

export interface TreeStyle {
  plus: any;
  minus: any;
  plusOver: any;
  minusOver: any;
  over: any;
  selection: any;
  background: any;
}

export interface TreeStyleConstructor {
  new (): TreeStyle;
  new (arg0: any, arg1: any, arg2: any): TreeStyle;
  new (arg0: TreeStyle | null): TreeStyle;
}

export interface WindowStyle {
  background: any;
  titleFont: any;
  titleFontColor: Color | null;
  stageBackground: any;
}

export interface WindowStyleConstructor {
  new (): WindowStyle;
  new (arg0: any, arg1: Color | null, arg2: any): WindowStyle;
  new (arg0: WindowStyle | null): WindowStyle;
}

export interface BaseDrawable {
  getLeftWidth(): number;
  setLeftWidth(value: number): void;
  getRightWidth(): number;
  setRightWidth(value: number): void;
  getTopHeight(): number;
  setTopHeight(value: number): void;
  getBottomHeight(): number;
  setBottomHeight(value: number): void;
  getMinWidth(): number;
  setMinWidth(value: number): void;
  getMinHeight(): number;
  setMinHeight(value: number): void;
  getName(): string | null;
  setName(name: string | null): void;
  toString(): string;
}

export interface BaseDrawableConstructor {
  new (): BaseDrawable;
  new (drawable: BaseDrawable): BaseDrawable;
}

export interface VertexAttribute {
  readonly usage: number;
  readonly numComponents: number;
  readonly type: number;
  readonly normalized: boolean;
  offset: number;
  alias: string | null;
  unit: number;
  copy(): VertexAttribute;
  equals(other: unknown): boolean;
  getKey(): number;
  getSizeInBytes(): number;
  hashCode(): number;
}

export interface VertexAttributeConstructor {
  new (
    usage: number,
    components: number,
    alias: string | null,
    unit?: number
  ): VertexAttribute;
  new (
    usage: number,
    components: number,
    type: number,
    normalized: boolean,
    alias: string | null,
    unit?: number
  ): VertexAttribute;
  Position(): VertexAttribute;
  TexCoords(unit: number): VertexAttribute;
  Normal(): VertexAttribute;
  ColorPacked(): VertexAttribute;
  ColorUnpacked(): VertexAttribute;
  Tangent(): VertexAttribute;
  Binormal(): VertexAttribute;
  BoneWeight(unit: number): VertexAttribute;
}
