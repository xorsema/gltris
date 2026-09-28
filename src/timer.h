#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

/* Game clock in milliseconds, which stands still while the game is paused */
uint64_t timer_now(void);
void timer_pause(void);
void timer_resume(void);

#endif
