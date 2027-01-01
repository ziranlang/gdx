// Generated from the ZX01 image descriptor table.
export interface Sound {
  play: (arg0?: number, arg1?: number, arg2?: number) => number;
  loop: (arg0?: number, arg1?: number, arg2?: number) => number;
  stop: (arg0?: number) => void;
  pause: (arg0?: number) => void;
  resume: (arg0?: number) => void;
  setVolume: (arg0: number, arg1: number) => void;
  setPitch: (arg0: number, arg1: number) => void;
  setPan: (arg0: number, arg1: number, arg2: number) => void;
  setLooping: (arg0: number, arg1: boolean) => void;
  dispose: () => void;
}

export interface Music {
  play: () => void;
  stop: () => void;
  pause: () => void;
  setVolume: (arg0: number) => void;
  getVolume: () => number;
  setPan: (arg0: number, arg1: number) => void;
  setLooping: (arg0: boolean) => void;
  isLooping: () => boolean;
  isPlaying: () => boolean;
  setPosition: (arg0: number) => void;
  getPosition: () => number;
  setOnCompletionListener: (arg0: any | ((arg0: Music) => void) | null) => void;
  dispose: () => void;
}

export interface AudioResource {
  readonly __ziranResource: number;
  readonly mime: string;
}

export interface LoadedSound {
  readonly __ziranAudioSound: number;
}

export declare const Music: {};
export declare const Sound: {};
export declare const audio: any;
