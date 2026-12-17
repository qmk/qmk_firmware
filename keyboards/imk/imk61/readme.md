# IMK61

A 60% keyboard with a standard 61-key ANSI (GH60) layout, based on an STM32F103 with per-key WS2812 RGB lighting and a piezo speaker.

* **Keyboard Maintainer**: [SharpSnail01](https://github.com/SharpSnail01)
* **Hardware Supported**: IMK61 (STM32F103, 5 rows x 14 columns, `COL2ROW`)
* **Hardware Availability**: [IMK studio on Taobao](https://imk-studio.taobao.com)
* **Layout**: `LAYOUT_60_ansi` — 61 keys, 15u x 5 rows
* **Matrix**: rows `A15/B3/B4/B5/B8`, columns `B14/B13/B12/B11/B10/B1/B0/A7/A6/A5/A4/A3/A2/A1`
* **Lighting**: 90 x WS2812 — 65 key LEDs (61 keys, spacebar uses 5) + 25 underglow LEDs chained after the Fn key
* **Audio**: PWM buzzer on `B9` (`TIM4_CH4`)

Make example for this keyboard (after setting up your build environment):

    make imk/imk61:default

Flashing example for this keyboard:

    make imk/imk61:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in 3 ways:

* **Bootmagic reset**: Hold down the key at (0,0) in the matrix (the top left key, Escape) and plug in the keyboard
* **Physical reset button**: Briefly press the reset button on the back of the PCB
* **Keycode in layout**: Press the key mapped to `QK_BOOT` if it is available

## Default keymap

The default keymap provides a base layer and one function layer, activated by holding the rightmost key (`MO(1)`).

| Key | Function |
|---|---|
| Fn + Esc row | `Grave`, then `F1`-`F12` and `Delete` |
| Fn + W / A / S / D | `Up` / `Left` / `Down` / `Right` |
| Fn + U / I / O / H / J / L | `Insert` / `Home` / `Page Up` / `Delete` / `Page Down` / `End` |
| Fn + Z / X / C / V / B | RGB toggle / next effect / previous effect / hue up / hue down |
| Fn + `,` / `.` | Volume down / up |
| Fn + Space / RAlt / Menu | Media play-pause / mute / stop |
