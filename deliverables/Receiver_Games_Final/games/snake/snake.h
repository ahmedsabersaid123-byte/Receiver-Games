#ifndef SNAKE_H
#define SNAKE_H
#include <stdint.h>
#define SN_W 32
#define SN_H 18
#define SN_MAX (SN_W*SN_H)
typedef struct {
  int8_t x[SN_MAX], y[SN_MAX]; int len;
  int dir, next_dir;            /* 0=up 1=right 2=down 3=left */
  int fx, fy; int score, best; int over; uint32_t rng;
} snake_t;
void snake_init(snake_t*s, uint32_t seed);
void snake_turn(snake_t*s, int dir);
void snake_step(snake_t*s);
#endif
