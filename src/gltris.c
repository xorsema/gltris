#include <string.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "gltris.h"
#include "graphics.h"
#include "input.h"
#include "block.h"
#include "timer.h"
#include "text.h"
#include "game.h"

int gltris_init(void){
  SDL_SetAppMetadata(TITLETXT, "2.0", "com.github.xorsema.gltris");

  if(!SDL_Init(SDL_INIT_VIDEO)){
    SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
    return 1;
  }
  if(graphics_init() != 0)
    return 1;
  if(text_init() != 0)
    return 1;

  memset(g_blockgrid, 0, sizeof(g_blockgrid));
  memset(&g_game, 0, sizeof(game_info_t));
  SDL_srand(0); /* Seeds from the clock */

  return 0;
}

void gltris_new_game(void){
  timer_resume();
  do_reset();
  g_game.gamestate = STATE_GAME;
}

void gltris_pause(void){
  timer_pause();
  g_game.gamestate = STATE_PAUSE;
}

void gltris_resume(void){
  timer_resume();
  g_game.gamestate = STATE_GAME;
}

void gltris_loop(void){
  g_game.running = true;
  g_game.gamestate = STATE_SPLASH;

  /* Main game loop */
  while(g_game.running){
    /* input.c: handles keyboard etc */
    handle_input();

    /* block.c: handles block behaviour */
    if(g_game.gamestate == STATE_GAME)
      handle_blocks();

    /* graphics.c: sets up proper rendering context for this frame */
    graphics_begin_frame();

    graphics_render_field();
    if(g_game.gamestate == STATE_GAME){
      graphics_render_ghost_piece();
      graphics_render_player();
    } else if(g_game.gamestate == STATE_GAMEOVER){
      graphics_render_player();
    }
    graphics_render_side_panel();
    graphics_render_overlay();

    /* graphics.c: swaps buffers, etc */
    graphics_end_frame();
  }
}

int main(int argc, char **argv){
  (void)argc;
  (void)argv;

  if(gltris_init() != 0){
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, TITLETXT, SDL_GetError(), NULL);
    return 1;
  }
  gltris_loop();

  text_shutdown();
  graphics_shutdown();
  SDL_Quit();

  return 0;
}
