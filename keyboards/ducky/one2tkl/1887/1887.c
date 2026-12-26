// Copyright 2026 Igor Klochko
// SPDX-License-Identifier: GPL-2.0-or-later
#include "quantum.h"
#include "usb_device_state.h"
#include "ducky_iap.h"
#include "lock_leds.h"

// The DIP switches are wired into the last matrix column. They must not count as held keys, or a
// switch that is on would keep waking the host.
const matrix_row_t matrix_mask[MATRIX_ROWS] = {[0 ... MATRIX_ROWS - 1] = 0x7FFF};

void bootloader_jump(void) {
    ducky_enter_bootloader();
}

void mcu_reset(void) {
    __disable_irq();
    ducky_clear_failed_boots(); // a requested reset is not a failed boot
    NVIC_SystemReset();
}

// There is no crystal: the internal oscillator is trimmed against USB start-of-frame while the bus
// is active (stock values).
void notify_usb_device_state_change_kb(struct usb_device_state state) {
    if (state.configure_state == USB_DEVICE_STATE_SUSPEND) {
        CKCU->HSICR = (CKCU->HSICR & ~0xFFu) | 0x11;
    } else {
        CKCU->HSICR = (CKCU->HSICR & ~0x30u) | 0x23;
    }
    notify_usb_device_state_change_user(state);
}

bool led_update_kb(led_t led_state) {
    if (led_update_user(led_state)) {
        lock_leds_set(led_state.caps_lock, led_state.scroll_lock);
    }
    return true;
}

static void iap_task(void) {
    static uint32_t last_healthy = 0;
    ducky_watchdog_feed();
    if (timer_elapsed32(last_healthy) >= 5000) {
        last_healthy = timer_read32();
        ducky_mark_healthy();
    }
}

void housekeeping_task_kb(void) {
    iap_task();
    // Started here, not on the wakeup event: that event can be skipped while USB is connecting.
    if (usb_device_state_get_configure_state() == USB_DEVICE_STATE_CONFIGURED) {
        lock_leds_start(); // no effect if already running
    }
    housekeeping_task_user();
}

// The main loop does not run while the host is asleep, so feed the watchdog here too.
void suspend_power_down_kb(void) {
    iap_task();
    lock_leds_stop();
    suspend_power_down_user();
}
