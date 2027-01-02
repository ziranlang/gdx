#ifndef GDX_NETWORK_REMOTE_H
#define GDX_NETWORK_REMOTE_H
#include "network_http.h"

/* RemoteInput and RemoteSender from libGDX 1.14.2 (Apache-2.0). Upstream reads the
 * connection on a thread; here every frame of the application takes a turn. */
#define REMOTE_NAME "com.badlogic.gdx.input.RemoteInput"
#define SENDER_NAME "com.badlogic.gdx.input.RemoteSender"

enum {
  REMOTE_POINTERS = 20,
  REMOTE_KEYS = 256,
  REMOTE_PORT = 8190,
  REMOTE_IDLE = 3000
};

enum {
  SEND_KEY_DOWN,
  SEND_KEY_UP,
  SEND_KEY_TYPED,
  SEND_TOUCH_DOWN,
  SEND_TOUCH_UP,
  SEND_TOUCH_DRAGGED,
  SEND_ACCEL,
  SEND_COMPASS,
  SEND_SIZE,
  SEND_GYRO
};

static zx_value remote_filled(int count, zx_value value) {
  return gdx_extend(zxv_array(), count, value);
}

static void remote_put(zx_value self, const char *name, int at, zx_value value) {
  zxv_set(u_get(self, name), zxv_number(at), value);
}

static zx_value remote_service(const char *name) {
  return u_get(zxv_import("./services.c", "services"), name);
}

static uint32_t remote_word(zx_value link) {
  uint32_t word = 0;
  for (int i = 0; i < 4; i++) {
    word = word << 8 | (uint32_t)link_byte(link);
  }
  return word;
}

/* A Java cast from float to int. */
static int remote_whole(float value) {
  return value != value            ? 0
         : value >= 2147483648.0f  ? 2147483647
         : value <= -2147483648.0f ? (int)-2147483648.0
                                   : (int)value;
}

static int remote_scale(zx_value link, float size, const char *name) {
  float at = (float)(int32_t)remote_word(link),
        full = (float)zxv_as_number(
            gdx_invoke(remote_service("graphics"), name, zxv_array()));
  return remote_whole(at / size * full);
}

static void remote_touch(zx_value self, zx_value processor, int kind, int x, int y,
                         int pointer) {
  int drag = kind == SEND_TOUCH_DRAGGED, down = kind == SEND_TOUCH_DOWN;
  remote_put(self, "_dx", pointer,
             zxv_number(drag ? x - u_int(u_get(self, "_x"), pointer) : 0));
  remote_put(self, "_dy", pointer,
             zxv_number(drag ? y - u_int(u_get(self, "_y"), pointer) : 0));
  if (!u_is_null(processor)) {
    zx_value where = zxv_list(zxv_number(x), zxv_number(y), zxv_number(pointer));
    if (!drag) {
      u_push(where, zxv_number(0));
    }
    gdx_invoke(processor,
               drag   ? "touchDragged"
               : down ? "touchDown"
                      : "touchUp",
               where);
  }
  if (!drag) {
    remote_put(self, "_touched", pointer, zxv_boolean(down));
  }
  if (down) {
    u_set(self, "_justTouched", zxv_boolean(1));
  }
  remote_put(self, "_x", pointer, zxv_number(x));
  remote_put(self, "_y", pointer, zxv_number(y));
}

