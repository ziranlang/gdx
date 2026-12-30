// Generated from the ZX01 image descriptor table.
export interface Monitor {
  readonly virtualX: number;
  readonly virtualY: number;
  readonly name: string;
}

export interface DisplayMode {
  readonly width: number;
  readonly height: number;
  readonly refreshRate: number;
  readonly bitsPerPixel: number;
  toString: () => string;
}

export type AbstractGraphics = any & {};
export type AbstractInput = any & {
  pressedKeys: boolean[];
  justPressedKeys: boolean[];
  pressedKeyCount: number;
  keyJustPressed: boolean;
};

export interface TextInputListener {
  input: (arg0: string) => void;
  canceled: () => void;
}

export interface KeyboardHeightObserver {
  onKeyboardHeightChanged: (arg0: number) => void;
  onKeyboardShow: (arg0: number) => void;
  onKeyboardHide: () => void;
}

export interface OnCompletionListener {
  onCompletion: (arg0: any) => void;
}

export declare const OnCompletionListener: object;
export declare const AudioRecorder: object;
export declare const AudioDevice: object;
export declare const KeyboardHeightObserver: object;
export declare const TextInputListener: object;
export declare const Audio: object;
export declare const Input: object;
export declare const Monitor: {
  new (arg0: number, arg1: number, arg2: string): Monitor;
};
export declare const DisplayMode: {
  new (arg0: number, arg1: number, arg2: number, arg3: number): DisplayMode;
};
export declare const AbstractGraphics: { new (): AbstractGraphics };
export declare const AbstractInput: { new (): AbstractInput };
