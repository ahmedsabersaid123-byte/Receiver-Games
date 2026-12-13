#ifndef TETRIS_H
#define TETRIS_H
#include <stdint.h>
#define TT_W 10
#define TT_H 20
typedef struct {
  uint8_t board[TT_H][TT_W];
  int piece, rot, px, py, next;
  int score, lines, level, best, over; uint32_t rng;
} tetris_t;
void tetris_init(tetris_t*t, uint32_t seed);
int  tetris_move(tetris_t*t,int dx);
int  tetris_rotate(tetris_t*t);
int  tetris_soft_drop(tetris_t*t);
void tetris_hard_drop(tetris_t*t);
int  tetris_gravity_ms(const tetris_t*t);
int  tetris_bit(int piece,int rot,int x,int y);
#endif
