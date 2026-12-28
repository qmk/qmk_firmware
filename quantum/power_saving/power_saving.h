// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <stdbool.h>

/* The time from the start of one pass of the main loop to the next, in
 * microseconds, while the keyboard saves power. By default the matrix is scanned
 * once per poll by the computer. With slow polling it is scanned every 2 ms,
 * because debouncing, encoders and short key presses need more scans than that,
 * and a longer sleep saves little. */
#ifndef POWER_SAVING_SCAN_INTERVAL_US
#    if !defined(USB_POLLING_INTERVAL_MS) || USB_POLLING_INTERVAL_MS < 2
#        define POWER_SAVING_SCAN_INTERVAL_US 1000
#    elif defined(POINTING_DEVICE_ENABLE) && defined(SPLIT_POINTING_ENABLE)
#        define POWER_SAVING_SCAN_INTERVAL_US 1000
#    else
#        define POWER_SAVING_SCAN_INTERVAL_US 2000
#    endif
#endif

/* The time without any input, in milliseconds, after which the keyboard starts
 * to save power. With zero it always does, also while keys are held. */
#ifndef POWER_SAVING_IDLE_DELAY
#    define POWER_SAVING_IDLE_DELAY 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** \brief Sleeps until the next pass of the main loop is due
 *
 * Called at the end of every pass of the main loop.
 */
void power_saving_task(void);

/** \brief Whether the main loop may sleep now, for keyboard and user code */
bool power_saving_allowed_kb(void);
bool power_saving_allowed_user(void);

#ifdef __cplusplus
}
#endif
