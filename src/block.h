#ifndef BLOCK_H
#define BLOCK_H

#include <stdbool.h>
#include <stdint.h>

#define PIECETYPES 7

enum{
  NULL_PIECE = 0,
  I_PIECE    = 1,
  J_PIECE    = 2,
  L_PIECE    = 3,
  O_PIECE    = 4,
  S_PIECE    = 5,
  T_PIECE    = 6,
  Z_PIECE    = 7
};

int get_piece_size(unsigned int type);
uint8_t get_block(unsigned int type, unsigned int rot, int x, int y);
bool piece_fits(unsigned int type, unsigned int rot, int x, int y);
void handle_blocks(void);
void spawn_piece(unsigned int type);
int get_ghost_y(void);
void do_reset(void);

#endif
