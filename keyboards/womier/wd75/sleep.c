// SPDX-License-Identifier: GPL-2.0-or-later
/* Low-power matrix wait. Keep ChibiOS clocks running until STOP is validated. */
#include QMK_KEYBOARD_H
#include "uart.h"

#include "radio.h"

bool wd_wakes(uint8_t mode, uint8_t reason) {
    if (mode == 2) {
        return reason == 3;
    }
    if (mode == 1) {
        return reason == 3 || reason == 5 || reason == 7;
    }
    return reason != 0 && reason != 2 && reason != 8;
}

static thread_reference_t sleeper;
static volatile uint8_t   cause;
static const pin_t        rows[] = MATRIX_ROW_PINS;
static const pin_t        cols[] = MATRIX_COL_PINS;

static void edge(void *arg) {
    uint8_t event = (uintptr_t)arg;
    if (!cause || event == 1) {
        cause = event;
    }
    chSysLockFromISR();
    chThdResumeI(&sleeper, MSG_OK);
    chSysUnlockFromISR();
}

/* ROW2COL normally leaves columns pulled up between scans. Pull all low */
/* during the wait so a press on any column is visible on a row. */
uint8_t wd_wait_activity(uint8_t mode) {
    if (mode) {
        chSysLock();
        cause = 0;
        palSetLineCallbackI(A3, edge, (void *)3);
        palEnableLineEventI(A3, PAL_EVENT_MODE_RISING_EDGE);
        if (!palReadLine(A3)) {
            chThdSuspendTimeoutS(&sleeper, TIME_MS2I(50));
        }
        palDisableLineEventI(A3);
        uint8_t reason = palReadLine(A3) ? 3 : cause;
        chSysUnlock();
        return reason;
    }
    for (int i = 0; i < MATRIX_COLS; i++) {
        gpio_write_pin_low(cols[i]);
        gpio_set_pin_output_open_drain(cols[i]);
    }
    wait_us(5);
    chSysLock();
    cause        = 0;
    bool pressed = false;
    for (int i = 0; i < MATRIX_ROWS; i++) {
        palSetLineCallbackI(rows[i], edge, (void *)1);
        palEnableLineEventI(rows[i], PAL_EVENT_MODE_BOTH_EDGES);
        pressed |= !palReadLine(rows[i]);
    }
    palSetLineCallbackI(A10, edge, (void *)2);
    palEnableLineEventI(A10, PAL_EVENT_MODE_FALLING_EDGE);
    if (!pressed) {
        chThdSuspendTimeoutS(&sleeper, TIME_MS2I(50));
    }
    palDisableLineEventI(A10);
    for (int i = 0; i < MATRIX_ROWS; i++) {
        palDisableLineEventI(rows[i]);
        pressed |= !palReadLine(rows[i]);
    }
    chSysUnlock();
    for (int i = 0; i < MATRIX_COLS; i++) {
        gpio_set_pin_input_high(cols[i]);
    }
    return pressed ? 1 : cause;
}