static void remote_key(zx_value self, zx_value processor, int kind, int code) {
  int typed = kind == SEND_KEY_TYPED, down = kind == SEND_KEY_DOWN;
  if (!u_is_null(processor)) {
    gdx_invoke(processor,
               typed  ? "keyTyped"
               : down ? "keyDown"
                      : "keyUp",
               zxv_list(zxv_number(code)));
  }
  if (typed) {
    return;
  }
  if (code < 0 || code >= REMOTE_KEYS) {
    file_fail("ArrayIndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  if (zxv_truth(u_at(u_get(self, "_keys"), code)) != down) {
    remote_put(self, "_keys", code, zxv_boolean(down));
    u_number(self, "_keyCount", u_num(self, "_keyCount") + (down ? 1 : -1));
  }
  if (down) {
    u_set(self, "_justKey", zxv_boolean(1));
    remote_put(self, "_justKeys", code, zxv_boolean(1));
  }
}

/* One event, posted so that it reaches the program between two frames. */
static zx_value remote_event(zx_value event, zx_value args) {
  zx_value self = u_at(event, 0), processor = u_get(self, "_processor");
  int kind = u_int(event, 1);
  u_set(self, "_justTouched", zxv_boolean(0));
  if (zxv_truth(u_get(self, "_justKey"))) {
    u_set(self, "_justKey", zxv_boolean(0));
    u_set(self, "_justKeys", remote_filled(REMOTE_KEYS, zxv_boolean(0)));
  }
  if (kind >= SEND_TOUCH_DOWN && kind <= SEND_TOUCH_DRAGGED) {
    remote_touch(self, processor, kind, u_int(event, 2), u_int(event, 3),
                 u_int(event, 4));
  } else if (kind >= SEND_KEY_DOWN && kind <= SEND_KEY_TYPED) {
    remote_key(self, processor, kind, u_int(event, 2));
  }
  return zxv_undefined();
}

static int remote_size(int kind) {
  return kind == SEND_KEY_DOWN || kind == SEND_KEY_UP                      ? 4
         : kind == SEND_KEY_TYPED                                          ? 2
         : kind >= SEND_TOUCH_DOWN && kind <= SEND_TOUCH_DRAGGED           ? 12
         : kind == SEND_SIZE                                               ? 8
         : kind == SEND_ACCEL || kind == SEND_COMPASS || kind == SEND_GYRO ? 12
                                                                           : 0;
}

static void remote_read(zx_value self, zx_value link, int kind) {
  zx_value event = zxv_list(self, zxv_number(kind));
  if (kind == SEND_ACCEL || kind == SEND_COMPASS || kind == SEND_GYRO) {
    zx_value values = u_get(self, kind == SEND_ACCEL     ? "_accel"
                                  : kind == SEND_COMPASS ? "_compass"
                                                         : "_gyro");
    for (int i = 0; i < 3; i++) {
      zxv_set(values, zxv_number(i), gdx_bits_float(remote_word(link)));
    }
  } else if (kind == SEND_SIZE) {
    u_set(self, "_width", gdx_bits_float(remote_word(link)));
    u_set(self, "_height", gdx_bits_float(remote_word(link)));
  } else if (kind == SEND_KEY_TYPED) {
    int high = link_byte(link);
    u_push(event, zxv_number(high * 256 + link_byte(link)));
  } else if (remote_size(kind) == 4) {
    u_push(event, zxv_number((int32_t)remote_word(link)));
  } else if (remote_size(kind) == 12) {
    int x = remote_scale(link, (float)u_num(self, "_width"), "getWidth"),
        y = remote_scale(link, (float)u_num(self, "_height"), "getHeight");
    u_push(event, zxv_number(x));
    u_push(event, zxv_number(y));
    u_push(event, zxv_number((int32_t)remote_word(link)));
  }
  gdx_invoke(remote_service("app"), "postRunnable",
             zxv_list(zxv_bind(remote_event, event)));
}

static void remote_tell(zx_value self, const char *name) {
  zx_value listener = u_get(self, "_listener");
  u_set(self, "_connected", zxv_boolean(!strcmp(name, "onConnected")));
  if (!file_absent(listener)) {
    gdx_invoke(listener, name, zxv_array());
  }
}

static void remote_drop(zx_value self) {
  link_close(u_get(self, "_link"));
  u_set(self, "_link", zxv_null());
  u_set(self, "_event", zxv_null());
  remote_tell(self, "onDisconnected");
}

/* Take everything that arrived. */
static zx_value remote_turn(zx_value self, zx_value args) {
  if (!zxv_truth(u_get(self, "_began"))) {
    u_set(self, "_began", zxv_boolean(1));
    remote_tell(self, "onDisconnected");
  }
  zx_value link = u_get(self, "_link");
  if (u_is_null(link)) {
    link = net_accept(u_get(self, "_server"));
    if (u_is_null(link)) {
      return zxv_undefined();
    }
    u_set(self, "_link", link);
    u_set(self, "_greeted", zxv_boolean(0));
    u_number(self, "_heard", zxv_now());
    remote_tell(self, "onConnected");
  }
  net_drain(0);
  link_pull(link);
  if (link_ready(link)) {
    u_number(self, "_heard", zxv_now());
  }
  if (link_ready(link) && !zxv_truth(u_get(self, "_greeted"))) {
    u_set(self, "_greeted", zxv_boolean(1));
    u_set(self, "_multi", zxv_boolean(link_byte(link) != 0));
  }
  while (zxv_truth(u_get(self, "_greeted"))) {
    if (u_is_null(u_get(self, "_event"))) {
      if (link_ready(link) < 4) {
        break;
      }
      u_number(self, "_event", (int32_t)remote_word(link));
    }
    int kind = u_num(self, "_event");
    if (link_ready(link) < remote_size(kind)) {
      break;
    }
    u_set(self, "_event", zxv_null());
    remote_read(self, link, kind);
  }
  if (zxv_truth(u_get(link, "ended")) ||
      zxv_now() - u_num(self, "_heard") > REMOTE_IDLE) {
    remote_drop(self);
  }
  return zxv_undefined();
}

static zx_value remote_frame(zx_value self, zx_value args) {
  remote_turn(self, args);
  gdx_invoke(remote_service("app"), "postRunnable",
             zxv_list(zxv_bind(remote_frame, self)));
  return zxv_undefined();
}

enum {
  REMOTE_CONNECTED,
  REMOTE_IPS,
  REMOTE_RUN,
  REMOTE_JUST_TOUCHED,
  REMOTE_TOUCHED,
  REMOTE_PRESSURE,
  REMOTE_BUTTON,
  REMOTE_JUST_BUTTON,
  REMOTE_KEY,
  REMOTE_JUST_KEY,
  REMOTE_ASK,
  REMOTE_LISTEN,
  REMOTE_LISTENER,
  REMOTE_AVAILABLE
};

static int remote_down(zx_value self, int pointer) {
  if (pointer < 0 || pointer >= REMOTE_POINTERS) {
    file_fail("ArrayIndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  return zxv_truth(u_at(u_get(self, "_touched"), pointer));
}

static zx_value remote_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), first = u_at(args, 0);
  int op = u_int(binding, 1),
      code = u_is_undefined(first) ? 0 : (int)u_value_number(first);
  switch (op) {
  case REMOTE_CONNECTED:
    return u_get(self, "_connected");
  case REMOTE_IPS:
    return u_get(self, "ips");
  case REMOTE_RUN:
    return remote_turn(self, args);
  case REMOTE_JUST_TOUCHED:
    return u_get(self, "_justTouched");
  case REMOTE_TOUCHED:
    return zxv_boolean(remote_down(self, code));
  case REMOTE_PRESSURE:
    return zxv_number(remote_down(self, code));
  case REMOTE_BUTTON:
    for (int i = 0; i < REMOTE_POINTERS && !code; i++) {
      if (remote_down(self, i)) {
        return zxv_boolean(1);
      }
    }
    return zxv_boolean(0);
  case REMOTE_JUST_BUTTON:
    return zxv_boolean(!code && zxv_truth(u_get(self, "_justTouched")));
  case REMOTE_KEY:
  case REMOTE_JUST_KEY:
    if (code == -1) {
      return op == REMOTE_KEY ? zxv_boolean(u_num(self, "_keyCount") > 0)
                              : u_get(self, "_justKey");
    }
    return code < 0 || code >= REMOTE_KEYS
               ? zxv_boolean(0)
               : u_at(u_get(self, op == REMOTE_KEY ? "_keys" : "_justKeys"), code);
  case REMOTE_ASK:
    return gdx_invoke(gdx_invoke(remote_service("app"), "getInput", zxv_array()),
                      "getTextInput", args);
  case REMOTE_LISTEN:
    u_set(self, "_processor", first);
    break;
  case REMOTE_LISTENER:
    return u_get(self, "_processor");
  case REMOTE_AVAILABLE: {
    zx_value kinds = zxv_import("./contracts.c", "Peripheral");
    if (zxv_equal(first, u_get(kinds, "MultitouchScreen"))) {
      return u_get(self, "_multi");
    }
    return zxv_boolean(zxv_equal(first, u_get(kinds, "Accelerometer")) ||
                       zxv_equal(first, u_get(kinds, "Compass")));
  }
  }
  return zxv_undefined();
}

/* The value of one pointer, or one sensor axis when the binding names it. */
static zx_value remote_value(zx_value binding, zx_value args) {
  zx_value list = u_get(u_at(binding, 0), "_x"), first = u_at(args, 0);
  int axis = u_int(binding, 2),
      at = u_is_undefined(first) ? 0 : (int)u_value_number(first);
  static const char *const names[] = {"_x",     "_y",    "_dx",     "_dy",
                                      "_accel", "_gyro", "_compass"};
  list = u_get(u_at(binding, 0), names[u_int(binding, 1)]);
  if (axis >= 0) {
    return u_at(list, axis);
  }
  if (at < 0 || at >= REMOTE_POINTERS) {
    file_fail("ArrayIndexOutOfBoundsException", zxv_null(), zxv_null());
  }
  return u_at(list, at);
}

static zx_value remote_same(zx_value value, zx_value args) {
  return value;
}

/* (), (listener), (port) or (port, listener) */
static zx_value remote_new(zx_value held, zx_value args) {
  zx_value first = u_at(args, 0), listener = u_at(args, 1), port = first;
  if (!zxv_is_number(first)) {
    port = u_get(u_get(held, "type"), "DEFAULT_PORT");
    listener = first;
  }
  zx_value server = net_listen(zxv_string("0.0.0.0"), port);
  if (u_is_null(server)) {
    file_fail(
        "GdxRuntimeException",
        zxv_concat(
            net_text(zxv_string("Couldn't open listening socket at port '"), "", port),
            zxv_string("'")),
        zxv_record("name", zxv_string("BindException"), "message",
                   zxv_string("Address already in use"), "cause", zxv_null()));
  }
  zx_value zero = zxv_number(0), no = zxv_boolean(0),
           self =
               zxv_record("_server", server, "_listener", listener, "_link", zxv_null(),
                          "_event", zxv_null(), "_processor", zxv_null());
  const char *flags[] = {"_began",     "_greeted",     "_multi",
                         "_connected", "_justTouched", "_justKey"},
             *numbers[] = {"_width", "_height", "_keyCount", "_heard"},
             *pointers[] = {"_x", "_y", "_dx", "_dy"},
             *axes[] = {"_accel", "_gyro", "_compass"},
             *point_names[] = {"getX", "getY", "getDeltaX", "getDeltaY"},
             *axis_names[] =
                 {"getAccelerometerX", "getAccelerometerY", "getAccelerometerZ",
                  "getGyroscopeX",     "getGyroscopeY",     "getGyroscopeZ",
                  "getAzimuth",        "getPitch",          "getRoll"},
             *names[] = {"isConnected",
                         "getIPs",
                         "run",
                         "justTouched",
                         "isTouched",
                         "getPressure",
                         "isButtonPressed",
                         "isButtonJustPressed",
                         "isKeyPressed",
                         "isKeyJustPressed",
                         "getTextInput",
                         "setInputProcessor",
                         "getInputProcessor",
                         "isPeripheralAvailable"},
             *quiet[] = {"setOnscreenKeyboardVisible",
                         "openTextInputField",
                         "closeTextInputField",
                         "setKeyboardHeightObserver",
                         "vibrate",
                         "setCatchKey",
                         "setCursorCatched",
                         "setCursorPosition",
                         "getRotationMatrix"},
             *off[] = {"isCatchKey", "isCursorCatched", "isTextInputFieldOpened"};
  for (int i = 0; i < u_count(flags); i++) {
    u_set(self, flags[i], no);
  }
  for (int i = 0; i < u_count(numbers); i++) {
    u_set(self, numbers[i], zero);
  }
  for (int i = 0; i < u_count(pointers); i++) {
    u_set(self, pointers[i], remote_filled(REMOTE_POINTERS, zero));
    u_set(self, point_names[i], u_bind(remote_value, self, i, -1));
  }
  for (int i = 0; i < u_count(axes); i++) {
    u_set(self, axes[i], remote_filled(3, zero));
  }
  for (int i = 0; i < u_count(axis_names); i++) {
    u_set(self, axis_names[i], u_bind(remote_value, self, 4 + i / 3, i % 3));
  }
  for (int i = 0; i < u_count(names); i++) {
    u_set(self, names[i], u_bind(remote_call, self, i, 0));
  }
  for (int i = 0; i < u_count(quiet); i++) {
    u_set(self, quiet[i], zxv_bind(remote_same, zxv_undefined()));
  }
  for (int i = 0; i < u_count(off); i++) {
    u_set(self, off[i], zxv_bind(remote_same, no));
  }
  u_set(self, "_touched", remote_filled(REMOTE_POINTERS, no));
  u_set(self, "_keys", remote_filled(REMOTE_KEYS, no));
  u_set(self, "_justKeys", remote_filled(REMOTE_KEYS, no));
  u_set(self, "ips", zxv_list(zxv_string("127.0.0.1")));
  u_set(self, "getMaxPointers", zxv_bind(remote_same, zxv_number(REMOTE_POINTERS)));
  u_set(self, "getRotation", zxv_bind(remote_same, zero));
  u_set(self, "getCurrentEventTime", zxv_bind(remote_same, zero));
  u_set(self, "getNativeOrientation",
        zxv_bind(remote_same,
                 u_get(zxv_import("./contracts.c", "Orientation"), "Landscape")));
  gdx_implement(self, "com.badlogic.gdx.Input");
  gdx_identify(self, REMOTE_NAME);
  if (!file_absent(remote_service("app"))) {
    gdx_invoke(remote_service("app"), "postRunnable",
               zxv_list(zxv_bind(remote_frame, self)));
  }
  return self;
}

static void sender_word(zx_value bytes, uint32_t word) {
  for (int shift = 24; shift >= 0; shift -= 8) {
    u_push(bytes, zxv_number((word >> shift) & 255));
  }
}

static zx_value sender_write(zx_value binding, zx_value args) {
  zx_value bytes = u_at(binding, 1);
  link_send(u_at(binding, 0), bytes, 0, zxv_length(bytes));
  return zxv_undefined();
}

/* A failed write ends the connection without an error, as upstream does. */
static void sender_send(zx_value self, zx_value bytes) {
  zx_value tried =
      zxv_protect(zxv_bind(sender_write, zxv_list(u_get(self, "_link"), bytes)));
  if (!zxv_truth(u_at(tried, 0))) {
    u_set(self, "_connected", zxv_boolean(0));
  }
}

enum { SENDER_CANCELLED = SEND_TOUCH_DRAGGED + 1, SENDER_NOTHING, SENDER_CONNECTED };

static zx_value sender_call(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), bytes = zxv_array();
  int op = u_int(binding, 1);
  if (op == SENDER_CONNECTED) {
    return u_get(self, "_connected");
  }
  if (op == SENDER_NOTHING || !zxv_truth(u_get(self, "_connected"))) {
    return zxv_boolean(0);
  }
  op = op == SENDER_CANCELLED ? SEND_TOUCH_UP : op;
  sender_word(bytes, (uint32_t)op);
  if (op == SEND_KEY_TYPED) {
    zx_value first = u_at(args, 0);
    int unit = zxv_is_string(first) ? (int)zxv_char_code(first, 0) : u_int(args, 0);
    u_push(bytes, zxv_number((unit >> 8) & 255));
    u_push(bytes, zxv_number(unit & 255));
  } else {
    int count = op < SEND_KEY_TYPED ? 1 : 3;
    for (int i = 0; i < count; i++) {
      sender_word(bytes, (uint32_t)u_int(args, i));
    }
  }
  sender_send(self, bytes);
  return zxv_boolean(0);
}

