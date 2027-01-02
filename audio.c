#define _POSIX_C_SOURCE 200809L /* nanosleep */
#include "../ui/components.h"
#include "type_registry.h"
#include "audio_host.h"
#include "value.h"
#include "float_text.h"
#include "audio_voice.h"
#include "audio_stream.h"

/* Keep audio in a separate entry so math and drawing never require a sink. */
#define SOUND_NAME "com.badlogic.gdx.audio.Sound"
#define MUSIC_NAME "com.badlogic.gdx.audio.Music"

/* A sound that a browser still decodes gives numbers from here on, which no voice of
 * the service has. */
#define WAITING_ID 1099511627776.0

/* Everything with a voice: the host lets it end, rest and go on. */
static zx_value sounding;
static double next_waiting;

static void sounding_add(zx_value self) {
  for (int i = 0; i < zxv_length(sounding); i++) {
    if (zxv_equal(u_at(sounding, i), self)) {
      return;
    }
  }
  u_push(sounding, self);
}

static void sounding_keep(zx_value self, int keep) {
  if (keep) {
    sounding_add(self);
    return;
  }
  zx_value left = zxv_array();
  for (int i = 0; i < zxv_length(sounding); i++) {
    if (!zxv_equal(u_at(sounding, i), self)) {
      u_push(left, u_at(sounding, i));
    }
  }
  sounding = left;
}

static int held(zx_value voice, const char *name) {
  return zxv_truth(u_get(voice, name));
}

static double given(zx_value args, int at, double other) {
  return u_is_undefined(u_at(args, at)) ? other : u_at_number(args, at);
}

/* ---- Sound ---- */

enum { PLAY, LOOP, STOP, PAUSE, RESUME, VOLUME, PITCH, PAN, LOOPING, DISPOSE };

static void sound_begin(zx_value voice, zx_value sound) {
  zx_value id = voice_start(sound, u_num(voice, "volume"), u_num(voice, "pitch"),
                            u_num(voice, "pan"), held(voice, "loop"));
  u_set(voice, "voice", id);
  if (held(voice, "paused")) {
    voice_do("pause", id);
  }
}

/* Forget voices that came to their end. A paused one stays. */
static zx_value sound_voices(zx_value self) {
  zx_value voices = u_get(self, "_voices"), live = zxv_array();
  for (int i = 0; i < zxv_length(voices); i++) {
    zx_value voice = u_at(voices, i), id = u_get(voice, "voice");
    if (u_is_undefined(id) || held(voice, "paused") || voice_playing(id)) {
      u_push(live, voice);
    }
  }
  u_set(self, "_voices", live);
  return live;
}

static zx_value sound_play(zx_value self, zx_value args, int loop) {
  zx_value clip = u_get(self, "_clip"), sound = clip_sound(clip);
  int waits = u_is_undefined(sound) && clip_waits(clip);
  zx_value voices = sound_voices(self);
  if (u_is_undefined(sound) && !waits) {
    return zxv_number(-1);
  }
  zx_value voice = zxv_record("volume", zxv_number(given(args, 0, 1)), "pitch",
                              zxv_number(given(args, 1, 1)), "pan",
                              zxv_number(given(args, 2, 0)), "loop", zxv_boolean(loop));
  zx_value id = zxv_number(WAITING_ID + next_waiting);
  if (waits) {
    next_waiting++;
  } else {
    sound_begin(voice, sound);
    id = u_get(voice, "voice");
    if (!zxv_truth(id)) {
      return zxv_number(-1);
    }
  }
  u_set(voice, "id", id);
  u_push(voices, voice);
  sounding_add(self);
  return id;
}

static void sound_change(zx_value voice, int op, zx_value args) {
  zx_value id = u_get(voice, "voice"), value = u_at(args, 1);
  int plays = !u_is_undefined(id);
  switch (op) {
  case PAUSE:
  case RESUME:
    u_set(voice, "paused", zxv_boolean(op == PAUSE));
    if (plays) {
      voice_do(op == PAUSE ? "pause" : "resume", id);
    }
    break;
  case PITCH:
    u_set(voice, "pitch", value);
    if (plays) {
      voice_ask("voiceState", id, "rate", value);
    }
    break;
  case LOOPING:
    u_set(voice, "loop", value);
    if (plays) {
      voice_ask("voiceState", id, "loop", zxv_boolean(zxv_truth(value)));
    }
    break;
  case PAN:
    u_set(voice, "pan", value);
    if (plays) {
      voice_pan(id, zxv_as_number(value));
    }
    value = u_at(args, 2);
    /* fall through: pan comes with a volume */
  default:
    u_set(voice, "volume", value);
    if (plays) {
      voice_ask("volume", id, "volume", value);
    }
  }
}

