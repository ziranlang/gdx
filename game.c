#include "../ui/components.h"
#include "../math/ziran_batch.h"
#include "gl_slots.h"

static zx_value state;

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

enum { FRAME, POINTER, PAUSE, RESUME, DISPOSE };

static zx_value host_event(zx_value binding, zx_value args) {
  zx_value host = u_at(binding, 0), listener = u_get(host, "listener");
  int action = u_int(binding, 1);
  if (flag(host, "disposed")) {
    return zxv_boolean(0);
  }
  int running = flag(host, "created"), paused = flag(host, "paused");
  if (action == POINTER) {
    int down = zxv_truth(u_at(args, 2));
    if (!paused && down && !flag(state, "down")) {
      u_set(state, "just", zxv_boolean(1));
    }
    u_set(state, "down", zxv_boolean(down && !paused));
    u_number(state, "x", u_int(args, 0));
    u_number(state, "y", u_int(args, 1));
  } else if (action == PAUSE || action == DISPOSE) {
    u_set(host, "paused", zxv_boolean(1));
    u_set(state, "just", zxv_boolean(0));
    u_set(state, "down", zxv_boolean(0));
    if (running && !paused) {
      zxv_method0(listener, "pause");
    }
    if (action == DISPOSE) {
      u_set(host, "disposed", zxv_boolean(1));
      if (running) {
        zxv_method0(listener, "dispose");
      }
      u_set(state, "active", zxv_boolean(0));
    }
  } else if (action == RESUME && paused) {
    u_set(host, "paused", zxv_boolean(0));
    u_set(host, "last", zxv_undefined());
    if (running) {
      zxv_method0(listener, "resume");
    }
  } else if (action == FRAME && !paused) {
    double now = u_at_number(args, 0);
    int width = u_int(args, 1), height = u_int(args, 2);
    if (width <= 0 || height <= 0) {
      return zxv_boolean(0);
    }
    int resize =
        !running || width != u_num(state, "width") || height != u_num(state, "height");
    u_number(state, "width", width);
    u_number(state, "height", height);
    u_number(state, "delta",
             u_is_undefined(u_get(host, "last"))
                 ? 0
                 : u_max(0, now - u_num(host, "last")) / 1000);
    u_number(host, "last", now);
    if (!running) {
      u_set(host, "created", zxv_boolean(1));
      zxv_method0(listener, "create");
    }
    if (resize) {
      zxv_method2(listener, "resize", zxv_number(width), zxv_number(height));
    }
    zxv_method0(listener, "render");
    u_set(state, "just", zxv_boolean(0));
    return zxv_boolean(1);
  }
  return zxv_boolean(0);
}

static zx_value application(zx_value listener) {
  if (flag(state, "active")) {
    zxv_throw(zxv_string("Dispose the active application before starting another"));
  }
  u_set(state, "active", zxv_boolean(1));
  zx_value host = zxv_record("listener", listener);
  const char *names[] = {"frame", "pointer", "pause", "resume", "dispose"};
  for (int i = 0; i <= DISPOSE; i++) {
    u_set(host, names[i], u_bind(host_event, host, i, 0));
  }
  return host;
}

enum { SWITCH, RENDER, RESIZE, SUSPEND, CONTINUE, HIDE, CREATE };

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
      zxv_method2(screen, "resize", u_get(state, "width"), u_get(state, "height"));
    }
  } else if (zxv_truth(screen)) {
    if (op == RENDER) {
      zxv_method1(screen, "render", u_get(state, "delta"));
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

static zx_value game_new(void) {
  zx_value game = zxv_record("screen", zxv_null());
  u_set(game, "getScreen", getter(game, "screen"));
  const char *names[] = {"setScreen", "render",  "resize", "pause",
                         "resume",    "dispose", "create"};
  for (int i = 0; i <= CREATE; i++) {
    u_set(game, names[i], u_bind(screen_event, game, i, 0));
  }
  return game;
}

static zx_value viewport_event(zx_value binding, zx_value args) {
  zx_value view = u_at(binding, 0), p = u_at(args, 0);
  double w = u_num(view, "worldWidth"), h = u_num(view, "worldHeight");
  int op = u_int(binding, 1);
  if (op == 0) {
    int sw = u_int(args, 0), sh = u_int(args, 1);
    if (sw <= 0 || sh <= 0) {
      zxv_throw(zxv_string("FitViewport requires positive screen dimensions"));
    }
    double scale = u_min(sw / w, sh / h);
    int width = (int)floor(w * scale + 0.5), height = (int)floor(h * scale + 0.5);
    u_number(view, "x", (sw - width) / 2);
    u_number(view, "y", (sh - height) / 2);
    u_number(view, "width", width);
    u_number(view, "height", height);
    u_number(view, "screenHeight", sh);
    return zxv_undefined();
  }
  double sx = u_num(view, "width") / w, sy = u_num(view, "height") / h;
  if (sx <= 0 || sy <= 0) {
    zxv_throw(zxv_string("Update FitViewport before projecting"));
  }
  double x = u_num(p, "x"), y = u_num(p, "y");
  if (op == 1) {
    u_number(p, "x", u_num(view, "x") + x * sx);
    u_number(p, "y", u_num(view, "y") + y * sy);
  } else {
    u_number(p, "x", (x - u_num(view, "x")) / sx);
    u_number(p, "y", (u_num(view, "screenHeight") - y - u_num(view, "y")) / sy);
  }
  return p;
}

static zx_value viewport_new(double width, double height) {
  if (width <= 0 || height <= 0) {
    zxv_throw(zxv_string("FitViewport requires positive world dimensions"));
  }
  zx_value view =
      zxv_record("worldWidth", zxv_number(width), "worldHeight", zxv_number(height));
  const char *getters[] = {"getWorldWidth", "getWorldHeight", "getScreenX",
                           "getScreenY",    "getScreenWidth", "getScreenHeight"};
  const char *keys[] = {"worldWidth", "worldHeight", "x", "y", "width", "height"};
  for (int i = 0; i < 6; i++) {
    u_set(view, getters[i], getter(view, keys[i]));
  }
  u_set(view, "update", u_bind(viewport_event, view, 0, 0));
  u_set(view, "project", u_bind(viewport_event, view, 1, 0));
  u_set(view, "unproject", u_bind(viewport_event, view, 2, 0));
  return view;
}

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
  u_set(texture, "dispose", zxv_bind(texture_dispose, texture));
  return texture;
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
      sx, 0, 0, -sy, u_num(view, "x"), u_num(view, "screenHeight") - u_num(view, "y")};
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
  const char *names[] = {"begin", "draw", "flush", "end", "dispose", "view"};
  for (int i = 0; i <= VIEW; i++) {
    u_set(self, names[i], u_bind(batch_event, self, i, 0));
  }
  u_set(self, "isDrawing", getter(self, "drawing"));
  return self;
}

