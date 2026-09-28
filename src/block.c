#include <string.h>

#include "gltris.h"
#include "block.h"
#include "timer.h"
#include "game.h"

/* Piece tables, written with the top row first. Each rotation stage follows
   the Super Rotation System, rotating clockwise from spawn */
static const uint8_t I_piece[4][4][4] = {

  {
    { 0, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }
  },
  {
    { 0, 0, 1, 0 },
    { 0, 0, 1, 0 },
    { 0, 0, 1, 0 },
    { 0, 0, 1, 0 }
  },
  {
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 0, 0, 0, 0 }
  },
  {
    { 0, 1, 0, 0 },
    { 0, 1, 0, 0 },
    { 0, 1, 0, 0 },
    { 0, 1, 0, 0 }
  }
	
};

static const uint8_t O_piece[4][4][4] = {

  {
    { 0, 0, 0, 0 },
    { 0, 4, 4, 0 },
    { 0, 4, 4, 0 },
    { 0, 0, 0, 0 }
  },
  {
    { 0, 0, 0, 0 },
    { 0, 4, 4, 0 },
    { 0, 4, 4, 0 },
    { 0, 0, 0, 0 }
  },
  {
    { 0, 0, 0, 0 },
    { 0, 4, 4, 0 },
    { 0, 4, 4, 0 },
    { 0, 0, 0, 0 }
  },
  {
    { 0, 0, 0, 0 },
    { 0, 4, 4, 0 },
    { 0, 4, 4, 0 },
    { 0, 0, 0, 0 }
  }
	
};

static const uint8_t J_piece[4][3][3] = {
  {
    { 2, 0, 0 },
    { 2, 2, 2 },
    { 0, 0, 0 }
  },
  {
    { 0, 2, 2 },
    { 0, 2, 0 },
    { 0, 2, 0 }
  },
  {
    { 0, 0, 0 },
    { 2, 2, 2 },
    { 0, 0, 2 }
  },
  {
    { 0, 2, 0 },
    { 0, 2, 0 },
    { 2, 2, 0 }
  }
};

static const uint8_t L_piece[4][3][3] = {
  {
    { 0, 0, 3 },
    { 3, 3, 3 },
    { 0, 0, 0 }
  },
  {
    { 0, 3, 0 },
    { 0, 3, 0 },
    { 0, 3, 3 }
  },
  {
    { 0, 0, 0 },
    { 3, 3, 3 },
    { 3, 0, 0 }
  },
  {
    { 3, 3, 0 },
    { 0, 3, 0 },
    { 0, 3, 0 }
  }
};

static const uint8_t S_piece[4][3][3] = {
  {
    { 0, 5, 5 },
    { 5, 5, 0 },
    { 0, 0, 0 }
  },
  {
    { 0, 5, 0 },
    { 0, 5, 5 },
    { 0, 0, 5 }
  },
  {
    { 0, 0, 0 },
    { 0, 5, 5 },
    { 5, 5, 0 }
  },
  {
    { 5, 0, 0 },
    { 5, 5, 0 },
    { 0, 5, 0 }
  }
};

static const uint8_t T_piece[4][3][3] = {
  {
    { 0, 6, 0 },
    { 6, 6, 6 },
    { 0, 0, 0 }
  },
  {
    { 0, 6, 0 },
    { 0, 6, 6 },
    { 0, 6, 0 }
  },
  {
    { 0, 0, 0 },
    { 6, 6, 6 },
    { 0, 6, 0 }
  },
  {
    { 0, 6, 0 },
    { 6, 6, 0 },
    { 0, 6, 0 }
  }
};

static const uint8_t Z_piece[4][3][3] = {
  {
    { 7, 7, 0 },
    { 0, 7, 7 },
    { 0, 0, 0 }
  },
  {
    { 0, 0, 7 },
    { 0, 7, 7 },
    { 0, 7, 0 }
  },
  {
    { 0, 0, 0 },
    { 7, 7, 0 },
    { 0, 7, 7 }
  },
  {
    { 0, 7, 0 },
    { 7, 7, 0 },
    { 7, 0, 0 }
  }
};


