#ifndef GDX_AUDIO_VOICE_H
#define GDX_AUDIO_VOICE_H

/* One playing sound of the audio service. Pitch is its speed, and pan moves it to the
 * left (-1) or the right (1), as on Android. */
#include "../audio/pcm-client.h"

static void audio_error(const char *name, zx_value message, zx_value cause) {
  zxv_throw(zxv_record("name", zxv_string(name), "message", message, "cause", cause));
}

static zx_value voice_ask(const char *op, zx_value voice, const char *key,
                          zx_value value) {
  zx_value request = zx_audio_command(op);
  u_set(request, "id", voice);
  if (key) {
    u_set(request, key, value);
  }
  return zx_audio_request(request);
}

static void voice_do(const char *op, zx_value voice) {
  voice_ask(op, voice, NULL, zxv_undefined());
}

static int voice_playing(zx_value voice) {
  return zxv_truth(
      u_get(voice_ask("playing", voice, NULL, zxv_undefined()), "playing"));
}

static void voice_sides(zx_value request, double pan) {
  u_number(request, "leftGain", pan > 0 ? 1 - u_min(pan, 1) : 1);
  u_number(request, "rightGain", pan < 0 ? 1 + u_max(pan, -1) : 1);
}

/* Starts SOUND and gives its voice, or 0 when the service cannot play. */
static zx_value voice_start(zx_value sound, double volume, double pitch, double pan,
                            int loop) {
  zx_value request = zx_audio_command("play");
  u_set(request, "sound", sound);
  u_number(request, "volume", volume);
  u_set(request, "loop", zxv_boolean(loop));
  if (pitch > 0) {
    u_number(request, "rate", pitch);
  }
  voice_sides(request, pan);
  zx_value id = u_get(zx_audio_request(request), "id");
  return zxv_is_number(id) ? id : zxv_number(0);
}

static void voice_pan(zx_value voice, double pan) {
  zx_value request = zx_audio_command("voiceState");
  u_set(request, "id", voice);
  voice_sides(request, pan);
  zx_audio_request(request);
}

/* ---- the sound in a file ---- */

static zx_value clip_poll(zx_value clip) {
  return zxv_method0(u_get(clip, "_load"), "poll");
}

/* The sound of CLIP for the service, or undefined while a browser still decodes it or
 * when it cannot be decoded. */
static zx_value clip_sound(zx_value clip) {
  if (u_is_undefined(u_get(clip, "_load"))) {
    return u_get(clip, "_sound");
  }
  zx_value result = clip_poll(clip), state = u_get(result, "state");
  if (!u_is(state, "pending")) {
    u_set(clip, "_load", zxv_undefined());
    if (u_is(state, "ready")) {
      u_set(clip, "_sound", u_get(u_get(result, "sound"), "__ziranAudioSound"));
    }
  }
  return u_get(clip, "_sound");
}

static int clip_waits(zx_value clip) {
  return u_is_undefined(clip_sound(clip)) && !u_is_undefined(u_get(clip, "_load"));
}

/* An imported sound, or the file that a program gives. */
static zx_value clip_new(zx_value file, int music) {
  zx_value clip = zxv_object();
  if (u_is_undefined(file) || u_is_null(file)) {
    audio_error("IllegalArgumentException", zxv_string("file cannot be null."),
                zxv_null());
  }
  static const char *const given[] = {"__ziranAudioSound", "__ziranResource"};
  for (int i = 0; i < 2; i++) {
    if (!u_is_undefined(u_get(file, given[i]))) {
      u_set(clip, "_sound", u_get(file, given[i]));
      return clip;
    }
  }
  zx_value kind =
      zxv_method0(gdx_invoke(file, "extension", zxv_array()), "toLowerCase");
  static const char *const kinds[] = {"ogg", "wav", "mp3", "opus", "mp2"};
  int known = 0;
  for (int i = 0; i < u_count(kinds); i++) {
    known |= u_is(kind, kinds[i]);
  }
  if (!known) {
    audio_error("GdxRuntimeException",
                zxv_concat(zxv_string(music ? "Unknown file extension for music: "
                                            : "Unknown file extension for sound: "),
                           zxv_to_string(file)),
                zxv_null());
  }
  zx_value bytes = gdx_invoke(file, "readBytes", zxv_array());
  for (int i = 0; i < zxv_length(bytes); i++) {
    double byte = u_at_number(bytes, i);
    if (byte < 0) {
      zxv_set(bytes, zxv_number(i), zxv_number(byte + 256));
    }
  }
  u_set(clip, "_load", zxv_call1(zxv_import("ziran/audio/audio.ts", "load"), bytes));
  u_set(clip, "_loaded", zxv_boolean(1));
  /* Decoding works beside this thread, and libGDX waits for the sound too. */
  while (!host_type("WebGL") && clip_waits(clip)) {
  }
  if (u_is_undefined(u_get(clip, "_sound")) && u_is_undefined(u_get(clip, "_load"))) {
    audio_error(
        "GdxRuntimeException",
        zxv_concat(zxv_string("Error reading "),
                   zxv_concat(zxv_method0(kind, "toUpperCase"),
                              zxv_concat(zxv_string(" file: "), zxv_to_string(file)))),
        zxv_null());
  }
  return clip;
}

static void clip_dispose(zx_value clip) {
  if (zxv_truth(u_get(clip, "_loaded"))) {
    if (!u_is_undefined(u_get(clip, "_load"))) {
      zxv_method0(u_get(clip, "_load"), "cancel");
    } else if (!u_is_undefined(u_get(clip, "_sound"))) {
      voice_do("unload", u_get(clip, "_sound"));
    }
  }
  u_set(clip, "_load", zxv_undefined());
  u_set(clip, "_sound", zxv_undefined());
}
#endif
