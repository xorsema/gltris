#include <stdbool.h>
#include <SDL3/SDL.h>

#include "timer.h"

static uint64_t paused_total; /* Total time spent paused (ms) */
static uint64_t paused_at;    /* When the current pause began (ms) */
static bool	paused;

uint64_t timer_now(void){
  if(paused)
    return paused_at - paused_total;
  return SDL_GetTicks() - paused_total;
}

void timer_pause(void){
  if(paused)
    return;
  paused = true;
  paused_at = SDL_GetTicks();
}

void timer_resume(void){
  if(!paused)
    return;
  paused = false;
  paused_total += SDL_GetTicks() - paused_at;
}