/* SRS wall kick offsets (x, y with +y up), indexed by [clockwise/counter-clockwise][starting rotation][test] */
static const int8_t JLSTZ_kicks[2][4][5][2] = {
  {
    { {0, 0}, {-1, 0}, {-1,  1}, {0, -2}, {-1, -2} }, /* 0 -> R */
    { {0, 0}, { 1, 0}, { 1, -1}, {0,  2}, { 1,  2} }, /* R -> 2 */
    { {0, 0}, { 1, 0}, { 1,  1}, {0, -2}, { 1, -2} }, /* 2 -> L */
    { {0, 0}, {-1, 0}, {-1, -1}, {0,  2}, {-1,  2} }  /* L -> 0 */
  },
  {
    { {0, 0}, { 1, 0}, { 1,  1}, {0, -2}, { 1, -2} }, /* 0 -> L */
    { {0, 0}, { 1, 0}, { 1, -1}, {0,  2}, { 1,  2} }, /* R -> 0 */
    { {0, 0}, {-1, 0}, {-1,  1}, {0, -2}, {-1, -2} }, /* 2 -> R */
    { {0, 0}, {-1, 0}, {-1, -1}, {0,  2}, {-1,  2} }  /* L -> 2 */
  }
};

static const int8_t I_kicks[2][4][5][2] = {
  {
    { {0, 0}, {-2, 0}, { 1, 0}, {-2, -1}, { 1,  2} }, /* 0 -> R */
    { {0, 0}, {-1, 0}, { 2, 0}, {-1,  2}, { 2, -1} }, /* R -> 2 */
    { {0, 0}, { 2, 0}, {-1, 0}, { 2,  1}, {-1, -2} }, /* 2 -> L */
    { {0, 0}, { 1, 0}, {-2, 0}, { 1, -2}, {-2,  1} }  /* L -> 0 */
  },
  {
    { {0, 0}, {-1, 0}, { 2, 0}, {-1,  2}, { 2, -1} }, /* 0 -> L */
    { {0, 0}, { 2, 0}, {-1, 0}, { 2,  1}, {-1, -2} }, /* R -> 0 */
    { {0, 0}, { 1, 0}, {-2, 0}, { 1, -2}, {-2,  1} }, /* 2 -> R */
    { {0, 0}, {-2, 0}, { 1, 0}, {-2, -1}, { 1,  2} }  /* L -> 2 */
  }
};

static uint64_t fall_last;   /* Last time gravity was applied */
static bool	grounded;    /* Is the piece resting on something? */
static uint64_t lock_start;  /* When the lock delay began */
static int	lock_resets; /* Lock delay restarts used on this piece */
static int	lowest_y;    /* Lowest row this piece has reached */
static int	shift_dir;   /* Direction currently being auto-shifted */
static uint64_t shift_next;  /* When the next auto-shift move happens */

int get_piece_size(unsigned int type){
  return (type == I_PIECE || type == O_PIECE) ? 4 : 3;
}

/* Get a block of a piece, with y counting upward from the bottom row like the grid does */
uint8_t get_block(unsigned int type, unsigned int rot, int x, int y){
  int size = get_piece_size(type);
  int row  = size - 1 - y;

  if(x < 0 || y < 0 || x >= size || y >= size)
    return 0;

  rot &= 3;
  switch(type){
  case I_PIECE: return I_piece[rot][row][x];
  case O_PIECE: return O_piece[rot][row][x];
  case J_PIECE: return J_piece[rot][row][x];
  case L_PIECE: return L_piece[rot][row][x];
  case S_PIECE: return S_piece[rot][row][x];
  case T_PIECE: return T_piece[rot][row][x];
  case Z_PIECE: return Z_piece[rot][row][x];
  default:	return 0;
  }
}

