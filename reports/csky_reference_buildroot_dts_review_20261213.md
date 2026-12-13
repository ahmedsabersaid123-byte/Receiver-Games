# C-SKY GX6605S reference Buildroot/DTS review — 2026-12-13

## Sources inspected

- C-SKY Buildroot repository, branch `master_backup`, commit:
  `a6436748da8ece8865971fd303aa43c41d436294` (2019-08-22).
- Reference defconfig:
  `configs/csky_610_gx6605s_4.9_uclibc_br_defconfig`.
- Reference DTS:
  `board/nationalchip/gx66xx/gx6605s.dts`.
- C-SKY GX6605S board documentation:
  https://c-sky.github.io/docs/gx6605s.html

## What the reference files establish

- The reference build uses C-SKY architecture and selects the CK610 variant.
- The reference kernel is Linux 4.9.56 with the `gx66xx` kernel defconfig and a GX6605S device tree.
- The reference DTS declares memory at `0x10000000` with size `0x04000000` (64 MiB).
- It declares EHCI/OHCI controller regions and IRQs, a serial console at 115200, GPIO keys and LEDs.
- The C-SKY board documentation describes a 64 MiB DDR2 development board and a bootloader that can detect Linux on USB.

## Why these values are not copied to Qmax

These are explicitly development-board files. The Qmax firmware inspection recorded a different Linux bootargs string (`mem=32M videomem=32M`), and the exact interpretation of that split has not been established. This alone is enough to reject blindly copying the 64 MiB reference memory node. The reference DTS also describes GPIO buttons rather than the Qmax IR receiver, and its HDMI/framebuffer setup is not proof of the Qmax VPU wiring or mode.

No reference DTS address, memory size, IRQ, clock, GPIO, USB boot policy, or image layout is being treated as a Qmax value.

## Project decision

- Pin the known C-SKY Buildroot source commit only for a **userspace cross-build smoke test**.
- The added `qmax_userspace_smoke_defconfig` deliberately does not enable a kernel or create a bootable disk image.
- A Qmax-specific kernel/DTS remains blocked on exact board-specific DRAM, HDMI, USB, and IR information.
- The reference board's serial/flash helper files are not part of the Qmax image workflow and must not be sent to this receiver.

## References

- https://github.com/c-sky/buildroot/tree/master_backup
- https://github.com/c-sky/buildroot/blob/master_backup/configs/csky_610_gx6605s_4.9_uclibc_br_defconfig
- https://github.com/c-sky/buildroot/blob/master_backup/board/nationalchip/gx66xx/gx6605s.dts
- https://c-sky.github.io/docs/gx6605s.html
