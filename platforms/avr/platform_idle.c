// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include "platform_idle.h"
#include "timer.h"

/* The main loop does not sleep on AVR: the wait returns immediately. */

uint32_t platform_idle_ticks(void) {
    return timer_read32();
}

uint32_t platform_idle_ticks_since(uint32_t since) {
    return timer_read32() - since;
}

uint32_t platform_idle_us_to_ticks(uint32_t us) {
    return us < 1000 ? 1 : us / 1000;
}

void platform_idle_wait(uint32_t ticks) {}
