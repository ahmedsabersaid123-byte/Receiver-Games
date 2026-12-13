# Native framebuffer Snake

A small Linux game for the Receiver Games project. It draws directly to
`/dev/fb0` and reads Linux key events from `/dev/input/event0` through
`/dev/input/event31`. It does not need SDL, X11, a browser, or a desktop.

## Controls

- Arrow keys or WASD: move.
- Enter: restart after game over.
- Escape: exit.

An infrared remote can control the game only if the receiver's Linux IR driver
exposes its buttons as standard Linux input events. This program does not
decode raw IR signals or guess the receiver's IR protocol.

## Build

Native build on a Linux host:

```sh
make
```

Cross-build when a compatible C-SKY toolchain is available:

```sh
make CROSS_COMPILE=csky-linux-
```

The exact cross-compiler prefix depends on the toolchain package.

## Runtime requirements

- Linux framebuffer at `/dev/fb0` (16, 24, or 32 bits per pixel).
- Linux evdev input device at `/dev/input/event*`.
- Permissions to read the input device and write the framebuffer.

## Important hardware limitation

This application is a native game payload, not a boot image. It can only run
after a compatible Linux kernel has initialized the Qmax board's RAM, HDMI
framebuffer, and input devices. The existing C-SKY development-board device
tree is not a Qmax device tree, so this source must not be treated as proof
that the receiver is ready to boot Linux.
