#ifndef GDX_DEFAULT_FONT_H
#define GDX_DEFAULT_FONT_H

/* The font of new BitmapFont(): lsans-15 from the libGDX 1.14.2 jar (Apache-2.0). Both
 * files come out byte for byte as they are there. */
#define FONT_FILES "com/badlogic/gdx/utils/lsans-15"

static const char default_font_head[] =
    "info face=\"LSans\" size=15 bold=0 italic=0 charset=\"\" unicode=0 stretchH=100 "
    "smooth=1 aa=1 padding=1,1,1,1 spacing=-2,-2\n"
    "common lineHeight=18 base=14 scaleW=256 scaleH=128 pages=1 packed=0\n"
    "page id=0 file=\"lsans-15.png\"\n"
    "chars count=168\n";

/* id, x, y, width, height, xoffset, yoffset, xadvance */
static const short default_font_glyphs[][8] = {
    {0, 83, 85, 11, 13, 0, 2, 11},     {32, 0, 0, 0, 0, -1, 0, 4},
    {33, 184, 17, 5, 13, 0, 2, 5},     {34, 27, 85, 7, 5, -1, 2, 5},
    {35, 189, 17, 10, 13, -1, 2, 8},   {36, 125, 17, 10, 15, -1, 1, 8},
    {37, 199, 17, 15, 13, -1, 2, 13},  {38, 10, 72, 12, 12, -1, 3, 10},
    {39, 34, 85, 5, 5, -1, 2, 3},      {40, 24, 0, 7, 16, -1, 2, 5},
    {41, 31, 0, 7, 16, -1, 2, 5},      {42, 0, 85, 8, 7, -1, 2, 6},
    {43, 57, 72, 11, 11, -1, 3, 9},    {44, 251, 72, 4, 6, 0, 11, 4},
    {45, 50, 85, 7, 4, -1, 8, 5},      {46, 57, 85, 4, 4, 0, 11, 4},
    {47, 214, 17, 6, 13, -1, 2, 4},    {48, 220, 17, 10, 13, -1, 2, 8},
    {49, 230, 17, 9, 13, 0, 2, 8},     {50, 239, 17, 10, 13, -1, 2, 8},
    {51, 0, 33, 10, 13, -1, 2, 8},     {52, 10, 33, 10, 13, -1, 2, 8},
    {53, 20, 33, 10, 13, -1, 2, 8},    {54, 30, 33, 10, 13, -1, 2, 8},
    {55, 40, 33, 10, 13, -1, 2, 8},    {56, 50, 33, 10, 13, -1, 2, 8},
    {57, 60, 33, 10, 13, -1, 2, 8},    {58, 68, 72, 4, 10, 0, 5, 4},
    {59, 22, 72, 4, 12, 0, 5, 4},      {60, 229, 72, 11, 9, -1, 4, 9},
    {61, 8, 85, 11, 7, -1, 6, 9},      {62, 240, 72, 11, 9, -1, 4, 9},
    {63, 70, 33, 10, 13, -1, 2, 8},    {64, 135, 17, 15, 15, 0, 2, 15},
    {65, 80, 33, 11, 13, -1, 2, 9},    {66, 91, 33, 11, 13, 0, 2, 10},
    {67, 102, 33, 13, 13, -1, 2, 11},  {68, 115, 33, 12, 13, 0, 2, 11},
    {69, 127, 33, 11, 13, 0, 2, 10},   {70, 138, 33, 10, 13, 0, 2, 9},
    {71, 148, 33, 12, 13, -1, 2, 11},  {72, 160, 33, 10, 13, 0, 2, 10},
    {73, 249, 17, 4, 13, 0, 2, 3},     {74, 170, 33, 8, 13, -1, 2, 7},
    {75, 178, 33, 11, 13, 0, 2, 10},   {76, 189, 33, 9, 13, 0, 2, 8},
    {77, 198, 33, 11, 13, 0, 2, 11},   {78, 209, 33, 10, 13, 0, 2, 10},
    {79, 219, 33, 14, 13, -1, 2, 12},  {80, 233, 33, 11, 13, 0, 2, 10},
    {81, 38, 0, 14, 16, -1, 2, 12},    {82, 0, 46, 12, 13, 0, 2, 11},
    {83, 12, 46, 12, 13, -1, 2, 10},   {84, 244, 33, 11, 13, -1, 2, 9},
    {85, 24, 46, 10, 13, 0, 2, 10},    {86, 34, 46, 11, 13, -1, 2, 9},
    {87, 45, 46, 17, 13, -1, 2, 15},   {88, 62, 46, 11, 13, -1, 2, 9},
    {89, 73, 46, 11, 13, -1, 2, 9},    {90, 84, 46, 10, 13, -1, 2, 8},
    {91, 52, 0, 5, 16, 0, 2, 4},       {92, 94, 46, 6, 13, -1, 2, 4},
    {93, 57, 0, 5, 16, -1, 2, 4},      {94, 19, 85, 8, 7, -1, 2, 5},
    {95, 71, 85, 12, 3, -2, 15, 8},    {96, 61, 85, 6, 4, -1, 2, 5},
    {97, 72, 72, 10, 10, -1, 5, 8},    {98, 100, 46, 10, 13, -1, 2, 8},
    {99, 82, 72, 10, 10, -1, 5, 8},    {100, 110, 46, 10, 13, -1, 2, 8},
    {101, 92, 72, 10, 10, -1, 5, 8},   {102, 120, 46, 7, 13, -1, 2, 4},
    {103, 127, 46, 10, 13, -1, 5, 8},  {104, 137, 46, 9, 13, 0, 2, 8},
    {105, 146, 46, 5, 13, -1, 2, 3},   {106, 62, 0, 6, 16, -2, 2, 3},
    {107, 151, 46, 10, 13, -1, 2, 7},  {108, 161, 46, 5, 13, -1, 2, 3},
    {109, 102, 72, 13, 10, 0, 5, 13},  {110, 115, 72, 10, 10, -1, 5, 8},
    {111, 125, 72, 10, 10, -1, 5, 8},  {112, 166, 46, 10, 13, -1, 5, 8},
    {113, 176, 46, 10, 13, -1, 5, 8},  {114, 135, 72, 6, 10, 0, 5, 5},
    {115, 141, 72, 10, 10, -1, 5, 8},  {116, 26, 72, 6, 12, -1, 3, 4},
    {117, 151, 72, 10, 10, -1, 5, 8},  {118, 161, 72, 9, 10, -1, 5, 7},
    {119, 170, 72, 15, 10, -2, 5, 11}, {120, 185, 72, 9, 10, -1, 5, 7},
    {121, 186, 46, 9, 13, -1, 5, 7},   {122, 194, 72, 10, 10, -1, 5, 8},
    {123, 68, 0, 7, 16, -1, 2, 5},     {124, 75, 0, 4, 16, 0, 2, 3},
    {125, 79, 0, 7, 16, -1, 2, 5},     {126, 39, 85, 11, 5, -1, 6, 9},
    {160, 0, 0, 0, 0, -1, 0, 4},       {161, 32, 72, 5, 12, 0, 5, 5},
    {162, 195, 46, 10, 13, -1, 2, 8},  {163, 205, 46, 10, 13, -1, 2, 8},
    {164, 204, 72, 10, 10, -1, 4, 8},  {165, 215, 46, 12, 13, -2, 2, 8},
    {166, 86, 0, 4, 16, 0, 2, 3},      {181, 227, 46, 10, 13, -1, 5, 8},
    {183, 67, 85, 4, 4, 1, 7, 5},      {191, 37, 72, 10, 12, -1, 5, 9},
    {192, 90, 0, 11, 16, -1, -1, 9},   {193, 101, 0, 11, 16, -1, -1, 9},
    {194, 112, 0, 11, 16, -1, -1, 9},  {195, 123, 0, 11, 16, -1, -1, 9},
    {196, 134, 0, 11, 16, -1, -1, 9},  {197, 0, 0, 11, 17, -1, -2, 9},
    {198, 237, 46, 17, 13, -1, 2, 15}, {199, 11, 0, 13, 17, -1, 2, 11},
    {200, 145, 0, 11, 16, 0, -1, 10},  {201, 156, 0, 11, 16, 0, -1, 10},
    {202, 167, 0, 11, 16, 0, -1, 10},  {203, 178, 0, 11, 16, 0, -1, 10},
    {204, 189, 0, 6, 16, -2, -1, 3},   {205, 195, 0, 7, 16, 0, -1, 3},
    {206, 202, 0, 8, 16, -2, -1, 3},   {207, 210, 0, 8, 16, -2, -1, 3},
    {208, 0, 59, 13, 13, -1, 2, 11},   {209, 218, 0, 10, 16, 0, -1, 10},
    {210, 228, 0, 14, 16, -1, -1, 12}, {211, 0, 17, 14, 16, -1, -1, 12},
    {212, 14, 17, 14, 16, -1, -1, 12}, {213, 28, 17, 14, 16, -1, -1, 12},
    {214, 42, 17, 14, 16, -1, -1, 12}, {216, 150, 17, 14, 15, -1, 1, 12},
    {217, 242, 0, 10, 16, 0, -1, 10},  {218, 56, 17, 10, 16, 0, -1, 10},
    {219, 66, 17, 10, 16, 0, -1, 10},  {220, 76, 17, 10, 16, 0, -1, 10},
    {221, 86, 17, 11, 16, -1, -1, 9},  {222, 13, 59, 11, 13, 0, 2, 10},
    {223, 24, 59, 10, 13, 0, 2, 9},    {224, 34, 59, 10, 13, -1, 2, 8},
    {225, 44, 59, 10, 13, -1, 2, 8},   {226, 54, 59, 10, 13, -1, 2, 8},
    {227, 64, 59, 10, 13, -1, 2, 8},   {228, 74, 59, 10, 13, -1, 2, 8},
    {229, 164, 17, 10, 15, -1, 0, 8},  {230, 214, 72, 15, 10, -1, 5, 13},
    {231, 174, 17, 10, 14, -1, 5, 8},  {232, 84, 59, 10, 13, -1, 2, 8},
    {233, 94, 59, 10, 13, -1, 2, 8},   {234, 104, 59, 10, 13, -1, 2, 8},
    {235, 114, 59, 10, 13, -1, 2, 8},  {236, 124, 59, 6, 13, -2, 2, 3},
    {237, 130, 59, 7, 13, -1, 2, 3},   {238, 137, 59, 8, 13, -2, 2, 3},
    {239, 145, 59, 8, 13, -1, 2, 3},   {240, 153, 59, 10, 13, -1, 2, 8},
    {241, 163, 59, 10, 13, -1, 2, 8},  {242, 173, 59, 10, 13, -1, 2, 8},
    {243, 183, 59, 10, 13, -1, 2, 8},  {244, 193, 59, 10, 13, -1, 2, 8},
    {245, 203, 59, 10, 13, -1, 2, 8},  {246, 213, 59, 10, 13, -1, 2, 8},
    {248, 47, 72, 10, 12, -1, 4, 8},   {249, 223, 59, 10, 13, -1, 2, 8},
    {250, 233, 59, 10, 13, -1, 2, 8},  {251, 243, 59, 10, 13, -1, 2, 8},
    {252, 0, 72, 10, 13, -1, 2, 8},    {253, 97, 17, 9, 16, -1, 2, 7},
    {254, 106, 17, 10, 16, -1, 2, 8},  {255, 116, 17, 9, 16, -1, 2, 7},
};

