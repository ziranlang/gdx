#include "value.h"
#include "type_registry.h"

/* The interfaces that a program and its host share, and the two base classes that
 * libGDX 1.14.2 (Apache-2.0) gives to hosts. */
#define ABSTRACT_INPUT "com.badlogic.gdx.AbstractInput"
#define ABSTRACT_GRAPHICS "com.badlogic.gdx.AbstractGraphics"
#define DISPLAY_MODE "com.badlogic.gdx.Graphics.DisplayMode"
#define MONITOR "com.badlogic.gdx.Graphics.Monitor"

enum { MAX_KEY = 255 };

enum { KEY_PRESSED, KEY_JUST, KEY_CATCH, KEY_CAUGHT };

/* A host's own subclass keeps pressedKeys, justPressedKeys, pressedKeyCount and
 * keyJustPressed up to date. */
static zx_value input_key(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), key = u_at(args, 0);
  int op = u_int(binding, 1), code = u_int(args, 0);
  if (op == KEY_CATCH) {
    gdx_invoke(u_get(self, "_caught"), zxv_truth(u_at(args, 1)) ? "add" : "remove",
               zxv_list(key));
    return zxv_undefined();
  }
  if (op == KEY_CAUGHT) {
    return zxv_method1(u_get(self, "_caught"), "contains", key);
  }
  if (code == -1) {
    return op == KEY_JUST ? u_get(self, "keyJustPressed")
                          : zxv_boolean(u_num(self, "pressedKeyCount") > 0);
  }
  if (code < 0 || code > MAX_KEY) {
    return zxv_boolean(0);
  }
  return u_at(u_get(self, op == KEY_JUST ? "justPressedKeys" : "pressedKeys"), code);
}

static zx_value input_new(zx_value context, zx_value args) {
  zx_value held = gdx_extend(zxv_array(), MAX_KEY + 1, zxv_boolean(0)),
           just = gdx_extend(zxv_array(), MAX_KEY + 1, zxv_boolean(0));
  zx_value self =
      zxv_record("pressedKeys", held, "justPressedKeys", just, "pressedKeyCount",
                 zxv_number(0), "keyJustPressed", zxv_boolean(0), "_caught",
                 zxv_construct(zxv_import("./collections.c", "IntSet"), zxv_array(),
                               zxv_import("./collections.c", "IntSet")));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"isKeyPressed", "isKeyJustPressed",
                                        "setCatchKey", "isCatchKey"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], input_key, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.Input");
    gdx_identify(methods, ABSTRACT_INPUT);
  }
  zxv_set_prototype(self, methods);

  return self;
}

enum { SCREEN_RAW, SCREEN_DENSITY, SCREEN_SCALE };

static float graphics_ask(zx_value self, const char *name) {
  return zxv_as_number(gdx_invoke(self, name, zxv_array()));
}

static zx_value graphics_answer(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == SCREEN_RAW) {
    return gdx_invoke(self, "getDeltaTime", zxv_array());
  }
  if (op == SCREEN_DENSITY) {
    float inch = graphics_ask(self, "getPpiX");
    return zxv_number(inch > 0 && inch <= FLT_MAX ? inch / 160.0f : 1);
  }
  float width = graphics_ask(self, "getWidth"),
        buffer = graphics_ask(self, "getBackBufferWidth");
  return zxv_number(buffer / width);
}

static zx_value graphics_new(zx_value context, zx_value args) {
  zx_value self = zxv_object();
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"getRawDeltaTime", "getDensity",
                                        "getBackBufferScale"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], graphics_answer, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.Graphics");
    gdx_identify(methods, ABSTRACT_GRAPHICS);
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value mode_text(zx_value self, zx_value args) {
  static const char *const keys[] = {"width", "height", "bitsPerPixel", "refreshRate"};
  static const char *const before[] = {"", "x", ", bpp: ", ", hz: "};
  zx_value text = zxv_string("");
  for (int i = 0; i < 4; i++) {
    text = zxv_concat(zxv_concat(text, zxv_string(before[i])),
                      zxv_to_string(u_get(self, keys[i])));
  }
  return text;
}

static zx_value mode_new(zx_value context, zx_value args) {
  zx_value self =
      zxv_record("width", u_at(args, 0), "height", u_at(args, 1), "refreshRate",
                 u_at(args, 2), "bitsPerPixel", u_at(args, 3));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    gdx_share_self(methods, "toString", mode_text);
    gdx_identify(methods, DISPLAY_MODE);
  }
  zxv_set_prototype(self, methods);

  return self;
}

static zx_value monitor_new(zx_value context, zx_value args) {
  zx_value self = zxv_record("virtualX", u_at(args, 0), "virtualY", u_at(args, 1),
                             "name", u_at(args, 2));
  return gdx_identify(self, MONITOR);
}

static zx_value interface_type(const char *name, int flags) {
  return gdx_register(zxv_object(), name, flags, NULL);
}

/* closeTextInputField(boolean) asks for the one with a callback, which does nothing. */
static zx_value input_close_field(zx_value unused, zx_value args) {
  if (zxv_length(args) == 2) {
    zxv_method2(u_at(args, 0), "closeTextInputField", u_at(args, 1), zxv_null());
  }
  return zxv_undefined();
}

