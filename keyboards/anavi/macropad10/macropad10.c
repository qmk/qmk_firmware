// Copyright 2022-2026 Leon Anavi <leon@anavi.org>
// SPDX-License-Identifier: GPL-2.0-or-later

#include "quantum.h"
#include "color.h"

// Keep this exact include order otherwise we run into naming conflicts
// between pico-sdk and rp2040.h which we don't control.
#include "hardware/clocks.h"
#include <hal.h>
#include "hardware/pio.h"

/* Onboard NeoPixel of the XIAO RP2040 (front LED): data on GP12, power on GP11 */
#define FRONT_LED_POWER_PIN GP11
#define FRONT_LED_DATA_PIN GP12

/* WS2812 PIO program, same timings as the vendor RP2040 driver (50 ns per
 * instruction at 20 MHz, T1H 900 ns, T1L 350 ns, T0H 350 ns, T0L 900 ns) */
#define FRONT_PIO_DELAY(delay, opcode) (((delay & 0xF) << 8U) | opcode)
#define FRONT_MAX(a, b) ((a) > (b) ? (a) : (b))
#define FRONT_CEILING(a, b) (((a) + (b) - 1) / (b))

#define FRONT_T1L (350 / 50)
#define FRONT_T1L_A (FRONT_MAX(FRONT_CEILING(FRONT_T1L, 2) - 1, 0))
#define FRONT_T1L_B (FRONT_MAX(FRONT_T1L / 2 - 1, 0))
#define FRONT_T0L (FRONT_MAX(900 / 50 - FRONT_T1L, 0))
#define FRONT_T0L_A (FRONT_MAX(FRONT_T0L - 1, 0))
#define FRONT_T0H (350 / 50)
#define FRONT_T0H_A (FRONT_MAX(FRONT_T0H - 1, 0))
#define FRONT_T1H (FRONT_MAX(900 / 50 - FRONT_T0H, 0))
#define FRONT_T1H_A (FRONT_MAX(FRONT_CEILING(FRONT_T1H, 2) - 1, 0))
#define FRONT_T1H_B (FRONT_MAX(FRONT_T1H / 2 - 1, 0))

static const uint16_t front_ws2812_program_instructions[] = {
    //     .wrap_target
    FRONT_PIO_DELAY(FRONT_T1L_A, 0x6021), //  0: out    x, 1            side 0
    FRONT_PIO_DELAY(FRONT_T1L_B, 0xa042), //  1: nop                    side 0
    FRONT_PIO_DELAY(FRONT_T0H_A, 0x1025), //  2: jmp    !x, 5           side 1
    FRONT_PIO_DELAY(FRONT_T1H_A, 0xb042), //  3: nop                    side 1
    FRONT_PIO_DELAY(FRONT_T1H_B, 0x1000), //  4: jmp    0               side 1
    FRONT_PIO_DELAY(FRONT_T0L_A, 0xa042), //  5: nop                    side 0
    //     .wrap
};

static const pio_program_t front_ws2812_program = {
    .instructions = front_ws2812_program_instructions,
    .length       = 6,
    .origin       = -1,
};

/* Use PIO1 so the vendor WS2812 driver on the underglow keeps PIO0 */
static PIO  front_pio = pio1;
static int  front_sm  = -1;
static uint front_offset;

static bool front_led_init(void) {
    /* Power up the onboard NeoPixel */
    gpio_set_pin_output(FRONT_LED_POWER_PIN);
    gpio_write_pin_high(FRONT_LED_POWER_PIN);

    hal_lld_peripheral_unreset(RESETS_ALLREG_PIO1);

    iomode_t data_pin_mode = PAL_RP_PAD_SLEWFAST | PAL_RP_GPIO_OE | PAL_MODE_ALTERNATE_PIO1;
    palSetLineMode(FRONT_LED_DATA_PIN, data_pin_mode);

    front_sm = pio_claim_unused_sm(front_pio, true);
    if (front_sm < 0) {
        return false;
    }
    front_offset = pio_add_program(front_pio, &front_ws2812_program);

    pio_sm_set_consecutive_pindirs(front_pio, front_sm, FRONT_LED_DATA_PIN, 1, true);

    pio_sm_config config = pio_get_default_sm_config();
    sm_config_set_wrap(&config, front_offset + 0, front_offset + 5);
    sm_config_set_sideset_pins(&config, FRONT_LED_DATA_PIN);
    sm_config_set_fifo_join(&config, PIO_FIFO_JOIN_TX);
    sm_config_set_sideset(&config, 1, false, false);
    sm_config_set_out_shift(&config, false, true, 24);
    sm_config_set_clkdiv(&config, clock_get_hz(clk_sys) / 20000000.0f);
    pio_sm_init(front_pio, front_sm, front_offset, &config);
    pio_sm_set_enabled(front_pio, front_sm, true);

    return true;
}

static void front_led_set_color(RGB color) {
    if (front_sm < 0) {
        return;
    }
    /* WS2812 wire order is GRB, most significant bit first */
    uint32_t word = ((uint32_t)color.g << 24) | ((uint32_t)color.r << 16) | ((uint32_t)color.b << 8);
    pio_sm_put_blocking(front_pio, front_sm, word);
}

void keyboard_post_init_kb(void) {
    front_led_init();
    keyboard_post_init_user();
}

void housekeeping_task_kb(void) {
    /* Rainbow animation on the front NeoPixel, like the KMK firmware */
    static uint8_t  hue  = 0;
    static uint16_t last = 0;

    if (front_sm >= 0 && timer_elapsed(last) >= 33) {
        last = timer_read();
        hue++;
        front_led_set_color(hsv_to_rgb((HSV){.h = hue, .s = 255, .v = 64}));
    }
}
