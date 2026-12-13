# Qmax MST-999 H2 Mini — Serial loader research
Date: 2026-12-13
Branch: qmax-port-prep

## Finding

A recent Egyptian receiver-repair forum post for GXDownloader_boot V1.0.3.2 explicitly lists **QMAX 999 H2 MINI** among supported receiver models. The post describes the loader as supporting GX6605S/GX6605 and says the update interface may be an RS232 cable or USB-to-TTL adapter. This is the strongest model-specific evidence found so far that the Qmax H2 Mini family has a GX serial service-loader path.

Source: https://arabelectro.com/threads/1008/
Relevant statements: GX6605S/GX6605 support; QMAX 999 H2 MINI appears in the compatibility list.
Evidence quality: community repair post, not a manufacturer schematic or a test on this exact physical unit. The exact board revision and electrical interface remain unverified.

## Open protocol research

1. https://github.com/rva3/gx6605s-loader
   - Reverse-engineers the GX6605S BootROM upload protocol used to load a packed GxLoader image.
   - Documents multiple protocol variants.
   - Explicitly distinguishes loading a helper/bootloader from subsequently booting an operating system.
   - Notes that the SPI-resident bootloader may support USB boot, while the loaded U-Boot/GxLoader does not necessarily offer arbitrary RAM boot.
   - This is directly relevant to the GX6605S family, but does not prove which variant the Qmax board uses.

2. https://github.com/matu6968/libre-gxdl
   - Open-source reimplementation of the NationalChip GX downloader.
   - README says tested on GX6702 and GX6706; GX6605S support must not be assumed from that statement.
   - Documents read and write operations, but write/erase commands are explicitly destructive.
   - Its protocol document is based on other GX board families, so it is a reference for architecture, not a ready-made Qmax tool.

3. https://github.com/c-sky/tools/tree/master/gx6605s
   - Contains GX6605S-specific serial downloader material and a 4 MiB SPI example.
   - This strengthens the case that serial downloading exists for GX6605S, but the example is a development board and does not establish the Qmax partition map or pinout.

## What this means for Receiver Games

The likely architecture is:

- Receiver UART/serial interface -> GX BootROM handshake.
- A compatible GX6605S helper image is transferred to RAM.
- The helper presents a GxLoader command environment.
- A separate, later operation may read or write SPI flash, depending on commands and board support.

This is **not** the same as sending an arbitrary XBOOT image directly over three pins. We must first identify the physical interface and the exact board/loader variant, then establish a non-destructive way to inspect the device. No write operation is part of this research stage.

## Hard safety and compatibility blockers

- The receiver's 3-pin connector is not yet mapped. Do not assume pin order, TX/RX/GND, or voltage level.
- "RS232" printed in a product description does not prove whether the board exposes true bipolar RS-232 levels or logic-level UART.
- A USB OTG adapter is not a serial level converter.
- Never connect the phone/adapter until the connector pinout and electrical levels are independently confirmed.
- Do not run serialdown, flash erase, flash eraseall, usbdown, or any unknown bootloader command.
- Do not use a donor firmware or another model's boot file as if it were Qmax-compatible.
- The forum compatibility list does not establish that every hardware revision sold as QMAX 999 H2 MINI uses the same connector wiring or loader profile.

## Next research milestone

Find a trustworthy pinout/electrical-level reference for the exact Qmax MST-999 H2 Mini board revision, and inspect whether the supplied original firmware or publicly available GX6605S loader metadata can identify the board-specific loader profile. Only after that should we plan a receive-only identification test. No wiring instructions or flashing steps are authorized by the current evidence.

## Conclusion

Serial service loading is now a **credible route worth pursuing**, not a guess. It is not yet a verified safe route on this exact receiver, and it does not yet prove that a custom XBOOT build can be launched or installed.

## Additional cross-check found

A second receiver-software archive independently lists **Qmax H2 Mini** in the compatible-device list for GXDownloader_boot_V1.0.3.2:
https://masrawysat.com/loader/49/gxdownloader-boot-v1-0-3-2-gx6605s

The public C-SKY tools repository contains the GX6605S generic SPI helper file referenced by this loader family:
https://github.com/c-sky/tools/blob/master/gx6605s/gx6605s-generic-sflash.boot
The related GX6605S README describes a serial-downloader workflow for a 4 MiB SPI development-board image. This is evidence of the helper's GX6605S purpose, not proof that its board settings or any supplied image are appropriate for this Qmax unit.

The two community compatibility listings increase confidence that a GX6605S serial service path exists for the H2 Mini product family. They still do not identify the three-pin connector's electrical levels or pin order on this physical unit.
