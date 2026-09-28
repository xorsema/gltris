#include <math.h>
#include <string.h>
#include <SDL3/SDL.h>

#include "block.h"
#include "game.h"

player_info_t g_player;
piece_pool_t g_pool;

uint8_t g_blockgrid[GRIDSZX][GRIDSZY];
game_info_t g_game;

/* returns time in milliseconds that is the correct delay for each level */
uint32_t delay_for_level(uint32_t level){
  double ms;

  ms = STARTINGTIME*(pow(TIMERDECRATE, level));
  return (ms < 1) ? 1 : (uint32_t)ms;
}

/* Append a shuffled bag containing one of each piece to the queue */
void fill_pool(void){
  unsigned int bag[PIECETYPES];
  int i, j;

  for(i = 0; i < PIECETYPES; i++)
    bag[i] = I_PIECE + i;

  /* Fisher-Yates shuffle */
  for(i = PIECETYPES - 1; i > 0; i--){
    unsigned int t;

    j = SDL_rand(i + 1);
    t = bag[i];
    bag[i] = bag[j];
    bag[j] = t;
  }

  memcpy(&g_pool.queue[g_pool.count], bag, sizeof(bag));
  g_pool.count += PIECETYPES;
}

/* Take the next piece off the front of the queue */
unsigned int get_piece(void){
  unsigned int ret;

  if(g_pool.count <= PIECETYPES)
    fill_pool();

  ret = g_pool.queue[0];
  g_pool.count--;
  memmove(g_pool.queue, g_pool.queue + 1, g_pool.count * sizeof(unsigned int));

  return ret;
}

/* Look at the nth upcoming piece without taking it */
unsigned int peek_piece(unsigned int n){
  if(g_pool.count <= PIECETYPES)
    fill_pool();

  return g_pool.queue[n];
}

void handle_scoring(uint32_t cleared){
  static const unsigned int points[] = { 0, 100, 300, 500, 800 };

  if(cleared > 4)
    cleared = 4;

  g_game.score += points[cleared] * (1+g_game.level);
  g_game.rows_cleared += cleared;
  g_game.level = g_game.rows_cleared / ROWSPERLEVEL;
}
