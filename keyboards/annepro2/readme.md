# Anne Pro 2 rev. C15, C18, and AP2D QMK firmware

An ANSI-layout 60% keyboard family featuring Bluetooth support.

* Keyboard Maintainer: [bwisn](https://github.com/bwisn)
* Hardware Supported: Anne Pro 2 [C15](c15/) and [C18](c18/), and Anne Pro 2D / Discovery [AP2D](ap2d/)
* Hardware Availability: [annepro.net](https://www.annepro.net/), [Hexcore](https://www.hexcore.xyz/annepro2)

C15 and C18 use a separate LED controller and retain the existing QMK RGB
Matrix driver. AP2D drives an AW20216S-compatible RGB controller directly from
the keyboard MCU over SPI0.

## How to compile

After setting up your build environment, you can compile the Anne Pro 2 C18 default keymap by using:

    make annepro2/c18:default

If you want to compile the Anne Pro 2 C15 default keymap use:

    make annepro2/c15:default

For the Anne Pro 2D (Discovery) default keymap use:

    make annepro2/ap2d:default

## Anne Pro 2D (AP2D)

* `default` is the keymap shared by the whole family.
* `default_hexcore` follows the FN2 layer of the official firmware 3.08: media keys on WASD and the battery level on 8. FN2 + 5 returns to USB.

Tap FN2 + 1 to 4 to connect to a paired device, or hold it for half a second to pair a new one. The number key blinks green while connecting, blinks blue while pairing, and turns red for a second if that fails. This also works with the RGB matrix turned off.

To enter the bootloader, unplug the keyboard, hold only the top left key and plug it back in. The bootloader identifies itself as `3311:A298`, `ANNEPRO 2 DISCOVERY IAP`.

## Installing

### Get AnnePro2 Tools

If you want the executable instead of compiling it yourself, [download it here](https://ci.codetector.org/job/OpenAnnePro/job/AnnePro2-Tools/job/master/).
Windows and Linux versions are available. Otherwise, follow the steps below:

1. Install the latest stable `rust` toolchain using [rustup](https://rustup.rs/)
1. Also install [Visual Studio Community edition](https://visualstudio.microsoft.com/downloads/)
including the C/C++ module to prevent errors while compiling
1. Download or Clone the [AnnePro2-Tools](https://github.com/OpenAnnePro/AnnePro2-Tools) project.
1. Compile the tool using
   ```bash
   cargo build --release
   ```
   The compiled tool should be in `./target/release/annepro2_tools` (In later I will refer to this as `annepro2_tools`)

### Flashing the firmware

1. Put the keyboard into DFU/IAP mode by unplugging the keyboard, then holding ESC while plugging it back in.
1. Run annepro2_tools with the firmware you just built.  
   **Please substitute with the correct paths and correct bin file if you chose another keymap profile.**
   ```bash
   annepro2_tools annepro2_c15_default.bin
   ```

If the tool can't find the keyboard please double check you have the keyboard in IAP mode.


See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).
