#ifndef LAUNCHER_H
#define LAUNCHER_H
#include "../source/common/hal.h"
#include "../source/common/ir_learn.h"
#include "../games/snake/snake.h"
#include "../games/tetris/tetris.h"
typedef enum { S_LEARN, S_MENU, S_SNAKE_START, S_SNAKE, S_SNAKE_OVER,
               S_TETRIS_START, S_TETRIS, S_TETRIS_OVER, S_EXIT } lstate_t;
typedef struct {
  lstate_t st; int sel; irmap_t ir; snake_t sn; tetris_t tt;
  uint32_t last_tick; uint32_t seed; int have_map;
} launcher_t;
void launcher_init(launcher_t*L,uint32_t seed,const irmap_t*saved /*may be NULL*/);
/* Initialize directly in the games menu when the host app already decodes remote keys. */
void launcher_init_menu(launcher_t*L,uint32_t seed);
void launcher_on_key(launcher_t*L,key_t_ k,uint32_t now);
void launcher_on_raw(launcher_t*L,uint32_t raw,uint32_t now);
void launcher_tick(launcher_t*L,uint32_t now);
void launcher_draw(const launcher_t*L);
#endif
