# Receiver Games — organized source delivery

This folder contains the portable Snake/Tetris game logic, menu state machine, remote-code learning logic, and host-side tests.

## Correct source layout
- `launcher/launcher.c`, `launcher/launcher.h`
- `games/snake/` and `games/tetris/`
- `source/common/` (HAL contract, IR mapping, RNG)
- `source/hal/hal_target.md` (target backend requirements; not an implementation)
- `tests/test_all.c`
- `tools/run_tests.sh`

The files originally uploaded flat in this directory are retained as an upload snapshot. The nested paths above are the canonical build layout.

## Run host tests
From this directory:
```sh
make test
```
This validates logic against a simulated framebuffer and synthetic IR codes only. It does not test the Qmax receiver.

## Receiver status
There is no verified GX6605S C-SKY toolchain/ABI, target display backend, IR input backend, or firmware image in this delivery. `make target-objects CROSS=...` is compile-only and must not be treated as a receiver build.