static zx_value sender_update(zx_value self, zx_value args) {
  static const char *const names[] = {
      "getAccelerometerX", "getAccelerometerY", "getAccelerometerZ", "getAzimuth",
      "getPitch",          "getRoll",           "getWidth",          "getHeight",
      "getGyroscopeX",     "getGyroscopeY",     "getGyroscopeZ"};
  static const int heads[] = {SEND_ACCEL, -1, -1,        SEND_COMPASS, -1, -1,
                              SEND_SIZE,  -1, SEND_GYRO, -1,           -1};
  if (!zxv_truth(u_get(self, "_connected"))) {
    return zxv_undefined();
  }
  zx_value bytes = zxv_array();
  for (int i = 0; i < u_count(names); i++) {
    int size = i == 6 || i == 7;
    if (heads[i] >= 0) {
      sender_word(bytes, (uint32_t)heads[i]);
    }
    zx_value value =
        gdx_invoke(remote_service(size ? "graphics" : "input"), names[i], zxv_array());
    sender_word(bytes, gdx_float_bits(zxv_as_number(value)));
  }
  sender_send(self, bytes);
  return zxv_undefined();
}

static zx_value sender_new(zx_value unused, zx_value args) {
  zx_value address = net_address(u_at(args, 0)), link = zxv_null(),
           input = remote_service("input"),
           self = zxv_record("_connected", zxv_boolean(0));
  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"keyDown",        "keyUp",      "keyTyped",
                                        "touchDown",      "touchUp",    "touchDragged",
                                        "touchCancelled", "mouseMoved", "isConnected"};
    for (int i = 0; i < u_count(names); i++) {
      gdx_share(methods, names[i], sender_call, i, 0);
    }
    gdx_share(methods, "scrolled", sender_call, SENDER_NOTHING, 0);
    gdx_share_self(methods, "sendUpdate", sender_update);
    gdx_implement(methods, "com.badlogic.gdx.InputProcessor");
    gdx_identify(methods, SENDER_NAME);
  }
  zxv_set_prototype(self, methods);

  if (!u_is_null(address)) {
    link = net_connect(address, u_at(args, 1));
  }
  if (u_is_null(link)) {
    zx_value where = net_text(
        zxv_concat(zxv_string("couldn't connect to "), zxv_to_string(u_at(args, 0))),
        ":", u_at(args, 1));
    gdx_invoke(remote_service("app"), "log",
               zxv_list(zxv_string("RemoteSender"), where));
    return self;
  }
  u_set(self, "_link", link);
  zx_value many = u_get(zxv_import("./contracts.c", "Peripheral"), "MultitouchScreen");
  int multi = zxv_truth(gdx_invoke(input, "isPeripheralAvailable", zxv_list(many)));
  link_send(link, zxv_list(zxv_number(multi)), 0, 1);
  u_set(self, "_connected", zxv_boolean(1));
  gdx_invoke(input, "setInputProcessor", zxv_list(self));
  return self;
}
#endif
