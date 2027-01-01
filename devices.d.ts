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

export type Input = any;

export interface Audio {
  newSound: (arg0: any | any | any) => any;
  newMusic: (arg0: any | any | any) => any;
  newAudioDevice: (arg0: number, arg1: boolean) => AudioDevice;
  newAudioRecorder: (arg0: number, arg1: boolean) => AudioRecorder;
  switchOutputDevice: (arg0: string | null) => boolean;
  getAvailableOutputDevices: () => string[];
  dispose: () => void;
}

export interface AudioRecorder {
  read: (arg0: number[], arg1: number, arg2: number) => void;
  dispose: () => void;
}

export interface AudioDevice {
  isMono: () => boolean;
  writeSamples: (arg0: number[], arg1: number, arg2: number) => void;
  writeShortSamples: (arg0: number[], arg1: number, arg2: number) => void;
  getLatency: () => number;
  setVolume: (arg0: number) => void;
  pause: () => void;
  resume: () => void;
  dispose: () => void;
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