/* Check that the piece would be inside the grid and not overlapping any placed blocks */
bool piece_fits(unsigned int type, unsigned int rot, int px, int py){
  int i, j;
  int max = get_piece_size(type);

  for(i = 0; i < max; i++){
    for(j = 0; j < max; j++){
      int x = px + i;
      int y = py + j;

      if(get_block(type, rot, i, j) == 0)
	continue;
      if(x < 0 || x >= GRIDSZX || y < 0 || y >= GRIDSZY)
	return false;
      if(g_blockgrid[x][y] != 0)
	return false;
    }
  }
  return true;
}

static bool player_fits(int x, int y, unsigned int rot){
  return piece_fits(g_player.type, rot, x, y);
}

/* Restart the lock delay after a successful move, a limited number of times per piece */
static void moved(void){
  if(grounded && lock_resets < MAXLOCKRESETS){
    lock_start = timer_now();
    lock_resets++;
  }
}

static bool try_move(int dx, int dy){
  if(!player_fits(g_player.x + dx, g_player.y + dy, g_player.rotation))
    return false;

  g_player.x += dx;
  g_player.y += dy;
  return true;
}

/* Remove every full row, shifting everything above it down. Returns how many were cleared */
static unsigned int clear_rows(void){
  unsigned int	cleared = 0;
  int		i, j, y;

  for(y = 0; y < GRIDSZY;){
    bool full = true;

    for(i = 0; i < GRIDSZX; i++){
      if(g_blockgrid[i][y] == 0){
	full = false;
	break;
      }
    }

    if(!full){
      y++;
      continue;
    }

    /* Don't advance y, the row that dropped into it needs checking too */
    for(j = y; j < GRIDSZY - 1; j++)
      for(i = 0; i < GRIDSZX; i++)
	g_blockgrid[i][j] = g_blockgrid[i][j+1];
    for(i = 0; i < GRIDSZX; i++)
      g_blockgrid[i][GRIDSZY-1] = 0;
    cleared++;
  }

  return cleared;
}

/* Write the player piece to the grid, clear rows, and move on to the next piece */
static void lock_piece(void){
  int	i, j;
  int	max = get_piece_size(g_player.type);
  bool	visible = false;

  for(i = 0; i < max; i++){
    for(j = 0; j < max; j++){
      uint8_t b = get_block(g_player.type, g_player.rotation, i, j);
      if(b != 0){
	g_blockgrid[g_player.x+i][g_player.y+j] = b;
	if(g_player.y + j < VISIBLEROWS)
	  visible = true;
      }
    }
  }

  /* Locking entirely above the visible field ends the game */
  if(!visible){
    g_player.type = NULL_PIECE;
    g_game.gamestate = STATE_GAMEOVER;
    return;
  }

  handle_scoring(clear_rows());

  g_player.can_hold = true;
  spawn_piece(get_piece());
}

static void hard_drop(void){
  unsigned int rows = 0;

  while(try_move(0, -1))
    rows++;

  g_game.score += 2 * rows;
  lock_piece();
}

static void handle_hold_piece(void){
  unsigned int held;

  if(!g_player.can_hold)
    return;

  held = g_player.hold_type;
  g_player.hold_type = g_player.type;
  spawn_piece(held != NULL_PIECE ? held : get_piece());
  g_player.can_hold = false;
}

/* Rotate the player piece, trying each SRS wall kick until one fits */
static void do_rotation(void){
  const int8_t	(*kicks)[2];
  unsigned int	from, to;
  int		dir, k;

  if(g_player.rotate == NONE || g_player.type == O_PIECE)
    return;

  from = g_player.rotation;
  dir  = (g_player.rotate == RIGHT) ? 0 : 1;
  to   = (g_player.rotate == RIGHT) ? (from + 1) & 3 : (from + 3) & 3;
  kicks = (g_player.type == I_PIECE) ? I_kicks[dir][from] : JLSTZ_kicks[dir][from];

  for(k = 0; k < 5; k++){
    int x = g_player.x + kicks[k][0];
    int y = g_player.y + kicks[k][1];

    if(player_fits(x, y, to)){
      g_player.x = x;
      g_player.y = y;
      g_player.rotation = to;
      moved();
      return;
    }
  }
}

