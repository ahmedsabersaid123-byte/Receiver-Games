# Qmax MST-999 H2 Mini board bring-up record

Target:
- Receiver: Qmax MST-999 H2 Mini
- SoC marking reported by the user: NationalChip GX6605S-NQ
- CPU family: C-SKY CK610M (SoC-family reference; exact silicon/board configuration still needs confirmation)
- Original firmware inspected: MST-999-H2-MINI_V3.55_03112026.bin
- Original firmware's partition-table arithmetic indicates a 4 MiB flash map. This is not a writable image layout specification.

## Known unknowns — must not be guessed

The following Qmax-specific values are not established:
- DDR type, size, timings, PHY parameters, and memory map.
- Exact board revision and SoC package/stepping.
- HDMI/VPU initialization and framebuffer register/pixel format.
- USB host controller wiring, power behavior, and boot policy.
- IR receiver register range, IRQ, clocks, pin mux, protocol and keymap.
- Exact bootloader image format, USB boot file layout, and service-loader variant.
- Whether the original kernel can be extracted and reused from the supplied update package.

## Build strategy

1. Use the Buildroot external tree in this repository to package the game application for a C-SKY Linux target.
2. Keep the generic application separate from board support.
3. Add a Qmax kernel/device-tree implementation only after board-specific values are established from matching source, schematics, or non-destructive device diagnostics.
4. First hardware milestone is a non-persistent boot test that displays a static HDMI test pattern. Only after that passes should evdev/IR and the game UI be tested.

## Explicitly not supported yet

This directory is a board-support skeleton, not a finished board port. It intentionally contains no fabricated DTS, DRAM init, IRQ, MMIO, clock, partition, or flash-write settings. It must not be used to produce or flash a Qmax image yet.

## Reference baseline reviewed

The C-SKY development-board comparison is documented in:
`reports/csky_reference_buildroot_dts_review_20261213.md`.

The reference DTS reports 64 MiB RAM and its own EHCI/OHCI, UART and GPIO setup. None of those values are asserted for this Qmax receiver.
