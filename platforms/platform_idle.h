// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * What the power saving feature needs from a platform. The unit of time is the
 * system tick of the platform, which can be much finer than a millisecond.
 */

/** \brief The current time in ticks; the counter wraps around */
uint32_t platform_idle_ticks(void);

/** \brief The number of ticks since an earlier value of platform_idle_ticks() */
uint32_t platform_idle_ticks_since(uint32_t since);

/** \brief Converts microseconds to ticks, rounding down, but not to less than one
 *
 * So the main loop is not slower than the rate it was asked for, unless the
 * interval is as short as one or two ticks.
 */
uint32_t platform_idle_us_to_ticks(uint32_t us);

/** \brief Lets the MCU sleep for a number of ticks */
void platform_idle_wait(uint32_t ticks);

#ifdef __cplusplus
}
#endif
