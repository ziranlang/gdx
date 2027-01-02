#ifndef GDX_GL_PROFILE_H
#define GDX_GL_PROFILE_H

/* Intercept a caller-supplied GL implementation. Overloads have the same
 * bookkeeping and pass the complete argument list through unchanged. */
enum {
  GL_NORMAL,
  GL_DEBUG_CALLBACK,
  GL_READ_ERROR,
  GL_TEXTURE_BIND,
  GL_SHADER_SWITCH,
  GL_DRAW
};

static const struct {
  const char *name;
  int level, action, vertices;
} gl_methods[] = {
    {"glActiveTexture", 20, GL_NORMAL, -1},
    {"glAttachShader", 20, GL_NORMAL, -1},
    {"glBindAttribLocation", 20, GL_NORMAL, -1},
    {"glBindBuffer", 20, GL_NORMAL, -1},
    {"glBindFramebuffer", 20, GL_NORMAL, -1},
    {"glBindRenderbuffer", 20, GL_NORMAL, -1},
    {"glBindTexture", 20, GL_TEXTURE_BIND, -1},
    {"glBlendColor", 20, GL_NORMAL, -1},
    {"glBlendEquation", 20, GL_NORMAL, -1},
    {"glBlendEquationSeparate", 20, GL_NORMAL, -1},
    {"glBlendFunc", 20, GL_NORMAL, -1},
    {"glBlendFuncSeparate", 20, GL_NORMAL, -1},
    {"glBufferData", 20, GL_NORMAL, -1},
    {"glBufferSubData", 20, GL_NORMAL, -1},
    {"glCheckFramebufferStatus", 20, GL_NORMAL, -1},
    {"glClear", 20, GL_NORMAL, -1},
    {"glClearColor", 20, GL_NORMAL, -1},
    {"glClearDepthf", 20, GL_NORMAL, -1},
    {"glClearStencil", 20, GL_NORMAL, -1},
    {"glColorMask", 20, GL_NORMAL, -1},
    {"glCompileShader", 20, GL_NORMAL, -1},
    {"glCompressedTexImage2D", 20, GL_NORMAL, -1},
    {"glCompressedTexSubImage2D", 20, GL_NORMAL, -1},
    {"glCopyTexImage2D", 20, GL_NORMAL, -1},
    {"glCopyTexSubImage2D", 20, GL_NORMAL, -1},
    {"glCreateProgram", 20, GL_NORMAL, -1},
    {"glCreateShader", 20, GL_NORMAL, -1},
    {"glCullFace", 20, GL_NORMAL, -1},
    {"glDeleteBuffer", 20, GL_NORMAL, -1},
    {"glDeleteBuffers", 20, GL_NORMAL, -1},
    {"glDeleteFramebuffer", 20, GL_NORMAL, -1},
    {"glDeleteFramebuffers", 20, GL_NORMAL, -1},
    {"glDeleteProgram", 20, GL_NORMAL, -1},
    {"glDeleteRenderbuffer", 20, GL_NORMAL, -1},
    {"glDeleteRenderbuffers", 20, GL_NORMAL, -1},
    {"glDeleteShader", 20, GL_NORMAL, -1},
    {"glDeleteTexture", 20, GL_NORMAL, -1},
    {"glDeleteTextures", 20, GL_NORMAL, -1},
    {"glDepthFunc", 20, GL_NORMAL, -1},
    {"glDepthMask", 20, GL_NORMAL, -1},
    {"glDepthRangef", 20, GL_NORMAL, -1},
    {"glDetachShader", 20, GL_NORMAL, -1},
    {"glDisable", 20, GL_NORMAL, -1},
    {"glDisableVertexAttribArray", 20, GL_NORMAL, -1},
    {"glDrawArrays", 20, GL_DRAW, 2},
    {"glDrawElements", 20, GL_DRAW, 1},
    {"glEnable", 20, GL_NORMAL, -1},
    {"glEnableVertexAttribArray", 20, GL_NORMAL, -1},
    {"glFinish", 20, GL_NORMAL, -1},
    {"glFlush", 20, GL_NORMAL, -1},
    {"glFramebufferRenderbuffer", 20, GL_NORMAL, -1},
    {"glFramebufferTexture2D", 20, GL_NORMAL, -1},
    {"glFrontFace", 20, GL_NORMAL, -1},
    {"glGenBuffer", 20, GL_NORMAL, -1},
    {"glGenBuffers", 20, GL_NORMAL, -1},
    {"glGenFramebuffer", 20, GL_NORMAL, -1},
    {"glGenFramebuffers", 20, GL_NORMAL, -1},
    {"glGenRenderbuffer", 20, GL_NORMAL, -1},
    {"glGenRenderbuffers", 20, GL_NORMAL, -1},
    {"glGenTexture", 20, GL_NORMAL, -1},
    {"glGenTextures", 20, GL_NORMAL, -1},
    {"glGenerateMipmap", 20, GL_NORMAL, -1},
    {"glGetActiveAttrib", 20, GL_NORMAL, -1},
    {"glGetActiveUniform", 20, GL_NORMAL, -1},
    {"glGetAttachedShaders", 20, GL_NORMAL, -1},
    {"glGetAttribLocation", 20, GL_NORMAL, -1},
    {"glGetBooleanv", 20, GL_NORMAL, -1},
    {"glGetBufferParameteriv", 20, GL_NORMAL, -1},
    {"glGetError", 20, GL_READ_ERROR, -1},
    {"glGetFloatv", 20, GL_NORMAL, -1},
    {"glGetFramebufferAttachmentParameteriv", 20, GL_NORMAL, -1},
    {"glGetIntegerv", 20, GL_NORMAL, -1},
    {"glGetProgramInfoLog", 20, GL_NORMAL, -1},
    {"glGetProgramiv", 20, GL_NORMAL, -1},
    {"glGetRenderbufferParameteriv", 20, GL_NORMAL, -1},
    {"glGetShaderInfoLog", 20, GL_NORMAL, -1},
    {"glGetShaderPrecisionFormat", 20, GL_NORMAL, -1},
    {"glGetShaderiv", 20, GL_NORMAL, -1},
    {"glGetString", 20, GL_NORMAL, -1},
    {"glGetTexParameterfv", 20, GL_NORMAL, -1},
    {"glGetTexParameteriv", 20, GL_NORMAL, -1},
    {"glGetUniformLocation", 20, GL_NORMAL, -1},
    {"glGetUniformfv", 20, GL_NORMAL, -1},
    {"glGetUniformiv", 20, GL_NORMAL, -1},
    {"glGetVertexAttribPointerv", 20, GL_NORMAL, -1},
    {"glGetVertexAttribfv", 20, GL_NORMAL, -1},
    {"glGetVertexAttribiv", 20, GL_NORMAL, -1},
    {"glHint", 20, GL_NORMAL, -1},
    {"glIsBuffer", 20, GL_NORMAL, -1},
    {"glIsEnabled", 20, GL_NORMAL, -1},
    {"glIsFramebuffer", 20, GL_NORMAL, -1},
    {"glIsProgram", 20, GL_NORMAL, -1},
    {"glIsRenderbuffer", 20, GL_NORMAL, -1},
    {"glIsShader", 20, GL_NORMAL, -1},
    {"glIsTexture", 20, GL_NORMAL, -1},
    {"glLineWidth", 20, GL_NORMAL, -1},
    {"glLinkProgram", 20, GL_NORMAL, -1},
    {"glPixelStorei", 20, GL_NORMAL, -1},
    {"glPolygonOffset", 20, GL_NORMAL, -1},
    {"glReadPixels", 20, GL_NORMAL, -1},
    {"glReleaseShaderCompiler", 20, GL_NORMAL, -1},
    {"glRenderbufferStorage", 20, GL_NORMAL, -1},
    {"glSampleCoverage", 20, GL_NORMAL, -1},
    {"glScissor", 20, GL_NORMAL, -1},
    {"glShaderBinary", 20, GL_NORMAL, -1},
    {"glShaderSource", 20, GL_NORMAL, -1},
    {"glStencilFunc", 20, GL_NORMAL, -1},
    {"glStencilFuncSeparate", 20, GL_NORMAL, -1},
    {"glStencilMask", 20, GL_NORMAL, -1},
    {"glStencilMaskSeparate", 20, GL_NORMAL, -1},
    {"glStencilOp", 20, GL_NORMAL, -1},
    {"glStencilOpSeparate", 20, GL_NORMAL, -1},
    {"glTexImage2D", 20, GL_NORMAL, -1},
    {"glTexParameterf", 20, GL_NORMAL, -1},
    {"glTexParameterfv", 20, GL_NORMAL, -1},
    {"glTexParameteri", 20, GL_NORMAL, -1},
    {"glTexParameteriv", 20, GL_NORMAL, -1},
    {"glTexSubImage2D", 20, GL_NORMAL, -1},
    {"glUniform1f", 20, GL_NORMAL, -1},
    {"glUniform1fv", 20, GL_NORMAL, -1},
    {"glUniform1i", 20, GL_NORMAL, -1},
    {"glUniform1iv", 20, GL_NORMAL, -1},
    {"glUniform2f", 20, GL_NORMAL, -1},
    {"glUniform2fv", 20, GL_NORMAL, -1},
    {"glUniform2i", 20, GL_NORMAL, -1},
    {"glUniform2iv", 20, GL_NORMAL, -1},
    {"glUniform3f", 20, GL_NORMAL, -1},
    {"glUniform3fv", 20, GL_NORMAL, -1},
    {"glUniform3i", 20, GL_NORMAL, -1},
    {"glUniform3iv", 20, GL_NORMAL, -1},
    {"glUniform4f", 20, GL_NORMAL, -1},
    {"glUniform4fv", 20, GL_NORMAL, -1},
    {"glUniform4i", 20, GL_NORMAL, -1},
    {"glUniform4iv", 20, GL_NORMAL, -1},
    {"glUniformMatrix2fv", 20, GL_NORMAL, -1},
    {"glUniformMatrix3fv", 20, GL_NORMAL, -1},
    {"glUniformMatrix4fv", 20, GL_NORMAL, -1},
    {"glUseProgram", 20, GL_SHADER_SWITCH, -1},
    {"glValidateProgram", 20, GL_NORMAL, -1},
    {"glVertexAttrib1f", 20, GL_NORMAL, -1},
    {"glVertexAttrib1fv", 20, GL_NORMAL, -1},
    {"glVertexAttrib2f", 20, GL_NORMAL, -1},
    {"glVertexAttrib2fv", 20, GL_NORMAL, -1},
    {"glVertexAttrib3f", 20, GL_NORMAL, -1},
    {"glVertexAttrib3fv", 20, GL_NORMAL, -1},
    {"glVertexAttrib4f", 20, GL_NORMAL, -1},
    {"glVertexAttrib4fv", 20, GL_NORMAL, -1},
    {"glVertexAttribPointer", 20, GL_NORMAL, -1},
    {"glViewport", 20, GL_NORMAL, -1},
    {"glBeginQuery", 30, GL_NORMAL, -1},
    {"glBeginTransformFeedback", 30, GL_NORMAL, -1},
    {"glBindBufferBase", 30, GL_NORMAL, -1},
    {"glBindBufferRange", 30, GL_NORMAL, -1},
    {"glBindSampler", 30, GL_NORMAL, -1},
    {"glBindTransformFeedback", 30, GL_NORMAL, -1},
    {"glBindVertexArray", 30, GL_NORMAL, -1},
    {"glBlitFramebuffer", 30, GL_NORMAL, -1},
    {"glClearBufferfi", 30, GL_NORMAL, -1},
    {"glClearBufferfv", 30, GL_NORMAL, -1},
    {"glClearBufferiv", 30, GL_NORMAL, -1},
    {"glClearBufferuiv", 30, GL_NORMAL, -1},
    {"glCopyBufferSubData", 30, GL_NORMAL, -1},
    {"glCopyTexSubImage3D", 30, GL_NORMAL, -1},
    {"glDeleteQueries", 30, GL_NORMAL, -1},
    {"glDeleteSamplers", 30, GL_NORMAL, -1},
    {"glDeleteTransformFeedbacks", 30, GL_NORMAL, -1},
    {"glDeleteVertexArrays", 30, GL_NORMAL, -1},
    {"glDrawArraysInstanced", 30, GL_DRAW, 2},
    {"glDrawBuffers", 30, GL_DRAW, -1},
    {"glDrawElementsInstanced", 30, GL_DRAW, 1},
    {"glDrawRangeElements", 30, GL_DRAW, 3},
    {"glEndQuery", 30, GL_NORMAL, -1},
    {"glEndTransformFeedback", 30, GL_NORMAL, -1},
    {"glFlushMappedBufferRange", 30, GL_NORMAL, -1},
    {"glFramebufferTextureLayer", 30, GL_NORMAL, -1},
    {"glGenQueries", 30, GL_NORMAL, -1},
    {"glGenSamplers", 30, GL_NORMAL, -1},
    {"glGenTransformFeedbacks", 30, GL_NORMAL, -1},
    {"glGenVertexArrays", 30, GL_NORMAL, -1},
    {"glGetActiveUniformBlockName", 30, GL_NORMAL, -1},
    {"glGetActiveUniformBlockiv", 30, GL_NORMAL, -1},
    {"glGetActiveUniformsiv", 30, GL_NORMAL, -1},
    {"glGetBufferParameteri64v", 30, GL_NORMAL, -1},
    {"glGetBufferPointerv", 30, GL_NORMAL, -1},
    {"glGetFragDataLocation", 30, GL_NORMAL, -1},
    {"glGetInteger64v", 30, GL_NORMAL, -1},
    {"glGetQueryObjectuiv", 30, GL_NORMAL, -1},
    {"glGetQueryiv", 30, GL_NORMAL, -1},
    {"glGetSamplerParameterfv", 30, GL_NORMAL, -1},
    {"glGetSamplerParameteriv", 30, GL_NORMAL, -1},
    {"glGetStringi", 30, GL_NORMAL, -1},
    {"glGetUniformBlockIndex", 30, GL_NORMAL, -1},
    {"glGetUniformIndices", 30, GL_NORMAL, -1},
    {"glGetUniformuiv", 30, GL_NORMAL, -1},
    {"glGetVertexAttribIiv", 30, GL_NORMAL, -1},
    {"glGetVertexAttribIuiv", 30, GL_NORMAL, -1},
    {"glInvalidateFramebuffer", 30, GL_NORMAL, -1},
    {"glInvalidateSubFramebuffer", 30, GL_NORMAL, -1},
    {"glIsQuery", 30, GL_NORMAL, -1},
    {"glIsSampler", 30, GL_NORMAL, -1},
    {"glIsTransformFeedback", 30, GL_NORMAL, -1},
    {"glIsVertexArray", 30, GL_NORMAL, -1},
    {"glMapBufferRange", 30, GL_NORMAL, -1},
    {"glPauseTransformFeedback", 30, GL_NORMAL, -1},
    {"glProgramParameteri", 30, GL_NORMAL, -1},
    {"glReadBuffer", 30, GL_NORMAL, -1},
    {"glRenderbufferStorageMultisample", 30, GL_NORMAL, -1},
    {"glResumeTransformFeedback", 30, GL_NORMAL, -1},
    {"glSamplerParameterf", 30, GL_NORMAL, -1},
    {"glSamplerParameterfv", 30, GL_NORMAL, -1},
    {"glSamplerParameteri", 30, GL_NORMAL, -1},
    {"glSamplerParameteriv", 30, GL_NORMAL, -1},
    {"glTexImage3D", 30, GL_NORMAL, -1},
    {"glTexSubImage3D", 30, GL_NORMAL, -1},
    {"glTransformFeedbackVaryings", 30, GL_NORMAL, -1},
    {"glUniform1uiv", 30, GL_NORMAL, -1},
    {"glUniform3uiv", 30, GL_NORMAL, -1},
    {"glUniform4uiv", 30, GL_NORMAL, -1},
    {"glUniformBlockBinding", 30, GL_NORMAL, -1},
    {"glUniformMatrix2x3fv", 30, GL_NORMAL, -1},
    {"glUniformMatrix2x4fv", 30, GL_NORMAL, -1},
    {"glUniformMatrix3x2fv", 30, GL_NORMAL, -1},
    {"glUniformMatrix3x4fv", 30, GL_NORMAL, -1},
    {"glUniformMatrix4x2fv", 30, GL_NORMAL, -1},
    {"glUniformMatrix4x3fv", 30, GL_NORMAL, -1},
    {"glUnmapBuffer", 30, GL_NORMAL, -1},
    {"glVertexAttribDivisor", 30, GL_NORMAL, -1},
    {"glVertexAttribI4i", 30, GL_NORMAL, -1},
    {"glVertexAttribI4ui", 30, GL_NORMAL, -1},
    {"glVertexAttribIPointer", 30, GL_NORMAL, -1},
    {"glActiveShaderProgram", 31, GL_NORMAL, -1},
    {"glBindImageTexture", 31, GL_NORMAL, -1},
    {"glBindProgramPipeline", 31, GL_NORMAL, -1},
    {"glBindVertexBuffer", 31, GL_NORMAL, -1},
    {"glCreateShaderProgramv", 31, GL_NORMAL, -1},
    {"glDeleteProgramPipelines", 31, GL_NORMAL, -1},
    {"glDispatchCompute", 31, GL_NORMAL, -1},
    {"glDispatchComputeIndirect", 31, GL_NORMAL, -1},
    {"glDrawArraysIndirect", 31, GL_DRAW, -1},
    {"glDrawElementsIndirect", 31, GL_DRAW, -1},
    {"glFramebufferParameteri", 31, GL_NORMAL, -1},
    {"glGenProgramPipelines", 31, GL_NORMAL, -1},
    {"glGetBooleani_v", 31, GL_NORMAL, -1},
    {"glGetFramebufferParameteriv", 31, GL_NORMAL, -1},
    {"glGetMultisamplefv", 31, GL_NORMAL, -1},
    {"glGetProgramInterfaceiv", 31, GL_NORMAL, -1},
    {"glGetProgramPipelineInfoLog", 31, GL_NORMAL, -1},
    {"glGetProgramPipelineiv", 31, GL_NORMAL, -1},
    {"glGetProgramResourceIndex", 31, GL_NORMAL, -1},
    {"glGetProgramResourceLocation", 31, GL_NORMAL, -1},
    {"glGetProgramResourceName", 31, GL_NORMAL, -1},
    {"glGetProgramResourceiv", 31, GL_NORMAL, -1},
    {"glGetTexLevelParameterfv", 31, GL_NORMAL, -1},
    {"glGetTexLevelParameteriv", 31, GL_NORMAL, -1},
    {"glIsProgramPipeline", 31, GL_NORMAL, -1},
    {"glMemoryBarrier", 31, GL_NORMAL, -1},
    {"glMemoryBarrierByRegion", 31, GL_NORMAL, -1},
    {"glProgramUniform1f", 31, GL_NORMAL, -1},
    {"glProgramUniform1fv", 31, GL_NORMAL, -1},
    {"glProgramUniform1i", 31, GL_NORMAL, -1},
    {"glProgramUniform1iv", 31, GL_NORMAL, -1},
    {"glProgramUniform1ui", 31, GL_NORMAL, -1},
    {"glProgramUniform1uiv", 31, GL_NORMAL, -1},
    {"glProgramUniform2f", 31, GL_NORMAL, -1},
    {"glProgramUniform2fv", 31, GL_NORMAL, -1},
    {"glProgramUniform2i", 31, GL_NORMAL, -1},
    {"glProgramUniform2iv", 31, GL_NORMAL, -1},
    {"glProgramUniform2ui", 31, GL_NORMAL, -1},
    {"glProgramUniform2uiv", 31, GL_NORMAL, -1},
    {"glProgramUniform3f", 31, GL_NORMAL, -1},
    {"glProgramUniform3fv", 31, GL_NORMAL, -1},
    {"glProgramUniform3i", 31, GL_NORMAL, -1},
    {"glProgramUniform3iv", 31, GL_NORMAL, -1},
    {"glProgramUniform3ui", 31, GL_NORMAL, -1},
    {"glProgramUniform3uiv", 31, GL_NORMAL, -1},
    {"glProgramUniform4f", 31, GL_NORMAL, -1},
    {"glProgramUniform4fv", 31, GL_NORMAL, -1},
    {"glProgramUniform4i", 31, GL_NORMAL, -1},
    {"glProgramUniform4iv", 31, GL_NORMAL, -1},
    {"glProgramUniform4ui", 31, GL_NORMAL, -1},
    {"glProgramUniform4uiv", 31, GL_NORMAL, -1},
    {"glProgramUniformMatrix2fv", 31, GL_NORMAL, -1},
    {"glProgramUniformMatrix2x3fv", 31, GL_NORMAL, -1},
    {"glProgramUniformMatrix2x4fv", 31, GL_NORMAL, -1},
    {"glProgramUniformMatrix3fv", 31, GL_NORMAL, -1},
    {"glProgramUniformMatrix3x2fv", 31, GL_NORMAL, -1},
    {"glProgramUniformMatrix3x4fv", 31, GL_NORMAL, -1},
    {"glProgramUniformMatrix4fv", 31, GL_NORMAL, -1},
    {"glProgramUniformMatrix4x2fv", 31, GL_NORMAL, -1},
    {"glProgramUniformMatrix4x3fv", 31, GL_NORMAL, -1},
    {"glSampleMaski", 31, GL_NORMAL, -1},
    {"glTexStorage2DMultisample", 31, GL_NORMAL, -1},
    {"glUseProgramStages", 31, GL_NORMAL, -1},
    {"glValidateProgramPipeline", 31, GL_NORMAL, -1},
    {"glVertexAttribBinding", 31, GL_NORMAL, -1},
    {"glVertexAttribFormat", 31, GL_NORMAL, -1},
    {"glVertexAttribIFormat", 31, GL_NORMAL, -1},
    {"glVertexBindingDivisor", 31, GL_NORMAL, -1},
    {"glBlendBarrier", 32, GL_NORMAL, -1},
    {"glBlendEquationSeparatei", 32, GL_NORMAL, -1},
    {"glBlendEquationi", 32, GL_NORMAL, -1},
    {"glBlendFuncSeparatei", 32, GL_NORMAL, -1},
    {"glBlendFunci", 32, GL_NORMAL, -1},
    {"glColorMaski", 32, GL_NORMAL, -1},
    {"glCopyImageSubData", 32, GL_NORMAL, -1},
    {"glDebugMessageCallback", 32, GL_DEBUG_CALLBACK, -1},
    {"glDebugMessageControl", 32, GL_NORMAL, -1},
    {"glDebugMessageInsert", 32, GL_NORMAL, -1},
    {"glDisablei", 32, GL_NORMAL, -1},
    {"glDrawElementsBaseVertex", 32, GL_DRAW, 1},
    {"glDrawElementsInstancedBaseVertex", 32, GL_DRAW, 1},
    {"glDrawRangeElementsBaseVertex", 32, GL_DRAW, 3},
    {"glEnablei", 32, GL_NORMAL, -1},
    {"glFramebufferTexture", 32, GL_NORMAL, -1},
    {"glGetDebugMessageLog", 32, GL_NORMAL, -1},
    {"glGetGraphicsResetStatus", 32, GL_NORMAL, -1},
    {"glGetObjectLabel", 32, GL_NORMAL, -1},
    {"glGetPointerv", 32, GL_NORMAL, -1},
    {"glGetSamplerParameterIiv", 32, GL_NORMAL, -1},
    {"glGetSamplerParameterIuiv", 32, GL_NORMAL, -1},
    {"glGetTexParameterIiv", 32, GL_NORMAL, -1},
    {"glGetTexParameterIuiv", 32, GL_NORMAL, -1},
    {"glGetnUniformfv", 32, GL_NORMAL, -1},
    {"glGetnUniformiv", 32, GL_NORMAL, -1},
    {"glGetnUniformuiv", 32, GL_NORMAL, -1},
    {"glIsEnabledi", 32, GL_NORMAL, -1},
    {"glMinSampleShading", 32, GL_NORMAL, -1},
    {"glObjectLabel", 32, GL_NORMAL, -1},
    {"glPatchParameteri", 32, GL_NORMAL, -1},
    {"glPopDebugGroup", 32, GL_NORMAL, -1},
    {"glPushDebugGroup", 32, GL_NORMAL, -1},
    {"glReadnPixels", 32, GL_NORMAL, -1},
    {"glSamplerParameterIiv", 32, GL_NORMAL, -1},
    {"glSamplerParameterIuiv", 32, GL_NORMAL, -1},
    {"glTexBuffer", 32, GL_NORMAL, -1},
    {"glTexBufferRange", 32, GL_NORMAL, -1},
    {"glTexParameterIiv", 32, GL_NORMAL, -1},
    {"glTexParameterIuiv", 32, GL_NORMAL, -1},
    {"glTexStorage3DMultisample", 32, GL_NORMAL, -1},
};

