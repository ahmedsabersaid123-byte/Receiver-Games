# Receiver Games — first Linux framebuffer prototype

This is the first integrated **generic Linux framebuffer application**, not a Qmax firmware image.

## Included
- Main menu: Snake, remote calibration, input test, exit.
- Snake rendered directly to Linux framebuffer `/dev/fb0`.
- Linux evdev input discovery under `/dev/input/event*`.
- On-screen calibration for Up, Down, Left, Right and OK. Each action is captured twice, then saved to a text file.
- Calibration ignores Linux key-repeat events so holding a button cannot confirm itself.
- The game logic remains independent from display and input drivers.

## Build and test
```sh
make -C apps/receiver-games/core test
make -C apps/receiver-games/platform
```

## Runtime configuration
- `RG_FB`: framebuffer path; default `/dev/fb0`.
- `RG_CONFIG`: control-map file; default `/home/gx/receiver-games-controls.cfg`.
- The process needs permission to read relevant `/dev/input/event*` nodes and write `/dev/fb0`.

## Limits that still block Qmax deployment
- Requires a Linux kernel exposing fbdev and evdev. It is not an eCos/XBOOT application.
- Built-in compact bitmap font is ASCII; menu labels are English.
- Calibration records Linux evdev key codes, not raw IR protocol packets. It only works if the receiver's IR driver already publishes remote presses as evdev events.
- No Qmax-specific IR driver/device-tree data, kernel, root filesystem, bootloader, or boot image is included.
- The app has not been run on the Qmax H2 Mini. Passing a desktop/CI build is not proof of receiver compatibility.
