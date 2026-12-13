#ifndef RECEIVER_GAMES_INTEGRATION_H
#define RECEIVER_GAMES_INTEGRATION_H
#include "../launcher/launcher.h"

/* Host-application bridge.
 * The stock receiver application must call these functions from its existing
 * menu/remote/OSD event loop. It must translate its decoded keys to key_t_ and
 * provide the real HAL before opening the module.
 */
typedef struct { launcher_t launcher; int active; } receiver_games_t;

/* Call when the receiver's Games shortcut/menu action is selected. */
void receiver_games_open(receiver_games_t *g, uint32_t seed);
/* Forward decoded remote events while active. Returns 1 while Games owns UI. */
int receiver_games_key(receiver_games_t *g, key_t_ key, uint32_t now_ms);
/* Call from the stock application's periodic tick. */
int receiver_games_tick(receiver_games_t *g, uint32_t now_ms);
/* Call from the stock application's render cycle while active. */
int receiver_games_render(receiver_games_t *g);
/* Query whether control has returned to the stock receiver interface. */
int receiver_games_active(const receiver_games_t *g);
#endif
