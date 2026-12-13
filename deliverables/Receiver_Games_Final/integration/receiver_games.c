#include "receiver_games.h"

/* HAL is defined by the selected platform backend (or host test backend). */
void receiver_games_bind_hal(const hal_t *hal) {
  HAL = hal;
}

void receiver_games_open(receiver_games_t *g, uint32_t seed) {
  if (!g || !HAL) return;
  launcher_init_menu(&g->launcher, seed);
  g->active = 1;
}

int receiver_games_key(receiver_games_t *g, key_t_ key, uint32_t now_ms) {
  if (!g || !g->active) return 0;
  launcher_on_key(&g->launcher, key, now_ms);
  if (g->launcher.st == S_EXIT) g->active = 0;
  return g->active;
}

int receiver_games_tick(receiver_games_t *g, uint32_t now_ms) {
  if (!g || !g->active) return 0;
  launcher_tick(&g->launcher, now_ms);
  return g->active;
}

int receiver_games_render(receiver_games_t *g) {
  if (!g || !g->active) return 0;
  launcher_draw(&g->launcher);
  return 1;
}

int receiver_games_active(const receiver_games_t *g) {
  return g ? g->active : 0;
}
