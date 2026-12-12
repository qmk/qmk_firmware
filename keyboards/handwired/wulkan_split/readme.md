# wulkan_split

Handwired split 5x12 ortholinear keyboard with two Elite-C controllers (ATmega32U4), connected by a TRRS cable (I2C).

* Keyboard Maintainer: ofekp
* Hardware: 2x Elite-C, TRRS cable, the **left half is the one on USB** (the right half only connects to the left via TRRS)

## Quick reference

| What | Where |
|---|---|
| Keymap (all layers, prefix keys, custom code) | `keymaps/default/keymap.c` |
| VIA keymap (= default keymap + VIA) | `keymaps/via/` (includes `../default/keymap.c`) |
| VIA definition (load in usevia.app) | `keymaps/via/wulkan_split_via.json` |
| Build the firmware | `windows/build_firmware.cmd` (Docker) |
| Windows helper for the PC-control keys | `windows/KeyboardHelper.cs`, build with `windows/build.cmd` |
| Original 2020 firmware (rollback) | `D:\QMK\firmware_2026-12-11\ROLLBACK_old-2020_*.hex` (LEFT/RIGHT half files) |

## Key layout highlights

Layers: Qwerty, Lower, Raise, Adjust (= hold Lower + Raise), Gaming.

| Keys | Does |
|---|---|
| Lower+M, then a / b / g / d / p / . | α β γ δ ∂ ⋅ (Shift on either step: Α Β Γ Δ) |
| Lower+G, then a / o / u / s | ä ö ü ß |
| Lower+Shift+G, then a / o / u / s | Ä Ö Ü ẞ |
| Lower+D, then Up or = / Down or - | Monitor brightness +10% / -10% (Windows, KeyboardHelper) |
| Lower+D, then n | Windows Night light on/off (KeyboardHelper) |
| Lower+Raise+S / +H / +D | Audio output: Speakers / headphones / monitor (Windows, KeyboardHelper) |
| Raise + right half | Numpad (Num Lock is turned on automatically when Raise is pressed) |
| Lower+Raise+G / Raise position on Gaming layer | Gaming layer on / off |
| Lower+Raise+W / +L / +M | Unicode mode WinCompose / Linux / Mac (normally automatic, see below) |
| Lower+Raise+R | Left half (the USB half) into flash mode |

Prefix keys (Lower+M / G / D): the next key must come within 3 seconds; any other key cancels and types normally. Lower can be held or released before the second key. Lower+D repeats: Up Up Up... keeps changing brightness until Lower is released, another key is pressed, or 3 seconds pass.