/* first, second, amount */
static const short default_font_kernings[][3] = {
    {70, 46, -2},  {84, 121, -1}, {121, 44, -1}, {86, 58, -1},  {89, 101, -1},
    {89, 46, -2},  {84, 45, -1},  {119, 44, -1}, {89, 59, -1},  {84, 58, -2},
    {87, 46, -1},  {65, 84, -1},  {84, 105, -1}, {86, 97, -1},  {84, 97, -2},
    {76, 87, -1},  {65, 89, -1},  {76, 32, -1},  {76, 121, -1}, {89, 111, -1},
    {121, 46, -1}, {119, 46, -1}, {84, 115, -2}, {76, 84, -1},  {65, 86, -1},
    {86, 65, -1},  {86, 44, -1},  {84, 65, -1},  {84, 99, -2},  {89, 45, -1},
    {84, 44, -2},  {76, 89, -1},  {89, 113, -1}, {89, 58, -1},  {86, 117, -1},
    {80, 65, -1},  {89, 105, -1}, {80, 44, -2},  {89, 118, -1}, {84, 117, -1},
    {89, 97, -1},  {76, 86, -1},  {118, 44, -1}, {86, 101, -1}, {87, 97, -1},
    {86, 46, -1},  {86, 114, -1}, {86, 59, -1},  {84, 101, -2}, {84, 46, -2},
    {32, 65, -1},  {84, 114, -1}, {114, 44, -1}, {84, 59, -2},  {70, 65, -1},
    {80, 46, -2},  {70, 44, -2},  {84, 119, -1}, {89, 65, -1},  {86, 111, -1},
    {89, 44, -2},  {89, 112, -1}, {87, 65, -1},  {118, 46, -1}, {84, 111, -2},
    {87, 44, -1},  {49, 49, -1},  {89, 117, -1}, {114, 46, -1}, {86, 121, -1},
    {65, 87, -1},  {65, 32, -1},  {86, 45, -1},
};

