#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stdint.h>

#define GRIDSZX 10
#define GRIDSZY 22	/* 20 visible rows plus 2 hidden ones above them */
#define VISIBLEROWS 20

#define TIMERDECRATE (.80)
#define ROWSPERLEVEL 5
#define STARTINGTIME 1000

#define LOCKDELAY 500	   /* ms a piece may rest on the stack before locking */
#define MAXLOCKRESETS 15   /* Moves/rotations that may restart the lock delay */
#define DASDELAY 170	   /* ms a direction must be held before auto-shifting */
#define ARRDELAY 50	   /* ms between auto-shift moves */
#define SOFTDROPDELAY 30   /* ms between rows while soft dropping */

#define NEXTCOUNT 3	   /* Pieces shown in the preview */

enum{
  NONE  = 0,
  LEFT  = 1,
  RIGHT = 2
};

typedef struct player_info{
  int		x, y;		/* X and Y of the origin of the player's piece */
  unsigned int	rotation;	/* Which stage of rotation */
  unsigned int	type;		/* The type id of the player's piece */
  int		move;		/* Was left or right just pressed? */
  int		rotate;		/* Should we attempt to rotate left or right? */
  bool		snap;		/* Should we hard drop the piece? */
  bool		hold;		/* Should we swap the hold piece? */
  bool		held_left;	/* Direction/soft drop keys currently held down */
  bool		held_right;
  bool		held_down;
  unsigned int	hold_type;	/* Currently held piece, NULL_PIECE if nothing is held yet */
  bool		can_hold;	/* Hold may only be used once per piece */
} player_info_t;

/* Upcoming pieces, refilled a shuffled bag of all 7 at a time */
typedef struct piece_pool{
  unsigned int	queue[PIECETYPES*2];
  unsigned int	count;
} piece_pool_t;

typedef struct game_info{
  int		gamestate;
  bool		running;	/* Is the game running? */
  unsigned int	rows_cleared;
  unsigned int	score;
  unsigned int	level;
} game_info_t;

extern player_info_t g_player;
extern piece_pool_t g_pool;
extern uint8_t g_blockgrid[GRIDSZX][GRIDSZY];
extern game_info_t g_game;

uint32_t delay_for_level(uint32_t level);
void fill_pool(void);
unsigned int get_piece(void);
unsigned int peek_piece(unsigned int n);
void handle_scoring(uint32_t cleared);

#endif
