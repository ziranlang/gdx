#include "vector3_values.h"

/* libGDX 1.14.2 public key, token and enum contracts (Apache-2.0). */

#include "contract_enum.h"
#include "type_registry.h"
#include "reflection.h"
#include "long_value.h"
#include "text_modes.h"
#include "pixmap_formats.h"

enum { GDX_FILTER, GDX_WRAP, GDX_FACE, GDX_PRIMITIVE, GDX_IMAGE };

static zx_value contract_constant(zx_value value, zx_value args) {
  return value;
}

static zx_value face_copy(zx_value vector, zx_value args) {
  zx_value out = u_at(args, 0);
  if (u_is_null(out)) {
    contract_error("NullPointerException");
  }
  return zxv_method1(out, "set", vector);
}

static void face_vectors(zx_value face, int index) {
  int sign = index % 2 ? -1 : 1, axis = index / 2;
  zx_value direction = v3_new_value(
      zx_vec3(axis == 0 ? sign : 0, axis == 1 ? sign : 0, axis == 2 ? sign : 0));
  zx_value up = v3_new_value(axis == 1 ? zx_vec3(0, 0, sign) : zx_vec3(0, -1, 0));
  u_set(face, "up", up);
  u_set(face, "direction", direction);
  u_set(face, "getUp", zxv_bind(face_copy, up));
  u_set(face, "getDirection", zxv_bind(face_copy, direction));
}

/* The GL values follow the declaration order of each libGDX 1.14.2 enum. */
static zx_value graphics_enum(int kind, zx_value names) {
  zx_value type = contract_enum(names), values = u_get(type, "__values");
  static const int filters[] = {9728, 9729, 9987, 9984, 9985, 9986, 9987};
  static const int wraps[] = {33648, 33071, 10497};
  static const int primitives[] = {0, 1, 4};
  for (int i = 0; i < zxv_length(values); ++i) {
    zx_value value = u_at(values, i);
    if (kind == GDX_IMAGE) {
      u_set(value, "getExtension",
            zxv_bind(contract_constant, zxv_string(i == 0 ? ".cim" : ".png")));
      continue;
    }
    int gl = kind == GDX_FILTER      ? filters[i]
             : kind == GDX_WRAP      ? wraps[i]
             : kind == GDX_PRIMITIVE ? primitives[i]
                                     : 34069 + i;
    u_set(value, kind == GDX_PRIMITIVE ? "getGlType" : "getGLEnum",
          zxv_bind(contract_constant, zxv_number(gl)));
    if (kind == GDX_FILTER) {
      u_set(value, "isMipMap",
            zxv_bind(contract_constant, zxv_boolean(gl != 9728 && gl != 9729)));
    } else if (kind == GDX_FACE) {
      u_number(value, "index", i);
      u_number(value, "glEnum", gl);
      face_vectors(value, i);
    }
  }
  return type;
}

static const char *key_names[256] = {"Unknown",
                                     "Soft Left",
                                     "Soft Right",
                                     "Home",
                                     "Back",
                                     "Call",
                                     "End Call",
                                     "0",
                                     "1",
                                     "2",
                                     "3",
                                     "4",
                                     "5",
                                     "6",
                                     "7",
                                     "8",
                                     "9",
                                     "*",
                                     "#",
                                     "Up",
                                     "Down",
                                     "Left",
                                     "Right",
                                     "Center",
                                     "Volume Up",
                                     "Volume Down",
                                     "Power",
                                     "Camera",
                                     "Clear",
                                     "A",
                                     "B",
                                     "C",
                                     "D",
                                     "E",
                                     "F",
                                     "G",
                                     "H",
                                     "I",
                                     "J",
                                     "K",
                                     "L",
                                     "M",
                                     "N",
                                     "O",
                                     "P",
                                     "Q",
                                     "R",
                                     "S",
                                     "T",
                                     "U",
                                     "V",
                                     "W",
                                     "X",
                                     "Y",
                                     "Z",
                                     ",",
                                     ".",
                                     "L-Alt",
                                     "R-Alt",
                                     "L-Shift",
                                     "R-Shift",
                                     "Tab",
                                     "Space",
                                     "SYM",
                                     "Explorer",
                                     "Envelope",
                                     "Enter",
                                     "Delete",
                                     "`",
                                     "-",
                                     "=",
                                     "[",
                                     "]",
                                     "\\",
                                     ";",
                                     "'",
                                     "/",
                                     "@",
                                     "Num",
                                     "Headset Hook",
                                     "Focus",
                                     "Plus",
                                     "Menu",
                                     "Notification",
                                     "Search",
                                     "Play/Pause",
                                     "Stop Media",
                                     "Next Media",
                                     "Prev Media",
                                     "Rewind",
                                     "Fast Forward",
                                     "Mute",
                                     "Page Up",
                                     "Page Down",
                                     "PICTSYMBOLS",
                                     "SWITCH_CHARSET",
                                     "A Button",
                                     "B Button",
                                     "C Button",
                                     "X Button",
                                     "Y Button",
                                     "Z Button",
                                     "L1 Button",
                                     "R1 Button",
                                     "L2 Button",
                                     "R2 Button",
                                     "Left Thumb",
                                     "Right Thumb",
                                     "Start",
                                     "Select",
                                     "Button Mode",
                                     "Escape",
                                     "Forward Delete",
                                     NULL,
                                     NULL,
                                     "Caps Lock",
                                     "Scroll Lock",
                                     NULL,
                                     NULL,
                                     NULL,
                                     "Print",
                                     "Pause",
                                     NULL,
                                     "End",
                                     "Insert",
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     "L-Ctrl",
                                     "R-Ctrl",
                                     "F1",
                                     "F2",
                                     "F3",
                                     "F4",
                                     "F5",
                                     "F6",
                                     "F7",
                                     "F8",
                                     "F9",
                                     "F10",
                                     "F11",
                                     "F12",
                                     "Num Lock",
                                     "Numpad 0",
                                     "Numpad 1",
                                     "Numpad 2",
                                     "Numpad 3",
                                     "Numpad 4",
                                     "Numpad 5",
                                     "Numpad 6",
                                     "Numpad 7",
                                     "Numpad 8",
                                     "Numpad 9",
                                     "Num /",
                                     "Num *",
                                     "Num -",
                                     "Num +",
                                     "Num .",
                                     "Num ,",
                                     "Num Enter",
                                     "Num =",
                                     "Num (",
                                     "Num )",
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     "F13",
                                     "F14",
                                     "F15",
                                     "F16",
                                     "F17",
                                     "F18",
                                     "F19",
                                     "F20",
                                     "F21",
                                     "F22",
                                     "F23",
                                     "F24",
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     ":",
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL};

static zx_value key_method(zx_value binding, zx_value args) {
  zx_value value = u_at(args, 0);
  if (zxv_as_number(binding) == K_NAME) {
    int key = (int)u_value_number(value);
    if (key < 0 || key > 255) {
      gdx_raise("IllegalArgumentException",
                key < 0 ? "keycode cannot be negative, keycode: #"
                        : "keycode cannot be greater than 255, keycode: #",
                key, 0, 0);
    }
    return key_names[key] ? zxv_string(key_names[key]) : zxv_null();
  }
  if (u_is_null(value)) {
    contract_error("IllegalArgumentException");
  }
  int found = -1;
  for (int i = 0; i < 256; i++) {
    if (key_names[i] && u_is(value, key_names[i])) {
      found = i;
    }
  }
  return zxv_number(found);
}

static zx_value constants_Application(void) {
  zx_value result = zxv_object();
  u_set(result, "LOG_NONE", zxv_number(0));
  u_set(result, "LOG_DEBUG", zxv_number(3));
  u_set(result, "LOG_INFO", zxv_number(2));
  u_set(result, "LOG_ERROR", zxv_number(1));
  return result;
}

static zx_value constants_new(zx_value name, zx_value args) {
  zx_value self = zxv_object();
  zxv_set(self, gdx_marker(name), zxv_boolean(1));
  u_set(self, "__gdxConcreteClass", name);
  return self;
}

/* A class that only holds constants can still be made. */
static zx_value constants_type(const char *name) {
  return zxv_bind(constants_new, zxv_string(name));
}

static zx_value constants_Buttons(void) {
  zx_value result = constants_type("com.badlogic.gdx.Input.Buttons");
  u_set(result, "LEFT", zxv_number(0));
  u_set(result, "RIGHT", zxv_number(1));
  u_set(result, "MIDDLE", zxv_number(2));
  u_set(result, "BACK", zxv_number(3));
  u_set(result, "FORWARD", zxv_number(4));
  return result;
}

static zx_value constants_Keys(void) {
  zx_value result = constants_type("com.badlogic.gdx.Input.Keys");
  u_set(result, "ANY_KEY", zxv_number(-1));
  u_set(result, "NUM_0", zxv_number(7));
  u_set(result, "NUM_1", zxv_number(8));
  u_set(result, "NUM_2", zxv_number(9));
  u_set(result, "NUM_3", zxv_number(10));
  u_set(result, "NUM_4", zxv_number(11));
  u_set(result, "NUM_5", zxv_number(12));
  u_set(result, "NUM_6", zxv_number(13));
  u_set(result, "NUM_7", zxv_number(14));
  u_set(result, "NUM_8", zxv_number(15));
  u_set(result, "NUM_9", zxv_number(16));
  u_set(result, "A", zxv_number(29));
  u_set(result, "ALT_LEFT", zxv_number(57));
  u_set(result, "ALT_RIGHT", zxv_number(58));
  u_set(result, "APOSTROPHE", zxv_number(75));
  u_set(result, "AT", zxv_number(77));
  u_set(result, "B", zxv_number(30));
  u_set(result, "BACK", zxv_number(4));
  u_set(result, "BACKSLASH", zxv_number(73));
  u_set(result, "C", zxv_number(31));
  u_set(result, "CALL", zxv_number(5));
  u_set(result, "CAMERA", zxv_number(27));
  u_set(result, "CAPS_LOCK", zxv_number(115));
  u_set(result, "CLEAR", zxv_number(28));
  u_set(result, "COMMA", zxv_number(55));
  u_set(result, "D", zxv_number(32));
  u_set(result, "DEL", zxv_number(67));
  u_set(result, "BACKSPACE", zxv_number(67));
  u_set(result, "FORWARD_DEL", zxv_number(112));
  u_set(result, "DPAD_CENTER", zxv_number(23));
  u_set(result, "DPAD_DOWN", zxv_number(20));
  u_set(result, "DPAD_LEFT", zxv_number(21));
  u_set(result, "DPAD_RIGHT", zxv_number(22));
  u_set(result, "DPAD_UP", zxv_number(19));
  u_set(result, "CENTER", zxv_number(23));
  u_set(result, "DOWN", zxv_number(20));
  u_set(result, "LEFT", zxv_number(21));
  u_set(result, "RIGHT", zxv_number(22));
  u_set(result, "UP", zxv_number(19));
  u_set(result, "E", zxv_number(33));
  u_set(result, "ENDCALL", zxv_number(6));
  u_set(result, "ENTER", zxv_number(66));
  u_set(result, "ENVELOPE", zxv_number(65));
  u_set(result, "EQUALS", zxv_number(70));
  u_set(result, "EXPLORER", zxv_number(64));
  u_set(result, "F", zxv_number(34));
  u_set(result, "FOCUS", zxv_number(80));
  u_set(result, "G", zxv_number(35));
  u_set(result, "GRAVE", zxv_number(68));
  u_set(result, "H", zxv_number(36));
  u_set(result, "HEADSETHOOK", zxv_number(79));
  u_set(result, "HOME", zxv_number(3));
  u_set(result, "I", zxv_number(37));
  u_set(result, "J", zxv_number(38));
  u_set(result, "K", zxv_number(39));
  u_set(result, "L", zxv_number(40));
  u_set(result, "LEFT_BRACKET", zxv_number(71));
  u_set(result, "M", zxv_number(41));
  u_set(result, "MEDIA_FAST_FORWARD", zxv_number(90));
  u_set(result, "MEDIA_NEXT", zxv_number(87));
  u_set(result, "MEDIA_PLAY_PAUSE", zxv_number(85));
  u_set(result, "MEDIA_PREVIOUS", zxv_number(88));
  u_set(result, "MEDIA_REWIND", zxv_number(89));
  u_set(result, "MEDIA_STOP", zxv_number(86));
  u_set(result, "MENU", zxv_number(82));
  u_set(result, "MINUS", zxv_number(69));
  u_set(result, "MUTE", zxv_number(91));
  u_set(result, "N", zxv_number(42));
  u_set(result, "NOTIFICATION", zxv_number(83));
  u_set(result, "NUM", zxv_number(78));
  u_set(result, "O", zxv_number(43));
  u_set(result, "P", zxv_number(44));
  u_set(result, "PAUSE", zxv_number(121));
  u_set(result, "PERIOD", zxv_number(56));
  u_set(result, "PLUS", zxv_number(81));
  u_set(result, "POUND", zxv_number(18));
  u_set(result, "POWER", zxv_number(26));
  u_set(result, "PRINT_SCREEN", zxv_number(120));
  u_set(result, "Q", zxv_number(45));
  u_set(result, "R", zxv_number(46));
  u_set(result, "RIGHT_BRACKET", zxv_number(72));
  u_set(result, "S", zxv_number(47));
  u_set(result, "SCROLL_LOCK", zxv_number(116));
  u_set(result, "SEARCH", zxv_number(84));
  u_set(result, "SEMICOLON", zxv_number(74));
  u_set(result, "SHIFT_LEFT", zxv_number(59));
  u_set(result, "SHIFT_RIGHT", zxv_number(60));
  u_set(result, "SLASH", zxv_number(76));
  u_set(result, "SOFT_LEFT", zxv_number(1));
  u_set(result, "SOFT_RIGHT", zxv_number(2));
  u_set(result, "SPACE", zxv_number(62));
  u_set(result, "STAR", zxv_number(17));
  u_set(result, "SYM", zxv_number(63));
  u_set(result, "T", zxv_number(48));
  u_set(result, "TAB", zxv_number(61));
  u_set(result, "U", zxv_number(49));
  u_set(result, "UNKNOWN", zxv_number(0));
  u_set(result, "V", zxv_number(50));
  u_set(result, "VOLUME_DOWN", zxv_number(25));
  u_set(result, "VOLUME_UP", zxv_number(24));
  u_set(result, "W", zxv_number(51));
  u_set(result, "X", zxv_number(52));
  u_set(result, "Y", zxv_number(53));
  u_set(result, "Z", zxv_number(54));
  u_set(result, "META_ALT_LEFT_ON", zxv_number(16));
  u_set(result, "META_ALT_ON", zxv_number(2));
  u_set(result, "META_ALT_RIGHT_ON", zxv_number(32));
  u_set(result, "META_SHIFT_LEFT_ON", zxv_number(64));
  u_set(result, "META_SHIFT_ON", zxv_number(1));
  u_set(result, "META_SHIFT_RIGHT_ON", zxv_number(128));
  u_set(result, "META_SYM_ON", zxv_number(4));
  u_set(result, "CONTROL_LEFT", zxv_number(129));
  u_set(result, "CONTROL_RIGHT", zxv_number(130));
  u_set(result, "ESCAPE", zxv_number(111));
  u_set(result, "END", zxv_number(123));
  u_set(result, "INSERT", zxv_number(124));
  u_set(result, "PAGE_UP", zxv_number(92));
  u_set(result, "PAGE_DOWN", zxv_number(93));
  u_set(result, "PICTSYMBOLS", zxv_number(94));
  u_set(result, "SWITCH_CHARSET", zxv_number(95));
  u_set(result, "BUTTON_CIRCLE", zxv_number(255));
  u_set(result, "BUTTON_A", zxv_number(96));
  u_set(result, "BUTTON_B", zxv_number(97));
  u_set(result, "BUTTON_C", zxv_number(98));
  u_set(result, "BUTTON_X", zxv_number(99));
  u_set(result, "BUTTON_Y", zxv_number(100));
  u_set(result, "BUTTON_Z", zxv_number(101));
  u_set(result, "BUTTON_L1", zxv_number(102));
  u_set(result, "BUTTON_R1", zxv_number(103));
  u_set(result, "BUTTON_L2", zxv_number(104));
  u_set(result, "BUTTON_R2", zxv_number(105));
  u_set(result, "BUTTON_THUMBL", zxv_number(106));
  u_set(result, "BUTTON_THUMBR", zxv_number(107));
  u_set(result, "BUTTON_START", zxv_number(108));
  u_set(result, "BUTTON_SELECT", zxv_number(109));
  u_set(result, "BUTTON_MODE", zxv_number(110));
  u_set(result, "NUMPAD_0", zxv_number(144));
  u_set(result, "NUMPAD_1", zxv_number(145));
  u_set(result, "NUMPAD_2", zxv_number(146));
  u_set(result, "NUMPAD_3", zxv_number(147));
  u_set(result, "NUMPAD_4", zxv_number(148));
  u_set(result, "NUMPAD_5", zxv_number(149));
  u_set(result, "NUMPAD_6", zxv_number(150));
  u_set(result, "NUMPAD_7", zxv_number(151));
  u_set(result, "NUMPAD_8", zxv_number(152));
  u_set(result, "NUMPAD_9", zxv_number(153));
  u_set(result, "NUMPAD_DIVIDE", zxv_number(154));
  u_set(result, "NUMPAD_MULTIPLY", zxv_number(155));
  u_set(result, "NUMPAD_SUBTRACT", zxv_number(156));
  u_set(result, "NUMPAD_ADD", zxv_number(157));
  u_set(result, "NUMPAD_DOT", zxv_number(158));
  u_set(result, "NUMPAD_COMMA", zxv_number(159));
  u_set(result, "NUMPAD_ENTER", zxv_number(160));
  u_set(result, "NUMPAD_EQUALS", zxv_number(161));
  u_set(result, "NUMPAD_LEFT_PAREN", zxv_number(162));
  u_set(result, "NUMPAD_RIGHT_PAREN", zxv_number(163));
  u_set(result, "NUM_LOCK", zxv_number(143));
  u_set(result, "WORLD_1", zxv_number(240));
  u_set(result, "WORLD_2", zxv_number(241));
  u_set(result, "COLON", zxv_number(243));
  u_set(result, "F1", zxv_number(131));
  u_set(result, "F2", zxv_number(132));
  u_set(result, "F3", zxv_number(133));
  u_set(result, "F4", zxv_number(134));
  u_set(result, "F5", zxv_number(135));
  u_set(result, "F6", zxv_number(136));
  u_set(result, "F7", zxv_number(137));
  u_set(result, "F8", zxv_number(138));
  u_set(result, "F9", zxv_number(139));
  u_set(result, "F10", zxv_number(140));
  u_set(result, "F11", zxv_number(141));
  u_set(result, "F12", zxv_number(142));
  u_set(result, "F13", zxv_number(183));
  u_set(result, "F14", zxv_number(184));
  u_set(result, "F15", zxv_number(185));
  u_set(result, "F16", zxv_number(186));
  u_set(result, "F17", zxv_number(187));
  u_set(result, "F18", zxv_number(188));
  u_set(result, "F19", zxv_number(189));
  u_set(result, "F20", zxv_number(190));
  u_set(result, "F21", zxv_number(191));
  u_set(result, "F22", zxv_number(192));
  u_set(result, "F23", zxv_number(193));
  u_set(result, "F24", zxv_number(194));
  u_set(result, "MAX_KEYCODE", zxv_number(255));
  u_set(result, "toString", zxv_bind(key_method, zxv_number(K_NAME)));
  u_set(result, "valueOf", zxv_bind(key_method, zxv_number(K_VALUE)));
  return result;
}

static zx_value constants_HttpMethods(void) {
  zx_value result = zxv_object();
  u_set(result, "HEAD", zxv_string("HEAD"));
  u_set(result, "GET", zxv_string("GET"));
  u_set(result, "POST", zxv_string("POST"));
  u_set(result, "PUT", zxv_string("PUT"));
  u_set(result, "PATCH", zxv_string("PATCH"));
  u_set(result, "DELETE", zxv_string("DELETE"));
  return result;
}