static zx_value gl_error_name(zx_value context, zx_value args) {
  switch (u_int(args, 0)) {
  case 1280:
    return zxv_string("GL_INVALID_ENUM");
  case 1281:
    return zxv_string("GL_INVALID_VALUE");
  case 1282:
    return zxv_string("GL_INVALID_OPERATION");
  case 1285:
    return zxv_string("GL_OUT_OF_MEMORY");
  case 1286:
    return zxv_string("GL_INVALID_FRAMEBUFFER_OPERATION");
  default:
    return zxv_concat(zxv_string("number "), zxv_to_string(u_at(args, 0)));
  }
}

static const char *gl_stats[] = {"calls", "textureBindings", "drawCalls",
                                 "shaderSwitches", "vertexCount"};

static const char *gl_getters[] = {"getCalls",       "getTextureBindings",
                                   "getDrawCalls",   "getShaderSwitches",
                                   "getVertexCount", "reset"};

static zx_value gl_stat(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int index = u_int(binding, 1);
  if (index < 5) {
    return u_get(self, gl_stats[index]);
  }
  for (int i = 0; i < 4; i++) {
    u_number(self, gl_stats[i], 0);
  }
  return zxv_method0(u_get(self, "vertexCount"), "reset");
}

static void gl_increment(zx_value self, int index) {
  const char *key = gl_stats[index];
  u_number(self, key, u_num(self, key) + 1);
}

