// Generated from the ZX01 image descriptor table.
export interface FrameOrder {
  name: () => string;
  ordinal: () => number;
}

export type Animation<T> = {
  getKeyFrame: (arg0: number, arg1?: boolean) => T;
  getKeyFrameIndex: (arg0: number) => number;
  getKeyFrames: () => T[];
  getPlayMode: () => PlayMode;
  setPlayMode: (arg0: FrameOrder) => void;
  isAnimationFinished: (arg0: number) => boolean;
  setFrameDuration: (arg0: number) => void;
  getFrameDuration: () => number;
  getAnimationDuration: () => number;
};
export type PlayMode = EnumValue;

export interface EnumValue {
  name: () => string;
  ordinal: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: EnumValue) => number;
  toString: () => string;
}

export type FrameSource<T> = { readonly items: T[]; readonly size: number };

export interface JustifyEnum {
  readonly None: Justify;
  readonly ParagraphBySpace: Justify;
  readonly ParagraphByGlyph: Justify;
  readonly WrappedLinesBySpace: Justify;
  readonly WrappedLinesByGlyph: Justify;
  readonly AllLinesBySpace: Justify;
  readonly AllLinesByGlyph: Justify;
  values: () => Justify[];
  valueOf: (arg0: string | null) => Justify;
}

export interface Justify {
  name: () => string;
  ordinal: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: EnumValue) => number;
  toString: () => string;
  matchChar: (arg0: number) => boolean;
  isNone: () => boolean;
  isParagraph: () => boolean;
  isWrappedLines: () => boolean;
  isAllLines: () => boolean;
  isBySpace: () => boolean;
  isByGlyph: () => boolean;
}

export interface OutputTypeEnum {
  readonly json: OutputType;
  readonly javascript: OutputType;
  readonly minimal: OutputType;
  values: () => OutputType[];
  valueOf: (arg0: string | null) => OutputType;
}

export interface OutputType {
  name: () => string;
  ordinal: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: EnumValue) => number;
  toString: () => string;
  quoteName: (arg0: string) => string;
  quoteValue: (arg0: unknown) => string;
}

