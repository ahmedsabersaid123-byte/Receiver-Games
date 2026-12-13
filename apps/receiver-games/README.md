# Receiver Games — first game core

This folder contains the first portable game component: the Snake rules engine.

## Included
- 24 × 16 logical board.
- Direction changes with reverse-turn protection.
- Food placement that never overlaps the snake.
- Score, wall collision, self-collision and full-board win state.
- No SDL, X11, or desktop graphics dependency in the game core.

## Build and test on a Linux development machine

```sh
cd apps/receiver-games/core
make test
```

The core is intentionally separate from display and controller drivers. The next integration layer must provide:
1. A Qmax-compatible HDMI/framebuffer renderer.
2. A real input adapter for the receiver remote.
3. The IR diagnostic/calibration path using actual device codes.

**Important:** This is not a bootable receiver image and does not yet include the menu, framebuffer UI, or Qmax IR driver. The game core can be compiled and tested independently while those hardware-specific pieces are validated.
