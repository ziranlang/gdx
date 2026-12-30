#ifndef GDX_BATCH_SHADERS_H
#define GDX_BATCH_SHADERS_H

/* The default programs of SpriteBatch and SpriteCache differ in two names. */
static zx_value batch_shader(const char *matrix, int precision) {
  zx_value name = zxv_string(matrix),
           text = zxv_string("attribute vec4 a_position;\nattribute vec4 a_color;\n"
                             "attribute vec2 a_texCoord0;\nuniform mat4 ");
  text = zxv_concat(
      zxv_concat(text, name),
      zxv_string(";\nvarying vec4 v_color;\nvarying vec2 v_texCoords;\n\nvoid main()\n"
                 "{\n   v_color = a_color;\n   v_color.a = v_color.a * (255.0/254.0);\n"
                 "   v_texCoords = a_texCoord0;\n   gl_Position =  "));
  text = zxv_concat(zxv_concat(text, name), zxv_string(" * a_position;\n}\n"));
  zx_value fragment = zxv_string(
      precision ? "#ifdef GL_ES\n#define LOWP lowp\nprecision mediump float;\n#else\n"
                  "#define LOWP \n#endif\nvarying LOWP vec4 v_color;\n"
                : "#ifdef GL_ES\nprecision mediump float;\n#endif\nvarying vec4 "
                  "v_color;\n");
  fragment = zxv_concat(
      fragment,
      zxv_string(
          "varying vec2 v_texCoords;\nuniform sampler2D u_texture;\nvoid main()\n"
          "{\n  gl_FragColor = v_color * texture2D(u_texture, v_texCoords);\n}"));
  zx_value program =
      zxv_call2(zxv_import("./contracts.c", "ShaderProgram"), text, fragment);
  if (!zxv_truth(zxv_method0(program, "isCompiled"))) {
    shape_error("IllegalArgumentException",
                zxv_concat(zxv_string("Error compiling shader: "),
                           zxv_method0(program, "getLog")));
  }
  return program;
}
#endif
