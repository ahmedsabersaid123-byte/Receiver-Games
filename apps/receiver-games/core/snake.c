#include "game.h"

static uint32_t next_random(RG_Snake *game) {
    uint32_t x = game->rng ? game->rng : 0x6D2B79F5u;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    game->rng = x;
    return x;
}

bool rg_snake_occupies(const RG_Snake *game, int x, int y) {
    if (!game) return false;
    for (uint16_t i = 0; i < game->length; ++i) {
        if (game->body[i].x == x && game->body[i].y == y) return true;
    }
    return false;
}

static bool place_food(RG_Snake *game) {
    const uint32_t cells = RG_MAX_CELLS;
    if (game->length >= cells) {
        game->won = true;
        game->game_over = true;
        return false;
    }

    /* Bounded search avoids an unending loop if the board is nearly full. */
    uint32_t start = next_random(game) % cells;
    for (uint32_t i = 0; i < cells; ++i) {
        uint32_t n = (start + i) % cells;
        int x = (int)(n % RG_BOARD_WIDTH);
        int y = (int)(n / RG_BOARD_WIDTH);
        if (!rg_snake_occupies(game, x, y)) {
            game->food.x = (int16_t)x;
            game->food.y = (int16_t)y;
            return true;
        }
    }
    game->won = true;
    game->game_over = true;
    return false;
}

void rg_snake_init(RG_Snake *game, uint32_t seed) {
    if (!game) return;
    game->length = 3;
    game->direction = RG_DIR_RIGHT;
    game->score = 0;
    game->rng = seed ? seed : 0xA341316Cu;
    game->game_over = false;
    game->won = false;

    const int x = RG_BOARD_WIDTH / 2;
    const int y = RG_BOARD_HEIGHT / 2;
    game->body[0] = (RG_Point){(int16_t)x, (int16_t)y};
    game->body[1] = (RG_Point){(int16_t)(x - 1), (int16_t)y};
    game->body[2] = (RG_Point){(int16_t)(x - 2), (int16_t)y};
    (void)place_food(game);
}

bool rg_snake_set_direction(RG_Snake *game, RG_Direction direction) {
    if (!game || game->game_over || direction < RG_DIR_UP || direction > RG_DIR_LEFT)
        return false;

    /* Opposite turns are rejected to prevent reversing into the body. */
    if (((unsigned)direction + 2u) % 4u == (unsigned)game->direction)
        return false;

    game->direction = direction;
    return true;
}

RG_StepResult rg_snake_step(RG_Snake *game) {
    if (!game || game->game_over) return RG_STEP_WALL;

    int nx = game->body[0].x;
    int ny = game->body[0].y;
    switch (game->direction) {
        case RG_DIR_UP:    --ny; break;
        case RG_DIR_RIGHT: ++nx; break;
        case RG_DIR_DOWN:  ++ny; break;
        case RG_DIR_LEFT:  --nx; break;
    }

    if (nx < 0 || nx >= RG_BOARD_WIDTH || ny < 0 || ny >= RG_BOARD_HEIGHT) {
        game->game_over = true;
        return RG_STEP_WALL;
    }

    const bool eating = nx == game->food.x && ny == game->food.y;
    const uint16_t check_count = eating ? game->length : (uint16_t)(game->length - 1);
    for (uint16_t i = 0; i < check_count; ++i) {
        if (game->body[i].x == nx && game->body[i].y == ny) {
            game->game_over = true;
            return RG_STEP_SELF;
        }
    }

    uint16_t new_length = game->length;
    if (eating && new_length < RG_MAX_CELLS) ++new_length;
    for (uint16_t i = (uint16_t)(new_length - 1); i > 0; --i)
        game->body[i] = game->body[i - 1];

    game->body[0] = (RG_Point){(int16_t)nx, (int16_t)ny};
    game->length = new_length;

    if (eating) {
        ++game->score;
        (void)place_food(game);
        return RG_STEP_ATE;
    }
    return RG_STEP_MOVED;
}
