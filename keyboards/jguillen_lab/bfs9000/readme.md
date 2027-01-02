# BFS9000

![BFS9000](https://raw.githubusercontent.com/jguillen-lab/BFS9000/main/media/kbpic/000_no1.jpg)

BFS9000 is an open-source split keyboard based on Sofle-Pico. Each half uses an RP2040 controller (YD-RP2040-style board) and has 58 keys, a rotary encoder and per-key RGB Matrix lighting.

The function row and the outer 4-column block of each half (navigation cluster on the left, numpad on the right) can be snapped off the PCB. The matrix and pins stay the same, so this firmware works for every combination; keys that are removed are simply never pressed.

The default keymap supports both rotary encoders, RGB Matrix lighting (Caps Lock and Num Lock light up their keys) and the SSD1306 128x64 OLEDs, which show the keyboard status on the master half and the BFS9000 logo on the other. The PCB also supports an optional Azoteq TPS65 trackpad on the right half, which is not enabled by default.

* Keyboard Maintainer: [jguillen-lab](https://github.com/jguillen-lab)
* Hardware Supported: BFS9000 PCB (rev 0.4)
* Hardware Availability: [BFS9000 repository](https://github.com/jguillen-lab/BFS9000) (open-source PCB and case files)

Make example for this keyboard (after setting up your build environment):

    make jguillen_lab/bfs9000:default

Flashing example for this keyboard:

    make jguillen_lab/bfs9000:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in 3 ways:

* **Bootmagic reset**: Hold down the top outer key of the main block (`` ` `` on the left half, `-` on the right half) and plug in the keyboard. These keys are present in every combination
* **Physical reset button**: Hold the BOOT button on the RP2040 controller and briefly press RESET, or hold BOOT while plugging in the keyboard
* **Keycode in layout**: Press the key mapped to `QK_BOOT` if it is available (`Tab` on the left half or `[` on the right half while holding `MO(1)` in the default keymap)
