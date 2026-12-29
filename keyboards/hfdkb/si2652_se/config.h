/* Copyright (C) 2022 Westberry Technology (ChangZhou) Corp., Ltd
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#ifdef MULTIMODE_ENABLE
#    define MM_BT_HOST1_NAME "HI75 QMK BT1"
#    define MM_BT_HOST2_NAME "HI75 QMK BT2"
#    define MM_BT_HOST3_NAME "HI75 QMK BT3"

// Indicate index of mm device
#    define MM_BLINK_HOST1_INDEX 14
#    define MM_BLINK_HOST2_INDEX 15
#    define MM_BLINK_HOST3_INDEX 16
#    define MM_BLINK_2G4_INDEX 13
#    define MM_BLINK_USB_INDEX 17

// Multi mode used pins
#    define MM_CABLE_PIN B9
#    define MM_CHARGE_PIN B8
#    define MM_BT_MODE_PIN B10
#    define MM_2G4_MODE_PIN B11

// Indicate color of mm device
#    define MM_BLINK_HOST1_COLOR RGB_BLUE // Host1 color
#    define MM_BLINK_HOST2_COLOR RGB_BLUE // Host2 color
#    define MM_BLINK_HOST3_COLOR RGB_BLUE // Host3 color
#    define MM_BLINK_2G4_COLOR RGB_CYAN   // 2.4G color
#    define MM_BLINK_USB_COLOR RGB_WHITE  // USB color

#    define BAT_LEVEL_DISPLAY_INDEX {14, 15, 16, 17, 18, 19, 20, 21, 22, 23} // Battery level indicator

#    define USB_SUSPEND_CHECK_ENABLE
#    define USBLINK_Status gpio_read_pin(MM_CABLE_PIN)
#    define CHARGE_Status gpio_read_pin(MM_CHARGE_PIN)
#    define KEY_NUM 6
#endif

// Win lock indicator
#define LED_WIN_LOCK_PIN C10
// Num lock indicator
#define NUM_LOCK_LED_INDEX 33

#define KEYBOARD_MAIN_LED_NUM 82
#define LOW_PWR_LED_INDEX 77

#define BLED_INDEX {82, 83}
#define SLED_INDEX {81}

//win/mac/and/ios system switch
#define LED_Q_INDEX 29
#define LED_W_INDEX 30
#define LED_E_INDEX 31
#define LED_R_INDEX 32

/* SPI Config for spi flash*/
#define SPI_DRIVER SPIDQ
#define SPI_SCK_PIN B3
#define SPI_MOSI_PIN B5
#define SPI_MISO_PIN B4
#define SPI_MOSI_PAL_MODE 5

#define EXTERNAL_FLASH_SPI_SLAVE_SELECT_PIN C12

/* I2C Config for LED Driver */
#define SNLED27351_I2C_ADDRESS_1 SNLED27351_I2C_ADDRESS_GND
#define SNLED27351_I2C_ADDRESS_2 SNLED27351_I2C_ADDRESS_VDDIO
#define I2C1_OPMODE OPMODE_I2C
#define I2C1_CLOCK_SPEED 400000

// RGB Matrix Config
#define RGB_MATRIX_SHUTDOWN_PIN A15

// Encoder Config
#define RGB_TRIGGER_ON_KEYDOWN //按下触发
#define ENCODER_DEFAULT_POS 0x0
// #define ENCODER_DIRECTION_FLIP

// #define DEBUG_MATRIX_SCAN_RATE

// #define RGB_MATRIX_LED_FLUSH_LIMIT 32

#define MATRIX_UNSELECT_DRIVE_HIGH

#define NKRO_DEFAULT_ON true

#define LED_INDICATOR_UNDER_SRGB

// #define VIA_INSECURE
