# Remote-control-first input plan for Qmax GX6605S

Date: 2026-12-13
Branch: qmax-port-prep

## User requirement

- The original receiver remote is the **primary and mandatory** game controller.
- USB keyboard/gamepad/mouse support is optional secondary input.
- The game menu and all core navigation must remain usable with the remote alone.

## Strong GX6605S evidence

A public GX6605S Linux firmware build issue includes a real boot log from a GX6605S receiver. The log reports:

```
Nationalchip IRR Driver
input: goxceed remote control as /class/input/input0
```

This is direct evidence that at least one GX6605S Linux kernel build has a NationalChip IR receiver driver that registers a Linux input device. It is not proof that the same binary, driver revision, remote scancodes, or board configuration works on this Qmax PCB.

Source: https://github.com/McMCCRU/gx6605s_linux_fw_build/issues/3

The C-SKY GX6605S development board documents USB EHCI/OHCI and HDMI framebuffer support, and its quick-start uses a USB keyboard. This supports USB as an optional secondary input path on the reference board, not a Qmax-specific guarantee.

Source: https://c-sky.github.io/docs/gx6605s.html

## Linux input architecture

Use the Linux input subsystem as the common interface:
- IR receiver driver registers the remote as an input device.
- Remote scancodes are mapped to standard key codes (KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_OK, KEY_BACK, KEY_MENU, etc.).
- The game/menu reads input events through evdev (/dev/input/eventX) or an equivalent input library.
- USB HID keyboard/gamepad drivers register additional input devices through the same input layer.

Linux RC core documentation explains scancodes, protocol decoding, keymap mapping and repeat handling. NEC is common, but the Qmax remote protocol must be discovered rather than assumed.

Source: https://www.kernel.org/doc/html/v6.15/driver-api/media/rc-core.html

## Required implementation behavior

1. Boot to a menu navigable with remote only.
2. Support directional navigation, OK/select, Back/Exit, Menu and Play/Pause where available.
3. Handle IR repeat codes so holding a direction repeats at a controlled rate; avoid assuming keyboard-style key-up events.
4. Make key mapping configurable, because Qmax remotes and firmware variants may differ.
5. Provide an on-screen remote test page showing received key names/scancodes to identify the actual handset mapping.
6. USB keyboard/gamepad support is optional and must not block boot or menu use if no USB device is connected.
7. Use a unified input abstraction so IR and USB controls can operate the same menu/game actions.

## Important conflict / caveat

The firmware builder repository README says its SAT>IP image has no video, remote control or menu support. However, an issue boot log from a GX6605S receiver shows the NationalChip IRR driver registering an input device. Therefore, reuse the log as proof that an IR driver exists in at least one GX6605S kernel configuration, but do not claim that the full SAT>IP image provides a usable game remote or that the driver is already integrated in our target Buildroot branch.

## Next research tasks

- Inspect the GX6605S kernel source/config for the NationalChip IRR driver and identify its source path and Kconfig symbol.
- Inspect device-tree or board setup for IR pin/clock/interrupt configuration. Do not infer the pin from the front-panel cable labels.
- Determine how the IR driver exposes input events and whether a remote keymap is built in or supplied separately.
- Inspect C-SKY Buildroot defconfig for USB HID keyboard and gamepad support as optional features.
- Keep Qmax-specific hardware parameters marked unknown until corroborated by its exact board revision/source.

## Acceptance tests

- With no USB accessories attached, the original remote can navigate the full menu.
- Every required remote key is identified and mapped correctly.
- Holding a direction repeats smoothly without runaway navigation.
- A USB keyboard, if attached, can optionally navigate the same menu.
- No USB accessory is required to start or play the first game.


## Newly found driver source and build requirements

A separate public NationalChip kernel tree contains the actual driver source:

