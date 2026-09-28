/* Tests for the game rules in block.c and game.c, run with ctest */

#include <stdio.h>
#include <string.h>

#include "gltris.h"
#include "block.h"
#include "game.h"

static int failures;

#define CHECK(cond) do{ \
    if(!(cond)){ \
      printf("%s:%d: CHECK(%s) failed\n", __FILE__, __LINE__, #cond); \
      failures++; \
    } \
  } while(0)

static void setup(void){
  do_reset();
  memset(g_blockgrid, 0, sizeof(g_blockgrid));
  g_game.gamestate = STATE_GAME;
}

/* Fill a row except for the given columns (bitmask) */
static void fill_row(int y, unsigned int gaps){
  int x;

  for(x = 0; x < GRIDSZX; x++)
    g_blockgrid[x][y] = (gaps & (1u << x)) ? 0 : Z_PIECE;
}

/* Put a vertical I piece in column 0 and hard drop it */
static void drop_vertical_i(void){
  g_player.type = I_PIECE;
  g_player.rotation = 1;
  g_player.x = -2;
  g_player.y = 10;
  g_player.snap = true;
  handle_blocks();
}

static void test_tetris(void){
  int y;

  setup();
  for(y = 0; y < 4; y++)
    fill_row(y, 1u << 0);
  drop_vertical_i();

  CHECK(g_game.rows_cleared == 4);
  CHECK(g_game.score >= 800);
  for(y = 0; y < GRIDSZY; y++)
    CHECK(g_blockgrid[0][y] == 0 && g_blockgrid[9][y] == 0);
}

/* Full rows with a partial row between them, the partial row must survive */
static void test_split_clear(void){
  setup();
  fill_row(0, 1u << 0);
  fill_row(1, (1u << 0) | (1u << 5));
  fill_row(2, 1u << 0);
  drop_vertical_i();

  CHECK(g_game.rows_cleared == 2);
  /* Old row 1 (plus the I block that filled column 0) is now row 0 */
  CHECK(g_blockgrid[0][0] == I_PIECE);
  CHECK(g_blockgrid[5][0] == 0);
  CHECK(g_blockgrid[4][0] == Z_PIECE);
  /* The top of the I is all that's left of old row 3 */
  CHECK(g_blockgrid[0][1] == I_PIECE);
  CHECK(g_blockgrid[1][1] == 0);
  CHECK(g_blockgrid[0][2] == 0);
}

/* A vertical I against the left wall has to kick right when rotated */
static void test_wall_kick(void){
  setup();
  g_player.type = I_PIECE;
  g_player.rotation = 1;
  g_player.x = -2;
  g_player.y = 10;
  g_player.rotate = RIGHT;
  handle_blocks();

  CHECK(g_player.rotation == 2);
  CHECK(g_player.x == 0);
}

/* Every group of 7 pieces contains each piece once */
static void test_bag(void){
  int bag, i;

  memset(&g_pool, 0, sizeof(g_pool));
  for(bag = 0; bag < 10; bag++){
    unsigned int seen = 0;
    for(i = 0; i < PIECETYPES; i++)
      seen |= 1u << get_piece();
    CHECK(seen == 0xFE);
  }
}

static void test_hold(void){
  unsigned int first;

  setup();
  first = g_player.type;
  g_player.hold = true;
  handle_blocks();
  CHECK(g_player.hold_type == first);
  CHECK(!g_player.can_hold);

  /* A second hold before locking does nothing */
  first = g_player.type;
  g_player.hold = true;
  handle_blocks();
  CHECK(g_player.type == first);
}

int main(int argc, char **argv){
  (void)argc;
  (void)argv;

  test_tetris();
  test_split_clear();
  test_wall_kick();
  test_bag();
  test_hold();

  if(failures == 0)
    printf("All tests passed\n");
  return failures != 0;
}
