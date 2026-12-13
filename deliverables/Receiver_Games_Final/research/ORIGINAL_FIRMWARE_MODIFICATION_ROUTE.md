# Original-firmware modification route (research)

Date: 2026-12-13

## Decision

Prioritize a minimal modification of the receiver's own GX6605S firmware over replacing its operating system.

Public GX6605S firmware-editing references describe a vendor-family workflow:
- unpack the original firmware container into partitions;
- edit supported resources inside ROOT (commonly CRAMFS/theme/keymap resources);
- repack the original container while recalculating its table/partition checksums.

This is materially closer to the user's goal than building a new Linux image. It does **not** yet prove that arbitrary executable code or a game launcher can be added to this Qmax firmware.

## New important finding: likely eCos application architecture

A separate collection of unpacked GX6605S firmware dumps documents a common architecture in which:
- KERNEL contains a ROMFS wrapper with an LZMA-compressed `ecos.bin` application;
- ROOT is a CRAMFS filesystem holding menu/theme/configuration resources;
- the CRAMFS filesystem is mounted by the application (examples document `/home/gx`).

This is a much stronger lead than assuming the receiver runs Linux. It is still evidence from other GX6605S board/firmware variants, not proof of the exact Qmax V3.55 runtime.

Implication for Receiver Games:
- Editing ROOT may let us customize visible menu/theme resources.
- A real Snake/Tetris game needs executable code and input/display access. If Qmax V3.55 also uses the documented eCos layout, the game must integrate with that eCos application/runtime or use an existing app/plugin interface; a Linux ELF or merely dropping a binary into CRAMFS will not work.
- The opaque KERNEL partition is now the key research target. We need identify its container/compression and application format before deciding how to integrate games.

Reference with multiple GX6605S dumps and partition/application analysis:
- https://falconskytechpk.com/gx6605s-all-versions-dump

## Evidence

1. GX6605S unpack/repack guides describe editing ROOT and rebuilding the firmware container:
   - https://blog.trackandplay.com/p/software-editing-tools-2020.html
   - https://masrawysat.com/vb/showthread.php?p=1046227822&s=74d1a31cdfca4eb9c9974a90f17f4a8b
2. A GX6605S firmware customization guide describes extracting ROOT, changing a keymap resource, then repacking:
   - https://ahmed2010.ahlamountada.com/t32711-%D8%A7%D9%84%D9%8A%D9%83%D9%85-%D8%B4%D8%B1%D8%AD-%D9%85%D8%B5%D9%88%D8%B1-%D9%84%D8%B7%D8%B1%D9%8A%D9%82%D8%A9-%D8%AA%D8%AD%D9%88%D9%8A%D9%84-%D8%A7%D9%84%D8%B3%D9%88%D9%81%D8%AA-%D9%84%D9%84%D8%B1%D8%B3%D9%8A%D9%81%D8%B1%D8%A7%D8%AA-%D8%A7%D9%84%D9%85%D8%B9%D8%A7%D9%84%D8%AC-gx6605s
3. The Qmax MST-999 H2 Mini is listed as a GX6605S model and firmware update instructions describe USB update through its own menu:
   - https://khandishnetwork.net/product/qmax-mst-999-h2-mini
   - https://zeinsatstore.com/download/ahdth-soft-rsmy-ghaz-kyomaks-alasdar-alqdym-qmax-m-153

These are community/vendor-download references, not an official Qmax SDK or a guarantee that every firmware revision accepts modified images.

## What the currently analyzed V3.55 image tells us

- ROOT contains a valid CRAMFS filesystem and a small set of visible UI/configuration assets.
- The extracted ROOT did not expose an obvious application binary or game runtime.
- The visible ROOT is not evidence that the launcher executable is stored there; the actual menu/runtime may be in the opaque KERNEL partition or proprietary firmware components.
- The original image is 3,277,056 bytes and its DATA area appears truncated relative to the partition map previously reported. A repack must not be attempted from an incomplete partition set.

## Firmware container tooling lead

A GX6605S unpack/repack utility is documented as supporting some GX6605S firmware, especially 4 MB variants. Its example log reports partition version 102, six partitions, write-protect enabled, and table CRC32. The author explicitly warns that it does not support every firmware variant and may fail on some 8 MB formats.

Source:
- https://blog.trackandplay.com/p/software-editing-tools-2020.html

The Qmax firmware's reported partition layout is compatible in broad shape with a 4 MB GX6605S family image, but its actual file is 3,277,056 bytes and the available DATA region appears truncated. Therefore the utility's compatibility with this exact image is **not established**. The correct next engineering milestone is to reproduce a no-change unpack/repack and verify every header, partition boundary, size and checksum offline. No output from this utility should be installed merely because it produces a BIN.

## Safe engineering sequence

1. Obtain a complete, exact-revision original firmware image and retain it unchanged.
2. Reproduce unpack -> repack of an **unchanged** image and compare the resulting partition map, sizes, checksums, and headers. Do not install it.
3. Determine whether ROOT contains editable UI assets that the existing launcher actually loads.
4. Identify the KERNEL container and whether it contains eCos or another runtime; do not assume Linux.
5. If the runtime is eCos, determine the supported app integration path and required GX6605S display/IR APIs from matching SDK evidence.
6. Only after exact-board compatibility and recovery are established should a modified image be considered for device testing.

## Current status

- Promising route: modify the existing GX6605S firmware container, preserving its original boot/kernel and supported partition structure.
- Strong family-level lead: GX6605S firmware may use an eCos application in a compressed KERNEL/ROMFS partition and CRAMFS ROOT for UI resources.
- Not yet achieved: successful lossless repack of this exact Qmax V3.55 file; confirmed launcher resource format; confirmed eCos/app ABI; executable loading; working Snake/Tetris on the receiver.
- No modified firmware is supplied by this research note.


## Second reverse-engineering lead: KERNEL may be LZMA-wrapped eCos, not encrypted

A reverse-engineering discussion for another GX6605 firmware reports this sequence:
- unpack the firmware into BOOT/KERNEL/ROOT/etc.;
- remove an 8-byte KERNEL wrapper/header;
- the remaining payload is LZMA-decompressed;
- the decompressed payload is still an eCos application image, not a normal Linux executable.

This is consistent with the separate GX6605S dumps that identify `ecos.bin.lzma` inside a ROMFS KERNEL partition. It offers a concrete explanation for why the Qmax KERNEL looked high-entropy and lacked an obvious filesystem signature: the compression stream may be nested behind a vendor header. It is **not yet confirmed** for Qmax V3.55.

References:
- https://reverseengineering.stackexchange.com/questions/21298/how-to-extract-dvb-firmware-bin-file/27799
- https://falconskytechpk.com/gx6605s-all-versions-dump

This changes the investigation priority: inspect the KERNEL's own container/header and search for ROMFS/LZMA structure before calling it encrypted. The earlier entropy observation alone cannot distinguish encryption from compressed data.

## What this means for the games

The best near-term possibility is not to replace the receiver's OS:
1. Preserve the stock bootloader and eCos application.
2. Understand whether the stock eCos application reads UI resources and key maps from ROOT/THEME.
3. Find whether it has an existing game/app module mechanism, or a documented way to register another eCos task/module.
4. If no extension interface exists, a game would require a carefully scoped change to the eCos application itself; changing only ROOT can alter the look/menu resources but cannot create executable game behavior.

A visual-only menu prototype and a functioning game are separate milestones. We should not claim the latter from a successful ROOT repack.
