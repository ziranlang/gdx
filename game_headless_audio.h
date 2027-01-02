#ifndef GDX_GAME_HEADLESS_AUDIO_H
#define GDX_GAME_HEADLESS_AUDIO_H

/* The explicit HeadlessDesktop backend has no mixer, stream clock, microphone
 * or output devices. Match libGDX 1.14.2's headless contract (Apache-2.0).
 * Never install this service in response to a real provider failure. */
enum { HEADLESS_SOUND, HEADLESS_MUSIC, HEADLESS_DEVICE, HEADLESS_RECORDER };

static zx_value headless_resource(zx_value binding, zx_value args) {
  zx_value result = zxv_object();
  static const char *const common[] = {"pause", "resume", "setVolume"};
  static const char *const sound[] = {"stop", "setPitch", "setPan", "setLooping"};
  static const char *const starts[] = {"play", "loop"};
  static const char *const music[] = {
      "play",       "stop",   "pause",       "setVolume",
      "setLooping", "setPan", "setPosition", "setOnCompletionListener"};
  static const char *const numbers[] = {"getVolume", "getPosition"};
  static const char *const flags[] = {"isPlaying", "isLooping"};
  u_set(result, "dispose", zxv_bind(device_nothing, zxv_null()));
  switch ((int)zxv_as_number(binding)) {
  case HEADLESS_SOUND:
    device_quiet(result, common, u_count(common));
    device_quiet(result, sound, u_count(sound));
    device_constants(result, starts, u_count(starts), zxv_number(0));
    return gdx_identify(result, "com.badlogic.gdx.audio.Sound");
  case HEADLESS_MUSIC:
    device_quiet(result, music, u_count(music));
    device_constants(result, numbers, u_count(numbers), zxv_number(0));
    device_constants(result, flags, u_count(flags), zxv_boolean(0));
    return gdx_identify(result, "com.badlogic.gdx.audio.Music");
  case HEADLESS_DEVICE:
    device_quiet(result, common, u_count(common));
    u_set(result, "writeSamples", zxv_bind(device_nothing, zxv_null()));
    u_set(result, "writeShortSamples", zxv_bind(device_nothing, zxv_null()));
    u_set(result, "isMono", zxv_bind(constant_value, zxv_boolean(0)));
    u_set(result, "getLatency", zxv_bind(constant_value, zxv_number(0)));
    return gdx_identify(result, "com.badlogic.gdx.audio.AudioDevice");
  default:
    u_set(result, "read", zxv_bind(device_nothing, zxv_null()));
    return gdx_identify(result, "com.badlogic.gdx.audio.AudioRecorder");
  }
}

static zx_value headless_outputs(zx_value binding, zx_value args) {
  return zxv_array();
}

static void headless_audio_begin(zx_value host) {
  zx_value audio = gdx_identify(zxv_object(), "com.badlogic.gdx.Audio");
  static const char *const names[] = {"newSound", "newMusic", "newAudioDevice",
                                      "newAudioRecorder"};
  for (int i = 0; i < u_count(names); i++) {
    u_set(audio, names[i], zxv_bind(headless_resource, zxv_number(i)));
  }
  u_set(audio, "getAvailableOutputDevices", zxv_bind(headless_outputs, zxv_null()));
  u_set(audio, "switchOutputDevice", zxv_bind(constant_value, zxv_boolean(1)));
  u_set(host, "previousAudio", u_get(services, "audio"));
  u_set(host, "headlessAudio", audio);
  u_set(services, "audio", audio);
}

static void headless_audio_end(zx_value host) {
  zx_value audio = u_get(host, "headlessAudio");
  if (!u_is_undefined(audio) && zxv_equal(audio, u_get(services, "audio"))) {
    u_set(services, "audio", u_get(host, "previousAudio"));
  }
}
#endif
