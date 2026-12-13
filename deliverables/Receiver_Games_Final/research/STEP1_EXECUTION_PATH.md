# Step 1 — Finding a verified program-execution path

Date: 2026-12-13

## Goal

Determine whether the Qmax MST-999 H2 Mini can run a separate game program without replacing its firmware or writing to SPI flash.

## Confirmed receiver-specific evidence

- Receiver model: Qmax MST-999 H2 Mini.
- Main SoC marking from the previously supplied board photo: NationalChip GX6605S-NQ.
- A previously reported PCB marking is SN0960F20200113, but the exact board revision is not yet independently matched to a complete hardware document.
- The nearby 8-pin IC was read from the photo as `5815M DG671`; its identity and whether it is the SPI flash have not been verified.
- No receiver-specific evidence currently proves Linux, eCos, an application loader, USB boot, or a supported way to launch an external executable.

## What the GX6605S reference development board proves

The C-SKY GX6605S development-board documentation identifies:
- NationalChip GX6605S SoC;
- C-SKY ISA V1 / CK610M CPU;
- a 64 MB DDR2 memory configuration;
- HDMI framebuffer support (1280×720);
- USB 2.0 and a serial debug console;
- a Linux/Buildroot development path.

The reference board's documented run path boots a Linux image from USB and uses a serial console at 115200 8-N-1. Its SPI flash stores the bootloader and media-player solution. This demonstrates that the SoC family can be used in a Linux system, but it does **not** demonstrate that the Qmax receiver has the same bootloader, board wiring, memory configuration, drivers, or runtime.

Primary reference:
- https://c-sky.github.io/docs/gx6605s.html
- https://github.com/c-sky/c-sky.github.io/blob/master/docs/gx6605s.md

Supporting Buildroot documentation:
- https://lists.buildroot.org/pipermail/buildroot/2017-March/173987.html
- https://github.com/Sl0v3C/csky_buildroot_yy/blob/master/board/nationalchip/gx66xx/readme.txt

## Current conclusion

**Promising architecture lead, but no verified execution method for the Qmax yet.**

The reference board provides a known C-SKY/Linux toolchain and a known HDMI framebuffer implementation to study. We must not assume its Linux image or drivers can be used on the receiver.

## Evidence needed to close Step 1

Obtain receiver-specific, read-only evidence for:
1. The actual runtime/boot messages (if a documented diagnostic console is available).
2. The exact board revision and identification of the 8-pin memory/flash device.
3. Whether the existing firmware exposes a documented application interface or supports launching a program from removable storage or RAM.
4. The CPU ABI and executable format expected by the actual runtime.

## Safety boundary

Do not write, erase, or reprogram SPI flash; do not replace the bootloader; do not try a development-board image on the receiver. No installable receiver image is available. Any temporary execution path must first be demonstrated as read-only/non-persistent and specific to this board.

## Confidence

- GX6605S reference board supports Linux/Buildroot and HDMI framebuffer: **high**, for that reference board.
- Qmax uses GX6605S-NQ: **high**, based on the supplied chip photo.
- Qmax uses the same Linux runtime, ABI, memory layout, bootloader, or framebuffer as the reference board: **unknown / unproven**.
