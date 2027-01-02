#include "../ui/components.h"
#include "../math/ziran_batch.h"
#include "value.h"
#include "gl_slots.h"

static zx_value state, services;

static zx_value property(zx_value key, zx_value args) {
  return zxv_get(u_at(key, 0), u_at(key, 1));
}

static zx_value getter(zx_value obj, const char *key) {
  return zxv_bind(property, zxv_list(obj, zxv_string(key)));
}

static zx_value graphics_slot(zx_value binding, zx_value args) {
  zx_value graphics = u_at(binding, 0);
  int slot = u_int(binding, 2);
  if (u_int(binding, 1)) {
    return zxv_boolean(!u_is_null(u_get(graphics, gl_slots[slot])));
  }
  u_set(graphics, gl_slots[slot], u_at(args, 0));
  return zxv_undefined();
}

static int flag(zx_value obj, const char *key) {
  return zxv_truth(u_get(obj, key));
}

static zx_value graphics_scale(zx_value data, zx_value args) {
  float width = u_num(data, "width");
  return zxv_number(width ? (float)u_num(data, "bufferWidth") / width : NAN);
}

static void graphics_size(int width, int height, int buffer_width, int buffer_height) {
  u_number(state, "width", width);
  u_number(state, "height", height);
  u_number(state, "bufferWidth", buffer_width);
  u_number(state, "bufferHeight", buffer_height);
}

#include "type_registry.h"
#include "game_app.h"
#include "game_timer.h"
#include "game_gesture.h"
#include "frame_tools.h"
#include "game_device.h"
#include "game_headless_audio.h"
#include "audio_host.h"

enum { FRAME, POINTER, PAUSE, RESUME, DISPOSE, KEY };

static zx_value key_pressed(zx_value data, zx_value args) {
  int key = u_int(args, 0);
  if (key == -1) {
    return zxv_boolean(u_num(data, "keyCount") > 0);
  }
  return zxv_boolean(key >= 0 && key < 256 &&
                     zxv_truth(u_at(u_get(data, "keys"), key)));
}

static zx_value button_pressed(zx_value data, zx_value args) {
  int code = u_int(args, 0);
  return zxv_boolean(code >= 0 && code < 5 &&
                     ((int)u_num(data, "buttons") & (1 << code)) != 0);
}

static void clear_input(void) {
  u_number(state, "buttons", 0);
  u_set(state, "keys", zxv_array());
  u_number(state, "keyCount", 0);
}

static zx_value host_act(zx_value binding, zx_value args) {
  zx_value host = u_at(binding, 0), listener = u_get(host, "listener"),
           app = u_get(host, "app");
  int action = u_int(binding, 1);
  if (flag(host, "disposed")) {
    return zxv_boolean(0);
  }
  int running = flag(host, "created"), paused = flag(host, "paused");
  if (action == KEY && !paused) {
    int code = u_int(args, 0), down = zxv_truth(u_at(args, 1));
    zx_value keys = u_get(state, "keys");
    if (code >= 0 && code < 256 && down != zxv_truth(u_at(keys, code))) {
      zxv_set(keys, zxv_number(code), zxv_boolean(down));
      u_number(state, "keyCount", u_num(state, "keyCount") + (down ? 1 : -1));
      device_key(code, down);
    }
  } else if (action == POINTER) {
    u_number(state, "eventTime", nano_time());
    int down = zxv_truth(u_at(args, 2));
    int code = zxv_length(args) > 3 ? u_int(args, 3) : 0;
    int buttons = u_num(state, "buttons"), change = 0;
    if (!paused && code >= 0 && code < 5) {
      int bit = 1 << code;
      if (down && !(buttons & bit)) {
        u_set(state, "just", zxv_boolean(1));
      }
      change = !!down - !!(buttons & bit);
      buttons = down ? buttons | bit : buttons & ~bit;
      u_number(state, "buttons", buttons);
      u_set(state, "down", zxv_boolean(buttons != 0));
    }
    device_pointer(u_int(args, 0), u_int(args, 1), code, change);
  } else if (action == PAUSE || action == DISPOSE) {
    clear_input();
    u_set(host, "paused", zxv_boolean(1));
    u_set(state, "just", zxv_boolean(0));
    u_set(state, "down", zxv_boolean(0));
    if (running && (!paused || action == DISPOSE)) {
      app_notify(app, action == DISPOSE ? LIFE_DISPOSE : LIFE_PAUSE);
      if (action == PAUSE) {
        host_tell(HOST_PAUSE);
      }
    }
    if (running && !paused) {
      zxv_method0(listener, "pause");
    }
    if (action == DISPOSE) {
      u_set(host, "disposed", zxv_boolean(1));
      if (running) {
        zxv_method0(listener, "dispose");
      }
      host_tell(HOST_END);
      headless_audio_end(host);
      u_set(state, "active", zxv_boolean(0));
    }
  } else if (action == RESUME && paused) {
    u_set(host, "paused", zxv_boolean(0));
    u_set(host, "last", zxv_undefined());
    if (running) {
      host_tell(HOST_RESUME);
      app_notify(app, LIFE_RESUME);
      zxv_method0(listener, "resume");
    }
  } else if (action == FRAME && !paused) {
    double now = u_at_number(args, 0);
    int width = u_int(args, 1), height = u_int(args, 2);
    int bw = zxv_length(args) == 3 ? width : u_int(args, 3),
        bh = zxv_length(args) == 3 ? height : u_int(args, 4);
    if (width <= 0 || height <= 0 || bw <= 0 || bh <= 0) {
      return zxv_boolean(0);
    }
    int resize =
        !running || width != u_num(state, "width") || height != u_num(state, "height");
    graphics_size(width, height, bw, bh);
    u_number(state, "delta",
             u_is_undefined(u_get(host, "last"))
                 ? 0
                 : u_max(0, now - u_num(host, "last")) / 1000);
    u_number(host, "last", now);
    if (!running) {
      device_first_frame();
      u_set(host, "created", zxv_boolean(1));
      zxv_method0(listener, "create");
    }
    device_count_frame(now);
    if (resize) {
      zxv_method2(listener, "resize", zxv_number(width), zxv_number(height));
    }
    host_tell(HOST_FRAME);
    timer_tick(app);
    app_run_posted(app);
    zxv_method0(listener, "render");
    device_frame_done();
    if (flag(host, "exiting")) {
      zxv_method0(host, "dispose");
      return zxv_boolean(0);
    }
    return zxv_boolean(1);
  }
  return zxv_boolean(0);
}