static const char default_font_image[] =
    "iVBORw0KGgoAAAANSUhEUgAAAQAAAACACAMAAADTa0c4AAAC+lBMVEUAAAAAAAD///8AAAD///////8A"
    "AAABAQEAAAAAAAAEBATJycn///8AAAABAQEBAQH///8AAAABAQEAAAD///8AAAD///////8AAAD+/v7/"
    "//8AAAABAQH////39/f///8AAAABAQH29vb///////8CAgIAAAABAQEEBARzc3MAAAD////////////4"
    "+PgBAQH///////////////8AAAD////8/Pz8/Pz////+/v7///8AAAADAwP9/f0AAAD/////////////"
    "///////////9/f3///8GBgbT09P////+/v4BAQH///8AAADp6enl5eUBAQEHBwf////////////+/v7/"
    "///u7u5BQUH5+fl5eXmvr68AAADj4+PLy8v29vb////l5eX///+3t7cJCQkAAAD////FxcV+fn4iIiL+"
    "/v5lZWVtbW3////Z2dmEhIQxMTEvLy/5+fne3t709PTw8PCpqanl5eXy8vL////////5+fn9/f37+/v/"
    "//+SkpIBAQHR0dHCwsJlZWX///9aWlpLS0s6OjokJCT6+vr4+PiBgYETExP29vb///8yMjKnp6ehoaHs"
    "7Ozj4+N3d3fp6en////8/PxOTk5ERETNzc2Pj4////9AQEDs7Oz19fWZmZn///8eHh4RERFWVlbCwsK9"
    "vb2Hh4cNDQ3BwcHc3Nza2trs7Oz29vbu7u47OzuKioqgoKDw8PDc3Nz7+/t5eXlsbGz5+fnx8fEpKSl5"
    "eXkTExN6enobGxvu7u6ioqJ7e3s+Pj7Y2NiMjIwsLCyGhobY2NihoaEVFRXDw8PU1NS5ubmcnJyzs7Oq"
    "qqqampqKiorh4eE0NDT4+Pji4uK8vLzm5uZoaGgpKSlgYGDd3d2wsLCHh4dpaWlZWVns7Oytra3U1NTL"
    "y8va2tpSUlLk5OQnJyfNzc0+Pj60tLQjIyMeHh7v7++rq6sXFxfv7+/Gxsbt7e3Nzc1OTk6ysrK8vLzx"
    "8fGLi4tmZmbAwMA2Njafn59gYGD///83IZWBAAAA/XRSTlMAmcME/F+HOV5XB8zgLGsm85M1dw8xIPiL"
    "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"
    "AABJRU5ErkJggg==";