- Driver directory: https://github.com/jason-go/RDK-V-linux-4.9.y/tree/master/drivers/misc/nationalchip/gx_irr
- Main implementation: `gx_irr_pt2264.c`
- Platform wrapper: `gx_irr.c`
- Kconfig symbol: `CONFIG_GX_IRR`
- Device-tree compatible string: `nationalchip,gx-irr`

The source registers an input device named `goxceed remote control` and emits Linux `EV_KEY` events through `input_report_key()`. It contains protocol parsing routines including NEC, but that does not establish which protocol the Qmax remote uses.

Important keymap detail: the driver declares a `keymap` module parameter. Its keymap initializer returns without creating mappings if that parameter is absent. Therefore, enabling `CONFIG_GX_IRR` alone is not enough to guarantee usable buttons; we must supply and validate a keymap for the actual remote.

The matching C-SKY device-tree example `gemini_generic.dts` has a `nationalchip,gx-irr` node with a register range, interrupt, and clock properties. These values belong to that example platform and **must not be copied to Qmax** without matching its board documentation or verified hardware data.

The C-SKY upstream `gx66xx_defconfig` already enables `CONFIG_INPUT_EVDEV=y`, which is suitable for exposing input devices as `/dev/input/event*`. It enables USB EHCI/OHCI, but does not list `CONFIG_USB_HID`; our custom config should explicitly enable USB HID + generic HID if we decide to offer optional USB keyboard/gamepad input. A related NationalChip `taurus_softap_defconfig` enables `CONFIG_GX_IRR=y` but has evdev disabled, showing why both the IR driver and the event interface must be checked.

References:
- Driver Kconfig: https://github.com/jason-go/RDK-V-linux-4.9.y/blob/master/drivers/misc/nationalchip/Kconfig
- Driver implementation: https://github.com/jason-go/RDK-V-linux-4.9.y/blob/master/drivers/misc/nationalchip/gx_irr/gx_irr_pt2264.c
- Platform wrapper: https://github.com/jason-go/RDK-V-linux-4.9.y/blob/master/drivers/misc/nationalchip/gx_irr/gx_irr.c
- Example device tree: https://github.com/jason-go/RDK-V-linux-4.9.y/blob/master/arch/csky/boot/dts/gemini_generic.dts
- C-SKY GX66xx defconfig: https://github.com/c-sky/linux-4.9.y/blob/master/arch/csky/configs/gx66xx_defconfig
- Related config with GX_IRR enabled: https://github.com/jason-go/RDK-V-linux-4.9.y/blob/master/arch/csky/configs/taurus_softap_defconfig

## Updated engineering decision

- Treat the NationalChip GX_IRR source as a candidate driver to port into the C-SKY kernel branch, not as a ready-made Qmax driver.
- Do not transplant the example device-tree address, interrupt, or clock values to Qmax.
- Keep the original remote as the required primary controller.
- Add an explicit keymap configuration and a remote-test screen before declaring remote support complete.
- Enable evdev and optional USB HID in our own kernel config; do not rely on defaults from unrelated board configs.
- The next blocker is Qmax-specific IR hardware description (register/IRQ/clock/pin routing) and actual handset scancode/keymap validation.


## Portability check against the upstream GX6605S device tree

A direct check of the upstream C-SKY file `arch/csky/boot/dts/gx6605s.dts` found EHCI/OHCI nodes and GPIO buttons for the development board, but **no `gx_irr` / `nationalchip,gx-irr` node**.

Source: https://github.com/c-sky/linux-4.9.y/blob/master/arch/csky/boot/dts/gx6605s.dts

This is a key limitation: the `gemini_generic.dts` IR node found in the separate NationalChip kernel tree is for a different named platform, not proof of the GX6605S/Qmax IR register address, IRQ, or clock. Do not transplant those properties.

The IR driver also calls `gx_chip_id_probe()`. That helper exists in the NationalChip kernel tree's `gx_chip_id.c`, but a search of the upstream C-SKY `linux-4.9.y` tree did not find the same symbol. The helper's GX6605S path also depends on the `chipid=0x6605` kernel command-line value. This is another porting dependency to resolve rather than silently assume.