static zx_value host_act_again(zx_value call, zx_value args) {
  return host_act(u_at(call, 0), u_at(call, 1));
}

/* A Java program can have a handler for errors that nothing catches. */
static zx_value host_event(zx_value binding, zx_value args) {
  zx_value handler = u_get(services, "$uncaught");
  if (!u_is_function(handler)) {
    return host_act(binding, args);
  }
  zx_value tried = zxv_protect(zxv_bind(host_act_again, zxv_list(binding, args)));
  return zxv_truth(u_at(tried, 0)) ? u_at(tried, 1)
                                   : zxv_call1(handler, u_at(tried, 1));
}

static zx_value application(zx_value unused, zx_value args) {
  zx_value listener = u_at(args, 0);
  if (flag(state, "active")) {
    zxv_throw(zxv_string("Dispose the active application before starting another"));
  }
  u_set(state, "active", zxv_boolean(1));
  zx_value host = zxv_record("listener", listener);

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"frame",  "pointer", "pause",
                                        "resume", "dispose", "key"};
    for (int i = 0; i <= KEY; i++) {
      gdx_share(methods, names[i], host_event, i, 0);
    }
  }
  zxv_set_prototype(host, methods);

  zx_value app = app_new(host, u_at(args, 1));
  u_set(host, "app", app);
  u_set(services, "app", app);
  if (zxv_equal(u_at(args, 1), u_get(zxv_import("./contracts.c", "ApplicationType"),
                                     "HeadlessDesktop"))) {
    headless_audio_begin(host);
  }
  /* A new application takes the place of whatever a program put there. */
  u_set(services, "graphics", u_get(state, "graphics"));
  u_set(services, "input", u_get(state, "input"));
  clear_input();
  u_number(state, "x", 0);
  u_number(state, "y", 0);
  u_number(state, "eventTime", 0);
  for (int i = 0; i < 4; i++) {
    u_set(u_get(state, "graphics"), gl_slots[i], zxv_null());
  }
  return host;
}

#define GAME_NAME "com.badlogic.gdx.Game"

enum { SWITCH, RENDER, RESIZE, SUSPEND, CONTINUE, HIDE, CREATE };

/* A program may put its own graphics in place of the host's. */
static zx_value graphics_answer(const char *name) {
  return gdx_invoke(u_get(services, "graphics"), name, zxv_array());
}

static zx_value screen_event(zx_value binding, zx_value args) {
  zx_value game = u_at(binding, 0), screen = u_get(game, "screen");
  int op = u_int(binding, 1);
  if (op == SWITCH) {
    if (zxv_truth(screen)) {
      zxv_method0(screen, "hide");
    }
    screen = u_at(args, 0);
    u_set(game, "screen", screen);
    if (zxv_truth(screen)) {
      zxv_method0(screen, "show");
      zxv_method2(screen, "resize", graphics_answer("getWidth"),
                  graphics_answer("getHeight"));
    }
  } else if (zxv_truth(screen)) {
    if (op == RENDER) {
      zxv_method1(screen, "render", graphics_answer("getDeltaTime"));
    }
    if (op == RESIZE) {
      zxv_method2(screen, "resize", u_at(args, 0), u_at(args, 1));
    }
    if (op == SUSPEND) {
      zxv_method0(screen, "pause");
    }
    if (op == CONTINUE) {
      zxv_method0(screen, "resume");
    }
    /* The owner decides when to dispose a screen and its shared resources. */
    if (op == HIDE) {
      zxv_method0(screen, "hide");
    }
  }
  return zxv_undefined();
}