**Unicode mode is automatic**: on plug-in the keyboard detects the OS (QMK OS detection) and picks WinCompose on Windows, Linux on Linux. Lower+Raise+W/L override it until the next plug-in. Windows needs [WinCompose](https://github.com/samhocevar/wincompose) running.

## Software (Windows)

1. **QMK Toolbox** (flashing) - `D:\QMK\software\qmk_toolbox.exe` (0.2.2), https://github.com/qmk/qmk_toolbox/releases. Do not install its drivers if prompted.
2. **Docker Desktop** (compiling) - the firmware is built in QMK's official image `ghcr.io/qmk/qmk_cli`; no local toolchain needed. (QMK MSYS is no longer used.)
3. **WinCompose** (unicode on Windows) - https://github.com/samhocevar/wincompose/releases
4. **Zadig** - only if QMK Toolbox does not see the keyboard in flash mode (see "Flash driver" below). https://zadig.akeo.ie/

## To compile

1. Start Docker Desktop.
2. Only after updating the branch: `git submodule update --init --recursive` (Git Bash, in `D:\QMK\qmk_firmware`).
3. Double-click `windows\build_firmware.cmd` (or run it from a terminal).
4. Output in `D:\QMK\qmk_firmware\`:
   * `handwired_wulkan_split_via.hex` - **the one to flash** (layout + VIA web editing)
   * `handwired_wulkan_split_default.hex` - the same without VIA

Both halves get the **same** file. `config.h` uses `MASTER_LEFT`: the half on USB is the left half, the other is the right half. Never use `MASTER_RIGHT` here (the halves would come out swapped) - and no more separate left/right builds.

## To flash

Flash both halves with the same `.hex`, one at a time:

1. Unplug the TRRS cable.
2. Open qmk_toolbox.exe, MCU ATmega32U4, open `D:\QMK\qmk_firmware\handwired_wulkan_split_via.hex`.
3. Put the half into flash mode, either:
   * **Bootmagic**: hold **1** (left half) or **7** (right half) while plugging USB into that half, or
   * press the reset button on its Elite-C.
4. Wait for the DFU device to show up in QMK Toolbox, click **Flash**. You should NOT see "dfu-programmer: no device present."
5. Repeat for the other half.
6. Unplug USB, connect TRRS, then plug USB into the **left** half. Never plug/unplug TRRS while powered.

Flashing a new build (and Bootmagic) resets the keyboard's saved settings: VIA edits go back to `keymap.c`, the unicode mode is re-detected on plug-in.

### Flash driver (one time, only if needed)
Connect a keyboard in flash mode, open Zadig, Options -> List All Devices, pick ATm32U4DFU, and install libusb-win32 (v1.2.7.3) instead of the default driver (use the up/down arrows next to the driver box).

## VIA (change the keymap from the browser)

1. Flash `handwired_wulkan_split_via.hex`.
2. Open https://usevia.app in Chrome or Edge (Firefox lacks WebHID).
3. Settings (gear) -> enable "Show Design tab". Design tab -> Load -> `keymaps/via/wulkan_split_via.json` (once per browser; again whenever the json changes).
4. Configure tab (keyboard icon) -> Authorize device -> Handwired48Keys.
5. Click a key, pick its new keycode. Saved on the keyboard immediately; layers 0-4 = Qwerty, Lower, Raise, Adjust, Gaming. Game On/Off, Math, German and Display are under "Custom".

VIA cannot change what the prefix keys type, the Lower+Raise -> Adjust rule, or add new unicode characters - that is `keymap.c`.
VIA needs the USB IDs to match the json: VID `0x4F50`, PID `0x6061` (VIA rejects QMK's generic `0xFEED`).
If "Authorize device" lists nothing, the USB half is running a firmware without VIA (e.g. the `default` hex).

## KeyboardHelper (Windows side of the PC-control keys)

The keyboard sends F13-F18; `windows/KeyboardHelper.exe` runs in the background and does the work, with an on-screen banner:

| Key sent | Keyboard keys | Action |
|---|---|---|
| F13 / F14 / F18 | Lower+Raise+S / +H / +D | Default audio output: "Speakers (Realtek(R) Audio)" / "Headphones (JBL TUNE 310C USB-C)" / "Dell AW3420DW (NVIDIA High Definition Audio)" |
| F15 / F16 | Lower+D then Up / Down | Monitor brightness +-10% over DDC/CI |
| F17 | Lower+D then n | Night light toggle (registry setting; original saved to `bin\nightlight-backup.bin` on first use) |

* Build: double-click `windows\build.cmd` (uses the C# compiler that ships with Windows) -> `windows\bin\KeyboardHelper.exe`
* Check without changing anything: `windows\bin\KeyboardHelper.exe --list`
* Autostart: shortcut in the Startup folder (`Win+R`, `shell:startup`) -> `KeyboardHelper.lnk`
* Stop: Task Manager -> KeyboardHelper -> End task. After rebuilding, end the running one and start the new exe.
* Device names are at the top of `KeyboardHelper.cs`.
* The monitor (Dell AW3420DW) does not support switching inputs (HDMI/DisplayPort) over DDC/CI - tested, it rejects the command.
* On Ubuntu these keys currently do nothing.

## Ofek
References
https://github.com/qmk/qmk_firmware/tree/f061ca497464fe85284906fb163a33eaee7a91ef/keyboards/helix/rev3_4rows
https://docs.qmk.fm/#/driver_installation_zadig?id=installation
https://github.com/qmk/qmk_toolbox/issues/58
https://github.com/qmk/qmk_firmware/blob/master/docs/feature_split_keyboard.md
https://github.com/qmk/qmk_firmware/tree/master/keyboards/lets_split#flashing
https://github.com/nicinabox/lets-split-guide/blob/master/flashing.md#which-side-do-i-flash

Note: push with Git Bash (not MSYS), otherwise the ssh key is not used and access will be denied.

## Wiring (ofek)


                                        Master Board (Left)
                                        
                                                       ┌─────────────────┐
                             TRRS JACK                 │     Elite-C     │
                               │                       │                 │
                               │                       │                 │
                               ▼                Sleeve │GND              │
                   ┌────────┬────┐                     │GND           VCC│TIP
                   │   TRRS │    │              Ring2  │D1  ┌────────┐ F4│ROW1 (Top row, i.e. numbers row)
                   │        │    │              Ring1  │D0  │        │ F5│ROW2
                   │Sleeve  │    │              COL6   │D4  │ ATmega │ F6│ROW3
           ┌───────│Ring2   │    │              COL5   │C6  │  32u4  │ F7│ROW4
    1K OHM │   ┌───│Ring1   │    │              COL4   │D7  │        │   │
    1K OHM └───└───│Tip     ├────┤              COL3   │E6  └────────┘   │
                   └────────┴────┘              COL2   │B4               │
                                                COL1   │B5             B6│ROW5 (Bottom row)
                                                       └─────────────────┘


   COL1 - left most col on the left board when it is upright, i.e. the one where the button '1' is
   COL2..6 - sequentially following COL1, i.e. the col where '2' is, then '3', and so on...


                         .                                    .
                         .                                    .
   ┌──────────────────── . ─────────────┬──────────────────── . ───...
   │                     │              │                     │
   │   ┌─────────────────┼─┐            │   ┌─────────────────┼─┐
   │   │                 │ │            │   │                 │ │
   │   │                 │ │            │   │                 │ │
  ┌┼─┐ │                 │ │           ┌┼─┐ │                 │ │
  ├──┤ │                 │ │           ├──┤ │                 │ │
  │  │ │                 │ │           │  │ │                 │ │
  │  │ │               ┌─┤ │           │  │ │               ┌─┤ │
  └┬─┘ │               └─┤ │           └┬─┘ │               └─┤ │
   │   │      ┌─┐        │ │            │   │      ┌─┐        │ │
   └───┼──────┴─┘        │ │            └───┼──────┴─┘        │ │
       │                 │ │                │                 │ │
       └─────────────────┼─┘                └─────────────────┼─┘ 
                         │                                    │
   ┌──────────────────── │ ─────────────┬──────────────────── │ ───...
   │                     │              │                     │        
   │   ┌─────────────────┼─┐            │   ┌─────────────────┼─┐
   │   │                 │ │            │   │                 │ │
   │   │                 │ │            │   │                 │ │
  ┌┼─┐ │                 │ │           ┌┼─┐ │                 │ │
  ├──┤ │                 │ │           ├──┤ │                 │ │
  │  │ │                 │ │           │  │ │                 │ │
  │  │ │               ┌─┤ │           │  │ │               ┌─┤ │
  └┬─┘ │               └─┘ │           └┬─┘ │               └─┘ │
   │   │      ┌─┐          │            │   │      ┌─┐          │
   └───┼──────┴─┘          │            └───┼──────┴─┘          │
       │                   │                │                   │
       └───────────────────┘                └───────────────────┘



### Tutorial
https://beta.docs.qmk.fm/using-qmk/guides/keyboard-building/hand_wire#common-microcontroller-boards
I ignored everything after and including the step "Getting Some Basic Firmware Set Up" and used the next system setup guide in this readme instead
Connecting to the MCU using this https://www.reddit.com/r/olkb/comments/gktjal/i_need_help_with_understanding_what_each_pin_on/
Avoided B7, B6 and B5 (found this in some post in Reddit, not sure it is a must to follow this, though)
Another guide for handwiring plack using Proton C - https://www.rearvuemirror.com/guides/simple-hand-wired-40-keyboard

### QMK key codes
https://beta.docs.qmk.fm/using-qmk/simple-keycodes/keycodes_basic

### Dynamic Macros
https://github.com/qmk/qmk_firmware/blob/master/docs/feature_dynamic_macros.md
Note the enabke flag in rules.mk

### Adding a gaming layer
https://www.reddit.com/r/olkb/comments/4vs4lo/how_do_i_add_a_gaming_layer/
https://beta.docs.qmk.fm/using-qmk/guides/custom_quantum_functions

### Unicode
https://docs.qmk.fm/#/feature_unicode?id=input-modes
https://beta.docs.qmk.fm/using-qmk/software-features/feature_unicode
for windows use UC_WINC which requires installing [WinCompose](https://github.com/samhocevar/wincompose) (now selected automatically, see above)
https://www.compart.com/en/unicode/block/U+0370

### Combos
`COMBO_ENABLE = yes` (COMBO_COUNT is no longer needed in current QMK)
https://beta.docs.qmk.fm/using-qmk/software-features/feature_combo

### Issues
I had to add `NO_USB_STARTUP_CHECK = yes` to rules.mk otherwise the keeb was unresposive after OS boot (still in `keymaps/*/rules.mk`)

### TODO
1. CMD + right arrow, CMD + left arrow = up, home
