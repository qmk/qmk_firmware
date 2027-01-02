# 4x6_5

![4x6_5](https://imgur.com/iPogFcK.jpg)
![4x6_5 wiring scheme](https://imgur.com/eluo6Ih.jpg)

A 4x6 dactyl Manuform with a thumb cluster of 5. Used 2 pi picos with 2 usc-c headers. Used full duplex wiring scheme to connect both halves. the wiring scheme looks backwards, but when wiring with the boards upside down, it makes more sense.
all my diodes are backwards (forgive me this is my first time) so the keyboard.json specifies COL2ROW instead of ROW2COL

here is how I wired my diodes (which is the backwards direction for other boards, but in case you want to use this exact firmware for some reason)

![4x6_5 wiring scheme](https://imgur.com/qaEihpj.jpg)


* Keyboard Maintainer: [42kal](https://github.com/42kal)
* Hardware Supported: *The PCBs, controllers supported*
* Hardware Availability: *Links to where you can find this hardware*

Make example for this keyboard (after setting up your build environment):

    make handwired/dactyl_manuform_pi_pico/4x6_5:default

Flashing example for this keyboard:

    make handwired/dactyl_manuform_pi_pico/4x6_5:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in 3 ways:

* **Bootmagic reset**: Hold down the key at (0,0) in the matrix (usually the top left key or Escape) and plug in the keyboard
* **Physical reset button**: Briefly press the button on the back of the PCB - some may have pads you must short instead
* **Keycode in layout**: Press the key mapped to `QK_BOOT` if it is available