## Revised blocker

We have found the likely driver family and its input-event behavior, but still do not have a proven GX6605S/Qmax device-tree description for the IR block. The next engineering task is to obtain the correct IR node parameters for this exact SoC/board revision (or identify them from trusted matching source/firmware documentation) before adding the driver to a boot image. No register address, IRQ, clock, or pin mux should be guessed.


## New diagnostic path: read decoded remote codes before assigning a keymap

The NationalChip driver source provides a useful discovery path:

- Its IRQ handler decodes an IR packet into `info->key_code` and pushes that 32-bit value into an internal FIFO **before** looking up the configured keymap.
- The same driver registers a misc device named `gxirr0`; its read operation drains the FIFO and returns the decoded code.
- If no keymap parameter is supplied, `irr_keymap_init()` returns without adding mappings and `irr_get_key()` finds no match. In that state, the driver can still place decoded codes in its misc FIFO, while no mapped Linux `EV_KEY` event is emitted.
- Therefore, once the driver is correctly initialized on a verified board, a small diagnostic program can read the misc device (normally exposed as `/dev/gxirr0`) and display each decoded code. We can then create the keymap for the user's actual remote without guessing its protocol/key values.
- This is a source-level capability, not a claim that `/dev/gxirr0` exists on the current receiver or that this driver can already initialize on Qmax.

Source implementation: https://github.com/jason-go/RDK-V-linux-4.9.y/blob/master/drivers/misc/nationalchip/gx_irr/gx_irr_pt2264.c

## More precise hardware dependencies

The candidate driver obtains its IR register range from the Device Tree memory resource, the interrupt from the Device Tree IRQ, and both `clock-frequency` and `system-clock-frequency` from Device Tree properties. It then maps the register range and configures the IR divider. The code also calls a chip-identification helper before pin-mux handling.

This confirms that the missing Qmax-specific Device Tree information is a real initialization dependency, not merely a documentation preference. Do not create a guessed node or run this driver against guessed MMIO/IRQ/clock values.

## Reference schematic finding

The published C-SKY GX6605S development-board schematic labels an SoC signal `IR` (pin label 68) and shows the SoC's IR-related signal separately from the user-key GPIOs. This supports the general architecture of an IR receiver signal entering the GX6605S IR input block. It is a reference development-board schematic, not the Qmax PCB schematic; the pin label must not be used as a physical probing/wiring instruction for Qmax.

Source PDF: https://dvbpro.ru/wp-content/uploads/2017/10/NOT_RECEIVER_Board_NationalChip_GX6605S_diagram_scheme_pcbv1.1.pdf (sheet 5 of 6)

## Updated next step

1. Continue searching for a matching Qmax/GX6605S Device Tree or vendor firmware source that supplies the IR register range, interrupt, clocks, and any required pin configuration.
2. If a safe, matching driver configuration is found, first implement a diagnostic mode that reads decoded codes from the driver's misc FIFO.
3. Use the actual remote to collect its button codes, then build and validate the keymap.
4. Only after remote-only menu tests pass, enable the mapped EV_KEY path for the games.


## Clarification from the original GX6605S boot log

Opening the full 2023 issue shows the IRR registration line came from a receiver identified in that report as a GX6605S, board type `generic`, running Linux 2.6.27.55. Its kernel command line explicitly includes `chipid=0x6605`, and the log prints `gx_chip_id: 0x6605` before the NationalChip IRR driver registers the input device.

This directly corroborates the chip-ID helper's expected command-line mechanism in the later candidate driver source. It still does not reveal the IR block's Device Tree node for that receiver, nor prove that the Qmax board uses the same IR wiring/configuration.

Source: https://github.com/McMCCRU/gx6605s_linux_fw_build/issues/3

The same issue also shows that the tested generic board was not identical in all peripherals to the user's receiver: the author reports a tuner mismatch. Treat this as SoC-family/driver evidence, not a complete Qmax board match.
