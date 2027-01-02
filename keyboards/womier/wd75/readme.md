# Womier WD75 V2

An 84-key wooden keyboard with USB, Bluetooth and a 2.4 GHz receiver.

* Keyboard Maintainer: [platnumstufff](https://github.com/platnumstufff)
* Hardware Supported: WD75 V2 with a WB32FQ95RCT6 controller, ZB25VQ80AT SPI NOR and a UART radio for Bluetooth and 2.4 GHz receiver mode
* Hardware Availability: [Womier WD75](https://womierkeyboard.com/products/womier-wd75-75-via-support-wireless-wooden-keyboard)

Build the standard layout or the layout with Womier shortcuts.

    make womier/wd75:default
    make womier/wd75:default_womier

Flashing example for this keyboard:

    make womier/wd75:default:flash

See the [QMK build guide](https://docs.qmk.fm/getting_started_build_tools).

## Bootloader

Hold Esc while plugging in the USB cable in wired mode. Release Escape when the WB32 DFU device appears. Bootmagic resets settings.

## Wireless operation

Select the transport with the physical switch. In Bluetooth mode tap Fn+1 through Fn+3 to select a profile. In receiver mode use Fn+4. Hold the same combination for three seconds to pair. The second switch selects Windows or Mac.

The default_womier layout also provides Fn+Space for battery status, Fn+Win for Windows key lock and Fn+H for Heart. The radio module handles pairing storage itself.
