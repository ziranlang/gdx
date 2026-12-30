#include "../ui/components.h"
#include "type_registry.h"

#define SOUND_NAME "com.badlogic.gdx.audio.Sound"
#define MUSIC_NAME "com.badlogic.gdx.audio.Music"

/* Keep audio in a separate entry so math and drawing never require a sink. */
enum {
  PLAY,
  LOOP,
  STOP,
  PAUSE,
  RESUME,
  VOLUME,
  DISPOSE,
  PLAYING,
  GET_VOLUME,
  SET_LOOP,
  GET_LOOP
};

static zx_value play, stop, pause_voice, resume, playing, volume;

static zx_value audio_op(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), id = u_at(args, 0);
  int op = u_int(binding, 1), music = u_int(binding, 2);
  zx_value resource = u_get(self, "resource"), voices = u_get(self, "voices");
  if (u_is_undefined(resource)) {
    if (op == DISPOSE) {
      return zxv_undefined();
    }
    zxv_throw(zxv_string("Sound or music already disposed"));
  }
  if (op == GET_LOOP) {
    return u_get(self, "loop");
  }
  if (op == GET_VOLUME) {
    return u_get(self, "volume");
  }
  /* The provider reports a paused voice as silent. Keep its ID so resume
   * can address it, and drop completed voices before starting another. */
  if (op == PLAY || op == LOOP || op == PLAYING || op == SET_LOOP || op == PAUSE) {
    zx_value live = zxv_array();
    for (size_t i = 0; i < u_length(voices); i++) {
      zx_value item = u_at(voices, i);
      if (zxv_truth(u_get(item, "paused")) ||
          zxv_truth(zxv_call1(playing, u_get(item, "id")))) {
        u_push(live, item);
      }
    }
    voices = live;
    u_set(self, "voices", live);
  }
  if (op == PLAYING) {
    return zxv_boolean(u_length(voices) &&
                       !zxv_truth(u_get(u_at(voices, 0), "paused")));
  }
  if (op == SET_LOOP) {
    if (u_length(voices)) {
      zxv_throw(zxv_string("Set looping before playback"));
    }
    u_set(self, "loop", id);
    return zxv_undefined();
  }
  if (op == PLAY || op == LOOP) {
    if (music && u_length(voices)) {
      zx_value current = u_at(voices, 0);
      if (zxv_truth(u_get(current, "paused"))) {
        zxv_call1(resume, u_get(current, "id"));
        u_set(current, "paused", zxv_boolean(0));
      }
      return zxv_undefined();
    }
    zx_value gain = music                ? u_get(self, "volume")
                    : u_is_undefined(id) ? zxv_number(1)
                                         : id;
    zx_value loop = music ? u_get(self, "loop") : zxv_boolean(op == LOOP);
    zx_value voice =
        zxv_call2(play, resource, zxv_record("volume", gain, "loop", loop));
    if (!zxv_is_number(voice) || zxv_as_number(voice) <= 0) {
      if (music) {
        zxv_throw(zxv_string("Audio provider could not start music"));
      }
      return zxv_number(-1);
    }
    u_push(voices, zxv_record("id", voice, "paused", zxv_boolean(0)));
    return music ? zxv_undefined() : voice;
  }
  if (music && op == VOLUME) {
    u_set(self, "volume", id);
  }
  zx_value remaining = zxv_array();
  for (size_t i = 0; i < u_length(voices); i++) {
    zx_value item = u_at(voices, i), voice = u_get(item, "id");
    if (music || u_is_undefined(id) || zxv_equal(voice, id)) {
      if (op == STOP || op == DISPOSE) {
        zxv_call1(stop, voice);
        continue;
      }
      if (op == VOLUME) {
        zxv_call2(volume, voice, music ? id : u_at(args, 1));
      }
      if (op == PAUSE) {
        zxv_call1(pause_voice, voice);
        u_set(item, "paused", zxv_boolean(1));
      }
      if (op == RESUME) {
        zxv_call1(resume, voice);
        u_set(item, "paused", zxv_boolean(0));
      }
    }
    u_push(remaining, item);
  }
  u_set(self, "voices", remaining);
  if (op == DISPOSE) {
    u_set(self, "resource", zxv_undefined());
  }
  return zxv_undefined();
}

static zx_value audio_new(zx_value kind, zx_value args) {
  int music = zxv_truth(kind);
  zx_value self = zxv_record("resource", u_at(args, 0), "voices", zxv_array(), "loop",
                             zxv_boolean(0), "volume", zxv_number(1));
  const char *keys[] = {"play",      "loop",       "stop",     "pause",
                        "resume",    "setVolume",  "dispose",  "isPlaying",
                        "getVolume", "setLooping", "isLooping"};
  for (int i = 0; i <= GET_LOOP; i++) {
    if (music ? i != LOOP && i != RESUME : i <= DISPOSE) {
      u_set(self, keys[i], u_bind(audio_op, self, i, music));
    }
  }
  return gdx_identify(self, music ? MUSIC_NAME : SOUND_NAME);
}

static void zx_module_init(void) {
  /* Methods are bound dynamically. Describe the two distinct voice APIs in
   * the image so consumers can call the factories without casting to any. */
  zxv_type_source(
      "export interface Sound { play(volume?: number): number; "
      "loop(volume?: number): number; stop(id?: number): void; "
      "pause(id?: number): void; resume(id?: number): void; "
      "setVolume(id: number, volume: number): void; dispose(): void; }\n"
      "export interface Music { play(): void; stop(): void; pause(): void; "
      "setVolume(volume: number): void; getVolume(): number; "
      "setLooping(loop: boolean): void; isLooping(): boolean; "
      "isPlaying(): boolean; dispose(): void; }\n"
      "export interface AudioResource { readonly __ziranResource: number; "
      "readonly mime: string; }\n"
      "export interface LoadedSound { readonly __ziranAudioSound: number; }\n"
      "export interface Audio { newSound(resource: AudioResource | LoadedSound): "
      "Sound; "
      "newMusic(resource: AudioResource | LoadedSound): Music; }\n"
      "export declare const Sound: {};\n"
      "export declare const Music: {};\n"
      "export declare const audio: Audio;\n");
  play = zxv_import("ziran/audio/audio.ts", "play");
  stop = zxv_import("ziran/audio/audio.ts", "stop");
  pause_voice = zxv_import("ziran/audio/audio.ts", "pause");
  resume = zxv_import("ziran/audio/audio.ts", "resume");
  playing = zxv_import("ziran/audio/audio.ts", "isPlaying");
  volume = zxv_import("ziran/audio/audio.ts", "setVolume");
  zx_value audio = zxv_record("newSound", zxv_bind(audio_new, zxv_boolean(0)),
                              "newMusic", zxv_bind(audio_new, zxv_boolean(1)));
  u_set(zxv_import("./services.c", "services"), "audio", audio);
  zxv_export("audio", audio);
  zxv_export("Sound", gdx_register(zxv_object(), SOUND_NAME, 0, NULL));
  zxv_export("Music", gdx_register(zxv_object(), MUSIC_NAME, 0, NULL));
}
