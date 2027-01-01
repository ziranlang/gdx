// Generated from the ZX01 image descriptor table.
export interface PerformanceCounters {
  readonly counters: any;
  add: (arg0: string, arg1?: number) => any;
  tick: (arg0?: number) => void;
  toString: <T extends CounterText>(arg0: T) => T;
}

export interface CounterText {
  append: (arg0: string) => unknown;
  setLength: (arg0: number) => void;
}

export interface TextureRegionDrawable {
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
  setMinSize: (arg0: number, arg1: number) => void;
  setPadding: ((arg0: number | Drawable) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  draw: ((
    arg0: unknown,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void) &
    ((
      arg0: unknown,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void);
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  toString: () => string;
  getRegion: () => any | null;
  setRegion: (arg0: RegionSource | null) => void;
  tint: (arg0: any) => SpriteDrawable;
}

export interface RegionSource {
  getRegionWidth: () => number;
  getRegionHeight: () => number;
  getTexture: () => unknown;
}

export interface SpriteDrawable {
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
  setMinSize: (arg0: number, arg1: number) => void;
  setPadding: ((arg0: number | Drawable) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  draw: ((
    arg0: unknown,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void) &
    ((
      arg0: unknown,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void);
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  toString: () => string;
  getSprite: () => any | null;
  setSprite: (arg0: SpriteSource) => void;
  tint: (arg0: any) => SpriteDrawable;
}

export interface SpriteSource {
  getWidth: () => number;
  getHeight: () => number;
  getColor: () => any;
  getRotation: () => number;
  getScaleX: () => number;
  getVertices: () => number[];
}

export interface DrawableTexture {
  getWidth: () => number;
  getHeight: () => number;
  dispose: () => void;
}

export interface Drawable {
  draw: (arg0: unknown, arg1: number, arg2: number, arg3: number, arg4: number) => void;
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
  setMinSize: (arg0: number, arg1: number) => void;
  setPadding: ((arg0: number | Drawable) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
}

export interface TiledDrawable {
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
  setMinSize: (arg0: number, arg1: number) => void;
  setPadding: ((arg0: number | Drawable) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  draw: ((
    arg0: unknown,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void) &
    ((
      arg0: unknown,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void);
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  toString: () => string;
  getRegion: () => any | null;
  setRegion: (arg0: RegionSource | null) => void;
  tint: (arg0: any) => TiledDrawable;
  getColor: () => any;
  getScale: () => number;
  setScale: (arg0: number) => void;
  getAlign: () => number;
  setAlign: (arg0: number) => void;
}

export interface NinePatchDrawable {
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
  setMinSize: (arg0: number, arg1: number) => void;
  setPadding: ((arg0: number | Drawable) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  draw: ((
    arg0: unknown,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void) &
    ((
      arg0: unknown,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void);
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  toString: () => string;
  getPatch: () => any | null;
  setPatch: (arg0: PatchSource | null) => void;
  tint: (arg0: any) => NinePatchDrawable;
}

export interface PatchSource {
  getTotalWidth: () => number;
  getTotalHeight: () => number;
  getColor: () => any;
  getPadLeft: () => number;
}

export interface BaseDrawableConstructor {
  new (): BaseDrawable;
  new (arg0: Drawable): BaseDrawable;
}

export interface BaseDrawable {
  draw: (arg0: unknown, arg1: number, arg2: number, arg3: number, arg4: number) => void;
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
  setMinSize: (arg0: number, arg1: number) => void;
  setPadding: ((arg0: number | Drawable) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  toString: () => string;
}

export interface WindowStyleConstructor {
  new (): WindowStyle;
  new (arg0: any, arg1: any | null, arg2: any): WindowStyle;
  new (arg0: WindowStyle | null): WindowStyle;
}

export interface WindowStyle {
  background: any;
  titleFont: any;
  titleFontColor: any | null;
  stageBackground: any;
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
  fontColor: any | null;
  background: any;
}

export interface TextFieldStyleConstructor {
  new (): TextFieldStyle;
  new (arg0: any, arg1: any | null, arg2: any, arg3: any, arg4: any): TextFieldStyle;
  new (arg0: TextFieldStyle | null): TextFieldStyle;
}

export interface TextFieldStyle {
  font: any;
  fontColor: any | null;
  focusedFontColor: any | null;
  disabledFontColor: any | null;
  background: any;
  focusedBackground: any;
  disabledBackground: any;
  cursor: any;
  selection: any;
  messageFont: any;
  messageFontColor: any | null;
}

export interface TextButtonStyleConstructor {
  new (): TextButtonStyle;
  new (arg0: any, arg1: any, arg2: any, arg3: any): TextButtonStyle;
  new (arg0: TextButtonStyle | null): TextButtonStyle;
}

export interface TextButtonStyle {
  font: any;
  fontColor: any | null;
  downFontColor: any | null;
  overFontColor: any | null;
  focusedFontColor: any | null;
  disabledFontColor: any | null;
  checkedFontColor: any | null;
  checkedDownFontColor: any | null;
  checkedOverFontColor: any | null;
  checkedFocusedFontColor: any | null;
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
    arg1: any | null,
    arg2: any,
    arg3: ScrollPaneStyle | null,
    arg4: ListStyle | null
  ): SelectBoxStyle;
  new (arg0: SelectBoxStyle | null): SelectBoxStyle;
}

export interface SelectBoxStyle {
  font: any;
  fontColor: any | null;
  overFontColor: any | null;
  disabledFontColor: any | null;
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
  fontColorSelected: any | null;
  fontColorUnselected: any | null;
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
  new (arg0: any, arg1: any | null, arg2: any | null, arg3: any): ListStyle;
  new (arg0: ListStyle | null): ListStyle;
}

export interface LabelStyleConstructor {
  new (): LabelStyle;
  new (arg0: any, arg1: any | null): LabelStyle;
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
  fontColor: any | null;
  downFontColor: any | null;
  overFontColor: any | null;
  focusedFontColor: any | null;
  disabledFontColor: any | null;
  checkedFontColor: any | null;
  checkedDownFontColor: any | null;
  checkedOverFontColor: any | null;
  checkedFocusedFontColor: any | null;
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
  new (arg0: any, arg1: any, arg2: any, arg3: any | null): CheckBoxStyle;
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
  fontColor: any | null;
  downFontColor: any | null;
  overFontColor: any | null;
  focusedFontColor: any | null;
  disabledFontColor: any | null;
  checkedFontColor: any | null;
  checkedDownFontColor: any | null;
  checkedOverFontColor: any | null;
  checkedFocusedFontColor: any | null;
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
  new <T = any>(): ModelNodeKeyframe<T>;
}

export type ModelNodeKeyframe<T = any> = { keytime: number; value: any };

export interface ModelNodeAnimationConstructor {
  new (): ModelNodeAnimation;
}

export interface ModelNodeAnimation {
  nodeId: string | null;
  translation: any | null;
  rotation: any | null;
  scaling: any | null;
}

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
  ambient: any | null;
  diffuse: any | null;
  specular: any | null;
  emissive: any | null;
  reflection: any | null;
  shininess: number;
  opacity: number;
  textures: any | null;
}

export interface ModelDataConstructor {
  new (): ModelData;
}

export interface ModelData {
  id: string | null;
  version: number[];
  meshes: any;
  materials: any;
  nodes: any;
  animations: any;
  addMesh: (arg0: ModelMesh | null) => void;
}

export interface ModelAnimationConstructor {
  new (): ModelAnimation;
}

export interface ModelAnimation {
  id: string | null;
  nodeAnimations: any | null;
}

export interface BitmapFontData {
  name: string | null;
  imagePaths: string[] | null;
  fontFile: any;
  flipped: boolean;
  markupEnabled: boolean;
  padTop: number;
  padRight: number;
  padBottom: number;
  padLeft: number;
  lineHeight: number;
  capHeight: number;
  ascent: number;
  descent: number;
  down: number;
  blankLineScale: number;
  scaleX: number;
  scaleY: number;
  cursorX: number;
  spaceXadvance: number;
  xHeight: number;
  readonly glyphs: ((Glyph | null)[] | null)[];
  missingGlyph: Glyph | null;
  breakChars: number[] | null;
  xChars: number[];
  capChars: number[];
  setGlyphRegion: (arg0: Glyph, arg1: FontRegion) => void;
  getGlyph: (arg0: number) => Glyph | null;
  setGlyph: (arg0: number, arg1: Glyph | null) => void;
  getFirstGlyph: () => Glyph;
  hasGlyph: (arg0: number) => boolean;
  isWhitespace: (arg0: number) => boolean;
  isBreakChar: (arg0: number) => boolean;
  getWrapIndex: (arg0: any, arg1: number) => number;
  getGlyphs: (
    arg0: GlyphRun,
    arg1: string,
    arg2: number,
    arg3: number,
    arg4: Glyph | null
  ) => void;
  setScale: ((arg0: number) => void) & ((arg0: number, arg1: number) => void);
  scale: (arg0: number) => void;
  setLineHeight: (arg0: number) => void;
  getImagePath: (arg0: number) => string;
  getImagePaths: () => string[] | null;
  getFontFile: () => any;
  load: (arg0: any, arg1: boolean) => void;
  toString: () => string;
}

export interface FontRegion {
  getRegionWidth: () => number;
  getRegionHeight: () => number;
  getU: () => number;
  getV: () => number;
  getTexture: () => FontTexture;
}

export interface FontTexture {
  getWidth: () => number;
  getHeight: () => number;
  dispose: () => void;
}

export interface GlyphRun {
  glyphs: any;
  xAdvances: any;
  x: number;
  y: number;
  width: number;
  wrapState: any | null;
  reset: () => void;
  toString: () => string;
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

export interface GlyphLayout {
  readonly runs: any;
  readonly colors: any;
  glyphCount: number;
  width: number;
  height: number;
  reset: () => void;
  toString: () => string;
  setText: ((arg0: BitmapFont, arg1: string) => void) &
    ((
      arg0: BitmapFont,
      arg1: string,
      arg2: any,
      arg3: number,
      arg4: number,
      arg5: boolean
    ) => void) &
    ((
      arg0: BitmapFont,
      arg1: string,
      arg2: number,
      arg3: number,
      arg4: any,
      arg5: number,
      arg6: number,
      arg7: boolean,
      arg8: string | null
    ) => void) &
    ((
      arg0: BitmapFont,
      arg1: string,
      arg2: number,
      arg3: number,
      arg4: any,
      arg5: number,
      arg6: number,
      arg7: boolean,
      arg8: { ordinal: () => number },
      arg9: string | null
    ) => void);
}

export interface BitmapFont {
  getColor: () => any;
  setColor: ((arg0: any) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  usesIntegerPositions: () => boolean;
  setUseIntegerPositions: (arg0: boolean) => void;
  getData: () => BitmapFontData;
  getRegion: (arg0?: number) => any;
  getRegions: () => any;
  getCache: () => BitmapFontCache;
  newFontCache: () => BitmapFontCache;
  isFlipped: () => boolean;
  ownsTexture: () => boolean;
  setOwnsTexture: (arg0: boolean) => void;
  dispose: () => void;
  setFixedWidthGlyphs: (arg0: string) => void;
  toString: () => string;
  getScaleX: () => number;
  getScaleY: () => number;
  getLineHeight: () => number;
  getSpaceXadvance: () => number;
  getXHeight: () => number;
  getCapHeight: () => number;
  getAscent: () => number;
  getDescent: () => number;
  draw: ((arg0: FontBatch, arg1: string, arg2: number, arg3: number) => GlyphLayout) &
    ((
      arg0: FontBatch,
      arg1: string,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: boolean
    ) => GlyphLayout) &
    ((
      arg0: FontBatch,
      arg1: string,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: boolean,
      arg9?: string | null
    ) => GlyphLayout) &
    ((arg0: FontBatch, arg1: GlyphLayout, arg2: number, arg3: number) => void);
}

export interface FontBatch {
  draw: (arg0: any, arg1: number[], arg2: number, arg3: number) => void;
}

export interface BitmapFontCache {
  getColor: () => any;
  setColor: ((arg0: any) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  usesIntegerPositions: () => boolean;
  setUseIntegerPositions: (arg0: boolean) => void;
  getFont: () => BitmapFont;
  getLayouts: () => any;
  getPageCount: () => number;
  getVertices: (arg0?: number) => number[] | null;
  getVertexCount: (arg0: number) => number;
  getX: () => number;
  getY: () => number;
  setPosition: (arg0: number, arg1: number) => void;
  translate: (arg0: number, arg1: number) => void;
  setColors: ((arg0: any | number) => void) &
    ((arg0: any | number, arg1: number, arg2: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  setAlphas: (arg0: number) => void;
  tint: (arg0: any) => void;
  setText: ((arg0: string, arg1: number, arg2: number) => GlyphLayout) &
    ((
      arg0: string,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: boolean
    ) => GlyphLayout) &
    ((
      arg0: string,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: boolean,
      arg8?: string | null
    ) => GlyphLayout) &
    ((arg0: GlyphLayout, arg1: number, arg2: number) => void);
  addText: ((arg0: string, arg1: number, arg2: number) => GlyphLayout) &
    ((
      arg0: string,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: boolean
    ) => GlyphLayout) &
    ((
      arg0: string,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: boolean,
      arg8?: string | null
    ) => GlyphLayout) &
    ((arg0: GlyphLayout, arg1: number, arg2: number) => void);
  clear: () => void;
  draw: ((arg0: FontBatch, arg1?: number) => void) &
    ((arg0: FontBatch, arg1: number, arg2: number) => void);
}

export interface ReadonlyFontPages {
  size: number;
  get: (arg0: number) => FontRegion;
  first: () => FontRegion;
}

export interface DistanceFieldFont {
  getColor: () => any;
  setColor: ((arg0: any) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  usesIntegerPositions: () => boolean;
  setUseIntegerPositions: (arg0: boolean) => void;
  getData: () => BitmapFontData;
  getRegion: (arg0?: number) => any;
  getRegions: () => any;
  getCache: () => BitmapFontCache;
  newFontCache: () => BitmapFontCache;
  isFlipped: () => boolean;
  ownsTexture: () => boolean;
  setOwnsTexture: (arg0: boolean) => void;
  dispose: () => void;
  setFixedWidthGlyphs: (arg0: string) => void;
  toString: () => string;
  getScaleX: () => number;
  getScaleY: () => number;
  getLineHeight: () => number;
  getSpaceXadvance: () => number;
  getXHeight: () => number;
  getCapHeight: () => number;
  getAscent: () => number;
  getDescent: () => number;
  draw: ((arg0: FontBatch, arg1: string, arg2: number, arg3: number) => GlyphLayout) &
    ((
      arg0: FontBatch,
      arg1: string,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: boolean
    ) => GlyphLayout) &
    ((
      arg0: FontBatch,
      arg1: string,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: boolean,
      arg9?: string | null
    ) => GlyphLayout) &
    ((arg0: FontBatch, arg1: GlyphLayout, arg2: number, arg3: number) => void);
  getDistanceFieldSmoothing: () => number;
  setDistanceFieldSmoothing: (arg0: number) => void;
}

export interface GlyphConstructor {
  new (): Glyph;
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

export interface Config {
  defaultCullFace: number;
  defaultDepthFunc: number;
  fragmentShader: string | null;
  ignoreUnimplemented: boolean;
  numBoneWeights: number;
  numBones: number;
  numDirectionalLights: number;
  numPointLights: number;
  numSpotLights: number;
  vertexShader: string | null;
}

export interface PrettyPrintSettings {
  outputType: any | null;
  singleLineColumns: number;
  wrapNumericArrays: boolean;
}

export interface BufferFormat {
  readonly a: number;
  readonly b: number;
  readonly coverageSampling: boolean;
  readonly depth: number;
  readonly g: number;
  readonly r: number;
  readonly samples: number;
  readonly stencil: number;
  toString: () => string;
}

export interface Resolution {
  readonly folder: string | null;
  readonly portraitHeight: number;
  readonly portraitWidth: number;
}

export interface Bounds {
  height: number;
  width: number;
  x: number;
  y: number;
  set: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
}

export interface Region {
  degrees: number;
  flip: boolean;
  height: number;
  index: number;
  left: number;
  name: string | null;
  names: string[] | null;
  offsetX: number;
  offsetY: number;
  originalHeight: number;
  originalWidth: number;
  page: Page | null;
  rotate: boolean;
  top: number;
  values: number[][] | null;
  width: number;
  findValue: (arg0: string) => number[] | null;
}

export interface Page {
  format: any | null;
  height: number;
  magFilter: any | null;
  minFilter: any | null;
  name: string | null;
  pma: boolean;
  texture: any | null;
  textureFile: any | null;
  uWrap: any | null;
  useMipMaps: boolean;
  vWrap: any | null;
  width: number;
}

export interface SaveParameters {
  format: any | null;
  magFilter: any | null;
  minFilter: any | null;
  useIndexes: boolean;
}

export interface Parameters {
  convertObjectToTileSpace: boolean;
  flipY: boolean;
  forceTextureFilters: boolean;
  generateMipMaps: boolean;
  projectFilePath: string | null;
  textureMagFilter: any | null;
  textureMinFilter: any | null;
  loadedCallback: any | null;
}

export interface PolygonRegionParameters {
  readerBuffer: number;
  textureExtensions: string[];
  texturePrefix: string | null;
  loadedCallback: any | null;
}

export interface SkinParameter {
  readonly resources: any | null;
  readonly textureAtlasPath: string | null;
  loadedCallback: any | null;
}

export interface AssetResources {
  size: number;
}

export interface ObjLoaderParameters {
  flipV: boolean;
  textureParameter: TextureParameter;
  loadedCallback: any | null;
}

export interface TextureParameter {
  format: any | null;
  genMipMaps: boolean;
  magFilter: any | null;
  minFilter: any | null;
  texture: any | null;
  textureData: any | null;
  wrapU: any | null;
  wrapV: any | null;
  loadedCallback: any | null;
}

export interface ModelParameters {
  textureParameter: TextureParameter;
  loadedCallback: any | null;
}

export interface ShaderProgramParameter {
  fragmentFile: string | null;
  logOnCompileFailure: boolean;
  prependFragmentCode: string | null;
  prependVertexCode: string | null;
  vertexFile: string | null;
  loadedCallback: any | null;
}

export interface ParticleEffectParameter {
  atlasFile: string | null;
  atlasPrefix: string | null;
  imagesDir: any | null;
  loadedCallback: any | null;
}

export interface TextureAtlasParameter {
  flip: boolean;
  loadedCallback: any | null;
}

export interface BitmapFontParameter {
  atlasName: string | null;
  bitmapFontData: BitmapFontData | null;
  flip: boolean;
  genMipMaps: boolean;
  magFilter: any | null;
  minFilter: any | null;
  loadedCallback: any | null;
}

export interface CubemapParameter {
  cubemap: any | null;
  cubemapData: any | null;
  format: any | null;
  magFilter: any | null;
  minFilter: any | null;
  wrapU: any | null;
  wrapV: any | null;
  loadedCallback: any | null;
}

export interface VertexAttributes {
  readonly vertexSize: number;
  size: () => number;
  get: (arg0: number) => VertexAttribute;
  findByUsage: (arg0: number) => VertexAttribute | null;
  getOffset: (arg0: number, arg1?: number) => number;
  getMask: () => number;
  getMaskWithSizePacked: () => number;
  getBoneWeights: () => number;
  getTextureCoordinates: () => number;
  hashCode: () => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: VertexAttributes) => number;
  iterator: () => VertexLayoutIterator;
}

export interface VertexLayoutIterator {
  hasNext: () => boolean;
  next: () => VertexAttribute;
  remove: () => void;
}

export interface JsonString {
  object: (arg0?: string) => any;
  array: (arg0?: string) => any;
  name: (arg0: string) => any;
  set: (arg0: string, arg1: unknown) => any;
  value: (arg0: unknown) => any;
  valueFloat: (arg0: number) => any;
  valueDouble: (arg0: number) => any;
  valueLong: (arg0: number | bigint) => any;
  setLong: (arg0: string, arg1: number | bigint) => any;
  setFloat: (arg0: string, arg1: number) => any;
  setDouble: (arg0: string, arg1: number) => any;
  json: ((arg0: string) => any) & ((arg0: string, arg1: string) => any);
  pop: () => any;
  setQuoteLongValues: (arg0: boolean) => void;
  setOutputType: (arg0: {
    quoteName: (arg0: string) => string;
    quoteValue: (arg0: unknown) => string;
  }) => void;
  getBuffer: () => JsonBuffer;
  reset: () => void;
  toString: () => string;
  close: () => any;
}

export interface JsonBuffer {
  append: (arg0: unknown) => any;
  toString: () => string;
  length: () => number;
  setLength: (arg0: number) => void;
}

export interface JsonSink {
  write: (arg0: string | number | number[], arg1?: number, arg2?: number) => void;
  close: () => void;
  flush: () => void;
}

export interface JsonWriter {
  object: (arg0?: string) => any;
  array: (arg0?: string) => any;
  name: (arg0: string) => any;
  set: (arg0: string, arg1: unknown) => any;
  value: (arg0: unknown) => any;
  valueFloat: (arg0: number) => any;
  valueDouble: (arg0: number) => any;
  valueLong: (arg0: number | bigint) => any;
  setLong: (arg0: string, arg1: number | bigint) => any;
  setFloat: (arg0: string, arg1: number) => any;
  setDouble: (arg0: string, arg1: number) => any;
  json: ((arg0: string) => any) & ((arg0: string, arg1: string) => any);
  pop: () => any;
  setQuoteLongValues: (arg0: boolean) => void;
  setOutputType: (arg0: {
    quoteName: (arg0: string) => string;
    quoteValue: (arg0: unknown) => string;
  }) => void;
  getWriter: () => JsonSink;
  setWriter: (arg0: JsonSink) => void;
  write: (arg0: number[], arg1: number, arg2: number) => void;
  close: () => void;
  flush: () => void;
  append: (arg0: string | number | null, arg1?: number, arg2?: number) => any;
}

export interface CharMap {
  getEncodingMap: () => number[];
  getDecodingMap: () => number[];
}

export interface InputEventQueue {
  keyDown: (arg0: number, arg1: number) => boolean;
  keyUp: (arg0: number, arg1: number) => boolean;
  keyTyped: (arg0: number, arg1: number) => boolean;
  touchDown: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  touchUp: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => boolean;
  touchDragged: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  mouseMoved: (arg0: number, arg1: number, arg2: number) => boolean;
  scrolled: (arg0: number, arg1: number, arg2: number) => boolean;
  drain: (arg0: InputProcessor | null) => void;
  getCurrentEventTime: () => number;
}

export interface InputProcessor {
  keyDown: (arg0: number) => boolean;
  keyUp: (arg0: number) => boolean;
  keyTyped: (arg0: number) => boolean;
  touchDown: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchUp: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchCancelled: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchDragged: (arg0: number, arg1: number, arg2: number) => boolean;
  mouseMoved: (arg0: number, arg1: number) => boolean;
  scrolled: (arg0: number, arg1: number) => boolean;
}

export interface InputMultiplexer {
  keyDown: (arg0: number) => boolean;
  keyUp: (arg0: number) => boolean;
  keyTyped: (arg0: number) => boolean;
  touchDown: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchUp: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchCancelled: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchDragged: (arg0: number, arg1: number, arg2: number) => boolean;
  mouseMoved: (arg0: number, arg1: number) => boolean;
  scrolled: (arg0: number, arg1: number) => boolean;
  addProcessor: ((arg0: InputProcessor) => void) &
    ((arg0: number, arg1: InputProcessor) => void);
  removeProcessor: (arg0: InputProcessor | number) => void;
  size: () => number;
  clear: () => void;
  setProcessors: ((arg0: ProcessorList | InputProcessor[]) => void) &
    ((...arg0: InputProcessor[]) => void);
  getProcessors: () => any;
}

export interface ProcessorList {
  size: number;
  get: (arg0: number) => InputProcessor;
  first: () => InputProcessor;
  peek: () => InputProcessor;
  add: (arg0: InputProcessor) => void;
  clear: () => void;
}

export interface InputAdapter {
  keyDown: (arg0: number) => boolean;
  keyUp: (arg0: number) => boolean;
  keyTyped: (arg0: number) => boolean;
  touchDown: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchUp: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchCancelled: (arg0: number, arg1: number, arg2: number, arg3: number) => boolean;
  touchDragged: (arg0: number, arg1: number, arg2: number) => boolean;
  mouseMoved: (arg0: number, arg1: number) => boolean;
  scrolled: (arg0: number, arg1: number) => boolean;
}

export interface HttpRequestBuilder {
  newRequest: () => any;
  method: (arg0: string) => any;
  url: (arg0: string) => any;
  timeout: (arg0: number) => any;
  content: ((arg0: string) => any) & ((arg0: unknown, arg1: number) => any);
  header: (arg0: string, arg1: string) => any;
  followRedirects: (arg0: boolean) => any;
  includeCredentials: (arg0: boolean) => any;
  build: () => HttpRequest;
  formEncodedContent: (arg0: unknown) => any;
  jsonContent: (arg0: unknown) => any;
  basicAuthentication: (arg0: string | null, arg1: string | null) => any;
}

export interface HttpRequest {
  getMethod: () => string | null;
  setMethod: (arg0: string) => void;
  getUrl: () => string | null;
  setUrl: (arg0: string) => void;
  getHeaders: () => HttpHeaders;
  setHeader: (arg0: string, arg1: string) => void;
  getContent: () => string | null;
  setContent: ((arg0: string) => void) & ((arg0: unknown, arg1: number) => void);
  getContentStream: () => any;
  getContentLength: () => number;
  getTimeOut: () => number;
  setTimeOut: (arg0: number) => void;
  getFollowRedirects: () => boolean;
  setFollowRedirects: (arg0: boolean) => void;
  getIncludeCredentials: () => boolean;
  setIncludeCredentials: (arg0: boolean) => void;
  reset: () => void;
}

export interface HttpHeaders {
  get: (arg0: string) => string | null;
  put: (arg0: string, arg1: string) => string | null;
  containsKey: (arg0: string) => boolean;
  remove: (arg0: string) => string | null;
  size: () => number;
  clear: () => void;
}

export interface NativeInputConfiguration {
  getType: () => any | null;
  setType: (arg0: AssetEnum | null) => NativeInputConfiguration;
  isPreventCorrection: () => boolean;
  setPreventCorrection: (arg0: boolean) => NativeInputConfiguration;
  getTextInputWrapper: () => TextInputWrapper | null;
  setTextInputWrapper: (arg0: TextInputWrapper | null) => NativeInputConfiguration;
  isMultiLine: () => boolean;
  setMultiLine: (arg0: boolean) => NativeInputConfiguration;
  getMaxLength: () => number;
  setMaxLength: (arg0: number) => NativeInputConfiguration;
  getValidator: () => InputStringValidator | null;
  setValidator: (arg0: InputStringValidator | null) => NativeInputConfiguration;
  getPlaceholder: () => string | null;
  setPlaceholder: (arg0: string | null) => NativeInputConfiguration;
  isMaskInput: () => boolean;
  setMaskInput: (arg0: boolean) => NativeInputConfiguration;
  isShowUnmaskButton: () => boolean;
  setShowUnmaskButton: (arg0: boolean) => NativeInputConfiguration;
  getAutoComplete: () => string[] | null;
  setAutoComplete: (arg0: string[] | null) => NativeInputConfiguration;
  getCloseCallback: () => NativeInputCloseCallback | null;
  setCloseCallback: (arg0: NativeInputCloseCallback | null) => NativeInputConfiguration;
  validate: () => void;
}

export interface TextInputWrapper {
  getText: () => string;
  getSelectionStart: () => number;
  getSelectionEnd: () => number;
  writeResults: (arg0: string, arg1: number, arg2: number) => void;
}

export interface InputStringValidator {
  validate: (arg0: string) => boolean;
}

export interface NativeInputCloseCallback {
  onClose: (arg0: boolean) => boolean;
}

export interface AssetEnum {
  name: () => string;
  ordinal: () => number;
  toString: () => string;
}

export interface UBJsonWriter {
  object: (arg0?: string) => UBJsonWriter;
  array: (arg0?: string) => UBJsonWriter;
  name: (arg0: string) => UBJsonWriter;
  valueByte: (arg0: number | number[]) => UBJsonWriter;
  setByte: (arg0: string, arg1: number | number[]) => UBJsonWriter;
  valueShort: (arg0: number | number[]) => UBJsonWriter;
  setShort: (arg0: string, arg1: number | number[]) => UBJsonWriter;
  valueChar: (arg0: number | number[]) => UBJsonWriter;
  setChar: (arg0: string, arg1: number | number[]) => UBJsonWriter;
  valueLong: (arg0: number | number[]) => UBJsonWriter;
  setLong: (arg0: string, arg1: number | number[]) => UBJsonWriter;
  valueFloat: (arg0: number | number[]) => UBJsonWriter;
  setFloat: (arg0: string, arg1: number | number[]) => UBJsonWriter;
  valueDouble: (arg0: number | number[]) => UBJsonWriter;
  setDouble: (arg0: string, arg1: number | number[]) => UBJsonWriter;
  value: (arg0?: unknown) => UBJsonWriter;
  set: (arg0: string, arg1?: unknown) => UBJsonWriter;
  pop: () => UBJsonWriter;
  flush: () => void;
  close: () => void;
}

export interface UBJsonReader {
  oldFormat: boolean;
  parse: (arg0: unknown) => JsonValue;
}

export interface JsonValue {
  name: string | null;
  parent: JsonValue | null;
  child: JsonValue | null;
  last: JsonValue | null;
  prev: JsonValue | null;
  next: JsonValue | null;
  size: number;
  get: (arg0: string | number) => JsonValue | null;
  getIgnoreCase: (arg0: string) => JsonValue | null;
  require: (arg0: string | number) => JsonValue;
  has: (arg0: string) => boolean;
  getChild: (arg0: string) => JsonValue | null;
  hasChild: (arg0: string) => boolean;
  iterator: (arg0?: string) => JsonIterator;
  remove: (() => void) & ((arg0: string | number) => JsonValue | null);
  replace: (arg0: JsonValue) => void;
  setChild: ((arg0: JsonValue) => void) & ((arg0: string, arg1: JsonValue) => void);
  addChild: ((arg0: JsonValue) => void) & ((arg0: string, arg1: JsonValue) => void);
  addChildFirst: (arg0: JsonValue) => void;
  setName: (arg0: string | null) => void;
  setNext: (arg0: JsonValue | null) => void;
  setPrev: (arg0: JsonValue | null) => void;
  set: ((arg0: string | null | boolean | JsonValue) => void) &
    ((arg0: number, arg1: string | null) => void);
  setNull: () => void;
  type: () => any;
  setType: (arg0: any | null) => void;
  nameEquals: (arg0: string | null) => boolean;
  equalsString: (arg0: string | null) => boolean;
  isEmpty: () => boolean;
  prettyPrint: ((arg0: AssetEnum, arg1: number) => string) &
    ((arg0: AssetEnum, arg1: JsonSink) => void) &
    ((arg0: PrettyPrintSettings) => string);
  toString: () => string | null;
  notEmpty: () => boolean;
  trace: () => string;
  toJson: ((arg0: AssetEnum) => string | null) &
    ((arg0: AssetEnum, arg1: JsonSink) => void);
  isObject: () => boolean;
  isArray: () => boolean;
  isString: () => boolean;
  isDouble: () => boolean;
  isLong: () => boolean;
  isBoolean: () => boolean;
  isNull: () => boolean;
  isNumber: () => boolean;
  isValue: () => boolean;
  asString: () => string | null;
  asStringArray: () => (string | null)[];
  getString: ((arg0: string | number) => string | null) &
    ((arg0: string, arg1: string | null) => string | null);
  asFloat: () => number;
  asFloatArray: () => number[];
  getFloat: ((arg0: string | number) => number) &
    ((arg0: string, arg1: number) => number);
  asDouble: () => number;
  asDoubleArray: () => number[];
  getDouble: ((arg0: string | number) => number) &
    ((arg0: string, arg1: number) => number);
  asLong: () => number;
  asLongArray: () => number[];
  getLong: ((arg0: string | number) => number) &
    ((arg0: string, arg1: number) => number);
  asInt: () => number;
  asIntArray: () => number[];
  getInt: ((arg0: string | number) => number) &
    ((arg0: string, arg1: number) => number);
  asBoolean: () => boolean;
  asBooleanArray: () => boolean[];
  getBoolean: ((arg0: string | number) => boolean) &
    ((arg0: string, arg1: boolean) => boolean);
  asByte: () => number;
  asByteArray: () => number[];
  getByte: ((arg0: string | number) => number) &
    ((arg0: string, arg1: number) => number);
  asShort: () => number;
  asShortArray: () => number[];
  getShort: ((arg0: string | number) => number) &
    ((arg0: string, arg1: number) => number);
  asChar: () => number;
  asCharArray: () => number[];
  getChar: ((arg0: string | number) => number) &
    ((arg0: string, arg1: number) => number);
  setDouble: (arg0: number, arg1?: string | null) => void;
}

export interface JsonIterator {
  hasNext: () => boolean;
  next: () => JsonValue;
  remove: () => void;
  iterator: () => JsonIterator;
}

export interface XmlTarget {
  write: (arg0: any, arg1?: number, arg2?: number) => unknown;
  flush: () => void;
  close: () => void;
}

export interface XmlWriter {
  write: (arg0: any, arg1?: number, arg2?: number) => unknown;
  flush: () => void;
  close: () => void;
  indent: number;
  element: (arg0: string, arg1?: unknown) => XmlWriter;
  attribute: (arg0: string, arg1: unknown) => XmlWriter;
  text: (arg0: unknown) => XmlWriter;
  pop: () => XmlWriter;
  append: (arg0: string | number | null, arg1?: number, arg2?: number) => any;
}

export interface XmlReader {
  parse: ((arg0: number[], arg1: number, arg2: number) => Element) &
    ((arg0: string | Uint8Array | JsonInput) => Element);
  open?: (arg0: string) => void;
  attribute?: (arg0: string, arg1: string) => void;
  entity?: (arg0: string) => string | null;
  text?: (arg0: string) => void;
  close?: () => void;
}

export interface Element {
  getName: () => string;
  getParent: () => Element | null;
  getChildren: () => any | null;
  getChild: (arg0: number) => Element;
  getChildCount: () => number;
  addChild: (arg0: Element) => void;
  removeChild: (arg0: number | Element) => void;
  replaceChild: (arg0: Element, arg1: Element) => void;
  remove: () => void;
  getChildByName: (arg0: string) => Element | null;
  getChildByNameRecursive: (arg0: string) => Element | null;
  hasChild: (arg0: string) => boolean;
  hasChildRecursive: (arg0: string) => boolean;
  getChildrenByName: (arg0: string) => any;
  getChildrenByNameRecursively: (arg0: string) => any;
  getText: () => string | null;
  setText: (arg0: string | null) => void;
  getAttributes: () => any | null;
  hasAttribute: (arg0: string) => boolean;
  setAttribute: (arg0: string, arg1: string) => void;
  getAttribute: ((arg0: string, arg1?: string) => string) &
    ((arg0: string, arg1: string | null) => string | null);
  get: ((arg0: string, arg1?: string) => string) &
    ((arg0: string, arg1: string | null) => string | null);
  getBoolean: (arg0: string, arg1?: boolean) => boolean;
  getBooleanAttribute: (arg0: string, arg1?: boolean) => boolean;
  getFloat: (arg0: string, arg1?: number) => number;
  getFloatAttribute: (arg0: string, arg1?: number) => number;
  getInt: (arg0: string, arg1?: number) => number;
  getIntAttribute: (arg0: string, arg1?: number) => number;
  toString: (arg0?: string) => string;
}

export type JsonInput = JsonStream | { reader: (arg0?: string) => JsonStream };

export interface JsonStream {
  read: (arg0: number[], arg1: number, arg2: number) => number;
  close?: () => void;
}

export interface JsonProcessor {
  process: (arg0: JsonValue) => void;
}

export interface JsonMatcher {
  parse: ((arg0: number[], arg1: number, arg2: number) => void) &
    ((arg0: string | Uint8Array | JsonInput) => void);
  stop: () => void;
  isStopped: () => boolean;
  push?: (arg0: JsonToken | null, arg1: boolean) => void;
  pop?: () => void;
  value?: (arg0: JsonToken | null, arg1: JsonToken) => void;
  addPattern: (arg0: string, arg1?: JsonHandler) => number;
  setProcessor: (arg0: JsonHandler) => void;
  parseValue: ((arg0: number[], arg1: number, arg2: number) => JsonValue) &
    ((arg0: string | Uint8Array | JsonInput) => JsonValue);
  depth: () => number;
  pattern: () => number;
  path: () => string;
  parent: (arg0?: number) => string;
  end: () => void;
  reject: (arg0?: number) => void;
  rejectAll: () => void;
  clear: (arg0?: number) => void;
  clearAll: () => void;
  parseStart?: () => void;
  parseEnd?: () => void;
  process?: (arg0: JsonValue) => void;
}

export interface JsonToken {
  chars: number[];
  start: number;
  length: number;
  unescape: boolean;
  type: any;
  equalsString: (arg0: string | null) => boolean;
  toString: () => string;
  value: () => JsonValue;
}

export type JsonHandler = JsonProcessor | ((arg0: JsonValue) => void) | null;

export interface JsonSkimmer {
  parse: ((arg0: number[], arg1: number, arg2: number) => void) &
    ((arg0: string | Uint8Array | JsonInput) => void);
  stop: () => void;
  isStopped: () => boolean;
  push?: (arg0: JsonToken | null, arg1: boolean) => void;
  pop?: () => void;
  value?: (arg0: JsonToken | null, arg1: JsonToken) => void;
}

export interface JsonReader {
  parse: ((arg0: number[], arg1: number, arg2: number) => JsonValue) &
    ((arg0: string | Uint8Array | JsonInput) => JsonValue);
  stop: () => void;
  isStopped: () => boolean;
  startObject?: (arg0: string | null) => void;
  startArray?: (arg0: string | null) => void;
  pop?: () => void;
  string?: (arg0: string | null, arg1: string | null) => void;
  bool?: (arg0: string | null, arg1: boolean) => void;
  number?: (arg0: string | null, arg1: number, arg2: string) => void;
  unescape?: (arg0: string) => string;
}

export interface BaseJsonReader {
  parse: (arg0: string | Uint8Array | JsonInput) => JsonValue;
}

export interface ModelInstance {
  readonly model: Model;
  transform: any | null;
  userData: unknown;
  readonly nodes: any;
  readonly materials: any;
  readonly animations: any;
  copy: () => ModelInstance;
  copyAnimation: (arg0: Animation, arg1?: boolean) => void;
  copyAnimations: (arg0: any, arg1?: boolean) => void;
  getRenderable: (arg0: Renderable, arg1?: Node, arg2?: NodePart) => Renderable;
  getRenderables: (arg0: any, arg1: RenderablePool) => void;
  calculateTransforms: () => void;
  calculateBoundingBox: (arg0: ModelBounds) => any;
  extendBoundingBox: (arg0: ModelBounds) => any;
  getAnimation: (arg0: string, arg1?: boolean) => Animation | null;
  getMaterial: (arg0: string, arg1?: boolean) => Material | null;
  getNode: (arg0: string, arg1?: boolean, arg2?: boolean) => Node | null;
}

export interface RenderablePool {
  obtain: () => Renderable;
}

export interface LightVector {
  x: number;
  y: number;
  z: number;
}

export interface WorldMatrix {
  readonly val: number[];
  setTranslation: (arg0: number, arg1: number, arg2: number) => WorldMatrix;
  set: (arg0: any) => WorldMatrix;
  mul: (arg0: any) => WorldMatrix;
  idt: () => WorldMatrix;
  scl: (arg0: number, arg1?: number, arg2?: number) => WorldMatrix;
  rotate: (arg0: number, arg1: number, arg2: number, arg3: number) => WorldMatrix;
}

export interface Material {
  getMask: () => number;
  get: ((arg0: number) => Attribute | null) &
    ((arg0: any, arg1: number) => any) &
    ((arg0: unknown, arg1: number) => Attribute | null);
  has: (arg0: number) => boolean;
  clear: () => void;
  size: () => number;
  sort: () => void;
  remove: (arg0: number) => void;
  set: ((...arg0: Attribute[]) => void) &
    ((arg0: Attribute[] | any | Attributes) => void);
  same: (arg0: Attributes | null, arg1?: boolean) => boolean;
  compare: (arg0: Attribute, arg1: Attribute) => number;
  iterator: () => AttributeIterator;
  attributesHash: () => number;
  hashCode: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: Attributes) => number;
  id: string;
  copy: () => Material;
}

export interface AttributeIterator {
  hasNext: () => boolean;
  next: () => Attribute;
  remove: () => void;
}

export interface Attributes {
  getMask: () => number;
  get: ((arg0: number) => Attribute | null) &
    ((arg0: any, arg1: number) => any) &
    ((arg0: unknown, arg1: number) => Attribute | null);
  has: (arg0: number) => boolean;
  clear: () => void;
  size: () => number;
  sort: () => void;
  remove: (arg0: number) => void;
  set: ((...arg0: Attribute[]) => void) &
    ((arg0: Attribute[] | any | Attributes) => void);
  same: (arg0: Attributes | null, arg1?: boolean) => boolean;
  compare: (arg0: Attribute, arg1: Attribute) => number;
  iterator: () => AttributeIterator;
  attributesHash: () => number;
  hashCode: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: Attributes) => number;
}

export interface Attribute {
  readonly type: number;
  copy: () => Attribute;
  hashCode: () => number;
  compareTo: (arg0: Attribute) => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
}

export interface ModelBounds {
  inf: () => ModelBounds;
  isValid: () => boolean;
}

export interface NodePart {
  meshPart: MeshPart | null;
  material: Material | null;
  enabled: boolean;
  bones: (any | null)[] | null;
  invBoneBindTransforms: any;
  copy: () => NodePart;
  setRenderable: (arg0: Renderable) => Renderable;
}

export interface MeshPart {
  id: string | null;
  mesh: Mesh | null;
  offset: number;
  size: number;
  primitiveType: number;
  radius: number;
  readonly center: any;
  readonly halfExtents: any;
  update: () => void;
  render: (arg0: MeshShader, arg1?: boolean) => void;
  set: ((arg0: MeshPart) => MeshPart) &
    ((
      arg0: string | null,
      arg1: unknown,
      arg2: number,
      arg3: number,
      arg4: number
    ) => MeshPart);
  equals: (arg0: unknown) => boolean;
}

export interface Mesh {
  getNumVertices: () => number;
  getMaxVertices: () => number;
  getNumIndices: () => number;
  getMaxIndices: () => number;
  getVertexSize: () => number;
  isInstanced: () => boolean;
  getVertexAttributes: () => VertexAttributes;
  getVertexAttribute: (arg0: number) => VertexAttribute | null;
  setVertices: (arg0: number[], arg1?: number, arg2?: number) => Mesh;
  setIndices: (arg0: number[], arg1?: number, arg2?: number) => Mesh;
  updateVertices: (arg0: number, arg1: number[], arg2?: number, arg3?: number) => Mesh;
  getVertices: ((arg0: number[]) => number[]) &
    ((arg0: number, arg1: number[]) => number[]) &
    ((arg0: number, arg1: number, arg2: number[], arg3?: number) => number[]);
  getIndices: ((arg0: number[], arg1?: number) => void) &
    ((arg0: number, arg1: number[], arg2: number) => void) &
    ((arg0: number, arg1: number, arg2: number[], arg3: number) => void);
  calculateBoundingBox: (() => any) &
    ((arg0: MeshBounds) => void) &
    (<T extends MeshBounds>(
      arg0: T,
      arg1: number,
      arg2: number,
      arg3?: WorldMatrix | null
    ) => T);
  extendBoundingBox: <T extends MeshBounds>(
    arg0: T,
    arg1: number,
    arg2: number,
    arg3?: WorldMatrix | null
  ) => T;
  calculateRadius: ((
    arg0: LightVector,
    arg1?: number,
    arg2?: number,
    arg3?: WorldMatrix | null
  ) => number) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3?: number,
      arg4?: number,
      arg5?: WorldMatrix | null
    ) => number);
  calculateRadiusSquared: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: WorldMatrix | null
  ) => number;
  scale: (arg0: number, arg1: number, arg2: number) => void;
  transform: (arg0: WorldMatrix, arg1?: number, arg2?: number) => void;
  transformUV: (arg0: MeshMatrix) => void;
  dispose: () => void;
  enableInstancedRendering: ((
    arg0: boolean,
    arg1: number,
    arg2: VertexAttributes | VertexAttribute[]
  ) => Mesh) &
    ((arg0: boolean, arg1: number, ...arg2: VertexAttribute[]) => Mesh);
  disableInstancedRendering: () => Mesh;
  setInstanceData: ((arg0: number[], arg1?: number, arg2?: number) => Mesh) &
    ((arg0: any, arg1?: number) => Mesh);
  updateInstanceData: (
    arg0: number,
    arg1: number[] | any,
    arg2?: number,
    arg3?: number
  ) => Mesh;
  getInstancedAttributes: () => VertexAttributes | null;
  getIndexData: () => IndexData;
  setAutoBind: (arg0: boolean) => void;
  bind: (arg0: MeshShader, arg1?: number[] | null, arg2?: number[] | null) => void;
  unbind: (arg0: MeshShader, arg1?: number[] | null, arg2?: number[] | null) => void;
  render: ((arg0: MeshShader, arg1: number) => void) &
    ((
      arg0: MeshShader,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4?: boolean
    ) => void);
  getVerticesBuffer: (arg0?: boolean) => any;
  getIndicesBuffer: (arg0?: boolean) => any;
  copy: (arg0: boolean, arg1?: boolean, arg2?: number[] | null) => Mesh;
}

export interface MeshBounds {
  min: LightVector;
  max: LightVector;
}

export interface MeshMatrix {
  readonly val: number[];
}

export interface MeshShader {
  getAttributeLocation: (arg0: string) => number;
  enableVertexAttribute: (arg0: string | number) => void;
  disableVertexAttribute: (arg0: string | number) => void;
  setVertexAttribute: (
    arg0: string | number,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: number,
    arg5: any
  ) => void;
}

export interface Renderable {
  readonly meshPart: MeshPart;
  readonly worldTransform: any;
  material: Material | null;
  environment: Environment | null;
  bones: (any | null)[] | null;
  shader: any | null;
  userData: unknown;
  set: (arg0: Renderable) => Renderable;
}

export interface Environment {
  getMask: () => number;
  get: ((arg0: number) => Attribute | null) &
    ((arg0: any, arg1: number) => any) &
    ((arg0: unknown, arg1: number) => Attribute | null);
  has: (arg0: number) => boolean;
  clear: () => void;
  size: () => number;
  sort: () => void;
  set: ((...arg0: Attribute[]) => void) &
    ((arg0: Attribute[] | any | Attributes) => void);
  same: (arg0: Attributes | null, arg1?: boolean) => boolean;
  compare: (arg0: Attribute, arg1: Attribute) => number;
  iterator: () => AttributeIterator;
  attributesHash: () => number;
  hashCode: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: Attributes) => number;
  shadowMap: any | null;
  add: ((arg0: BaseLight | BaseLight[] | any) => Environment) &
    ((...arg0: BaseLight[]) => Environment);
  remove: ((arg0: number) => void) &
    ((arg0: BaseLight | BaseLight[] | any) => Environment) &
    ((...arg0: BaseLight[]) => Environment);
}

export type BaseLight<T = any> = {
  readonly color: any;
  setColor: ((arg0: any) => BaseLight) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => BaseLight);
};

export interface IndexData {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumIndices: () => number;
  getNumMaxIndices: () => number;
  setIndices: ((arg0: number[], arg1: number, arg2: number) => void) &
    ((arg0: any) => void);
  updateIndices: (arg0: number, arg1: number[], arg2: number, arg3: number) => void;
  bind: () => void;
  unbind: () => void;
}

export interface Node {
  id: string | null;
  inheritTransform: boolean;
  isAnimated: boolean;
  readonly translation: any;
  readonly scale: any;
  readonly rotation: any;
  readonly localTransform: any;
  readonly globalTransform: any;
  parts: any;
  calculateLocalTransform: () => any;
  calculateWorldTransform: () => any;
  calculateTransforms: (arg0: boolean) => void;
  calculateBoneTransforms: (arg0: boolean) => void;
  calculateBoundingBox: (arg0: ModelBounds, arg1?: boolean) => any;
  extendBoundingBox: (arg0: ModelBounds, arg1?: boolean) => any;
  attachTo: (arg0: Node) => void;
  detach: () => void;
  hasChildren: () => boolean;
  getChildCount: () => number;
  getChild: ((arg0: number) => Node) &
    ((arg0: string, arg1: boolean, arg2: boolean) => Node | null);
  addChild: (arg0: Node) => number;
  insertChild: (arg0: number, arg1: Node) => number;
  addChildren: (arg0: any | NodeChildren) => number;
  insertChildren: (arg0: number, arg1: any | NodeChildren) => number;
  removeChild: (arg0: Node) => boolean;
  getChildren: () => NodeChildren;
  getParent: () => Node | null;
  hasParent: () => boolean;
  copy: () => Node;
}

export interface NodeChildren {
  iterator: () => NodeCursor;
}

export interface NodeCursor {
  hasNext: () => boolean;
  next: () => Node;
}

export interface Animation {
  id: string | null;
  duration: number;
  nodeAnimations: any;
}

export interface Model {
  readonly materials: any;
  readonly nodes: any;
  readonly animations: any;
  readonly meshes: any;
  readonly meshParts: any;
  manageDisposable: (arg0: Disposable) => void;
  getManagedDisposables: () => ManagedObjects;
  dispose: () => void;
  calculateTransforms: () => void;
  calculateBoundingBox: (arg0: ModelBounds) => any;
  extendBoundingBox: (arg0: ModelBounds) => any;
  getAnimation: (arg0: string, arg1?: boolean) => Animation | null;
  getMaterial: (arg0: string, arg1?: boolean) => Material | null;
  getNode: (arg0: string, arg1?: boolean, arg2?: boolean) => Node | null;
}

export interface Disposable {
  dispose: () => void;
}

export interface ManagedObjects {
  iterator: () => ManagedCursor;
}

export interface ManagedCursor {
  hasNext: () => boolean;
  next: () => Disposable;
}

export interface VertexInfo {
  readonly position: any;
  readonly normal: any;
  readonly color: any;
  readonly uv: any;
  hasPosition: boolean;
  hasNormal: boolean;
  hasColor: boolean;
  hasUV: boolean;
  reset: () => void;
  set: ((arg0: VertexInfo | null) => VertexInfo) &
    ((
      arg0: LightVector | null,
      arg1: LightVector | null,
      arg2: any | null,
      arg3: VertexUV | null
    ) => VertexInfo);
  setPos: ((arg0: LightVector | null) => VertexInfo) &
    ((arg0: number, arg1: number, arg2: number) => VertexInfo);
  setNor: ((arg0: LightVector | null) => VertexInfo) &
    ((arg0: number, arg1: number, arg2: number) => VertexInfo);
  setCol: ((arg0: any | null) => VertexInfo) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => VertexInfo);
  setUV: ((arg0: VertexUV | null) => VertexInfo) &
    ((arg0: number, arg1: number) => VertexInfo);
  lerp: (arg0: VertexInfo, arg1: number) => VertexInfo;
}

export interface VertexUV {
  x: number;
  y: number;
}

export interface MeshPartBuilder {
  getAttributes: () => VertexAttributes | null;
  getMeshPart: () => MeshPart | null;
  getPrimitiveType: () => number;
  setColor: ((arg0: any | null) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  setUVRange: ((arg0: BuilderUV | null) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getVertexTransform: <T extends WorldMatrix>(arg0: T) => T;
  setVertexTransform: (arg0: WorldMatrix | null) => void;
  isVertexTransformationEnabled: () => boolean;
  setVertexTransformationEnabled: (arg0: boolean) => void;
  ensureVertices: (arg0: number) => void;
  ensureIndices: (arg0: number) => void;
  ensureCapacity: (arg0: number, arg1: number) => void;
  ensureTriangleIndices: (arg0: number) => void;
  ensureRectangleIndices: (arg0: number) => void;
  vertex: ((arg0: VertexInfo) => number) &
    ((
      arg0: LightVector,
      arg1: LightVector | null,
      arg2: any | null,
      arg3: VertexUV | null
    ) => number) &
    ((arg0: number[]) => number) &
    ((...arg0: number[]) => number);
  addMesh: ((arg0: Mesh | MeshPart) => void) &
    ((arg0: Mesh, arg1: number, arg2: number) => void) &
    ((arg0: number[], arg1: number[]) => void) &
    ((arg0: number[], arg1: number[], arg2: number, arg3: number) => void);
  lastIndex: () => number;
  line: ((arg0: number, arg1: number) => void) &
    ((arg0: VertexInfo, arg1: VertexInfo) => void) &
    ((arg0: LightVector, arg1: LightVector) => void) &
    ((arg0: LightVector, arg1: any, arg2: LightVector, arg3: any) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void);
  triangle: ((arg0: number, arg1: number, arg2: number) => void) &
    ((arg0: VertexInfo, arg1: VertexInfo, arg2: VertexInfo) => void) &
    ((arg0: LightVector, arg1: LightVector, arg2: LightVector) => void) &
    ((
      arg0: LightVector,
      arg1: any,
      arg2: LightVector,
      arg3: any,
      arg4: LightVector,
      arg5: any
    ) => void);
  rect: ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((arg0: VertexInfo, arg1: VertexInfo, arg2: VertexInfo, arg3: VertexInfo) => void) &
    ((
      arg0: LightVector,
      arg1: LightVector,
      arg2: LightVector,
      arg3: LightVector,
      arg4: LightVector
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number
    ) => void);
  index: ((arg0: number) => void) &
    ((arg0: number, arg1: number) => void) &
    ((arg0: number, arg1: number, arg2: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number
    ) => void);
  patch: ((
    arg0: VertexInfo,
    arg1: VertexInfo,
    arg2: VertexInfo,
    arg3: VertexInfo,
    arg4: number,
    arg5: number
  ) => void) &
    ((
      arg0: LightVector,
      arg1: LightVector,
      arg2: LightVector,
      arg3: LightVector,
      arg4: LightVector,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number,
      arg16: number
    ) => void);
  box: ((
    arg0: LightVector,
    arg1: LightVector,
    arg2: LightVector,
    arg3: LightVector,
    arg4: LightVector,
    arg5: LightVector,
    arg6: LightVector,
    arg7: LightVector
  ) => void) &
    ((
      arg0: VertexInfo,
      arg1: VertexInfo,
      arg2: VertexInfo,
      arg3: VertexInfo,
      arg4: VertexInfo,
      arg5: VertexInfo,
      arg6: VertexInfo,
      arg7: VertexInfo
    ) => void) &
    ((arg0: WorldMatrix) => void) &
    ((arg0: number, arg1: number, arg2: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void);
  sphere: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void) &
    ((
      arg0: WorldMatrix,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: WorldMatrix,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void);
  circle: ((arg0: number, arg1: number, arg2: LightVector, arg3: LightVector) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: LightVector,
      arg3: LightVector,
      arg4: LightVector,
      arg5: LightVector
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: LightVector,
      arg3: LightVector,
      arg4: number,
      arg5: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: LightVector,
      arg3: LightVector,
      arg4: LightVector,
      arg5: LightVector,
      arg6: number,
      arg7: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number
    ) => void);
  ellipse: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number,
    arg10: number
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector,
      arg5: LightVector,
      arg6: LightVector
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector,
      arg5: LightVector,
      arg6: LightVector,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number,
      arg16: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: LightVector,
      arg6: LightVector
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number,
      arg16: number,
      arg17: number,
      arg18: number
    ) => void);
  cylinder: ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: boolean
    ) => void);
  cone: ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void);
  arrow: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number
  ) => void;
  capsule: (arg0: number, arg1: number, arg2: number) => void;
}

export interface BuilderUV {
  getU: () => number;
  getV: () => number;
  getU2: () => number;
  getV2: () => number;
}

export interface BuilderBounds {
  getCorner000: (arg0: VertexPoint) => LightVector;
}

export interface VertexPoint {
  x: number;
  y: number;
  z: number;
  set: ((arg0: number, arg1: number, arg2: number) => VertexPoint) &
    ((arg0: LightVector) => VertexPoint);
}

export interface IndexBufferObjectSubData {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumIndices: () => number;
  getNumMaxIndices: () => number;
  setIndices: ((arg0: number[], arg1: number, arg2: number) => void) &
    ((arg0: any) => void);
  updateIndices: (arg0: number, arg1: number[], arg2: number, arg3: number) => void;
  bind: () => void;
  unbind: () => void;
}

export interface IndexBufferObject {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumIndices: () => number;
  getNumMaxIndices: () => number;
  setIndices: ((arg0: number[], arg1: number, arg2: number) => void) &
    ((arg0: any) => void);
  updateIndices: (arg0: number, arg1: number[], arg2: number, arg3: number) => void;
  bind: () => void;
  unbind: () => void;
}

export interface IndexArray {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumIndices: () => number;
  getNumMaxIndices: () => number;
  setIndices: ((arg0: number[], arg1: number, arg2: number) => void) &
    ((arg0: any) => void);
  updateIndices: (arg0: number, arg1: number[], arg2: number, arg3: number) => void;
  bind: () => void;
  unbind: () => void;
}

export interface InstanceBufferObjectSubData {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumInstances: () => number;
  getNumMaxInstances: () => number;
  getAttributes: () => VertexAttributes;
  setInstanceData: ((arg0: number[], arg1: number, arg2: number) => void) &
    ((arg0: any, arg1: number) => void);
  updateInstanceData: (
    arg0: number,
    arg1: number[] | any,
    arg2: number,
    arg3: number
  ) => void;
  bind: (arg0: MeshShader, arg1?: number[] | null) => void;
  unbind: (arg0: MeshShader, arg1?: number[] | null) => void;
  getBufferHandle: () => number;
}

export interface InstanceBufferObject {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumInstances: () => number;
  getNumMaxInstances: () => number;
  getAttributes: () => VertexAttributes;
  setInstanceData: ((arg0: number[], arg1: number, arg2: number) => void) &
    ((arg0: any, arg1: number) => void);
  updateInstanceData: (
    arg0: number,
    arg1: number[] | any,
    arg2: number,
    arg3: number
  ) => void;
  bind: (arg0: MeshShader, arg1?: number[] | null) => void;
  unbind: (arg0: MeshShader, arg1?: number[] | null) => void;
}

export interface VertexBufferObjectWithVAO {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumVertices: () => number;
  getNumMaxVertices: () => number;
  getAttributes: () => VertexAttributes;
  setVertices: (arg0: number[], arg1: number, arg2: number) => void;
  updateVertices: (arg0: number, arg1: number[], arg2: number, arg3: number) => void;
  bind: (arg0: MeshShader, arg1?: number[] | null) => void;
  unbind: (arg0: MeshShader, arg1?: number[] | null) => void;
}

export interface VertexBufferObjectSubData {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumVertices: () => number;
  getNumMaxVertices: () => number;
  getAttributes: () => VertexAttributes;
  setVertices: (arg0: number[], arg1: number, arg2: number) => void;
  updateVertices: (arg0: number, arg1: number[], arg2: number, arg3: number) => void;
  bind: (arg0: MeshShader, arg1?: number[] | null) => void;
  unbind: (arg0: MeshShader, arg1?: number[] | null) => void;
  getBufferHandle: () => number;
}

export interface VertexBufferObject {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumVertices: () => number;
  getNumMaxVertices: () => number;
  getAttributes: () => VertexAttributes;
  setVertices: (arg0: number[], arg1: number, arg2: number) => void;
  updateVertices: (arg0: number, arg1: number[], arg2: number, arg3: number) => void;
  bind: (arg0: MeshShader, arg1?: number[] | null) => void;
  unbind: (arg0: MeshShader, arg1?: number[] | null) => void;
}

export interface VertexArray {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumVertices: () => number;
  getNumMaxVertices: () => number;
  getAttributes: () => VertexAttributes;
  setVertices: (arg0: number[], arg1: number, arg2: number) => void;
  updateVertices: (arg0: number, arg1: number[], arg2: number, arg3: number) => void;
  bind: (arg0: MeshShader, arg1?: number[] | null) => void;
  unbind: (arg0: MeshShader, arg1?: number[] | null) => void;
}

export interface MeshBuilder {
  getAttributes: () => VertexAttributes | null;
  getMeshPart: () => MeshPart | null;
  getPrimitiveType: () => number;
  setColor: ((arg0: any | null) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  setUVRange: ((arg0: BuilderUV | null) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getVertexTransform: <T extends WorldMatrix>(arg0: T) => T;
  setVertexTransform: (arg0: WorldMatrix | null) => void;
  isVertexTransformationEnabled: () => boolean;
  setVertexTransformationEnabled: (arg0: boolean) => void;
  ensureVertices: (arg0: number) => void;
  ensureIndices: (arg0: number) => void;
  ensureCapacity: (arg0: number, arg1: number) => void;
  ensureTriangleIndices: (arg0: number) => void;
  ensureRectangleIndices: (arg0: number) => void;
  vertex: ((arg0: VertexInfo) => number) &
    ((
      arg0: LightVector,
      arg1: LightVector | null,
      arg2: any | null,
      arg3: VertexUV | null
    ) => number) &
    ((arg0: number[]) => number) &
    ((...arg0: number[]) => number);
  addMesh: ((arg0: Mesh | MeshPart) => void) &
    ((arg0: Mesh, arg1: number, arg2: number) => void) &
    ((arg0: number[], arg1: number[]) => void) &
    ((arg0: number[], arg1: number[], arg2: number, arg3: number) => void);
  lastIndex: () => number;
  line: ((arg0: number, arg1: number) => void) &
    ((arg0: VertexInfo, arg1: VertexInfo) => void) &
    ((arg0: LightVector, arg1: LightVector) => void) &
    ((arg0: LightVector, arg1: any, arg2: LightVector, arg3: any) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void);
  triangle: ((arg0: number, arg1: number, arg2: number) => void) &
    ((arg0: VertexInfo, arg1: VertexInfo, arg2: VertexInfo) => void) &
    ((arg0: LightVector, arg1: LightVector, arg2: LightVector) => void) &
    ((
      arg0: LightVector,
      arg1: any,
      arg2: LightVector,
      arg3: any,
      arg4: LightVector,
      arg5: any
    ) => void);
  rect: ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((arg0: VertexInfo, arg1: VertexInfo, arg2: VertexInfo, arg3: VertexInfo) => void) &
    ((
      arg0: LightVector,
      arg1: LightVector,
      arg2: LightVector,
      arg3: LightVector,
      arg4: LightVector
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number
    ) => void);
  index: ((arg0: number) => void) &
    ((arg0: number, arg1: number) => void) &
    ((arg0: number, arg1: number, arg2: number) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number
    ) => void);
  patch: ((
    arg0: VertexInfo,
    arg1: VertexInfo,
    arg2: VertexInfo,
    arg3: VertexInfo,
    arg4: number,
    arg5: number
  ) => void) &
    ((
      arg0: LightVector,
      arg1: LightVector,
      arg2: LightVector,
      arg3: LightVector,
      arg4: LightVector,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number,
      arg16: number
    ) => void);
  box: ((
    arg0: LightVector,
    arg1: LightVector,
    arg2: LightVector,
    arg3: LightVector,
    arg4: LightVector,
    arg5: LightVector,
    arg6: LightVector,
    arg7: LightVector
  ) => void) &
    ((
      arg0: VertexInfo,
      arg1: VertexInfo,
      arg2: VertexInfo,
      arg3: VertexInfo,
      arg4: VertexInfo,
      arg5: VertexInfo,
      arg6: VertexInfo,
      arg7: VertexInfo
    ) => void) &
    ((arg0: WorldMatrix) => void) &
    ((arg0: number, arg1: number, arg2: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void);
  sphere: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void) &
    ((
      arg0: WorldMatrix,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: WorldMatrix,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void);
  circle: ((arg0: number, arg1: number, arg2: LightVector, arg3: LightVector) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: LightVector,
      arg3: LightVector,
      arg4: LightVector,
      arg5: LightVector
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: LightVector,
      arg3: LightVector,
      arg4: number,
      arg5: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: LightVector,
      arg3: LightVector,
      arg4: LightVector,
      arg5: LightVector,
      arg6: number,
      arg7: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number
    ) => void);
  ellipse: ((
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number,
    arg10: number
  ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector,
      arg5: LightVector,
      arg6: LightVector
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector,
      arg5: LightVector,
      arg6: LightVector,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number,
      arg16: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: LightVector,
      arg6: LightVector
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number,
      arg16: number,
      arg17: number,
      arg18: number
    ) => void);
  cylinder: ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: boolean
    ) => void);
  cone: ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number
    ) => void);
  arrow: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number
  ) => void;
  capsule: (arg0: number, arg1: number, arg2: number) => void;
  begin: (arg0: VertexAttributes | number, arg1?: number) => void;
  clear: () => void;
  end: (arg0?: Mesh) => Mesh;
  part: (arg0: string, arg1: number, arg2?: MeshPart) => MeshPart;
  getFloatsPerVertex: () => number;
  getNumVertices: () => number;
  getNumIndices: () => number;
  getVertices: (arg0: number[], arg1: number) => void;
  getIndices: (arg0: number[], arg1: number) => void;
  ensureTriangles: (arg0: number, arg1?: number) => void;
  ensureRectangles: (arg0: number, arg1?: number) => void;
}

export type NodeKeyframe<T> = { keytime: number; readonly value: T };

export interface NodeAnimation {
  node: Node | null;
  translation: any | null;
  scaling: any | null;
  rotation: any | null;
}

export interface Inputs {}

export interface Uniform {
  validate: (arg0: unknown, arg1: number, arg2: Renderable | null) => boolean;
  readonly alias: string | null;
  readonly materialMask: number;
  readonly environmentMask: number;
  readonly overallMask: number;
}

export interface CubemapAttribute {
  readonly type: number;
  hashCode: () => number;
  compareTo: (arg0: Attribute) => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  readonly textureDescription: TextureDescriptor;
  copy: () => CubemapAttribute;
}

export interface MaterialTexture {
  getWidth: () => number;
  getHeight: () => number;
}

export type TextureDescriptor<T = any> = {
  texture: any | null;
  minFilter: any | null;
  magFilter: any | null;
  uWrap: any | null;
  vWrap: any | null;
  set: ((arg0: TextureDescriptor) => void) &
    ((
      arg0: any | null,
      arg1: TextureSetting | null,
      arg2: TextureSetting | null,
      arg3: TextureSetting | null,
      arg4: TextureSetting | null
    ) => void);
  hashCode: () => number;
  compareTo: (arg0: TextureDescriptor) => number;
  equals: (arg0: unknown) => boolean;
};

export interface TextureSetting {
  getGLEnum: () => number;
}

export interface TextureAttribute {
  readonly type: number;
  hashCode: () => number;
  compareTo: (arg0: Attribute) => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  readonly textureDescription: TextureDescriptor;
  offsetU: number;
  offsetV: number;
  scaleU: number;
  scaleV: number;
  uvIndex: number;
  set: (arg0: MaterialRegion) => void;
  copy: () => TextureAttribute;
}

export interface MaterialRegion {
  getTexture: () => unknown;
  getU: () => number;
  getV: () => number;
  getU2: () => number;
  getV2: () => number;
}

export interface SpotLightsAttribute {
  readonly type: number;
  hashCode: () => number;
  compareTo: (arg0: Attribute) => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  readonly lights: any;
  copy: () => SpotLightsAttribute;
}

export interface PointLightsAttribute {
  readonly type: number;
  hashCode: () => number;
  compareTo: (arg0: Attribute) => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  readonly lights: any;
  copy: () => PointLightsAttribute;
}

export interface DirectionalLightsAttribute {
  readonly type: number;
  hashCode: () => number;
  compareTo: (arg0: Attribute) => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  readonly lights: any;
  copy: () => DirectionalLightsAttribute;
}

export interface DepthTestAttribute {
  readonly type: number;
  hashCode: () => number;
  compareTo: (arg0: Attribute) => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  depthFunc: number;
  depthRangeNear: number;
  depthRangeFar: number;
  depthMask: boolean;
  copy: () => DepthTestAttribute;
}

export interface BlendingAttribute {
  readonly type: number;
  hashCode: () => number;
  compareTo: (arg0: Attribute) => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  blended: boolean;
  sourceFunction: number;
  destFunction: number;
  opacity: number;
  copy: () => BlendingAttribute;
}

export interface IntAttribute {
  readonly type: number;
  hashCode: () => number;
  compareTo: (arg0: Attribute) => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  value: number;
  copy: () => IntAttribute;
}

export interface FloatAttribute {
  readonly type: number;
  hashCode: () => number;
  compareTo: (arg0: Attribute) => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  value: number;
  copy: () => FloatAttribute;
}

export interface ColorAttribute {
  readonly type: number;
  hashCode: () => number;
  compareTo: (arg0: Attribute) => number;
  toString: () => string;
  equals: (arg0: unknown) => boolean;
  readonly color: any;
  copy: () => ColorAttribute;
}

export interface SpawnShapeValue {
  save: (arg0: TextWriter) => void;
  load: ((arg0: LineReader) => void) & ((arg0: ParticleValue) => void);
  isActive: () => boolean;
  isAlwaysActive: () => boolean;
  setActive: (arg0: boolean) => void;
  setAlwaysActive: (arg0: boolean) => void;
  isEdges: () => boolean;
  setEdges: (arg0: boolean) => void;
  getShape: () => any;
  setShape: (arg0: AssetEnum) => void;
  getSide: () => any;
  setSide: (arg0: AssetEnum) => void;
}

export interface TextWriter {
  write: (arg0: string) => unknown;
}

export interface LineReader {
  readLine: () => any;
}

export interface ParticleValue {
  save: (arg0: TextWriter) => void;
  load: ((arg0: LineReader) => void) & ((arg0: ParticleValue) => void);
  isActive: () => boolean;
  isAlwaysActive: () => boolean;
  setActive: (arg0: boolean) => void;
  setAlwaysActive: (arg0: boolean) => void;
}

export interface GradientColorValue {
  save: (arg0: TextWriter) => void;
  load: ((arg0: LineReader) => void) & ((arg0: ParticleValue) => void);
  isActive: () => boolean;
  isAlwaysActive: () => boolean;
  setActive: (arg0: boolean) => void;
  setAlwaysActive: (arg0: boolean) => void;
  getColor: (arg0: number) => number[];
  getColors: () => number[];
  setColors: (arg0: number[]) => void;
  getTimeline: () => number[];
  setTimeline: (arg0: number[]) => void;
}

export interface IndependentScaledNumericValue {
  save: (arg0: TextWriter) => void;
  load: ((arg0: LineReader) => void) & ((arg0: ParticleValue) => void);
  isActive: () => boolean;
  isAlwaysActive: () => boolean;
  setActive: (arg0: boolean) => void;
  setAlwaysActive: (arg0: boolean) => void;
  set: (arg0: RangedNumericValue) => void;
  scale: (arg0: number) => void;
  newLowValue: () => number;
  setLow: (arg0: number, arg1?: number) => void;
  setLowMin: (arg0: number) => void;
  getLowMin: () => number;
  setLowMax: (arg0: number) => void;
  getLowMax: () => number;
  isRelative: () => boolean;
  setRelative: (arg0: boolean) => void;
  getScale: (arg0: number) => number;
  newHighValue: () => number;
  setHigh: (arg0: number, arg1?: number) => void;
  setHighMin: (arg0: number) => void;
  getHighMin: () => number;
  setHighMax: (arg0: number) => void;
  getHighMax: () => number;
  getScaling: () => number[];
  setScaling: (arg0: number[]) => void;
  getTimeline: () => number[];
  setTimeline: (arg0: number[]) => void;
  isIndependent: () => boolean;
  setIndependent: (arg0: boolean) => void;
}

export interface RangedNumericValue {
  save: (arg0: TextWriter) => void;
  load: ((arg0: LineReader) => void) & ((arg0: ParticleValue) => void);
  isActive: () => boolean;
  isAlwaysActive: () => boolean;
  setActive: (arg0: boolean) => void;
  setAlwaysActive: (arg0: boolean) => void;
  set: (arg0: RangedNumericValue) => void;
  scale: (arg0: number) => void;
  newLowValue: () => number;
  setLow: (arg0: number, arg1?: number) => void;
  setLowMin: (arg0: number) => void;
  getLowMin: () => number;
  setLowMax: (arg0: number) => void;
  getLowMax: () => number;
}

export interface ScaledNumericValue {
  save: (arg0: TextWriter) => void;
  load: ((arg0: LineReader) => void) & ((arg0: ParticleValue) => void);
  isActive: () => boolean;
  isAlwaysActive: () => boolean;
  setActive: (arg0: boolean) => void;
  setAlwaysActive: (arg0: boolean) => void;
  set: (arg0: RangedNumericValue) => void;
  scale: (arg0: number) => void;
  newLowValue: () => number;
  setLow: (arg0: number, arg1?: number) => void;
  setLowMin: (arg0: number) => void;
  getLowMin: () => number;
  setLowMax: (arg0: number) => void;
  getLowMax: () => number;
  isRelative: () => boolean;
  setRelative: (arg0: boolean) => void;
  getScale: (arg0: number) => number;
  newHighValue: () => number;
  setHigh: (arg0: number, arg1?: number) => void;
  setHighMin: (arg0: number) => void;
  getHighMin: () => number;
  setHighMax: (arg0: number) => void;
  getHighMax: () => number;
  getScaling: () => number[];
  setScaling: (arg0: number[]) => void;
  getTimeline: () => number[];
  setTimeline: (arg0: number[]) => void;
}

export interface NumericValue {
  save: (arg0: TextWriter) => void;
  load: ((arg0: LineReader) => void) & ((arg0: ParticleValue) => void);
  isActive: () => boolean;
  isAlwaysActive: () => boolean;
  setActive: (arg0: boolean) => void;
  setAlwaysActive: (arg0: boolean) => void;
  getValue: () => number;
  setValue: (arg0: number) => void;
}

export interface ParticleEffect {
  start: () => void;
  update: (arg0: number) => void;
  draw: (arg0: any, arg1?: number) => void;
  allowCompletion: () => void;
  isComplete: () => boolean;
  reset: (arg0?: boolean, arg1?: boolean) => void;
  setDuration: (arg0: number) => void;
  setPosition: (arg0: number, arg1: number) => void;
  setFlip: (arg0: boolean, arg1: boolean) => void;
  flipY: () => void;
  getEmitters: () => any;
  findEmitter: (arg0: string | null) => any;
  preAllocateParticles: () => void;
  save: (arg0: TextWriter) => void;
  loadEmitterImages: (arg0: any, arg1?: string | null) => void;
  loadEmitters: (arg0: any) => void;
  load: (arg0: any, arg1: any, arg2?: string | null) => void;
  dispose: () => void;
  getBoundingBox: () => any;
  scaleEffect: ((arg0: number, arg1?: number) => void) &
    ((arg0: number, arg1: number, arg2: number) => void);
  setEmittersCleanUpBlendFunction: (arg0: boolean) => void;
}

export interface ParticleEffectPool {
  readonly max: number;
  peak: number;
  obtain: () => PooledEffect;
  free: (arg0: PooledEffect) => void;
  fill: (arg0: number) => void;
  freeAll: (arg0: any) => void;
  clear: () => void;
  getFree: () => number;
}

export interface PooledEffect {
  start: () => void;
  update: (arg0: number) => void;
  draw: (arg0: any, arg1?: number) => void;
  allowCompletion: () => void;
  isComplete: () => boolean;
  reset: (arg0?: boolean, arg1?: boolean) => void;
  setDuration: (arg0: number) => void;
  setPosition: (arg0: number, arg1: number) => void;
  setFlip: (arg0: boolean, arg1: boolean) => void;
  flipY: () => void;
  getEmitters: () => any;
  findEmitter: (arg0: string | null) => any;
  preAllocateParticles: () => void;
  save: (arg0: TextWriter) => void;
  loadEmitterImages: (arg0: any, arg1?: string | null) => void;
  loadEmitters: (arg0: any) => void;
  load: (arg0: any, arg1: any, arg2?: string | null) => void;
  dispose: () => void;
  getBoundingBox: () => any;
  scaleEffect: ((arg0: number, arg1?: number) => void) &
    ((arg0: number, arg1: number, arg2: number) => void);
  setEmittersCleanUpBlendFunction: (arg0: boolean) => void;
  free: () => void;
}

export interface ParticleEmitter {
  duration: number;
  durationTimer: number;
  getX: () => number;
  getY: () => number;
  setPosition: (arg0: number, arg1: number) => void;
  isComplete: () => boolean;
  getPercentComplete: () => number;
  getAllowCompletion: () => boolean;
  allowCompletion: () => void;
  flipY: () => void;
  scaleSize: (arg0: number, arg1?: number) => void;
  scaleMotion: (arg0: number) => void;
  matchSize: (arg0: ParticleEmitter) => void;
  matchXSize: (arg0: ParticleEmitter) => void;
  matchYSize: (arg0: ParticleEmitter) => void;
  matchMotion: (arg0: ParticleEmitter) => void;
  isAttached: () => boolean;
  setAttached: (arg0: boolean) => void;
  isContinuous: () => boolean;
  setContinuous: (arg0: boolean) => void;
  isAligned: () => boolean;
  setAligned: (arg0: boolean) => void;
  isAdditive: () => boolean;
  setAdditive: (arg0: boolean) => void;
  cleansUpBlendFunction: () => boolean;
  setCleansUpBlendFunction: (arg0: boolean) => void;
  isBehind: () => boolean;
  setBehind: (arg0: boolean) => void;
  isPremultipliedAlpha: () => boolean;
  setPremultipliedAlpha: (arg0: boolean) => void;
  getMinParticleCount: () => number;
  setMinParticleCount: (arg0: number) => void;
  getMaxParticleCount: () => number;
  setMaxParticleCount: (arg0: number) => void;
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  getSpriteMode: () => any;
  setSpriteMode: (arg0: AssetEnum) => void;
  getImagePaths: () => any;
  setImagePaths: (arg0: any) => void;
  getDelay: () => RangedNumericValue;
  getDuration: () => RangedNumericValue;
  getLife: () => ScaledNumericValue;
  getLifeOffset: () => ScaledNumericValue;
  getEmission: () => ScaledNumericValue;
  getXScale: () => ScaledNumericValue;
  getYScale: () => ScaledNumericValue;
  getRotation: () => ScaledNumericValue;
  getVelocity: () => ScaledNumericValue;
  getAngle: () => ScaledNumericValue;
  getWind: () => ScaledNumericValue;
  getGravity: () => ScaledNumericValue;
  getTransparency: () => ScaledNumericValue;
  getTint: () => GradientColorValue;
  getXOffsetValue: () => RangedNumericValue;
  getYOffsetValue: () => RangedNumericValue;
  getSpawnWidth: () => ScaledNumericValue;
  getSpawnHeight: () => ScaledNumericValue;
  getSpawnShape: () => SpawnShapeValue;
  addParticle: () => void;
  addParticles: (arg0: number) => void;
  update: (arg0: number) => void;
  draw: (arg0: any, arg1?: number) => void;
  start: () => void;
  reset: (arg0?: boolean) => void;
  getSprites: () => any;
  setSprites: (arg0: any) => void;
  preAllocateParticles: () => void;
  setFlip: (arg0: boolean, arg1: boolean) => void;
  getBoundingBox: () => any;
  getActiveCount: () => number;
  newParticle: (arg0: any) => any;
  getParticles: () => any[];
  save: (arg0: TextWriter) => void;
  load: (arg0: LineReader) => void;
}

export type Colors = object;
export type PatchShapeBuilder = object;
export type BoxShapeBuilder = object;
export type SphereShapeBuilder = object;
export type EllipseShapeBuilder = object;
export type CylinderShapeBuilder = object;
export type ConeShapeBuilder = object;
export type CapsuleShapeBuilder = object;
export type ArrowShapeBuilder = object;
export type Base64Coder = object;
export type PropertiesUtils = object;
export type HttpParametersUtils = object;
export type Processor = JsonProcessor;
export type Particle = any & {
  life: number;
  currentLife: number;
  xScale: number;
  xScaleDiff: number;
  yScale: number;
  yScaleDiff: number;
  rotation: number;
  rotationDiff: number;
  velocity: number;
  velocityDiff: number;
  angle: number;
  angleDiff: number;
  angleCos: number;
  angleSin: number;
  transparency: number;
  transparencyDiff: number;
  wind: number;
  windDiff: number;
  gravity: number;
  gravityDiff: number;
  frame: number;
  tint: number[];
};

export interface CounterValues {
  readonly mean: { getWindowSize: () => number; getMean: () => number } | null;
  readonly count: number;
  readonly total: number;
  readonly latest: number;
  readonly value: number;
  readonly average: number;
  readonly min: number;
  readonly max: number;
}

export interface TimedCounter {
  readonly name: string;
  readonly time: CounterValues;
  readonly load: CounterValues;
  current: number;
  valid: boolean;
  tick: (arg0?: number) => void;
  start: () => void;
  stop: () => void;
  reset: () => void;
}

export interface CounterList {
  readonly size: number;
  get: (arg0: number) => TimedCounter;
  first: () => TimedCounter;
  peek: () => TimedCounter;
}

export interface FontColorMap {
  size: number;
  get: (arg0: string) => any | null;
  put: (arg0: string, arg1: any | null) => any | null;
  remove: (arg0: string) => any | null;
  clear: () => void;
}

export interface FontPages {
  size: number;
  get: (arg0: number) => FontRegion;
  first: () => FontRegion;
  add: (arg0: FontRegion) => void;
}

export interface FontColor {
  getColor: () => any;
  setColor: ((arg0: any) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  usesIntegerPositions: () => boolean;
  setUseIntegerPositions: (arg0: boolean) => void;
}

export interface GlyphNumbers {
  size: number;
  items: number[];
  add: (arg0: number) => void;
  get: (arg0: number) => number;
  clear: () => void;
}

export interface MeshBuffer {
  capacity: () => number;
  position: (() => number) & ((arg0: number) => any);
  limit: (() => number) & ((arg0: number) => any);
  mark: () => any;
  reset: () => any;
  clear: () => any;
  flip: () => any;
  rewind: () => any;
  remaining: () => number;
  hasRemaining: () => boolean;
  get: (() => number) &
    ((arg0: number) => number) &
    ((arg0: number[], arg1?: number, arg2?: number) => any);
  put: ((arg0: number) => any) &
    ((arg0: number, arg1: number) => any) &
    ((arg0: number[], arg1?: number, arg2?: number) => any);
}

export interface MeshBytes {
  capacity: () => number;
  position: (() => number) & ((arg0: number) => any);
  limit: (() => number) & ((arg0: number) => any);
  mark: () => any;
  reset: () => any;
  clear: () => any;
  flip: () => any;
  rewind: () => any;
  remaining: () => number;
  hasRemaining: () => boolean;
  get: (() => number) &
    ((arg0: number) => number) &
    ((arg0: number[], arg1?: number, arg2?: number) => any);
  put: ((arg0: number) => any) &
    ((arg0: number, arg1: number) => any) &
    ((arg0: number[], arg1?: number, arg2?: number) => any);
  asFloatBuffer: () => MeshBuffer;
  asShortBuffer: () => MeshBuffer;
}

export interface MeshStorage {
  dispose: () => void;
  invalidate: () => void;
}

export interface VertexData {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumVertices: () => number;
  getNumMaxVertices: () => number;
  getAttributes: () => VertexAttributes;
  setVertices: (arg0: number[], arg1: number, arg2: number) => void;
  updateVertices: (arg0: number, arg1: number[], arg2: number, arg3: number) => void;
  bind: (arg0: MeshShader, arg1?: number[] | null) => void;
  unbind: (arg0: MeshShader, arg1?: number[] | null) => void;
}

export interface InstanceData {
  dispose: () => void;
  invalidate: () => void;
  getBuffer: (arg0?: boolean) => any;
  getNumInstances: () => number;
  getNumMaxInstances: () => number;
  getAttributes: () => VertexAttributes;
  setInstanceData: ((arg0: number[], arg1: number, arg2: number) => void) &
    ((arg0: any, arg1: number) => void);
  updateInstanceData: (
    arg0: number,
    arg1: number[] | any,
    arg2: number,
    arg3: number
  ) => void;
  bind: (arg0: MeshShader, arg1?: number[] | null) => void;
  unbind: (arg0: MeshShader, arg1?: number[] | null) => void;
}

export interface Validator {
  validate: (arg0: unknown, arg1: number, arg2: Renderable | null) => boolean;
}

export interface JsonOutput {
  object: (arg0?: string) => any;
  array: (arg0?: string) => any;
  name: (arg0: string) => any;
  set: (arg0: string, arg1: unknown) => any;
  value: (arg0: unknown) => any;
  valueFloat: (arg0: number) => any;
  valueDouble: (arg0: number) => any;
  valueLong: (arg0: number | bigint) => any;
  setLong: (arg0: string, arg1: number | bigint) => any;
  setFloat: (arg0: string, arg1: number) => any;
  setDouble: (arg0: string, arg1: number) => any;
  json: ((arg0: string) => any) & ((arg0: string, arg1: string) => any);
  pop: () => any;
  setQuoteLongValues: (arg0: boolean) => void;
  setOutputType: (arg0: {
    quoteName: (arg0: string) => string;
    quoteValue: (arg0: unknown) => string;
  }) => void;
}

export interface NodeRotation {
  x: number;
  y: number;
  z: number;
  w: number;
  set: (arg0: number, arg1: number, arg2: number, arg3: number) => NodeRotation;
}

export interface DirectionalSource {
  readonly color: any;
  readonly direction: LightVector;
}

export interface PointSource {
  readonly color: any;
  readonly position: any;
  intensity: number;
}

export interface SpotSource {
  readonly color: any;
  readonly position: any;
  intensity: number;
  readonly direction: LightVector;
  cutoffAngle: number;
  exponent: number;
}

export interface ElementAttributes {
  size: number;
  get: (arg0: string) => string | null;
  put: (arg0: string, arg1: string) => string | null;
  containsKey: (arg0: string) => boolean;
  remove: (arg0: string) => string | null;
  clear: () => void;
}

export interface TransformDrawable {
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
  setMinSize: (arg0: number, arg1: number) => void;
  setPadding: ((arg0: number | Drawable) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  draw: ((
    arg0: unknown,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void) &
    ((
      arg0: unknown,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void);
}

export interface DrawableColor {
  r: number;
  g: number;
  b: number;
  a: number;
  toFloatBits: () => number;
}

export interface DrawableBase {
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
  setMinSize: (arg0: number, arg1: number) => void;
  setPadding: ((arg0: number | Drawable) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  draw: ((
    arg0: unknown,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void) &
    ((
      arg0: unknown,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void);
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  toString: () => string;
}

export declare const PerformanceCounters: { new (): PerformanceCounters };
export declare const TextureRegionDrawable: {
  new (): TextureRegionDrawable;
  new (
    arg0: TextureRegionDrawable | RegionSource | DrawableTexture | null
  ): TextureRegionDrawable;
};
export declare const TiledDrawable: {
  new (arg0?: RegionSource | TextureRegionDrawable | TiledDrawable): TiledDrawable;
  draw: (
    arg0: unknown,
    arg1: RegionSource,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number
  ) => void;
};
export declare const SpriteDrawable: {
  new (): SpriteDrawable;
  new (arg0: SpriteDrawable | SpriteSource): SpriteDrawable;
};
export declare const NinePatchDrawable: {
  new (): NinePatchDrawable;
  new (arg0: NinePatchDrawable | PatchSource | null): NinePatchDrawable;
};
export declare const BaseDrawable: BaseDrawableConstructor;
export declare const TransformDrawable: object;
export declare const Drawable: object;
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
export declare const BitmapFontData: {
  new (): BitmapFontData;
  new (arg0: any, arg1: boolean): BitmapFontData;
};
export declare const GlyphRun: { new (): GlyphRun };
export declare const GlyphLayout: {
  new (): GlyphLayout;
  new (arg0: BitmapFont, arg1: string): GlyphLayout;
  new (
    arg0: BitmapFont,
    arg1: string,
    arg2: any,
    arg3: number,
    arg4: number,
    arg5: boolean
  ): GlyphLayout;
  new (
    arg0: BitmapFont,
    arg1: string,
    arg2: number,
    arg3: number,
    arg4: any,
    arg5: number,
    arg6: number,
    arg7: boolean,
    arg8: string | null
  ): GlyphLayout;
};
export declare const BitmapFontCache: {
  new (arg0: BitmapFont, arg1?: boolean): BitmapFontCache;
};
export declare const DistanceFieldFont: {
  new (
    arg0: BitmapFontData,
    arg1: FontRegion | ReadonlyFontPages | null,
    arg2: boolean
  ): DistanceFieldFont;
  new (arg0: any, arg1?: boolean): DistanceFieldFont;
  new (arg0: any, arg1: FontRegion | null, arg2?: boolean): DistanceFieldFont;
  new (arg0: any, arg1: any, arg2: boolean, arg3?: boolean): DistanceFieldFont;
  createDistanceFieldShader: () => any;
};
export declare const BitmapFont: {
  new (
    arg0: BitmapFontData,
    arg1: FontRegion | ReadonlyFontPages | null,
    arg2: boolean
  ): BitmapFont;
  new (arg0?: boolean): BitmapFont;
  new (arg0: any, arg1?: boolean): BitmapFont;
  new (arg0: any, arg1: FontRegion | null, arg2?: boolean): BitmapFont;
  new (arg0: any, arg1: any, arg2: boolean, arg3?: boolean): BitmapFont;
};
export declare const Colors: {
  getColors: () => any;
  get: (arg0: string) => any | null;
  put: (arg0: string, arg1: any | null) => any | null;
  reset: () => void;
};
export declare const Glyph: GlyphConstructor;
export declare const VertexAttribute: VertexAttributeConstructor;
export declare const Config: {
  new (): Config;
  new (arg0: string | null, arg1: string | null): Config;
};
export declare const PrettyPrintSettings: { new (): PrettyPrintSettings };
export declare const BufferFormat: {
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: boolean
  ): BufferFormat;
};
export declare const Resolution: {
  new (arg0: number, arg1: number, arg2: string): Resolution;
};
export declare const Bounds: {
  new (): Bounds;
  new (arg0: number, arg1: number, arg2: number, arg3: number): Bounds;
};
export declare const Region: { new (): Region };
export declare const Page: { new (): Page };
export declare const SaveParameters: { new (): SaveParameters };
export declare const Parameters: { new (): Parameters };
export declare const PolygonRegionParameters: { new (): PolygonRegionParameters };
export declare const SkinParameter: {
  new (): SkinParameter;
  new (arg0: AssetResources): SkinParameter;
  new (arg0: string | null, arg1?: AssetResources | null): SkinParameter;
};
export declare const ObjLoaderParameters: { new (arg0?: boolean): ObjLoaderParameters };
export declare const ModelParameters: { new (): ModelParameters };
export declare const ShaderProgramParameter: { new (): ShaderProgramParameter };
export declare const ParticleEffectParameter: { new (): ParticleEffectParameter };
export declare const TextureAtlasParameter: {
  new (arg0?: boolean): TextureAtlasParameter;
};
export declare const BitmapFontParameter: { new (): BitmapFontParameter };
export declare const CubemapParameter: { new (): CubemapParameter };
export declare const TextureParameter: { new (): TextureParameter };
export declare const VertexAttributes: {
  new (...arg0: VertexAttribute[]): VertexAttributes;
  new (arg0: VertexAttribute[]): VertexAttributes;
};
export declare const JsonString: { new (arg0?: number): JsonString };
export declare const JsonWriter: { new (arg0: JsonSink): JsonWriter };
export declare const CharMap: { new (arg0: number, arg1: number): CharMap };
export declare const Base64Coder: {
  readonly regularMap: CharMap;
  readonly urlsafeMap: CharMap;
  encodeString: (arg0: string, arg1?: boolean) => string;
  decodeString: (arg0: string, arg1?: boolean) => string;
  encode: ((arg0: number[], arg1?: number | number[] | CharMap) => number[]) &
    ((
      arg0: number[],
      arg1: number,
      arg2: number,
      arg3: number[] | CharMap
    ) => number[]);
  decode: ((arg0: string | number[], arg1?: CharMap | number[]) => number[]) &
    ((
      arg0: number[],
      arg1: number,
      arg2: number,
      arg3: number[] | CharMap
    ) => number[]);
  encodeLines: ((arg0: number[]) => string) &
    ((
      arg0: number[],
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: string,
      arg5: CharMap | number[]
    ) => string);
  decodeLines: (arg0: string, arg1?: number[] | CharMap) => number[];
};
export declare const Disposable: object;
export declare const InputEventQueue: { new (): InputEventQueue };
export declare const InputMultiplexer: {
  new (...arg0: InputProcessor[]): InputMultiplexer;
  new (arg0: InputProcessor[]): InputMultiplexer;
};
export declare const InputAdapter: { new (): InputAdapter };
export declare const BaseLight: {};
export declare const InputProcessor: {};
export declare const HttpRequestBuilder: {
  new (): HttpRequestBuilder;
  baseUrl: string;
  defaultTimeout: number;
  json: any;
};
export declare const HttpParametersUtils: {
  defaultEncoding: string;
  nameValueSeparator: string;
  parameterSeparator: string;
  convertHttpParameters: (arg0: unknown) => string;
};
export declare const HttpRequest: { new (arg0?: string): HttpRequest };
export declare const NativeInputConfiguration: { new (): NativeInputConfiguration };
export declare const TextInputWrapper: object;
export declare const NativeInputCloseCallback: object;
export declare const InputStringValidator: object;
export declare const PropertiesUtils: {
  load: (arg0: unknown, arg1: unknown) => void;
  store: (arg0: unknown, arg1: unknown, arg2?: string | null) => void;
};
export declare const UBJsonWriter: { new (arg0: unknown): UBJsonWriter };
export declare const UBJsonReader: { new (): UBJsonReader };
export declare const XmlWriter: { new (arg0: XmlTarget): XmlWriter };
export declare const XmlReader: { new (): XmlReader };
export declare const Element: { new (arg0: string, arg1: Element | null): Element };
export declare const Processor: { readonly prototype: JsonProcessor };
export declare const JsonMatcher: {
  new (...arg0: string[]): JsonMatcher;
  new (arg0: string[]): JsonMatcher;
};
export declare const JsonSkimmer: { new (): JsonSkimmer };
export declare const JsonToken: { readonly prototype: JsonToken };
export declare const JsonReader: { new (): JsonReader };
export declare const BaseJsonReader: { readonly prototype: BaseJsonReader };
export declare const JsonIterator: { new (arg0: JsonValue): JsonIterator };
export declare const JsonValue: {
  new (arg0: JsonValue | AssetEnum | string | null | boolean | number): JsonValue;
  new (arg0: number, arg1: string | null): JsonValue;
  ofDouble: (arg0: number, arg1?: string | null) => JsonValue;
};
export declare const ModelInstance: {
  new (arg0: Model): ModelInstance;
  new (arg0: Model, arg1: WorldMatrix | null): ModelInstance;
  new (arg0: Model, arg1: LightVector): ModelInstance;
  new (arg0: Model, arg1: number, arg2: number, arg3: number): ModelInstance;
  new (arg0: Model, arg1: string[]): ModelInstance;
  new (arg0: Model, ...arg1: string[]): ModelInstance;
  new (arg0: Model, arg1: any): ModelInstance;
  new (arg0: Model, arg1: WorldMatrix | null, arg2: string[]): ModelInstance;
  new (arg0: Model, arg1: WorldMatrix | null, ...arg2: string[]): ModelInstance;
  new (arg0: Model, arg1: WorldMatrix | null, arg2: any, arg3?: boolean): ModelInstance;
  new (arg0: ModelInstance, arg1?: WorldMatrix | null, arg2?: boolean): ModelInstance;
  new (arg0: Model, arg1: string, arg2: boolean): ModelInstance;
  new (arg0: Model, arg1: string, arg2: boolean, arg3: boolean): ModelInstance;
  new (
    arg0: Model,
    arg1: string,
    arg2: boolean,
    arg3: boolean,
    arg4: boolean
  ): ModelInstance;
  new (
    arg0: Model,
    arg1: WorldMatrix | null,
    arg2: string,
    arg3: boolean
  ): ModelInstance;
  new (
    arg0: Model,
    arg1: WorldMatrix | null,
    arg2: string,
    arg3: boolean,
    arg4: boolean
  ): ModelInstance;
  new (
    arg0: Model,
    arg1: WorldMatrix | null,
    arg2: string,
    arg3: boolean,
    arg4: boolean,
    arg5: boolean,
    arg6?: boolean
  ): ModelInstance;
  defaultShareKeyframes: boolean;
};
export declare const Model: { new (): Model; new (arg0: ModelData, arg1?: any): Model };
export declare const Node: {
  new (): Node;
  getNode: (arg0: any, arg1: string, arg2: boolean, arg3: boolean) => Node | null;
};
export declare const VertexInfo: { new (): VertexInfo };
export declare const CapsuleShapeBuilder: {
  new (): object;
  build: (arg0: MeshPartBuilder, arg1: number, arg2: number, arg3: number) => void;
};
export declare const ArrowShapeBuilder: {
  new (): object;
  build: (
    arg0: MeshPartBuilder,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number
  ) => void;
};
export declare const ConeShapeBuilder: {
  new (): object;
  build: ((
    arg0: MeshPartBuilder,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: boolean
    ) => void);
};
export declare const CylinderShapeBuilder: {
  new (): object;
  build: ((
    arg0: MeshPartBuilder,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: boolean
    ) => void);
};
export declare const EllipseShapeBuilder: {
  new (): object;
  build: ((
    arg0: MeshPartBuilder,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: number,
    arg10: number,
    arg11: number
  ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector,
      arg5: LightVector,
      arg6: LightVector
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: LightVector,
      arg4: LightVector,
      arg5: LightVector,
      arg6: LightVector,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number,
      arg16: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: LightVector,
      arg5: LightVector
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: LightVector,
      arg5: LightVector,
      arg6: LightVector,
      arg7: LightVector
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: LightVector,
      arg5: LightVector,
      arg6: number,
      arg7: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: LightVector,
      arg5: LightVector,
      arg6: LightVector,
      arg7: LightVector,
      arg8: number,
      arg9: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number,
      arg16: number,
      arg17: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: LightVector,
      arg7: LightVector
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number,
      arg16: number,
      arg17: number,
      arg18: number,
      arg19: number
    ) => void);
};
export declare const SphereShapeBuilder: {
  new (): object;
  build: ((
    arg0: MeshPartBuilder,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: WorldMatrix,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: WorldMatrix,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number
    ) => void);
};
export declare const BoxShapeBuilder: {
  new (): object;
  build: ((
    arg0: MeshPartBuilder,
    arg1: LightVector,
    arg2: LightVector,
    arg3: LightVector,
    arg4: LightVector,
    arg5: LightVector,
    arg6: LightVector,
    arg7: LightVector,
    arg8: LightVector
  ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: VertexInfo,
      arg2: VertexInfo,
      arg3: VertexInfo,
      arg4: VertexInfo,
      arg5: VertexInfo,
      arg6: VertexInfo,
      arg7: VertexInfo,
      arg8: VertexInfo
    ) => void) &
    ((arg0: MeshPartBuilder, arg1: WorldMatrix) => void) &
    ((arg0: MeshPartBuilder, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((arg0: MeshPartBuilder, arg1: BuilderBounds) => void);
};
export declare const PatchShapeBuilder: {
  new (): object;
  build: ((
    arg0: MeshPartBuilder,
    arg1: VertexInfo,
    arg2: VertexInfo,
    arg3: VertexInfo,
    arg4: VertexInfo,
    arg5: number,
    arg6: number
  ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: LightVector,
      arg2: LightVector,
      arg3: LightVector,
      arg4: LightVector,
      arg5: LightVector,
      arg6: number,
      arg7: number
    ) => void) &
    ((
      arg0: MeshPartBuilder,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: number,
      arg11: number,
      arg12: number,
      arg13: number,
      arg14: number,
      arg15: number,
      arg16: number,
      arg17: number
    ) => void);
};
export declare const IndexBufferObjectSubData: {
  new (arg0: number): IndexBufferObjectSubData;
  new (arg0: boolean, arg1: number): IndexBufferObjectSubData;
};
export declare const IndexBufferObject: {
  new (arg0: number): IndexBufferObject;
  new (arg0: boolean, arg1: number | any): IndexBufferObject;
};
export declare const IndexArray: { new (arg0: number): IndexArray };
export declare const InstanceBufferObjectSubData: {
  new (
    arg0: boolean,
    arg1: number,
    arg2: VertexAttributes | VertexAttribute[]
  ): InstanceBufferObjectSubData;
  new (
    arg0: boolean,
    arg1: number,
    ...arg2: VertexAttribute[]
  ): InstanceBufferObjectSubData;
};
export declare const InstanceBufferObject: {
  new (
    arg0: boolean,
    arg1: number,
    arg2: VertexAttributes | VertexAttribute[]
  ): InstanceBufferObject;
  new (arg0: boolean, arg1: number, ...arg2: VertexAttribute[]): InstanceBufferObject;
};
export declare const VertexBufferObjectWithVAO: {
  new (
    arg0: boolean,
    arg1: number | any,
    arg2: VertexAttributes | VertexAttribute[]
  ): VertexBufferObjectWithVAO;
  new (
    arg0: boolean,
    arg1: number,
    ...arg2: VertexAttribute[]
  ): VertexBufferObjectWithVAO;
};
export declare const VertexBufferObjectSubData: {
  new (
    arg0: boolean,
    arg1: number,
    arg2: VertexAttributes | VertexAttribute[]
  ): VertexBufferObjectSubData;
  new (
    arg0: boolean,
    arg1: number,
    ...arg2: VertexAttribute[]
  ): VertexBufferObjectSubData;
};
export declare const VertexBufferObject: {
  new (
    arg0: boolean,
    arg1: number,
    arg2: VertexAttributes | VertexAttribute[]
  ): VertexBufferObject;
  new (arg0: boolean, arg1: number, ...arg2: VertexAttribute[]): VertexBufferObject;
};
export declare const VertexArray: {
  new (arg0: number, arg1: VertexAttributes | VertexAttribute[]): VertexArray;
  new (arg0: number, ...arg1: VertexAttribute[]): VertexArray;
};
export declare const InstanceData: object;
export declare const IndexData: object;
export declare const VertexData: object;
export declare const MeshBuilder: {
  new (): MeshBuilder;
  readonly MAX_VERTICES: number;
  readonly MAX_INDEX: number;
  createAttributes: (arg0: number) => VertexAttributes;
};
export declare const Mesh: {
  new (
    arg0: boolean,
    arg1: number,
    arg2: number,
    arg3: VertexAttributes | VertexAttribute[]
  ): Mesh;
  new (arg0: boolean, arg1: number, arg2: number, ...arg3: VertexAttribute[]): Mesh;
  new (
    arg0: boolean,
    arg1: boolean,
    arg2: number,
    arg3: number,
    arg4: VertexAttributes | VertexAttribute[]
  ): Mesh;
  new (
    arg0: unknown,
    arg1: boolean,
    arg2: number,
    arg3: number,
    arg4: VertexAttributes | VertexAttribute[]
  ): Mesh;
  new (
    arg0: unknown,
    arg1: boolean,
    arg2: number,
    arg3: number,
    ...arg4: VertexAttribute[]
  ): Mesh;
  invalidateAllMeshes: (arg0: unknown) => void;
  transform: (
    arg0: WorldMatrix,
    arg1: number[],
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number
  ) => void;
  transformUV: (
    arg0: MeshMatrix,
    arg1: number[],
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => void;
  getManagedStatus: () => string;
  clearAllMeshes: (arg0: unknown) => void;
};
export declare const MeshPartBuilder: object;
export declare const Renderable: { new (): Renderable };
export declare const NodePart: {
  new (): NodePart;
  new (arg0: MeshPart | null, arg1: Material | null): NodePart;
};
export declare const Animation: { new (): Animation };
export declare const NodeKeyframe: { new <T>(arg0: number, arg1: T): NodeKeyframe<T> };
export declare const NodeAnimation: { new (): NodeAnimation };
export declare const MeshPart: {
  new (arg0?: MeshPart): MeshPart;
  new (
    arg0: string | null,
    arg1: unknown,
    arg2: number,
    arg3: number,
    arg4: number
  ): MeshPart;
};
export declare const Environment: { new (): Environment };
export declare const Material: {
  new (): Material;
  new (arg0: string): Material;
  new (arg0: Attribute[] | any | Material): Material;
  new (arg0: string, arg1: Attribute[] | any | Material): Material;
  new (...arg0: Attribute[]): Material;
  new (arg0: string, ...arg1: Attribute[]): Material;
};
export declare const Attributes: { new (): Attributes };
export declare const Inputs: {
  new (): Inputs;
  readonly projTrans: Uniform;
  readonly viewTrans: Uniform;
  readonly projViewTrans: Uniform;
  readonly cameraPosition: Uniform;
  readonly cameraDirection: Uniform;
  readonly cameraUp: Uniform;
  readonly cameraNearFar: Uniform;
  readonly worldTrans: Uniform;
  readonly viewWorldTrans: Uniform;
  readonly projViewWorldTrans: Uniform;
  readonly normalMatrix: Uniform;
  readonly bones: Uniform;
  readonly shininess: Uniform;
  readonly opacity: Uniform;
  readonly diffuseColor: Uniform;
  readonly diffuseTexture: Uniform;
  readonly diffuseUVTransform: Uniform;
  readonly specularColor: Uniform;
  readonly specularTexture: Uniform;
  readonly specularUVTransform: Uniform;
  readonly emissiveColor: Uniform;
  readonly emissiveTexture: Uniform;
  readonly emissiveUVTransform: Uniform;
  readonly reflectionColor: Uniform;
  readonly reflectionTexture: Uniform;
  readonly reflectionUVTransform: Uniform;
  readonly normalTexture: Uniform;
  readonly normalUVTransform: Uniform;
  readonly ambientTexture: Uniform;
  readonly ambientUVTransform: Uniform;
  readonly alphaTest: Uniform;
  readonly ambientCube: Uniform;
  readonly dirLights: Uniform;
  readonly pointLights: Uniform;
  readonly spotLights: Uniform;
  readonly environmentCubemap: Uniform;
};
export declare const Uniform: {
  new (arg0: string | null): Uniform;
  new (arg0: string | null, arg1: number): Uniform;
  new (arg0: string | null, arg1: number, arg2: number): Uniform;
  new (arg0: string | null, arg1: number, arg2: number, arg3: number): Uniform;
};
export declare const Validator: object;
export declare const CubemapAttribute: {
  new (arg0: CubemapAttribute): CubemapAttribute;
  new (
    arg0: number,
    arg1?: TextureDescriptor | MaterialTexture | null
  ): CubemapAttribute;
  is: (arg0: number) => boolean;
  readonly EnvironmentMap: number;
  readonly EnvironmentMapAlias: string;
};
export declare const TextureAttribute: {
  new (arg0: TextureAttribute): TextureAttribute;
  new (
    arg0: number,
    arg1?: TextureDescriptor | MaterialTexture | MaterialRegion | null
  ): TextureAttribute;
  new (
    arg0: number,
    arg1: TextureDescriptor,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6?: number
  ): TextureAttribute;
  is: (arg0: number) => boolean;
  readonly Diffuse: number;
  readonly DiffuseAlias: string;
  createDiffuse: (arg0: MaterialTexture | MaterialRegion | null) => TextureAttribute;
  readonly Specular: number;
  readonly SpecularAlias: string;
  createSpecular: (arg0: MaterialTexture | MaterialRegion | null) => TextureAttribute;
  readonly Bump: number;
  readonly BumpAlias: string;
  createBump: (arg0: MaterialTexture | MaterialRegion | null) => TextureAttribute;
  readonly Normal: number;
  readonly NormalAlias: string;
  createNormal: (arg0: MaterialTexture | MaterialRegion | null) => TextureAttribute;
  readonly Ambient: number;
  readonly AmbientAlias: string;
  createAmbient: (arg0: MaterialTexture | MaterialRegion | null) => TextureAttribute;
  readonly Emissive: number;
  readonly EmissiveAlias: string;
  createEmissive: (arg0: MaterialTexture | MaterialRegion | null) => TextureAttribute;
  readonly Reflection: number;
  readonly ReflectionAlias: string;
  createReflection: (arg0: MaterialTexture | MaterialRegion | null) => TextureAttribute;
};
export declare const SpotLightsAttribute: {
  new (arg0: SpotLightsAttribute): SpotLightsAttribute;
  new (): SpotLightsAttribute;
  is: (arg0: number) => boolean;
  readonly Type: number;
  readonly Alias: string;
};
export declare const PointLightsAttribute: {
  new (arg0: PointLightsAttribute): PointLightsAttribute;
  new (): PointLightsAttribute;
  is: (arg0: number) => boolean;
  readonly Type: number;
  readonly Alias: string;
};
export declare const DirectionalLightsAttribute: {
  new (arg0: DirectionalLightsAttribute): DirectionalLightsAttribute;
  new (): DirectionalLightsAttribute;
  is: (arg0: number) => boolean;
  readonly Type: number;
  readonly Alias: string;
};
export declare const TextureDescriptor: {
  new <T>(arg0?: MaterialTexture | null): TextureDescriptor<T>;
  new <T>(
    arg0: MaterialTexture | null,
    arg1: TextureSetting | null,
    arg2: TextureSetting | null,
    arg3: TextureSetting | null,
    arg4: TextureSetting | null
  ): TextureDescriptor<T>;
};
export declare const DepthTestAttribute: {
  new (): DepthTestAttribute;
  new (arg0: boolean): DepthTestAttribute;
  new (arg0: number, arg1?: boolean): DepthTestAttribute;
  new (arg0: DepthTestAttribute): DepthTestAttribute;
  new (arg0: number, arg1: number, arg2: number, arg3?: boolean): DepthTestAttribute;
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: boolean
  ): DepthTestAttribute;
  readonly Type: number;
  readonly Alias: string;
  is: (arg0: number) => boolean;
};
export declare const BlendingAttribute: {
  new (): BlendingAttribute;
  new (arg0: number): BlendingAttribute;
  new (arg0: BlendingAttribute | null): BlendingAttribute;
  new (arg0: boolean, arg1: number): BlendingAttribute;
  new (arg0: number, arg1: number, arg2?: number): BlendingAttribute;
  new (arg0: boolean, arg1: number, arg2: number, arg3: number): BlendingAttribute;
  readonly Type: number;
  readonly Alias: string;
  is: (arg0: number) => boolean;
};
export declare const IntAttribute: {
  new (arg0: number, arg1?: number): IntAttribute;
  readonly CullFace: number;
  readonly CullFaceAlias: string;
  createCullFace: (arg0: number) => IntAttribute;
};
export declare const FloatAttribute: {
  new (arg0: number, arg1?: number): FloatAttribute;
  readonly Shininess: number;
  readonly ShininessAlias: string;
  createShininess: (arg0: number) => FloatAttribute;
  readonly AlphaTest: number;
  readonly AlphaTestAlias: string;
  createAlphaTest: (arg0: number) => FloatAttribute;
};
export declare const ColorAttribute: {
  new (arg0: number): ColorAttribute;
  new (arg0: number, arg1: any | null): ColorAttribute;
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ): ColorAttribute;
  new (arg0: ColorAttribute): ColorAttribute;
  is: (arg0: number) => boolean;
  readonly Diffuse: number;
  readonly DiffuseAlias: string;
  createDiffuse: ((arg0: any | null) => ColorAttribute) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => ColorAttribute);
  readonly Specular: number;
  readonly SpecularAlias: string;
  createSpecular: ((arg0: any | null) => ColorAttribute) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => ColorAttribute);
  readonly Ambient: number;
  readonly AmbientAlias: string;
  createAmbient: ((arg0: any | null) => ColorAttribute) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => ColorAttribute);
  readonly Emissive: number;
  readonly EmissiveAlias: string;
  createEmissive: ((arg0: any | null) => ColorAttribute) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => ColorAttribute);
  readonly Reflection: number;
  readonly ReflectionAlias: string;
  createReflection: ((arg0: any | null) => ColorAttribute) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => ColorAttribute);
  readonly AmbientLight: number;
  readonly AmbientLightAlias: string;
  createAmbientLight: ((arg0: any | null) => ColorAttribute) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => ColorAttribute);
  readonly Fog: number;
  readonly FogAlias: string;
  createFog: ((arg0: any | null) => ColorAttribute) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => ColorAttribute);
};
export declare const Attribute: {
  new (arg0: number): Attribute;
  register: (arg0: string) => number;
  getAttributeType: (arg0: string) => number;
  getAttributeAlias: (arg0: number) => string | null;
};
export declare const SpawnShapeValue: { new (): SpawnShapeValue };
export declare const GradientColorValue: { new (): GradientColorValue };
export declare const IndependentScaledNumericValue: {
  new (): IndependentScaledNumericValue;
};
export declare const ScaledNumericValue: { new (): ScaledNumericValue };
export declare const RangedNumericValue: { new (): RangedNumericValue };
export declare const NumericValue: { new (): NumericValue };
export declare const ParticleValue: { new (): ParticleValue };
export declare const PooledEffect: object;
export declare const ParticleEffectPool: {
  new (arg0: ParticleEffect, arg1: number, arg2: number): ParticleEffectPool;
};
export declare const ParticleEffect: { new (arg0?: ParticleEffect): ParticleEffect };
export declare const Particle: { new (arg0: any): any };
export declare const ParticleEmitter: {
  new (arg0?: ParticleEmitter | LineReader): ParticleEmitter;
};
