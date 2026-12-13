#include "game.h"
#include <assert.h>
#include <stdio.h>

static void test_initial_state(void) {
    RG_Snake g;
    rg_snake_init(&g, 1);
    assert(g.length == 3);
    assert(g.score == 0);
    assert(g.direction == RG_DIR_RIGHT);
    assert(!g.game_over);
    assert(!rg_snake_occupies(&g, g.food.x, g.food.y));
}

static void test_direction_and_movement(void) {
    RG_Snake g;
    rg_snake_init(&g, 2);
    int old_x = g.body[0].x;
    int old_y = g.body[0].y;
    assert(!rg_snake_set_direction(&g, RG_DIR_LEFT));
    assert(rg_snake_set_direction(&g, RG_DIR_UP));
    assert(rg_snake_step(&g) == RG_STEP_MOVED);
    assert(g.body[0].x == old_x);
    assert(g.body[0].y == old_y - 1);
}

static void test_wall_collision(void) {
    RG_Snake g;
    rg_snake_init(&g, 3);
    g.body[0].x = RG_BOARD_WIDTH - 1;
    g.direction = RG_DIR_RIGHT;
    assert(rg_snake_step(&g) == RG_STEP_WALL);
    assert(g.game_over);
}

static void test_eating(void) {
    RG_Snake g;
    rg_snake_init(&g, 4);
    g.food.x = (int16_t)(g.body[0].x + 1);
    g.food.y = g.body[0].y;
    assert(rg_snake_step(&g) == RG_STEP_ATE);
    assert(g.length == 4);
    assert(g.score == 1);
}

int main(void) {
    test_initial_state();
    test_direction_and_movement();
    test_wall_collision();
    test_eating();
    puts("Snake core tests: PASS");
    return 0;
}
