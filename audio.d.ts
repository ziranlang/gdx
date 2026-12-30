// Generated from the ZX01 image descriptor table.
export interface Audio {
  newSound: (arg0: AudioResource | LoadedSound) => Sound;
  newMusic: (arg0: AudioResource | LoadedSound) => Music;
}

export interface AudioResource {
  readonly __ziranResource: number;
  readonly mime: string;
}

export interface LoadedSound {
  readonly __ziranAudioSound: number;
}

export interface Sound {
  play: (arg0?: number) => number;
  loop: (arg0?: number) => number;
  stop: (arg0?: number) => void;
  pause: (arg0?: number) => void;
  resume: (arg0?: number) => void;
  setVolume: (arg0: number, arg1: number) => void;
  dispose: () => void;
}

export interface Music {
  play: () => void;
  stop: () => void;
  pause: () => void;
  setVolume: (arg0: number) => void;
  getVolume: () => number;
  setLooping: (arg0: boolean) => void;
  isLooping: () => boolean;
  isPlaying: () => boolean;
  dispose: () => void;
}

export declare const Music: {};
export declare const Sound: {};
export declare const audio: Audio;
