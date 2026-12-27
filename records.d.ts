// Generated from the ZX01 image descriptor table.
export interface BaseDrawableConstructor {
  new (): BaseDrawable;
  new (arg0: BaseDrawable): BaseDrawable;
}

export interface BaseDrawable {
  getLeftWidth: () => number;
  setLeftWidth: (arg0: number) => void;
  getRightWidth: () => number;
  setRightWidth: (arg0: number) => void;
  getTopHeight: () => number;
  setTopHeight: (arg0: number) => void;
  getBottomHeight: () => number;
  setBottomHeight: (arg0: number) => void;
  getMinWidth: () => number;
  setMinWidth: (arg0: number) => void;
  getMinHeight: () => number;
  setMinHeight: (arg0: number) => void;
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  toString: () => string;
}

export interface WindowStyleConstructor {
  new (): WindowStyle;
  new (arg0: any, arg1: Color | null, arg2: any): WindowStyle;
  new (arg0: WindowStyle | null): WindowStyle;
}

export interface WindowStyle {
  background: any;
  titleFont: any;
  titleFontColor: Color | null;
  stageBackground: any;
}

export interface Color {
  r: number;
  g: number;
  b: number;
  a: number;
  set: ((arg0: Color, arg1?: number) => Color) &
    ((arg0: number, arg1?: number, arg2?: number, arg3?: number) => Color);
  mul: (arg0: Color | number, arg1?: number, arg2?: number, arg3?: number) => Color;
  add: (arg0: Color | number, arg1?: number, arg2?: number, arg3?: number) => Color;
  sub: (arg0: Color | number, arg1?: number, arg2?: number, arg3?: number) => Color;
  clamp: () => Color;
  lerp: ((arg0: Color, arg1: number) => Color) &
    ((arg0: number, arg1: number, arg2: number, arg3: number, arg4: number) => Color);
  premultiplyAlpha: () => Color;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  toFloatBits: () => number;
  toIntBits: () => number;
  toString: () => string;
  cpy: () => Color;
}