static zx_value game_new(zx_value context, zx_value args) {
  zx_value game = zxv_record("screen", zxv_null());
  u_set(game, "getScreen", getter(game, "screen"));

  zx_value methods;
  if (gdx_class(game, "game", 0, &methods)) {
    static const char *const names[] = {"setScreen", "render",  "resize", "pause",
                                        "resume",    "dispose", "create"};
    for (int i = 0; i <= CREATE; i++) {
      gdx_share(methods, names[i], screen_event, i, 0);
    }
    gdx_identify(methods, GAME_NAME);
  }

  return game;
}

#include "game_scissors.h"
#include "game_viewport.h"

static zx_value texture_dispose(zx_value texture, zx_value args) {
  u_set(texture, "resource", zxv_undefined());
  return zxv_undefined();
}

static zx_value texture_new(zx_value resource, double width, double height) {
  if (width <= 0 || height <= 0 || !zxv_truth(resource)) {
    zxv_throw(zxv_string("Texture requires an image and its dimensions"));
  }
  zx_value texture = zxv_record("resource", resource, "width", zxv_number(width),
                                "height", zxv_number(height));
  u_set(texture, "getWidth", getter(texture, "width"));
  u_set(texture, "getHeight", getter(texture, "height"));
  zx_value methods;
  if (gdx_class(texture, "texture", 0, &methods)) {
    gdx_share_self(methods, "dispose", texture_dispose);
  }

  return texture;
}

#include "texture_only.h"
#include "atlas_file.h"

/* Texture takes an image file by path or handle, a pixmap, a size for a blank image, or
 * texture data. An image resource and its size make a picture for the UI batch. */
static zx_value texture_construct(zx_value state, zx_value args) {
  zx_value first = u_at(args, 0), data = first, sources = zxv_undefined();
  int n = gdx_count(args), number = zxv_is_number(first);
  if (!n) {
    return texture_create(state, zxv_null(), TEXTURE_NAME);
  }
  if (n == 3 && !number && zxv_is_number(u_at(args, 2))) {
    return texture_new(first, u_at_number(args, 1), u_at_number(args, 2));
  }
  zx_value mips = n > 1 ? u_at(args, n - 1) : zxv_boolean(0),
           format = n > 2 ? u_at(args, 1) : zxv_null();
  if (zxv_is_string(first)) {
    first = zxv_method1(u_get(services, "files"), "internal", first);
  }
  if (!number && !u_is_object(first)) {
    texture_error("Texture requires image dimensions or TextureData");
  }
  if (number || !u_is_undefined(u_get(first, "_raw"))) {
    if (number) {
      first = zxv_call3(zxv_import("./pixmaps.c", "Pixmap"), first, u_at(args, 1),
                        u_at(args, 2));
      format = zxv_null();
      mips = zxv_boolean(0);
    }
    sources = zxv_import("./pixmaps.c", "PixmapTextureData");
    data =
        zxv_invoke_values(sources, zxv_list(first, format, mips, zxv_boolean(number)));
  } else if (u_is_function(u_get(first, "readBytes"))) {
    sources = u_get(zxv_import("./pixmaps.c", "TextureData"), "Factory");
    data = zxv_method3(sources, "loadFromFile", first, format, mips);
  } else if (!u_is_function(u_get(first, "getType"))) {
    texture_error("Texture requires image dimensions or TextureData");
  }
  return texture_create(state, data, TEXTURE_NAME);
}

/* A batch records ordered ZX image nodes. Both native UI and the browser use
 * the same world-to-screen transform, including letterboxing and the Y flip. */
static zx_value sprite(zx_value view, zx_value args) {
  zx_value texture = u_at(args, 0), image = u_get(texture, "resource");
  if (u_is_undefined(image)) {
    zxv_throw(zxv_string("Cannot draw a disposed Texture"));
  }
  float x = u_at_number(args, 1), y = u_at_number(args, 2);
  float w =
      u_is_undefined(u_at(args, 3)) ? u_num(texture, "width") : u_at_number(args, 3);
  float h =
      u_is_undefined(u_at(args, 4)) ? u_num(texture, "height") : u_at_number(args, 4);
  float sx = u_num(view, "width") / u_num(view, "worldWidth"),
        sy = u_num(view, "height") / u_num(view, "worldHeight");
  if (sx <= 0 || sy <= 0) {
    zxv_throw(zxv_string("Update FitViewport before drawing"));
  }
  ZmAffine frame = {
      sx, 0, 0, -sy, u_num(view, "x"), surface_size(1) - u_num(view, "y")};
  ZmAffine rect = zm_concat(frame, (ZmAffine){w, 0, 0, -h, x, y + h});
  zx_value style =
      u_pixels("position:absolute;pointer-events:none;left:", rect.e, "px;top:");
  style = u_number_suffix(style, rect.f, "px;width:");
  style = u_number_suffix(style, rect.a, "px;height:");
  style = u_number_suffix(style, rect.d, "px");
  return u_element(zxv_string("img"),
                   zxv_record("src", image, "alt", zxv_string(""), "style", style),
                   zxv_array());
}

enum { BEGIN, DRAW, FLUSH, END, RELEASE, VIEW };

