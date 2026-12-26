// Copyright 2026 Igor Klochko
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Start-up next to the stock Holtek/Ducky IAP bootloader.
//
// The bootloader has no reset button or key of its own, and the SWD pads are only reachable by
// opening the case. A firmware that hangs early must therefore still find its way back, so this
// adds a watchdog, a failed-boot counter and an Esc check that do not depend on the rest of QMK.
// Register values marked "stock" were read from Ducky firmware V1.00.07.
#include <hal.h>
#include "chibios_config.h"
#include "gpio.h"
#include "util.h"
#include "ducky_iap.h"

#define REG32(a) (*(volatile uint32_t *)(a))

// Word shared with the bootloader.
#define BOOT_WORD REG32(0x20003FFC)
#define BOOT_WORD_RUN_APP 0x55AAFAF0u
#define BOOT_WORD_STAY 0x55AAFAF5u

// Failed-boot counter, in RAM reserved by the linker script. The bootloader uses
// 0x20003FEC-0x20003FFF.
#define FAIL_MAGIC_WORD REG32(0x20003FE0)
#define FAIL_COUNT_WORD REG32(0x20003FE4)
#define FAIL_MAGIC 0xD0C4B007u
#define FAIL_LIMIT 3u

// RSTCU APB peripheral reset register 1, bit 4 is the watchdog.
#define RSTCU_APB1 REG32(0x4008810C)
#define SCB_VTOR REG32(0xE000ED08)

#define WDT_FEED 0x5FA00001 // stock

extern uint32_t _vectors[];

void ducky_watchdog_feed(void) {
    WDT->CR = WDT_FEED;
}

// Busy wait, for use before the OS runs or with interrupts off.
static void spin_ms(uint32_t ms) {
    while (ms--) {
        for (volatile uint32_t i = 0; i < 4000; i++) {
        }
        ducky_watchdog_feed();
    }
}

static void watchdog_start(void) {
    CKCU->APBCCR1 |= CKCU_APBCCR1_WDTREN;
    RSTCU_APB1 = (1u << 4);
    while (RSTCU_APB1 & (1u << 4)) {
    }
    WDT->MR1 = 0x5FFF;     // stock
    WDT->MR0 = 0x0001A7D0; // stock: enabled, reset on underflow, about 2 s
    ducky_watchdog_feed();
}

void ducky_enter_bootloader(void) {
    __disable_irq();
    FAIL_COUNT_WORD = 0;
    BOOT_WORD       = BOOT_WORD_STAY;
    // Detach from USB long enough for the host to notice, as the stock firmware does.
    CKCU->AHBCCR |= CKCU_AHBCCR_USBEN;
    USB->CSR &= ~USBCSR_DPPUEN;
    spin_ms(20);
    __DSB();
    NVIC_SystemReset();
    while (1) {
    }
}

void ducky_clear_failed_boots(void) {
    FAIL_COUNT_WORD = 0;
}

// Call once the main loop has been running for a while.
void ducky_mark_healthy(void) {
    ducky_clear_failed_boots();
    // The stock main loop walks this word back towards "run app" in the same way.
    uint32_t w = BOOT_WORD;
    if (w > BOOT_WORD_RUN_APP && w <= BOOT_WORD_STAY) {
        BOOT_WORD = w - 1;
    }
}

void early_hardware_init_pre(void) {
    // First, so that any later hang ends in a reset.
    watchdog_start();

    // Count boots that never reach ducky_mark_healthy().
    if (FAIL_MAGIC_WORD != FAIL_MAGIC || FAIL_COUNT_WORD > FAIL_LIMIT) {
        FAIL_MAGIC_WORD = FAIL_MAGIC;
        FAIL_COUNT_WORD = 0;
    }
    if (++FAIL_COUNT_WORD > FAIL_LIMIT) {
        ducky_enter_bootloader();
    }

    // Drop anything the bootloader left enabled, then use our own vector table.
    SysTick->CTRL = 0;
    NVIC->ICER[0] = 0xFFFFFFFF;
    NVIC->ICPR[0] = 0xFFFFFFFF;
    SCB_VTOR      = (uint32_t)_vectors;
    __DSB();
    __ISB();
}

void board_init(void) {
    // Lock LED driver off (power enable is active low).
    palSetLine(C11);
    palSetLineMode(C11, PAL_MODE_OUTPUT_PUSHPULL | PAL_MODE_HT32_AF(0));

    // Matrix pins must be switched to GPIO: several, such as B10-B12, start with another function
    // and the gpio_*() helpers do not change it on this MCU.
    static const pin_t row_pins[] = MATRIX_ROW_PINS;
    static const pin_t col_pins[] = MATRIX_COL_PINS;
    for (uint8_t i = 0; i < ARRAY_SIZE(row_pins); i++) {
        palSetLineMode(row_pins[i], PAL_MODE_INPUT_PULLUP | PAL_MODE_HT32_AF(1));
    }
    for (uint8_t i = 0; i < ARRAY_SIZE(col_pins); i++) {
        palSetLineMode(col_pins[i], PAL_MODE_INPUT_PULLUP | PAL_MODE_HT32_AF(1));
    }

    // Hold Esc (column C13, row C4) while plugging in to enter the bootloader.
    palClearLine(C13);
    palSetLineMode(C13, PAL_MODE_OUTPUT_PUSHPULL | PAL_MODE_HT32_AF(1));
    spin_ms(5);
    bool held = true;
    for (uint8_t i = 0; i < 10; i++) {
        held &= palReadLine(C4) == PAL_LOW;
        spin_ms(1);
    }
    palSetLineMode(C13, PAL_MODE_INPUT_PULLUP | PAL_MODE_HT32_AF(1));
    spin_ms(1);
    if (held && palReadLine(C4) == PAL_HIGH) { // a row that is stuck low is not a key
        ducky_enter_bootloader();
    }
}