static zx_value default_font_row(zx_value text, const char *const *names,
                                 const short *row, int count) {
  for (int i = 0; i < count; i++) {
    text = zxv_concat(zxv_concat(text, zxv_string(names[i])),
                      zxv_to_string(zxv_number(row[i])));
  }
  return text;
}

static zx_value default_font_text(void) {
  static const char *const glyph[] = {
      "char id=", " x=",       " y=",       " width=",
      " height=", " xoffset=", " yoffset=", " xadvance="};
  static const char *const pair[] = {"kerning first=", " second=", " amount="};
  zx_value text = zxv_string(default_font_head);
  for (int i = 0; i < u_count(default_font_glyphs); i++) {
    text = zxv_concat(default_font_row(text, glyph, default_font_glyphs[i], 8),
                      zxv_string(" page=0 chnl=0 \n"));
  }
  text = zxv_concat(text, zxv_string("kernings count=73\n"));
  for (int i = 0; i < u_count(default_font_kernings); i++) {
    text = zxv_concat(default_font_row(text, pair, default_font_kernings[i], 3),
                      zxv_string("\n"));
  }
  return text;
}

static int default_font_bits(int c) {
  return c == '+'   ? 62
         : c == '/' ? 63
         : c <= '9' ? c - '0' + 52
         : c <= 'Z' ? c - 'A'
                    : c - 'a' + 26;
}

static zx_value default_font_picture(void) {
  int count = sizeof default_font_image - 1, size = 0, bits = 0, held = 0;
  unsigned short *units = file_units(count);
  for (int i = 0; i < count && default_font_image[i] != '='; i++) {
    bits = (bits & 0xffff) << 6 | default_font_bits(default_font_image[i]);
    held += 6;
    if (held >= 8) {
      held -= 8;
      units[size++] = bits >> held & 255;
    }
  }
  return file_take_units(units, size);
}

/* The only files that a program finds without a folder. */
static zx_value default_font_file(zx_value path) {
  return u_is(path, FONT_FILES ".fnt")   ? default_font_text()
         : u_is(path, FONT_FILES ".png") ? default_font_picture()
                                         : zxv_null();
}
#endif