static zx_value batch_event(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1), drawing = flag(self, "drawing");
  if (op == RELEASE) {
    u_set(self, "disposed", zxv_boolean(1));
    u_set(self, "drawing", zxv_boolean(0));
    u_set(self, "pending", zxv_undefined());
    u_set(self, "frame", zxv_undefined());
    return zxv_undefined();
  }
  if (flag(self, "disposed")) {
    zxv_throw(zxv_string("SpriteBatch is disposed"));
  }
  if (op == VIEW) {
    return u_element(
        zxv_string("div"),
        zxv_record("style", zxv_string("position:absolute;left:0;top:0;width:100%;"
                                       "height:100%;pointer-events:none")),
        u_get(self, "frame"));
  }
  if (op == BEGIN) {
    if (drawing) {
      zxv_throw(zxv_string("SpriteBatch.end must precede begin"));
    }
    u_set(self, "drawing", zxv_boolean(1));
    u_set(self, "frame", zxv_array());
    u_set(self, "pending", zxv_array());
  } else {
    if (!drawing) {
      zxv_throw(zxv_string("SpriteBatch.begin must precede draw or end"));
    }
    zx_value pending = u_get(self, "pending");
    if (op == DRAW) {
      u_push(pending, sprite(u_get(self, "viewport"), args));
    } else {
      for (int i = 0; i < zxv_length(pending); i++) {
        u_push(u_get(self, "frame"), u_at(pending, i));
      }
      u_set(self, "pending", zxv_array());
      if (op == END) {
        u_set(self, "drawing", zxv_boolean(0));
      }
    }
  }
  return zxv_undefined();
}

static zx_value batch_new(zx_value view) {
  zx_value self =
      zxv_record("viewport", view, "drawing", zxv_boolean(0), "frame", zxv_array());

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"begin", "draw",    "flush",
                                        "end",   "dispose", "view"};
    for (int i = 0; i <= VIEW; i++) {
      gdx_share(methods, names[i], batch_event, i, 0);
    }
  }
  zxv_set_prototype(self, methods);

  u_set(self, "isDrawing", getter(self, "drawing"));
  return self;
}

static zx_value hdpi_new(zx_value context, zx_value args) {
  return gdx_identify(zxv_object(), "com.badlogic.gdx.graphics.glutils.HdpiUtils");
}

