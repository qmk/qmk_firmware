# Cantor Pro

![Cantor Pro](https://42keebs.eu/wp-content/uploads/2022/09/2024-02-01-15-01-58-551-scaled.jpg)

The Cantor Pro is a 42-key diodeless split keyboard by 42. Keebs, based on the original [Cantor](https://github.com/diepala/cantor) by [Diego Palacios](https://github.com/diepala), itself inspired by the [corne](https://github.com/foostan/crkbd), [ferris](https://github.com/pierrechevalier83/ferris) and [sweep](https://github.com/davidphilipbarr/Sweep): a corne-like layout with a stronger column stagger, simple to assemble. Instead of the original's STM32 Black Pill, it uses an RP2040 controller.

* Keyboard Maintainer: [piit79](https://github.com/piit79)
* Hardware Supported: Cantor Pro PCBs with an RP2040 controller (the 42. Keebs Frood, or a Pro Micro-compatible RP2040 board on the MX v3)
* Hardware Availability: [42. Keebs](https://42keebs.eu/)

Revisions:

* `frood_v1`, `frood_v2`: Cantor Pro Frood, with the 42. Keebs Frood controller
* `mx_v1`: Cantor Pro MX
* `v3/left`, `v3/right`: Cantor Pro MX v3. Its reversible PCB swaps the split serial and LED pins between the halves, so each half has its own target.

Make example for this keyboard (after setting up your build environment):

    make 42keebs/cantor_pro/v3/left:default

Flashing example for this keyboard, one half at a time:

    make 42keebs/cantor_pro/v3/left:default:flash
    make 42keebs/cantor_pro/v3/right:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in 4 ways:

* **Bootmagic reset**: hold down the outer top key of the half (top-left on the left half, top-right on the right half) and plug in the keyboard
* **Physical reset button**: hold the BOOT button, press and release RESET, release BOOT
* **Double-tap reset**: tap the RESET button twice quickly
* **Keycode in layout**: press the key mapped to `QK_BOOT` if it is available
