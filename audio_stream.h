#ifndef GDX_AUDIO_STREAM_H
#define GDX_AUDIO_STREAM_H

/* Samples that a program writes to the sound card or reads from the microphone. Both
 * calls wait, as in libGDX: for room in the queue, or for the samples. */
#include <time.h>

enum {
  STREAM_PART = 1024,     /* frames in one message to the service */
  STREAM_QUEUED = 4096,   /* frames that may wait behind the one that plays */
  STREAM_PARTS = 48,      /* short writes that may wait */
  RECORD_SECONDS = 4,     /* what the microphone keeps until the program reads it */
  STREAM_PAUSE = 2000000, /* nanoseconds between two looks at the service */
};

enum {
  DEVICE_WRITE,
  DEVICE_WRITE_SHORT,
  DEVICE_MONO,
  DEVICE_LATENCY,
  DEVICE_VOLUME,
  DEVICE_PAUSE,
  DEVICE_RESUME,
  DEVICE_DISPOSE
};

static void stream_pause(void) {
  struct timespec pause = {0, STREAM_PAUSE};
  nanosleep(&pause, NULL);
}

/* ---- to the sound card ---- */

/* The frames that were heard. A card that failed has no voice any more, and then
 * nothing waits for it. */
static double device_heard(zx_value self) {
  zx_value voice = u_get(self, "_voice");
  if (u_is_undefined(voice)) {
    return 0;
  }
  zx_value frames = u_get(voice_ask("tell", voice, NULL, zxv_undefined()), "frames");
  return zxv_is_number(frames) ? zxv_as_number(frames) : u_num(self, "_written");
}

/* Frees the parts that end before HEARD. The voice lets go of them when it gets the
 * next one, and a sound that it still has would end it. */
static void device_free(zx_value self, double heard) {
  zx_value parts = u_get(self, "_parts"), left = zxv_array();
  double end = u_num(self, "_freed");
  for (int i = 0; i < zxv_length(parts); i += 2) {
    end += u_at_number(parts, i + 1);
    if (end < heard) {
      u_number(self, "_freed", end);
      voice_do("unload", u_at(parts, i));
    } else {
      u_push(left, u_at(parts, i));
      u_push(left, u_at(parts, i + 1));
    }
  }
  u_set(self, "_parts", left);
}

/* How many parts have not been heard to their end. */
static int device_parts(zx_value self) {
  zx_value parts = u_get(self, "_parts");
  double heard = device_heard(self), end = u_num(self, "_freed");
  int count = 0;
  for (int i = 1; i < zxv_length(parts); i += 2) {
    end += u_at_number(parts, i);
    count += end > heard;
  }
  return count;
}

/* The next part of the stream. It gives 0 when there is no sound card. */
static int device_send(zx_value self, const float *samples, int frames) {
  double sound = zx_audio_pcm_create(samples, (size_t)frames);
  if (!sound) {
    return 0;
  }
  zx_value voice = u_get(self, "_voice");
  double heard = device_heard(self);
  zx_value parts = zxv_list(zxv_record("sound", zxv_number(sound)));
  int first = u_is_undefined(voice);
  zx_value request = zx_audio_command(first ? "play" : "queue");
  u_set(request, "parts", parts);
  if (first) {
    u_set(request, "queue", zxv_boolean(1));
    u_set(request, "paused", u_get(self, "_paused"));
    u_set(request, "volume", u_get(self, "_volume"));
    u_number(request, "rate", u_num(self, "_rate") / 48000);
  } else {
    u_set(request, "id", voice);
  }
  zx_value reply = zx_audio_request(request);
  if (first) {
    voice = u_get(reply, "id");
    u_set(self, "_voice", voice);
  }
  if (!u_is_undefined(u_get(reply, "error")) || u_is_undefined(voice)) {
    voice_do("unload", zxv_number(sound));
    return 0;
  }
  device_free(self, heard);
  u_push(u_get(self, "_parts"), zxv_number(sound));
  u_push(u_get(self, "_parts"), zxv_number(frames));
  u_number(self, "_written", u_num(self, "_written") + frames);
  return 1;
}

static void device_write(zx_value self, zx_value args, double scale) {
  zx_value samples = u_at(args, 0);
  int at = u_int(args, 1), count = u_int(args, 2);
  int channels = zxv_truth(u_get(self, "_mono")) ? 1 : 2;
  if (count < 0) {
    audio_error("IllegalArgumentException", zxv_string("numSamples cannot be < 0."),
                zxv_null());
  }
  if (at < 0 || at + count > zxv_length(samples)) {
    audio_error("ArrayIndexOutOfBoundsException",
                zxv_to_string(zxv_number(at < 0 ? at : zxv_length(samples))),
                zxv_null());
  }
  for (int left = count / channels; left > 0;) {
    int frames = left < STREAM_PART ? left : STREAM_PART;
    float part[STREAM_PART * 2];
    for (int i = 0; i < frames; i++) {
      for (int side = 0; side < 2; side++) {
        double value = u_at_number(samples, at + (channels == 2 ? side : 0)) * scale;
        part[i * 2 + side] = (float)u_max(-1, u_min(1, value));
      }
      at += channels;
    }
    if (!device_send(self, part, frames)) {
      return;
    }
    left -= frames;
    while (!zxv_truth(u_get(self, "_paused")) &&
           (u_num(self, "_written") - device_heard(self) > STREAM_QUEUED ||
            device_parts(self) > STREAM_PARTS)) {
      stream_pause();
    }
  }
}

