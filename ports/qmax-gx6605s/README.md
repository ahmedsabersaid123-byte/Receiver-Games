# Qmax MST-999 H2 Mini — XBOOT port preparation

Status: **source-preparation only; not a bootable image**.

Target reported by the owner:
- Receiver: Qmax MST-999 H2 Mini
- SoC marking/identification: NationalChip GX6605S-NQ
- Existing firmware must remain untouched until a proven, reversible loading path exists.

## What we can reuse from XBOOT

Upstream source reviewed: https://github.com/GX-OSS/xboot-gx6605s (MIT-licensed fork).

Potentially reusable after validation:
- GX6605S CPU/clock and register definitions.
- DRAM controller and PHY initialization *as reference only*.
- VPU, HDMI, OSD and framebuffer drivers.
- Generic XBOOT GUI, input, Lua application engine and USB host stack.

Preserve original SPDX/license notices and copyright attribution when copying code.

## Blocking incompatibilities / unknowns

1. The checked-in machine is explicitly named **C-Sky CK610m Development Platform**, not Qmax.
2. `start.S` contains a NationalChip BootROM preload marker at vector offset 0x04, then a preload path that calls `sys_copyself()`.
3. `sys_copyself.c` reconfigures clocks and DRAM, then calls `sys_spinor_init()` and reads the XBOOT image from SPI NOR into `DRAM_BASE`. This is not a USB-loader implementation.
4. `sys-dram.c` hardcodes DDR2 controller/PHY tables for 400 or 533 MHz and currently ignores the return value of `dramc_wait_ready()`. These values are not verified for the Qmax PCB.
5. `gx6605s.h` assumes DRAM at 0x90000000 and contains fixed peripheral mappings. They must not be treated as confirmed Qmax memory/MMIO values.
6. `immortal-sword.json` configures a 1920x1080@60 framebuffer and an 8 MiB SPI partition. Neither setting is verified for this receiver; public device references point to a 4 MiB SPI part.
7. The Qmax board revision, exact RAM capacity/type/timings, SPI part and partition map, HDMI wiring/clocking, USB host power/port configuration, and safe BootROM download procedure remain unverified.

## Port strategy

Do not modify or build the upstream development-board configuration as if it were Qmax firmware.

The first Qmax-specific port should be isolated and should:
- keep all SPI erase/program/write functionality excluded;
- avoid any assumed SPI partition layout;
- not run the development-board DRAM table until the Qmax RAM configuration is evidenced;
- use a verified, temporary BootROM download/debug route before any persistent installation;
- add Qmax-specific machine identity, memory map, HDMI mode, USB host and input configuration only from confirmed board evidence;
- include a recovery path that leaves the original receiver firmware intact.

## Current deliverable

This branch records the port plan and the source-level blockers. It intentionally contains no guessed DRAM values, no flash writer, and no purported firmware binary.

A complete image cannot honestly be called ready until the board configuration and a non-destructive loading path are confirmed and a reproducible cross-build succeeds. A successful compile alone would still not prove that the image boots on the receiver.


## Remote-first control requirement

The original Qmax receiver remote is the required primary controller. USB keyboard/gamepad support is optional and must not block startup or gameplay when absent.

Planned input flow:
- Bring up a verified Qmax-compatible IR receiver driver and expose raw received codes for diagnostics.
- Provide an IR test page that displays the actual received code; do not assume a protocol or copy a keymap from a visually similar remote.
- Before first gameplay, run a controller calibration wizard: prompt for a logical action, capture a remote press, display the captured code, ask for a second press to confirm, then persist the mapping.
- Store a global default mapping and allow per-game overrides. Games consume logical actions through a common input layer rather than hard-coding IR scancodes.
- Handle IR repeat behavior separately from keyboard key-up/down semantics.

## Non-destructive bring-up policy

Do not format, erase, or reflash the receiver's original firmware during development. First investigate and, if confirmed on this exact Qmax board revision, test a USB-boot or temporary-loading path that leaves internal SPI untouched. The C-SKY development-board USB-boot documentation is not proof that Qmax supports the same behavior. If no temporary path is proven, stop and establish a verified backup and recovery procedure before considering any persistent installation. No guessed board configuration or development-board image may be flashed.
