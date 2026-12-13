# Remote-launched games integration plan (Qmax MST-999 H2 Mini)

## Chosen UX

Keep the stock channel interface intact. Add a dedicated Games entry opened by a remote shortcut only if the stock application exposes a supported custom-action/menu hook. The Games screen contains Snake and Tetris; arrows move selection, OK starts, BACK returns to the stock interface.

This is the preferred first integration because it is reversible at the design level and avoids replacing the complete channel launcher before the target runtime is understood.

## Evidence found

1. A GX6605S remote-editing utility describes `/dvb/theme/keymap.xml` inside ROOT as the remote key mapping file. It replaces that file and rebuilds the ROOT filesystem and firmware checksums while leaving other partitions unchanged. This establishes a known location for key mapping on at least some GX firmware families; it does **not** prove the Qmax V3.55 application supports custom menu actions.
   - https://masrawysat.com/gxtool/
2. Independent GX6605S firmware documentation describes ROOT resources including `dvb/theme/theme.xml`, `style.xml`, and menu resources, while the executable eCos application is stored separately in KERNEL on some 4 MB firmware variants.
   - https://t2-iptv.net/tv-streaming/proshivki-tv/programming-tv/unpacking.html
   - https://falconskytechpk.com/gx6605s-all-versions-dump
3. Firmware-family examples are not proof of exact compatibility with Qmax MST-999 H2 Mini V3.55. Board revision, launcher build, partition sizes, and runtime ABI must match.

## Important distinction: key mapping is not an application launcher

Changing a keymap can change which logical key event is emitted for a remote button. It cannot, by itself, create a new screen or start an external program. A working shortcut requires one of these confirmed mechanisms:

- a stock-application menu/action hook that can dispatch to a custom screen;
- a documented plugin or application-extension loader;
- a supported way to replace/extend the existing eCos application while preserving its startup and hardware services.

Until one mechanism is demonstrated on this exact firmware, do not claim that a keymap edit launches games.

## Existing game code status

The current portable launcher already implements:
- a two-item Snake/Tetris menu;
- selection with directional keys and launch with OK;
- BACK to return to the games menu;
- remote learning state machine;
- game drawing through the abstract HAL.

The launcher now has a callable host bridge in `integration/receiver_games.c`. The host app supplies its HAL with `receiver_games_bind_hal()`, forwards decoded remote events, calls the periodic tick and render functions, and resumes the stock UI when BACK exits. This is a software integration seam only; it is not yet linked to Qmax's actual application or hardware APIs.

## Integration work required

### Stage A — read-only firmware inventory
- Obtain a complete, exact-revision firmware image and confirm its full flash length and partition table.
- Inventory every ROOT path, especially `/dvb/theme/`, menu definitions, keymap, fonts, images, and any script/configuration files.
- Determine whether the Qmax V3.55 ROOT contains the expected keymap and theme structure. Do not assume paths from another GX6605S receiver.

### Stage B — prove a reversible UI hook
- Identify how the stock app dispatches remote events and menu actions.
- Identify whether theme/menu XML can add a menu item or whether the launcher is hard-coded.
- Prefer an existing menu item/action extension point over repurposing a key.
- First validate a no-op test action or harmless UI-only change in an offline parser/test harness. Do not flash experimental images to the receiver.

### Stage C — connect games to the real runtime
- Implement the target display backend using the exact OSD/framebuffer API supplied by the Qmax runtime.
- Implement remote input using the real key-event API; raw IR learning is only possible if the runtime exposes raw codes/pulses.
- Add a launcher entry point that can be called by the stock app and returns cleanly to it.
- Keep Snake and Tetris portable; do not couple their game logic to undocumented registers.

### Stage D — image validation
- Perform a byte-for-byte no-change unpack/repack round trip first.
- Verify all partition lengths, offsets, table checksums, and firmware CRCs.
- Confirm the modified image differs only in intended files/partitions.
- Keep the original firmware and a known recovery route. No experimental installation until compatibility and recovery are established.

## Current result

The portable game launcher is now callable from a host application through `integration/receiver_games.h`. The exact call sequence and host-loop pseudocode are documented in `integration/QMAX_HOST_INTEGRATION.md`. The host bridge has host-side tests, including injected HAL callbacks and return-to-stock-UI behavior.

Still not complete: no Qmax stock-app hook has been identified, no Qmax OSD/remote HAL has been implemented, no target executable has been linked, no exact-revision runtime ABI has been confirmed, and no game has been run on the receiver. No firmware has been modified. The next hard dependency is the exact Qmax V3.55 app interface (source/SDK or reliable API/symbol documentation), not another keymap edit.
