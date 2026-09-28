#include <SDL3/SDL.h>

#include "input.h"
#include "gltris.h"
#include "graphics.h"
#include "block.h"
#include "game.h"

/* Keys pressed during play */
static void handle_game_key(SDL_Keycode key){
  switch(key){
  case SDLK_ESCAPE:
  case SDLK_P:
    gltris_pause();
    break;

  case SDLK_LEFT:
    g_player.move = LEFT;
    break;

  case SDLK_RIGHT:
    g_player.move = RIGHT;
    break;

  case SDLK_UP:
    g_player.snap = true;
    break;

  case SDLK_D:
  case SDLK_X:
    g_player.rotate = RIGHT;
    break;

  case SDLK_A:
  case SDLK_Z:
    g_player.rotate = LEFT;
    break;

  case SDLK_SPACE:
  case SDLK_C:
  case SDLK_LSHIFT:
  case SDLK_RSHIFT:
    g_player.hold = true;
    break;

  default:
    break;
  }
}

static void handle_key(SDL_Keycode key, SDL_Keymod mod){
  /* Fullscreen toggle works everywhere */
  if(key == SDLK_F11 || (key == SDLK_RETURN && (mod & SDL_KMOD_ALT))){
    graphics_toggle_fullscreen();
    return;
  }
  if(key == SDLK_F12){
    graphics_screenshot();
    return;
  }

  switch(g_game.gamestate){
  case STATE_GAME:
    handle_game_key(key);
    break;

  case STATE_SPLASH:
  case STATE_GAMEOVER:
    if(key == SDLK_RETURN || key == SDLK_KP_ENTER)
      gltris_new_game();
    break;

  case STATE_PAUSE:
    if(key == SDLK_ESCAPE || key == SDLK_P)
      gltris_resume();
    break;
  }
}

void handle_input(void){
  SDL_Event	event;
  const bool	*keys;

  while(SDL_PollEvent(&event)){
    switch(event.type){
    case SDL_EVENT_QUIT:
      g_game.running = false;
      break;

    case SDL_EVENT_WINDOW_FOCUS_LOST:
      if(g_game.gamestate == STATE_GAME)
	gltris_pause();
      break;

    case SDL_EVENT_KEY_DOWN:
      if(!event.key.repeat)
	handle_key(event.key.key, event.key.mod);
      break;
    }
  }

  /* Held keys drive auto-shift and soft drop */
  keys = SDL_GetKeyboardState(NULL);
  g_player.held_left  = keys[SDL_SCANCODE_LEFT];
  g_player.held_right = keys[SDL_SCANCODE_RIGHT];
  g_player.held_down  = keys[SDL_SCANCODE_DOWN];
}
