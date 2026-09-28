#ifndef GL_H
#define GL_H

/* Minimal OpenGL 3.3 core loader, only covers what gltris uses */

#include <stddef.h>
#include <stdint.h>

#ifdef _WIN32
#define GLAPIENTRY __stdcall
#else
#define GLAPIENTRY
#endif

typedef unsigned int	GLenum;
typedef unsigned int	GLuint;
typedef int		GLint;
typedef int		GLsizei;
typedef unsigned int	GLbitfield;
typedef unsigned char	GLboolean;
typedef unsigned char	GLubyte;
typedef float		GLfloat;
typedef char		GLchar;
typedef ptrdiff_t	GLsizeiptr;
typedef ptrdiff_t	GLintptr;

#define GL_FALSE		0
#define GL_TRUE			1
#define GL_TRIANGLES		0x0004
#define GL_SRC_ALPHA		0x0302
#define GL_ONE_MINUS_SRC_ALPHA	0x0303
#define GL_DEPTH_TEST		0x0B71
#define GL_BLEND		0x0BE2
#define GL_SCISSOR_TEST		0x0C11
#define GL_UNPACK_ALIGNMENT	0x0CF5
#define GL_PACK_ALIGNMENT	0x0D05
#define GL_TEXTURE_2D		0x0DE1
#define GL_UNSIGNED_BYTE	0x1401
#define GL_FLOAT		0x1406
#define GL_RED			0x1903
#define GL_RGBA			0x1908
#define GL_VERSION		0x1F02
#define GL_LINEAR		0x2601
#define GL_TEXTURE_MAG_FILTER	0x2800
#define GL_TEXTURE_MIN_FILTER	0x2801
#define GL_TEXTURE_WRAP_S	0x2802
#define GL_TEXTURE_WRAP_T	0x2803
#define GL_COLOR_BUFFER_BIT	0x4000
#define GL_CLAMP_TO_EDGE	0x812F
#define GL_R8			0x8229
#define GL_TEXTURE0		0x84C0
#define GL_ARRAY_BUFFER		0x8892
#define GL_STREAM_DRAW		0x88E0
#define GL_FRAGMENT_SHADER	0x8B30
#define GL_VERTEX_SHADER	0x8B31
#define GL_COMPILE_STATUS	0x8B81
#define GL_LINK_STATUS		0x8B82

/* X-macro list of every function we load: return type, name, arguments */
#define GLTRIS_GL_FUNCS \
  X(void,	  glClearColor,		  (GLfloat, GLfloat, GLfloat, GLfloat)) \
  X(void,	  glClear,		  (GLbitfield)) \
  X(void,	  glViewport,		  (GLint, GLint, GLsizei, GLsizei)) \
  X(void,	  glScissor,		  (GLint, GLint, GLsizei, GLsizei)) \
  X(void,	  glEnable,		  (GLenum)) \
  X(void,	  glDisable,		  (GLenum)) \
  X(void,	  glBlendFunc,		  (GLenum, GLenum)) \
  X(void,	  glPixelStorei,	  (GLenum, GLint)) \
  X(const GLubyte*, glGetString,	  (GLenum)) \
  X(void,	  glGenTextures,	  (GLsizei, GLuint*)) \
  X(void,	  glDeleteTextures,	  (GLsizei, const GLuint*)) \
  X(void,	  glBindTexture,	  (GLenum, GLuint)) \
  X(void,	  glActiveTexture,	  (GLenum)) \
  X(void,	  glTexParameteri,	  (GLenum, GLenum, GLint)) \
  X(void,	  glTexImage2D,		  (GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*)) \
  X(GLuint,	  glCreateShader,	  (GLenum)) \
  X(void,	  glShaderSource,	  (GLuint, GLsizei, const GLchar* const*, const GLint*)) \
  X(void,	  glCompileShader,	  (GLuint)) \
  X(void,	  glGetShaderiv,	  (GLuint, GLenum, GLint*)) \
  X(void,	  glGetShaderInfoLog,	  (GLuint, GLsizei, GLsizei*, GLchar*)) \
  X(void,	  glDeleteShader,	  (GLuint)) \
  X(GLuint,	  glCreateProgram,	  (void)) \
  X(void,	  glAttachShader,	  (GLuint, GLuint)) \
  X(void,	  glBindAttribLocation,	  (GLuint, GLuint, const GLchar*)) \
  X(void,	  glLinkProgram,	  (GLuint)) \
  X(void,	  glGetProgramiv,	  (GLuint, GLenum, GLint*)) \
  X(void,	  glGetProgramInfoLog,	  (GLuint, GLsizei, GLsizei*, GLchar*)) \
  X(void,	  glUseProgram,		  (GLuint)) \
  X(void,	  glDeleteProgram,	  (GLuint)) \
  X(GLint,	  glGetUniformLocation,	  (GLuint, const GLchar*)) \
  X(void,	  glUniform1i,		  (GLint, GLint)) \
  X(void,	  glUniform2f,		  (GLint, GLfloat, GLfloat)) \
  X(void,	  glGenVertexArrays,	  (GLsizei, GLuint*)) \
  X(void,	  glDeleteVertexArrays,	  (GLsizei, const GLuint*)) \
  X(void,	  glBindVertexArray,	  (GLuint)) \
  X(void,	  glGenBuffers,		  (GLsizei, GLuint*)) \
  X(void,	  glDeleteBuffers,	  (GLsizei, const GLuint*)) \
  X(void,	  glBindBuffer,		  (GLenum, GLuint)) \
  X(void,	  glBufferData,		  (GLenum, GLsizeiptr, const void*, GLenum)) \
  X(void,	  glBufferSubData,	  (GLenum, GLintptr, GLsizeiptr, const void*)) \
  X(void,	  glEnableVertexAttribArray, (GLuint)) \
  X(void,	  glVertexAttribPointer,  (GLuint, GLint, GLenum, GLboolean, GLsizei, const void*)) \
  X(void,	  glDrawArrays,		  (GLenum, GLint, GLsizei)) \
  X(void,	  glReadPixels,		  (GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void*))