static zx_value version_method(zx_value binding, zx_value args) {
  int op = (int)zxv_as_number(binding);
  int32_t major = gdx_i32(u_at_number(args, 0)), minor = gdx_i32(u_at_number(args, 1)),
          revision = gdx_i32(u_at_number(args, 2));
  if (op == 0) {
    revision = gdx_i32((double)revision + 1);
  }
  if (op == 2) {
    revision = gdx_i32((double)revision - 1);
  }
  int compare = 1 != major      ? (1 > major ? 1 : -1)
                : 14 != minor   ? (14 > minor ? 1 : -1)
                : 2 != revision ? (2 > revision ? 1 : -1)
                                : 0;
  return zxv_boolean(op < 2 ? compare >= 0 : compare <= 0);
}

static zx_value align_method(zx_value binding, zx_value args) {
  int op = (int)zxv_as_number(binding), align = gdx_i32(u_at_number(args, 0));
  if (op < 4) {
    static const int mask[] = {8, 16, 2, 4};
    return zxv_boolean((align & mask[op]) != 0);
  }
  if (op == 4) {
    return zxv_boolean((align & 6) == 0);
  }
  if (op == 5) {
    return zxv_boolean((align & 24) == 0);
  }
  return zxv_concat(zxv_string((align & 2)   ? "top,"
                               : (align & 4) ? "bottom,"
                                             : "center,"),
                    zxv_string((align & 8)    ? "left"
                               : (align & 16) ? "right"
                                              : "center"));
}

static zx_value constants_Version(void) {
  zx_value result = constants_type("com.badlogic.gdx.Version");
  u_set(result, "VERSION", zxv_string("1.14.2"));
  u_set(result, "MAJOR", zxv_number(1));
  u_set(result, "MINOR", zxv_number(14));
  u_set(result, "REVISION", zxv_number(2));
  u_set(result, "isHigher", zxv_bind(version_method, zxv_number(0)));
  u_set(result, "isHigherEqual", zxv_bind(version_method, zxv_number(1)));
  u_set(result, "isLower", zxv_bind(version_method, zxv_number(2)));
  u_set(result, "isLowerEqual", zxv_bind(version_method, zxv_number(3)));
  return result;
}

static zx_value constants_Usage(void) {
  zx_value result = constants_type("com.badlogic.gdx.graphics.VertexAttributes.Usage");
  u_set(result, "Position", zxv_number(1));
  u_set(result, "ColorUnpacked", zxv_number(2));
  u_set(result, "ColorPacked", zxv_number(4));
  u_set(result, "Normal", zxv_number(8));
  u_set(result, "TextureCoordinates", zxv_number(16));
  u_set(result, "Generic", zxv_number(32));
  u_set(result, "BoneWeight", zxv_number(64));
  u_set(result, "Tangent", zxv_number(128));
  u_set(result, "BiNormal", zxv_number(256));
  return result;
}

#define GDX_BATCH "com.badlogic.gdx.graphics.g2d.Batch"
#define GDX_POLYGON_BATCH "com.badlogic.gdx.graphics.g2d.PolygonBatch"

static zx_value constants_Batch(void) {
  zx_value result = zxv_object();
  u_set(result, "X1", zxv_number(0));
  u_set(result, "Y1", zxv_number(1));
  u_set(result, "C1", zxv_number(2));
  u_set(result, "U1", zxv_number(3));
  u_set(result, "V1", zxv_number(4));
  u_set(result, "X2", zxv_number(5));
  u_set(result, "Y2", zxv_number(6));
  u_set(result, "C2", zxv_number(7));
  u_set(result, "U2", zxv_number(8));
  u_set(result, "V2", zxv_number(9));
  u_set(result, "X3", zxv_number(10));
  u_set(result, "Y3", zxv_number(11));
  u_set(result, "C3", zxv_number(12));
  u_set(result, "U3", zxv_number(13));
  u_set(result, "V3", zxv_number(14));
  u_set(result, "X4", zxv_number(15));
  u_set(result, "Y4", zxv_number(16));
  u_set(result, "C4", zxv_number(17));
  u_set(result, "U4", zxv_number(18));
  u_set(result, "V4", zxv_number(19));
  return result;
}

#define PARTICLE_CHANNELS_CLASS                                                        \
  "com.badlogic.gdx.graphics.g3d.particles.ParticleChannels"

static zx_value particle_next_id(zx_value state, zx_value args) {
  double id = u_num(state, "next");
  u_number(state, "next", gdx_i32(id + 1));
  return zxv_number(id);
}

static zx_value particle_reset_ids(zx_value binding, zx_value args) {
  u_set(u_at(binding, 0), "next", u_get(u_at(binding, 1), "next"));
  return zxv_undefined();
}

static zx_value particle_channels_new(zx_value global, zx_value args) {
  /* Each controller snapshots the current global counter at construction. */
  zx_value local = zxv_record("next", u_get(global, "next"));
  return gdx_identify(zxv_record("newId", zxv_bind(particle_next_id, local), "resetIds",
                                 zxv_bind(particle_reset_ids, zxv_list(local, global))),
                      PARTICLE_CHANNELS_CLASS);
}

static zx_value particle_descriptor(zx_value id, int count) {
  zx_value descriptor = zxv_object(), methods;
  if (gdx_class(descriptor, "channel_descriptor", 0, &methods)) {
    gdx_identify(
        methods,
        "com.badlogic.gdx.graphics.g3d.particles.ParallelArray.ChannelDescriptor");
  }
  gdx_number_field(descriptor, "id", 1, id);
  gdx_number_field(descriptor, "count", 1, zxv_number(count));
  /* Channels 8 and 9 hold model instances and particle controllers. */
  int object = zxv_as_number(id) == 8 || zxv_as_number(id) == 9;
  u_set(descriptor, "type", object ? zxv_null() : zxv_string("float"));
  u_set(descriptor, "arraySupplier", zxv_null());
  return descriptor;
}

#include "channel_initializers.h"

static zx_value constants_ParticleChannels(void) {
  zx_value global = zxv_record("next", zxv_number(0));
  zx_value result = zxv_bind(particle_channels_new, global);
  u_set(result, "newGlobalId", zxv_bind(particle_next_id, global));
  /* Static initialization order determines the shared channel IDs. */
  static const char *const names[] = {"Life",
                                      "Position",
                                      "PreviousPosition",
                                      "Color",
                                      "TextureRegion",
                                      "Rotation2D",
                                      "Rotation3D",
                                      "Scale",
                                      "ModelInstance",
                                      "ParticleController",
                                      "Acceleration",
                                      "AngularVelocity2D",
                                      "AngularVelocity3D"};
  static const int widths[] = {3, 3, 3, 4, 6, 2, 4, 1, 1, 1, 3, 1, 3};
  for (int i = 0; i < sizeof(widths) / sizeof(widths[0]); ++i) {
    u_set(result, names[i],
          particle_descriptor(particle_next_id(global, zxv_null()), widths[i]));
  }
  u_set(result, "Interpolation", particle_descriptor(zxv_number(-1), 2));
  u_set(result, "Interpolation4", particle_descriptor(zxv_number(-1), 4));
  u_set(result, "Interpolation6", particle_descriptor(zxv_number(-1), 6));
  u_set(result, "CurrentLifeOffset", zxv_number(0));
  u_set(result, "TotalLifeOffset", zxv_number(1));
  u_set(result, "LifePercentOffset", zxv_number(2));
  u_set(result, "RedOffset", zxv_number(0));
  u_set(result, "GreenOffset", zxv_number(1));
  u_set(result, "BlueOffset", zxv_number(2));
  u_set(result, "AlphaOffset", zxv_number(3));
  u_set(result, "InterpolationStartOffset", zxv_number(0));
  u_set(result, "InterpolationDiffOffset", zxv_number(1));
  u_set(result, "VelocityStrengthStartOffset", zxv_number(0));
  u_set(result, "VelocityStrengthDiffOffset", zxv_number(1));
  u_set(result, "VelocityThetaStartOffset", zxv_number(0));
  u_set(result, "VelocityThetaDiffOffset", zxv_number(1));
  u_set(result, "VelocityPhiStartOffset", zxv_number(2));
  u_set(result, "VelocityPhiDiffOffset", zxv_number(3));
  u_set(result, "XOffset", zxv_number(0));
  u_set(result, "YOffset", zxv_number(1));
  u_set(result, "ZOffset", zxv_number(2));
  u_set(result, "WOffset", zxv_number(3));
  u_set(result, "UOffset", zxv_number(0));
  u_set(result, "VOffset", zxv_number(1));
  u_set(result, "U2Offset", zxv_number(2));
  u_set(result, "V2Offset", zxv_number(3));
  u_set(result, "HalfWidthOffset", zxv_number(4));
  u_set(result, "HalfHeightOffset", zxv_number(5));
  u_set(result, "CosineOffset", zxv_number(0));
  u_set(result, "SineOffset", zxv_number(1));
  channel_initializers(result);
  return gdx_register(result, PARTICLE_CHANNELS_CLASS, GDX_DEFAULT_CTOR, NULL);
}

static zx_value constants_MeshBuilder(void) {
  zx_value result = zxv_object();
  u_set(result, "MAX_VERTICES", zxv_number(65536));
  u_set(result, "MAX_INDEX", zxv_number(65535));
  return result;
}

#include "shader_program.h"

static zx_value constants_ShaderProgram(void) {
  zx_value result = shader_constructor();
  u_set(result, "POSITION_ATTRIBUTE", zxv_string("a_position"));
  u_set(result, "NORMAL_ATTRIBUTE", zxv_string("a_normal"));
  u_set(result, "COLOR_ATTRIBUTE", zxv_string("a_color"));
  u_set(result, "TEXCOORD_ATTRIBUTE", zxv_string("a_texCoord"));
  u_set(result, "TANGENT_ATTRIBUTE", zxv_string("a_tangent"));
  u_set(result, "BINORMAL_ATTRIBUTE", zxv_string("a_binormal"));
  u_set(result, "BONEWEIGHT_ATTRIBUTE", zxv_string("a_boneWeight"));
  return result;
}

static zx_value constants_RemoteSender(void) {
  zx_value result = zxv_object();
  u_set(result, "KEY_DOWN", zxv_number(0));
  u_set(result, "KEY_UP", zxv_number(1));
  u_set(result, "KEY_TYPED", zxv_number(2));
  u_set(result, "TOUCH_DOWN", zxv_number(3));
  u_set(result, "TOUCH_UP", zxv_number(4));
  u_set(result, "TOUCH_DRAGGED", zxv_number(5));
  u_set(result, "ACCEL", zxv_number(6));
  u_set(result, "COMPASS", zxv_number(7));
  u_set(result, "SIZE", zxv_number(8));
  u_set(result, "GYRO", zxv_number(9));
  return result;
}

#include "map_metadata.h"
#include "map_objects.h"
#include "map_layers.h"
#include "tile_region.h"
#include "tiled_images.h"
#include "quad_tree.h"
#include "sprite.h"
#include "polygon_sprite.h"
#include "nine_patch.h"
#include "texture_load.h"
#include "texture_atlas.h"

static zx_value constants_NinePatch(void) {
  zx_value result = zxv_bind(patch_new, zxv_null());
  u_set(result, "TOP_LEFT", zxv_number(0));
  u_set(result, "TOP_CENTER", zxv_number(1));
  u_set(result, "TOP_RIGHT", zxv_number(2));
  u_set(result, "MIDDLE_LEFT", zxv_number(3));
  u_set(result, "MIDDLE_CENTER", zxv_number(4));
  u_set(result, "MIDDLE_RIGHT", zxv_number(5));
  u_set(result, "BOTTOM_LEFT", zxv_number(6));
  u_set(result, "BOTTOM_CENTER", zxv_number(7));
  u_set(result, "BOTTOM_RIGHT", zxv_number(8));
  return gdx_register(result, PATCH_CLASS, 0, NULL);
}

#include "decal.h"

static zx_value constants_Decal(void) {
  zx_value result = zxv_bind(decal_new, zxv_null());
  u_set(result, "newDecal", zxv_bind(decal_factory, zxv_null()));
  u_set(result, "SIZE", zxv_number(24));
  u_set(result, "X1", zxv_number(0));
  u_set(result, "Y1", zxv_number(1));
  u_set(result, "Z1", zxv_number(2));
  u_set(result, "C1", zxv_number(3));
  u_set(result, "U1", zxv_number(4));
  u_set(result, "V1", zxv_number(5));
  u_set(result, "X2", zxv_number(6));
  u_set(result, "Y2", zxv_number(7));
  u_set(result, "Z2", zxv_number(8));
  u_set(result, "C2", zxv_number(9));
  u_set(result, "U2", zxv_number(10));
  u_set(result, "V2", zxv_number(11));
  u_set(result, "X3", zxv_number(12));
  u_set(result, "Y3", zxv_number(13));
  u_set(result, "Z3", zxv_number(14));
  u_set(result, "C3", zxv_number(15));
  u_set(result, "U3", zxv_number(16));
  u_set(result, "V3", zxv_number(17));
  u_set(result, "X4", zxv_number(18));
  u_set(result, "Y4", zxv_number(19));
  u_set(result, "Z4", zxv_number(20));
  u_set(result, "C4", zxv_number(21));
  u_set(result, "U4", zxv_number(22));
  u_set(result, "V4", zxv_number(23));
  return gdx_register(result, DECAL_CLASS, GDX_DEFAULT_CTOR, NULL);
}

static zx_value constants_DecalMaterial(void) {
  zx_value result = zxv_bind(decal_material_new, zxv_null());
  u_set(result, "NO_BLEND", zxv_number(-1));
  return gdx_register(result, DECAL_MATERIAL_CLASS, GDX_DEFAULT_CTOR, NULL);
}

#include "particle_spawn.h"
#include "tile_sets.h"

static zx_value constants_Cell(void) {
  zx_value result = zxv_bind(cell_new, zxv_undefined());
  u_set(result, "ROTATE_0", zxv_number(0));
  u_set(result, "ROTATE_90", zxv_number(1));
  u_set(result, "ROTATE_180", zxv_number(2));
  u_set(result, "ROTATE_270", zxv_number(3));
  return result;
}

static zx_value constants_HttpRequestHeader(void) {
  zx_value result = zxv_object();
  u_set(result, "Accept", zxv_string("Accept"));
  u_set(result, "AcceptCharset", zxv_string("Accept-Charset"));
  u_set(result, "AcceptEncoding", zxv_string("Accept-Encoding"));
  u_set(result, "AcceptLanguage", zxv_string("Accept-Language"));
  u_set(result, "AcceptDatetime", zxv_string("Accept-Datetime"));
  u_set(result, "Authorization", zxv_string("Authorization"));
  u_set(result, "CacheControl", zxv_string("Cache-Control"));
  u_set(result, "Connection", zxv_string("Connection"));
  u_set(result, "Cookie", zxv_string("Cookie"));
  u_set(result, "ContentLength", zxv_string("Content-Length"));
  u_set(result, "ContentMD5", zxv_string("Content-MD5"));
  u_set(result, "ContentType", zxv_string("Content-Type"));
  u_set(result, "Date", zxv_string("Date"));
  u_set(result, "Expect", zxv_string("Expect"));
  u_set(result, "From", zxv_string("From"));
  u_set(result, "Host", zxv_string("Host"));
  u_set(result, "IfMatch", zxv_string("If-Match"));
  u_set(result, "IfModifiedSince", zxv_string("If-Modified-Since"));
  u_set(result, "IfNoneMatch", zxv_string("If-None-Match"));
  u_set(result, "IfRange", zxv_string("If-Range"));
  u_set(result, "IfUnmodifiedSince", zxv_string("If-Unmodified-Since"));
  u_set(result, "MaxForwards", zxv_string("Max-Forwards"));
  u_set(result, "Origin", zxv_string("Origin"));
  u_set(result, "Pragma", zxv_string("Pragma"));
  u_set(result, "ProxyAuthorization", zxv_string("Proxy-Authorization"));
  u_set(result, "Range", zxv_string("Range"));
  u_set(result, "Referer", zxv_string("Referer"));
  u_set(result, "TE", zxv_string("TE"));
  u_set(result, "UserAgent", zxv_string("User-Agent"));
  u_set(result, "Upgrade", zxv_string("Upgrade"));
  u_set(result, "Via", zxv_string("Via"));
  u_set(result, "Warning", zxv_string("Warning"));
  return result;
}

static zx_value constants_HttpResponseHeader(void) {
  zx_value result = zxv_object();
  u_set(result, "AccessControlAllowOrigin", zxv_string("Access-Control-Allow-Origin"));
  u_set(result, "AcceptRanges", zxv_string("Accept-Ranges"));
  u_set(result, "Age", zxv_string("Age"));
  u_set(result, "Allow", zxv_string("Allow"));
  u_set(result, "CacheControl", zxv_string("Cache-Control"));
  u_set(result, "Connection", zxv_string("Connection"));
  u_set(result, "ContentEncoding", zxv_string("Content-Encoding"));
  u_set(result, "ContentLanguage", zxv_string("Content-Language"));
  u_set(result, "ContentLength", zxv_string("Content-Length"));
  u_set(result, "ContentLocation", zxv_string("Content-Location"));
  u_set(result, "ContentMD5", zxv_string("Content-MD5"));
  u_set(result, "ContentDisposition", zxv_string("Content-Disposition"));
  u_set(result, "ContentRange", zxv_string("Content-Range"));
  u_set(result, "ContentType", zxv_string("Content-Type"));
  u_set(result, "Date", zxv_string("Date"));
  u_set(result, "ETag", zxv_string("ETag"));
  u_set(result, "Expires", zxv_string("Expires"));
  u_set(result, "LastModified", zxv_string("Last-Modified"));
  u_set(result, "Link", zxv_string("Link"));
  u_set(result, "Location", zxv_string("Location"));
  u_set(result, "P3P", zxv_string("P3P"));
  u_set(result, "Pragma", zxv_string("Pragma"));
  u_set(result, "ProxyAuthenticate", zxv_string("Proxy-Authenticate"));
  u_set(result, "Refresh", zxv_string("Refresh"));
  u_set(result, "RetryAfter", zxv_string("Retry-After"));
  u_set(result, "Server", zxv_string("Server"));
  u_set(result, "SetCookie", zxv_string("Set-Cookie"));
  u_set(result, "Status", zxv_string("Status"));
  u_set(result, "StrictTransportSecurity", zxv_string("Strict-Transport-Security"));
  u_set(result, "Trailer", zxv_string("Trailer"));
  u_set(result, "TransferEncoding", zxv_string("Transfer-Encoding"));
  u_set(result, "Upgrade", zxv_string("Upgrade"));
  u_set(result, "Vary", zxv_string("Vary"));
  u_set(result, "Via", zxv_string("Via"));
  u_set(result, "Warning", zxv_string("Warning"));
  u_set(result, "WWWAuthenticate", zxv_string("WWW-Authenticate"));
  return result;
}

static zx_value http_status_new(zx_value context, zx_value args) {
  zx_value code = zxv_number(gdx_i32(u_at_number(args, 0)));
  return gdx_identify(zxv_record("getStatusCode", zxv_bind(contract_constant, code)),
                      "com.badlogic.gdx.net.HttpStatus");
}

