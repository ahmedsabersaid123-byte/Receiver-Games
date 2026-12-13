# GX6605S boot paths — implications for Qmax H2 Mini

Date: 2026-12-13
Branch: qmax-port-prep

## Executive finding

There are two distinct loading paths and they must not be conflated:

1. **GX6605S BootROM serial download:** the reverse-engineered `rva3/gx6605s-loader` describes a protocol that transfers a packed GxLoader image to the SoC. This is a temporary early-boot path, not proof that a normal XBOOT binary can be sent directly, and not proof of a Qmax-specific working image.
2. **SPI-resident bootloader USB boot:** the same project says the SPI bootloader is locked down but can boot from USB. The C-SKY GX6605S development-board documentation separately says its preinstalled SPI bootloader automatically detects a USB Linux image and boots it.

This makes USB boot a promising first route to investigate, while preserving the original SPI firmware. However, both references describe the GX6605S platform generally or a C-SKY development board, not the exact Qmax MST-999 H2 Mini PCB revision. Qmax USB boot is therefore **unverified**.

## Primary sources

- BootROM protocol reverse engineering: https://github.com/rva3/gx6605s-loader
  - Describes three protocol variants and transfer of a packed GxLoader image.
  - States SPI U-Boot is locked down but can boot from USB.
  - Does not provide evidence that Qmax accepts arbitrary USB images.
- C-SKY GX6605S development-board documentation: https://c-sky.github.io/docs/gx6605s.html
  - Reports GX6605S, 64 MB DDR2, EHCI/OHCI, HDMI framebuffer 1280x720, 4 MB SPI.
  - Says the preinstalled SPI bootloader automatically detects Linux on USB.
  - This is a development board, not Qmax; its memory timings, HDMI setup, USB power, and boot policy cannot be copied blindly.
- GXDownloader community compatibility listing: https://arabelectro.com/threads/1008/
  - Lists QMAX 999 H2 MINI among devices for GXDownloader_boot_V1.0.3.2.
  - Supports the existence of a service/download path for the model family, but is community evidence and may not cover every PCB revision.
- Open-source GX series downloader: https://github.com/matu6968/libre-gxdl
  - Useful protocol research, but its listed hardware tests are GX6702/GX6706, not this Qmax GX6605S board. Do not treat it as a validated Qmax utility.
- GX6605S XBOOT fork: https://github.com/GX-OSS/xboot-gx6605s
  - Provides reusable graphics/HDMI/framebuffer and platform code, but the checked-in machine is a development platform and its startup path reads XBOOT from SPI NOR.

## Recommended project direction

Prioritize a **non-destructive USB-boot feasibility investigation** before designing a serial flash workflow:

1. Identify the exact Qmax PCB revision, RAM and SPI flash markings from existing board photos/records.
2. Compare the Qmax firmware/bootloader evidence with the documented GX6605S USB boot behavior. Do not assume identical boot policy.
3. Inspect the C-SKY Buildroot USB image build configuration and boot files to learn what its bootloader expects. Treat it as a reference, not a ready-to-use Qmax image.
4. Prepare a Qmax-specific minimal Linux/Buildroot test image only after memory, HDMI and USB controller parameters are evidenced.
5. Keep all SPI erase/program/write functionality out of the first test. Do not replace the receiver bootloader.
6. Only after a temporary boot and HDMI test succeeds, add a minimal game loop and input support.

## First milestone

A verified test pattern on HDMI, booted without modifying SPI flash. The first game (Snake) comes only after video output and a safe input path are confirmed.

## Safety / evidence boundary

- No pinout or signal-level assumptions for the three-pin service connector.
- No generic DB9/TTL wiring table is accepted as Qmax-specific evidence.
- No flashing, erasing, partition writing, OTP access, or unknown bootloader commands.
- A source saying “GX6605S supports USB boot” is not proof that this Qmax board does.
- A successful cross-compile is not proof that the image boots on the receiver.


## Buildroot reference image structure

The C-SKY quick-run guide describes the generated `usb.img` as a complete USB-disk image composed of a FAT boot partition containing `uImage` (Linux kernel) and `gx6605s.dtb` (device tree), plus an ext2/ext4 root filesystem image. It also documents a separate `csky_gx6605s_fbcon_defconfig` intended for HDMI framebuffer console output, while the default defconfig uses serial console.

Source: https://github.com/c-sky/c-sky.github.io/blob/master/docs/quick-run.md

This gives us a concrete reference architecture for a later Qmax Buildroot port: kernel + Qmax-specific device tree + root filesystem, with HDMI framebuffer enabled. It is not a ready-to-use image: the reference DTB, bootloader assumptions, DRAM settings, HDMI mode and USB behavior belong to the C-SKY development board and must be replaced/validated for Qmax.

## Updated priority

A Buildroot/Linux USB image is currently a more evidence-backed path to a multi-game platform than trying to adapt the XBOOT SPI startup path first. Keep XBOOT graphics code as a possible reference, but investigate the C-SKY Buildroot kernel/device-tree path as the primary route. No image is yet Qmax-compatible.