static zx_value gl_forward(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0), driver = u_get(self, "driver");
  int i = u_int(binding, 1);
  int action = gl_methods[i].action, vertex = gl_methods[i].vertices;
  if (vertex >= 0) {
    zxv_method1(u_get(self, "vertexCount"), "put", u_at(args, vertex));
  }
  if (action == GL_TEXTURE_BIND) {
    gl_increment(self, 1);
  }
  if (action == GL_DRAW) {
    gl_increment(self, 2);
  }
  if (action == GL_SHADER_SWITCH) {
    gl_increment(self, 3);
  }
  gl_increment(self, 0);
  zx_value result = zxv_call_receiver(u_get(driver, gl_methods[i].name), driver, args);
  /* GL32Interceptor in 1.14.2 explicitly calls check twice after registering a
   * callback. */
  int checks = action == GL_READ_ERROR ? 0 : action == GL_DEBUG_CALLBACK ? 2 : 1;
  for (int pass = 0; pass < checks; pass++) {
    for (;;) {
      zx_value code = zxv_method0(driver, "glGetError");
      if (!zxv_truth(code)) {
        break;
      }
      zx_value profiler = u_get(self, "profiler");
      if (u_is_null(profiler)) {
        zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
        return zxv_undefined();
      }
      zx_value listener = zxv_method0(profiler, "getListener");
      if (u_is_null(listener)) {
        zxv_throw(zxv_record("name", zxv_string("NullPointerException")));
        return zxv_undefined();
      }
      if (zxv_equal(listener, u_get(profiler, "defaultListener"))) {
        zxv_method2(listener, "onError", code, zxv_string(gl_methods[i].name));
      } else {
        zxv_method1(listener, "onError", code);
      }
    }
  }
  return result;
}

