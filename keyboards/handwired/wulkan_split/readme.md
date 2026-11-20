# wulkan

Handwired 40% keyboard build with Proton C.

Keyboard Maintainer: [Napoleon Wulkan](https://github.com/wulkan)  
Hardware Supported: Proton C
Hardware Availability: [OLKB.com](https://olkb.com)


Make example for this keyboard (after setting up your build environment):

    make handwired/wulkan:default:dfu-util

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).


## Ofek
References
https://github.com/qmk/qmk_firmware/tree/f061ca497464fe85284906fb163a33eaee7a91ef/keyboards/helix/rev3_4rows
https://docs.qmk.fm/#/driver_installation_zadig?id=installation
https://github.com/qmk/qmk_toolbox/issues/58
https://github.com/qmk/qmk_firmware/blob/master/docs/feature_split_keyboard.md
https://github.com/qmk/qmk_firmware/tree/master/keyboards/lets_split#flashing
https://github.com/nicinabox/lets-split-guide/blob/master/flashing.md#which-side-do-i-flash

Note: when pushing changes, do not use MSYS32 MinGW, instead, use Git Bash, otherwise the ssh key is not used and access will be denied.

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

### QMK documentation for compiling and flashing
Follow the setup steps here:
https://docs.qmk.fm/#/newbs_getting_started?id=windows

### Prerequesites
Note that it is **no** longer needed to install MINGW_W64.
1. Download qmk_toolbox.exe (do not install drivers, press 'no' if prompted) - https://github.com/qmk/qmk_toolbox/releases
2. Download and install WinCompose - https://github.com/samhocevar/wincompose/releases
3. Download Zadig - https://zadig.akeo.ie/
4. Download and install QMK_MYSYS.exe for windows, this is where we compile the firmware - https://msys.qmk.fm/

### To compile
1. For split keyboard, in config.h choose either `#define MASTER_LEFT` or `#define MASTER_RIGHT` (comment the other)
2. Open QMK_MYSYS
3. `cd /D/QMK/qmk_firmware`
4. Only after first clone or after updating the branch - `make git-submodule`
5. `qmk compile -kb handwired/wulkan_split -km default`

### To flash
First, we'll install the driver using Zadig
Connect a (non-flashed?) keyboard to a usb port on the PC
Open Zadig, click options -> List All Devices
Pick ATM324DFU from the list
Should see a green arrow
Do not install the default driver, instead, install libusb-win32(v.1.2.7.3) by using the up/down arrows in the text box
Install the driver
Open qmk_toolbox.exe
Choose **not** to install the drivers if prompted
Change MCU to ATmega32U4
Open the file D:\QMK\qmk_firmware\handwired_wulkan_split_default.hex
press the flash button on the Elite-C in the keyboard
You should NOT see "dfu-programmer: no device present."
example for output:

```
Attempting to flash, please don't remove device
> dfu-programmer.exe atmega32u4 erase --force
> Erasing flash...  Success
> Checking memory from 0x0 to 0x6FFF...  Empty.
> dfu-programmer.exe atmega32u4 flash --force "D:\QMK\qmk_firmware\handwired_wulkan_split_default.hex"
> 0%                            100%  Programming 0x4A00 bytes...
> [>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>]  Success
> 0%                            100%  Reading 0x7000 bytes...
> [>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>]  Success
> Validating...  Success
> 0x4A00 bytes written into 0x7000 bytes memory (66.07%).
> dfu-programmer.exe atmega32u4 reset
Flash complete
```

### To flash
first need atmega32u4 (Elite-C microcontroller) drivers, follow this:
https://www.reddit.com/r/olkb/comments/a9gf47/guide_flashing_planck_rev6_or_stm32_pcb_on_windows/
It is ok to install https://zadig.akeo.ie/ as the reddit post requires
Now the bin file from the compilation step can be flashed using 'QMK Toolbox'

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
for windows use UC_WINC which requires installing [WinCompose](https://github.com/samhocevar/wincompose)
https://www.compart.com/en/unicode/block/U+0370

### Combos
`COMBO_ENABLE = yes`
https://beta.docs.qmk.fm/using-qmk/software-features/feature_combo

### Issues
I had to add `NO_USB_STARTUP_CHECK = yes` to rules.mk otherwise the keeb was unresposive after OS boot

### TODO
1. CMD + right arrow, CMD + left arrow = up, home