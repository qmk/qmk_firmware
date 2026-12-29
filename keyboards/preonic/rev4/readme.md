# OLKB Preonic rev4

![OLKB Preonic rev4](https://i.imgur.com/NqnGv18.png)

## Description
A compact 50% (12x5) ortholinear keyboard kit made and sold by [OLKB](https://www.olkb.com) in cooperation with [Apos](https://apos.audio/).

* Keyboard maintainer: [Sebastiaan Swinkels](https://github.com/C44Supra), [Jack Humbert](https://github.com/jackhumbert)
* Hardware supported: OLKB Preonic rev4
* Hardware availability: [OLKB Preonic rev4](https://apos.audio/products/apos-x-olkb-preonic-rev-4-ortholinear-keyboard)

## Firmware building
To build the firmware with the default keymap:

    qmk compile -kb preonic/rev4 -km default

A new OLKB Preonic rev4 is however preloaded with Jack's keymap, which corresponds to the keycap set sold along with it, for which you can build the firmware with:

    qmk compile -kb preonic/rev4 -km jack

## Bootloader and Flashing
The keyboard can be flashed with new firmware by entering the bootloader in one of the following ways:
- Bootmagic reset: unplug the keyboard, press and hold the top left key, plug the keyboard back in, and then release the top left key
- Physical reset button: on the bottom of the PCB double press the reset button twice. If the PCB is still in the official case, you can press it through the small hole in the case bottom that aligns with the button.

Once the keyboard enters bootloader mode, it will present itself as a removable device called `RPI-RP2`. Copy / drag the new firmware file to the `RPI-RP2` drive to flash the new firmware onto the keyboard.

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).
