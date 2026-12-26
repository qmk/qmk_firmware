# Ducky One 2 TKL (non-backlit)

A tenkeyless keyboard by Ducky, without a backlight. Do not use this firmware on the RGB or white-backlit versions: they have different hardware.

* Keyboard Maintainer: [Igor Klochko](https://github.com/igorklochko)
* Hardware Supported: Ducky One 2 TKL (non-backlit, product number DKON1887), ANSI, tested on the Skyline version, USB ID `04d9:0295`; Holtek HT32F52352-family MCU
* Hardware Availability: [Ducky](https://ducky.global/)

Make example for this keyboard (after setting up your build environment):

    make ducky/one2tkl/1887:default

Flashing example for this keyboard (Linux only, needs [ducky_flash](https://github.com/igorklochko/ducky-tools)):

    make ducky/one2tkl/1887:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## DIP switches

The `default` keymap ignores the DIP switches. The `default_ducky` keymap gives them the functions of the stock firmware: switches 1-3 move the Fn key, switch 4 limits the keyboard to 6-key rollover. Other keymaps can use them with `dip_switch_update_mask_user()`.

## Bootloader

This firmware runs behind the stock Holtek/Ducky bootloader (USB ID `04d9:1295`), which stays in place.

This bootloader needs its own flashing tool, [ducky_flash](https://github.com/igorklochko/ducky-tools). It can also put the stock firmware back; see its readme for installation and use.

Enter the bootloader in 3 ways:

* **Hold Esc** while plugging in the keyboard
* **Keycode in layout**: press the key mapped to `QK_BOOT`, Fn+Esc by default
* **Automatically**, after three boots in a row that hang or crash