export interface ValueTypeEnum {
  readonly object: EnumValue;
  readonly array: EnumValue;
  readonly stringValue: EnumValue;
  readonly doubleValue: EnumValue;
  readonly longValue: EnumValue;
  readonly booleanValue: EnumValue;
  readonly nullValue: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface TokenTypeEnum {
  readonly nullValue: EnumValue;
  readonly trueValue: EnumValue;
  readonly falseValue: EnumValue;
  readonly other: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface DebugEnum {
  readonly none: EnumValue;
  readonly all: EnumValue;
  readonly table: EnumValue;
  readonly cell: EnumValue;
  readonly actor: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface TouchableEnum {
  readonly enabled: EnumValue;
  readonly disabled: EnumValue;
  readonly childrenOnly: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface PlaneSideEnum {
  readonly OnPlane: EnumValue;
  readonly Back: EnumValue;
  readonly Front: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface TiledMapTile {
  getProperties: () => MapProperties;
  getObjects: () => MapObjects;
  getId: () => number;
  setId: (arg0: number) => void;
  getOffsetX: () => number;
  getOffsetY: () => number;
  setOffsetX: (arg0: number) => void;
  setOffsetY: (arg0: number) => void;
  getBlendMode: () => BlendMode | null;
  setBlendMode: (arg0: BlendMode | null) => void;
  getTextureRegion: () => TextureRegion | null;
  setTextureRegion: (arg0: TextureRegion | null) => void;
}

export interface MapProperties {
  containsKey: (arg0: string) => boolean;
  get: ((arg0: string) => any) &
    ((arg0: string, arg1: unknown) => any) &
    ((arg0: string, arg1: any, arg2: unknown) => any);
  put: (arg0: string, arg1: any) => void;
  putAll: (arg0: MapProperties) => void;
  remove: (arg0: string) => void;
  clear: () => void;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  toString: () => string;
  getKeys: () => MapCursor<string>;
  getValues: () => MapCursor<any>;
}

export interface MapObjects {
  get: (arg0: number | string) => MapObject | null;
  getIndex: (arg0: MapObject | string) => number;
  getByType: <T extends MapObject>(
    arg0: MapClass<T> | JavaMapClass | null,
    arg1?: any | null
  ) => any;
  add: (arg0: MapObject | null) => void;
  remove: (arg0: MapObject | number | null) => void;
  getCount: () => number;
  iterator: () => MapCursor<MapObject | null>;
}

export interface MapObject {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: MapTint | null) => void;
  getProperties: () => MapProperties;
}

export interface MapTint {
  r: number;
  g: number;
  b: number;
  a: number;
  set: ((arg0: MapTint) => MapTint) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => MapTint);
  cpy: () => MapTint;
}

export interface JavaMapClass {
  isInstance: (arg0: unknown) => boolean;
  getName: () => string;
}

export interface TextureRegion {
  getRegionX: () => number;
  getRegionY: () => number;
  setRegionX: (arg0: number) => void;
  setRegionY: (arg0: number) => void;
  setRegionWidth: (arg0: number) => void;
  setRegionHeight: (arg0: number) => void;
  setRegion: ((arg0: RegionTexture | TextureRegion) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: TextureRegion,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => void);
  setRegionFloat: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  scroll: (arg0: number, arg1: number) => void;
  split: (arg0: number, arg1: number) => TextureRegion[][];
  getTexture: () => any;
  setTexture: (arg0: RegionTexture | null) => void;
  getU: () => number;
  getV: () => number;
  getU2: () => number;
  getV2: () => number;
  setU: (arg0: number) => void;
  setV: (arg0: number) => void;
  setU2: (arg0: number) => void;
  setV2: (arg0: number) => void;
  getRegionWidth: () => number;
  getRegionHeight: () => number;
  flip: (arg0: boolean, arg1: boolean) => void;
  isFlipX: () => boolean;
  isFlipY: () => boolean;
}

export interface TiledMapTileMapObject {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: MapTint | null) => void;
  getProperties: () => MapProperties;
  getX: () => number;
  setX: (arg0: number) => void;
  getY: () => number;
  setY: (arg0: number) => void;
  getOriginX: () => number;
  setOriginX: (arg0: number) => void;
  getOriginY: () => number;
  setOriginY: (arg0: number) => void;
  getScaleX: () => number;
  setScaleX: (arg0: number) => void;
  getScaleY: () => number;
  setScaleY: (arg0: number) => void;
  getRotation: () => number;
  setRotation: (arg0: number) => void;
  getTextureRegion: () => TextureRegion | null;
  setTextureRegion: (arg0: TextureRegion | null) => void;
  getTile: () => TiledMapTile | null;
  setTile: (arg0: TiledMapTile | null) => void;
  isFlipHorizontally: () => boolean;
  setFlipHorizontally: (arg0: boolean) => void;
  isFlipVertically: () => boolean;
  setFlipVertically: (arg0: boolean) => void;
}

export interface RegionTexture {
  getWidth: () => number;
  getHeight: () => number;
  dispose: () => void;
}

export type BlendMode = EnumValue;
export type MapCursor<T> = {
  hasNext: () => boolean;
  next: () => T;
  remove: () => void;
};
export type MapClass<T> = { new (...arg0: any[]): T };

export interface TiledMapImageLayer {
  getProperties: () => MapProperties;
  getObjects: () => MapObjects;
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getParent: () => MapLayer | null;
  setParent: (arg0: MapLayer | null) => void;
  getTintColor: () => any;
  setTintColor: (arg0: MapTint) => void;
  getCombinedTintColor: () => any;
  getOffsetX: () => number;
  setOffsetX: (arg0: number) => void;
  getOffsetY: () => number;
  setOffsetY: (arg0: number) => void;
  getRenderOffsetX: () => number;
  getRenderOffsetY: () => number;
  invalidateRenderOffset: () => void;
  getParallaxX: () => number;
  setParallaxX: (arg0: number) => void;
  getParallaxY: () => number;
  setParallaxY: (arg0: number) => void;
  getX: () => number;
  setX: (arg0: number) => void;
  getY: () => number;
  setY: (arg0: number) => void;
  isRepeatX: () => boolean;
  setRepeatX: (arg0: boolean) => void;
  isRepeatY: () => boolean;
  setRepeatY: (arg0: boolean) => void;
  getTextureRegion: () => TextureRegion | null;
  setTextureRegion: (arg0: TextureRegion | null) => void;
  supportsTransparency: () => boolean;
}

export interface MapLayer {
  getProperties: () => MapProperties;
  getObjects: () => MapObjects;
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getParent: () => MapLayer | null;
  setParent: (arg0: MapLayer | null) => void;
  getTintColor: () => any;
  setTintColor: (arg0: MapTint) => void;
  getCombinedTintColor: () => any;
  getOffsetX: () => number;
  setOffsetX: (arg0: number) => void;
  getOffsetY: () => number;
  setOffsetY: (arg0: number) => void;
  getRenderOffsetX: () => number;
  getRenderOffsetY: () => number;
  invalidateRenderOffset: () => void;
  getParallaxX: () => number;
  setParallaxX: (arg0: number) => void;
  getParallaxY: () => number;
  setParallaxY: (arg0: number) => void;
}

export interface StaticTiledMapTileConstructor {
  new (arg0: TextureRegion | StaticTiledMapTile | null): StaticTiledMapTile;
}

export interface StaticTiledMapTile {
  getProperties: () => MapProperties;
  getObjects: () => MapObjects;
  getId: () => number;
  setId: (arg0: number) => void;
  getOffsetX: () => number;
  getOffsetY: () => number;
  setOffsetX: (arg0: number) => void;
  setOffsetY: (arg0: number) => void;
  getBlendMode: () => BlendMode | null;
  setBlendMode: (arg0: BlendMode | null) => void;
  getTextureRegion: () => TextureRegion | null;
  setTextureRegion: (arg0: TextureRegion | null) => void;
}

export interface Sprite {
  getRegionX: () => number;
  getRegionY: () => number;
  setRegionX: (arg0: number) => void;
  setRegionY: (arg0: number) => void;
  setRegionWidth: (arg0: number) => void;
  setRegionHeight: (arg0: number) => void;
  setRegion: ((arg0: RegionTexture | TextureRegion) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: TextureRegion,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => void);
  setRegionFloat: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  scroll: (arg0: number, arg1: number) => void;
  split: (arg0: number, arg1: number) => TextureRegion[][];
  getTexture: () => any;
  setTexture: (arg0: RegionTexture | null) => void;
  getU: () => number;
  getV: () => number;
  getU2: () => number;
  getV2: () => number;
  setU: (arg0: number) => void;
  setV: (arg0: number) => void;
  setU2: (arg0: number) => void;
  setV2: (arg0: number) => void;
  getRegionWidth: () => number;
  getRegionHeight: () => number;
  flip: (arg0: boolean, arg1: boolean) => void;
  isFlipX: () => boolean;
  isFlipY: () => boolean;
  draw: (arg0: VertexBatch, arg1?: number) => void;
  getX: () => number;
  getY: () => number;
  getWidth: () => number;
  getHeight: () => number;
  getOriginX: () => number;
  getOriginY: () => number;
  getRotation: () => number;
  getScaleX: () => number;
  getScaleY: () => number;
  getColor: () => any;
  getPackedColor: () => number;
  getVertices: () => number[];
  getBoundingRectangle: () => any;
  set: (arg0: Sprite | null) => void;
  setBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  setSize: (arg0: number, arg1: number) => void;
  setPosition: (arg0: number, arg1: number) => void;
  setOriginBasedPosition: (arg0: number, arg1: number) => void;
  setCenter: (arg0: number, arg1: number) => void;
  setCenterX: (arg0: number) => void;
  setCenterY: (arg0: number) => void;
  setX: (arg0: number) => void;
  setY: (arg0: number) => void;
  translate: (arg0: number, arg1: number) => void;
  translateX: (arg0: number) => void;
  translateY: (arg0: number) => void;
  setOrigin: (arg0: number, arg1: number) => void;
  setOriginCenter: () => void;
  setRotation: (arg0: number) => void;
  rotate: (arg0: number) => void;
  setScale: (arg0: number, arg1?: number) => void;
  scale: (arg0: number) => void;
  rotate90: (arg0: boolean) => void;
  setFlip: (arg0: boolean, arg1: boolean) => void;
  setColor: ((arg0: SpriteColor) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  setAlpha: (arg0: number) => void;
  setPackedColor: (arg0: number) => void;
}

export interface SpriteColor {
  r: number;
  g: number;
  b: number;
  a: number;
  set: ((arg0: MapTint) => MapTint) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => MapTint);
  cpy: () => MapTint;
  toFloatBits: () => number;
  toString: () => string;
}

export interface VertexBatch {
  draw: (
    arg0: RegionTexture | null,
    arg1: number[],
    arg2: number,
    arg3: number
  ) => void;
}

export interface TextureRegionConstructor {
  new (): TextureRegion;
  new (arg0: RegionTexture | TextureRegion): TextureRegion;
  new (arg0: RegionTexture, arg1: number, arg2: number): TextureRegion;
  new (
    arg0: RegionTexture | TextureRegion,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ): TextureRegion;
  split: (arg0: RegionTexture, arg1: number, arg2: number) => TextureRegion[][];
  ofCoordinates: (
    arg0: RegionTexture,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => TextureRegion;
}

export interface AtlasRegion {
  getRegionX: () => number;
  getRegionY: () => number;
  setRegionX: (arg0: number) => void;
  setRegionY: (arg0: number) => void;
  setRegionWidth: (arg0: number) => void;
  setRegionHeight: (arg0: number) => void;
  setRegion: ((arg0: RegionTexture | TextureRegion) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: TextureRegion,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => void);
  setRegionFloat: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  scroll: (arg0: number, arg1: number) => void;
  split: (arg0: number, arg1: number) => TextureRegion[][];
  getTexture: () => any;
  setTexture: (arg0: RegionTexture | null) => void;
  getU: () => number;
  getV: () => number;
  getU2: () => number;
  getV2: () => number;
  setU: (arg0: number) => void;
  setV: (arg0: number) => void;
  setU2: (arg0: number) => void;
  setV2: (arg0: number) => void;
  getRegionWidth: () => number;
  getRegionHeight: () => number;
  flip: (arg0: boolean, arg1: boolean) => void;
  isFlipX: () => boolean;
  isFlipY: () => boolean;
  index: number;
  name: string | null;
  offsetX: number;
  offsetY: number;
  packedWidth: number;
  packedHeight: number;
  originalWidth: number;
  originalHeight: number;
  rotate: boolean;
  degrees: number;
  names: string[] | null;
  values: number[][] | null;
  getRotatedPackedWidth: () => number;
  getRotatedPackedHeight: () => number;
  findValue: (arg0: string) => number[] | null;
  toString: () => string;
}

export interface AtlasSprite {
  getRegionX: () => number;
  getRegionY: () => number;
  setRegionX: (arg0: number) => void;
  setRegionY: (arg0: number) => void;
  setRegionWidth: (arg0: number) => void;
  setRegionHeight: (arg0: number) => void;
  setRegion: ((arg0: RegionTexture | TextureRegion) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: TextureRegion,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => void);
  setRegionFloat: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  scroll: (arg0: number, arg1: number) => void;
  split: (arg0: number, arg1: number) => TextureRegion[][];
  getTexture: () => any;
  setTexture: (arg0: RegionTexture | null) => void;
  getU: () => number;
  getV: () => number;
  getU2: () => number;
  getV2: () => number;
  setU: (arg0: number) => void;
  setV: (arg0: number) => void;
  setU2: (arg0: number) => void;
  setV2: (arg0: number) => void;
  getRegionWidth: () => number;
  getRegionHeight: () => number;
  flip: (arg0: boolean, arg1: boolean) => void;
  isFlipX: () => boolean;
  isFlipY: () => boolean;
  draw: (arg0: VertexBatch, arg1?: number) => void;
  getX: () => number;
  getY: () => number;
  getWidth: () => number;
  getHeight: () => number;
  getOriginX: () => number;
  getOriginY: () => number;
  getRotation: () => number;
  getScaleX: () => number;
  getScaleY: () => number;
  getColor: () => any;
  getPackedColor: () => number;
  getVertices: () => number[];
  getBoundingRectangle: () => any;
  set: (arg0: Sprite | null) => void;
  setBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  setSize: (arg0: number, arg1: number) => void;
  setPosition: (arg0: number, arg1: number) => void;
  setOriginBasedPosition: (arg0: number, arg1: number) => void;
  setCenter: (arg0: number, arg1: number) => void;
  setCenterX: (arg0: number) => void;
  setCenterY: (arg0: number) => void;
  setX: (arg0: number) => void;
  setY: (arg0: number) => void;
  translate: (arg0: number, arg1: number) => void;
  translateX: (arg0: number) => void;
  translateY: (arg0: number) => void;
  setOrigin: (arg0: number, arg1: number) => void;
  setOriginCenter: () => void;
  setRotation: (arg0: number) => void;
  rotate: (arg0: number) => void;
  setScale: (arg0: number, arg1?: number) => void;
  scale: (arg0: number) => void;
  rotate90: (arg0: boolean) => void;
  setFlip: (arg0: boolean, arg1: boolean) => void;
  setColor: ((arg0: SpriteColor) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  setAlpha: (arg0: number) => void;
  setPackedColor: (arg0: number) => void;
  getAtlasRegion: () => AtlasRegion;
  getWidthRatio: () => number;
  getHeightRatio: () => number;
  toString: () => string;
}

export interface TextureAtlasData {
  getPages: () => any;
  getRegions: () => any;
  load: (arg0: AtlasFile, arg1: AtlasFile, arg2: boolean) => void;
}

export interface AtlasFile {
  nameWithoutExtension: () => string;
  path: () => string;
  parent: () => AtlasFile;
  child: (arg0: string) => AtlasFile;
  readString: () => string;
}

export interface TextureAtlas {
  addRegion: ((
    arg0: string,
    arg1: RegionTexture,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number
  ) => AtlasRegion) &
    ((arg0: string, arg1: TextureRegion) => AtlasRegion);
  getRegions: () => any;
  getTextures: () => any;
  findRegion: (arg0: string, arg1?: number) => AtlasRegion | null;
  findRegions: (arg0: string) => any;
  createSprite: (arg0: string, arg1?: number) => Sprite | null;
  createSprites: (arg0?: string) => any;
  createPatch: (arg0: string) => NinePatch | null;
  load: (arg0: TextureAtlasData) => void;
  dispose: () => void;
}

export interface NinePatch {
  getColor: () => any;
  setColor: (arg0: SpriteColor) => void;
  getTexture: () => any | null;
  getLeftWidth: () => number;
  setLeftWidth: (arg0: number) => void;
  getRightWidth: () => number;
  setRightWidth: (arg0: number) => void;
  getTopHeight: () => number;
  setTopHeight: (arg0: number) => void;
  getBottomHeight: () => number;
  setBottomHeight: (arg0: number) => void;
  getMiddleWidth: () => number;
  setMiddleWidth: (arg0: number) => void;
  getMiddleHeight: () => number;
  setMiddleHeight: (arg0: number) => void;
  getPadLeft: () => number;
  setPadLeft: (arg0: number) => void;
  getPadRight: () => number;
  setPadRight: (arg0: number) => void;
  getPadTop: () => number;
  setPadTop: (arg0: number) => void;
  getPadBottom: () => number;
  setPadBottom: (arg0: number) => void;
  getTotalWidth: () => number;
  getTotalHeight: () => number;
  setPadding: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  scale: (arg0: number, arg1: number) => void;
  draw: ((
    arg0: PatchBatch,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void) &
    ((
      arg0: PatchBatch,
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

export interface PatchBatch {
  draw: (
    arg0: RegionTexture | null,
    arg1: number[],
    arg2: number,
    arg3: number
  ) => void;
  getColor: () => any;
}

export interface PolygonRegion {
  getRegion: () => TextureRegion;
  getVertices: () => number[];
  getTriangles: () => number[];
  getTextureCoords: () => number[];
}

export interface PolygonSprite {
  draw: (arg0: any, arg1?: number) => void;
  getRegion: () => PolygonRegion;
  setRegion: (arg0: PolygonRegion) => void;
  set: (arg0: PolygonSprite) => void;
  getVertices: () => number[];
  getBoundingRectangle: () => any;
  getColor: () => any;
  getPackedColor: () => any;
  setColor: ((arg0: SpriteColor) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getX: () => number;
  getY: () => number;
  getOriginX: () => number;
  getOriginY: () => number;
  getWidth: () => number;
  getHeight: () => number;
  getRotation: () => number;
  getScaleX: () => number;
  getScaleY: () => number;
  setBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  setSize: (arg0: number, arg1: number) => void;
  setPosition: (arg0: number, arg1: number) => void;
  setX: (arg0: number) => void;
  setY: (arg0: number) => void;
  translate: (arg0: number, arg1: number) => void;
  translateX: (arg0: number) => void;
  translateY: (arg0: number) => void;
  setOrigin: (arg0: number, arg1: number) => void;
  setRotation: (arg0: number) => void;
  rotate: (arg0: number) => void;
  setScale: (arg0: number, arg1?: number) => void;
  scale: (arg0: number) => void;
}

export interface BlendModeEnum {
  readonly NONE: EnumValue;
  readonly ALPHA: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface ShapeTypeEnum {
  readonly Point: ShapeType;
  readonly Line: ShapeType;
  readonly Filled: ShapeType;
  values: () => ShapeType[];
  valueOf: (arg0: string | null) => ShapeType;
}

export interface ShapeType {
  name: () => string;
  ordinal: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: EnumValue) => number;
  toString: () => string;
  getGlType: () => number;
}

export interface HdpiModeEnum {
  readonly Logical: EnumValue;
  readonly Pixels: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface Triangle {
  pick: (arg0: Vector3) => Vector3;
}

export interface Vector3 {
  setToRandomDirection: () => Vector3;
  toString: () => string;
  fromString: (arg0: string) => Vector3;
  rotate: ((arg0: Vector3, arg1: number) => Vector3) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Vector3);
  rotateRad: ((arg0: Vector3, arg1: number) => Vector3) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => Vector3);
  setFromSpherical: (arg0: number, arg1: number) => Vector3;
  slerp: (arg0: Vector3, arg1: number) => Vector3;
  idt: (arg0: Vector3 | null) => boolean;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
  x: number;
  y: number;
  z: number;
  set: (
    arg0: Vector3 | { x: number; y: number } | number[] | number,
    arg1?: number,
    arg2?: number
  ) => Vector3;
  cpy: () => Vector3;
  add: (arg0: Vector3 | number, arg1?: number, arg2?: number) => Vector3;
  sub: (arg0: Vector3 | number, arg1?: number, arg2?: number) => Vector3;
  scl: (arg0: Vector3 | number, arg1?: number, arg2?: number) => Vector3;
  nor: () => Vector3;
  len: () => number;
  len2: () => number;
  dst: (arg0: Vector3 | number, arg1?: number, arg2?: number) => number;
  dst2: (arg0: Vector3 | number, arg1?: number, arg2?: number) => number;
  dot: (arg0: Vector3 | number, arg1?: number, arg2?: number) => number;
  crs: (arg0: Vector3 | number, arg1?: number, arg2?: number) => Vector3;
  setZero: () => Vector3;
  lerp: (arg0: Vector3, arg1: number) => Vector3;
  interpolate: (
    arg0: Vector3,
    arg1: number,
    arg2: { apply: (arg0: number, arg1: number, arg2: number) => number }
  ) => Vector3;
  mulAdd: (arg0: Vector3, arg1: Vector3 | number) => Vector3;
  limit: (arg0: number) => Vector3;
  limit2: (arg0: number) => Vector3;
  clamp: (arg0: number, arg1: number) => Vector3;
  setLength: (arg0: number) => Vector3;
  setLength2: (arg0: number) => Vector3;
  isUnit: (arg0?: number) => boolean;
  isZero: (arg0?: number) => boolean;
  epsilonEquals: (
    arg0: Vector3 | number | null,
    arg1?: number,
    arg2?: number,
    arg3?: number
  ) => boolean;
  isOnLine: (arg0: Vector3, arg1?: number) => boolean;
  isCollinear: (arg0: Vector3, arg1?: number) => boolean;
  isCollinearOpposite: (arg0: Vector3, arg1?: number) => boolean;
  isPerpendicular: (arg0: Vector3, arg1?: number) => boolean;
  hasSameDirection: (arg0: Vector3) => boolean;
  hasOppositeDirection: (arg0: Vector3) => boolean;
  mul: ((arg0: { x: number; y: number; z: number; w: number }) => Vector3) &
    ((arg0: { val: number[] }) => Vector3);
  traMul: (arg0: { val: number[] }) => Vector3;
  rot: (arg0: { val: number[] }) => Vector3;
  unrotate: (arg0: { val: number[] }) => Vector3;
  untransform: (arg0: { val: number[] }) => Vector3;
  prj: (arg0: { val: number[] }) => Vector3;
  mul4x3: (arg0: number[]) => Vector3;
}

export interface MeshSpawnShapeValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  xOffsetValue: RangedNumericValue;
  yOffsetValue: RangedNumericValue;
  zOffsetValue: RangedNumericValue;
  copy: () => SpawnShapeValue;
  init: () => void;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1?: any) => void;
  start: () => void;
  spawnAux: (arg0: Vector3, arg1: number) => void;
  spawn: (arg0: Vector3, arg1: number) => Vector3;
  setMesh: (arg0: any, arg1?: any) => void;
  mesh: any;
  model: any;
}

export interface RangedNumericValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  load: (arg0: ParticleValue) => void;
  newLowValue: () => number;
  setLow: (arg0: number, arg1?: number) => void;
  getLowMin: () => number;
  getLowMax: () => number;
  setLowMin: (arg0: number) => void;
  setLowMax: (arg0: number) => void;
}

export interface SpawnShapeValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  xOffsetValue: RangedNumericValue;
  yOffsetValue: RangedNumericValue;
  zOffsetValue: RangedNumericValue;
  copy: () => SpawnShapeValue;
  init: () => void;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1?: any) => void;
  start: () => void;
  spawnAux: (arg0: Vector3, arg1: number) => void;
  spawn: (arg0: Vector3, arg1: number) => Vector3;
}

export interface ParticleValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  load: (arg0: ParticleValue) => void;
}

export interface WeightMeshSpawnShapeValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  xOffsetValue: RangedNumericValue;
  yOffsetValue: RangedNumericValue;
  zOffsetValue: RangedNumericValue;
  copy: () => SpawnShapeValue;
  init: () => void;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1?: any) => void;
  start: () => void;
  spawnAux: (arg0: Vector3, arg1: number) => void;
  spawn: (arg0: Vector3, arg1: number) => Vector3;
  setMesh: (arg0: any, arg1?: any) => void;
  mesh: any;
  model: any;
  calculateWeights: () => void;
}

export interface UnweightedMeshSpawnShapeValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  xOffsetValue: RangedNumericValue;
  yOffsetValue: RangedNumericValue;
  zOffsetValue: RangedNumericValue;
  copy: () => SpawnShapeValue;
  init: () => void;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1?: any) => void;
  start: () => void;
  spawnAux: (arg0: Vector3, arg1: number) => void;
  spawn: (arg0: Vector3, arg1: number) => Vector3;
  setMesh: (arg0: any, arg1?: any) => void;
  mesh: any;
  model: any;
}

export interface PrimitiveSpawnShapeValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  xOffsetValue: RangedNumericValue;
  yOffsetValue: RangedNumericValue;
  zOffsetValue: RangedNumericValue;
  copy: () => SpawnShapeValue;
  init: () => void;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1?: any) => void;
  start: () => void;
  spawnAux: (arg0: Vector3, arg1: number) => void;
  spawn: (arg0: Vector3, arg1: number) => Vector3;
  spawnWidthValue: ScaledNumericValue;
  spawnHeightValue: ScaledNumericValue;
  spawnDepthValue: ScaledNumericValue;
  getSpawnWidth: () => ScaledNumericValue;
  getSpawnHeight: () => ScaledNumericValue;
  getSpawnDepth: () => ScaledNumericValue;
  setDimensions: (arg0: number, arg1: number, arg2: number) => void;
  setEdges: (arg0: boolean) => void;
  isEdges: () => boolean;
}

export interface ScaledNumericValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  load: (arg0: ParticleValue) => void;
  newLowValue: () => number;
  setLow: (arg0: number, arg1?: number) => void;
  getLowMin: () => number;
  getLowMax: () => number;
  setLowMin: (arg0: number) => void;
  setLowMax: (arg0: number) => void;
  newHighValue: () => number;
  setHigh: (arg0: number, arg1?: number) => void;
  getHighMin: () => number;
  getHighMax: () => number;
  setHighMin: (arg0: number) => void;
  setHighMax: (arg0: number) => void;
  timeline: number[];
  getTimeline: () => number[];
  setTimeline: (arg0: number[]) => void;
  getScaling: () => number[];
  setScaling: (arg0: number[]) => void;
  isRelative: () => boolean;
  setRelative: (arg0: boolean) => void;
  getScale: (arg0: number) => number;
}

export interface EllipseSpawnShapeValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  xOffsetValue: RangedNumericValue;
  yOffsetValue: RangedNumericValue;
  zOffsetValue: RangedNumericValue;
  copy: () => SpawnShapeValue;
  init: () => void;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1?: any) => void;
  start: () => void;
  spawnAux: (arg0: Vector3, arg1: number) => void;
  spawn: (arg0: Vector3, arg1: number) => Vector3;
  spawnWidthValue: ScaledNumericValue;
  spawnHeightValue: ScaledNumericValue;
  spawnDepthValue: ScaledNumericValue;
  getSpawnWidth: () => ScaledNumericValue;
  getSpawnHeight: () => ScaledNumericValue;
  getSpawnDepth: () => ScaledNumericValue;
  setDimensions: (arg0: number, arg1: number, arg2: number) => void;
  setEdges: (arg0: boolean) => void;
  isEdges: () => boolean;
  getSide: () => SpawnSide;
  setSide: (arg0: SpawnSide) => void;
}

export type SpawnSide = EnumValue;

export interface CylinderSpawnShapeValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  xOffsetValue: RangedNumericValue;
  yOffsetValue: RangedNumericValue;
  zOffsetValue: RangedNumericValue;
  copy: () => SpawnShapeValue;
  init: () => void;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1?: any) => void;
  start: () => void;
  spawnAux: (arg0: Vector3, arg1: number) => void;
  spawn: (arg0: Vector3, arg1: number) => Vector3;
  spawnWidthValue: ScaledNumericValue;
  spawnHeightValue: ScaledNumericValue;
  spawnDepthValue: ScaledNumericValue;
  getSpawnWidth: () => ScaledNumericValue;
  getSpawnHeight: () => ScaledNumericValue;
  getSpawnDepth: () => ScaledNumericValue;
  setDimensions: (arg0: number, arg1: number, arg2: number) => void;
  setEdges: (arg0: boolean) => void;
  isEdges: () => boolean;
}

export interface RectangleSpawnShapeValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  xOffsetValue: RangedNumericValue;
  yOffsetValue: RangedNumericValue;
  zOffsetValue: RangedNumericValue;
  copy: () => SpawnShapeValue;
  init: () => void;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1?: any) => void;
  start: () => void;
  spawnAux: (arg0: Vector3, arg1: number) => void;
  spawn: (arg0: Vector3, arg1: number) => Vector3;
  spawnWidthValue: ScaledNumericValue;
  spawnHeightValue: ScaledNumericValue;
  spawnDepthValue: ScaledNumericValue;
  getSpawnWidth: () => ScaledNumericValue;
  getSpawnHeight: () => ScaledNumericValue;
  getSpawnDepth: () => ScaledNumericValue;
  setDimensions: (arg0: number, arg1: number, arg2: number) => void;
  setEdges: (arg0: boolean) => void;
  isEdges: () => boolean;
}

export interface LineSpawnShapeValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  xOffsetValue: RangedNumericValue;
  yOffsetValue: RangedNumericValue;
  zOffsetValue: RangedNumericValue;
  copy: () => SpawnShapeValue;
  init: () => void;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1?: any) => void;
  start: () => void;
  spawnAux: (arg0: Vector3, arg1: number) => void;
  spawn: (arg0: Vector3, arg1: number) => Vector3;
  spawnWidthValue: ScaledNumericValue;
  spawnHeightValue: ScaledNumericValue;
  spawnDepthValue: ScaledNumericValue;
  getSpawnWidth: () => ScaledNumericValue;
  getSpawnHeight: () => ScaledNumericValue;
  getSpawnDepth: () => ScaledNumericValue;
  setDimensions: (arg0: number, arg1: number, arg2: number) => void;
  setEdges: (arg0: boolean) => void;
  isEdges: () => boolean;
}

export interface PointSpawnShapeValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  xOffsetValue: RangedNumericValue;
  yOffsetValue: RangedNumericValue;
  zOffsetValue: RangedNumericValue;
  copy: () => SpawnShapeValue;
  init: () => void;
  save: (arg0: any, arg1: any) => void;
  load: (arg0: any, arg1?: any) => void;
  start: () => void;
  spawnAux: (arg0: Vector3, arg1: number) => void;
  spawn: (arg0: Vector3, arg1: number) => Vector3;
  spawnWidthValue: ScaledNumericValue;
  spawnHeightValue: ScaledNumericValue;
  spawnDepthValue: ScaledNumericValue;
  getSpawnWidth: () => ScaledNumericValue;
  getSpawnHeight: () => ScaledNumericValue;
  getSpawnDepth: () => ScaledNumericValue;
  setDimensions: (arg0: number, arg1: number, arg2: number) => void;
  setEdges: (arg0: boolean) => void;
  isEdges: () => boolean;
}

export interface GradientColorValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  load: (arg0: ParticleValue) => void;
  timeline: number[];
  getTimeline: () => number[];
  setTimeline: (arg0: number[]) => void;
  getColors: () => number[];
  setColors: (arg0: number[]) => void;
  getColor: ((arg0: number) => number[]) &
    ((arg0: number, arg1: number[], arg2: number) => void);
}

export interface NumericValue {
  active: boolean;
  write: (arg0: any) => void;
  read: (arg0: any, arg1: any) => void;
  isActive: () => boolean;
  setActive: (arg0: boolean) => void;
  load: (arg0: ParticleValue) => void;
  getValue: () => number;
  setValue: (arg0: number) => void;
}