static void zx_module_init(void) {
  zxv_type_source(
      "export type Gdx = object;\n"
      "export type ScissorStack = object;\n"

      "import type { TextureFilter } from \"./contracts.c\";\n"
      "import type { TextureWrap } from \"./contracts.c\";\n"
      "import type { Rectangle } from \"./gdx.c\";\n"
      "import type { Camera, Vector3 } from \"./vector3.c\";\n"
      "import type { Ray } from \"./vector3.c\";\n"
      "import type { TextureData as ImageSource, Pixmap } from \"./pixmaps.c\"; import "
      "type { Format } "
      "from \"./contracts.c\"; import type { FileHandle } from \"./files.c\";\n"
#include "gl_calls.h"
      "interface Vector2 { x: number; y: number; set(value: Vector2 | number, "
      "y?: number): Vector2; cpy(): Vector2; add(value: Vector2 | number, y?: "
      "number): Vector2; sub(value: Vector2 | number, y?: number): Vector2; "
      "scl(value: Vector2 | number, y?: number): Vector2; nor(): Vector2; "
      "len(): number; len2(): number; dst(value: Vector2 | number, y?: "
      "number): number; dst2(value: Vector2 | number, y?: number): number; "
      "dot(value: Vector2 | number, y?: number): number; crs(value: Vector2 | "
      "number, y?: number): number; isZero(margin?: number): boolean; "
      "setZero(): Vector2; lerp(target: Vector2, alpha: number): Vector2; "
      "rotateRad(radians: number): Vector2; rotateDeg(degrees: number): "
      "Vector2; mulAdd(value: Vector2, scalar: number | Vector2): Vector2; "
      "limit(length: number): Vector2; limit2(lengthSquared: number): "
      "Vector2; clamp(min: number, max: number): Vector2; setLength(length: "
      "number): Vector2; setLength2(lengthSquared: number): Vector2; "
      "angle(reference?: Vector2): number; angleDeg(reference?: Vector2): "
      "number; angleRad(reference?: Vector2): number; setAngle(degrees: "
      "number): Vector2; setAngleDeg(degrees: number): Vector2; "
      "setAngleRad(radians: number): Vector2; rotate(degrees: number): "
      "Vector2; rotateAround(reference: Vector2, degrees: number): Vector2; "
      "rotateAroundDeg(reference: Vector2, degrees: number): Vector2; "
      "rotateAroundRad(reference: Vector2, radians: number): Vector2; "
      "rotate90(direction: number): Vector2; epsilonEquals( value: Vector2 | "
      "number | null, yOrEpsilon?: number, epsilon?: number ): boolean; "
      "isUnit(margin?: number): boolean; isOnLine(other: Vector2, epsilon?: "
      "number): boolean; isCollinear(other: Vector2, epsilon?: number): "
      "boolean; isCollinearOpposite(other: Vector2, epsilon?: number): "
      "boolean; isPerpendicular(other: Vector2, epsilon?: number): boolean; "
      "hasSameDirection(other: Vector2): boolean; hasOppositeDirection(other: "
      "Vector2): boolean; setToRandomDirection(): Vector2; toString(): string; "
      "fromString(text: string): Vector2; idt(other: Vector2 | null): boolean; "
      "equals(value: unknown): boolean; hashCode(): number; interpolate(target: "
      "Vector2, alpha: number, interpolation: { apply(alpha: number): number }): "
      "Vector2; mul(matrix: { val: number[] }): Vector2; } export interface "
      "ApplicationListener { create(): "
      "void; resize(width: number, height: number): void; render(): void; "
      "pause(): void; resume(): void; dispose(): void; } export interface "
      "Screen { show(): void; hide(): void; render(delta: number): void; "
      "resize(width: number, height: number): void; pause(): void; resume(): "
      "void; dispose(): void; } export interface Game extends "
      "ApplicationListener { setScreen(screen: Screen | null): void; "
      "getScreen(): Screen | null; } export interface Graphics { "
      "supportsExtension(extension:string):boolean; "
      "getWidth(): number; getHeight(): number; getDeltaTime(): number; "
      "getBackBufferWidth():number; getBackBufferHeight():number; "
      "getBackBufferScale():number; getRawDeltaTime():number; "
      "getGL20():GL20Calls|null;getGL30():GL30Calls|null;getGL31():GL31Calls|null;"
      "getGL32():GL32Calls|null;"
      "setGL20(value:GL20Calls|null):void;setGL30(value:GL30Calls|null):void;setGL31("
      "value:GL31Calls|null):"
      "void;setGL32(value:GL32Calls|null):void;"
      "isGL30Available():boolean;isGL31Available():boolean;isGL32Available():boolean; "
      "getSafeInsetLeft():number;getSafeInsetTop():number;getSafeInsetBottom():number;"
      "getSafeInsetRight():number;getFrameId():number;getFramesPerSecond():number;"
      "getType():any;getGLVersion():any;getPpiX():number;getPpiY():number;"
      "getPpcX():number;getPpcY():number;getDensity():number;"
      "supportsDisplayModeChange():boolean;getPrimaryMonitor():any;getMonitor():any;"
      "getMonitors():any;getDisplayModes(monitor?:any):any;getDisplayMode(monitor?:any)"
      ":"
      "any;setFullscreenMode(mode:any):boolean;setWindowedMode(width:number,height:"
      "number):boolean;setTitle(title:string):void;setUndecorated(value:boolean):void;"
      "setResizable(value:boolean):void;setVSync(value:boolean):void;setForegroundFPS("
      "fps:number):void;getBufferFormat():any;setContinuousRendering(value:boolean):"
      "void;isContinuousRendering():boolean;requestRendering():void;isFullscreen():"
      "boolean;newCursor(pixmap:any,x:number,y:number):any;setCursor(cursor:any):void;"
      "setSystemCursor(cursor:any):void; "
      "} export type EnumValue=object; "
      "export interface FPSLogger {log():void;setBound(bound:number):void;} "
      "export declare const FPSLogger:{new(bound?:number):FPSLogger;}; "
      "/** A program has one thread, so a started one runs its work once in each "
      "frame. */ "
      "export interface PauseableThread {start():void;run():void;onPause():void;"
      "onResume():void;isPaused():boolean;stopThread():void;} "
      "export declare const PauseableThread:{new(work:Runnable|(()=>void)):"
      "PauseableThread;}; "
      "export interface GdxNativesLoader {} export declare const GdxNativesLoader:"
      "{new():GdxNativesLoader;disableNativesLoading:boolean;load():void;}; "
      "export declare const Clipboard:object; "
      "export declare const ApplicationLogger:object; "
      "export declare const Graphics:object; "
      "export declare const LifecycleListener:object; "
      "export interface Runnable {run():void;} export interface LifecycleListener "
      "{pause():void;resume():void;dispose():void;} export interface ApplicationLogger "
      "{log(tag:string,message:string,exception?:unknown):void;error(tag:string,"
      "message:string,exception?:unknown):void;debug(tag:string,message:string,"
      "exception?:unknown):void;} export interface Clipboard {hasContents():boolean;"
      "getContents():string|null;setContents(text:string|null):void;} "
      "export interface Application extends ApplicationLogger "
      "{getType():any;getVersion():number;getJavaHeap():number;getNativeHeap():number;"
      "getApplicationListener():"
      "ApplicationListener;getGraphics():Graphics;getInput():Input;"
      "getClipboard():Clipboard;getFiles():any;getPreferences(name:string):any;"
      "postRunnable(task:Runnable|(()=>void)):void;exit():"
      "void;addLifecycleListener(listener:LifecycleListener):void;"
      "removeLifecycleListener(listener:LifecycleListener):void;setLogLevel(level:"
      "number):void;getLogLevel():number;setApplicationLogger(logger:"
      "ApplicationLogger):void;getApplicationLogger():ApplicationLogger;"
      "getAudio():any;getNet():any;"
      "} export interface Input { "
      "getX(pointer?:number): number; getY(pointer?:number): number; "
      "isTouched(pointer?:number): boolean; "
      "getDeltaX(pointer?:number):number;getDeltaY(pointer?:number):number;"
      "getPressure(pointer?:number):number;getMaxPointers():number;"
      "getAccelerometerX():number;getAccelerometerY():number;getAccelerometerZ():"
      "number;getGyroscopeX():number;getGyroscopeY():number;getGyroscopeZ():number;"
      "getAzimuth():number;getPitch():number;getRoll():number;getRotationMatrix("
      "matrix:number[]):void;getRotation():number;getNativeOrientation():any;"
      "isPeripheralAvailable(peripheral:any):boolean;isButtonJustPressed(button:"
      "number):boolean;isKeyJustPressed(code:number):boolean;getTextInput(listener:"
      "any,title:string,text:string,hint:string,type?:any):void;"
      "setKeyboardHeightObserver(observer:any):void;vibrate(kind:any,second?:any,"
      "fallback?:boolean):void;setCatchKey(code:number,catching:boolean):void;"
      "isCatchKey(code:number):boolean;setInputProcessor(processor:any):void;"
      "getInputProcessor():any;setCursorCatched(caught:boolean):void;"
      "isCursorCatched():boolean;setCursorPosition(x:number,y:number):void;"
      "getCurrentEventTime():number; "
      "setOnscreenKeyboardVisible(visible:boolean,type?:unknown):void;"
      "openTextInputField(configuration:unknown):void;closeTextInputField(confirm:"
      "boolean,callback?:unknown):void;isTextInputFieldOpened():boolean; "
      "justTouched(): boolean; isKeyPressed(code: number): boolean; "
      "isButtonPressed(button:number):boolean; } export interface Services "
      "{new():object;graphics:Graphics;files:any;audio:any; "
      "gl:GL20Calls;gl20:GL20Calls;gl30:GL30Calls;gl31:GL31Calls;gl32:GL32Calls;app:"
      "Application; "
      "input: Input; net: any; } export "
      "interface Host { frame(timeMillis: "
      "number, width: number, height: number): boolean; "
      "frame(timeMillis:number,width:number,height:number,backBufferWidth:number,"
      "backBufferHeight:number):boolean; pointer(x: number, y: "
      "number, pressed: boolean,button?:number): void; key(code: number, pressed: "
      "boolean): void; "
      "pause(): void; resume(): void; "
      "dispose(): void; } "
#include "game_viewport_types.h"
#include "game_texture_types.h"
      "export interface SpriteBatch { begin(): void; draw(texture: ImageTexture, x: "
      "number, y: number, width?: number, height?: number): void; flush(): "
      "void; end(): void; isDrawing(): boolean; dispose(): void; view(): "
      "Element; } export declare const Gdx: Services; export declare const "
      "createApplication: (listener: ApplicationListener,type?:EnumValue) => Host; "
      "interface GestureVector {x:number;y:number;} export interface GestureListener "
      "{touchDown(x:number,y:number,pointer:number,button:number):boolean;tap(x:"
      "number,y:number,count:number,button:number):boolean;longPress(x:number,y:"
      "number):boolean;fling(velocityX:number,velocityY:number,button:number):boolean;"
      "pan(x:number,y:number,deltaX:number,deltaY:number):boolean;panStop(x:number,y:"
      "number,pointer:number,button:number):boolean;zoom(initial:number,distance:"
      "number):boolean;pinch(initial1:GestureVector,initial2:GestureVector,pointer1:"
      "GestureVector,pointer2:GestureVector):boolean;pinchStop():void;} export declare "
      "const GestureListener:{}; export interface GestureAdapter extends "
      "GestureListener {} export declare const GestureAdapter:{new():GestureAdapter}; "
      "export interface GestureDetector {keyDown(code:number):boolean;keyUp(code:"
      "number):boolean;keyTyped(character:number):boolean;mouseMoved(x:number,y:"
      "number):boolean;scrolled(x:number,y:number):boolean;touchDown(x:number,y:"
      "number,pointer:number,button:number):boolean;touchUp(x:number,y:number,pointer:"
      "number,button:number):boolean;touchDragged(x:number,y:number,pointer:number):"
      "boolean;touchCancelled(x:number,y:number,pointer:number,button:number):boolean;"
      "cancel():void;reset():void;isPanning():boolean;isLongPressed(seconds?:number):"
      "boolean;invalidateTapSquare():void;setTapSquareSize(half:number):void;"
      "setTapRectangleSize(halfWidth:number,halfHeight:number):void;"
      "setTapCountInterval(seconds:number):void;setLongPressSeconds(seconds:number):"
      "void;setMaxFlingDelay(nanos:number):void;} export declare const GestureDetector:"
      "{new(listener:GestureListener|null):GestureDetector;new(halfTapSquare:number,"
      "tapInterval:number,longPress:number,maxFlingDelay:number,listener:"
      "GestureListener|null):GestureDetector;new(halfTapWidth:number,halfTapHeight:"
      "number,tapInterval:number,longPress:number,maxFlingDelay:number,listener:"
      "GestureListener|null):GestureDetector}; "
      "export interface ApplicationAdapter extends ApplicationListener {} "
      "export declare const ApplicationAdapter:{new():ApplicationAdapter}; "
      "export interface ScreenAdapter extends Screen {} "
      "export declare const ScreenAdapter:{new():ScreenAdapter}; "
      "export interface Task {run():void;cancel():void;isScheduled():boolean;"
      "getExecuteTimeMillis():number;} export declare const Task:{new():Task}; "
      "export interface Timer {scheduleTask(task:Task|null,delaySeconds:number,"
      "intervalSeconds?:number,repeatCount?:number):Task;postTask(task:Task|null):Task;"
      "stop():void;start():void;clear():void;isEmpty():boolean;delay(millis:number):"
      "void;} export declare const Timer:{new():Timer;instance():Timer;post(task:Task|"
      "null):Task;schedule(task:Task|null,delaySeconds:number,intervalSeconds?:number,"
      "repeatCount?:number):Task;Task:{new():Task}}; export "
      "declare const Game: { new (): Game }; "
      "export declare const SpriteBatch: { new "
      "(viewport: Viewport): SpriteBatch };"
      "export declare const Screen: {}; export declare const ApplicationListener: "
      "{};\n");
  state = zxv_record("width", zxv_number(0), "height", zxv_number(0), "delta",
                     zxv_number(0), "x", zxv_number(0), "y", zxv_number(0), "down",
                     zxv_boolean(0), "just", zxv_boolean(0));
  zx_value graphics =
      zxv_record("getWidth", getter(state, "width"), "getHeight",
                 getter(state, "height"), "getDeltaTime", getter(state, "delta"));
  graphics_size(0, 0, 0, 0);
  u_set(graphics, "getBackBufferWidth", getter(state, "bufferWidth"));
  u_set(graphics, "getBackBufferHeight", getter(state, "bufferHeight"));
  u_set(graphics, "getBackBufferScale", zxv_bind(graphics_scale, state));
  u_set(graphics, "supportsExtension", zxv_bind(graphics_extension, zxv_null()));
  u_set(graphics, "getRawDeltaTime", getter(state, "delta"));
  zx_value input = zxv_record("getX", getter(state, "x"), "getY", getter(state, "y"),
                              "isTouched", zxv_bind(input_touched, zxv_null()),
                              "justTouched", getter(state, "just"));
  clear_input();
  u_number(state, "eventTime", 0);
  u_set(input, "getCurrentEventTime", zxv_bind(event_time, zxv_null()));
  u_set(input, "isButtonPressed", zxv_bind(button_pressed, state));
  u_set(input, "isKeyPressed", zxv_bind(key_pressed, state));
  /* Like a desktop backend, the host has no on-screen keyboard or text field. */
  u_set(input, "setOnscreenKeyboardVisible", zxv_bind(adapter_ignore, zxv_null()));
  u_set(input, "openTextInputField", zxv_bind(adapter_ignore, zxv_null()));
  u_set(input, "closeTextInputField", zxv_bind(adapter_ignore, zxv_null()));
  u_set(input, "isTextInputFieldOpened", zxv_bind(constant_value, zxv_boolean(0)));
  services = zxv_import("./services.c", "services");
  device_services(graphics, input);
  u_set(state, "graphics", graphics);
  u_set(state, "input", input);
  u_set(services, "graphics", graphics);
  u_set(services, "input", input);
  u_set(services, "app", zxv_null());
  u_set(services, "gl", zxv_null());
  static const char *const available[] = {"isGL30Available", "isGL31Available",
                                          "isGL32Available"};
  for (int i = 0; i < 4; i++) {
    u_set(services, gl_slots[i], zxv_null());
    u_set(graphics, gl_slots[i], zxv_null());
    u_set(graphics, gl_readers[i], getter(graphics, gl_slots[i]));
    u_set(graphics, gl_writers[i], u_bind(graphics_slot, graphics, 0, i));
    if (i) {
      u_set(graphics, available[i - 1], u_bind(graphics_slot, graphics, 1, i));
    }
  }
  /* Textures and fonts read files by name, also in a program that names no file. */
  zxv_import("./files.c", "Files");
  zxv_export("Gdx",
             gdx_register(services, "com.badlogic.gdx.Gdx", GDX_DEFAULT_CTOR, NULL));
  zxv_export("FPSLogger", gdx_register(zxv_bind(fps_new, zxv_null()), FPS_LOGGER,
                                       GDX_DEFAULT_CTOR, NULL));
  zxv_export("PauseableThread",
             gdx_register(zxv_bind(thread_new, zxv_null()), PAUSEABLE, 0, NULL));
  zxv_export("GdxNativesLoader", natives_type());
  zxv_export("Clipboard", gdx_register(zxv_object(), GDX_CLIPBOARD, 0, NULL));
  zxv_export("Graphics",
             gdx_register(zxv_object(), "com.badlogic.gdx.Graphics", 0, NULL));
  zxv_export("LifecycleListener",
             gdx_register(zxv_object(), "com.badlogic.gdx.LifecycleListener", 0, NULL));
  zxv_export("ApplicationLogger",
             gdx_register(zxv_object(), "com.badlogic.gdx.ApplicationLogger", 0, NULL));
  zxv_export("createApplication", zxv_bind(application, zxv_null()));
  zxv_export("ApplicationAdapter", gdx_register(zxv_bind(adapter_new, zxv_null()),
                                                "com.badlogic.gdx.ApplicationAdapter",
                                                GDX_DEFAULT_CTOR, NULL));
  zx_value task = task_class();
  zxv_export("GestureDetector",
             gdx_register(zxv_bind(gesture_new, zxv_null()), GESTURE_NAME, 0,
                          "com.badlogic.gdx.InputAdapter"));
  zxv_export("GestureAdapter",
             gdx_register(zxv_bind(gesture_adapter_new, zxv_null()),
                          GESTURE_NAME ".GestureAdapter",
                          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, NULL));
  zxv_export("GestureListener",
             gdx_register(zxv_object(), GESTURE_NAME ".GestureListener",
                          GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("Task", task);
  zxv_export("Timer", timer_class(task));
  zxv_export("Screen", gdx_register(zxv_object(), "com.badlogic.gdx.Screen", 0, NULL));
  zxv_export(
      "ApplicationListener",
      gdx_register(zxv_object(), "com.badlogic.gdx.ApplicationListener", 0, NULL));
  zxv_export("Game", gdx_register(zxv_bind(game_new, zxv_null()), GAME_NAME, 0, NULL));
  zxv_export("ScreenAdapter",
             gdx_register(zxv_bind(screen_adapter_new, zxv_null()),
                          "com.badlogic.gdx.ScreenAdapter", GDX_DEFAULT_CTOR, NULL));
  zxv_export("Viewport",
             gdx_register(zxv_bind(viewport_new, zxv_number(VIEW_BASE)),
                          "com.badlogic.gdx.utils.viewport.Viewport", 0, NULL));
  zxv_export("FitViewport",
             gdx_register(zxv_bind(viewport_new, zxv_number(VIEW_FIT)),
                          "com.badlogic.gdx.utils.viewport.FitViewport", 0,
                          "com.badlogic.gdx.utils.viewport.ScalingViewport"));
  zxv_export("FillViewport",
             gdx_register(zxv_bind(viewport_new, zxv_number(VIEW_FILL)),
                          "com.badlogic.gdx.utils.viewport.FillViewport", 0,
                          "com.badlogic.gdx.utils.viewport.ScalingViewport"));
  zxv_export("StretchViewport",
             gdx_register(zxv_bind(viewport_new, zxv_number(VIEW_STRETCH)),
                          "com.badlogic.gdx.utils.viewport.StretchViewport", 0,
                          "com.badlogic.gdx.utils.viewport.ScalingViewport"));
  zxv_export("ScalingViewport",
             gdx_register(zxv_bind(viewport_new, zxv_number(VIEW_SCALE)),
                          "com.badlogic.gdx.utils.viewport.ScalingViewport", 0,
                          "com.badlogic.gdx.utils.viewport.Viewport"));
  zxv_export("ExtendViewport",
             gdx_register(zxv_bind(viewport_new, zxv_number(VIEW_EXTEND)),
                          "com.badlogic.gdx.utils.viewport.ExtendViewport", 0,
                          "com.badlogic.gdx.utils.viewport.Viewport"));
  zxv_export("ScreenViewport",
             gdx_register(zxv_bind(viewport_new, zxv_number(VIEW_SCREEN)),
                          "com.badlogic.gdx.utils.viewport.ScreenViewport",
                          GDX_DEFAULT_CTOR,
                          "com.badlogic.gdx.utils.viewport.Viewport"));
  zx_value stack = zxv_bind(scissors_new, zxv_null()),
           hdpi = zxv_bind(hdpi_new, zxv_null());
  scissors_init(stack, hdpi);
  zxv_export("ScissorStack", gdx_register(stack, SCISSOR_STACK, GDX_DEFAULT_CTOR, 0));
  zxv_export("HdpiUtils",
             gdx_register(hdpi, "com.badlogic.gdx.graphics.glutils.HdpiUtils",
                          GDX_DEFAULT_CTOR, NULL));
  zx_value gl_texture = zxv_bind(texture_base, zxv_null());
  u_set(gl_texture, "uploadImageData", zxv_bind(texture_upload, zxv_null()));
  u_set(gl_texture, "getMaxAnisotropicFilterLevel",
        zxv_bind(texture_max_filter, zxv_null()));
  zxv_export("TextureData", zxv_import("./pixmaps.c", "TextureData"));
  zxv_export("GLOnlyTextureData", gdx_register(zxv_bind(only_texture_data, zxv_null()),
                                               ONLY_DATA_NAME, 0, TEXTURE_DATA_NAME));
  zxv_export("GLTexture", gdx_register(gl_texture, GL_TEXTURE_NAME, 0, NULL));
  static const char *const managed[] = {"clearAllTextures", "invalidateAllTextures",
                                        "setAssetManager", "getManagedStatus",
                                        "getNumManagedTextures"};
  zx_value texture =
      texture_class(texture_construct, 3553, "Managed textures/app: { ", managed);
  zxv_export("Texture", gdx_register(texture, TEXTURE_NAME, 0, GL_TEXTURE_NAME));
  /* The lower modules make textures and read atlases with these. */
  u_set(services, "loadTexture", texture);
  u_set(services, "readAtlas", zxv_bind(atlas_read, zxv_null()));
  zxv_export("SpriteBatch", zxv_callback(batch_new));
}
