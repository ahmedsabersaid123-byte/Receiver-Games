# Qmax host-app integration contract

## What is already connected

`integration/receiver_games.c` is the callable bridge between the portable games launcher and a host receiver application. It now accepts a platform HAL through `receiver_games_bind_hal()`, so the receiver-specific drawing and timing implementation is not hard-coded into Snake or Tetris.

The bridge expects the stock application to keep ownership of its main loop and call the game bridge only while the Games screen is active.

## Host integration sequence

1. Implement a `hal_t` backend using the Qmax application's documented OSD drawing calls and monotonic clock.
2. Bind that backend once during application startup:
   `receiver_games_bind_hal(&qmax_hal);`
3. Add a Games action to a confirmed stock-app menu/action hook. Do not assume editing keymap XML creates a new menu action.
4. When that action fires, call `receiver_games_open(&games, seed);`
5. While `receiver_games_active(&games)` is true:
   - Convert the stock app's already-decoded remote events to `K_UP/K_DOWN/K_LEFT/K_RIGHT/K_OK/K_BACK` and pass them to `receiver_games_key()`.
   - Call `receiver_games_tick()` from the app's periodic update.
   - Call `receiver_games_render()` from the OSD render phase.
6. When `receiver_games_active()` becomes false, stop forwarding events and resume the stock channel UI.

## Example host-side pseudocode

```c
static receiver_games_t games;
static int games_mode;

void app_init(void) {
    receiver_games_bind_hal(&qmax_hal); /* platform backend, not included yet */
}

void on_stock_menu_games_action(void) {
    receiver_games_open(&games, platform_random_seed());
    games_mode = receiver_games_active(&games);
}

void app_remote_event(platform_key_t key) {
    if (!games_mode) {
        stock_remote_dispatch(key);
        return;
    }

    receiver_games_key(&games, translate_platform_key(key),
                       platform_millis());
    games_mode = receiver_games_active(&games);
}

void app_periodic(void) {
    if (games_mode) {
        receiver_games_tick(&games, platform_millis());
        games_mode = receiver_games_active(&games);
    } else {
        stock_periodic();
    }
}

void app_osd_render(void) {
    if (games_mode) receiver_games_render(&games);
    else stock_osd_render();
}
```

This is integration pseudocode: `platform_key_t`, `qmax_hal`, and the `stock_*` calls must be replaced with real symbols from the exact Qmax V3.55 application SDK/source. They are not claimed to exist under these names.

## Required Qmax HAL functions

The platform backend must implement all callbacks in `source/common/hal.h`:

- `fill_rect`: draw an ARGB rectangle in the receiver OSD coordinate space.
- `text`: draw text using a Qmax-supported font/OSD API.
- `present`: commit or refresh the OSD if the runtime requires it.
- `poll_key`: optional for this host-driven bridge; decoded events are passed directly to `receiver_games_key`.
- `millis`: monotonic millisecond clock.
- `sleep_ms`: delay callback used by any standalone loop; the host-driven bridge should not block the stock application loop.

The current game renderer assumes a 640x360 logical canvas. The backend must scale or map this to the actual OSD dimensions without writing directly to undocumented hardware registers.

## Exact blocker before target integration

The repository does not contain Qmax's stock application source, SDK headers, OSD API, decoded remote-event API, or a proven menu-action extension mechanism. Therefore the bridge can be compiled and host-tested, but it cannot yet be linked into the Qmax application or built as a compatible receiver binary. A GX6605S family example or a keymap file alone does not supply those missing interfaces.

No firmware image has been modified and nothing here is ready to flash. The next evidence required is the exact V3.55 app integration interface (source/SDK or reliable symbol/API documentation) and matching board/runtime details.
