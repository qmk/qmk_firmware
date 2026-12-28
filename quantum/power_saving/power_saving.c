// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include <stdint.h>

#include "power_saving.h"
#include "platform_idle.h"

#if POWER_SAVING_IDLE_DELAY > 0
#    include "keyboard.h"
#    include "matrix.h"
#endif

#if POWER_SAVING_SCAN_INTERVAL_US < 125 || POWER_SAVING_SCAN_INTERVAL_US > 100000
#    error "POWER_SAVING_SCAN_INTERVAL_US must be between 125 and 100000"
#endif

/* The halves would not always run at the same rate: movement of the secondary
 * half would be reported several times, or get lost. */
#if defined(POINTING_DEVICE_ENABLE) && defined(SPLIT_POINTING_ENABLE) && !defined(__AVR__) && POWER_SAVING_SCAN_INTERVAL_US > 1000
#    error "POWER_SAVING_SCAN_INTERVAL_US must not be more than 1000 with SPLIT_POINTING_ENABLE"
#endif

#ifdef BACKLIGHT_SOFTWARE
#    error "POWER_SAVING_ENABLE does not work with BACKLIGHT_DRIVER = software, which needs a main loop that never sleeps"
#endif

__attribute__((weak)) bool power_saving_allowed_user(void) {
    return true;
}

__attribute__((weak)) bool power_saving_allowed_kb(void) {
    return power_saving_allowed_user();
}

static bool keyboard_is_idle(void) {
#if POWER_SAVING_IDLE_DELAY > 0
    if (last_input_activity_elapsed() < POWER_SAVING_IDLE_DELAY) {
        return false;
    }
    // A key held down is no activity, but its release is about to come.
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        if (matrix_get_row(row) != 0) {
            return false;
        }
    }
#endif
    return true;
}

void power_saving_task(void) {
    static uint32_t pass_start = 0;

    if (keyboard_is_idle() && power_saving_allowed_kb()) {
        // Measured from the start of the pass, so that the time spent in it does
        // not add to the interval. A pass which took longer is not followed by
        // a wait.
        uint32_t interval = platform_idle_us_to_ticks(POWER_SAVING_SCAN_INTERVAL_US);
        uint32_t elapsed  = platform_idle_ticks_since(pass_start);
        if (elapsed < interval) {
            platform_idle_wait(interval - elapsed);
        }
    }

    pass_start = platform_idle_ticks();
}
