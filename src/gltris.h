#ifndef GLTRIS_H
#define GLTRIS_H

#define TITLETXT "GLtris"
#define SPLASHTXT "Press ENTER"
#define PAUSETXT "Paused"
#define PAUSEHINTTXT "ESC to resume"
#define GAMEOVERTXT "Game Over"
#define SCORETXT "Score %u"
#define NEWGAMETXT "ENTER to play again"

enum{
  STATE_GAME,
  STATE_SPLASH,
  STATE_PAUSE,
  STATE_GAMEOVER
};

void gltris_new_game(void);
void gltris_pause(void);
void gltris_resume(void);

#endif
