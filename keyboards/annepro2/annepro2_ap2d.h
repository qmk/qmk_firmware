/* Copyright 2026 pleban21 (@pleban21)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 */

#pragma once

#include "quantum.h"

/* PB13/PB14 reset to the HSE crystal function, so GPIO must be selected. */
#define AP2D_GPIO_OUTPUT (PAL_MODE_OUTPUT_PUSHPULL | PAL_MODE_HT32_AF(AFIO_GPIO))

void ap2d_rgb_power_down(void);
void ap2d_rgb_power_up(void);

/* Battery level in steps of 10 %. */
uint8_t ap2d_battery_percent(void);