static zx_value device_op(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), voice = u_get(self, "_voice");
  int op = u_int(binding, 1), plays = !u_is_undefined(voice);
  switch (op) {
  case DEVICE_WRITE:
  case DEVICE_WRITE_SHORT:
    if (!zxv_truth(u_get(self, "_disposed"))) {
      device_write(self, args, op == DEVICE_WRITE ? 1 : 1.0 / 32767);
    }
    break;
  case DEVICE_MONO:
    return u_get(self, "_mono");
  case DEVICE_LATENCY:
    return zxv_number(STREAM_QUEUED);
  case DEVICE_VOLUME:
    u_set(self, "_volume", u_at(args, 0));
    if (plays) {
      voice_ask("volume", voice, "volume", u_at(args, 0));
    }
    break;
  case DEVICE_PAUSE:
  case DEVICE_RESUME:
    u_set(self, "_paused", zxv_boolean(op == DEVICE_PAUSE));
    if (plays) {
      voice_do(op == DEVICE_PAUSE ? "pause" : "resume", voice);
    }
    break;
  default:
    u_set(self, "_disposed", zxv_boolean(1));
    if (plays) {
      zx_value parts = u_get(self, "_parts");
      voice_do("stop", voice);
      for (int i = 0; i < zxv_length(parts); i += 2) {
        voice_do("unload", u_at(parts, i));
      }
      u_set(self, "_voice", zxv_undefined());
      u_set(self, "_parts", zxv_array());
    }
  }
  return zxv_undefined();
}

static zx_value device_new(zx_value unused, zx_value args) {
  if (host_type("WebGL")) {
    audio_error("GdxRuntimeException",
                zxv_string("AudioDevice not supported by GWT backend"), zxv_null());
  }
  zx_value self =
      zxv_record("_rate", u_at(args, 0), "_mono", u_at(args, 1), "_volume",
                 zxv_number(1), "_paused", zxv_boolean(0), "_parts", zxv_array(),
                 "_written", zxv_number(0), "_freed", zxv_number(0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"writeSamples", "writeShortSamples",
                                        "isMono",       "getLatency",
                                        "setVolume",    "pause",
                                        "resume",       "dispose"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], device_op, i, 0);
    }
    gdx_identify(methods, "com.badlogic.gdx.audio.AudioDevice");
  }
  zxv_set_prototype(self, methods);

  return self;
}

/* ---- from the microphone ---- */

static void record_fail(void) {
  audio_error("GdxRuntimeException",
              zxv_string("Unable to initialize AudioRecorder.\nDo you have the "
                         "RECORD_AUDIO permission?"),
              zxv_null());
}

/* Starts the microphone. Android may ask the person first, and then it starts with the
 * first samples that the program reads. */
static int record_start(zx_value self) {
  if (zxv_truth(u_get(self, "_started"))) {
    return 1;
  }
  zx_value allowed = zx_audio_request(zx_audio_command("recordPermission"));
  if (zxv_truth(u_get(allowed, "pending"))) {
    return 0;
  }
  if (!zxv_truth(u_get(allowed, "granted"))) {
    record_fail();
  }
  zx_value request = zx_audio_command("recordStart");
  u_set(request, "rate", u_get(self, "_rate"));
  u_number(request, "bits", 16);
  u_number(request, "channels", zxv_truth(u_get(self, "_mono")) ? 1 : 2);
  u_number(request, "samples", u_num(self, "_rate") * RECORD_SECONDS);
  if (!u_is_undefined(u_get(zx_audio_request(request), "error"))) {
    record_fail();
  }
  u_set(self, "_started", zxv_boolean(1));
  return 1;
}

static zx_value record_read(zx_value self, zx_value args) {
  zx_value samples = u_at(args, 0);
  int at = u_int(args, 1), channels = zxv_truth(u_get(self, "_mono")) ? 1 : 2;
  int frames = u_int(args, 2) / channels;
  if (at < 0 || frames < 0 || at + frames * channels > zxv_length(samples)) {
    audio_error("ArrayIndexOutOfBoundsException",
                zxv_to_string(zxv_number(at < 0 ? at : zxv_length(samples))),
                zxv_null());
  }
  while (frames > 0 && !zxv_truth(u_get(self, "_disposed"))) {
    if (!record_start(self)) {
      stream_pause();
      continue;
    }
    zx_value request = zx_audio_command("recordData");
    u_number(request, "first", 0);
    u_number(request, "count", frames);
    zx_value reply = zx_audio_request(request), data = u_get(reply, "data");
    int got = (int)u_num(reply, "frames");
    if (!got) {
      if (!zxv_truth(
              u_get(zx_audio_request(zx_audio_command("recordState")), "recording"))) {
        record_fail();
      }
      stream_pause();
      continue;
    }
    for (int i = 0; i < got * channels; i++) {
      zxv_set(samples, zxv_number(at++), u_at(data, i));
    }
    frames -= got;
    request = zx_audio_command("recordConsume");
    u_number(request, "count", got);
    zx_audio_request(request);
  }
  return zxv_undefined();
}

static zx_value record_dispose(zx_value self, zx_value args) {
  if (!zxv_truth(u_get(self, "_disposed"))) {
    u_set(self, "_disposed", zxv_boolean(1));
    zx_audio_request(zx_audio_command("recordStop"));
  }
  return zxv_undefined();
}

static zx_value record_new(zx_value unused, zx_value args) {
  if (host_type("WebGL")) {
    audio_error("GdxRuntimeException",
                zxv_string("AudioRecorder not supported by GWT backend"), zxv_null());
  }
  zx_value self = zxv_record("_rate", u_at(args, 0), "_mono", u_at(args, 1));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "read", record_read);
    gdx_share_self(methods, "dispose", record_dispose);
    gdx_identify(methods, "com.badlogic.gdx.audio.AudioRecorder");
  }
  zxv_set_prototype(self, methods);

  record_start(self);
  return self;
}
#endif
