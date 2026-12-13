# GX6605S build baseline and Qmax port plan

Updated: 2026-12-13

## What the upstream Linux example actually provides

The `Vincenzo-Petrolo/gx6605s_revival` repository is a Buildroot source tree, not merely a DOOM demo. It contains a GX6605S Buildroot configuration, Linux 4.9.56 configuration, a GX6605S device tree, a NationalChip framebuffer option, and Chocolate Doom packages.

Relevant upstream files:

- [Framebuffer defconfig](https://github.com/Vincenzo-Petrolo/gx6605s_revival/blob/master/configs/csky_gx6605s_fbcon_br_defconfig)
- [GX6605S device tree](https://github.com/Vincenzo-Petrolo/gx6605s_revival/blob/master/board/nationalchip/gx66xx/gx6605s.dts)
- [Kernel configuration](https://github.com/Vincenzo-Petrolo/gx6605s_revival/blob/master/board/nationalchip/gx66xx/gx66xx.config)
- [USB image layout](https://github.com/Vincenzo-Petrolo/gx6605s_revival/blob/master/board/nationalchip/gx66xx/genimage.cfg)
- [Board notes](https://github.com/Vincenzo-Petrolo/gx6605s_revival/blob/master/board/nationalchip/gx66xx/readme.txt)

The reference configuration enables:

- C-SKY CPU support.
- Linux kernel 4.9.56 and the `gx6605s` device tree.
- NationalChip framebuffer support.
- USB EHCI/OHCI support.
- evdev utilities.
- Chocolate Doom and a shareware WAD package.

The reference DTS declares 64 MiB RAM at `0x10000000`, a UART at 115200, USB controller registers, and five GPIO buttons mapped to arrow/enter key events. These are development-board addresses and wiring, not Qmax measurements.

The generated reference `usb.img` contains an 8 MiB FAT boot partition and a 512 MiB ext4 root filesystem. This is a USB storage image for the development board; it is not a receiver firmware and must not be written to the Qmax SPI flash.

## Why the reference image is not yet a Qmax image

The reference DTS has:

- `model = "NationalChip gx6605s"`
- `compatible = "natchip,gx6605s"`
- development-board GPIO button assignments
- a development-board UART mapping
- the reference framebuffer/USB register map

None of those facts proves that the Qmax board uses the same GPIO wiring, UART pins, HDMI initialization, reset sequence, RAM timing, or bootloader behavior. In particular, the five GPIO buttons in the reference DTS are not the Qmax infrared remote.

The reference project is therefore a strong kernel/build starting point, but its DTS and boot image are not safe drop-in artifacts for the receiver.

## Native first-game payload added to this repository

This branch adds `games/fb-snake.c`, a small direct-framebuffer Snake game:

- Draws to Linux `/dev/fb0` without SDL or a browser.
- Reads standard Linux key events from `/dev/input/event0` through `event31`.
- Supports arrow keys/WASD, Enter to restart after game over, and Escape to exit.
- Supports 16/24/32-bpp framebuffer modes.
- Does not write to SPI, NAND, or any persistent receiver storage.

An IR remote can control it only after a Qmax-compatible IR driver exposes remote buttons as Linux evdev key events. The application does not decode unknown IR signals itself.

A GitHub Actions workflow compiles the game with the host compiler as a source-level smoke check. That does not replace a C-SKY cross-build or hardware test.

## Implementation order

1. Use the reference Buildroot tree and defconfig as a build baseline, preserving its upstream provenance.
2. Port the device tree only after Qmax board-specific RAM, HDMI/framebuffer, USB, UART, and IR details are established.
3. Cross-compile the native Snake payload with the matching C-SKY toolchain (automated workflow added; result pending).
4. Validate the resulting kernel/userspace and input/framebuffer devices on a known-compatible development target or a non-destructive receiver boot path.
5. Only call the Qmax image bootable after a real HDMI and input test on the exact receiver board revision.

## Current status

- [x] Confirmed a full Buildroot baseline with a GX6605S framebuffer defconfig.
- [x] Located the exact reference DTS and kernel framebuffer configuration.
- [x] Added a small native framebuffer game payload.
- [x] Added host-compiler CI smoke-check workflow.
- [x] Host CI smoke-check passed on the earlier run (Ubuntu host compiler only).
- [ ] C-SKY cross-build workflow added; awaiting its first completed run.
- [ ] Qmax DTS is not yet known.
- [ ] Qmax USB boot is not confirmed.
- [ ] No Qmax boot image has been produced or tested.

## Safety / compatibility boundary

Do not use the reference `usb.img`, its DTS, or XBOOT's reference SPI layout as if they were built for the Qmax. Do not erase or replace the receiver's SPI flash based on the development-board examples. The original firmware is not required for the game source work, but preserving a recoverable copy is still prudent until a compatible boot path is proven.