static void zx_module_init(void) {
  zxv_type_source(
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
      "Vector2): boolean; } export interface ApplicationListener { create(): "
      "void; resize(width: number, height: number): void; render(): void; "
      "pause(): void; resume(): void; dispose(): void; } export interface "
      "Screen { show(): void; hide(): void; render(delta: number): void; "
      "resize(width: number, height: number): void; pause(): void; resume(): "
      "void; dispose(): void; } export interface Game extends "
      "ApplicationListener { setScreen(screen: Screen | null): void; "
      "getScreen(): Screen | null; } export interface Graphics { "
      "getWidth(): number; getHeight(): number; getDeltaTime(): number; "
      "getGL20():GL20Calls|null;getGL30():GL30Calls|null;getGL31():GL31Calls|null;"
      "getGL32():GL32Calls|null;"
      "setGL20(value:GL20Calls|null):void;setGL30(value:GL30Calls|null):void;setGL31("
      "value:GL31Calls|null):"
      "void;setGL32(value:GL32Calls|null):void;"
      "isGL30Available():boolean;isGL31Available():boolean;isGL32Available():boolean; "
      "} export interface Services { graphics:Graphics; "
      "gl:GL20Calls;gl20:GL20Calls;gl30:GL30Calls;gl31:GL31Calls;gl32:GL32Calls;app:{"
      "error(tag:"
      "string,message:string,exception?:unknown):void}|null; "
      "input: { getX(): number; getY(): number; isTouched(): boolean; "
      "justTouched(): boolean; }; } export interface Host { frame(timeMillis: "
      "number, width: number, height: number): boolean; pointer(x: number, y: "
      "number, pressed: boolean): void; pause(): void; resume(): void; "
      "dispose(): void; } export interface FitViewport { update(width: "
      "number, height: number, centerCamera?: boolean): void; "
      "getWorldWidth(): number; getWorldHeight(): number; getScreenX(): "
      "number; getScreenY(): number; getScreenWidth(): number; "
      "getScreenHeight(): number; project(point: Vector2): Vector2; "
      "unproject(point: Vector2): Vector2; } export interface Texture { "
      "getWidth(): number; getHeight(): number; dispose(): void; } export "
      "interface SpriteBatch { begin(): void; draw(texture: Texture, x: "
      "number, y: number, width?: number, height?: number): void; flush(): "
      "void; end(): void; isDrawing(): boolean; dispose(): void; view(): "
      "Element; } export declare const Gdx: Services; export declare const "
      "createApplication: (listener: ApplicationListener) => Host; export "
      "declare const Game: { new (): Game }; export declare const "
      "FitViewport: { new (width: number, height: number): FitViewport }; "
      "export declare const Texture: { new (image: Resource, width: number, "
      "height: number): Texture; }; export declare const SpriteBatch: { new "
      "(viewport: FitViewport): SpriteBatch };");
  state = zxv_record("width", zxv_number(0), "height", zxv_number(0), "delta",
                     zxv_number(0), "x", zxv_number(0), "y", zxv_number(0), "down",
                     zxv_boolean(0), "just", zxv_boolean(0));
  zx_value graphics =
      zxv_record("getWidth", getter(state, "width"), "getHeight",
                 getter(state, "height"), "getDeltaTime", getter(state, "delta"));
  zx_value input =
      zxv_record("getX", getter(state, "x"), "getY", getter(state, "y"), "isTouched",
                 getter(state, "down"), "justTouched", getter(state, "just"));
  zx_value services = zxv_record("graphics", graphics, "input", input, "app",
                                 zxv_null(), "gl", zxv_null());
  const char *available[] = {"isGL30Available", "isGL31Available", "isGL32Available"};
  for (int i = 0; i < 4; i++) {
    u_set(services, gl_slots[i], zxv_null());
    u_set(graphics, gl_slots[i], zxv_null());
    u_set(graphics, gl_readers[i], getter(graphics, gl_slots[i]));
    u_set(graphics, gl_writers[i], u_bind(graphics_slot, graphics, 0, i));
    if (i) {
      u_set(graphics, available[i - 1], u_bind(graphics_slot, graphics, 1, i));
    }
  }
  zxv_export("Gdx", services);
  zxv_export("createApplication", zxv_callback(application));
  zxv_export("Game", zxv_callback(game_new));
  zxv_export("FitViewport", zxv_callback(viewport_new));
  zxv_export("Texture", zxv_callback(texture_new));
  zxv_export("SpriteBatch", zxv_callback(batch_new));
}