static zx_value constants_HttpStatus(void) {
  zx_value result = zxv_bind(http_status_new, zxv_undefined());
  u_set(result, "SC_CONTINUE", zxv_number(100));
  u_set(result, "SC_SWITCHING_PROTOCOLS", zxv_number(101));
  u_set(result, "SC_PROCESSING", zxv_number(102));
  u_set(result, "SC_OK", zxv_number(200));
  u_set(result, "SC_CREATED", zxv_number(201));
  u_set(result, "SC_ACCEPTED", zxv_number(202));
  u_set(result, "SC_NON_AUTHORITATIVE_INFORMATION", zxv_number(203));
  u_set(result, "SC_NO_CONTENT", zxv_number(204));
  u_set(result, "SC_RESET_CONTENT", zxv_number(205));
  u_set(result, "SC_PARTIAL_CONTENT", zxv_number(206));
  u_set(result, "SC_MULTI_STATUS", zxv_number(207));
  u_set(result, "SC_MULTIPLE_CHOICES", zxv_number(300));
  u_set(result, "SC_MOVED_PERMANENTLY", zxv_number(301));
  u_set(result, "SC_MOVED_TEMPORARILY", zxv_number(302));
  u_set(result, "SC_SEE_OTHER", zxv_number(303));
  u_set(result, "SC_NOT_MODIFIED", zxv_number(304));
  u_set(result, "SC_USE_PROXY", zxv_number(305));
  u_set(result, "SC_TEMPORARY_REDIRECT", zxv_number(307));
  u_set(result, "SC_BAD_REQUEST", zxv_number(400));
  u_set(result, "SC_UNAUTHORIZED", zxv_number(401));
  u_set(result, "SC_PAYMENT_REQUIRED", zxv_number(402));
  u_set(result, "SC_FORBIDDEN", zxv_number(403));
  u_set(result, "SC_NOT_FOUND", zxv_number(404));
  u_set(result, "SC_METHOD_NOT_ALLOWED", zxv_number(405));
  u_set(result, "SC_NOT_ACCEPTABLE", zxv_number(406));
  u_set(result, "SC_PROXY_AUTHENTICATION_REQUIRED", zxv_number(407));
  u_set(result, "SC_REQUEST_TIMEOUT", zxv_number(408));
  u_set(result, "SC_CONFLICT", zxv_number(409));
  u_set(result, "SC_GONE", zxv_number(410));
  u_set(result, "SC_LENGTH_REQUIRED", zxv_number(411));
  u_set(result, "SC_PRECONDITION_FAILED", zxv_number(412));
  u_set(result, "SC_REQUEST_TOO_LONG", zxv_number(413));
  u_set(result, "SC_REQUEST_URI_TOO_LONG", zxv_number(414));
  u_set(result, "SC_UNSUPPORTED_MEDIA_TYPE", zxv_number(415));
  u_set(result, "SC_REQUESTED_RANGE_NOT_SATISFIABLE", zxv_number(416));
  u_set(result, "SC_EXPECTATION_FAILED", zxv_number(417));
  u_set(result, "SC_INSUFFICIENT_SPACE_ON_RESOURCE", zxv_number(419));
  u_set(result, "SC_METHOD_FAILURE", zxv_number(420));
  u_set(result, "SC_UNPROCESSABLE_ENTITY", zxv_number(422));
  u_set(result, "SC_LOCKED", zxv_number(423));
  u_set(result, "SC_FAILED_DEPENDENCY", zxv_number(424));
  u_set(result, "SC_INTERNAL_SERVER_ERROR", zxv_number(500));
  u_set(result, "SC_NOT_IMPLEMENTED", zxv_number(501));
  u_set(result, "SC_BAD_GATEWAY", zxv_number(502));
  u_set(result, "SC_SERVICE_UNAVAILABLE", zxv_number(503));
  u_set(result, "SC_GATEWAY_TIMEOUT", zxv_number(504));
  u_set(result, "SC_HTTP_VERSION_NOT_SUPPORTED", zxv_number(505));
  u_set(result, "SC_INSUFFICIENT_STORAGE", zxv_number(507));
  return result;
}

static zx_value constants_RepeatAction(void) {
  zx_value result = zxv_object();
  u_set(result, "FOREVER", zxv_number(-1));
  return result;
}

static zx_value align_new(zx_value binding, zx_value args) {
  return gdx_identify(zxv_object(), "com.badlogic.gdx.utils.Align");
}

static zx_value constants_Align(void) {
  zx_value result = zxv_bind(align_new, zxv_null());
  gdx_register(result, "com.badlogic.gdx.utils.Align", GDX_DEFAULT_CTOR, NULL);
  u_set(result, "center", zxv_number(1));
  u_set(result, "top", zxv_number(2));
  u_set(result, "bottom", zxv_number(4));
  u_set(result, "left", zxv_number(8));
  u_set(result, "right", zxv_number(16));
  u_set(result, "topLeft", zxv_number(10));
  u_set(result, "topRight", zxv_number(18));
  u_set(result, "bottomLeft", zxv_number(12));
  u_set(result, "bottomRight", zxv_number(20));
  u_set(result, "isLeft", zxv_bind(align_method, zxv_number(0)));
  u_set(result, "isRight", zxv_bind(align_method, zxv_number(1)));
  u_set(result, "isTop", zxv_bind(align_method, zxv_number(2)));
  u_set(result, "isBottom", zxv_bind(align_method, zxv_number(3)));
  u_set(result, "isCenterVertical", zxv_bind(align_method, zxv_number(4)));
  u_set(result, "isCenterHorizontal", zxv_bind(align_method, zxv_number(5)));
  u_set(result, "toString", zxv_bind(align_method, zxv_number(6)));
  return result;
}

static zx_value constants_QuadTreeFloat(void) {
  zx_value result = zxv_bind(quad_new, zxv_array());
  u_set(result, "VALUE", zxv_number(0));
  u_set(result, "X", zxv_number(1));
  u_set(result, "Y", zxv_number(2));
  u_set(result, "DISTSQR", zxv_number(3));
  return result;
}

#include "data_streams.h"
#include "exceptions.h"

enum {
  LZMA_LITERAL,
  LZMA_MATCH,
  LZMA_REP,
  LZMA_SHORT_REP,
  LZMA_IS_LITERAL,
  LZMA_LENGTH
};

static zx_value lzma_state(zx_value binding, zx_value args) {
  int op = zxv_as_number(binding), index = u_int(args, 0);
  if (op == LZMA_LITERAL) {
    return zxv_number(index < 4 ? 0 : index < 10 ? index - 3 : index - 6);
  }
  if (op == LZMA_IS_LITERAL) {
    return zxv_boolean(index < 7);
  }
  if (op == LZMA_LENGTH) {
    int offset = gdx_i32((double)index - 2);
    return zxv_number(offset < 4 ? offset : 3);
  }
  if (index < 7) {
    return zxv_number(op == LZMA_MATCH ? 7 : op == LZMA_REP ? 8 : 9);
  }
  return zxv_number(op == LZMA_MATCH ? 10 : 11);
}

#define LZMA_BASE_NAME "com.badlogic.gdx.utils.compression.lzma.Base"

static zx_value lzma_base_new(zx_value context, zx_value args) {
  return gdx_identify(zxv_object(), LZMA_BASE_NAME);
}

static zx_value constants_Base(void) {
  zx_value result = gdx_register(zxv_bind(lzma_base_new, zxv_null()), LZMA_BASE_NAME,
                                 GDX_DEFAULT_CTOR, NULL);
  static const char *const methods[] = {"StateUpdateChar",  "StateUpdateMatch",
                                        "StateUpdateRep",   "StateUpdateShortRep",
                                        "StateIsCharState", "GetLenToPosState"};
  u_set(result, "StateInit", zxv_bind(contract_constant, zxv_number(0)));
  for (int i = 0; i <= LZMA_LENGTH; i++) {
    u_set(result, methods[i], zxv_bind(lzma_state, zxv_number(i)));
  }
  u_set(result, "kNumRepDistances", zxv_number(4));
  u_set(result, "kNumStates", zxv_number(12));
  u_set(result, "kNumPosSlotBits", zxv_number(6));
  u_set(result, "kDicLogSizeMin", zxv_number(0));
  u_set(result, "kNumLenToPosStatesBits", zxv_number(2));
  u_set(result, "kNumLenToPosStates", zxv_number(4));
  u_set(result, "kMatchMinLen", zxv_number(2));
  u_set(result, "kNumAlignBits", zxv_number(4));
  u_set(result, "kAlignTableSize", zxv_number(16));
  u_set(result, "kAlignMask", zxv_number(15));
  u_set(result, "kStartPosModelIndex", zxv_number(4));
  u_set(result, "kEndPosModelIndex", zxv_number(14));
  u_set(result, "kNumPosModels", zxv_number(10));
  u_set(result, "kNumFullDistances", zxv_number(128));
  u_set(result, "kNumLitPosStatesBitsEncodingMax", zxv_number(4));
  u_set(result, "kNumLitContextBitsMax", zxv_number(8));
  u_set(result, "kNumPosStatesBitsMax", zxv_number(4));
  u_set(result, "kNumPosStatesMax", zxv_number(16));
  u_set(result, "kNumPosStatesBitsEncodingMax", zxv_number(4));
  u_set(result, "kNumPosStatesEncodingMax", zxv_number(16));
  u_set(result, "kNumLowLenBits", zxv_number(3));
  u_set(result, "kNumMidLenBits", zxv_number(3));
  u_set(result, "kNumHighLenBits", zxv_number(8));
  u_set(result, "kNumLowLenSymbols", zxv_number(8));
  u_set(result, "kNumMidLenSymbols", zxv_number(8));
  u_set(result, "kNumLenSymbols", zxv_number(272));
  u_set(result, "kMatchMaxLen", zxv_number(273));
  return result;
}

#include "animation.h"
#include "logger.h"

