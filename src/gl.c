#include <SDL3/SDL.h>

#include "gl.h"

#define X(ret, name, args) PFN_##name gltris_##name;
GLTRIS_GL_FUNCS
#undef X

int gl_load(void){
#define X(ret, name, args) \
  if((gltris_##name = (PFN_##name)SDL_GL_GetProcAddress(#name)) == NULL){ \
    SDL_Log("Missing OpenGL function %s", #name); \
    return 1; \
  }
  GLTRIS_GL_FUNCS
#undef X

  return 0;
}