/* Move left/right when pressed, and repeatedly after the key has been held for a while */
static void do_shift(uint64_t now){
  int held;

  if(g_player.held_left && g_player.held_right)
    held = shift_dir;
  else if(g_player.held_left)
    held = LEFT;
  else if(g_player.held_right)
    held = RIGHT;
  else
    held = NONE;

  /* A fresh press (or letting go of the other direction) moves immediately */
  if(g_player.move != NONE || (held != NONE && held != shift_dir)){
    shift_dir  = (g_player.move != NONE) ? g_player.move : held;
    shift_next = now + DASDELAY;
    if(try_move(shift_dir == LEFT ? -1 : 1, 0))
      moved();
    return;
  }

  if(held == NONE){
    shift_dir = NONE;
    return;
  }

  while(now >= shift_next){
    shift_next += ARRDELAY;
    if(!try_move(shift_dir == LEFT ? -1 : 1, 0))
      break;
    moved();
  }
}

/* Move the piece down when the fall timer runs out, faster while soft dropping */
static void do_gravity(uint64_t now){
  uint32_t	delay = delay_for_level(g_game.level);
  bool		soft  = false;

  if(g_player.held_down && delay > SOFTDROPDELAY){
    delay = SOFTDROPDELAY;
    soft = true;
  }

  while(now - fall_last >= delay){
    fall_last += delay;
    if(!try_move(0, -1)){
      fall_last = now;
      break;
    }
    if(soft)
      g_game.score++;
  }
}

/* Lock the piece once it has rested on the stack for long enough */
static void do_lock(uint64_t now){
  if(g_player.y < lowest_y){
    lowest_y = g_player.y;
    lock_resets = 0;
  }

  if(player_fits(g_player.x, g_player.y - 1, g_player.rotation)){
    grounded = false;
    return;
  }

  if(!grounded){
    grounded = true;
    lock_start = now;
  }

  if(now - lock_start >= LOCKDELAY || lock_resets >= MAXLOCKRESETS)
    lock_piece();
}

int get_ghost_y(void){
  int y = g_player.y;

  while(player_fits(g_player.x, y - 1, g_player.rotation))
    y--;

  return y;
}

/* Take care of piece/block mechanics */
void handle_blocks(void){
  uint64_t now = timer_now();

  if(g_player.type == NULL_PIECE)
    spawn_piece(get_piece());

  if(g_player.hold)
    handle_hold_piece();

  if(g_player.snap){
    hard_drop();
  } else {
    do_rotation();
    do_shift(now);
    do_gravity(now);
  }

  if(g_player.type != NULL_PIECE && g_game.gamestate == STATE_GAME)
    do_lock(now);

  /* These are one-shot, input.c sets them again on the next key press */
  g_player.move	  = NONE;
  g_player.rotate = NONE;
  g_player.snap	  = false;
  g_player.hold	  = false;
}

/* Give the player a new piece at the top of the field */
void spawn_piece(unsigned int type){
  g_player.type	    = type;
  g_player.rotation = 0;
  g_player.x	    = 3;
  g_player.y	    = (type == I_PIECE) ? 18 : 19;

  grounded    = false;
  lock_resets = 0;
  fall_last   = timer_now();

  if(!player_fits(g_player.x, g_player.y, g_player.rotation)){
    g_game.gamestate = STATE_GAMEOVER;
    return;
  }

  /* Drop straight into view if there's room */
  try_move(0, -1);
  lowest_y = g_player.y;
}

/* Start a new game */
void do_reset(void){
  memset(g_blockgrid, 0, sizeof(g_blockgrid));
  memset(&g_pool, 0, sizeof(g_pool));
  memset(&g_player, 0, sizeof(g_player));
  g_player.can_hold  = true;
  g_game.level	     = 0;
  g_game.rows_cleared = 0;
  g_game.score	     = 0;
  shift_dir	     = NONE;

  spawn_piece(get_piece());
}
