// Generated from the ZX01 image descriptor table.
export interface ColorConstructor {
  new (): Color;
  new (arg0: number): Color;
  new (arg0: Color | null): Color;
  new (arg0: number, arg1: number, arg2: number, arg3: number): Color;
  valueOf: (arg0: string | null, arg1?: Color) => Color;
  alpha: (arg0: number) => number;
  luminanceAlpha: (arg0: number, arg1: number) => number;
  toIntBits: (arg0: number, arg1: number, arg2: number, arg3: number) => number;
  toFloatBits: (arg0: number, arg1: number, arg2: number, arg3: number) => number;
  toFloatBitsWhole: (arg0: number, arg1: number, arg2: number, arg3: number) => number;
  toFloatBitsFloat: (arg0: number, arg1: number, arg2: number, arg3: number) => number;
  abgr8888ToColorWhole: (arg0: Color, arg1: number) => void;
  abgr8888ToColorFloat: (arg0: Color, arg1: number) => void;
  rgb565: ((arg0: Color) => number) &
    ((arg0: number, arg1: number, arg2: number) => number);
  rgba4444: ((arg0: Color) => number) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => number);
  rgb888: ((arg0: Color) => number) &
    ((arg0: number, arg1: number, arg2: number) => number);
  rgba8888: ((arg0: Color) => number) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => number);
  argb8888: ((arg0: Color) => number) &
    ((arg0: number, arg1: number, arg2: number, arg3: number) => number);
  rgb565ToColor: (arg0: Color, arg1: number) => void;
  rgba4444ToColor: (arg0: Color, arg1: number) => void;
  rgb888ToColor: (arg0: Color, arg1: number) => void;
  rgba8888ToColor: (arg0: Color, arg1: number) => void;
  argb8888ToColor: (arg0: Color, arg1: number) => void;
  abgr8888ToColor: (arg0: Color, arg1: number) => void;
  readonly WHITE_FLOAT_BITS: number;
  readonly WHITE: Color;
  readonly LIGHT_GRAY: Color;
  readonly GRAY: Color;
  readonly DARK_GRAY: Color;
  readonly BLACK: Color;
  readonly CLEAR: Color;
  readonly CLEAR_WHITE: Color;
  readonly BLUE: Color;
  readonly NAVY: Color;
  readonly ROYAL: Color;
  readonly SLATE: Color;
  readonly SKY: Color;
  readonly CYAN: Color;
  readonly TEAL: Color;
  readonly GREEN: Color;
  readonly CHARTREUSE: Color;
  readonly LIME: Color;
  readonly FOREST: Color;
  readonly OLIVE: Color;
  readonly YELLOW: Color;
  readonly GOLD: Color;
  readonly GOLDENROD: Color;
  readonly ORANGE: Color;
  readonly BROWN: Color;
  readonly TAN: Color;
  readonly FIREBRICK: Color;
  readonly RED: Color;
  readonly SCARLET: Color;
  readonly CORAL: Color;
  readonly SALMON: Color;
  readonly PINK: Color;
  readonly MAGENTA: Color;
  readonly PURPLE: Color;
  readonly VIOLET: Color;
  readonly MAROON: Color;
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
  fromHsv: (arg0: number | number[], arg1?: number, arg2?: number) => Color;
  toHsv: (arg0: number[]) => number[];
}

export interface NumberUtils {}

export declare const Color: ColorConstructor;
export declare const NumberUtils: {
  new (): NumberUtils;
  floatToIntBits: (arg0: number) => number;
  floatToRawIntBits: (arg0: number) => number;
  floatToIntColor: (arg0: number) => number;
  doubleToLongBits: (arg0: number) => number;
  longBitsToDouble: (arg0: number | bigint) => number;
  intToFloatColor: (arg0: number) => number;
  intBitsToFloat: (arg0: number) => number;
};
