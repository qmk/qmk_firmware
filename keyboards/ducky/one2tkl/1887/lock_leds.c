// Copyright 2026 Igor Klochko
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Caps Lock and Scroll Lock LEDs of the Ducky One 2 TKL (non-backlit).
//
// Both hang off one 16-channel PWM LED driver, on channel 13, rows 4 (Caps) and 5 (Scroll).
// Its protocol resembles the MBI5042. Stock sends data for three chained drivers, but only one answers on this
// board. The sequences below follow stock firmware V1.00.07 (0x703c, 0x70e8, 0x345c).
// Stock scans 8 rows; a 1 ms timer here alternates between the two that are needed.
#include "lock_leds.h"
#include "ch.h"
#include "hal.h"

// Port A
#define CLK (1u << 14)
#define LE (1u << 15)
// Port C
#define SDI (1u << 12)
#define POWER_N (1u << 11)
#define GCLK (1u << 10)
#define ROWS_C ((1u << 15) | (1u << 14))
// Port B
#define SDO (1u << 0)
#define ROWS_B ((1u << 5) | (1u << 4) | (1u << 3) | (1u << 2))
// Port D
#define ROWS_D ((1u << 3) | (1u << 2))

#define LED_CHANNEL 13
#define ROW_CAPS (1u << 3)
#define ROW_SCROLL (1u << 2)
// Stock level 0x90 is 0x28a6 at 1/8 duty. Rows are on for 1/2 of the time here, so use a quarter.
#define LED_PWM 0x0A2A

#define HIGH(port, mask) palSetPort(port, mask)
#define LOW(port, mask) palClearPort(port, mask)

#define DRIVER_CONFIG 0xD2BC // stock, third word

static virtual_timer_t row_timer;
static bool            running;
static volatile bool   caps_on, scroll_on;

// Setup and hold time for the LED driver, at least 60 ns at 48 MHz. Stock uses 1-2 NOPs in places;
// the exact driver is unknown, so leave some margin.
static inline void nops(void) {
    __NOP();
    __NOP();
    __NOP();
}

static void delay_us(uint32_t us) {
    for (volatile uint32_t i = 0; i < us * 5; i++) {
    }
}

static void send_bits(uint32_t value, uint8_t count) {
    for (uint32_t bit = 1u << 15; count--; bit >>= 1) {
        LOW(IOPORTA, CLK);
        if (value & bit) {
            HIGH(IOPORTC, SDI);
        } else {
            LOW(IOPORTC, SDI);
        }
        nops();
        HIGH(IOPORTA, CLK);
        nops();
    }
}

// The number of clock edges while LE is high selects the driver command.
static void command(uint8_t clocks) {
    LOW(IOPORTA, LE);
    nops();
    HIGH(IOPORTA, LE);
    while (clocks--) {
        LOW(IOPORTA, CLK);
        nops();
        HIGH(IOPORTA, CLK);
        nops();
    }
    LOW(IOPORTA, LE);
}

#define CMD_LATCH 3
#define CMD_READ_CONFIG 5
#define CMD_ENABLE_CONFIG 15

static void write_config(void) {
    command(CMD_ENABLE_CONFIG);
    send_bits(DRIVER_CONFIG, 5);
    LOW(IOPORTA, CLK);
    HIGH(IOPORTA, LE); // high for the last 11 bits: write configuration
    send_bits(DRIVER_CONFIG << 5, 11);
    HIGH(IOPORTC, SDI);
    LOW(IOPORTA, LE);
    nops();
    HIGH(IOPORTA, LE);

    // Stock reads the configuration back here. The value is not needed, but keep the sequence.
    command(CMD_READ_CONFIG);
    for (uint8_t b = 0; b < 16; b++) {
        HIGH(IOPORTA, CLK);
        nops();
        LOW(IOPORTA, CLK);
        nops();
    }
    HIGH(IOPORTA, CLK);
}

