import type { Resource } from "ziran";

export interface Sound {
  play(volume?: number): number;
  loop(volume?: number): number;
  stop(id?: number): void;
  pause(id?: number): void;
  resume(id?: number): void;
  setVolume(id: number, volume: number): void;
  dispose(): void;
}

export interface Music {
  play(): void;
  stop(): void;
  pause(): void;
  isPlaying(): boolean;
  setVolume(volume: number): void;
  getVolume(): number;
  setLooping(loop: boolean): void;
  isLooping(): boolean;
  dispose(): void;
}

export interface Audio {
  newSound(resource: Resource): Sound;
  newMusic(resource: Resource): Music;
}
