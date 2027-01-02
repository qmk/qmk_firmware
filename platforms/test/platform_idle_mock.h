// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "platform_idle.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Ten ticks are one millisecond in the unit tests. */
#define MOCK_IDLE_TICKS_PER_MS 10

/** \brief Lets time pass without a wait, as the work of a pass does */
void mock_idle_advance_ticks(uint32_t ticks);

/** \brief Sets the tick counter, for tests of its wrap around */
void mock_idle_set_ticks(uint32_t ticks);

/** \brief The number of calls of platform_idle_wait() so far */
uint32_t mock_idle_wait_count(void);

/** \brief The number of ticks the last call of platform_idle_wait() asked for */
uint32_t mock_idle_last_wait(void);

#ifdef __cplusplus
}
#endif