/* Declare a pointer for each function, and redirect the normal name to it */
#define X(ret, name, args) \
  typedef ret (GLAPIENTRY *PFN_##name) args; \
  extern PFN_##name gltris_##name;
GLTRIS_GL_FUNCS
#undef X

#define glClearColor		  gltris_glClearColor
#define glClear			  gltris_glClear
#define glViewport		  gltris_glViewport
#define glScissor		  gltris_glScissor
#define glEnable		  gltris_glEnable
#define glDisable		  gltris_glDisable
#define glBlendFunc		  gltris_glBlendFunc
#define glPixelStorei		  gltris_glPixelStorei
#define glGetString		  gltris_glGetString
#define glGenTextures		  gltris_glGenTextures
#define glDeleteTextures	  gltris_glDeleteTextures
#define glBindTexture		  gltris_glBindTexture
#define glActiveTexture		  gltris_glActiveTexture
#define glTexParameteri		  gltris_glTexParameteri
#define glTexImage2D		  gltris_glTexImage2D
#define glCreateShader		  gltris_glCreateShader
#define glShaderSource		  gltris_glShaderSource
#define glCompileShader		  gltris_glCompileShader
#define glGetShaderiv		  gltris_glGetShaderiv
#define glGetShaderInfoLog	  gltris_glGetShaderInfoLog
#define glDeleteShader		  gltris_glDeleteShader
#define glCreateProgram		  gltris_glCreateProgram
#define glAttachShader		  gltris_glAttachShader
#define glBindAttribLocation	  gltris_glBindAttribLocation
#define glLinkProgram		  gltris_glLinkProgram
#define glGetProgramiv		  gltris_glGetProgramiv
#define glGetProgramInfoLog	  gltris_glGetProgramInfoLog
#define glUseProgram		  gltris_glUseProgram
#define glDeleteProgram		  gltris_glDeleteProgram
#define glGetUniformLocation	  gltris_glGetUniformLocation
#define glUniform1i		  gltris_glUniform1i
#define glUniform2f		  gltris_glUniform2f
#define glGenVertexArrays	  gltris_glGenVertexArrays
#define glDeleteVertexArrays	  gltris_glDeleteVertexArrays
#define glBindVertexArray	  gltris_glBindVertexArray
#define glGenBuffers		  gltris_glGenBuffers
#define glDeleteBuffers		  gltris_glDeleteBuffers
#define glBindBuffer		  gltris_glBindBuffer
#define glBufferData		  gltris_glBufferData
#define glBufferSubData		  gltris_glBufferSubData
#define glEnableVertexAttribArray gltris_glEnableVertexAttribArray
#define glVertexAttribPointer	  gltris_glVertexAttribPointer
#define glDrawArrays		  gltris_glDrawArrays
#define glReadPixels		  gltris_glReadPixels

/* Load every function, must be called with a current context. Returns 0 on success */
int gl_load(void);

#endif
