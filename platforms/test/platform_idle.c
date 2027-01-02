// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include "platform_idle_mock.h"

void advance_time(uint32_t ms);

static uint32_t current_ticks = 0;
static uint32_t ms_fraction   = 0;
static uint32_t wait_count    = 0;
static uint32_t last_wait     = 0;

void mock_idle_advance_ticks(uint32_t ticks) {
    current_ticks += ticks;
    ms_fraction += ticks;
    advance_time(ms_fraction / MOCK_IDLE_TICKS_PER_MS);
    ms_fraction %= MOCK_IDLE_TICKS_PER_MS;
}

void mock_idle_set_ticks(uint32_t ticks) {
    current_ticks = ticks;
}

uint32_t mock_idle_wait_count(void) {
    return wait_count;
}

uint32_t mock_idle_last_wait(void) {
    return last_wait;
}

uint32_t platform_idle_ticks(void) {
    return current_ticks;
}

uint32_t platform_idle_ticks_since(uint32_t since) {
    return current_ticks - since;
}

uint32_t platform_idle_us_to_ticks(uint32_t us) {
    uint32_t ticks = us * MOCK_IDLE_TICKS_PER_MS / 1000;
    return ticks > 0 ? ticks : 1;
}

void platform_idle_wait(uint32_t ticks) {
    wait_count++;
    last_wait = ticks;
    mock_idle_advance_ticks(ticks);
}
