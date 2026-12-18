// Copyright 2026 Andreas Hirschauer
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET

// RGB Matrix filters unchanged frames before calling the WS2812 driver.
#define WS2812_LED_COUNT RGB_MATRIX_LED_COUNT

// SSD1306 128x32 on I2C0 (GP0 SDA / GP1 SCL).
#define I2C_DRIVER I2CD0
#define I2C1_SDA_PIN GP0
#define I2C1_SCL_PIN GP1
#define OLED_TIMEOUT 10000
#define RGB_MATRIX_MODE_NAME_ENABLE