static void zx_module_init(void) {
  zxv_type_source(
      "import type { PolygonSpriteBatch } from \"./batches.c\";\n"
      "import type { GdxArray } from \"./collections.c\";\n"
      "import type { ObjectSet } from \"./collections.c\";\n"
      "import type { Color } from \"./color.c\";\n"
      "import type { Texture } from \"./game.c\";\n"
      "import type { Polygon } from \"./gdx.c\";\n"
      "import type { Polyline } from \"./gdx.c\";\n"
      "import type { Rectangle } from \"./gdx.c\";\n"
      "import type { Vector2 } from \"./gdx.c\";\n"
      "import type { Circle } from \"./geometry.c\";\n"
      "import type { Ellipse } from \"./geometry.c\";\n"
      "import type { Quaternion } from \"./math.c\";\n"
      "import type { Page } from \"./records.c\";\n"
      "interface AtlasFile { nameWithoutExtension(): string; path(): string; parent(): "
      "AtlasFile; child(name: string): AtlasFile; readString(): string; }\n"
      "interface FrameOrder {name():string;ordinal():number;}\n"
      "interface FrameSource<T> {readonly items:T[];readonly size:number;}\n"
      "export interface Animation<T> { getKeyFrame(time:number,"
      "looping?:boolean):T; getKeyFrameIndex(time:number):number; "
      "getKeyFrames():T[]; getPlayMode():PlayMode; "
      "setPlayMode(mode:FrameOrder):void; "
      "isAnimationFinished(time:number):boolean; "
      "setFrameDuration(seconds:number):void; getFrameDuration():number; "
      "getAnimationDuration():number; }\n"
      "export declare const Animation:{new<T>(frameDuration:number,"
      "keyFrames:FrameSource<T>|T[],playMode?:FrameOrder):Animation<T>;"
      "new<T>(frameDuration:number,...keyFrames:T[]):Animation<T>;};\n"
      "export declare const Null: object; "
      "/** A constructor without parameters. */ export interface Constructor { "
      "getDeclaringClass():any; getParameterTypes():any[]; isAccessible():boolean; "
      "setAccessible(accessible:boolean):void; newInstance(...args:any[]):any; } "
      "export declare const Constructor: object; "
      "export declare const ArrayReflection:{ new():object; "
      "newInstance(type:unknown,size:number):any; getLength(array:any):number; "
      "get(array:any,index:number):any; set(array:any,index:number,value:any):void; }; "
      "export interface Annotation { getAnnotationType():any; "
      "getAnnotation(type:unknown):Annotation|null; } "
      "export interface ReflectedMember { getName():string; getDeclaringClass():any; "
      "isAccessible():boolean; setAccessible(value:boolean):void; "
      "isDefaultAccess():boolean; "
      "isPrivate():boolean; isPublic():boolean; isProtected():boolean; "
      "isStatic():boolean; isFinal():boolean; "
      "isAnnotationPresent(type:unknown):boolean; "
      "getDeclaredAnnotations():Annotation[]; "
      "getDeclaredAnnotation(type:unknown):Annotation|null; } "
      "export interface Field extends ReflectedMember { getType():any; "
      "getElementType(index:number):any; "
      "isTransient():boolean; isVolatile():boolean; isSynthetic():boolean; "
      "get(receiver:any):any; set(receiver:any,value:any):void; } "
      "export interface Method extends ReflectedMember { getReturnType():any; "
      "getParameterTypes():any[]; "
      "isAbstract():boolean; isNative():boolean; isVarArgs():boolean; "
      "invoke(receiver:any,...args:any[]):any; } "
      "export declare const Field:object; "
      "export declare const Method:object; "
      "export declare const Annotation:object; "
      "export declare const ClassReflection:{ new():object; "
      "getInterfaces(type:unknown):any[]; "
      "getConstructors(type:unknown):Constructor[]; "
      "isAnnotationPresent(type:unknown,annotation:unknown):boolean; "
      "getAnnotation(type:unknown,annotation:unknown):Annotation|null; "
      "getAnnotations(type:unknown):Annotation[]; "
      "getFields(type:unknown):Field[]; "
      "getMethods(type:unknown):Method[]; "
      "getField(type:unknown,name:string):Field; "
      "getMethod(type:unknown,name:string,...args:any[]):Method; "
      "getDeclaredAnnotation(type:unknown,annotation:unknown):Annotation|null; "
      "getDeclaredAnnotations(type:unknown):Annotation[]; "
      "getDeclaredFields(type:unknown):Field[]; "
      "getDeclaredMethods(type:unknown):Method[]; "
      "getDeclaredField(type:unknown,name:string):Field; "
      "getDeclaredMethod(type:unknown,name:string,...args:any[]):Method; "
      "/** Knows the classes whose modules are imported. */ "
      "forName(name:string,program?:unknown):any; "
      "isArray(type:unknown):boolean; isPrimitive(type:unknown):boolean; "
      "isAnnotation(type:unknown):boolean; isInterface(type:unknown):boolean; "
      "isAbstract(type:unknown):boolean; getComponentType(type:unknown):any; "
      "getConstructor(type:unknown,...types:any[]):Constructor; "
      "getDeclaredConstructor(type:unknown,...types:any[]):Constructor; "
      "getSimpleName(type:unknown):string;"
      "isEnum(type:unknown):boolean;isMemberClass(type:unknown):boolean;isStaticClass("
      "type:unknown):boolean;"
      "getEnumConstants(type:unknown):unknown[]|null; "
      "isInstance(type:unknown,value:unknown):boolean;"
      "isAssignableFrom(type:unknown,other:unknown):boolean; "
      "newInstance(type:unknown):any;}; "
      "export interface ParticleValue { active:boolean; write(json:any):void; "
      "read(json:any,data:any):void; isActive():boolean; "
      "setActive(value:boolean):void; load(other:ParticleValue):void; } export "
      "interface NumericValue extends ParticleValue { getValue():number; "
      "setValue(value:number):void; } export interface RangedNumericValue "
      "extends ParticleValue { newLowValue():number; "
      "setLow(min:number,max?:number):void; getLowMin():number; "
      "getLowMax():number; setLowMin(min:number):void; "
      "setLowMax(max:number):void; } export interface ScaledNumericValue extends "
      "RangedNumericValue { newHighValue():number; "
      "setHigh(min:number,max?:number):void; getHighMin():number; "
      "getHighMax():number; setHighMin(min:number):void; "
      "setHighMax(max:number):void; timeline:number[]; getTimeline():number[]; "
      "setTimeline(values:number[]):void; getScaling():number[]; "
      "setScaling(values:number[]):void; isRelative():boolean; "
      "setRelative(relative:boolean):void; getScale(percent:number):number; } "
      "export interface GradientColorValue extends ParticleValue { "
      "timeline:number[]; getTimeline():number[]; "
      "setTimeline(values:number[]):void; getColors():number[]; "
      "setColors(values:number[]):void; getColor(percent:number):number[]; "
      "getColor(percent:number,out:number[],offset:number):void; } export "
      "interface SpawnShapeValue extends ParticleValue { "
      "xOffsetValue:RangedNumericValue; yOffsetValue:RangedNumericValue; "
      "zOffsetValue:RangedNumericValue; copy():SpawnShapeValue; init():void; "
      "save(manager:any,data:any):void; load(source:any,data?:any):void; "
      "start():void; "
      "spawnAux(vector:Vector3,percent:number):void; "
      "spawn(vector:Vector3,percent:number):Vector3; } export interface "
      "PrimitiveSpawnShapeValue extends SpawnShapeValue { "
      "spawnWidthValue:ScaledNumericValue; spawnHeightValue:ScaledNumericValue; "
      "spawnDepthValue:ScaledNumericValue; getSpawnWidth():ScaledNumericValue; "
      "getSpawnHeight():ScaledNumericValue; getSpawnDepth():ScaledNumericValue; "
      "setDimensions(width:number,height:number,depth:number):void; "
      "setEdges(edges:boolean):void; isEdges():boolean; } export interface "
      "Triangle { pick(out:Vector3):Vector3; } export declare const Triangle: { "
      "new(x1:number,y1:number,z1:number,x2:number,y2:number,z2:number,x3:number,y3:"
      "number,z3:number):Triangle; "
      "pick(x1:number,y1:number,z1:number,x2:number,y2:number,z2:number,x3:number,y3:"
      "number,z3:number,out:Vector3):Vector3; "
      "}; export declare const ParticleValue: "
      "{new(source?:ParticleValue):ParticleValue;}; export declare const "
      "NumericValue: {new():NumericValue;}; export declare const "
      "RangedNumericValue: {new():RangedNumericValue;}; export declare const "
      "ScaledNumericValue: {new():ScaledNumericValue;}; export declare const "
      "GradientColorValue: {new():GradientColorValue;}; export interface "
      "PointSpawnShapeValue extends PrimitiveSpawnShapeValue { } export declare "
      "const PointSpawnShapeValue: "
      "{new(source?:PointSpawnShapeValue):PointSpawnShapeValue;}; export "
      "interface LineSpawnShapeValue extends PrimitiveSpawnShapeValue { } export "
      "declare const LineSpawnShapeValue: "
      "{new(source?:LineSpawnShapeValue):LineSpawnShapeValue;}; export interface "
      "RectangleSpawnShapeValue extends PrimitiveSpawnShapeValue { } export "
      "declare const RectangleSpawnShapeValue: "
      "{new(source?:RectangleSpawnShapeValue):RectangleSpawnShapeValue;}; export "
      "interface CylinderSpawnShapeValue extends PrimitiveSpawnShapeValue { } "
      "export declare const CylinderSpawnShapeValue: "
      "{new(source?:CylinderSpawnShapeValue):CylinderSpawnShapeValue;}; export "
      "interface EllipseSpawnShapeValue extends PrimitiveSpawnShapeValue { "
      "getSide():SpawnSide; setSide(side:SpawnSide):void; } export declare const "
      "EllipseSpawnShapeValue: "
      "{new(source?:EllipseSpawnShapeValue):EllipseSpawnShapeValue;}; "
      "export interface QuadResults {size:number; add(v:number):void; "
      "clear():void; get(i:number):number;} export interface QuadTreeFloat "
      "{readonly maxValues:number; readonly maxDepth:number; "
      "x:number;y:number;width:number;height:number;depth:number;count:number;values:"
      "number[];nw:QuadTreeFloat|null;sw:QuadTreeFloat|null;ne:QuadTreeFloat|null;se:"
      "QuadTreeFloat|null;setBounds(x:number,y:number,w:number,h:number):void;reset():"
      "void;add(value:number,x:number,y:number):void;query(rect:MapBounds,results:"
      "QuadResults):void;query(x:number,y:number,r:number,results:QuadResults):void;"
      "nearest(x:number,y:number,result:QuadResults):boolean;} "
      "export interface PolygonRegion "
      "{getRegion():TextureRegion;getVertices():number[];getTriangles():number[];"
      "getTextureCoords():number[];} "
      "export declare const "
      "PolygonRegion:{new(region:TextureRegion,vertices:number[],triangles:number[]):"
      "PolygonRegion;}; "
      "export interface PolygonSprite "
      "{draw(batch:PolygonSpriteBatch,alpha?:number):void;getRegion():PolygonRegion;"
      "setRegion(region:PolygonRegion):void;set(sprite:"
      "PolygonSprite):void;"
      "getVertices():number[];getBoundingRectangle():Rectangle;getColor():Color;"
      "getPackedColor():Color;"
      "setColor(color:SpriteColor):void;setColor(r:number,g:number,b:number,a:number):"
      "void;"
      "getX():number;getY():number;getOriginX():number;getOriginY():number;getWidth():"
      "number;getHeight():number;getRotation():number;getScaleX():number;getScaleY():"
      "number;"
      "setBounds(x:number,y:number,w:number,h:number):void;setSize(w:number,h:number):"
      "void;setPosition(x:number,y:number):void;setX(x:number):void;setY(y:number):"
      "void;"
      "translate(x:number,y:number):void;translateX(x:number):void;translateY(y:number)"
      ":void;setOrigin(x:number,y:number):void;"
      "setRotation(degrees:number):void;rotate(degrees:number):void;setScale(x:number,"
      "y?:number):void;scale(amount:number):void;} "
      "export declare const "
      "PolygonSprite:{new(source:PolygonRegion|PolygonSprite):PolygonSprite;}; "
      "export interface SpriteColor extends MapTint { toFloatBits():number; "
      "toString():string; } export interface Sprite extends TextureRegion "
      "{draw(batch:VertexBatch,alphaModulation?:number):void;getX():number;getY():"
      "number;getWidth():number;getHeight():number;getOriginX():"
      "number;getOriginY():number;getRotation():number;getScaleX():number;getScaleY():"
      "number;getColor():Color;getPackedColor():number;getVertices():number[];"
      "getBoundingRectangle():Rectangle;set(sprite:Sprite|null):void;setBounds(x:"
      "number,y:number,w:number,h:number):void;setSize(w:number,h:number):void;"
      "setPosition(x:number,y:number):void;setOriginBasedPosition(x:number,y:number):"
      "void;setCenter(x:number,y:number):void;setCenterX(x:number):void;setCenterY(y:"
      "number):void;setX(x:number):void;setY(y:number):void;translate(x:number,y:"
      "number):void;translateX(x:number):void;translateY(y:number):void;setOrigin(x:"
      "number,y:number):void;setOriginCenter():void;setRotation(degrees:number):void;"
      "rotate(degrees:number):void;setScale(x:number,y?:number):void;scale(amount:"
      "number):void;rotate90(clockwise:boolean):void;setFlip(x:boolean,y:boolean):void;"
      "setColor(color:SpriteColor):void;setColor(r:number,g:number,b:number,a:number):"
      "void;setAlpha(a:number):void;setPackedColor(value:number):void;} "
      "export declare const "
      "Sprite:{new():Sprite;new(source:Sprite|TextureRegion|RegionTexture):Sprite;new("
      "texture:RegionTexture,w:number,h:number):Sprite;new(source:TextureRegion|"
      "RegionTexture,x:number,y:number,w:number,h:number):Sprite}; "
      "export interface EnumValue { name(): string; ordinal(): number; "
      "equals(other: unknown): boolean; compareTo(other: EnumValue): number; "
      "toString(): string; }\n"
      "export interface ApplicationLevels { readonly LOG_NONE: number; readonly "
      "LOG_DEBUG: number; readonly LOG_INFO: number; readonly LOG_ERROR: number; }\n"
      "export interface Buttons { readonly LEFT: number; readonly RIGHT: number; "
      "readonly MIDDLE: number; readonly BACK: number; readonly FORWARD: number; }\n"
      "export interface Keys { readonly ANY_KEY: number; readonly NUM_0: number; "
      "readonly NUM_1: number; readonly NUM_2: number; readonly NUM_3: number; "
      "readonly NUM_4: number; readonly NUM_5: number; readonly NUM_6: number; "
      "readonly NUM_7: number; readonly NUM_8: number; readonly NUM_9: number; "
      "readonly A: number; readonly ALT_LEFT: number; readonly ALT_RIGHT: number; "
      "readonly APOSTROPHE: number; readonly AT: number; readonly B: number; "
      "readonly BACK: number; readonly BACKSLASH: number; readonly C: number; "
      "readonly CALL: number; readonly CAMERA: number; readonly CAPS_LOCK: number; "
      "readonly CLEAR: number; readonly COMMA: number; readonly D: number; readonly "
      "DEL: number; readonly BACKSPACE: number; readonly FORWARD_DEL: number; "
      "readonly DPAD_CENTER: number; readonly DPAD_DOWN: number; readonly "
      "DPAD_LEFT: number; readonly DPAD_RIGHT: number; readonly DPAD_UP: number; "
      "readonly CENTER: number; readonly DOWN: number; readonly LEFT: number; "
      "readonly RIGHT: number; readonly UP: number; readonly E: number; readonly "
      "ENDCALL: number; readonly ENTER: number; readonly ENVELOPE: number; readonly "
      "EQUALS: number; readonly EXPLORER: number; readonly F: number; readonly "
      "FOCUS: number; readonly G: number; readonly GRAVE: number; readonly H: "
      "number; readonly HEADSETHOOK: number; readonly HOME: number; readonly I: "
      "number; readonly J: number; readonly K: number; readonly L: number; readonly "
      "LEFT_BRACKET: number; readonly M: number; readonly MEDIA_FAST_FORWARD: "
      "number; readonly MEDIA_NEXT: number; readonly MEDIA_PLAY_PAUSE: number; "
      "readonly MEDIA_PREVIOUS: number; readonly MEDIA_REWIND: number; readonly "
      "MEDIA_STOP: number; readonly MENU: number; readonly MINUS: number; readonly "
      "MUTE: number; readonly N: number; readonly NOTIFICATION: number; readonly "
      "NUM: number; readonly O: number; readonly P: number; readonly PAUSE: number; "
      "readonly PERIOD: number; readonly PLUS: number; readonly POUND: number; "
      "readonly POWER: number; readonly PRINT_SCREEN: number; readonly Q: number; "
      "readonly R: number; readonly RIGHT_BRACKET: number; readonly S: number; "
      "readonly SCROLL_LOCK: number; readonly SEARCH: number; readonly SEMICOLON: "
      "number; readonly SHIFT_LEFT: number; readonly SHIFT_RIGHT: number; readonly "
      "SLASH: number; readonly SOFT_LEFT: number; readonly SOFT_RIGHT: number; "
      "readonly SPACE: number; readonly STAR: number; readonly SYM: number; "
      "readonly T: number; readonly TAB: number; readonly U: number; readonly "
      "UNKNOWN: number; readonly V: number; readonly VOLUME_DOWN: number; readonly "
      "VOLUME_UP: number; readonly W: number; readonly X: number; readonly Y: "
      "number; readonly Z: number; readonly META_ALT_LEFT_ON: number; readonly "
      "META_ALT_ON: number; readonly META_ALT_RIGHT_ON: number; readonly "
      "META_SHIFT_LEFT_ON: number; readonly META_SHIFT_ON: number; readonly "
      "META_SHIFT_RIGHT_ON: number; readonly META_SYM_ON: number; readonly "
      "CONTROL_LEFT: number; readonly CONTROL_RIGHT: number; readonly ESCAPE: "
      "number; readonly END: number; readonly INSERT: number; readonly PAGE_UP: "
      "number; readonly PAGE_DOWN: number; readonly PICTSYMBOLS: number; readonly "
      "SWITCH_CHARSET: number; readonly BUTTON_CIRCLE: number; readonly BUTTON_A: "
      "number; readonly BUTTON_B: number; readonly BUTTON_C: number; readonly "
      "BUTTON_X: number; readonly BUTTON_Y: number; readonly BUTTON_Z: number; "
      "readonly BUTTON_L1: number; readonly BUTTON_R1: number; readonly BUTTON_L2: "
      "number; readonly BUTTON_R2: number; readonly BUTTON_THUMBL: number; readonly "
      "BUTTON_THUMBR: number; readonly BUTTON_START: number; readonly "
      "BUTTON_SELECT: number; readonly BUTTON_MODE: number; readonly NUMPAD_0: "
      "number; readonly NUMPAD_1: number; readonly NUMPAD_2: number; readonly "
      "NUMPAD_3: number; readonly NUMPAD_4: number; readonly NUMPAD_5: number; "
      "readonly NUMPAD_6: number; readonly NUMPAD_7: number; readonly NUMPAD_8: "
      "number; readonly NUMPAD_9: number; readonly NUMPAD_DIVIDE: number; readonly "
      "NUMPAD_MULTIPLY: number; readonly NUMPAD_SUBTRACT: number; readonly "
      "NUMPAD_ADD: number; readonly NUMPAD_DOT: number; readonly NUMPAD_COMMA: "
      "number; readonly NUMPAD_ENTER: number; readonly NUMPAD_EQUALS: number; "
      "readonly NUMPAD_LEFT_PAREN: number; readonly NUMPAD_RIGHT_PAREN: number; "
      "readonly NUM_LOCK: number; readonly WORLD_1: number; readonly WORLD_2: "
      "number; readonly COLON: number; readonly F1: number; readonly F2: number; "
      "readonly F3: number; readonly F4: number; readonly F5: number; readonly F6: "
      "number; readonly F7: number; readonly F8: number; readonly F9: number; "
      "readonly F10: number; readonly F11: number; readonly F12: number; readonly "
      "F13: number; readonly F14: number; readonly F15: number; readonly F16: "
      "number; readonly F17: number; readonly F18: number; readonly F19: number; "
      "readonly F20: number; readonly F21: number; readonly F22: number; readonly "
      "F23: number; readonly F24: number; readonly MAX_KEYCODE: number; "
      "toString(keycode: number): string | null; valueOf(keyname: string | null): "
      "number; }\n"
      "export interface HttpMethods { readonly HEAD: string; readonly GET: string; "
      "readonly POST: string; readonly PUT: string; readonly PATCH: string; "
      "readonly DELETE: string; }\n"
      "export interface Version { readonly VERSION: string; readonly MAJOR: number; "
      "readonly MINOR: number; readonly REVISION: number; isHigher(major: number, "
      "minor: number, revision: number): boolean; isHigherEqual(major: number, "
      "minor: number, revision: number): boolean; isLower(major: number, minor: "
      "number, revision: number): boolean; isLowerEqual(major: number, minor: "
      "number, revision: number): boolean; }\n"
      "export interface Usage { readonly Position: number; readonly ColorUnpacked: "
      "number; readonly ColorPacked: number; readonly Normal: number; readonly "
      "TextureCoordinates: number; readonly Generic: number; readonly BoneWeight: "
      "number; readonly Tangent: number; readonly BiNormal: number; }\n"
      "export interface BatchConstants { readonly X1: number; readonly Y1: number; "
      "readonly "
      "C1: number; readonly U1: number; readonly V1: number; readonly X2: number; "
      "readonly Y2: number; readonly C2: number; readonly U2: number; readonly V2: "
      "number; readonly X3: number; readonly Y3: number; readonly C3: number; "
      "readonly U3: number; readonly V3: number; readonly X4: number; readonly Y4: "
      "number; readonly C4: number; readonly U4: number; readonly V4: number; }\n"
#include "batch_types.h"
      "export interface VertexBatch {draw(texture:RegionTexture|null, "
      "vertices:number[],offset:number,count:number):void;} "
      "export interface PatchBatch extends VertexBatch {getColor():Color;} "
      "export interface NinePatch "
      "{getColor():Color;setColor(tint:SpriteColor):void;getTexture():"
      "Texture|null;"
      "getLeftWidth():number;setLeftWidth(value:number):void;"
      "getRightWidth():number;setRightWidth(value:number):void;"
      "getTopHeight():number;setTopHeight(value:number):void;"
      "getBottomHeight():number;setBottomHeight(value:number):void;"
      "getMiddleWidth():number;setMiddleWidth(value:number):void;"
      "getMiddleHeight():number;setMiddleHeight(value:number):void;"
      "getPadLeft():number;setPadLeft(value:number):void;"
      "getPadRight():number;setPadRight(value:number):void;"
      "getPadTop():number;setPadTop(value:number):void;"
      "getPadBottom():number;setPadBottom(value:number):void;"
      "getTotalWidth():number;getTotalHeight():number;setPadding(left:number,right:"
      "number,top:number,bottom:number):void;scale(x:number,y:number):void;"
      "draw(batch:PatchBatch,x:number,y:number,w:number,h:number):void;"
      "draw(batch:PatchBatch,x:number,y:number,originX:number,originY:number,w:number,"
      "h:number,sx:number,sy:number,rotation:number):void;} "
      "export interface NinePatchConstructor "
      "{new(source:RegionTexture|TextureRegion|NinePatch):NinePatch;new(source:"
      "RegionTexture|TextureRegion|NinePatch,tint:SpriteColor):NinePatch;"
      "new(source:RegionTexture|TextureRegion,left:number,right:number,top:number,"
      "bottom:number):NinePatch;"
      "new(patches:(TextureRegion|null)[]):NinePatch;new(...patches:(TextureRegion|"
      "null)[]):NinePatch; readonly TOP_LEFT: number; readonly TOP_CENTER: "
      "number; readonly TOP_RIGHT: number; readonly MIDDLE_LEFT: number; readonly "
      "MIDDLE_CENTER: number; readonly MIDDLE_RIGHT: number; readonly BOTTOM_LEFT: "
      "number; readonly BOTTOM_CENTER: number; readonly BOTTOM_RIGHT: number; }\n"
      "export interface DecalRotation "
      "{x:number;y:number;z:number;w:number;idt():DecalRotation; }\n"
      "export interface Decal { value:number; transformationOffset:Vector2|null; "
      "getX():number;getY():number;getZ():number;getWidth():number;getHeight():number;"
      "getScaleX():number;getScaleY():number;"
      "setX(x:number):void;setY(y:number):void;setZ(z:number):void;setWidth(w:number):"
      "void;setHeight(h:number):void;"
      "setDimensions(w:number,h:number):void; "
      "setScaleX(x:number):void;setScaleY(y:number):void;setScale(x:number,y?:number):"
      "void;"
      "getPosition():Vector3; setPosition(position:Vector3):void; "
      "setPosition(x:number,y:number,z:number):void;"
      "translate(offset:Vector3):void;translate(x:number,y:number,z:number):void;"
      "translateX(x:number):void;translateY(y:number):void;translateZ(z:number):void;"
      "getRotation():Quaternion;setRotation(q:DecalRotation):void;setRotation(yaw:"
      "number,pitch:number,roll:number):void;setRotation(dir:Vector3,up:Vector3):void;"
      "lookAt(position:Vector3,up:Vector3):void;setRotationX(angle:number):void;"
      "setRotationY(angle:number):void;setRotationZ(angle:number):void;"
      "rotateX(angle:number):void; "
      "rotateY(angle:number):void;rotateZ(angle:number):void;"
      "getColor():Color;setColor(tint:SpriteColor):void;setColor(r:number,g:"
      "number,b:number,a:number):void;setPackedColor(color:number):void;"
      "getVertices():number[];getTextureRegion():TextureRegion|null;setTextureRegion("
      "region:TextureRegion):void;getMaterial():DecalMaterial;"
      "setMaterial(material:DecalMaterial):void;setBlending(src:number,dst:number):"
      "void;}\n"
      "export interface DecalMaterial { "
      "set():void;isOpaque():boolean;getSrcBlendFactor():number;getDstBlendFactor():"
      "number;equals(other:unknown):boolean;hashCode():number;}\n"
      "export interface DecalConstructor { "
      "new(material?:DecalMaterial):Decal;newDecal(region:TextureRegion,transparent?:"
      "boolean):Decal;"
      "newDecal(width:number,height:number,region:TextureRegion,transparent?:boolean):"
      "Decal;"
      "newDecal(width:number,height:number,region:TextureRegion,src:number,dst:number,"
      "material?:DecalMaterial):Decal;"
      "readonly SIZE: number; readonly X1: number; "
      "readonly Y1: number; readonly Z1: number; readonly C1: number; readonly U1: "
      "number; readonly V1: number; readonly X2: number; readonly Y2: number; "
      "readonly Z2: number; readonly C2: number; readonly U2: number; readonly V2: "
      "number; readonly X3: number; readonly Y3: number; readonly Z3: number; "
      "readonly C3: number; readonly U3: number; readonly V3: number; readonly X4: "
      "number; readonly Y4: number; readonly Z4: number; readonly C4: number; "
      "readonly U4: number; readonly V4: number; }\n"
      "export interface DecalMaterialConstructor {new():DecalMaterial; readonly "
      "NO_BLEND: number; }\n"
      "export interface ParticleChannelDescriptor {id:number;count:number;}\n"
      "export interface ParticleChannels {newId():number;}\n"
      "export interface ParticleChannelInitializer "
      "{init(channel:{data:number[];strideSize:number}):void;}\n"
      "export interface ParticleChannelInitializerClass "
      "{new():ParticleChannelInitializer;get():ParticleChannelInitializer;}\n"
      "export interface ParticleChannelsConstructor {new():ParticleChannels; "
      "readonly TextureRegionInitializer: ParticleChannelInitializerClass; "
      "readonly ColorInitializer: ParticleChannelInitializerClass; "
      "readonly ScaleInitializer: ParticleChannelInitializerClass; "
      "readonly Rotation2dInitializer: ParticleChannelInitializerClass; "
      "readonly Rotation3dInitializer: ParticleChannelInitializerClass; "
      "newGlobalId():number; "
      "readonly Life: ParticleChannelDescriptor; "
      "readonly Position: ParticleChannelDescriptor; "
      "readonly PreviousPosition: ParticleChannelDescriptor; "
      "readonly Color: ParticleChannelDescriptor; "
      "readonly TextureRegion: ParticleChannelDescriptor; "
      "readonly Rotation2D: ParticleChannelDescriptor; "
      "readonly Rotation3D: ParticleChannelDescriptor; "
      "readonly Scale: ParticleChannelDescriptor; "
      "readonly ModelInstance: ParticleChannelDescriptor; "
      "readonly ParticleController: ParticleChannelDescriptor; "
      "readonly Acceleration: ParticleChannelDescriptor; "
      "readonly AngularVelocity2D: ParticleChannelDescriptor; "
      "readonly AngularVelocity3D: ParticleChannelDescriptor; "
      "readonly Interpolation: ParticleChannelDescriptor; "
      "readonly Interpolation4: ParticleChannelDescriptor; "
      "readonly Interpolation6: ParticleChannelDescriptor; "
      "readonly CurrentLifeOffset: number; "
      "readonly TotalLifeOffset: number; readonly LifePercentOffset: number; "
      "readonly RedOffset: number; readonly GreenOffset: number; readonly "
      "BlueOffset: number; readonly AlphaOffset: number; readonly "
      "InterpolationStartOffset: number; readonly InterpolationDiffOffset: number; "
      "readonly VelocityStrengthStartOffset: number; readonly "
      "VelocityStrengthDiffOffset: number; readonly VelocityThetaStartOffset: "
      "number; readonly VelocityThetaDiffOffset: number; readonly "
      "VelocityPhiStartOffset: number; readonly VelocityPhiDiffOffset: number; "
      "readonly XOffset: number; readonly YOffset: number; readonly ZOffset: "
      "number; readonly WOffset: number; readonly UOffset: number; readonly "
      "VOffset: number; readonly U2Offset: number; readonly V2Offset: number; "
      "readonly HalfWidthOffset: number; readonly HalfHeightOffset: number; "
      "readonly CosineOffset: number; readonly SineOffset: number; }\n"
      "export interface MeshBuilder { readonly MAX_VERTICES: number; readonly "
      "MAX_INDEX: number; }\n"
      "interface ShaderVector {x:number;y:number;} interface ShaderMatrix "
      "{val:number[];} "
      "export interface ShaderProgram { "
      "begin():void; bind():void; end():void; dispose():void; "
      "getVertexShaderSource():string;getFragmentShaderSource():string; "
      "getLog():string;isCompiled():boolean;getHandle():number; "
      "fetchUniformLocation(name:string,pedantic:boolean):number; "
      "hasUniform(name:string):boolean;getUniforms():string[]; "
      "getUniformLocation(name:string):number; "
      "getUniformSize(name:string):number; "
      "getUniformType(name:string):number; "
      "hasAttribute(name:string):boolean;getAttributes():string[]; "
      "getAttributeLocation(name:string):number; "
      "getAttributeSize(name:string):number; "
      "getAttributeType(name:string):number; "
      "enableVertexAttribute(key:string|number):void;disableVertexAttribute(key:string|"
      "number):void; "
      "setVertexAttribute(key:string|number,size:number,type:number,normalize:boolean,"
      "stride:number,offset:any):void; "
      "setAttributef(name:string,x:number,y:number,z:number,w:number):void; "
      "setUniformf(key:string|number,value:ShaderVector|SpriteColor):void; "
      "setUniformi(key:string|number,v0:number):void; "
      "setUniform1iv(key:string|number,values:number[],offset:number,length:number):"
      "void; "
      "setUniformi(key:string|number,v0:number,v1:number):void; "
      "setUniform2iv(key:string|number,values:number[],offset:number,length:number):"
      "void; "
      "setUniformi(key:string|number,v0:number,v1:number,v2:number):void; "
      "setUniform3iv(key:string|number,values:number[],offset:number,length:number):"
      "void; "
      "setUniformi(key:string|number,v0:number,v1:number,v2:number,v3:number):void; "
      "setUniform4iv(key:string|number,values:number[],offset:number,length:number):"
      "void; "
      "setUniformf(key:string|number,v0:number):void; "
      "setUniform1fv(key:string|number,values:number[],offset:number,length:number):"
      "void; "
      "setUniformf(key:string|number,v0:number,v1:number):void; "
      "setUniform2fv(key:string|number,values:number[],offset:number,length:number):"
      "void; "
      "setUniformf(key:string|number,v0:number,v1:number,v2:number):void; "
      "setUniform3fv(key:string|number,values:number[],offset:number,length:number):"
      "void; "
      "setUniformf(key:string|number,v0:number,v1:number,v2:number,v3:number):void; "
      "setUniform4fv(key:string|number,values:number[],offset:number,length:number):"
      "void; "
      "setUniformMatrix(key:string|number,matrix:ShaderMatrix,transpose?:boolean):void;"
      " "
      "setUniformMatrix4fv(key:string|number,values:number[],offset:number,length:"
      "number):void; "
      "setUniformMatrix3fv(name:string,buffer:any,count:number,transpose:boolean):void;"
      " setUniformMatrix4fv(name:string,buffer:any,count:number,transpose:boolean):"
      "void;"
      "} "
      "export interface ShaderProgramConstructor "
      "{new(vertex:string|null,fragment:string|null):ShaderProgram; "
      "new(vertex:{readString(charset?:string|null):string},fragment:{readString("
      "charset?:string|null):string}):ShaderProgram; "
      "pedantic:boolean;prependVertexCode:string|null;prependFragmentCode:string|null; "
      "getNumManagedShaderPrograms():number;getManagedStatus():string; "
      "clearAllShaderPrograms(app:unknown):void;invalidateAllShaderPrograms(app:"
      "unknown):void; "
      "readonly POSITION_ATTRIBUTE: string; "
      "readonly NORMAL_ATTRIBUTE: string; readonly COLOR_ATTRIBUTE: string; "
      "readonly TEXCOORD_ATTRIBUTE: string; readonly TANGENT_ATTRIBUTE: string; "
      "readonly BINORMAL_ATTRIBUTE: string; readonly BONEWEIGHT_ATTRIBUTE: string; "
      "}\n"
      "export interface RemoteSender { readonly KEY_DOWN: number; readonly KEY_UP: "
      "number; readonly KEY_TYPED: number; readonly TOUCH_DOWN: number; readonly "
      "TOUCH_UP: number; readonly TOUCH_DRAGGED: number; readonly ACCEL: number; "
      "readonly COMPASS: number; readonly SIZE: number; readonly GYRO: number; }\n"
      "interface MapTint { r: number; g: number; b: number; a: number; "
      "set(color:MapTint):MapTint; set(r: number, g: number, b: number, a: number): "
      "MapTint; cpy(): MapTint; }\n"
      "interface MapCursor<T> { hasNext(): boolean; next(): T; remove(): void; }\n"
      "export interface MapProperties { containsKey(key: string): boolean; get(key: "
      "string): any; get(key: string, type: unknown): any; get(key: string, "
      "defaultValue: any, type: unknown): any; "
      "put(key: string, value: any): void; putAll(other: MapProperties): void; "
      "remove(key: string): void; "
      "clear(): void; equals(other: unknown): boolean; hashCode(): number; toString(): "
      "string; "
      "getKeys(): MapCursor<string>; getValues(): MapCursor<any>; }\n"
      "export interface MapPropertiesConstructor { new (): MapProperties; }\n"
      "export interface MapObject { getName(): string | null; setName(name: string | "
      "null): void; "
      "isVisible(): boolean; setVisible(visible: boolean): void; getOpacity(): number; "
      "setOpacity(value: number): void; getColor(): Color | null; setColor(color: "
      "MapTint | null): void; "
      "getProperties(): MapProperties; }\n"
      "export interface MapObjectConstructor { new (): MapObject; }\n"
      "interface MapSelection<T> { size: number; items: T[]; get(index: number): T; "
      "clear(): void; add(value: T | null): void; iterator(): MapCursor<T | null>; }\n"
      "interface MapClass<T> { new (...args: any[]): T; }\n"
      "interface JavaMapClass { isInstance(value: unknown): boolean; getName(): "
      "string; }\n"
      "export interface MapObjects { get(key: number | string): MapObject | null; "
      "getIndex(key: MapObject | string): number; "
      "getByType<T extends MapObject>(type: MapClass<T> | JavaMapClass | null, fill?: "
      "GdxArray<T> | null): GdxArray<T>; "
      "add(item: MapObject | null): void; remove(item: MapObject | number | null): "
      "void; getCount(): "
      "number; iterator(): MapCursor<MapObject | null>; }\n"
      "export interface MapObjectsConstructor { new (): MapObjects; }\n"
      "export interface MapLayers { get(key: number | string): MapLayer | null; "
      "getIndex(key: MapLayer | string): number; "
      "getByType<T extends MapLayer>(type: MapClass<T> | JavaMapClass | null, fill?: "
      "GdxArray<T> | null): GdxArray<T>; "
      "add(item: MapLayer | null): void; remove(item: MapLayer | number | null): void; "
      "getCount(): "
      "number; size(): number; iterator(): MapCursor<MapLayer | null>; }\n"
      "export interface MapLayersConstructor { new (): MapLayers; }\n"
      "interface MapPoint { x: number; y: number; }\n"
      "interface MapBounds extends MapPoint { width: number; height: number; }\n"
      "interface MapCircle extends MapPoint { radius: number; }\n"
      "interface MapPolygon { getVertices(): number[]; area(): number; }\n"
      "interface MapPolyline { getVertices(): number[]; getLength(): number; }\n"
      "export interface RectangleMapObject extends MapObject { getRectangle(): "
      "Rectangle; }\n"
      "export interface RectangleMapObjectConstructor { new (): RectangleMapObject; "
      "new (x: number, y: number, width: number, height: number): RectangleMapObject; "
      "}\n"
      "export declare const RectangleMapObject: RectangleMapObjectConstructor;\n"
      "export interface CircleMapObject extends MapObject { getCircle(): Circle; }\n"
      "export interface CircleMapObjectConstructor { new (): CircleMapObject; new (x: "
      "number, y: number, radius: number): CircleMapObject; }\n"
      "export declare const CircleMapObject: CircleMapObjectConstructor;\n"
      "export interface EllipseMapObject extends MapObject { getEllipse(): Ellipse; "
      "}\n"
      "export interface EllipseMapObjectConstructor { new (): EllipseMapObject; new "
      "(x: number, y: number, width: number, height: number): EllipseMapObject; }\n"
      "export declare const EllipseMapObject: EllipseMapObjectConstructor;\n"
      "export interface PointMapObject extends MapObject { getPoint(): Vector2; }\n"
      "export interface PointMapObjectConstructor { new (): PointMapObject; new (x: "
      "number, y: number): PointMapObject; }\n"
      "export declare const PointMapObject: PointMapObjectConstructor;\n"
      "export interface PolygonMapObject extends MapObject { getPolygon(): Polygon "
      "| null; setPolygon(path: MapPolygon | null): void; }\n"
      "export interface PolygonMapObjectConstructor { new (): PolygonMapObject; new "
      "(vertices: number[]): PolygonMapObject; new (path: MapPolygon | null): "
      "PolygonMapObject; }\n"
      "export declare const PolygonMapObject: PolygonMapObjectConstructor;\n"
      "export interface PolylineMapObject extends MapObject { getPolyline(): "
      "Polyline | null; setPolyline(path: MapPolyline | null): void; }\n"
      "export interface PolylineMapObjectConstructor { new (): PolylineMapObject; new "
      "(vertices: number[]): PolylineMapObject; new (path: MapPolyline | null): "
      "PolylineMapObject; }\n"
      "export declare const PolylineMapObject: PolylineMapObjectConstructor;\n"
      "export interface TextMapObject extends MapObject { getRectangle(): Rectangle; "
      "getX(): number; getY(): number; getWidth(): number; getHeight(): number; "
      "getRotation(): number; setRotation(value: number): void; getPixelSize(): "
      "number; setPixelSize(value: number): void; getText(): string | null; "
      "setText(value: string | null): void; getHorizontalAlign(): string | null; "
      "setHorizontalAlign(value: string | null): void; getVerticalAlign(): string | "
      "null; setVerticalAlign(value: string | null): void; getFontFamily(): string | "
      "null; setFontFamily(value: string | null): void; isBold(): boolean; "
      "setBold(value: boolean): void; isItalic(): boolean; setItalic(value: boolean): "
      "void; isUnderline(): boolean; setUnderline(value: boolean): void; "
      "isStrikeout(): boolean; setStrikeout(value: boolean): void; isKerning(): "
      "boolean; setKerning(value: boolean): void; isWrap(): boolean; setWrap(value: "
      "boolean): void; }\n"
      "export interface TextMapObjectConstructor { new (): TextMapObject; new (x: "
      "number, y: number, width: number, height: number, text: string | null): "
      "TextMapObject; }\n"
      "export declare const TextMapObject: TextMapObjectConstructor;\n"
      "export interface TextureMapObject extends MapObject { getX(): number; "
      "setX(value: number): void; getY(): number; setY(value: number): void; "
      "getOriginX(): number; setOriginX(value: number): void; getOriginY(): number; "
      "setOriginY(value: number): void; getScaleX(): number; setScaleX(value: number): "
      "void; getScaleY(): number; setScaleY(value: number): void; getRotation(): "
      "number; setRotation(value: number): void; getTextureRegion(): TextureRegion | "
      "null; setTextureRegion(value: TextureRegion | null): void; }\n"
      "export interface TextureMapObjectConstructor { new (): TextureMapObject; new "
      "(region: TextureRegion | null): TextureMapObject; }\n"
      "export declare const TextureMapObject: TextureMapObjectConstructor;\n"
      "export interface MapGroupLayer extends MapLayer { getLayers(): MapLayers; }\n"
      "export interface MapGroupLayerConstructor { new (): MapGroupLayer; }\n"
      "export interface MapLayer { getProperties(): MapProperties; getObjects(): "
      "MapObjects; getName(): string | null; setName(name: string | "
      "null): void; "
      "isVisible(): boolean; setVisible(visible: boolean): void; getOpacity(): number; "
      "setOpacity(opacity: number): void; getParent(): MapLayer | null; "
      "setParent(parent: MapLayer | null): void; "
      "getTintColor(): Color; setTintColor(tint: MapTint): void; "
      "getCombinedTintColor(): Color; "
      "getOffsetX(): number; setOffsetX(x: number): void; getOffsetY(): number; "
      "setOffsetY(y: number): void; "
      "getRenderOffsetX(): number; getRenderOffsetY(): number; "
      "invalidateRenderOffset(): void; "
      "getParallaxX(): number; setParallaxX(x: number): void; getParallaxY(): number; "
      "setParallaxY(y: number): void; }\n"
      "export interface MapLayerConstructor { new (): MapLayer; }\n"
      "export interface TiledMapTileLayer extends MapLayer { getWidth(): number; "
      "getHeight(): number; "
      "getTileWidth(): number; getTileHeight(): number; getCell(x: number, y: number): "
      "Cell | null; "
      "setCell(x: number, y: number, cell: Cell | null): void; }\n"
      "export interface TiledMapTileLayerConstructor { new (width: number, height: "
      "number, tileWidth: number, tileHeight: number): TiledMapTileLayer; }\n"
      "interface RegionTexture { getWidth(): number; getHeight(): number; dispose(): "
      "void; }\n"
      "interface AtlasList<T> "
      "{size:number;items:T[];add(item:T):void;get(index:number):T;first():T;peek():T;"
      "clear():void;}\n"
      "interface AtlasTextures "
      "{size:number;contains(texture:RegionTexture):boolean;add(texture:RegionTexture):"
      "boolean;remove(texture:RegionTexture):boolean;first():RegionTexture;}\n"
      "interface AtlasValue {name():string;ordinal():number;}\n"
      "interface AtlasPageData "
      "{texture:unknown;textureFile:unknown;name:string|null;width:number;height:"
      "number;"
      "useMipMaps:boolean;pma:boolean;format:AtlasValue|null;minFilter:AtlasValue|null;"
      "magFilter:AtlasValue|null;uWrap:AtlasValue|null;vWrap:AtlasValue|null;}\n"
      "interface AtlasEntryData "
      "{page:AtlasPageData|null;name:string|null;left:number;top:number;width:number;"
      "height:number;offsetX:number;offsetY:number;originalWidth:number;"
      "originalHeight:number;degrees:number;rotate:boolean;index:number;flip:boolean;"
      "names:string[]|null;values:number[][]|null;}\n"
      "export interface TextureAtlasData "
      "{getPages():GdxArray<Page>;getRegions():GdxArray<AtlasEntryData>;"
      "load(packFile:AtlasFile,imagesDir:AtlasFile,flip:boolean):void;}\n"
      "export declare const TextureAtlasData:{new():TextureAtlasData;"
      "new(packFile:AtlasFile,imagesDir:AtlasFile,flip:boolean):TextureAtlasData;"
      "};\n"
      "export interface AtlasRegion extends TextureRegion {\n"
      " index:number;name:string|null;offsetX:number;offsetY:number;packedWidth:number;"
      "packedHeight:number;\n"
      " originalWidth:number;originalHeight:number;rotate:boolean;degrees:number;names:"
      "string[]|null;values:number[][]|null;\n"
      " getRotatedPackedWidth():number;getRotatedPackedHeight():number;findValue(key:"
      "string):number[]|null;toString():string;\n"
      "}\n"
      "export declare const "
      "AtlasRegion:{new(region:TextureRegion):AtlasRegion;new(texture:RegionTexture,x:"
      "number,y:number,w:number,h:number):AtlasRegion;};\n"
      "export interface AtlasSprite extends Sprite "
      "{getAtlasRegion():AtlasRegion;getWidthRatio():number;getHeightRatio():number;"
      "toString():string;}\n"
      "export declare const "
      "AtlasSprite:{new(source:AtlasRegion|AtlasSprite):AtlasSprite;};\n"
      "export interface TextureAtlas {\n"
      " addRegion(name:string,texture:RegionTexture,x:number,y:number,width:number,"
      "height:number):AtlasRegion;\n"
      " addRegion(name:string,region:TextureRegion):AtlasRegion;getRegions():GdxArray<"
      "AtlasRegion>;getTextures():ObjectSet<Texture>;\n"
      " findRegion(name:string,index?:number):AtlasRegion|null;findRegions(name:string)"
      ":GdxArray<AtlasRegion>;\n"
      " createSprite(name:string,index?:number):Sprite|null;createSprites(name?:string)"
      ":GdxArray<Sprite>;\n"
      " createPatch(name:string):NinePatch|null;load(data:TextureAtlasData):void;"
      "dispose():void;\n"
      "}\n"
      "export declare const TextureAtlas:{new(data?:TextureAtlasData):TextureAtlas;"
      "new(internalPackFile:string):TextureAtlas;"
      "new(packFile:AtlasFile,flip?:boolean):TextureAtlas;"
      "new(packFile:AtlasFile,imagesDir:AtlasFile,flip?:boolean):TextureAtlas;};\n"
      "export interface TextureRegion { "
      "getRegionX():number;getRegionY():number;setRegionX(x:number):void;setRegionY(y:"
      "number):void;"
      "setRegionWidth(width:number):void;setRegionHeight(height:number):void;setRegion("
      "source:RegionTexture|TextureRegion):void;"
      "setRegion(x:number,y:number,width:number,height:number):void;setRegionFloat(u:"
      "number,v:number,u2:number,v2:number):void;setRegion(source:"
      "TextureRegion,x:number,y:number,width:number,height:number):void;"
      "scroll(x:number,y:number):void;split(tileWidth:number,tileHeight:number):"
      "TextureRegion[][];getTexture(): Texture; "
      "setTexture(texture: RegionTexture | null): void; "
      "getU(): number; getV(): number; getU2(): number; getV2(): number; setU(u: "
      "number): void; setV(v: number): void; "
      "setU2(u2: number): void; setV2(v2: number): void; getRegionWidth(): number; "
      "getRegionHeight(): number; "
      "flip(x: boolean, y: boolean): void; isFlipX(): boolean; isFlipY(): boolean; }\n"
      "export interface TextureRegionConstructor { new (): "
      "TextureRegion;new(source:RegionTexture|TextureRegion):TextureRegion;new(texture:"
      "RegionTexture,w:number,h:number):TextureRegion;new(source:RegionTexture|"
      "TextureRegion,x:number,y:number,w:number,h:number):TextureRegion;split(texture:"
      "RegionTexture,tileWidth:number,tileHeight:number):TextureRegion[][];"
      "ofCoordinates(texture:RegionTexture,u:number,v:number,u2:number,v2:number):"
      "TextureRegion; }\n"
      "export interface TiledMapTile { getProperties(): MapProperties; "
      "getObjects(): MapObjects; getId(): number; setId(id: number): void; "
      "getOffsetX(): number; getOffsetY(): number; setOffsetX(x: number): void; "
      "setOffsetY(y: number): void; "
      "getBlendMode(): BlendMode | null; setBlendMode(mode: BlendMode | null): void; "
      "getTextureRegion(): TextureRegion | null; setTextureRegion(region: "
      "TextureRegion | null): void; }\n"
      "export declare const TiledMapTile:object; "
      "export interface StaticTiledMapTile extends TiledMapTile {} "
      "export interface TiledMapImageLayer extends MapLayer { "
      "getX():number;setX(x:number):void;getY():number;setY(y:number):void;"
      "isRepeatX():boolean;setRepeatX(value:boolean):void;"
      "isRepeatY():boolean;setRepeatY(value:boolean):void;"
      "getTextureRegion():TextureRegion|null;setTextureRegion(region:TextureRegion|"
      "null):void;"
      "supportsTransparency():boolean;} "
      "export declare const "
      "TiledMapImageLayer:{new(region:TextureRegion|null,x:number,y:number,"
      "repeatX:boolean,repeatY:boolean):TiledMapImageLayer;}; "
      "export interface TiledMapTileMapObject extends TextureMapObject { "
      "getTile():TiledMapTile|null;setTile(tile:TiledMapTile|null):void;"
      "isFlipHorizontally():boolean;setFlipHorizontally(value:boolean):void;"
      "isFlipVertically():boolean;setFlipVertically(value:boolean):void;} "
      "export declare const TiledMapTileMapObject:{new(tile:TiledMapTile,"
      "flipHorizontally:boolean,flipVertically:boolean):TiledMapTileMapObject;}; "
      "export interface StaticTiledMapTileConstructor { new (source: TextureRegion | "
      "StaticTiledMapTile | null): StaticTiledMapTile; }\n"
      "export interface GdxMap { getLayers(): MapLayers; getProperties(): "
      "MapProperties; "
      "dispose(): void; }\n"
      "export interface MapConstructor { new (): GdxMap; }\n"
      "export interface TiledMap extends GdxMap { getTileSets(): TiledMapTileSets; "
      "setOwnedResources(resources: { iterator(): MapCursor<{ dispose(): void } | "
      "null> } | null): void; }\n"
      "export interface TiledMapConstructor { new (): TiledMap; }\n"
      "export type Map = GdxMap;\n"
      "export declare const Map: MapConstructor;\n"
      "export declare const TiledMap: TiledMapConstructor;\n"
      "export interface TiledMapTileSet { getName(): string | null; setName(name: "
      "string | null): void; "
      "getProperties(): MapProperties; size(): number; getTile(id: number): "
      "StaticTiledMapTile | null; "
      "putTile(id: number, tile: StaticTiledMapTile | null): void; removeTile(id: "
      "number): void; "
      "iterator(): MapCursor<StaticTiledMapTile | null>; }\n"
      "export interface TiledMapTileSetConstructor { new (): TiledMapTileSet; }\n"
      "export interface TiledMapTileSets { getTileSet(key: number | string): "
      "TiledMapTileSet | null; "
      "addTileSet(set: TiledMapTileSet): void; removeTileSet(key: number | "
      "TiledMapTileSet): void; "
      "getTile(id: number): StaticTiledMapTile | null; iterator(): "
      "MapCursor<TiledMapTileSet>; }\n"
      "export interface TiledMapTileSetsConstructor { new (): TiledMapTileSets; }\n"
      "export declare const TiledMapTileSet: TiledMapTileSetConstructor;\n"
      "export declare const TiledMapTileSets: TiledMapTileSetsConstructor;\n"
      "export interface Cell { getTile(): StaticTiledMapTile | null; setTile(tile: "
      "StaticTiledMapTile | null): Cell; "
      "getFlipHorizontally(): boolean; setFlipHorizontally(value: boolean): Cell; "
      "getFlipVertically(): boolean; setFlipVertically(value: boolean): Cell; "
      "getRotation(): number; setRotation(rotation: number): Cell; }\n"
      "export interface CellConstructor { new (): Cell; readonly ROTATE_0: number; "
      "readonly ROTATE_90: "
      "number; readonly ROTATE_180: number; readonly ROTATE_270: number; }\n"
      "export interface HttpRequestHeader { readonly Accept: string; readonly "
      "AcceptCharset: string; readonly AcceptEncoding: string; readonly "
      "AcceptLanguage: string; readonly AcceptDatetime: string; readonly "
      "Authorization: string; readonly CacheControl: string; readonly Connection: "
      "string; readonly Cookie: string; readonly ContentLength: string; readonly "
      "ContentMD5: string; readonly ContentType: string; readonly Date: string; "
      "readonly Expect: string; readonly From: string; readonly Host: string; "
      "readonly IfMatch: string; readonly IfModifiedSince: string; readonly "
      "IfNoneMatch: string; readonly IfRange: string; readonly IfUnmodifiedSince: "
      "string; readonly MaxForwards: string; readonly Origin: string; readonly "
      "Pragma: string; readonly ProxyAuthorization: string; readonly Range: string; "
      "readonly Referer: string; readonly TE: string; readonly UserAgent: string; "
      "readonly Upgrade: string; readonly Via: string; readonly Warning: string; }\n"
      "export interface HttpResponseHeader { readonly AccessControlAllowOrigin: "
      "string; readonly AcceptRanges: string; readonly Age: string; readonly Allow: "
      "string; readonly CacheControl: string; readonly Connection: string; readonly "
      "ContentEncoding: string; readonly ContentLanguage: string; readonly "
      "ContentLength: string; readonly ContentLocation: string; readonly "
      "ContentMD5: string; readonly ContentDisposition: string; readonly "
      "ContentRange: string; readonly ContentType: string; readonly Date: string; "
      "readonly ETag: string; readonly Expires: string; readonly LastModified: "
      "string; readonly Link: string; readonly Location: string; readonly P3P: "
      "string; readonly Pragma: string; readonly ProxyAuthenticate: string; "
      "readonly Refresh: string; readonly RetryAfter: string; readonly Server: "
      "string; readonly SetCookie: string; readonly Status: string; readonly "
      "StrictTransportSecurity: string; readonly Trailer: string; readonly "
      "TransferEncoding: string; readonly Upgrade: string; readonly Vary: string; "
      "readonly Via: string; readonly Warning: string; readonly WWWAuthenticate: "
      "string; }\n"
      "export interface HttpStatus { getStatusCode(): number; }\n"
      "export interface HttpStatusConstructor { new (code: number): HttpStatus; "
      "readonly SC_CONTINUE: number; readonly "
      "SC_SWITCHING_PROTOCOLS: number; readonly SC_PROCESSING: number; readonly "
      "SC_OK: number; readonly SC_CREATED: number; readonly SC_ACCEPTED: number; "
      "readonly SC_NON_AUTHORITATIVE_INFORMATION: number; readonly SC_NO_CONTENT: "
      "number; readonly SC_RESET_CONTENT: number; readonly SC_PARTIAL_CONTENT: "
      "number; readonly SC_MULTI_STATUS: number; readonly SC_MULTIPLE_CHOICES: "
      "number; readonly SC_MOVED_PERMANENTLY: number; readonly "
      "SC_MOVED_TEMPORARILY: number; readonly SC_SEE_OTHER: number; readonly "
      "SC_NOT_MODIFIED: number; readonly SC_USE_PROXY: number; readonly "
      "SC_TEMPORARY_REDIRECT: number; readonly SC_BAD_REQUEST: number; readonly "
      "SC_UNAUTHORIZED: number; readonly SC_PAYMENT_REQUIRED: number; readonly "
      "SC_FORBIDDEN: number; readonly SC_NOT_FOUND: number; readonly "
      "SC_METHOD_NOT_ALLOWED: number; readonly SC_NOT_ACCEPTABLE: number; readonly "
      "SC_PROXY_AUTHENTICATION_REQUIRED: number; readonly SC_REQUEST_TIMEOUT: "
      "number; readonly SC_CONFLICT: number; readonly SC_GONE: number; readonly "
      "SC_LENGTH_REQUIRED: number; readonly SC_PRECONDITION_FAILED: number; "
      "readonly SC_REQUEST_TOO_LONG: number; readonly SC_REQUEST_URI_TOO_LONG: "
      "number; readonly SC_UNSUPPORTED_MEDIA_TYPE: number; readonly "
      "SC_REQUESTED_RANGE_NOT_SATISFIABLE: number; readonly SC_EXPECTATION_FAILED: "
      "number; readonly SC_INSUFFICIENT_SPACE_ON_RESOURCE: number; readonly "
      "SC_METHOD_FAILURE: number; readonly SC_UNPROCESSABLE_ENTITY: number; "
      "readonly SC_LOCKED: number; readonly SC_FAILED_DEPENDENCY: number; readonly "
      "SC_INTERNAL_SERVER_ERROR: number; readonly SC_NOT_IMPLEMENTED: number; "
      "readonly SC_BAD_GATEWAY: number; readonly SC_SERVICE_UNAVAILABLE: number; "
      "readonly SC_GATEWAY_TIMEOUT: number; readonly SC_HTTP_VERSION_NOT_SUPPORTED: "
      "number; readonly SC_INSUFFICIENT_STORAGE: number; }\n"
      "export interface RepeatAction { readonly FOREVER: number; }\n"
      "export interface Align { new (): object; readonly center: number; readonly top: "
      "number; "
      "readonly bottom: number; readonly left: number; readonly right: number; "
      "readonly topLeft: number; readonly topRight: number; readonly bottomLeft: "
      "number; readonly bottomRight: number; isLeft(align: number): boolean; "
      "isRight(align: number): boolean; isTop(align: number): boolean; "
      "isBottom(align: number): boolean; isCenterVertical(align: number): boolean; "
      "isCenterHorizontal(align: number): boolean; toString(align: number): string; "
      "}\n"
      "export interface Logger { error(message:string,"
      "exception?:unknown):void; info(message:string,"
      "exception?:unknown):void; debug(message:string,"
      "exception?:unknown):void; setLevel(level:number):void; "
      "getLevel():number; }\n"
      "export declare const Logger:{new(tag:string,level?:number):Logger;"
      "readonly NONE:number;readonly ERROR:number;readonly INFO:number;"
      "readonly DEBUG:number;};\n"
      "export interface QuadTreeFloatConstructor { "
      "new():QuadTreeFloat;new(maxValues:number,maxDepth:number):QuadTreeFloat; "
      "readonly VALUE: number; readonly X: number; "
      "readonly Y: number; readonly DISTSQR: number; }\n"
      "export interface ByteTarget { write(data: number[], offset: number, length: "
      "number): void; }\n"
      "export interface OptimizedByteArrayOutputStream { write(data: number | "
      "number[], "
      "offset?: number, length?: number): void; toByteArray(): number[]; getBuffer(): "
      "number[]; size(): number; reset(): void; toString(charset?: string): string; "
      "flush(): void; close(): void; }\n"
      "export interface StreamUtils {}\n"
      "export interface LittleEndianInputStream { readFully(data: number[], offset?: "
      "number, length?: number): void; skipBytes(count: number): number; "
      "readBoolean(): boolean; readByte(): number; readUnsignedByte(): number; "
      "readShort(): number; readUnsignedShort(): number; readChar(): number; "
      "readInt(): number; readLong(): number; readFloat(): number; readDouble(): "
      "number; readLine(): string | null; readUTF(): string; read(data?: number[], "
      "offset?: number, length?: number): number; skip(count: number): number; "
      "available(): number; markSupported(): boolean; mark(limit: number): void; "
      "reset(): void; close(): void; }\n"
      "export declare const LittleEndianInputStream: { new(input: unknown): "
      "LittleEndianInputStream };\n"
      "export interface DataInput extends LittleEndianInputStream { readInt(positive?: "
      "boolean): number; /** Null when null was written. */ readString(): string; }\n"
      "export declare const DataInput: { new(input: unknown): DataInput };\n"
      "export interface DataOutput { write(data: number | number[], offset?: number, "
      "length?: number): void; writeByte(value: number): void; writeBoolean(value: "
      "boolean): void; writeShort(value: number): void; writeChar(value: number | "
      "string): void; writeInt(value: number, positive?: boolean): number; "
      "writeLong(value: number): void; writeFloat(value: number): void; "
      "writeDouble(value: number): void; writeChars(text: string): void; "
      "writeBytes(text: string): void; writeUTF(text: string): void; "
      "writeString(text: string | null): void; size(): number; flush(): void; close(): "
      "void; }\n"
      "export declare const DataOutput: { new(output: unknown): DataOutput };\n"
      "export interface DataBuffer extends DataOutput { getBuffer(): number[]; "
      "toArray(): number[]; }\n"
      "export declare const DataBuffer: { new(size?: number): DataBuffer };\n"
      "export interface CRC { Init(): void; Update(data: number[], offset?: number, "
      "size?: number): void; UpdateByte(value: number): void; GetDigest(): number; }\n"
      "export declare const CRC: { new(): CRC; readonly Table: number[] };\n"
      "export interface GdxRuntimeException { readonly name: string; readonly message: "
      "string; getMessage(): string | null; getCause(): any; toString(): string; }\n"
      "export declare const GdxRuntimeException: { new(message: unknown, cause?: "
      "unknown): GdxRuntimeException };\n"
      "export interface ReflectionException extends GdxRuntimeException {}\n"
      "export declare const ReflectionException: { new(message?: unknown, cause?: "
      "unknown): ReflectionException };\n"
      "export interface SerializationException extends GdxRuntimeException { "
      "causedBy(type: unknown): boolean; addTrace(info: string | null): void; }\n"
      "export declare const SerializationException: { new(message?: unknown, cause?: "
      "unknown): SerializationException };\n"
      "export interface Base { readonly kNumRepDistances: number; readonly "
      "kNumStates: number; readonly kNumPosSlotBits: number; readonly "
      "kDicLogSizeMin: number; readonly kNumLenToPosStatesBits: number; readonly "
      "kNumLenToPosStates: number; readonly kMatchMinLen: number; readonly "
      "kNumAlignBits: number; readonly kAlignTableSize: number; readonly "
      "kAlignMask: number; readonly kStartPosModelIndex: number; readonly "
      "kEndPosModelIndex: number; readonly kNumPosModels: number; readonly "
      "kNumFullDistances: number; readonly kNumLitPosStatesBitsEncodingMax: number; "
      "readonly kNumLitContextBitsMax: number; readonly kNumPosStatesBitsMax: "
      "number; readonly kNumPosStatesMax: number; readonly "
      "kNumPosStatesBitsEncodingMax: number; readonly kNumPosStatesEncodingMax: "
      "number; readonly kNumLowLenBits: number; readonly kNumMidLenBits: number; "
      "readonly kNumHighLenBits: number; readonly kNumLowLenSymbols: number; "
      "readonly kNumMidLenSymbols: number; readonly kNumLenSymbols: number; "
      "readonly kMatchMaxLen: number; StateInit(): number; StateUpdateChar(index: "
      "number): number; "
      "StateUpdateMatch(index: number): number; StateUpdateRep(index: number): number; "
      "StateUpdateShortRep(index: number): number; StateIsCharState(index: number): "
      "boolean; "
      "GetLenToPosState(length: number): number; }\n"
      "export type ApplicationType = EnumValue;\n"
      "export interface ApplicationTypeEnum { readonly Android: EnumValue; readonly "
      "Desktop: EnumValue; readonly HeadlessDesktop: EnumValue; readonly Applet: "
      "EnumValue; readonly WebGL: EnumValue; readonly iOS: EnumValue; values(): "
      "EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type FileType = EnumValue;\n"
      "export interface FileTypeEnum { readonly Classpath: EnumValue; readonly "
      "Internal: EnumValue; readonly External: EnumValue; readonly Absolute: "
      "EnumValue; readonly Local: EnumValue; values(): EnumValue[]; valueOf(name: "
      "string | null): EnumValue; }\n"
      "export type GraphicsType = EnumValue;\n"
      "export interface GraphicsTypeEnum { readonly AndroidGL: EnumValue; readonly "
      "LWJGL: EnumValue; readonly WebGL: EnumValue; readonly iOSGL: EnumValue; "
      "readonly JGLFW: EnumValue; readonly Mock: EnumValue; readonly LWJGL3: "
      "EnumValue; values(): EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type OnscreenKeyboardType = EnumValue;\n"
      "export interface OnscreenKeyboardTypeEnum { readonly Default: EnumValue; "
      "readonly NumberPad: EnumValue; readonly PhonePad: EnumValue; readonly Email: "
      "EnumValue; readonly Password: EnumValue; readonly URI: EnumValue; values(): "
      "EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type Orientation = EnumValue;\n"
      "export interface OrientationEnum { readonly Landscape: EnumValue; readonly "
      "Portrait: EnumValue; values(): EnumValue[]; valueOf(name: string | null): "
      "EnumValue; }\n"
      "export type Peripheral = EnumValue;\n"
      "export interface PeripheralEnum { readonly HardwareKeyboard: EnumValue; "
      "readonly OnscreenKeyboard: EnumValue; readonly MultitouchScreen: EnumValue; "
      "readonly Accelerometer: EnumValue; readonly Compass: EnumValue; readonly "
      "Vibrator: EnumValue; readonly HapticFeedback: EnumValue; readonly Gyroscope: "
      "EnumValue; readonly RotationVector: EnumValue; readonly Pressure: EnumValue; "
      "values(): EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type VibrationType = EnumValue;\n"
      "export interface VibrationTypeEnum { readonly LIGHT: EnumValue; readonly "
      "MEDIUM: EnumValue; readonly HEAVY: EnumValue; values(): EnumValue[]; "
      "valueOf(name: string | null): EnumValue; }\n"
      "export type Protocol = EnumValue;\n"
      "export interface ProtocolEnum { readonly TCP: EnumValue; values(): "
      "EnumValue[]; valueOf(name: string | null): EnumValue; }\n" GDX_VECTOR3_TYPE
      "export interface CubemapSide extends EnumValue { readonly index: number; "
      "readonly glEnum: number; getGLEnum(): number; "
      "readonly direction: Vector3; readonly up: Vector3; "
      "getDirection(out: Vector3): Vector3; getUp(out: Vector3): Vector3; }\n"
      "export interface CubemapSideEnum { readonly PositiveX: CubemapSide; readonly "
      "NegativeX: CubemapSide; readonly PositiveY: CubemapSide; readonly NegativeY: "
      "CubemapSide; readonly PositiveZ: CubemapSide; readonly NegativeZ: CubemapSide; "
      "values(): CubemapSide[]; valueOf(name: string | null): CubemapSide; }\n"
      "export type SystemCursor = EnumValue;\n"
      "export interface SystemCursorEnum { readonly Arrow: EnumValue; readonly "
      "Ibeam: EnumValue; readonly Crosshair: EnumValue; readonly Hand: EnumValue; "
      "readonly HorizontalResize: EnumValue; readonly VerticalResize: EnumValue; "
      "readonly NWSEResize: EnumValue; readonly NESWResize: EnumValue; readonly "
      "AllResize: EnumValue; readonly NotAllowed: EnumValue; readonly None: "
      "EnumValue; values(): EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type VertexDataType = EnumValue;\n"
      "export interface VertexDataTypeEnum { readonly VertexArray: EnumValue; "
      "readonly VertexBufferObject: EnumValue; readonly VertexBufferObjectSubData: "
      "EnumValue; readonly VertexBufferObjectWithVAO: EnumValue; values(): "
      "EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type Blending = EnumValue;\n"
      "export interface BlendingEnum { readonly None: EnumValue; readonly "
      "SourceOver: EnumValue; values(): EnumValue[]; valueOf(name: string | null): "
      "EnumValue; }\n"
      "export type Filter = EnumValue;\n"
      "export interface FilterEnum { readonly NearestNeighbour: EnumValue; readonly "
      "BiLinear: EnumValue; values(): EnumValue[]; valueOf(name: string | null): "
      "EnumValue; }\n"
      "export type Format = EnumValue;\n"
      "export interface FormatEnum { toGdx2DPixmapFormat(format: Format | null): "
      "number; "
      "fromGdx2DPixmapFormat(code: number): Format; toGlFormat(format: Format | null): "
      "number; "
      "toGlType(format: Format | null): number; readonly Alpha: EnumValue; readonly "
      "Intensity: "
      "EnumValue; readonly LuminanceAlpha: EnumValue; readonly RGB565: EnumValue; "
      "readonly RGBA4444: EnumValue; readonly RGB888: EnumValue; readonly RGBA8888: "
      "EnumValue; values(): EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export interface TextureFilter extends EnumValue { getGLEnum(): number; "
      "isMipMap(): boolean; }\n"
      "export interface TextureFilterEnum { readonly Nearest: TextureFilter; readonly "
      "Linear: TextureFilter; readonly MipMap: TextureFilter; readonly "
      "MipMapNearestNearest: TextureFilter; readonly MipMapLinearNearest: "
      "TextureFilter; "
      "readonly MipMapNearestLinear: TextureFilter; readonly MipMapLinearLinear: "
      "TextureFilter; values(): TextureFilter[]; valueOf(name: string | null): "
      "TextureFilter; }\n"
      "export interface TextureWrap extends EnumValue { getGLEnum(): number; }\n"
      "export interface TextureWrapEnum { readonly MirroredRepeat: TextureWrap; "
      "readonly ClampToEdge: TextureWrap; readonly Repeat: TextureWrap; values(): "
      "TextureWrap[]; valueOf(name: string | null): TextureWrap; }\n"
      "export type TextureDataType = EnumValue;\n"
      "export interface TextureDataTypeEnum { readonly Pixmap: EnumValue; readonly "
      "Custom: EnumValue; values(): EnumValue[]; valueOf(name: string | null): "
      "EnumValue; }\n"
      "export type PlayMode = EnumValue;\n"
      "export interface PlayModeEnum { readonly NORMAL: EnumValue; readonly "
      "REVERSED: EnumValue; readonly LOOP: EnumValue; readonly LOOP_REVERSED: "
      "EnumValue; readonly LOOP_PINGPONG: EnumValue; readonly LOOP_RANDOM: "
      "EnumValue; values(): EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type WrapState = EnumValue;\n"
      "export interface WrapStateEnum { readonly notWrapped: EnumValue; readonly "
      "wrapped: EnumValue; readonly lastWrapped: EnumValue; values(): EnumValue[]; "
      "valueOf(name: string | null): EnumValue; }\n"
      "export type SpawnEllipseSide = EnumValue;\n"
      "export interface SpawnEllipseSideEnum { readonly both: EnumValue; readonly "
      "top: EnumValue; readonly bottom: EnumValue; values(): EnumValue[]; "
      "valueOf(name: string | null): EnumValue; }\n"
      "export type SpawnShape = EnumValue;\n"
      "export interface SpawnShapeEnum { readonly point: EnumValue; readonly line: "
      "EnumValue; readonly square: EnumValue; readonly ellipse: EnumValue; "
      "values(): EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type SpriteMode = EnumValue;\n"
      "export interface SpriteModeEnum { readonly single: EnumValue; readonly "
      "random: EnumValue; readonly animated: EnumValue; values(): EnumValue[]; "
      "valueOf(name: string | null): EnumValue; }\n"
      "export interface ImageFormat extends EnumValue { getExtension(): string; }\n"
      "export interface ImageFormatEnum { readonly CIM: ImageFormat; readonly PNG: "
      "ImageFormat; values(): ImageFormat[]; valueOf(name: string | null): "
      "ImageFormat; }\n"
      "export type MaterialType = EnumValue;\n"
      "export interface MaterialTypeEnum { readonly Lambert: EnumValue; readonly "
      "Phong: EnumValue; values(): EnumValue[]; valueOf(name: string | null): "
      "EnumValue; }\n"
      "export type AlignMode = EnumValue;\n"
      "export interface AlignModeEnum { readonly Screen: EnumValue; readonly "
      "ViewPoint: EnumValue; values(): EnumValue[]; valueOf(name: string | null): "
      "EnumValue; }\n"
      "export type ParticleType = EnumValue;\n"
      "export interface ParticleTypeEnum { readonly Billboard: EnumValue; readonly "
      "Point: EnumValue; values(): EnumValue[]; valueOf(name: string | null): "
      "EnumValue; }\n"
      "export type EmissionMode = EnumValue;\n"
      "export interface EmissionModeEnum { readonly Enabled: EnumValue; readonly "
      "EnabledUntilCycleEnd: EnumValue; readonly Disabled: EnumValue; values(): "
      "EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type SpawnSide = EnumValue;\n"
      "export interface SpawnSideEnum { readonly both: EnumValue; readonly top: "
      "EnumValue; readonly bottom: EnumValue; values(): EnumValue[]; valueOf(name: "
      "string | null): EnumValue; }\n"
      "export type HdpiMode = EnumValue;\n"
      "export interface HdpiModeEnum { readonly Logical: EnumValue; readonly "
      "Pixels: EnumValue; values(): EnumValue[]; valueOf(name: string | null): "
      "EnumValue; }\n"
      "export interface ShapeType extends EnumValue { getGlType(): number; }\n"
      "export interface ShapeTypeEnum { readonly Point: ShapeType; readonly Line: "
      "ShapeType; readonly Filled: ShapeType; values(): ShapeType[]; valueOf(name: "
      "string | null): ShapeType; }\n"
      "export type BlendMode = EnumValue;\n"
      "export interface BlendModeEnum { readonly NONE: EnumValue; readonly ALPHA: "
      "EnumValue; values(): EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type PlaneSide = EnumValue;\n"
      "export interface PlaneSideEnum { readonly OnPlane: EnumValue; readonly Back: "
      "EnumValue; readonly Front: EnumValue; values(): EnumValue[]; valueOf(name: "
      "string | null): EnumValue; }\n"
      "export type Touchable = EnumValue;\n"
      "export interface TouchableEnum { readonly enabled: EnumValue; readonly "
      "disabled: EnumValue; readonly childrenOnly: EnumValue; values(): "
      "EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type Debug = EnumValue;\n"
      "export interface DebugEnum { readonly none: EnumValue; readonly all: "
      "EnumValue; readonly table: EnumValue; readonly cell: EnumValue; readonly "
      "actor: EnumValue; values(): EnumValue[]; valueOf(name: string | null): "
      "EnumValue; }\n"
      "export type TokenType = EnumValue;\n"
      "export interface TokenTypeEnum { readonly nullValue: EnumValue; readonly "
      "trueValue: EnumValue; readonly falseValue: EnumValue; readonly other: "
      "EnumValue; values(): EnumValue[]; valueOf(name: string | null): EnumValue; }\n"
      "export type ValueType = EnumValue;\n"
      "export interface ValueTypeEnum { readonly object: EnumValue; readonly array: "
      "EnumValue; readonly stringValue: EnumValue; readonly doubleValue: EnumValue; "
      "readonly longValue: EnumValue; readonly booleanValue: EnumValue; readonly "
      "nullValue: EnumValue; values(): EnumValue[]; valueOf(name: string | null): "
      "EnumValue; }\n"
      "export interface OutputType { name(): string; ordinal(): number; "
      "equals(other: unknown): boolean; compareTo(other: EnumValue): number; "
      "toString(): string; quoteName(name: string): string; quoteValue(value: "
      "unknown): string; }\n"
      "export interface OutputTypeEnum { readonly json: OutputType; readonly "
      "javascript: OutputType; readonly minimal: OutputType; values(): OutputType[]; "
      "valueOf(name: string | null): OutputType; }\n"
      "export interface Justify { name(): string; ordinal(): number; "
      "equals(other: unknown): boolean; compareTo(other: EnumValue): number; "
      "toString(): string; matchChar(ch: number): boolean; isNone(): boolean; "
      "isParagraph(): boolean; isWrappedLines(): boolean; isAllLines(): "
      "boolean; isBySpace(): boolean; isByGlyph(): boolean; }\n"
      "export interface JustifyEnum { readonly None: Justify; readonly "
      "ParagraphBySpace: Justify; readonly ParagraphByGlyph: Justify; readonly "
      "WrappedLinesBySpace: Justify; readonly WrappedLinesByGlyph: Justify; "
      "readonly AllLinesBySpace: Justify; readonly AllLinesByGlyph: Justify; "
      "values(): Justify[]; valueOf(name: string | null): Justify; }\n"
      "import type { Application as RunningApplication } from \"./game.c\";\n"
      "export type Application = RunningApplication;\n"
      "export type ClassReflection = object;\n"
      "export type ArrayReflection = object;\n"
      "export type Null = object;\n"
      "export declare const Application: ApplicationLevels;\n"
      "export interface Cursor { dispose(): void; }\n"
      "export declare const Cursor: object;\n"
      "export declare const Buttons: Buttons & { new(): object };\n"
      "export declare const Keys: Keys & { new(): object };\n"
      "export declare const HttpMethods: HttpMethods;\n"
      "export declare const Version: Version & { new(): object };\n"
      "export declare const Usage: Usage & { new(): object };\n"
      "export declare const Batch: BatchConstants;\n"
      "export declare const PolygonBatch: {};\n"
      "export declare const NinePatch: NinePatchConstructor;\n"
      "export declare const Decal: DecalConstructor;\n"
      "export declare const DecalMaterial: DecalMaterialConstructor;\n"
      "export declare const ParticleChannels: ParticleChannelsConstructor;\n"
      "export declare const MeshBuilder: MeshBuilder;\n"
      "export declare const ShaderProgram: ShaderProgramConstructor;\n"
      "export declare const RemoteSender: RemoteSender;\n"
      "export declare const MapProperties: MapPropertiesConstructor;\n"
      "export declare const MapObject: MapObjectConstructor;\n"
      "export declare const MapObjects: MapObjectsConstructor;\n"
      "export declare const MapLayers: MapLayersConstructor;\n"
      "export declare const MapGroupLayer: MapGroupLayerConstructor;\n"
      "export declare const MapLayer: MapLayerConstructor;\n"
      "export declare const TiledMapTileLayer: TiledMapTileLayerConstructor;\n"
      "export declare const TextureRegion: TextureRegionConstructor;\n"
      "export declare const StaticTiledMapTile: StaticTiledMapTileConstructor;\n"
      "export declare const Cell: CellConstructor;\n"
      "export declare const HttpRequestHeader: HttpRequestHeader;\n"
      "export declare const HttpResponseHeader: HttpResponseHeader;\n"
      "export declare const HttpStatus: HttpStatusConstructor;\n"
      "export declare const RepeatAction: RepeatAction;\n"
      "export declare const Align: Align;\n"
      "export declare const QuadTreeFloat: QuadTreeFloatConstructor;\n"
      "export declare const OptimizedByteArrayOutputStream: { new(size: number): "
      "OptimizedByteArrayOutputStream };\n"
      "export declare const StreamUtils: { new(): StreamUtils; readonly "
      "DEFAULT_BUFFER_SIZE: number; readonly EMPTY_BYTES: number[]; copyStream(input: "
      "unknown, output: ByteTarget, buffer?: number | number[]): void; "
      "copyStream(input: "
      "unknown, output: unknown, buffer?: any): any; "
      "copyStreamToByteArray(input: unknown, size?: number): number[]; "
      "copyStreamToString(input: unknown, size?: number, charset?: string | null): "
      "string; closeQuietly(stream: {close(): void} | null): void; };\n"
      "export declare const Base: Base & { new(): Base };\n"
      "export declare const ApplicationType: ApplicationTypeEnum;\n"
      "export declare const FileType: FileTypeEnum;\n"
      "export declare const GraphicsType: GraphicsTypeEnum;\n"
      "export declare const OnscreenKeyboardType: OnscreenKeyboardTypeEnum;\n"
      "export declare const Orientation: OrientationEnum;\n"
      "export declare const Peripheral: PeripheralEnum;\n"
      "export declare const VibrationType: VibrationTypeEnum;\n"
      "export declare const Protocol: ProtocolEnum;\n"
      "export declare const CubemapSide: CubemapSideEnum;\n"
      "export declare const SystemCursor: SystemCursorEnum;\n"
      "export declare const VertexDataType: VertexDataTypeEnum;\n"
      "export declare const Blending: BlendingEnum;\n"
      "export declare const Filter: FilterEnum;\n"
      "export declare const Format: FormatEnum;\n"
      "export declare const TextureFilter: TextureFilterEnum;\n"
      "export declare const TextureWrap: TextureWrapEnum;\n"
      "export declare const TextureDataType: TextureDataTypeEnum;\n"
      "export declare const PlayMode: PlayModeEnum;\n"
      "export declare const WrapState: WrapStateEnum;\n"
      "export declare const SpawnEllipseSide: SpawnEllipseSideEnum;\n"
      "export declare const SpawnShape: SpawnShapeEnum;\n"
      "export declare const SpriteMode: SpriteModeEnum;\n"
      "export declare const ImageFormat: ImageFormatEnum;\n"
      "export declare const MaterialType: MaterialTypeEnum;\n"
      "export declare const AlignMode: AlignModeEnum;\n"
      "export declare const ParticleType: ParticleTypeEnum;\n"
      "export declare const EmissionMode: EmissionModeEnum;\n"
      "export declare const SpawnSide: SpawnSideEnum;\n"
      "export declare const HdpiMode: HdpiModeEnum;\n"
      "export declare const ShapeType: ShapeTypeEnum;\n"
      "export declare const BlendMode: BlendModeEnum;\n"
      "export declare const PlaneSide: PlaneSideEnum;\n"
      "export declare const Touchable: TouchableEnum;\n"
      "export declare const Debug: DebugEnum;\n"
      "export declare const TokenType: TokenTypeEnum;\n"
      "export declare const ValueType: ValueTypeEnum;\n"
      "export declare const OutputType: OutputTypeEnum;\n"
      "export declare const Justify: JustifyEnum;\n"
      "export declare const SpawnShapeValue: {new(source?:SpawnShapeValue):any;}; "
      "export declare const PrimitiveSpawnShapeValue: "
      "{new(source?:PrimitiveSpawnShapeValue):any;};\n"
      "/** Starts particles on the triangles of a mesh. */\n"
      "export interface MeshSpawnShapeValue extends SpawnShapeValue { "
      "setMesh(mesh:any,model?:any):void; mesh:any; model:any; }\n"
      "export declare const MeshSpawnShapeValue: "
      "{new(source?:MeshSpawnShapeValue):any; readonly Triangle: typeof Triangle;};\n"
      "export interface UnweightedMeshSpawnShapeValue extends MeshSpawnShapeValue {}\n"
      "export declare const UnweightedMeshSpawnShapeValue: "
      "{new(source?:UnweightedMeshSpawnShapeValue):UnweightedMeshSpawnShapeValue;};\n"
      "/** Larger triangles start more particles. */\n"
      "export interface WeightMeshSpawnShapeValue extends MeshSpawnShapeValue { "
      "calculateWeights():void; }\n"
      "export declare const WeightMeshSpawnShapeValue: "
      "{new(source?:WeightMeshSpawnShapeValue):WeightMeshSpawnShapeValue;};\n");
  zxv_export("Application", gdx_register(constants_Application(),
                                         "com.badlogic.gdx.Application", 0, NULL));
  zxv_export("Cursor",
             gdx_register(zxv_object(), "com.badlogic.gdx.graphics.Cursor", 0, NULL));
  zxv_export("Buttons",
             gdx_register(constants_Buttons(), "com.badlogic.gdx.Input.Buttons",
                          GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, NULL));
  zxv_export("Keys", gdx_register(constants_Keys(), "com.badlogic.gdx.Input.Keys",
                                  GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, NULL));
  zxv_export("HttpMethods",
             gdx_register(constants_HttpMethods(), "com.badlogic.gdx.Net.HttpMethods",
                          GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("Version", gdx_register(constants_Version(), "com.badlogic.gdx.Version",
                                     GDX_DEFAULT_CTOR, NULL));
  zxv_export("Usage", gdx_register(constants_Usage(),
                                   "com.badlogic.gdx.graphics.VertexAttributes.Usage",
                                   GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, NULL));
  zxv_export("Batch", gdx_register(constants_Batch(), GDX_BATCH, 0, 0));
  zxv_export("PolygonBatch",
             gdx_register(zxv_object(), GDX_POLYGON_BATCH, 0, GDX_BATCH));
  zxv_export("NinePatch", constants_NinePatch());
  zxv_export("Decal", constants_Decal());
  zxv_export("DecalMaterial", constants_DecalMaterial());
  zxv_export("ParticleChannels",
             gdx_register(constants_ParticleChannels(),
                          "com.badlogic.gdx.graphics.g3d.particles.ParticleChannels",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("MeshBuilder", constants_MeshBuilder());
  zxv_export("ShaderProgram", constants_ShaderProgram());
  zxv_export("RemoteSender",
             gdx_register(constants_RemoteSender(),
                          "com.badlogic.gdx.input.RemoteSender", 0, NULL));
  zxv_export("MapProperties",
             gdx_register(zxv_bind(properties_new, zxv_undefined()),
                          MAP_PROPERTIES_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("MapObject", map_type(zxv_bind(map_object_new, zxv_undefined()),
                                   "com.badlogic.gdx.maps.MapObject"));
  zxv_export("MapObjects", gdx_register(zxv_bind(map_list_new, zxv_boolean(0)),
                                        MAP_OBJECTS_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("Map", gdx_register(zxv_bind(map_new, zxv_undefined()), GDX_MAP_CLASS,
                                 GDX_DEFAULT_CTOR, NULL));
  zxv_export("TiledMap", gdx_register(zxv_bind(tiled_map_new, zxv_undefined()),
                                      TILED_MAP_NAME, GDX_DEFAULT_CTOR, GDX_MAP_CLASS));
  zxv_export("MapLayers", gdx_register(zxv_bind(map_list_new, zxv_boolean(1)),
                                       MAP_LAYERS_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("RectangleMapObject",
             map_type(zxv_bind(map_shape_new, zxv_number(OBJ_RECT)),
                      map_shape_type(OBJ_RECT)));
  zxv_export("CircleMapObject",
             map_type(zxv_bind(map_shape_new, zxv_number(OBJ_CIRCLE)),
                      map_shape_type(OBJ_CIRCLE)));
  zxv_export("EllipseMapObject",
             map_type(zxv_bind(map_shape_new, zxv_number(OBJ_ELLIPSE)),
                      map_shape_type(OBJ_ELLIPSE)));
  zxv_export("PointMapObject", map_type(zxv_bind(map_shape_new, zxv_number(OBJ_POINT)),
                                        map_shape_type(OBJ_POINT)));
  zxv_export("PolygonMapObject",
             map_type(zxv_bind(map_shape_new, zxv_number(OBJ_POLYGON)),
                      map_shape_type(OBJ_POLYGON)));
  zxv_export("PolylineMapObject",
             map_type(zxv_bind(map_shape_new, zxv_number(OBJ_POLYLINE)),
                      map_shape_type(OBJ_POLYLINE)));
  zxv_export("TextMapObject", map_type(zxv_bind(map_shape_new, zxv_number(OBJ_TEXT)),
                                       map_shape_type(OBJ_TEXT)));
  zxv_export("TextureMapObject",
             map_type(zxv_bind(map_shape_new, zxv_number(OBJ_TEXTURE)),
                      map_shape_type(OBJ_TEXTURE)));
  zxv_export("MapGroupLayer", map_type(zxv_bind(map_group_new, zxv_undefined()),
                                       "com.badlogic.gdx.maps.MapGroupLayer"));
  zxv_export("MapLayer", map_type(zxv_bind(map_layer_new, zxv_undefined()),
                                  "com.badlogic.gdx.maps.MapLayer"));
  zxv_export("TiledMapTileLayer",
             map_type(zxv_bind(tiled_layer_new, zxv_undefined()),
                      "com.badlogic.gdx.maps.tiled.TiledMapTileLayer"));
  zxv_export("TiledMapTileSet", gdx_register(zxv_bind(tile_set_new, zxv_undefined()),
                                             TILE_SET_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("TiledMapTileSets", gdx_register(zxv_bind(tile_sets_new, zxv_undefined()),
                                              TILE_SETS_NAME, GDX_DEFAULT_CTOR, NULL));
  zxv_export("Cell", gdx_register(constants_Cell(), CELL_NAME,
                                  GDX_DEFAULT_CTOR | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("HttpRequestHeader",
             gdx_register(constants_HttpRequestHeader(),
                          "com.badlogic.gdx.net.HttpRequestHeader", 0, NULL));
  zxv_export("HttpResponseHeader",
             gdx_register(constants_HttpResponseHeader(),
                          "com.badlogic.gdx.net.HttpResponseHeader", 0, NULL));
  zxv_export("HttpStatus", gdx_register(constants_HttpStatus(),
                                        "com.badlogic.gdx.net.HttpStatus", 0, NULL));
  zxv_export("RepeatAction", constants_RepeatAction());
  zxv_export("Align", constants_Align());
  zxv_export("Logger", logger_type());
  zxv_export("QuadTreeFloat", gdx_register(constants_QuadTreeFloat(),
                                           "com.badlogic.gdx.utils.QuadTreeFloat",
                                           GDX_DEFAULT_CTOR, NULL));
  zxv_export("StreamUtils", stream_class());
  zxv_export("OptimizedByteArrayOutputStream",
             gdx_register(zxv_bind(buffer_new, zxv_null()),
                          STREAM_NAME ".OptimizedByteArrayOutputStream",
                          GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("LittleEndianInputStream",
             gdx_register(zxv_bind(little_new, zxv_null()), LITTLE_NAME, 0, NULL));
  zxv_export("DataInput", gdx_register(zxv_bind(data_input_new, zxv_null()),
                                       DATA_NAME "Input", 0, NULL));
  zxv_export("DataOutput", gdx_register(zxv_bind(data_output_new, zxv_null()),
                                        DATA_NAME "Output", 0, NULL));
  zxv_export("DataBuffer",
             gdx_register(zxv_bind(data_buffer_new, zxv_null()), DATA_NAME "Buffer",
                          GDX_DEFAULT_CTOR, DATA_NAME "Output"));
  zxv_export("CRC", crc_class());
  zxv_export("GdxRuntimeException", exception_class(EXCEPTION_GDX));
  zxv_export("SerializationException", exception_class(EXCEPTION_SERIALIZATION));
  zxv_export("ReflectionException", exception_class(EXCEPTION_REFLECTION));
  zxv_export("Base", constants_Base());
  zxv_export("Null", gdx_register(zxv_object(), REFLECT_ANNOTATION, 0, NULL));
  zxv_export("Field", gdx_register(zxv_object(), REFLECT_NAME "Field", 0, NULL));
  zxv_export("Method", gdx_register(zxv_object(), REFLECT_NAME "Method", 0, NULL));
  zxv_export("Annotation",
             gdx_register(zxv_object(), REFLECT_NAME "Annotation", 0, NULL));
  zxv_export("Constructor",
             gdx_register(zxv_object(), REFLECT_NAME "Constructor", 0, NULL));
  zxv_export("ArrayReflection",
             gdx_register(array_reflection(), REFLECT_NAME "ArrayReflection",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("ClassReflection",
             gdx_register(class_reflection(),
                          "com.badlogic.gdx.utils.reflect.ClassReflection",
                          GDX_DEFAULT_CTOR, NULL));
  zxv_export(
      "ApplicationType",
      gdx_register(contract_enum(u_array(
                       (zx_value[]){zxv_string("Android"), zxv_string("Desktop"),
                                    zxv_string("HeadlessDesktop"), zxv_string("Applet"),
                                    zxv_string("WebGL"), zxv_string("iOS")},
                       6)),
                   "com.badlogic.gdx.Application.ApplicationType",
                   GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "FileType",
      gdx_register(contract_enum(u_array(
                       (zx_value[]){zxv_string("Classpath"), zxv_string("Internal"),
                                    zxv_string("External"), zxv_string("Absolute"),
                                    zxv_string("Local")},
                       5)),
                   "com.badlogic.gdx.Files.FileType",
                   GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("GraphicsType",
             gdx_register(contract_enum(u_array(
                              (zx_value[]){zxv_string("AndroidGL"), zxv_string("LWJGL"),
                                           zxv_string("WebGL"), zxv_string("iOSGL"),
                                           zxv_string("JGLFW"), zxv_string("Mock"),
                                           zxv_string("LWJGL3")},
                              7)),
                          "com.badlogic.gdx.Graphics.GraphicsType",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "OnscreenKeyboardType",
      gdx_register(contract_enum(u_array(
                       (zx_value[]){zxv_string("Default"), zxv_string("NumberPad"),
                                    zxv_string("PhonePad"), zxv_string("Email"),
                                    zxv_string("Password"), zxv_string("URI")},
                       6)),
                   "com.badlogic.gdx.Input.OnscreenKeyboardType",
                   GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("Orientation",
             gdx_register(
                 contract_enum(u_array(
                     (zx_value[]){zxv_string("Landscape"), zxv_string("Portrait")}, 2)),
                 "com.badlogic.gdx.Input.Orientation",
                 GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("Peripheral",
             gdx_register(
                 contract_enum(u_array(
                     (zx_value[]){
                         zxv_string("HardwareKeyboard"), zxv_string("OnscreenKeyboard"),
                         zxv_string("MultitouchScreen"), zxv_string("Accelerometer"),
                         zxv_string("Compass"), zxv_string("Vibrator"),
                         zxv_string("HapticFeedback"), zxv_string("Gyroscope"),
                         zxv_string("RotationVector"), zxv_string("Pressure")},
                     10)),
                 "com.badlogic.gdx.Input.Peripheral",
                 GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("VibrationType",
             gdx_register(contract_enum(u_array((zx_value[]){zxv_string("LIGHT"),
                                                             zxv_string("MEDIUM"),
                                                             zxv_string("HEAVY")},
                                                3)),
                          "com.badlogic.gdx.Input.VibrationType",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("Protocol",
             gdx_register(contract_enum(u_array((zx_value[]){zxv_string("TCP")}, 1)),
                          "com.badlogic.gdx.Net.Protocol",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "CubemapSide",
      gdx_register(
          graphics_enum(
              GDX_FACE,
              u_array((zx_value[]){zxv_string("PositiveX"), zxv_string("NegativeX"),
                                   zxv_string("PositiveY"), zxv_string("NegativeY"),
                                   zxv_string("PositiveZ"), zxv_string("NegativeZ")},
                      6)),
          "com.badlogic.gdx.graphics.Cubemap.CubemapSide",
          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "SystemCursor",
      gdx_register(
          contract_enum(u_array(
              (zx_value[]){zxv_string("Arrow"), zxv_string("Ibeam"),
                           zxv_string("Crosshair"), zxv_string("Hand"),
                           zxv_string("HorizontalResize"), zxv_string("VerticalResize"),
                           zxv_string("NWSEResize"), zxv_string("NESWResize"),
                           zxv_string("AllResize"), zxv_string("NotAllowed"),
                           zxv_string("None")},
              11)),
          "com.badlogic.gdx.graphics.Cursor.SystemCursor",
          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("VertexDataType",
             gdx_register(contract_enum(u_array(
                              (zx_value[]){zxv_string("VertexArray"),
                                           zxv_string("VertexBufferObject"),
                                           zxv_string("VertexBufferObjectSubData"),
                                           zxv_string("VertexBufferObjectWithVAO")},
                              4)),
                          "com.badlogic.gdx.graphics.Mesh.VertexDataType",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "Blending",
      gdx_register(contract_enum(u_array(
                       (zx_value[]){zxv_string("None"), zxv_string("SourceOver")}, 2)),
                   "com.badlogic.gdx.graphics.Pixmap.Blending",
                   GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "Filter",
      gdx_register(
          contract_enum(u_array(
              (zx_value[]){zxv_string("NearestNeighbour"), zxv_string("BiLinear")}, 2)),
          "com.badlogic.gdx.graphics.Pixmap.Filter", GDX_ENUM | GDX_MEMBER | GDX_STATIC,
          NULL));
  zxv_export(
      "Format",
      gdx_register(
          pixmap_methods(contract_enum(u_array(
                             (zx_value[]){zxv_string("Alpha"), zxv_string("Intensity"),
                                          zxv_string("LuminanceAlpha"),
                                          zxv_string("RGB565"), zxv_string("RGBA4444"),
                                          zxv_string("RGB888"), zxv_string("RGBA8888")},
                             7)),
                         0),
          "com.badlogic.gdx.graphics.Pixmap.Format", GDX_ENUM | GDX_MEMBER | GDX_STATIC,
          NULL));
  zxv_export(
      "TextureFilter",
      gdx_register(
          graphics_enum(GDX_FILTER,
                        u_array((zx_value[]){zxv_string("Nearest"),
                                             zxv_string("Linear"), zxv_string("MipMap"),
                                             zxv_string("MipMapNearestNearest"),
                                             zxv_string("MipMapLinearNearest"),
                                             zxv_string("MipMapNearestLinear"),
                                             zxv_string("MipMapLinearLinear")},
                                7)),
          "com.badlogic.gdx.graphics.Texture.TextureFilter",
          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "TextureWrap",
      gdx_register(
          graphics_enum(GDX_WRAP, u_array((zx_value[]){zxv_string("MirroredRepeat"),
                                                       zxv_string("ClampToEdge"),
                                                       zxv_string("Repeat")},
                                          3)),
          "com.badlogic.gdx.graphics.Texture.TextureWrap",
          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "TextureDataType",
      gdx_register(contract_enum(u_array(
                       (zx_value[]){zxv_string("Pixmap"), zxv_string("Custom")}, 2)),
                   "com.badlogic.gdx.graphics.TextureData.TextureDataType",
                   GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zx_value modes = gdx_register(
      contract_enum(
          u_array((zx_value[]){zxv_string("NORMAL"), zxv_string("REVERSED"),
                               zxv_string("LOOP"), zxv_string("LOOP_REVERSED"),
                               zxv_string("LOOP_PINGPONG"), zxv_string("LOOP_RANDOM")},
                  6)),
      "com.badlogic.gdx.graphics.g2d.Animation.PlayMode",
      GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL);
  zxv_export("PlayMode", modes);
  zxv_export("WrapState",
             gdx_register(contract_enum(u_array((zx_value[]){zxv_string("notWrapped"),
                                                             zxv_string("wrapped"),
                                                             zxv_string("lastWrapped")},
                                                3)),
                          "com.badlogic.gdx.graphics.g2d.GlyphLayout.WrapState",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "SpawnEllipseSide",
      gdx_register(
          contract_enum(u_array(
              (zx_value[]){zxv_string("both"), zxv_string("top"), zxv_string("bottom")},
              3)),
          "com.badlogic.gdx.graphics.g2d.ParticleEmitter.SpawnEllipseSide",
          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("SpawnShape",
             gdx_register(contract_enum(u_array(
                              (zx_value[]){zxv_string("point"), zxv_string("line"),
                                           zxv_string("square"), zxv_string("ellipse")},
                              4)),
                          "com.badlogic.gdx.graphics.g2d.ParticleEmitter.SpawnShape",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("SpriteMode",
             gdx_register(contract_enum(u_array((zx_value[]){zxv_string("single"),
                                                             zxv_string("random"),
                                                             zxv_string("animated")},
                                                3)),
                          "com.badlogic.gdx.graphics.g2d.ParticleEmitter.SpriteMode",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "ImageFormat",
      gdx_register(
          graphics_enum(GDX_IMAGE,
                        u_array((zx_value[]){zxv_string("CIM"), zxv_string("PNG")}, 2)),
          "com.badlogic.gdx.graphics.g2d.PixmapPackerIO.ImageFormat",
          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("MaterialType",
             gdx_register(
                 contract_enum(u_array(
                     (zx_value[]){zxv_string("Lambert"), zxv_string("Phong")}, 2)),
                 "com.badlogic.gdx.graphics.g3d.model.data.ModelMaterial.MaterialType",
                 GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "AlignMode",
      gdx_register(contract_enum(u_array(
                       (zx_value[]){zxv_string("Screen"), zxv_string("ViewPoint")}, 2)),
                   "com.badlogic.gdx.graphics.g3d.particles.ParticleShader.AlignMode",
                   GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("ParticleType",
             gdx_register(
                 contract_enum(u_array(
                     (zx_value[]){zxv_string("Billboard"), zxv_string("Point")}, 2)),
                 "com.badlogic.gdx.graphics.g3d.particles.ParticleShader.ParticleType",
                 GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("EmissionMode",
             gdx_register(
                 contract_enum(u_array((zx_value[]){zxv_string("Enabled"),
                                                    zxv_string("EnabledUntilCycleEnd"),
                                                    zxv_string("Disabled")},
                                       3)),
                 "com.badlogic.gdx.graphics.g3d.particles.emitters.RegularEmitter."
                 "EmissionMode",
                 GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zx_value spawn_side = contract_enum(
      zxv_list(zxv_string("both"), zxv_string("top"), zxv_string("bottom")));
  zxv_export("SpawnSide", gdx_register(spawn_side,
                                       "com.badlogic.gdx.graphics.g3d.particles.values."
                                       "PrimitiveSpawnShapeValue.SpawnSide",
                                       GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zx_value gradient = zxv_list(zxv_number(0), zxv_number(0), zxv_number(0));
  zxv_export(
      "ParticleValue",
      gdx_register(u_bind(spatial_value_new, gradient, PV_BASE, 0),
                   "com.badlogic.gdx.graphics.g3d.particles.values.ParticleValue",
                   GDX_DEFAULT_CTOR, NULL));
  zxv_export(
      "NumericValue",
      gdx_register(u_bind(spatial_value_new, gradient, PV_NUMERIC, 0),
                   "com.badlogic.gdx.graphics.g3d.particles.values.NumericValue",
                   GDX_DEFAULT_CTOR,
                   "com.badlogic.gdx.graphics.g3d.particles.values.ParticleValue"));
  zxv_export(
      "RangedNumericValue",
      gdx_register(u_bind(spatial_value_new, gradient, PV_RANGE, 0),
                   "com.badlogic.gdx.graphics.g3d.particles.values.RangedNumericValue",
                   GDX_DEFAULT_CTOR,
                   "com.badlogic.gdx.graphics.g3d.particles.values.ParticleValue"));
  zxv_export("ScaledNumericValue",
             gdx_register(
                 u_bind(spatial_value_new, gradient, PV_SCALED, 0),
                 "com.badlogic.gdx.graphics.g3d.particles.values.ScaledNumericValue",
                 GDX_DEFAULT_CTOR,
                 "com.badlogic.gdx.graphics.g3d.particles.values.RangedNumericValue"));
  zxv_export(
      "GradientColorValue",
      gdx_register(u_bind(spatial_value_new, gradient, PV_GRADIENT, 0),
                   "com.badlogic.gdx.graphics.g3d.particles.values.GradientColorValue",
                   GDX_DEFAULT_CTOR,
                   "com.badlogic.gdx.graphics.g3d.particles.values.ParticleValue"));
  zx_value both = u_get(spawn_side, "both");
  zxv_export("PointSpawnShapeValue", spawn_class(both, SPAWN_POINT));
  zxv_export("LineSpawnShapeValue", spawn_class(both, SPAWN_LINE));
  zxv_export("RectangleSpawnShapeValue", spawn_class(both, SPAWN_RECT));
  zxv_export("CylinderSpawnShapeValue", spawn_class(both, SPAWN_CYLINDER));
  zxv_export("EllipseSpawnShapeValue", spawn_class(both, SPAWN_ELLIPSE));
  zxv_export("PrimitiveSpawnShapeValue", spawn_class(both, SPAWN_PRIMITIVE));
  zxv_export("SpawnShapeValue", spawn_class(both, SPAWN_ANY));
  zxv_export("UnweightedMeshSpawnShapeValue", spawn_class(both, SPAWN_UNWEIGHTED));
  zxv_export("WeightMeshSpawnShapeValue", spawn_class(both, SPAWN_WEIGHT));
  zx_value triangle = zxv_bind(spawn_triangle, zxv_null());
  u_set(triangle, "pick", zxv_bind(spawn_triangle_pick, zxv_null()));
  zx_value mesh_shapes = spawn_class(both, SPAWN_MESH);
  u_set(mesh_shapes, "Triangle", triangle);
  zxv_export("MeshSpawnShapeValue", mesh_shapes);
  zxv_export(
      "Triangle",
      gdx_register(
          triangle,
          "com.badlogic.gdx.graphics.g3d.particles.values.MeshSpawnShapeValue.Triangle",
          GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export(
      "HdpiMode",
      gdx_register(contract_enum(u_array(
                       (zx_value[]){zxv_string("Logical"), zxv_string("Pixels")}, 2)),
                   "com.badlogic.gdx.graphics.glutils.HdpiMode", GDX_ENUM, NULL));
  zxv_export("ShapeType",
             gdx_register(graphics_enum(GDX_PRIMITIVE,
                                        u_array((zx_value[]){zxv_string("Point"),
                                                             zxv_string("Line"),
                                                             zxv_string("Filled")},
                                                3)),
                          "com.badlogic.gdx.graphics.glutils.ShapeRenderer.ShapeType",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zx_value blend =
      contract_enum(u_array((zx_value[]){zxv_string("NONE"), zxv_string("ALPHA")}, 2));
  zxv_export("BlendMode",
             gdx_register(blend, "com.badlogic.gdx.maps.tiled.TiledMapTile.BlendMode",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("PolygonRegion", gdx_register(zxv_bind(polygon_region_new, zxv_null()),
                                           POLYGON_REGION_NAME, 0, NULL));
  zxv_export("PolygonSprite", gdx_register(zxv_bind(polygon_sprite_new, zxv_null()),
                                           POLYGON_SPRITE_NAME, 0, NULL));
  zx_value region_type = zxv_bind(region_new, zxv_undefined());
  u_set(region_type, "split", zxv_bind(region_split, zxv_null()));
  u_set(region_type, "ofCoordinates", zxv_bind(region_of_coordinates, zxv_null()));
  zxv_export("TextureAtlas", gdx_register(zxv_bind(atlas_new, zxv_null()), ATLAS_CLASS,
                                          GDX_DEFAULT_CTOR, NULL));
  zxv_export("TextureAtlasData",
             gdx_register(zxv_bind(atlas_data_new, zxv_null()), ATLAS_DATA_CLASS,
                          GDX_DEFAULT_CTOR | GDX_STATIC | GDX_MEMBER, NULL));
  zxv_export("AtlasRegion",
             gdx_register(zxv_bind(atlas_region_new, zxv_null()), ATLAS_REGION_CLASS,
                          GDX_STATIC | GDX_MEMBER, REGION_CLASS));
  zxv_export("AtlasSprite",
             gdx_register(zxv_bind(atlas_sprite_new, zxv_null()), ATLAS_SPRITE_CLASS,
                          GDX_STATIC | GDX_MEMBER, SPRITE_CLASS));
  zxv_export("TextureRegion",
             gdx_register(region_type, REGION_CLASS, GDX_DEFAULT_CTOR, NULL));
  zxv_export("Sprite", gdx_register(zxv_bind(sprite_new, zxv_null()), SPRITE_CLASS,
                                    GDX_DEFAULT_CTOR, REGION_CLASS));
  zxv_export("TiledMapTile", gdx_register(zxv_object(), TILE_NAME, 0, NULL));
  zxv_export("StaticTiledMapTile",
             gdx_register(zxv_bind(tile_new, u_get(blend, "ALPHA")), STATIC_TILE_NAME,
                          0, TILE_NAME));
  zxv_export("TiledMapImageLayer",
             map_type(zxv_bind(tiled_image_new, zxv_null()), IMAGE_LAYER_NAME));
  zxv_export("TiledMapTileMapObject",
             map_type(zxv_bind(tiled_object_new, zxv_null()), TILE_OBJECT_NAME));
  zxv_export("PlaneSide", zxv_import("./math.c", "PlaneSide"));
  zxv_export(
      "Touchable",
      gdx_register(contract_enum(u_array((zx_value[]){zxv_string("enabled"),
                                                      zxv_string("disabled"),
                                                      zxv_string("childrenOnly")},
                                         3)),
                   "com.badlogic.gdx.scenes.scene2d.Touchable", GDX_ENUM, NULL));
  zxv_export("Debug",
             gdx_register(contract_enum(u_array(
                              (zx_value[]){zxv_string("none"), zxv_string("all"),
                                           zxv_string("table"), zxv_string("cell"),
                                           zxv_string("actor")},
                              5)),
                          "com.badlogic.gdx.scenes.scene2d.ui.Table.Debug",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "TokenType",
      gdx_register(contract_enum(u_array(
                       (zx_value[]){zxv_string("nullValue"), zxv_string("trueValue"),
                                    zxv_string("falseValue"), zxv_string("other")},
                       4)),
                   "com.badlogic.gdx.utils.JsonSkimmer.JsonToken.TokenType",
                   GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("ValueType",
             gdx_register(
                 contract_enum(u_array(
                     (zx_value[]){zxv_string("object"), zxv_string("array"),
                                  zxv_string("stringValue"), zxv_string("doubleValue"),
                                  zxv_string("longValue"), zxv_string("booleanValue"),
                                  zxv_string("nullValue")},
                     7)),
                 "com.badlogic.gdx.utils.JsonValue.ValueType",
                 GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export("OutputType",
             gdx_register(output_enum(u_array((zx_value[]){zxv_string("json"),
                                                           zxv_string("javascript"),
                                                           zxv_string("minimal")},
                                              3)),
                          "com.badlogic.gdx.utils.JsonWriter.OutputType",
                          GDX_ENUM | GDX_MEMBER | GDX_STATIC, NULL));
  zxv_export(
      "Justify",
      gdx_register(justify_enum(u_array((zx_value[]){zxv_string("None"),
                                                     zxv_string("ParagraphBySpace"),
                                                     zxv_string("ParagraphByGlyph"),
                                                     zxv_string("WrappedLinesBySpace"),
                                                     zxv_string("WrappedLinesByGlyph"),
                                                     zxv_string("AllLinesBySpace"),
                                                     zxv_string("AllLinesByGlyph")},
                                        7)),
                   "com.badlogic.gdx.utils.Justify", GDX_ENUM, NULL));
  zxv_export("Animation",
             gdx_register(zxv_bind(animation_new, modes), ANIMATION_NAME, 0, NULL));
}
