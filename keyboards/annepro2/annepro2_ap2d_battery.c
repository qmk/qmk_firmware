/* Copyright 2026 pleban21 (@pleban21)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 */

/* Battery gauge of the Anne Pro 2D: half of the cell voltage on PC9 (ADC channel 11). */

#include "annepro2_ap2d.h"

#define AP2D_ADC_REG(offset) (*(volatile uint32_t *)(ADC_BASE + (offset)))
#define AP2D_ADC_CR AP2D_ADC_REG(0x00)
#define AP2D_ADC_LST0 AP2D_ADC_REG(0x04)
#define AP2D_ADC_DR0 AP2D_ADC_REG(0x30)
#define AP2D_ADC_TCR AP2D_ADC_REG(0x70)
#define AP2D_ADC_TSR AP2D_ADC_REG(0x74)
#define AP2D_ADC_IER AP2D_ADC_REG(0x80)
#define AP2D_ADC_ISR AP2D_ADC_REG(0x88)
#define AP2D_ADC_ICLR AP2D_ADC_REG(0x8C)
#define AP2D_ADC_ENABLE (1U << 7)
#define AP2D_ADC_SINGLE_END (1U << 0)
#define AP2D_ADC_TIMEOUT 10000U
#define AP2D_BATTERY_CHANNEL 11
#define AP2D_BATTERY_SAMPLES 8

uint8_t ap2d_battery_percent(void) {
    /* Thresholds of the official firmware, 10 % per step. */
    static const uint16_t steps_mv[] = {3400, 3500, 3600, 3650, 3700, 3750, 3800, 3900, 4000, 4100};
    uint32_t              sum        = 0;
    uint8_t               percent    = 0;

    palSetLineMode(AP2D_BATTERY_PIN, PAL_MODE_HT32_AF(AFIO_ADC));
    CKCU->APBCFGR = (CKCU->APBCFGR & ~CKCU_APBCFGR_ADCDIV_MASK) | (6U << 16);
    CKCU->APBCCR1 |= CKCU_APBCCR1_ADCEN;

    /* One software-triggered conversion at a time, polled. */
    AP2D_ADC_CR   = AP2D_ADC_ENABLE;
    AP2D_ADC_LST0 = AP2D_BATTERY_CHANNEL;
    AP2D_ADC_TCR  = 1;
    AP2D_ADC_TSR  = 1U << 4;
    AP2D_ADC_IER  = AP2D_ADC_SINGLE_END;

    for (uint8_t i = 0; i < AP2D_BATTERY_SAMPLES; i++) {
        uint32_t timeout = AP2D_ADC_TIMEOUT;
        AP2D_ADC_ICLR     = AP2D_ADC_SINGLE_END;
        AP2D_ADC_TSR |= 1;
        while ((AP2D_ADC_ISR & AP2D_ADC_SINGLE_END) == 0 && --timeout) {
        }
        sum += AP2D_ADC_DR0 & 0xFFF;
    }

    AP2D_ADC_IER = 0;
    AP2D_ADC_CR  = 0;
    CKCU->APBCCR1 &= ~CKCU_APBCCR1_ADCEN;

    const uint32_t millivolts = sum * 6600 / (4095 * AP2D_BATTERY_SAMPLES);
    for (uint8_t i = 0; i < ARRAY_SIZE(steps_mv) && millivolts >= steps_mv[i]; i++) {
        percent += 10;
    }
    return percent;
}
