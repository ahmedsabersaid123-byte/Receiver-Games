# C-SKY cross-build procedure

Updated: 2026-12-13

## Purpose

The workflow `.github/workflows/csky-cross-build.yml` generates the C-SKY Linux toolchain from the GX6605S Buildroot reference project and cross-compiles `games/fb-snake.c`. It is a build-only validation step.

The fetched reference defconfig explicitly selects C-SKY and Buildroot's internal uClibc toolchain (`BR2_csky=y`, `BR2_TOOLCHAIN_BUILDROOT=y`). The upstream project describes its framebuffer configuration as a GX6605S development-board baseline. This is not proof that the Qmax receiver has identical board wiring or boot support.

## Run it

1. Open the repository's **Actions** tab.
2. Select **C-SKY cross-build Snake**.
3. Choose **Run workflow** on the `main` branch after this change is merged.
4. Wait for the job to finish.
5. Download the `receiver-snake-csky` artifact and inspect `build-info.txt` and `elf-header.txt`.

The workflow also runs when files under `games/` or the workflow itself change.

## What success proves

- Buildroot generated a C-SKY Linux toolchain from the reference defconfig.
- The Snake program compiled and linked as a C-SKY ELF executable.
- The workflow recorded the Buildroot source commit, compiler target, ELF header, and binary SHA-256.

## What success does not prove

- It does not prove the executable runs on the Qmax MST-999 H2 Mini.
- It does not prove Qmax HDMI/framebuffer, USB, IR, or evdev drivers are supported.
- It does not create or publish a Qmax boot image.
- It does not write to or modify the receiver.

The workflow intentionally uploads only the game executable and build metadata. It does not upload the development-board `usb.img`, and it does not flash any storage device.