static zx_value sound_op(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), id = u_at(args, 0);
  int op = u_int(binding, 1);
  if (op == PLAY || op == LOOP) {
    return sound_play(self, args, op == LOOP);
  }
  zx_value voices = u_get(self, "_voices"), left = zxv_array();
  for (int i = 0; i < zxv_length(voices); i++) {
    zx_value voice = u_at(voices, i);
    if (op == DISPOSE || u_is_undefined(id) || zxv_equal(u_get(voice, "id"), id)) {
      if (op == STOP || op == DISPOSE) {
        if (!u_is_undefined(u_get(voice, "voice"))) {
          voice_do("stop", u_get(voice, "voice"));
        }
        continue;
      }
      sound_change(voice, op, args);
    }
    u_push(left, voice);
  }
  u_set(self, "_voices", left);
  if (!zxv_length(left)) {
    sounding_keep(self, 0);
  }
  if (op == DISPOSE) {
    clip_dispose(u_get(self, "_clip"));
  }
  return zxv_undefined();
}

static zx_value sound_new(zx_value unused, zx_value args) {
  zx_value self =
      zxv_record("_clip", clip_new(u_at(args, 0), 0), "_voices", zxv_array());
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"play",       "loop",      "stop",     "pause",
                                        "resume",     "setVolume", "setPitch", "setPan",
                                        "setLooping", "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], sound_op, i, 0);
    }
    gdx_identify(methods, SOUND_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* ---- Music ---- */

enum {
  MUSIC_PLAY,
  MUSIC_PAUSE,
  MUSIC_STOP,
  MUSIC_PLAYING,
  MUSIC_SET_LOOP,
  MUSIC_LOOP,
  MUSIC_SET_VOLUME,
  MUSIC_VOLUME,
  MUSIC_SET_PAN,
  MUSIC_SET_POSITION,
  MUSIC_POSITION,
  MUSIC_LISTENER,
  MUSIC_DISPOSE
};

static void music_begin(zx_value self, zx_value sound) {
  zx_value voice = voice_start(sound, u_num(self, "_volume"), 1, u_num(self, "_pan"),
                               held(self, "_loop"));
  if (!zxv_truth(voice)) {
    u_set(self, "_playing", zxv_boolean(0));
    sounding_keep(self, 0);
    return;
  }
  u_set(self, "_voice", voice);
  if (u_num(self, "_start") > 0) {
    voice_ask("seek", voice, "seconds", u_get(self, "_start"));
    u_number(self, "_start", 0);
  }
}

static void music_play(zx_value self) {
  zx_value clip = u_get(self, "_clip"), voice = u_get(self, "_voice");
  if (held(self, "_playing") && (u_is_undefined(voice) || voice_playing(voice))) {
    return;
  }
  zx_value sound = clip_sound(clip);
  if (u_is_undefined(sound) && !clip_waits(clip)) {
    return;
  }
  int rests = !u_is_undefined(voice) && !held(self, "_playing");
  u_set(self, "_playing", zxv_boolean(1));
  sounding_add(self);
  if (rests) {
    voice_do("resume", voice);
  } else if (!u_is_undefined(sound)) {
    music_begin(self, sound);
  }
}

static void music_stop(zx_value self) {
  zx_value voice = u_get(self, "_voice");
  if (!u_is_undefined(voice)) {
    voice_do("stop", voice);
  }
  u_set(self, "_voice", zxv_undefined());
  u_set(self, "_playing", zxv_boolean(0));
  u_number(self, "_start", 0);
  sounding_keep(self, 0);
}

static void music_volume(zx_value self, zx_value volume) {
  if (zxv_as_number(volume) < 0) {
    audio_error("IllegalArgumentException",
                zxv_concat(zxv_string("volume cannot be negative: "),
                           gdx_float_text((float)zxv_as_number(volume))),
                zxv_null());
  }
  u_set(self, "_volume", volume);
  if (!u_is_undefined(u_get(self, "_voice"))) {
    voice_ask("volume", u_get(self, "_voice"), "volume", volume);
  }
}

static zx_value music_op(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), value = u_at(args, 0);
  zx_value voice = u_get(self, "_voice");
  int plays = !u_is_undefined(voice);
  switch (u_int(binding, 1)) {
  case MUSIC_PLAY:
    music_play(self);
    break;
  case MUSIC_PAUSE:
    if (plays) {
      voice_do("pause", voice);
    }
    u_set(self, "_playing", zxv_boolean(0));
    break;
  case MUSIC_STOP:
    music_stop(self);
    break;
  case MUSIC_PLAYING:
    return zxv_boolean(held(self, "_playing") && (!plays || voice_playing(voice)));
  case MUSIC_SET_LOOP:
    u_set(self, "_loop", zxv_boolean(zxv_truth(value)));
    if (plays) {
      voice_ask("voiceState", voice, "loop", u_get(self, "_loop"));
    }
    break;
  case MUSIC_LOOP:
    return u_get(self, "_loop");
  case MUSIC_SET_VOLUME:
    music_volume(self, value);
    break;
  case MUSIC_VOLUME:
    return u_get(self, "_volume");
  case MUSIC_SET_PAN:
    music_volume(self, u_at(args, 1));
    u_set(self, "_pan", value);
    if (plays) {
      voice_pan(voice, zxv_as_number(value));
    }
    break;
  case MUSIC_SET_POSITION:
    if (plays) {
      voice_ask("seek", voice, "seconds", value);
    } else if (held(self, "_playing")) {
      u_set(self, "_start", value);
    }
    break;
  case MUSIC_POSITION: {
    zx_value at = plays
                      ? u_get(voice_ask("tell", voice, NULL, zxv_undefined()), "frames")
                      : zxv_undefined();
    return zxv_number(zxv_is_number(at) ? (float)(zxv_as_number(at) / 48000) : 0);
  }
  case MUSIC_LISTENER:
    u_set(self, "_listener", value);
    break;
  default:
    music_stop(self);
    u_set(self, "_listener", zxv_null());
    clip_dispose(u_get(self, "_clip"));
  }
  return zxv_undefined();
}

