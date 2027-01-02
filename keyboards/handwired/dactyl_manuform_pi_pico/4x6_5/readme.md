# 4x6_5

![4x6_5](https://imgur.com/RjgrInf.jpg)


A 4x6 dactyl Manuform with a thumb cluster of 5. Used 2 Pi Picos with 2 USB-C headers. Used full duplex wiring scheme to connect both halves. the wiring scheme looks backwards, but when wiring with the boards upside down, it makes more sense.
all my diodes are backwards (forgive me this is my first time) so the keyboard.json specifies ROW2COL instead of COL2ROW. See the build repo for more details.

* Keyboard Maintainer: [42kal](https://github.com/42kal)
* Hardware Supported: Handwired Dactyl Manuform (4x6+5), Raspberry Pi Pico (RP2040
* Hardware Availability https://www.raspberrypi.com/products/raspberry-pi-pico/
* Build repo: https://github.com/42kal/dactyl_manuform_4x6_5



### Compiling and Flashing

Disconnect the USB-c cable between halves and put one Pi Pico into bootloader mode (hold **BOOTSEL** while plugging in USB) before running the command for that side.
`make` and `flash` do the exact same thing. use either.

**Using `make`:**

* Left half:
  ```bash
  make handwired/dactyl_manuform_pi_pico/4x6_5:default:uf2-split-left
  ```
* Right half:
  ```bash
  make handwired/dactyl_manuform_pi_pico/4x6_5:default:uf2-split-right
  ```

**Using QMK CLI (e.g., QMK MSYS):**

* Left half:
  ```bash
  qmk flash -kb handwired/dactyl_manuform_pi_pico/4x6_5 -km default -bl uf2-split-left
  ```
* Right half:
  ```bash
  qmk flash -kb handwired/dactyl_manuform_pi_pico/4x6_5 -km default -bl uf2-split-right
  ```

## Bootloader

Enter the bootloader in 3 ways:

* **Bootmagic reset**: Hold down the key at (0,0) in the matrix (usually the top left key or Escape) and plug in the keyboard
* **Physical BOOTSEL button**: hold button on pi pico and connect the pi pico via usb to enter bootloading mode
* **Keycode in layout**: Press the key mapped to `QK_BOOT` if it is available