export interface TreeStyleConstructor {
  new (): TreeStyle;
  new (arg0: any, arg1: any, arg2: any): TreeStyle;
  new (arg0: TreeStyle | null): TreeStyle;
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

export interface TouchpadStyleConstructor {
  new (): TouchpadStyle;
  new (arg0: any, arg1: any): TouchpadStyle;
  new (arg0: TouchpadStyle | null): TouchpadStyle;
}

export interface TouchpadStyle {
  background: any;
  knob: any;
}

export interface TextTooltipStyleConstructor {
  new (): TextTooltipStyle;
  new (arg0: LabelStyle | null, arg1: any): TextTooltipStyle;
  new (arg0: TextTooltipStyle | null): TextTooltipStyle;
}

export interface TextTooltipStyle {
  label: LabelStyle | null;
  background: any;
  wrapWidth: number;
}

export interface LabelStyle {
  font: any;
  fontColor: Color | null;
  background: any;
}

export interface TextFieldStyleConstructor {
  new (): TextFieldStyle;
  new (arg0: any, arg1: Color | null, arg2: any, arg3: any, arg4: any): TextFieldStyle;
  new (arg0: TextFieldStyle | null): TextFieldStyle;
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

export interface TextButtonStyleConstructor {
  new (): TextButtonStyle;
  new (arg0: any, arg1: any, arg2: any, arg3: any): TextButtonStyle;
  new (arg0: TextButtonStyle | null): TextButtonStyle;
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

export interface SplitPaneStyleConstructor {
  new (): SplitPaneStyle;
  new (arg0: any): SplitPaneStyle;
  new (arg0: SplitPaneStyle | null): SplitPaneStyle;
}

export interface SplitPaneStyle {
  handle: any;
}

export interface SliderStyleConstructor {
  new (): SliderStyle;
  new (arg0: any, arg1: any): SliderStyle;
  new (arg0: SliderStyle | null): SliderStyle;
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

export interface ScrollPaneStyle {
  background: any;
  corner: any;
  hScroll: any;
  hScrollKnob: any;
  vScroll: any;
  vScrollKnob: any;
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

export interface ScrollPaneStyleConstructor {
  new (): ScrollPaneStyle;
  new (arg0: any, arg1: any, arg2: any, arg3: any, arg4: any): ScrollPaneStyle;
  new (arg0: ScrollPaneStyle | null): ScrollPaneStyle;
}

export interface ProgressBarStyleConstructor {
  new (): ProgressBarStyle;
  new (arg0: any, arg1: any): ProgressBarStyle;
  new (arg0: ProgressBarStyle | null): ProgressBarStyle;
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

export interface ListStyleConstructor {
  new (): ListStyle;
  new (arg0: any, arg1: Color | null, arg2: Color | null, arg3: any): ListStyle;
  new (arg0: ListStyle | null): ListStyle;
}

export interface LabelStyleConstructor {
  new (): LabelStyle;
  new (arg0: any, arg1: Color | null): LabelStyle;
  new (arg0: LabelStyle | null): LabelStyle;
}

export interface ImageTextButtonStyleConstructor {
  new (arg0: TextButtonStyle | null): ImageTextButtonStyle;
  new (arg0: ImageTextButtonStyle | null): ImageTextButtonStyle;
  new (arg0: any, arg1: any, arg2: any, arg3: any): ImageTextButtonStyle;
  new (): ImageTextButtonStyle;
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

export interface CheckBoxStyleConstructor {
  new (): CheckBoxStyle;
  new (arg0: any, arg1: any, arg2: any, arg3: Color | null): CheckBoxStyle;
  new (arg0: CheckBoxStyle | null): CheckBoxStyle;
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

export interface ButtonStyleConstructor {
  new (): ButtonStyle;
  new (arg0: any, arg1: any, arg2: any): ButtonStyle;
  new (arg0: ButtonStyle | null): ButtonStyle;
}

export interface SocketHintsConstructor {
  new (): SocketHints;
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

export interface ServerSocketHintsConstructor {
  new (): ServerSocketHints;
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

export interface ModelTexture {
  id: string | null;
  fileName: string | null;
  uvTranslation: any;
  uvScaling: any;
  usage: number;
}

export interface ModelNodePartConstructor {
  new (): ModelNodePart;
}

export interface ModelNodePart {
  materialId: string | null;
  meshPartId: string | null;
  bones: any;
  uvMapping: any[] | null;
}

export interface ModelNodeKeyframeConstructor {
  new (): ModelNodeKeyframe;
}

export interface ModelNodeKeyframe {
  keytime: number;
  value: any;
}

export interface ModelNodeAnimationConstructor {
  new (): ModelNodeAnimation;
}

export interface ModelNodeAnimation {
  nodeId: string | null;
  translation: GdxArray<any> | null;
  rotation: GdxArray<any> | null;
  scaling: GdxArray<any> | null;
}

export type GdxArray<T = unknown> = {
  items: T[];
  size: number;
  ordered: boolean;
  add: (arg0: T, arg1?: T, arg2?: T, arg3?: T) => void;
  addAll: (arg0: GdxArray<T> | T[], arg1?: number, arg2?: number) => void;
  get: (arg0: number) => T;
  set: (arg0: number, arg1: T) => void;
  insert: (arg0: number, arg1: T) => void;
  insertRange: (arg0: number, arg1: number) => void;
  swap: (arg0: number, arg1: number) => void;
  contains: (arg0: T | null, arg1: boolean) => boolean;
  indexOf: (arg0: T | null, arg1: boolean) => number;
  lastIndexOf: (arg0: T | null, arg1: boolean) => number;
  removeValue: (arg0: T | null, arg1: boolean) => boolean;
  removeIndex: (arg0: number) => T;
  removeRange: (arg0: number, arg1: number) => void;
  removeAll: (arg0: GdxArray<T>, arg1: boolean) => boolean;
  pop: () => T;
  peek: () => T;
  first: () => T;
  isEmpty: () => boolean;
  notEmpty: () => boolean;
  clear: () => void;
  shrink: () => T[];
  ensureCapacity: (arg0: number) => T[];
  setSize: (arg0: number) => T[];
  reverse: () => void;
  truncate: (arg0: number) => void;
  toArray: () => T[];
  equals: (arg0: unknown) => boolean;
  equalsIdentity: (arg0: unknown) => boolean;
  hashCode: () => number;
  sort: (arg0?: unknown) => void;
  containsAll: (arg0: GdxArray<T>, arg1: boolean) => boolean;
  containsAny: (arg0: GdxArray<T>, arg1: boolean) => boolean;
  replaceFirst: (arg0: T | null, arg1: boolean, arg2: T) => boolean;
  replaceAll: (arg0: T | null, arg1: boolean, arg2: T) => number;
};

export interface ModelNodeConstructor {
  new (): ModelNode;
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

export interface ModelMeshPartConstructor {
  new (): ModelMeshPart;
}

export interface ModelMeshPart {
  id: string | null;
  indices: any[] | null;
  primitiveType: number;
}

export interface ModelMeshConstructor {
  new (): ModelMesh;
}

export interface ModelMesh {
  id: string | null;
  attributes: any[] | null;
  vertices: any[] | null;
  parts: any[] | null;
}

export interface ModelMaterialConstructor {
  new (): ModelMaterial;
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

export interface ModelDataConstructor {
  new (): ModelData;
}

export interface ModelData {
  id: string | null;
  version: number[];
  meshes: GdxArray<ModelMesh | null>;
  materials: GdxArray<any>;
  nodes: GdxArray<any>;
  animations: GdxArray<any>;
  addMesh: (arg0: ModelMesh | null) => void;
}

export interface ModelAnimationConstructor {
  new (): ModelAnimation;
}

export interface ModelAnimation {
  id: string | null;
  nodeAnimations: GdxArray<any> | null;
}

export interface GlyphConstructor {
  new (): Glyph;
}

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
  kerning: (number[] | null)[] | null;
  fixedWidth: boolean;
  page: number;
  getKerning: (arg0: number) => number;
  setKerning: (arg0: number, arg1: number) => void;
  toString: () => string;
}

export interface VertexAttributeConstructor {
  new (arg0: number, arg1: number, arg2: string | null, arg3?: number): VertexAttribute;
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: string | null,
    arg5?: number
  ): VertexAttribute;
  Position: () => VertexAttribute;
  TexCoords: (arg0: number) => VertexAttribute;
  Normal: () => VertexAttribute;
  ColorPacked: () => VertexAttribute;
  ColorUnpacked: () => VertexAttribute;
  Tangent: () => VertexAttribute;
  Binormal: () => VertexAttribute;
  BoneWeight: (arg0: number) => VertexAttribute;
}

export interface VertexAttribute {
  readonly usage: number;
  readonly numComponents: number;
  readonly type: number;
  readonly normalized: boolean;
  offset: number;
  alias: string | null;
  unit: number;
  copy: () => VertexAttribute;
  equals: (arg0: unknown) => boolean;
  getKey: () => number;
  getSizeInBytes: () => number;
  hashCode: () => number;
}

export declare const BaseDrawable: BaseDrawableConstructor;
export declare const WindowStyle: WindowStyleConstructor;
export declare const TreeStyle: TreeStyleConstructor;
export declare const TouchpadStyle: TouchpadStyleConstructor;
export declare const TextTooltipStyle: TextTooltipStyleConstructor;
export declare const TextFieldStyle: TextFieldStyleConstructor;
export declare const TextButtonStyle: TextButtonStyleConstructor;
export declare const SplitPaneStyle: SplitPaneStyleConstructor;
export declare const SliderStyle: SliderStyleConstructor;
export declare const SelectBoxStyle: SelectBoxStyleConstructor;
export declare const ScrollPaneStyle: ScrollPaneStyleConstructor;
export declare const ProgressBarStyle: ProgressBarStyleConstructor;
export declare const ListStyle: ListStyleConstructor;
export declare const LabelStyle: LabelStyleConstructor;
export declare const ImageTextButtonStyle: ImageTextButtonStyleConstructor;
export declare const ImageButtonStyle: ImageButtonStyleConstructor;
export declare const CheckBoxStyle: CheckBoxStyleConstructor;
export declare const ButtonStyle: ButtonStyleConstructor;
export declare const SocketHints: SocketHintsConstructor;
export declare const ServerSocketHints: ServerSocketHintsConstructor;
export declare const ModelTexture: ModelTextureConstructor;
export declare const ModelNodePart: ModelNodePartConstructor;
export declare const ModelNodeKeyframe: ModelNodeKeyframeConstructor;
export declare const ModelNodeAnimation: ModelNodeAnimationConstructor;
export declare const ModelNode: ModelNodeConstructor;
export declare const ModelMeshPart: ModelMeshPartConstructor;
export declare const ModelMesh: ModelMeshConstructor;
export declare const ModelMaterial: ModelMaterialConstructor;
export declare const ModelData: ModelDataConstructor;
export declare const ModelAnimation: ModelAnimationConstructor;
export declare const Glyph: GlyphConstructor;
export declare const VertexAttribute: VertexAttributeConstructor;