static zx_value music_new(zx_value unused, zx_value args) {
  zx_value self =
      zxv_record("_clip", clip_new(u_at(args, 0), 1), "_volume", zxv_number(1), "_pan",
                 zxv_number(0), "_loop", zxv_boolean(0), "_start", zxv_number(0),
                 "_listener", zxv_null());
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {
        "play",       "pause",       "stop",        "isPlaying",
        "setLooping", "isLooping",   "setVolume",   "getVolume",
        "setPan",     "setPosition", "getPosition", "setOnCompletionListener",
        "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], music_op, i, 0);
    }
    gdx_identify(methods, MUSIC_NAME);
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* ---- the host ---- */

static void sound_frame(zx_value self) {
  zx_value voices = u_get(self, "_voices"), sound = clip_sound(u_get(self, "_clip"));
  for (int i = 0; i < zxv_length(voices) && !u_is_undefined(sound); i++) {
    zx_value voice = u_at(voices, i);
    if (u_is_undefined(u_get(voice, "voice"))) {
      sound_begin(voice, sound);
    }
  }
}

/* A piece that came to its end tells its listener, which may start it again. */
static void music_frame(zx_value self) {
  zx_value voice = u_get(self, "_voice"), clip = u_get(self, "_clip");
  if (!held(self, "_playing")) {
    return;
  }
  if (u_is_undefined(voice)) {
    zx_value sound = clip_sound(clip);
    if (!u_is_undefined(sound)) {
      music_begin(self, sound);
    } else if (!clip_waits(clip)) {
      music_stop(self);
    }
    return;
  }
  if (voice_playing(voice)) {
    return;
  }
  zx_value listener = u_get(self, "_listener");
  music_stop(self);
  if (u_is_function(listener)) {
    zxv_call1(listener, self);
  } else if (zxv_truth(listener)) {
    zxv_method1(listener, "onCompletion", self);
  }
}

static void host_rest(zx_value self, int pause) {
  zx_value voices = u_get(self, "_voices");
  if (u_is_undefined(voices)) {
    voices = held(self, "_playing") ? zxv_list(self) : zxv_array();
  }
  for (int i = 0; i < zxv_length(voices); i++) {
    zx_value voice = u_at(voices, i), id = u_get(voice, "voice");
    if (u_is_undefined(id)) {
      id = u_get(voice, "_voice");
    }
    if (!u_is_undefined(id) && !held(voice, "paused")) {
      voice_do(pause ? "pause" : "resume", id);
    }
  }
}

static zx_value host_sound(zx_value unused, zx_value args) {
  int event = u_int(args, 0);
  zx_value now = sounding;
  for (int i = 0, count = zxv_length(now); i < count; i++) {
    zx_value self = u_at(now, i);
    int music = u_is_undefined(u_get(self, "_voices"));
    if (event == HOST_FRAME) {
      music ? music_frame(self) : sound_frame(self);
    } else if (event == HOST_END) {
      gdx_invoke(self, "stop", zxv_array());
    } else {
      host_rest(self, event == HOST_PAUSE);
    }
  }
  return zxv_undefined();
}

static zx_value audio_outputs(zx_value unused, zx_value args) {
  zx_value names = u_get(zx_audio_request(zx_audio_command("devices")), "devices");
  return zxv_is_array(names) ? names : zxv_array();
}

/* The sound goes to the output that the system chose, which null asks for. */
static zx_value audio_switch(zx_value unused, zx_value args) {
  zx_value name = u_at(args, 0), names = audio_outputs(unused, args);
  int known = u_is_null(name) || u_is_undefined(name);
  for (int i = 0; i < zxv_length(names); i++) {
    known |= zxv_equal(u_at(names, i), name);
  }
  return zxv_boolean(known);
}

static zx_value audio_dispose(zx_value unused, zx_value args) {
  return host_sound(unused, zxv_list(zxv_number(HOST_END)));
}

static void zx_module_init(void) {
  /* Methods are bound dynamically. Describe the two distinct voice APIs in
   * the image so consumers can call the factories without casting to any. */
  zxv_type_source(
      "import type { FileHandle } from \"./files.c\";\n"
      "import type { Audio, OnCompletionListener } from \"./devices.c\";\n"
      "/** Volume is 0 to 1, pitch 0.5 to 2, and pan -1 (left) to 1 (right). */\n"
      "export interface Sound { "
      "play(volume?: number, pitch?: number, pan?: number): number; "
      "loop(volume?: number, pitch?: number, pan?: number): number; "
      "stop(id?: number): void; pause(id?: number): void; resume(id?: number): void; "
      "setVolume(id: number, volume: number): void; "
      "setPitch(id: number, pitch: number): void; "
      "setPan(id: number, pan: number, volume: number): void; "
      "setLooping(id: number, looping: boolean): void; dispose(): void; }\n"
      "/** Positions are in seconds. */\n"
      "export interface Music { play(): void; stop(): void; pause(): void; "
      "setVolume(volume: number): void; getVolume(): number; "
      "setPan(pan: number, volume: number): void; "
      "setLooping(loop: boolean): void; isLooping(): boolean; isPlaying(): boolean; "
      "setPosition(position: number): void; getPosition(): number; "
      "setOnCompletionListener(listener: OnCompletionListener | ((music: Music) => "
      "void) | null): void; dispose(): void; }\n"
      "export interface AudioResource { readonly __ziranResource: number; "
      "readonly mime: string; }\n"
      "export interface LoadedSound { readonly __ziranAudioSound: number; }\n"
      "export declare const Sound: {};\n"
      "export declare const Music: {};\n"
      "export declare const audio: Audio;\n");
  sounding = zxv_array();
  zx_value audio = zxv_object();
  u_set(audio, "newSound", zxv_bind(sound_new, zxv_null()));
  u_set(audio, "newMusic", zxv_bind(music_new, zxv_null()));
  u_set(audio, "newAudioDevice", zxv_bind(device_new, zxv_null()));
  u_set(audio, "newAudioRecorder", zxv_bind(record_new, zxv_null()));
  u_set(audio, "getAvailableOutputDevices", zxv_bind(audio_outputs, zxv_null()));
  u_set(audio, "switchOutputDevice", zxv_bind(audio_switch, zxv_null()));
  u_set(audio, "dispose", zxv_bind(audio_dispose, zxv_null()));
  gdx_identify(audio, "com.badlogic.gdx.Audio");
  u_set(zxv_import("./services.c", "services"), "audio", audio);
  u_set(zxv_import("./services.c", "hooks"), "sound", zxv_bind(host_sound, zxv_null()));
  zxv_export("audio", audio);
  zxv_export("Sound", gdx_register(zxv_object(), SOUND_NAME, 0, NULL));
  zxv_export("Music", gdx_register(zxv_object(), MUSIC_NAME, 0, NULL));
}
