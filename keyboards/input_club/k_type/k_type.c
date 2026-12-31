/*
Copyright 2012,2013 Jun Wako <wakojun@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "quantum.h"
#include "usb_main.h"

#ifdef RGB_MATRIX_ENABLE
#    include "is31fl3733-dual.h"

const is31fl3733_led_t PROGMEM g_is31fl3733_leds[IS31FL3733_LED_COUNT] = {
    { 0, SW2_CS1,  SW1_CS1,  SW3_CS1  },
    { 0, SW2_CS2,  SW1_CS2,  SW3_CS2  },
    { 0, SW2_CS3,  SW1_CS3,  SW3_CS3  },
    { 0, SW2_CS4,  SW1_CS4,  SW3_CS4  },
    { 0, SW2_CS5,  SW1_CS5,  SW3_CS5  },
    { 0, SW2_CS6,  SW1_CS6,  SW3_CS6  },
    { 0, SW2_CS7,  SW1_CS7,  SW3_CS7  },
    { 0, SW2_CS8,  SW1_CS8,  SW3_CS8  },
    { 0, SW2_CS9,  SW1_CS9,  SW3_CS9  },
    { 0, SW2_CS10, SW1_CS10, SW3_CS10 },
    { 0, SW2_CS11, SW1_CS11, SW3_CS11 },
    { 0, SW2_CS12, SW1_CS12, SW3_CS12 },
    { 0, SW2_CS13, SW1_CS13, SW3_CS13 },
    { 0, SW2_CS14, SW1_CS14, SW3_CS14 },
    { 0, SW2_CS15, SW1_CS15, SW3_CS15 },
    { 0, SW2_CS16, SW1_CS16, SW3_CS16 },

    { 0, SW5_CS1,  SW4_CS1,  SW6_CS1  },
    { 0, SW5_CS2,  SW4_CS2,  SW6_CS2  },
    { 0, SW5_CS3,  SW4_CS3,  SW6_CS3  },
    { 0, SW5_CS4,  SW4_CS4,  SW6_CS4  },
    { 0, SW5_CS5,  SW4_CS5,  SW6_CS5  },
    { 0, SW5_CS6,  SW4_CS6,  SW6_CS6  },
    { 0, SW5_CS7,  SW4_CS7,  SW6_CS7  },
    { 0, SW5_CS8,  SW4_CS8,  SW6_CS8  },
    { 0, SW5_CS9,  SW4_CS9,  SW6_CS9  },
    { 0, SW5_CS10, SW4_CS10, SW6_CS10 },
    { 0, SW5_CS11, SW4_CS11, SW6_CS11 },
    { 0, SW5_CS12, SW4_CS12, SW6_CS12 },
    { 0, SW5_CS13, SW4_CS13, SW6_CS13 },
    { 0, SW5_CS14, SW4_CS14, SW6_CS14 },
    { 0, SW5_CS15, SW4_CS15, SW6_CS15 },
    { 0, SW5_CS16, SW4_CS16, SW6_CS16 },

    { 0, SW8_CS1,  SW7_CS1,  SW9_CS1  },
    { 0, SW8_CS2,  SW7_CS2,  SW9_CS2  },
    { 0, SW8_CS3,  SW7_CS3,  SW9_CS3  },
    { 0, SW8_CS4,  SW7_CS4,  SW9_CS4  },
    { 0, SW8_CS5,  SW7_CS5,  SW9_CS5  },
    { 0, SW8_CS6,  SW7_CS6,  SW9_CS6  },
    { 0, SW8_CS7,  SW7_CS7,  SW9_CS7  },
    { 0, SW8_CS8,  SW7_CS8,  SW9_CS8  },
    { 0, SW8_CS9,  SW7_CS9,  SW9_CS9  },
    { 0, SW8_CS10, SW7_CS10, SW9_CS10 },
    { 0, SW8_CS11, SW7_CS11, SW9_CS11 },
    { 0, SW8_CS12, SW7_CS12, SW9_CS12 },
    { 0, SW8_CS13, SW7_CS13, SW9_CS13 },
    { 0, SW8_CS14, SW7_CS14, SW9_CS14 },
    { 0, SW8_CS15, SW7_CS15, SW9_CS15 },
    { 0, SW8_CS16, SW7_CS16, SW9_CS16 },

    { 0, SW11_CS1,  SW10_CS1,  SW12_CS1  },
    { 0, SW11_CS2,  SW10_CS2,  SW12_CS2  },
    { 0, SW11_CS3,  SW10_CS3,  SW12_CS3  },
    { 0, SW11_CS4,  SW10_CS4,  SW12_CS4  },
    { 0, SW11_CS5,  SW10_CS5,  SW12_CS5  },
    { 0, SW11_CS6,  SW10_CS6,  SW12_CS6  },
    { 0, SW11_CS7,  SW10_CS7,  SW12_CS7  },
    { 0, SW11_CS8,  SW10_CS8,  SW12_CS8  },
    { 0, SW11_CS9,  SW10_CS9,  SW12_CS9  },
    { 0, SW11_CS10, SW10_CS10, SW12_CS10 },
    { 0, SW11_CS11, SW10_CS11, SW12_CS11 },
    { 0, SW11_CS12, SW10_CS12, SW12_CS12 },
    { 0, SW11_CS13, SW10_CS13, SW12_CS13 },
    { 0, SW11_CS14, SW10_CS14, SW12_CS14 },
    { 0, SW11_CS15, SW10_CS15, SW12_CS15 },
    { 0, SW11_CS16, SW10_CS16, SW12_CS16 },

    // Driver 2 is on I2C2
    { 1, SW2_CS1,  SW1_CS1,  SW3_CS1  },
    { 1, SW2_CS2,  SW1_CS2,  SW3_CS2  },
    { 1, SW2_CS3,  SW1_CS3,  SW3_CS3  },
    { 1, SW2_CS4,  SW1_CS4,  SW3_CS4  },
    { 1, SW2_CS5,  SW1_CS5,  SW3_CS5  },
    { 1, SW2_CS6,  SW1_CS6,  SW3_CS6  },
    { 1, SW2_CS7,  SW1_CS7,  SW3_CS7  },
    { 1, SW2_CS8,  SW1_CS8,  SW3_CS8  },
    { 1, SW2_CS9,  SW1_CS9,  SW3_CS9  },
    { 1, SW2_CS10, SW1_CS10, SW3_CS10 },
    { 1, SW2_CS11, SW1_CS11, SW3_CS11 },
    { 1, SW2_CS12, SW1_CS12, SW3_CS12 },
    { 1, SW2_CS13, SW1_CS13, SW3_CS13 },
    { 1, SW2_CS14, SW1_CS14, SW3_CS14 },
    { 1, SW2_CS15, SW1_CS15, SW3_CS15 },
    { 1, SW2_CS16, SW1_CS16, SW3_CS16 },

    { 1, SW5_CS1,  SW4_CS1,  SW6_CS1  },
    { 1, SW5_CS2,  SW4_CS2,  SW6_CS2  },
    { 1, SW5_CS3,  SW4_CS3,  SW6_CS3  },
    { 1, SW5_CS4,  SW4_CS4,  SW6_CS4  },
    { 1, SW5_CS5,  SW4_CS5,  SW6_CS5  },
    { 1, SW5_CS6,  SW4_CS6,  SW6_CS6  },
    { 1, SW5_CS7,  SW4_CS7,  SW6_CS7  },
    { 1, SW5_CS8,  SW4_CS8,  SW6_CS8  },
    { 1, SW5_CS9,  SW4_CS9,  SW6_CS9  },
    { 1, SW5_CS10, SW4_CS10, SW6_CS10 },
    { 1, SW5_CS11, SW4_CS11, SW6_CS11 },
    { 1, SW5_CS12, SW4_CS12, SW6_CS12 },
    { 1, SW5_CS13, SW4_CS13, SW6_CS13 },
    { 1, SW5_CS14, SW4_CS14, SW6_CS14 },
    { 1, SW5_CS15, SW4_CS15, SW6_CS15 },
    { 1, SW5_CS16, SW4_CS16, SW6_CS16 },

    { 1, SW8_CS1,  SW7_CS1,  SW9_CS1  },
    { 1, SW8_CS2,  SW7_CS2,  SW9_CS2  },
    { 1, SW8_CS3,  SW7_CS3,  SW9_CS3  },
    { 1, SW8_CS4,  SW7_CS4,  SW9_CS4  },
    { 1, SW8_CS5,  SW7_CS5,  SW9_CS5  },
    { 1, SW8_CS6,  SW7_CS6,  SW9_CS6  },
    { 1, SW8_CS7,  SW7_CS7,  SW9_CS7  },
    { 1, SW8_CS8,  SW7_CS8,  SW9_CS8  },
    { 1, SW8_CS9,  SW7_CS9,  SW9_CS9  },
    { 1, SW8_CS10, SW7_CS10, SW9_CS10 },
    { 1, SW8_CS11, SW7_CS11, SW9_CS11 },
    { 1, SW8_CS12, SW7_CS12, SW9_CS12 },
    { 1, SW8_CS13, SW7_CS13, SW9_CS13 },
    { 1, SW8_CS14, SW7_CS14, SW9_CS14 },
    { 1, SW8_CS15, SW7_CS15, SW9_CS15 },
    { 1, SW8_CS16, SW7_CS16, SW9_CS16 },

    { 1, SW11_CS1,  SW10_CS1,  SW12_CS1  },
    { 1, SW11_CS2,  SW10_CS2,  SW12_CS2  },
    { 1, SW11_CS3,  SW10_CS3,  SW12_CS3  },
    { 1, SW11_CS4,  SW10_CS4,  SW12_CS4  },
    { 1, SW11_CS5,  SW10_CS5,  SW12_CS5  },
    { 1, SW11_CS6,  SW10_CS6,  SW12_CS6  },
    { 1, SW11_CS7,  SW10_CS7,  SW12_CS7  }
};
#endif

// Automatic startup dual USB-C port selection via TI TS3USB30E mux (U3):
//   A4 LOW  -> J1 (left USB-C port)
//   A4 HIGH -> J2 (right USB-C port)
// Uses a ChibiOS virtual timer because usb.wait_for_enumeration blocks QMK's
// main task loop in protocol_pre_init() until the host configures USB.
#define USB_MUX_SELECT_PIN A4
#define USB_MUX_SWAP_INTERVAL_MS 1000
#define USB_MUX_SWAP_STEP_MS 250
#define USB_MUX_SWAP_MAX_INTERVAL_MS 2000
#define USB_MUX_MAX_ACTIVITY_DEFERS 2

static virtual_timer_t usb_mux_timer;
static uint16_t        usb_mux_interval_ms = USB_MUX_SWAP_INTERVAL_MS;
static uint16_t        usb_mux_last_frame  = 0;
static uint8_t         usb_mux_defers      = 0;

static void usb_mux_swap_cb(struct ch_virtual_timer *vtp, void *arg) {
    (void)arg;
    chSysLockFromISR();

    usbstate_t state = usbGetDriverStateI(&USB_DRIVER);
    if (state == USB_ACTIVE || state == USB_SUSPENDED) {
        chSysUnlockFromISR();
        return;
    }

    if (state == USB_READY || state == USB_SELECTED) {
        uint16_t frame      = (uint16_t)usbGetFrameNumberX(&USB_DRIVER);
        bool     bus_active = (state == USB_SELECTED) || (frame != usb_mux_last_frame);
        usb_mux_last_frame  = frame;

        // If a host is actively enumerating (SOF frames advancing or address
        // assigned), defer switching briefly; still switch after a bounded
        // number of defers so a stalled host cannot wedge the board.
        if (bus_active && usb_mux_defers < USB_MUX_MAX_ACTIVITY_DEFERS) {
            usb_mux_defers++;
        } else {
            gpio_toggle_pin(USB_MUX_SELECT_PIN);
            usb_mux_defers = 0;
            if (usb_mux_interval_ms + USB_MUX_SWAP_STEP_MS <= USB_MUX_SWAP_MAX_INTERVAL_MS) {
                usb_mux_interval_ms += USB_MUX_SWAP_STEP_MS;
            } else {
                usb_mux_interval_ms = USB_MUX_SWAP_MAX_INTERVAL_MS;
            }
        }
    }

    chVTSetI(vtp, TIME_MS2I(usb_mux_interval_ms), usb_mux_swap_cb, NULL);

    chSysUnlockFromISR();
}

void keyboard_pre_init_kb(void) {
    gpio_set_pin_output(USB_MUX_SELECT_PIN);
    gpio_write_pin_low(USB_MUX_SELECT_PIN);

    chVTObjectInit(&usb_mux_timer);
    chVTSet(&usb_mux_timer, TIME_MS2I(USB_MUX_SWAP_INTERVAL_MS), usb_mux_swap_cb, NULL);

    keyboard_pre_init_user();
}