static zx_value input_field_opened(zx_value unused, zx_value args) {
  return zxv_boolean(0);
}

static void zx_module_init(void) {
  zxv_type_source(
      "import type { Input as GameInput, Graphics } from \"./game.c\";\n"
      "/** Set the key fields in your own input, and add its other methods. */\n"
      "export interface AbstractInput extends GameInput { pressedKeys: boolean[]; "
      "justPressedKeys: boolean[]; pressedKeyCount: number; keyJustPressed: boolean; "
      "}\n"
      "export declare const AbstractInput: { new (): AbstractInput; };\n"
      "/** Add getDeltaTime, getPpiX and the sizes; the rest follows from them. */\n"
      "export interface AbstractGraphics extends Graphics {}\n"
      "export declare const AbstractGraphics: { new (): AbstractGraphics; };\n"
      "export interface DisplayMode { readonly width: number; readonly height: number; "
      "readonly refreshRate: number; readonly bitsPerPixel: number; toString(): "
      "string; }\n"
      "export declare const DisplayMode: { new (width: number, height: number, "
      "refreshRate: number, bitsPerPixel: number): DisplayMode; };\n"
      "export interface Monitor { readonly virtualX: number; readonly virtualY: "
      "number; readonly name: string; }\n"
      "export declare const Monitor: { new (virtualX: number, virtualY: number, name: "
      "string): Monitor; };\n"
      "export interface TextInputListener { input(text: string): void; canceled(): "
      "void; }\n"
      "export interface KeyboardHeightObserver { onKeyboardHeightChanged(height: "
      "number): void; onKeyboardShow(height: number): void; onKeyboardHide(): void; "
      "}\n"
      "import type { AudioResource, LoadedSound, Music, Sound } from \"./audio.c\";\n"
      "import type { FileHandle } from \"./files.c\";\n"
      "export type Input = GameInput;\n"
      "export interface Audio { newSound(file: FileHandle | AudioResource | "
      "LoadedSound): Sound; newMusic(file: FileHandle | AudioResource | LoadedSound): "
      "Music; newAudioDevice(samplingRate: number, isMono: boolean): "
      "AudioDevice; newAudioRecorder(samplingRate: number, isMono: boolean): "
      "AudioRecorder; switchOutputDevice(device: string | null): boolean; "
      "getAvailableOutputDevices(): string[]; dispose(): void; }\n"
      "export interface AudioDevice { isMono(): boolean; writeSamples(samples: "
      "number[], offset: number, count: number): void; writeShortSamples(samples: "
      "number[], offset: number, count: number): void; getLatency(): number; "
      "setVolume(volume: number): void; pause(): void; resume(): void; dispose(): "
      "void; }\n"
      "export interface AudioRecorder { read(samples: number[], offset: number, count: "
      "number): void; dispose(): void; }\n"
      "export declare const Input: object;\n"
      "export declare const Audio: object;\n"
      "export declare const TextInputListener: object;\n"
      "export declare const KeyboardHeightObserver: object;\n"
      "export declare const AudioDevice: object;\n"
      "export declare const AudioRecorder: object;\n"
      "export interface OnCompletionListener { "
      "onCompletion(music:import(\"./audio.c\").Music):void; }\n"
      "export declare const OnCompletionListener: object;\n");
  zxv_export("AbstractInput",
             gdx_register(zxv_bind(input_new, zxv_null()), ABSTRACT_INPUT, 0, NULL));
  zxv_export("AbstractGraphics", gdx_register(zxv_bind(graphics_new, zxv_null()),
                                              ABSTRACT_GRAPHICS, 0, NULL));
  zxv_export("DisplayMode", gdx_register(zxv_bind(mode_new, zxv_null()), DISPLAY_MODE,
                                         GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("Monitor", gdx_register(zxv_bind(monitor_new, zxv_null()), MONITOR,
                                     GDX_MEMBER | GDX_STATIC, NULL));
  int inner = GDX_MEMBER | GDX_STATIC;
  /* Methods with a body, for the classes of a Java program that leave them out. They
   * get the object before the arguments. */
  zx_value input = interface_type("com.badlogic.gdx.Input", 0);
  u_set(input, "$default$closeTextInputField",
        zxv_bind_receiver(input_close_field, zxv_null(),
                          zxv_string("$default$closeTextInputField"), zxv_number(0)));
  u_set(input, "$default$isTextInputFieldOpened",
        zxv_bind_receiver(input_field_opened, zxv_null(),
                          zxv_string("$default$isTextInputFieldOpened"),
                          zxv_number(0)));
  zxv_export("Input", input);
  zxv_export("Audio", interface_type("com.badlogic.gdx.Audio", 0));
  zxv_export("TextInputListener",
             interface_type("com.badlogic.gdx.Input.TextInputListener", inner));
  zxv_export("KeyboardHeightObserver",
             interface_type("com.badlogic.gdx.Input.KeyboardHeightObserver", inner));
  zxv_export("AudioDevice", interface_type("com.badlogic.gdx.audio.AudioDevice", 0));
  zxv_export("AudioRecorder",
             interface_type("com.badlogic.gdx.audio.AudioRecorder", 0));
  zxv_export(
      "OnCompletionListener",
      interface_type("com.badlogic.gdx.audio.Music.OnCompletionListener", inner));
}