static void write_frame(void) {
    for (int8_t ch = 15; ch >= 0; ch--) {
        uint16_t v = (ch == LED_CHANNEL) ? LED_PWM : 0;
        LOW(IOPORTA, LE);
        send_bits(v, 15);
        LOW(IOPORTA, CLK);
        HIGH(IOPORTA, LE); // high for the last bit: store this channel
        send_bits(v << 15, 1);
    }
    LOW(IOPORTA, LE);
    HIGH(IOPORTC, SDI);
}

static void rows_off(void) {
    LOW(IOPORTB, ROWS_B);
    LOW(IOPORTC, ROWS_C);
    LOW(IOPORTD, ROWS_D);
}

static void row_tick(virtual_timer_t *vt, void *arg) {
    static bool second;
    (void)arg;
    rows_off();
    delay_us(5);
    command(CMD_LATCH);
    second = !second;
    if (second ? scroll_on : caps_on) {
        HIGH(IOPORTB, second ? ROW_SCROLL : ROW_CAPS);
    }
    write_frame(); // shown by the next latch; stock resends it every time too
    chSysLockFromISR();
    chVTSetI(vt, TIME_MS2I(1), row_tick, NULL);
    chSysUnlockFromISR();
}

// Driver PWM clock: 48 MHz / 12 = 4 MHz on PC10 (GPTM1 channel 0), stock values.
static void gclk_start(void) {
    CKCU->APBCCR1 |= CKCU_APBCCR1_GPTM1EN;
    GPTM1->PSCR       = 0;
    GPTM1->CRR        = 11;
    GPTM1->CHnOCFR[0] = 7; // PWM mode 2
    GPTM1->CHnCCR[0]  = 5;
    GPTM1->CHPOLR &= ~1u;
    GPTM1->CHCTR |= 1;
    GPTM1->EVGR = 1u << 8; // load the values above
    GPTM1->CTR |= 1;
    palSetPadMode(IOPORTC, 10, PAL_MODE_OUTPUT_PUSHPULL | PAL_MODE_HT32_AF(4));
}

static void pins_idle(void) {
    // Everything low with the drivers unpowered, so nothing feeds them through their inputs.
    rows_off();
    LOW(IOPORTA, CLK | LE);
    LOW(IOPORTC, SDI | GCLK);
    HIGH(IOPORTC, POWER_N);
    palSetGroupMode(IOPORTA, CLK | LE, 0, PAL_MODE_OUTPUT_PUSHPULL | PAL_MODE_HT32_AF(0));
    palSetGroupMode(IOPORTB, ROWS_B, 0, PAL_MODE_OUTPUT_PUSHPULL | PAL_MODE_HT32_AF(0));
    palSetGroupMode(IOPORTB, SDO, 0, PAL_MODE_INPUT | PAL_MODE_HT32_AF(0));
    palSetGroupMode(IOPORTC, ROWS_C | SDI | POWER_N | GCLK, 0, PAL_MODE_OUTPUT_PUSHPULL | PAL_MODE_HT32_AF(0));
    palSetGroupMode(IOPORTD, ROWS_D, 0, PAL_MODE_OUTPUT_PUSHPULL | PAL_MODE_HT32_AF(0));
}

void lock_leds_start(void) {
    if (running) {
        return;
    }
    running = true;
    pins_idle();
    HIGH(IOPORTA, CLK); // before LE, or the drivers would see a one-clock command
    HIGH(IOPORTA, LE);
    HIGH(IOPORTC, SDI);
    delay_us(100);
    LOW(IOPORTC, POWER_N);
    delay_us(100);
    write_config();
    write_frame();
    command(CMD_LATCH);
    gclk_start();
    chVTObjectInit(&row_timer);
    chVTSet(&row_timer, TIME_MS2I(1), row_tick, NULL);
}

void lock_leds_stop(void) {
    if (!running) {
        return;
    }
    running = false;
    chVTReset(&row_timer);
    GPTM1->CTR &= ~1u;
    pins_idle();
}

void lock_leds_set(bool caps, bool scroll) {
    caps_on   = caps;
    scroll_on = scroll;
}