export interface SpawnSideEnum {
  readonly both: EnumValue;
  readonly top: EnumValue;
  readonly bottom: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface EmissionModeEnum {
  readonly Enabled: EnumValue;
  readonly EnabledUntilCycleEnd: EnumValue;
  readonly Disabled: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface ParticleTypeEnum {
  readonly Billboard: EnumValue;
  readonly Point: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface AlignModeEnum {
  readonly Screen: EnumValue;
  readonly ViewPoint: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface MaterialTypeEnum {
  readonly Lambert: EnumValue;
  readonly Phong: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface ImageFormatEnum {
  readonly CIM: ImageFormat;
  readonly PNG: ImageFormat;
  values: () => ImageFormat[];
  valueOf: (arg0: string | null) => ImageFormat;
}

export interface ImageFormat {
  name: () => string;
  ordinal: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: EnumValue) => number;
  toString: () => string;
  getExtension: () => string;
}

export interface SpriteModeEnum {
  readonly single: EnumValue;
  readonly random: EnumValue;
  readonly animated: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface SpawnShapeEnum {
  readonly point: EnumValue;
  readonly line: EnumValue;
  readonly square: EnumValue;
  readonly ellipse: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface SpawnEllipseSideEnum {
  readonly both: EnumValue;
  readonly top: EnumValue;
  readonly bottom: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface WrapStateEnum {
  readonly notWrapped: EnumValue;
  readonly wrapped: EnumValue;
  readonly lastWrapped: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface PlayModeEnum {
  readonly NORMAL: EnumValue;
  readonly REVERSED: EnumValue;
  readonly LOOP: EnumValue;
  readonly LOOP_REVERSED: EnumValue;
  readonly LOOP_PINGPONG: EnumValue;
  readonly LOOP_RANDOM: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface TextureDataTypeEnum {
  readonly Pixmap: EnumValue;
  readonly Custom: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface TextureWrapEnum {
  readonly MirroredRepeat: TextureWrap;
  readonly ClampToEdge: TextureWrap;
  readonly Repeat: TextureWrap;
  values: () => TextureWrap[];
  valueOf: (arg0: string | null) => TextureWrap;
}

export interface TextureWrap {
  name: () => string;
  ordinal: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: EnumValue) => number;
  toString: () => string;
  getGLEnum: () => number;
}

export interface TextureFilterEnum {
  readonly Nearest: TextureFilter;
  readonly Linear: TextureFilter;
  readonly MipMap: TextureFilter;
  readonly MipMapNearestNearest: TextureFilter;
  readonly MipMapLinearNearest: TextureFilter;
  readonly MipMapNearestLinear: TextureFilter;
  readonly MipMapLinearLinear: TextureFilter;
  values: () => TextureFilter[];
  valueOf: (arg0: string | null) => TextureFilter;
}

export interface TextureFilter {
  name: () => string;
  ordinal: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: EnumValue) => number;
  toString: () => string;
  getGLEnum: () => number;
  isMipMap: () => boolean;
}

export interface FormatEnum {
  toGdx2DPixmapFormat: (arg0: Format | null) => number;
  fromGdx2DPixmapFormat: (arg0: number) => Format;
  toGlFormat: (arg0: Format | null) => number;
  toGlType: (arg0: Format | null) => number;
  readonly Alpha: EnumValue;
  readonly Intensity: EnumValue;
  readonly LuminanceAlpha: EnumValue;
  readonly RGB565: EnumValue;
  readonly RGBA4444: EnumValue;
  readonly RGB888: EnumValue;
  readonly RGBA8888: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export type Format = EnumValue;

export interface FilterEnum {
  readonly NearestNeighbour: EnumValue;
  readonly BiLinear: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface BlendingEnum {
  readonly None: EnumValue;
  readonly SourceOver: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface VertexDataTypeEnum {
  readonly VertexArray: EnumValue;
  readonly VertexBufferObject: EnumValue;
  readonly VertexBufferObjectSubData: EnumValue;
  readonly VertexBufferObjectWithVAO: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface SystemCursorEnum {
  readonly Arrow: EnumValue;
  readonly Ibeam: EnumValue;
  readonly Crosshair: EnumValue;
  readonly Hand: EnumValue;
  readonly HorizontalResize: EnumValue;
  readonly VerticalResize: EnumValue;
  readonly NWSEResize: EnumValue;
  readonly NESWResize: EnumValue;
  readonly AllResize: EnumValue;
  readonly NotAllowed: EnumValue;
  readonly None: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface CubemapSideEnum {
  readonly PositiveX: CubemapSide;
  readonly NegativeX: CubemapSide;
  readonly PositiveY: CubemapSide;
  readonly NegativeY: CubemapSide;
  readonly PositiveZ: CubemapSide;
  readonly NegativeZ: CubemapSide;
  values: () => CubemapSide[];
  valueOf: (arg0: string | null) => CubemapSide;
}

export interface CubemapSide {
  name: () => string;
  ordinal: () => number;
  equals: (arg0: unknown) => boolean;
  compareTo: (arg0: EnumValue) => number;
  toString: () => string;
  readonly index: number;
  readonly glEnum: number;
  getGLEnum: () => number;
  readonly direction: Vector3;
  readonly up: Vector3;
  getDirection: (arg0: Vector3) => Vector3;
  getUp: (arg0: Vector3) => Vector3;
}

export interface ProtocolEnum {
  readonly TCP: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface VibrationTypeEnum {
  readonly LIGHT: EnumValue;
  readonly MEDIUM: EnumValue;
  readonly HEAVY: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface PeripheralEnum {
  readonly HardwareKeyboard: EnumValue;
  readonly OnscreenKeyboard: EnumValue;
  readonly MultitouchScreen: EnumValue;
  readonly Accelerometer: EnumValue;
  readonly Compass: EnumValue;
  readonly Vibrator: EnumValue;
  readonly HapticFeedback: EnumValue;
  readonly Gyroscope: EnumValue;
  readonly RotationVector: EnumValue;
  readonly Pressure: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface OrientationEnum {
  readonly Landscape: EnumValue;
  readonly Portrait: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface OnscreenKeyboardTypeEnum {
  readonly Default: EnumValue;
  readonly NumberPad: EnumValue;
  readonly PhonePad: EnumValue;
  readonly Email: EnumValue;
  readonly Password: EnumValue;
  readonly URI: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface GraphicsTypeEnum {
  readonly AndroidGL: EnumValue;
  readonly LWJGL: EnumValue;
  readonly WebGL: EnumValue;
  readonly iOSGL: EnumValue;
  readonly JGLFW: EnumValue;
  readonly Mock: EnumValue;
  readonly LWJGL3: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface FileTypeEnum {
  readonly Classpath: EnumValue;
  readonly Internal: EnumValue;
  readonly External: EnumValue;
  readonly Absolute: EnumValue;
  readonly Local: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface ApplicationTypeEnum {
  readonly Android: EnumValue;
  readonly Desktop: EnumValue;
  readonly HeadlessDesktop: EnumValue;
  readonly Applet: EnumValue;
  readonly WebGL: EnumValue;
  readonly iOS: EnumValue;
  values: () => EnumValue[];
  valueOf: (arg0: string | null) => EnumValue;
}

export interface Constructor {
  getDeclaringClass: () => any;
  getParameterTypes: () => any[];
  isAccessible: () => boolean;
  setAccessible: (arg0: boolean) => void;
  newInstance: (...arg0: any[]) => any;
}

export interface Annotation {
  getAnnotationType: () => any;
  getAnnotation: (arg0: unknown) => Annotation | null;
}

export interface Field {
  getName: () => string;
  getDeclaringClass: () => any;
  isAccessible: () => boolean;
  setAccessible: (arg0: boolean) => void;
  isDefaultAccess: () => boolean;
  isPrivate: () => boolean;
  isPublic: () => boolean;
  isProtected: () => boolean;
  isStatic: () => boolean;
  isFinal: () => boolean;
  isAnnotationPresent: (arg0: unknown) => boolean;
  getDeclaredAnnotations: () => Annotation[];
  getDeclaredAnnotation: (arg0: unknown) => Annotation | null;
  getType: () => any;
  getElementType: (arg0: number) => any;
  isTransient: () => boolean;
  isVolatile: () => boolean;
  isSynthetic: () => boolean;
  get: (arg0: any) => any;
  set: (arg0: any, arg1: any) => void;
}

export interface Method {
  getName: () => string;
  getDeclaringClass: () => any;
  isAccessible: () => boolean;
  setAccessible: (arg0: boolean) => void;
  isDefaultAccess: () => boolean;
  isPrivate: () => boolean;
  isPublic: () => boolean;
  isProtected: () => boolean;
  isStatic: () => boolean;
  isFinal: () => boolean;
  isAnnotationPresent: (arg0: unknown) => boolean;
  getDeclaredAnnotations: () => Annotation[];
  getDeclaredAnnotation: (arg0: unknown) => Annotation | null;
  getReturnType: () => any;
  getParameterTypes: () => any[];
  isAbstract: () => boolean;
  isNative: () => boolean;
  isVarArgs: () => boolean;
  invoke: (arg0: any, ...arg1: any[]) => any;
}

export interface Base {
  readonly kNumRepDistances: number;
  readonly kNumStates: number;
  readonly kNumPosSlotBits: number;
  readonly kDicLogSizeMin: number;
  readonly kNumLenToPosStatesBits: number;
  readonly kNumLenToPosStates: number;
  readonly kMatchMinLen: number;
  readonly kNumAlignBits: number;
  readonly kAlignTableSize: number;
  readonly kAlignMask: number;
  readonly kStartPosModelIndex: number;
  readonly kEndPosModelIndex: number;
  readonly kNumPosModels: number;
  readonly kNumFullDistances: number;
  readonly kNumLitPosStatesBitsEncodingMax: number;
  readonly kNumLitContextBitsMax: number;
  readonly kNumPosStatesBitsMax: number;
  readonly kNumPosStatesMax: number;
  readonly kNumPosStatesBitsEncodingMax: number;
  readonly kNumPosStatesEncodingMax: number;
  readonly kNumLowLenBits: number;
  readonly kNumMidLenBits: number;
  readonly kNumHighLenBits: number;
  readonly kNumLowLenSymbols: number;
  readonly kNumMidLenSymbols: number;
  readonly kNumLenSymbols: number;
  readonly kMatchMaxLen: number;
  StateInit: () => number;
  StateUpdateChar: (arg0: number) => number;
  StateUpdateMatch: (arg0: number) => number;
  StateUpdateRep: (arg0: number) => number;
  StateUpdateShortRep: (arg0: number) => number;
  StateIsCharState: (arg0: number) => boolean;
  GetLenToPosState: (arg0: number) => number;
}

export interface ReflectionException {
  readonly name: string;
  readonly message: string;
  getMessage: () => string | null;
  getCause: () => any;
  toString: () => string;
}

export interface SerializationException {
  readonly name: string;
  readonly message: string;
  getMessage: () => string | null;
  getCause: () => any;
  toString: () => string;
  causedBy: (arg0: unknown) => boolean;
  addTrace: (arg0: string | null) => void;
}

export interface GdxRuntimeException {
  readonly name: string;
  readonly message: string;
  getMessage: () => string | null;
  getCause: () => any;
  toString: () => string;
}

export interface CRC {
  Init: () => void;
  Update: (arg0: number[], arg1?: number, arg2?: number) => void;
  UpdateByte: (arg0: number) => void;
  GetDigest: () => number;
}

export interface DataBuffer {
  write: (arg0: number | number[], arg1?: number, arg2?: number) => void;
  writeByte: (arg0: number) => void;
  writeBoolean: (arg0: boolean) => void;
  writeShort: (arg0: number) => void;
  writeChar: (arg0: number | string) => void;
  writeInt: (arg0: number, arg1?: boolean) => number;
  writeLong: (arg0: number) => void;
  writeFloat: (arg0: number) => void;
  writeDouble: (arg0: number) => void;
  writeChars: (arg0: string) => void;
  writeBytes: (arg0: string) => void;
  writeUTF: (arg0: string) => void;
  writeString: (arg0: string | null) => void;
  size: () => number;
  flush: () => void;
  close: () => void;
  getBuffer: () => number[];
  toArray: () => number[];
}

export interface DataOutput {
  write: (arg0: number | number[], arg1?: number, arg2?: number) => void;
  writeByte: (arg0: number) => void;
  writeBoolean: (arg0: boolean) => void;
  writeShort: (arg0: number) => void;
  writeChar: (arg0: number | string) => void;
  writeInt: (arg0: number, arg1?: boolean) => number;
  writeLong: (arg0: number) => void;
  writeFloat: (arg0: number) => void;
  writeDouble: (arg0: number) => void;
  writeChars: (arg0: string) => void;
  writeBytes: (arg0: string) => void;
  writeUTF: (arg0: string) => void;
  writeString: (arg0: string | null) => void;
  size: () => number;
  flush: () => void;
  close: () => void;
}

export interface DataInput {
  readFully: (arg0: number[], arg1?: number, arg2?: number) => void;
  skipBytes: (arg0: number) => number;
  readBoolean: () => boolean;
  readByte: () => number;
  readUnsignedByte: () => number;
  readShort: () => number;
  readUnsignedShort: () => number;
  readChar: () => number;
  readLong: () => number;
  readFloat: () => number;
  readDouble: () => number;
  readLine: () => string | null;
  readUTF: () => string;
  read: (arg0?: number[], arg1?: number, arg2?: number) => number;
  skip: (arg0: number) => number;
  available: () => number;
  markSupported: () => boolean;
  mark: (arg0: number) => void;
  reset: () => void;
  close: () => void;
  readInt: (arg0?: boolean) => number;
  readString: () => string;
}

export interface LittleEndianInputStream {
  readFully: (arg0: number[], arg1?: number, arg2?: number) => void;
  skipBytes: (arg0: number) => number;
  readBoolean: () => boolean;
  readByte: () => number;
  readUnsignedByte: () => number;
  readShort: () => number;
  readUnsignedShort: () => number;
  readChar: () => number;
  readInt: () => number;
  readLong: () => number;
  readFloat: () => number;
  readDouble: () => number;
  readLine: () => string | null;
  readUTF: () => string;
  read: (arg0?: number[], arg1?: number, arg2?: number) => number;
  skip: (arg0: number) => number;
  available: () => number;
  markSupported: () => boolean;
  mark: (arg0: number) => void;
  reset: () => void;
  close: () => void;
}

export interface OptimizedByteArrayOutputStream {
  write: (arg0: number | number[], arg1?: number, arg2?: number) => void;
  toByteArray: () => number[];
  getBuffer: () => number[];
  size: () => number;
  reset: () => void;
  toString: (arg0?: string) => string;
  flush: () => void;
  close: () => void;
}

export interface StreamUtils {}

export interface ByteTarget {
  write: (arg0: number[], arg1: number, arg2: number) => void;
}

export interface QuadTreeFloatConstructor {
  new (): QuadTreeFloat;
  new (arg0: number, arg1: number): QuadTreeFloat;
  readonly VALUE: number;
  readonly X: number;
  readonly Y: number;
  readonly DISTSQR: number;
}

export interface QuadTreeFloat {
  readonly maxValues: number;
  readonly maxDepth: number;
  x: number;
  y: number;
  width: number;
  height: number;
  depth: number;
  count: number;
  values: number[];
  nw: QuadTreeFloat | null;
  sw: QuadTreeFloat | null;
  ne: QuadTreeFloat | null;
  se: QuadTreeFloat | null;
  setBounds: (arg0: number, arg1: number, arg2: number, arg3: number) => void;
  reset: () => void;
  add: (arg0: number, arg1: number, arg2: number) => void;
  query: ((arg0: MapBounds, arg1: QuadResults) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: QuadResults) => void);
  nearest: (arg0: number, arg1: number, arg2: QuadResults) => boolean;
}

export interface QuadResults {
  size: number;
  add: (arg0: number) => void;
  clear: () => void;
  get: (arg0: number) => number;
}

export interface MapBounds {
  x: number;
  y: number;
  width: number;
  height: number;
}

export interface Logger {
  error: (arg0: string, arg1?: unknown) => void;
  info: (arg0: string, arg1?: unknown) => void;
  debug: (arg0: string, arg1?: unknown) => void;
  setLevel: (arg0: number) => void;
  getLevel: () => number;
}

export interface Align {
  new (): object;
  readonly center: number;
  readonly top: number;
  readonly bottom: number;
  readonly left: number;
  readonly right: number;
  readonly topLeft: number;
  readonly topRight: number;
  readonly bottomLeft: number;
  readonly bottomRight: number;
  isLeft: (arg0: number) => boolean;
  isRight: (arg0: number) => boolean;
  isTop: (arg0: number) => boolean;
  isBottom: (arg0: number) => boolean;
  isCenterVertical: (arg0: number) => boolean;
  isCenterHorizontal: (arg0: number) => boolean;
  toString: (arg0: number) => string;
}

export interface RepeatAction {
  readonly FOREVER: number;
}

export interface HttpStatusConstructor {
  new (arg0: number): HttpStatus;
  readonly SC_CONTINUE: number;
  readonly SC_SWITCHING_PROTOCOLS: number;
  readonly SC_PROCESSING: number;
  readonly SC_OK: number;
  readonly SC_CREATED: number;
  readonly SC_ACCEPTED: number;
  readonly SC_NON_AUTHORITATIVE_INFORMATION: number;
  readonly SC_NO_CONTENT: number;
  readonly SC_RESET_CONTENT: number;
  readonly SC_PARTIAL_CONTENT: number;
  readonly SC_MULTI_STATUS: number;
  readonly SC_MULTIPLE_CHOICES: number;
  readonly SC_MOVED_PERMANENTLY: number;
  readonly SC_MOVED_TEMPORARILY: number;
  readonly SC_SEE_OTHER: number;
  readonly SC_NOT_MODIFIED: number;
  readonly SC_USE_PROXY: number;
  readonly SC_TEMPORARY_REDIRECT: number;
  readonly SC_BAD_REQUEST: number;
  readonly SC_UNAUTHORIZED: number;
  readonly SC_PAYMENT_REQUIRED: number;
  readonly SC_FORBIDDEN: number;
  readonly SC_NOT_FOUND: number;
  readonly SC_METHOD_NOT_ALLOWED: number;
  readonly SC_NOT_ACCEPTABLE: number;
  readonly SC_PROXY_AUTHENTICATION_REQUIRED: number;
  readonly SC_REQUEST_TIMEOUT: number;
  readonly SC_CONFLICT: number;
  readonly SC_GONE: number;
  readonly SC_LENGTH_REQUIRED: number;
  readonly SC_PRECONDITION_FAILED: number;
  readonly SC_REQUEST_TOO_LONG: number;
  readonly SC_REQUEST_URI_TOO_LONG: number;
  readonly SC_UNSUPPORTED_MEDIA_TYPE: number;
  readonly SC_REQUESTED_RANGE_NOT_SATISFIABLE: number;
  readonly SC_EXPECTATION_FAILED: number;
  readonly SC_INSUFFICIENT_SPACE_ON_RESOURCE: number;
  readonly SC_METHOD_FAILURE: number;
  readonly SC_UNPROCESSABLE_ENTITY: number;
  readonly SC_LOCKED: number;
  readonly SC_FAILED_DEPENDENCY: number;
  readonly SC_INTERNAL_SERVER_ERROR: number;
  readonly SC_NOT_IMPLEMENTED: number;
  readonly SC_BAD_GATEWAY: number;
  readonly SC_SERVICE_UNAVAILABLE: number;
  readonly SC_GATEWAY_TIMEOUT: number;
  readonly SC_HTTP_VERSION_NOT_SUPPORTED: number;
  readonly SC_INSUFFICIENT_STORAGE: number;
}

export interface HttpStatus {
  getStatusCode: () => number;
}

export interface HttpResponseHeader {
  readonly AccessControlAllowOrigin: string;
  readonly AcceptRanges: string;
  readonly Age: string;
  readonly Allow: string;
  readonly CacheControl: string;
  readonly Connection: string;
  readonly ContentEncoding: string;
  readonly ContentLanguage: string;
  readonly ContentLength: string;
  readonly ContentLocation: string;
  readonly ContentMD5: string;
  readonly ContentDisposition: string;
  readonly ContentRange: string;
  readonly ContentType: string;
  readonly Date: string;
  readonly ETag: string;
  readonly Expires: string;
  readonly LastModified: string;
  readonly Link: string;
  readonly Location: string;
  readonly P3P: string;
  readonly Pragma: string;
  readonly ProxyAuthenticate: string;
  readonly Refresh: string;
  readonly RetryAfter: string;
  readonly Server: string;
  readonly SetCookie: string;
  readonly Status: string;
  readonly StrictTransportSecurity: string;
  readonly Trailer: string;
  readonly TransferEncoding: string;
  readonly Upgrade: string;
  readonly Vary: string;
  readonly Via: string;
  readonly Warning: string;
  readonly WWWAuthenticate: string;
}

export interface HttpRequestHeader {
  readonly Accept: string;
  readonly AcceptCharset: string;
  readonly AcceptEncoding: string;
  readonly AcceptLanguage: string;
  readonly AcceptDatetime: string;
  readonly Authorization: string;
  readonly CacheControl: string;
  readonly Connection: string;
  readonly Cookie: string;
  readonly ContentLength: string;
  readonly ContentMD5: string;
  readonly ContentType: string;
  readonly Date: string;
  readonly Expect: string;
  readonly From: string;
  readonly Host: string;
  readonly IfMatch: string;
  readonly IfModifiedSince: string;
  readonly IfNoneMatch: string;
  readonly IfRange: string;
  readonly IfUnmodifiedSince: string;
  readonly MaxForwards: string;
  readonly Origin: string;
  readonly Pragma: string;
  readonly ProxyAuthorization: string;
  readonly Range: string;
  readonly Referer: string;
  readonly TE: string;
  readonly UserAgent: string;
  readonly Upgrade: string;
  readonly Via: string;
  readonly Warning: string;
}

export interface CellConstructor {
  new (): Cell;
  readonly ROTATE_0: number;
  readonly ROTATE_90: number;
  readonly ROTATE_180: number;
  readonly ROTATE_270: number;
}

export interface Cell {
  getTile: () => StaticTiledMapTile | null;
  setTile: (arg0: StaticTiledMapTile | null) => Cell;
  getFlipHorizontally: () => boolean;
  setFlipHorizontally: (arg0: boolean) => Cell;
  getFlipVertically: () => boolean;
  setFlipVertically: (arg0: boolean) => Cell;
  getRotation: () => number;
  setRotation: (arg0: number) => Cell;
}

export interface TiledMapTileSetsConstructor {
  new (): TiledMapTileSets;
}

export interface TiledMapTileSets {
  getTileSet: (arg0: number | string) => TiledMapTileSet | null;
  addTileSet: (arg0: TiledMapTileSet) => void;
  removeTileSet: (arg0: number | TiledMapTileSet) => void;
  getTile: (arg0: number) => StaticTiledMapTile | null;
  iterator: () => MapCursor<TiledMapTileSet>;
}

export interface TiledMapTileSet {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  getProperties: () => MapProperties;
  size: () => number;
  getTile: (arg0: number) => StaticTiledMapTile | null;
  putTile: (arg0: number, arg1: StaticTiledMapTile | null) => void;
  removeTile: (arg0: number) => void;
  iterator: () => MapCursor<StaticTiledMapTile | null>;
}

export interface TiledMapTileSetConstructor {
  new (): TiledMapTileSet;
}

export interface TiledMapTileLayerConstructor {
  new (arg0: number, arg1: number, arg2: number, arg3: number): TiledMapTileLayer;
}

export interface TiledMapTileLayer {
  getProperties: () => MapProperties;
  getObjects: () => MapObjects;
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getParent: () => MapLayer | null;
  setParent: (arg0: MapLayer | null) => void;
  getTintColor: () => any;
  setTintColor: (arg0: MapTint) => void;
  getCombinedTintColor: () => any;
  getOffsetX: () => number;
  setOffsetX: (arg0: number) => void;
  getOffsetY: () => number;
  setOffsetY: (arg0: number) => void;
  getRenderOffsetX: () => number;
  getRenderOffsetY: () => number;
  invalidateRenderOffset: () => void;
  getParallaxX: () => number;
  setParallaxX: (arg0: number) => void;
  getParallaxY: () => number;
  setParallaxY: (arg0: number) => void;
  getWidth: () => number;
  getHeight: () => number;
  getTileWidth: () => number;
  getTileHeight: () => number;
  getCell: (arg0: number, arg1: number) => Cell | null;
  setCell: (arg0: number, arg1: number, arg2: Cell | null) => void;
}

export interface MapLayerConstructor {
  new (): MapLayer;
}

export interface MapGroupLayerConstructor {
  new (): MapGroupLayer;
}

export interface MapGroupLayer {
  getProperties: () => MapProperties;
  getObjects: () => MapObjects;
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getParent: () => MapLayer | null;
  setParent: (arg0: MapLayer | null) => void;
  getTintColor: () => any;
  setTintColor: (arg0: MapTint) => void;
  getCombinedTintColor: () => any;
  getOffsetX: () => number;
  setOffsetX: (arg0: number) => void;
  getOffsetY: () => number;
  setOffsetY: (arg0: number) => void;
  getRenderOffsetX: () => number;
  getRenderOffsetY: () => number;
  invalidateRenderOffset: () => void;
  getParallaxX: () => number;
  setParallaxX: (arg0: number) => void;
  getParallaxY: () => number;
  setParallaxY: (arg0: number) => void;
  getLayers: () => MapLayers;
}

export interface MapLayers {
  get: (arg0: number | string) => MapLayer | null;
  getIndex: (arg0: MapLayer | string) => number;
  getByType: <T extends MapLayer>(
    arg0: MapClass<T> | JavaMapClass | null,
    arg1?: any | null
  ) => any;
  add: (arg0: MapLayer | null) => void;
  remove: (arg0: MapLayer | number | null) => void;
  getCount: () => number;
  size: () => number;
  iterator: () => MapCursor<MapLayer | null>;
}

export interface TextureMapObjectConstructor {
  new (): TextureMapObject;
  new (arg0: TextureRegion | null): TextureMapObject;
}

export interface TextureMapObject {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: MapTint | null) => void;
  getProperties: () => MapProperties;
  getX: () => number;
  setX: (arg0: number) => void;
  getY: () => number;
  setY: (arg0: number) => void;
  getOriginX: () => number;
  setOriginX: (arg0: number) => void;
  getOriginY: () => number;
  setOriginY: (arg0: number) => void;
  getScaleX: () => number;
  setScaleX: (arg0: number) => void;
  getScaleY: () => number;
  setScaleY: (arg0: number) => void;
  getRotation: () => number;
  setRotation: (arg0: number) => void;
  getTextureRegion: () => TextureRegion | null;
  setTextureRegion: (arg0: TextureRegion | null) => void;
}

export interface TextMapObjectConstructor {
  new (): TextMapObject;
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: string | null
  ): TextMapObject;
}

export interface TextMapObject {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: MapTint | null) => void;
  getProperties: () => MapProperties;
  getRectangle: () => any;
  getX: () => number;
  getY: () => number;
  getWidth: () => number;
  getHeight: () => number;
  getRotation: () => number;
  setRotation: (arg0: number) => void;
  getPixelSize: () => number;
  setPixelSize: (arg0: number) => void;
  getText: () => string | null;
  setText: (arg0: string | null) => void;
  getHorizontalAlign: () => string | null;
  setHorizontalAlign: (arg0: string | null) => void;
  getVerticalAlign: () => string | null;
  setVerticalAlign: (arg0: string | null) => void;
  getFontFamily: () => string | null;
  setFontFamily: (arg0: string | null) => void;
  isBold: () => boolean;
  setBold: (arg0: boolean) => void;
  isItalic: () => boolean;
  setItalic: (arg0: boolean) => void;
  isUnderline: () => boolean;
  setUnderline: (arg0: boolean) => void;
  isStrikeout: () => boolean;
  setStrikeout: (arg0: boolean) => void;
  isKerning: () => boolean;
  setKerning: (arg0: boolean) => void;
  isWrap: () => boolean;
  setWrap: (arg0: boolean) => void;
}

export interface PolylineMapObjectConstructor {
  new (): PolylineMapObject;
  new (arg0: number[]): PolylineMapObject;
  new (arg0: MapPolyline | null): PolylineMapObject;
}

export interface PolylineMapObject {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: MapTint | null) => void;
  getProperties: () => MapProperties;
  getPolyline: () => any | null;
  setPolyline: (arg0: MapPolyline | null) => void;
}

export interface MapPolyline {
  getVertices: () => number[];
  getLength: () => number;
}

export interface PolygonMapObjectConstructor {
  new (): PolygonMapObject;
  new (arg0: number[]): PolygonMapObject;
  new (arg0: MapPolygon | null): PolygonMapObject;
}

export interface PolygonMapObject {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: MapTint | null) => void;
  getProperties: () => MapProperties;
  getPolygon: () => any | null;
  setPolygon: (arg0: MapPolygon | null) => void;
}

export interface MapPolygon {
  getVertices: () => number[];
  area: () => number;
}

export interface PointMapObjectConstructor {
  new (): PointMapObject;
  new (arg0: number, arg1: number): PointMapObject;
}

export interface PointMapObject {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: MapTint | null) => void;
  getProperties: () => MapProperties;
  getPoint: () => any;
}

export interface EllipseMapObjectConstructor {
  new (): EllipseMapObject;
  new (arg0: number, arg1: number, arg2: number, arg3: number): EllipseMapObject;
}

export interface EllipseMapObject {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: MapTint | null) => void;
  getProperties: () => MapProperties;
  getEllipse: () => any;
}

export interface CircleMapObjectConstructor {
  new (): CircleMapObject;
  new (arg0: number, arg1: number, arg2: number): CircleMapObject;
}

export interface CircleMapObject {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: MapTint | null) => void;
  getProperties: () => MapProperties;
  getCircle: () => any;
}

export interface RectangleMapObjectConstructor {
  new (): RectangleMapObject;
  new (arg0: number, arg1: number, arg2: number, arg3: number): RectangleMapObject;
}

export interface RectangleMapObject {
  getName: () => string | null;
  setName: (arg0: string | null) => void;
  isVisible: () => boolean;
  setVisible: (arg0: boolean) => void;
  getOpacity: () => number;
  setOpacity: (arg0: number) => void;
  getColor: () => any | null;
  setColor: (arg0: MapTint | null) => void;
  getProperties: () => MapProperties;
  getRectangle: () => any;
}

export interface MapLayersConstructor {
  new (): MapLayers;
}

export interface TiledMapConstructor {
  new (): TiledMap;
}

export interface TiledMap {
  getLayers: () => MapLayers;
  getProperties: () => MapProperties;
  dispose: () => void;
  getTileSets: () => TiledMapTileSets;
  setOwnedResources: (
    arg0: { iterator: () => MapCursor<{ dispose: () => void } | null> } | null
  ) => void;
}

export interface MapConstructor {
  new (): GdxMap;
}

export interface GdxMap {
  getLayers: () => MapLayers;
  getProperties: () => MapProperties;
  dispose: () => void;
}

export interface MapObjectsConstructor {
  new (): MapObjects;
}

export interface MapObjectConstructor {
  new (): MapObject;
}

export interface MapPropertiesConstructor {
  new (): MapProperties;
}

export interface RemoteSender {
  readonly KEY_DOWN: number;
  readonly KEY_UP: number;
  readonly KEY_TYPED: number;
  readonly TOUCH_DOWN: number;
  readonly TOUCH_UP: number;
  readonly TOUCH_DRAGGED: number;
  readonly ACCEL: number;
  readonly COMPASS: number;
  readonly SIZE: number;
  readonly GYRO: number;
}

export interface ShaderProgramConstructor {
  new (arg0: string | null, arg1: string | null): ShaderProgram;
  new (
    arg0: { readString: (arg0?: string | null) => string },
    arg1: { readString: (arg0?: string | null) => string }
  ): ShaderProgram;
  pedantic: boolean;
  prependVertexCode: string | null;
  prependFragmentCode: string | null;
  getNumManagedShaderPrograms: () => number;
  getManagedStatus: () => string;
  clearAllShaderPrograms: (arg0: unknown) => void;
  invalidateAllShaderPrograms: (arg0: unknown) => void;
  readonly POSITION_ATTRIBUTE: string;
  readonly NORMAL_ATTRIBUTE: string;
  readonly COLOR_ATTRIBUTE: string;
  readonly TEXCOORD_ATTRIBUTE: string;
  readonly TANGENT_ATTRIBUTE: string;
  readonly BINORMAL_ATTRIBUTE: string;
  readonly BONEWEIGHT_ATTRIBUTE: string;
}

export interface ShaderProgram {
  begin: () => void;
  bind: () => void;
  end: () => void;
  dispose: () => void;
  getVertexShaderSource: () => string;
  getFragmentShaderSource: () => string;
  getLog: () => string;
  isCompiled: () => boolean;
  getHandle: () => number;
  fetchUniformLocation: (arg0: string, arg1: boolean) => number;
  hasUniform: (arg0: string) => boolean;
  getUniforms: () => string[];
  getUniformLocation: (arg0: string) => number;
  getUniformSize: (arg0: string) => number;
  getUniformType: (arg0: string) => number;
  hasAttribute: (arg0: string) => boolean;
  getAttributes: () => string[];
  getAttributeLocation: (arg0: string) => number;
  getAttributeSize: (arg0: string) => number;
  getAttributeType: (arg0: string) => number;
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
  setAttributef: (
    arg0: string,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ) => void;
  setUniformf: ((arg0: string | number, arg1: ShaderVector | SpriteColor) => void) &
    ((arg0: string | number, arg1: number) => void) &
    ((arg0: string | number, arg1: number, arg2: number) => void) &
    ((arg0: string | number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: string | number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => void);
  setUniformi: ((arg0: string | number, arg1: number) => void) &
    ((arg0: string | number, arg1: number, arg2: number) => void) &
    ((arg0: string | number, arg1: number, arg2: number, arg3: number) => void) &
    ((
      arg0: string | number,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number
    ) => void);
  setUniform1iv: (
    arg0: string | number,
    arg1: number[],
    arg2: number,
    arg3: number
  ) => void;
  setUniform2iv: (
    arg0: string | number,
    arg1: number[],
    arg2: number,
    arg3: number
  ) => void;
  setUniform3iv: (
    arg0: string | number,
    arg1: number[],
    arg2: number,
    arg3: number
  ) => void;
  setUniform4iv: (
    arg0: string | number,
    arg1: number[],
    arg2: number,
    arg3: number
  ) => void;
  setUniform1fv: (
    arg0: string | number,
    arg1: number[],
    arg2: number,
    arg3: number
  ) => void;
  setUniform2fv: (
    arg0: string | number,
    arg1: number[],
    arg2: number,
    arg3: number
  ) => void;
  setUniform3fv: (
    arg0: string | number,
    arg1: number[],
    arg2: number,
    arg3: number
  ) => void;
  setUniform4fv: (
    arg0: string | number,
    arg1: number[],
    arg2: number,
    arg3: number
  ) => void;
  setUniformMatrix: (arg0: string | number, arg1: ShaderMatrix, arg2?: boolean) => void;
  setUniformMatrix4fv: ((
    arg0: string | number,
    arg1: number[],
    arg2: number,
    arg3: number
  ) => void) &
    ((arg0: string, arg1: any, arg2: number, arg3: boolean) => void);
  setUniformMatrix3fv: (arg0: string, arg1: any, arg2: number, arg3: boolean) => void;
}

export interface ShaderVector {
  x: number;
  y: number;
}

export interface ShaderMatrix {
  val: number[];
}

export interface MeshBuilder {
  readonly MAX_VERTICES: number;
  readonly MAX_INDEX: number;
}

export interface ParticleChannelsConstructor {
  new (): ParticleChannels;
  readonly TextureRegionInitializer: ParticleChannelInitializerClass;
  readonly ColorInitializer: ParticleChannelInitializerClass;
  readonly ScaleInitializer: ParticleChannelInitializerClass;
  readonly Rotation2dInitializer: ParticleChannelInitializerClass;
  readonly Rotation3dInitializer: ParticleChannelInitializerClass;
  newGlobalId: () => number;
  readonly Life: ParticleChannelDescriptor;
  readonly Position: ParticleChannelDescriptor;
  readonly PreviousPosition: ParticleChannelDescriptor;
  readonly Color: ParticleChannelDescriptor;
  readonly TextureRegion: ParticleChannelDescriptor;
  readonly Rotation2D: ParticleChannelDescriptor;
  readonly Rotation3D: ParticleChannelDescriptor;
  readonly Scale: ParticleChannelDescriptor;
  readonly ModelInstance: ParticleChannelDescriptor;
  readonly ParticleController: ParticleChannelDescriptor;
  readonly Acceleration: ParticleChannelDescriptor;
  readonly AngularVelocity2D: ParticleChannelDescriptor;
  readonly AngularVelocity3D: ParticleChannelDescriptor;
  readonly Interpolation: ParticleChannelDescriptor;
  readonly Interpolation4: ParticleChannelDescriptor;
  readonly Interpolation6: ParticleChannelDescriptor;
  readonly CurrentLifeOffset: number;
  readonly TotalLifeOffset: number;
  readonly LifePercentOffset: number;
  readonly RedOffset: number;
  readonly GreenOffset: number;
  readonly BlueOffset: number;
  readonly AlphaOffset: number;
  readonly InterpolationStartOffset: number;
  readonly InterpolationDiffOffset: number;
  readonly VelocityStrengthStartOffset: number;
  readonly VelocityStrengthDiffOffset: number;
  readonly VelocityThetaStartOffset: number;
  readonly VelocityThetaDiffOffset: number;
  readonly VelocityPhiStartOffset: number;
  readonly VelocityPhiDiffOffset: number;
  readonly XOffset: number;
  readonly YOffset: number;
  readonly ZOffset: number;
  readonly WOffset: number;
  readonly UOffset: number;
  readonly VOffset: number;
  readonly U2Offset: number;
  readonly V2Offset: number;
  readonly HalfWidthOffset: number;
  readonly HalfHeightOffset: number;
  readonly CosineOffset: number;
  readonly SineOffset: number;
}

export interface ParticleChannels {
  newId: () => number;
}

export interface ParticleChannelInitializerClass {
  new (): ParticleChannelInitializer;
  get: () => ParticleChannelInitializer;
}

export interface ParticleChannelInitializer {
  init: (arg0: { data: number[]; strideSize: number }) => void;
}

export interface ParticleChannelDescriptor {
  id: number;
  count: number;
}

export interface DecalMaterialConstructor {
  new (): DecalMaterial;
  readonly NO_BLEND: number;
}

export interface DecalMaterial {
  set: () => void;
  isOpaque: () => boolean;
  getSrcBlendFactor: () => number;
  getDstBlendFactor: () => number;
  equals: (arg0: unknown) => boolean;
  hashCode: () => number;
}

export interface DecalConstructor {
  new (arg0?: DecalMaterial): Decal;
  newDecal: ((arg0: TextureRegion, arg1?: boolean) => Decal) &
    ((arg0: number, arg1: number, arg2: TextureRegion, arg3?: boolean) => Decal) &
    ((
      arg0: number,
      arg1: number,
      arg2: TextureRegion,
      arg3: number,
      arg4: number,
      arg5?: DecalMaterial
    ) => Decal);
  readonly SIZE: number;
  readonly X1: number;
  readonly Y1: number;
  readonly Z1: number;
  readonly C1: number;
  readonly U1: number;
  readonly V1: number;
  readonly X2: number;
  readonly Y2: number;
  readonly Z2: number;
  readonly C2: number;
  readonly U2: number;
  readonly V2: number;
  readonly X3: number;
  readonly Y3: number;
  readonly Z3: number;
  readonly C3: number;
  readonly U3: number;
  readonly V3: number;
  readonly X4: number;
  readonly Y4: number;
  readonly Z4: number;
  readonly C4: number;
  readonly U4: number;
  readonly V4: number;
}

export interface Decal {
  value: number;
  transformationOffset: any | null;
  getX: () => number;
  getY: () => number;
  getZ: () => number;
  getWidth: () => number;
  getHeight: () => number;
  getScaleX: () => number;
  getScaleY: () => number;
  setX: (arg0: number) => void;
  setY: (arg0: number) => void;
  setZ: (arg0: number) => void;
  setWidth: (arg0: number) => void;
  setHeight: (arg0: number) => void;
  setDimensions: (arg0: number, arg1: number) => void;
  setScaleX: (arg0: number) => void;
  setScaleY: (arg0: number) => void;
  setScale: (arg0: number, arg1?: number) => void;
  getPosition: () => Vector3;
  setPosition: ((arg0: Vector3) => void) &
    ((arg0: number, arg1: number, arg2: number) => void);
  translate: ((arg0: Vector3) => void) &
    ((arg0: number, arg1: number, arg2: number) => void);
  translateX: (arg0: number) => void;
  translateY: (arg0: number) => void;
  translateZ: (arg0: number) => void;
  getRotation: () => any;
  setRotation: ((arg0: DecalRotation) => void) &
    ((arg0: number, arg1: number, arg2: number) => void) &
    ((arg0: Vector3, arg1: Vector3) => void);
  lookAt: (arg0: Vector3, arg1: Vector3) => void;
  setRotationX: (arg0: number) => void;
  setRotationY: (arg0: number) => void;
  setRotationZ: (arg0: number) => void;
  rotateX: (arg0: number) => void;
  rotateY: (arg0: number) => void;
  rotateZ: (arg0: number) => void;
  getColor: () => any;
  setColor: ((arg0: SpriteColor) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  setPackedColor: (arg0: number) => void;
  getVertices: () => number[];
  getTextureRegion: () => TextureRegion | null;
  setTextureRegion: (arg0: TextureRegion) => void;
  getMaterial: () => DecalMaterial;
  setMaterial: (arg0: DecalMaterial) => void;
  setBlending: (arg0: number, arg1: number) => void;
}

export interface DecalRotation {
  x: number;
  y: number;
  z: number;
  w: number;
  idt: () => DecalRotation;
}

export interface NinePatchConstructor {
  new (arg0: RegionTexture | TextureRegion | NinePatch): NinePatch;
  new (arg0: RegionTexture | TextureRegion | NinePatch, arg1: SpriteColor): NinePatch;
  new (
    arg0: RegionTexture | TextureRegion,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ): NinePatch;
  new (arg0: (TextureRegion | null)[]): NinePatch;
  new (...arg0: (TextureRegion | null)[]): NinePatch;
  readonly TOP_LEFT: number;
  readonly TOP_CENTER: number;
  readonly TOP_RIGHT: number;
  readonly MIDDLE_LEFT: number;
  readonly MIDDLE_CENTER: number;
  readonly MIDDLE_RIGHT: number;
  readonly BOTTOM_LEFT: number;
  readonly BOTTOM_CENTER: number;
  readonly BOTTOM_RIGHT: number;
}

export interface BatchConstants {
  readonly X1: number;
  readonly Y1: number;
  readonly C1: number;
  readonly U1: number;
  readonly V1: number;
  readonly X2: number;
  readonly Y2: number;
  readonly C2: number;
  readonly U2: number;
  readonly V2: number;
  readonly X3: number;
  readonly Y3: number;
  readonly C3: number;
  readonly U3: number;
  readonly V3: number;
  readonly X4: number;
  readonly Y4: number;
  readonly C4: number;
  readonly U4: number;
  readonly V4: number;
}

export interface Usage {
  readonly Position: number;
  readonly ColorUnpacked: number;
  readonly ColorPacked: number;
  readonly Normal: number;
  readonly TextureCoordinates: number;
  readonly Generic: number;
  readonly BoneWeight: number;
  readonly Tangent: number;
  readonly BiNormal: number;
}

export interface Version {
  readonly VERSION: string;
  readonly MAJOR: number;
  readonly MINOR: number;
  readonly REVISION: number;
  isHigher: (arg0: number, arg1: number, arg2: number) => boolean;
  isHigherEqual: (arg0: number, arg1: number, arg2: number) => boolean;
  isLower: (arg0: number, arg1: number, arg2: number) => boolean;
  isLowerEqual: (arg0: number, arg1: number, arg2: number) => boolean;
}

export interface HttpMethods {
  readonly HEAD: string;
  readonly GET: string;
  readonly POST: string;
  readonly PUT: string;
  readonly PATCH: string;
  readonly DELETE: string;
}

export interface Keys {
  readonly ANY_KEY: number;
  readonly NUM_0: number;
  readonly NUM_1: number;
  readonly NUM_2: number;
  readonly NUM_3: number;
  readonly NUM_4: number;
  readonly NUM_5: number;
  readonly NUM_6: number;
  readonly NUM_7: number;
  readonly NUM_8: number;
  readonly NUM_9: number;
  readonly A: number;
  readonly ALT_LEFT: number;
  readonly ALT_RIGHT: number;
  readonly APOSTROPHE: number;
  readonly AT: number;
  readonly B: number;
  readonly BACK: number;
  readonly BACKSLASH: number;
  readonly C: number;
  readonly CALL: number;
  readonly CAMERA: number;
  readonly CAPS_LOCK: number;
  readonly CLEAR: number;
  readonly COMMA: number;
  readonly D: number;
  readonly DEL: number;
  readonly BACKSPACE: number;
  readonly FORWARD_DEL: number;
  readonly DPAD_CENTER: number;
  readonly DPAD_DOWN: number;
  readonly DPAD_LEFT: number;
  readonly DPAD_RIGHT: number;
  readonly DPAD_UP: number;
  readonly CENTER: number;
  readonly DOWN: number;
  readonly LEFT: number;
  readonly RIGHT: number;
  readonly UP: number;
  readonly E: number;
  readonly ENDCALL: number;
  readonly ENTER: number;
  readonly ENVELOPE: number;
  readonly EQUALS: number;
  readonly EXPLORER: number;
  readonly F: number;
  readonly FOCUS: number;
  readonly G: number;
  readonly GRAVE: number;
  readonly H: number;
  readonly HEADSETHOOK: number;
  readonly HOME: number;
  readonly I: number;
  readonly J: number;
  readonly K: number;
  readonly L: number;
  readonly LEFT_BRACKET: number;
  readonly M: number;
  readonly MEDIA_FAST_FORWARD: number;
  readonly MEDIA_NEXT: number;
  readonly MEDIA_PLAY_PAUSE: number;
  readonly MEDIA_PREVIOUS: number;
  readonly MEDIA_REWIND: number;
  readonly MEDIA_STOP: number;
  readonly MENU: number;
  readonly MINUS: number;
  readonly MUTE: number;
  readonly N: number;
  readonly NOTIFICATION: number;
  readonly NUM: number;
  readonly O: number;
  readonly P: number;
  readonly PAUSE: number;
  readonly PERIOD: number;
  readonly PLUS: number;
  readonly POUND: number;
  readonly POWER: number;
  readonly PRINT_SCREEN: number;
  readonly Q: number;
  readonly R: number;
  readonly RIGHT_BRACKET: number;
  readonly S: number;
  readonly SCROLL_LOCK: number;
  readonly SEARCH: number;
  readonly SEMICOLON: number;
  readonly SHIFT_LEFT: number;
  readonly SHIFT_RIGHT: number;
  readonly SLASH: number;
  readonly SOFT_LEFT: number;
  readonly SOFT_RIGHT: number;
  readonly SPACE: number;
  readonly STAR: number;
  readonly SYM: number;
  readonly T: number;
  readonly TAB: number;
  readonly U: number;
  readonly UNKNOWN: number;
  readonly V: number;
  readonly VOLUME_DOWN: number;
  readonly VOLUME_UP: number;
  readonly W: number;
  readonly X: number;
  readonly Y: number;
  readonly Z: number;
  readonly META_ALT_LEFT_ON: number;
  readonly META_ALT_ON: number;
  readonly META_ALT_RIGHT_ON: number;
  readonly META_SHIFT_LEFT_ON: number;
  readonly META_SHIFT_ON: number;
  readonly META_SHIFT_RIGHT_ON: number;
  readonly META_SYM_ON: number;
  readonly CONTROL_LEFT: number;
  readonly CONTROL_RIGHT: number;
  readonly ESCAPE: number;
  readonly END: number;
  readonly INSERT: number;
  readonly PAGE_UP: number;
  readonly PAGE_DOWN: number;
  readonly PICTSYMBOLS: number;
  readonly SWITCH_CHARSET: number;
  readonly BUTTON_CIRCLE: number;
  readonly BUTTON_A: number;
  readonly BUTTON_B: number;
  readonly BUTTON_C: number;
  readonly BUTTON_X: number;
  readonly BUTTON_Y: number;
  readonly BUTTON_Z: number;
  readonly BUTTON_L1: number;
  readonly BUTTON_R1: number;
  readonly BUTTON_L2: number;
  readonly BUTTON_R2: number;
  readonly BUTTON_THUMBL: number;
  readonly BUTTON_THUMBR: number;
  readonly BUTTON_START: number;
  readonly BUTTON_SELECT: number;
  readonly BUTTON_MODE: number;
  readonly NUMPAD_0: number;
  readonly NUMPAD_1: number;
  readonly NUMPAD_2: number;
  readonly NUMPAD_3: number;
  readonly NUMPAD_4: number;
  readonly NUMPAD_5: number;
  readonly NUMPAD_6: number;
  readonly NUMPAD_7: number;
  readonly NUMPAD_8: number;
  readonly NUMPAD_9: number;
  readonly NUMPAD_DIVIDE: number;
  readonly NUMPAD_MULTIPLY: number;
  readonly NUMPAD_SUBTRACT: number;
  readonly NUMPAD_ADD: number;
  readonly NUMPAD_DOT: number;
  readonly NUMPAD_COMMA: number;
  readonly NUMPAD_ENTER: number;
  readonly NUMPAD_EQUALS: number;
  readonly NUMPAD_LEFT_PAREN: number;
  readonly NUMPAD_RIGHT_PAREN: number;
  readonly NUM_LOCK: number;
  readonly WORLD_1: number;
  readonly WORLD_2: number;
  readonly COLON: number;
  readonly F1: number;
  readonly F2: number;
  readonly F3: number;
  readonly F4: number;
  readonly F5: number;
  readonly F6: number;
  readonly F7: number;
  readonly F8: number;
  readonly F9: number;
  readonly F10: number;
  readonly F11: number;
  readonly F12: number;
  readonly F13: number;
  readonly F14: number;
  readonly F15: number;
  readonly F16: number;
  readonly F17: number;
  readonly F18: number;
  readonly F19: number;
  readonly F20: number;
  readonly F21: number;
  readonly F22: number;
  readonly F23: number;
  readonly F24: number;
  readonly MAX_KEYCODE: number;
  toString: (arg0: number) => string | null;
  valueOf: (arg0: string | null) => number;
}

export interface Buttons {
  readonly LEFT: number;
  readonly RIGHT: number;
  readonly MIDDLE: number;
  readonly BACK: number;
  readonly FORWARD: number;
}

export interface ApplicationLevels {
  readonly LOG_NONE: number;
  readonly LOG_DEBUG: number;
  readonly LOG_INFO: number;
  readonly LOG_ERROR: number;
}

export interface ReflectedMember {
  getName: () => string;
  getDeclaringClass: () => any;
  isAccessible: () => boolean;
  setAccessible: (arg0: boolean) => void;
  isDefaultAccess: () => boolean;
  isPrivate: () => boolean;
  isPublic: () => boolean;
  isProtected: () => boolean;
  isStatic: () => boolean;
  isFinal: () => boolean;
  isAnnotationPresent: (arg0: unknown) => boolean;
  getDeclaredAnnotations: () => Annotation[];
  getDeclaredAnnotation: (arg0: unknown) => Annotation | null;
}

export interface Batch {
  draw: ((arg0: any, arg1: number, arg2: number) => void) &
    ((arg0: any, arg1: number[], arg2: number, arg3: number) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: unknown) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: any,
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
      arg0: any,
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
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: boolean,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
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
      arg14: boolean,
      arg15: boolean
    ) => void);
  begin: () => void;
  end: () => void;
  flush: () => void;
  dispose: () => void;
  isDrawing: () => boolean;
  setColor: ((arg0: { r: number; g: number; b: number; a: number }) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getColor: () => any;
  setPackedColor: (arg0: number) => void;
  getPackedColor: () => number;
  enableBlending: () => void;
  disableBlending: () => void;
  isBlendingEnabled: () => boolean;
  setBlendFunction: (arg0: number, arg1: number) => void;
  setBlendFunctionSeparate: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  getBlendSrcFunc: () => number;
  getBlendDstFunc: () => number;
  getBlendSrcFuncAlpha: () => number;
  getBlendDstFuncAlpha: () => number;
  getProjectionMatrix: () => any;
  getTransformMatrix: () => any;
  setProjectionMatrix: (arg0: unknown) => void;
  setTransformMatrix: (arg0: unknown) => void;
  setShader: (arg0: any) => void;
  getShader: () => any;
}

export interface PolygonBatch {
  begin: () => void;
  end: () => void;
  flush: () => void;
  dispose: () => void;
  isDrawing: () => boolean;
  setColor: ((arg0: { r: number; g: number; b: number; a: number }) => void) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => void);
  getColor: () => any;
  setPackedColor: (arg0: number) => void;
  getPackedColor: () => number;
  enableBlending: () => void;
  disableBlending: () => void;
  isBlendingEnabled: () => boolean;
  setBlendFunction: (arg0: number, arg1: number) => void;
  setBlendFunctionSeparate: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number
  ) => void;
  getBlendSrcFunc: () => number;
  getBlendDstFunc: () => number;
  getBlendSrcFuncAlpha: () => number;
  getBlendDstFuncAlpha: () => number;
  getProjectionMatrix: () => any;
  getTransformMatrix: () => any;
  setProjectionMatrix: (arg0: unknown) => void;
  setTransformMatrix: (arg0: unknown) => void;
  setShader: (arg0: any) => void;
  getShader: () => any;
  draw: ((arg0: any, arg1: number, arg2: number) => void) &
    ((arg0: any, arg1: number[], arg2: number, arg3: number) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: unknown) => void) &
    ((arg0: any, arg1: number, arg2: number, arg3: number, arg4: number) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number
    ) => void) &
    ((
      arg0: any,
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
      arg0: any,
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
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: number,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
      arg1: number,
      arg2: number,
      arg3: number,
      arg4: number,
      arg5: number,
      arg6: number,
      arg7: number,
      arg8: number,
      arg9: boolean,
      arg10: boolean
    ) => void) &
    ((
      arg0: any,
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
      arg14: boolean,
      arg15: boolean
    ) => void) &
    ((
      arg0: any,
      arg1: number[],
      arg2: number,
      arg3: number,
      arg4: number[],
      arg5: number,
      arg6: number
    ) => void);
}

export type MapSelection<T> = {
  size: number;
  items: T[];
  get: (arg0: number) => T;
  clear: () => void;
  add: (arg0: T | null) => void;
  iterator: () => MapCursor<T | null>;
};

export interface MapPoint {
  x: number;
  y: number;
}

export interface MapCircle {
  x: number;
  y: number;
  radius: number;
}

export type AtlasList<T> = {
  size: number;
  items: T[];
  add: (arg0: T) => void;
  get: (arg0: number) => T;
  first: () => T;
  peek: () => T;
  clear: () => void;
};

export interface AtlasTextures {
  size: number;
  contains: (arg0: RegionTexture) => boolean;
  add: (arg0: RegionTexture) => boolean;
  remove: (arg0: RegionTexture) => boolean;
  first: () => RegionTexture;
}

export interface AtlasValue {
  name: () => string;
  ordinal: () => number;
}

export interface AtlasPageData {
  texture: unknown;
  textureFile: unknown;
  name: string | null;
  width: number;
  height: number;
  useMipMaps: boolean;
  pma: boolean;
  format: AtlasValue | null;
  minFilter: AtlasValue | null;
  magFilter: AtlasValue | null;
  uWrap: AtlasValue | null;
  vWrap: AtlasValue | null;
}

export interface AtlasEntryData {
  page: AtlasPageData | null;
  name: string | null;
  left: number;
  top: number;
  width: number;
  height: number;
  offsetX: number;
  offsetY: number;
  originalWidth: number;
  originalHeight: number;
  degrees: number;
  rotate: boolean;
  index: number;
  flip: boolean;
  names: string[] | null;
  values: number[][] | null;
}

export type Map = GdxMap;
export type ApplicationType = EnumValue;
export type FileType = EnumValue;
export type GraphicsType = EnumValue;
export type OnscreenKeyboardType = EnumValue;
export type Orientation = EnumValue;
export type Peripheral = EnumValue;
export type VibrationType = EnumValue;
export type Protocol = EnumValue;
export type SystemCursor = EnumValue;
export type VertexDataType = EnumValue;
export type Blending = EnumValue;
export type Filter = EnumValue;
export type TextureDataType = EnumValue;
export type WrapState = EnumValue;
export type SpawnEllipseSide = EnumValue;
export type SpawnShape = EnumValue;
export type SpriteMode = EnumValue;
export type MaterialType = EnumValue;
export type AlignMode = EnumValue;
export type ParticleType = EnumValue;
export type EmissionMode = EnumValue;
export type HdpiMode = EnumValue;
export type PlaneSide = EnumValue;
export type Touchable = EnumValue;
export type Debug = EnumValue;
export type TokenType = EnumValue;
export type ValueType = EnumValue;
export type Application = any;
export type ClassReflection = object;
export type ArrayReflection = object;
export type Null = object;

export interface Cursor {
  dispose: () => void;
}

export declare const Animation: {
  new <T>(arg0: number, arg1: FrameSource<T> | T[], arg2?: FrameOrder): Animation<T>;
  new <T>(arg0: number, ...arg1: T[]): Animation<T>;
};
export declare const Justify: JustifyEnum;
export declare const OutputType: OutputTypeEnum;
export declare const ValueType: ValueTypeEnum;
export declare const TokenType: TokenTypeEnum;
export declare const Debug: DebugEnum;
export declare const Touchable: TouchableEnum;
export declare const PlaneSide: PlaneSideEnum;
export declare const TiledMapTileMapObject: {
  new (arg0: TiledMapTile, arg1: boolean, arg2: boolean): TiledMapTileMapObject;
};
export declare const TiledMapImageLayer: {
  new (
    arg0: TextureRegion | null,
    arg1: number,
    arg2: number,
    arg3: boolean,
    arg4: boolean
  ): TiledMapImageLayer;
};
export declare const StaticTiledMapTile: StaticTiledMapTileConstructor;
export declare const TiledMapTile: object;
export declare const Sprite: {
  new (): Sprite;
  new (arg0: Sprite | TextureRegion | RegionTexture): Sprite;
  new (arg0: RegionTexture, arg1: number, arg2: number): Sprite;
  new (
    arg0: TextureRegion | RegionTexture,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ): Sprite;
};
export declare const TextureRegion: TextureRegionConstructor;
export declare const AtlasSprite: {
  new (arg0: AtlasRegion | AtlasSprite): AtlasSprite;
};
export declare const AtlasRegion: {
  new (arg0: TextureRegion): AtlasRegion;
  new (
    arg0: RegionTexture,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number
  ): AtlasRegion;
};
export declare const TextureAtlasData: {
  new (): TextureAtlasData;
  new (arg0: AtlasFile, arg1: AtlasFile, arg2: boolean): TextureAtlasData;
};
export declare const TextureAtlas: {
  new (arg0?: TextureAtlasData): TextureAtlas;
  new (arg0: string): TextureAtlas;
  new (arg0: AtlasFile, arg1?: boolean): TextureAtlas;
  new (arg0: AtlasFile, arg1: AtlasFile, arg2?: boolean): TextureAtlas;
};
export declare const PolygonSprite: {
  new (arg0: PolygonRegion | PolygonSprite): PolygonSprite;
};
export declare const PolygonRegion: {
  new (arg0: TextureRegion, arg1: number[], arg2: number[]): PolygonRegion;
};
export declare const BlendMode: BlendModeEnum;
export declare const ShapeType: ShapeTypeEnum;
export declare const HdpiMode: HdpiModeEnum;
export declare const Triangle: {
  new (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number
  ): Triangle;
  pick: (
    arg0: number,
    arg1: number,
    arg2: number,
    arg3: number,
    arg4: number,
    arg5: number,
    arg6: number,
    arg7: number,
    arg8: number,
    arg9: Vector3
  ) => Vector3;
};
export declare const MeshSpawnShapeValue: {
  new (arg0?: MeshSpawnShapeValue): any;
  readonly Triangle: any;
};
export declare const WeightMeshSpawnShapeValue: {
  new (arg0?: WeightMeshSpawnShapeValue): WeightMeshSpawnShapeValue;
};
export declare const UnweightedMeshSpawnShapeValue: {
  new (arg0?: UnweightedMeshSpawnShapeValue): UnweightedMeshSpawnShapeValue;
};
export declare const SpawnShapeValue: { new (arg0?: SpawnShapeValue): any };
export declare const PrimitiveSpawnShapeValue: {
  new (arg0?: PrimitiveSpawnShapeValue): any;
};
export declare const EllipseSpawnShapeValue: {
  new (arg0?: EllipseSpawnShapeValue): EllipseSpawnShapeValue;
};
export declare const CylinderSpawnShapeValue: {
  new (arg0?: CylinderSpawnShapeValue): CylinderSpawnShapeValue;
};
export declare const RectangleSpawnShapeValue: {
  new (arg0?: RectangleSpawnShapeValue): RectangleSpawnShapeValue;
};
export declare const LineSpawnShapeValue: {
  new (arg0?: LineSpawnShapeValue): LineSpawnShapeValue;
};
export declare const PointSpawnShapeValue: {
  new (arg0?: PointSpawnShapeValue): PointSpawnShapeValue;
};
export declare const GradientColorValue: { new (): GradientColorValue };
export declare const ScaledNumericValue: { new (): ScaledNumericValue };
export declare const RangedNumericValue: { new (): RangedNumericValue };
export declare const NumericValue: { new (): NumericValue };
export declare const ParticleValue: { new (arg0?: ParticleValue): ParticleValue };
export declare const SpawnSide: SpawnSideEnum;
export declare const EmissionMode: EmissionModeEnum;
export declare const ParticleType: ParticleTypeEnum;
export declare const AlignMode: AlignModeEnum;
export declare const MaterialType: MaterialTypeEnum;
export declare const ImageFormat: ImageFormatEnum;
export declare const SpriteMode: SpriteModeEnum;
export declare const SpawnShape: SpawnShapeEnum;
export declare const SpawnEllipseSide: SpawnEllipseSideEnum;
export declare const WrapState: WrapStateEnum;
export declare const PlayMode: PlayModeEnum;
export declare const TextureDataType: TextureDataTypeEnum;
export declare const TextureWrap: TextureWrapEnum;
export declare const TextureFilter: TextureFilterEnum;
export declare const Format: FormatEnum;
export declare const Filter: FilterEnum;
export declare const Blending: BlendingEnum;
export declare const VertexDataType: VertexDataTypeEnum;
export declare const SystemCursor: SystemCursorEnum;
export declare const CubemapSide: CubemapSideEnum;
export declare const Protocol: ProtocolEnum;
export declare const VibrationType: VibrationTypeEnum;
export declare const Peripheral: PeripheralEnum;
export declare const Orientation: OrientationEnum;
export declare const OnscreenKeyboardType: OnscreenKeyboardTypeEnum;
export declare const GraphicsType: GraphicsTypeEnum;
export declare const FileType: FileTypeEnum;
export declare const ApplicationType: ApplicationTypeEnum;
export declare const ClassReflection: {
  new (): object;
  getInterfaces: (arg0: unknown) => any[];
  getConstructors: (arg0: unknown) => Constructor[];
  isAnnotationPresent: (arg0: unknown, arg1: unknown) => boolean;
  getAnnotation: (arg0: unknown, arg1: unknown) => Annotation | null;
  getAnnotations: (arg0: unknown) => Annotation[];
  getFields: (arg0: unknown) => Field[];
  getMethods: (arg0: unknown) => Method[];
  getField: (arg0: unknown, arg1: string) => Field;
  getMethod: (arg0: unknown, arg1: string, ...arg2: any[]) => Method;
  getDeclaredAnnotation: (arg0: unknown, arg1: unknown) => Annotation | null;
  getDeclaredAnnotations: (arg0: unknown) => Annotation[];
  getDeclaredFields: (arg0: unknown) => Field[];
  getDeclaredMethods: (arg0: unknown) => Method[];
  getDeclaredField: (arg0: unknown, arg1: string) => Field;
  getDeclaredMethod: (arg0: unknown, arg1: string, ...arg2: any[]) => Method;
  forName: (arg0: string, arg1?: unknown) => any;
  isArray: (arg0: unknown) => boolean;
  isPrimitive: (arg0: unknown) => boolean;
  isAnnotation: (arg0: unknown) => boolean;
  isInterface: (arg0: unknown) => boolean;
  isAbstract: (arg0: unknown) => boolean;
  getComponentType: (arg0: unknown) => any;
  getConstructor: (arg0: unknown, ...arg1: any[]) => Constructor;
  getDeclaredConstructor: (arg0: unknown, ...arg1: any[]) => Constructor;
  getSimpleName: (arg0: unknown) => string;
  isEnum: (arg0: unknown) => boolean;
  isMemberClass: (arg0: unknown) => boolean;
  isStaticClass: (arg0: unknown) => boolean;
  getEnumConstants: (arg0: unknown) => unknown[] | null;
  isInstance: (arg0: unknown, arg1: unknown) => boolean;
  isAssignableFrom: (arg0: unknown, arg1: unknown) => boolean;
  newInstance: (arg0: unknown) => any;
};
export declare const ArrayReflection: {
  new (): object;
  newInstance: (arg0: unknown, arg1: number) => any;
  getLength: (arg0: any) => number;
  get: (arg0: any, arg1: number) => any;
  set: (arg0: any, arg1: number, arg2: any) => void;
};
export declare const Constructor: object;
export declare const Annotation: object;
export declare const Method: object;
export declare const Field: object;
export declare const Null: object;
export declare const Base: Base & { new (): Base };
export declare const ReflectionException: {
  new (arg0?: unknown, arg1?: unknown): ReflectionException;
};
export declare const SerializationException: {
  new (arg0?: unknown, arg1?: unknown): SerializationException;
};
export declare const GdxRuntimeException: {
  new (arg0: unknown, arg1?: unknown): GdxRuntimeException;
};
export declare const CRC: { new (): CRC; readonly Table: number[] };
export declare const DataBuffer: { new (arg0?: number): DataBuffer };
export declare const DataOutput: { new (arg0: unknown): DataOutput };
export declare const DataInput: { new (arg0: unknown): DataInput };
export declare const LittleEndianInputStream: {
  new (arg0: unknown): LittleEndianInputStream;
};
export declare const OptimizedByteArrayOutputStream: {
  new (arg0: number): OptimizedByteArrayOutputStream;
};
export declare const StreamUtils: {
  new (): StreamUtils;
  readonly DEFAULT_BUFFER_SIZE: number;
  readonly EMPTY_BYTES: number[];
  copyStream: ((arg0: unknown, arg1: ByteTarget, arg2?: number | number[]) => void) &
    ((arg0: unknown, arg1: unknown, arg2?: any) => any);
  copyStreamToByteArray: (arg0: unknown, arg1?: number) => number[];
  copyStreamToString: (arg0: unknown, arg1?: number, arg2?: string | null) => string;
  closeQuietly: (arg0: { close: () => void } | null) => void;
};
export declare const QuadTreeFloat: QuadTreeFloatConstructor;
export declare const Logger: {
  new (arg0: string, arg1?: number): Logger;
  readonly NONE: number;
  readonly ERROR: number;
  readonly INFO: number;
  readonly DEBUG: number;
};
export declare const Align: Align;
export declare const RepeatAction: RepeatAction;
export declare const HttpStatus: HttpStatusConstructor;
export declare const HttpResponseHeader: HttpResponseHeader;
export declare const HttpRequestHeader: HttpRequestHeader;
export declare const Cell: CellConstructor;
export declare const TiledMapTileSets: TiledMapTileSetsConstructor;
export declare const TiledMapTileSet: TiledMapTileSetConstructor;
export declare const TiledMapTileLayer: TiledMapTileLayerConstructor;
export declare const MapLayer: MapLayerConstructor;
export declare const MapGroupLayer: MapGroupLayerConstructor;
export declare const TextureMapObject: TextureMapObjectConstructor;
export declare const TextMapObject: TextMapObjectConstructor;
export declare const PolylineMapObject: PolylineMapObjectConstructor;
export declare const PolygonMapObject: PolygonMapObjectConstructor;
export declare const PointMapObject: PointMapObjectConstructor;
export declare const EllipseMapObject: EllipseMapObjectConstructor;
export declare const CircleMapObject: CircleMapObjectConstructor;
export declare const RectangleMapObject: RectangleMapObjectConstructor;
export declare const MapLayers: MapLayersConstructor;
export declare const TiledMap: TiledMapConstructor;
export declare const Map: MapConstructor;
export declare const MapObjects: MapObjectsConstructor;
export declare const MapObject: MapObjectConstructor;
export declare const MapProperties: MapPropertiesConstructor;
export declare const RemoteSender: RemoteSender;
export declare const ShaderProgram: ShaderProgramConstructor;
export declare const MeshBuilder: MeshBuilder;
export declare const ParticleChannels: ParticleChannelsConstructor;
export declare const DecalMaterial: DecalMaterialConstructor;
export declare const Decal: DecalConstructor;
export declare const NinePatch: NinePatchConstructor;
export declare const PolygonBatch: {};
export declare const Batch: BatchConstants;
export declare const Usage: Usage & { new (): object };
export declare const Version: Version & { new (): object };
export declare const HttpMethods: HttpMethods;
export declare const Keys: Keys & { new (): object };
export declare const Buttons: Buttons & { new (): object };
export declare const Cursor: object;
export declare const Application: ApplicationLevels;