static void gl_classes(zx_value methods, int top) {
  static const char
      *classes[] = {"com.badlogic.gdx.graphics.profiling.GL20Interceptor",
                    "com.badlogic.gdx.graphics.profiling.GL30Interceptor",
                    "com.badlogic.gdx.graphics.profiling.GL31Interceptor",
                    "com.badlogic.gdx.graphics.profiling.GL32Interceptor"},
      *calls[] = {"com.badlogic.gdx.graphics.GL20", "com.badlogic.gdx.graphics.GL30",
                  "com.badlogic.gdx.graphics.GL31", "com.badlogic.gdx.graphics.GL32"};
  for (int i = 0; i <= top; i++) {
    gdx_implement(methods, calls[i]);
    if (i) {
      gdx_implement(methods, classes[i]);
    }
  }
  gdx_identify(methods, classes[top]);
}

static zx_value gl_profile_new(zx_value level, zx_value args) {
  zx_value self = zxv_record("driver", u_at(args, 1), "profiler", u_at(args, 0));
  u_set(self, "vertexCount",
        zxv_call1(zxv_import("./math.c", "FloatCounter"), zxv_number(0)));
  for (int i = 0; i < 4; i++) {
    u_number(self, gl_stats[i], 0);
  }
  zx_value methods;
  int version = zxv_as_number(level), top = version == 20 ? 0 : version - 29;
  if (gdx_class(self, "gl_profile", top, &methods)) {
    for (int i = 0; i < u_count(gl_getters); i++) {
      gdx_share(methods, gl_getters[i], gl_stat, i, 0);
    }
    gdx_implement(methods, "com.badlogic.gdx.graphics.profiling.GLInterceptor");
    for (int i = 0; i < u_count(gl_methods) && gl_methods[i].level <= version; i++) {
      gdx_share(methods, gl_methods[i].name, gl_forward, i, 0);
    }
    gl_classes(methods, top);
  }
  return self;
}
#endif
