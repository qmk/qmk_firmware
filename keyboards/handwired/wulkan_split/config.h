#pragma once

// #include "config_common.h"

/* USB Device descriptor parameter */
#define VENDOR_ID       0xFEED
#define PRODUCT_ID      0x6060
#define DEVICE_VER      0x0001
#define MANUFACTURER    WulkanSplit
#define PRODUCT         Handwired48Keys
#define DESCRIPTION     A compact ortholinear handwired split keyboard

// #define MASTER_LEFT
#define MASTER_RIGHT
#define USE_I2C
#define FORCED_SYNC_THROTTLE_MS 100
#define SPLIT_MAX_CONNECTION_ERRORS 10
#define SPLIT_CONNECTION_CHECK_TIMEOUT 500
// #define SPLIT_USB_DETECT
// #define SPLIT_USB_TIMEOUT 2000
// #define SPLIT_USB_TIMEOUT_POLL 10
// #define SPLIT_WATCHDOG_ENABLE
// #define SPLIT_WATCHDOG_TIMEOUT 3000
// #define EE_HANDS
#define FLIP_HALF

/* key matrix size */
#define MATRIX_ROWS 10
#define MATRIX_COLS 6

// top to bottom (with keyboard facing you)
#define MATRIX_ROW_PINS { F4, F5, F6, F7, B6 }
// #define MATRIX_ROW_PINS { D21, D20, D19, D18, D10 }
// left to right (with keyboard facing you)
#define MATRIX_COL_PINS { B5, B4, E6, D7, C6, D4 }
// #define MATRIX_COL_PINS_RIGHT { D4, C6, D7, E6, B4, B5 }
// #define MATRIX_COL_PINS_RIGHT { B5, B4, E6, D7, C6, D4 }

// #define MATRIX_COL_PINS { D4, C6, D7, E6, B4, B5 }
// #define MATRIX_COL_PINS { D4, D12, D6, D7, D8, D9 }

// #define MATRIX_COL_PINS_RIGHT { B5, B4, E6, D7, C6, D4 }

#define DIODE_DIRECTION COL2ROW

/* Debounce reduces chatter (unintended double-presses) - set 0 if debouncing is not needed */
#define DEBOUNCE 5

// #define COMBO_TERM 200
// #define COMBO_COUNT 3

#define FORCE_NKRO
