# Receiver Games Buildroot external tree

This external tree adds the Receiver Games userspace package to a Buildroot checkout.

## Contents
- `external.desc`, `Config.in`, `external.mk`: Buildroot external-tree metadata.
- `package/receiver-games/`: package recipe that cross-compiles and installs the framebuffer app to `/usr/bin/receiver-games`.
- `apps/receiver-games/LICENSE`: MIT license for the application source.
- `board/qmax/mst999-h2-mini/`: Qmax board bring-up notes and a generic Linux feature fragment.

## Attach to Buildroot

From a Buildroot source directory, configure the external tree:

```sh
make BR2_EXTERNAL=/absolute/path/to/Receiver-Games/buildroot-external menuconfig
```

Then enable:
`Target packages -> Receiver Games -> receiver-games`

The package source is taken locally from this repository's `apps/receiver-games` directory. The package requires a C-SKY-capable Buildroot toolchain when targeting the receiver.

## Critical target limitation

This is **not a complete Qmax defconfig and does not create a Qmax-bootable image**. The C-SKY GX6605S development-board defconfig/DTS is not reused as a Qmax board definition. Qmax DRAM, HDMI, USB, IR and bootloader details remain unverified. Do not flash any generated image to the receiver.
