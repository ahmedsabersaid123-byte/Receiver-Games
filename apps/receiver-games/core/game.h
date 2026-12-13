#ifndef RECEIVER_GAMES_GAME_H
#define RECEIVER_GAMES_GAME_H

#include <stdbool.h>
#include <stdint.h>

#define RG_BOARD_WIDTH 24
#define RG_BOARD_HEIGHT 16
#define RG_MAX_CELLS (RG_BOARD_WIDTH * RG_BOARD_HEIGHT)

typedef enum {
    RG_DIR_UP = 0,
    RG_DIR_RIGHT = 1,
    RG_DIR_DOWN = 2,
    RG_DIR_LEFT = 3
} RG_Direction;

typedef enum {
    RG_STEP_MOVED = 0,
    RG_STEP_ATE,
    RG_STEP_WALL,
    RG_STEP_SELF
} RG_StepResult;

typedef struct {
    int16_t x;
    int16_t y;
} RG_Point;

typedef struct {
    RG_Point body[RG_MAX_CELLS];
    uint16_t length;
    RG_Point food;
    RG_Direction direction;
    uint32_t score;
    uint32_t rng;
    bool game_over;
    bool won;
} RG_Snake;

void rg_snake_init(RG_Snake *game, uint32_t seed);
bool rg_snake_set_direction(RG_Snake *game, RG_Direction direction);
RG_StepResult rg_snake_step(RG_Snake *game);
bool rg_snake_occupies(const RG_Snake *game, int x, int y);

#endif
