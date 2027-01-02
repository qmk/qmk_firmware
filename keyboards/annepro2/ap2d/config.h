/*
 * Copyright 2026 BHE
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 */

#pragma once

#include "pin_defs.h"

#define LINE_BT_UART_TX A4 // Master TX, BLE RX
#define LINE_BT_UART_RX A5 // Master RX, BLE TX

/*
 * AP2D KEY 3.08 writes 0x0000FAB2 to the final word of its 16 KiB RAM
 * before resetting into IAP.
 */
#define ANNEPRO2_IAP_MAGIC_LOCATION 0x20003ffc

/* AP2D always ships with the BLE 2.13 transport. */
#define ANNEPRO2_BLE_PROFILE ANNEPRO2_BLE_PROFILE_AP2D_213

#define PERMISSIVE_HOLD

// Hardware timer for wait_us(), see c18/config.h
#define WAIT_US_TIMER GPTD_BFTM0

// External SPI flash configuration retained from the HT32F52352 platform.
#define SPI_DRIVER SPID1
#define SPI_SCK_PIN A0
#define SPI_MOSI_PIN A1
#define SPI_MISO_PIN A2

#define EXTERNAL_FLASH_SPI_SLAVE_SELECT_PIN A3
#define EXTERNAL_FLASH_SPI_CLOCK_DIVISOR 16
#define EXTERNAL_FLASH_PAGE_SIZE 256
#define EXTERNAL_FLASH_SECTOR_SIZE 4096
#define EXTERNAL_FLASH_BLOCK_SIZE 4096
#define EXTERNAL_FLASH_SIZE (256 * 1024)

// Board supplies, driven high by the official firmware while it is running
#define AP2D_LED_POWER_PIN B13
#define AP2D_AUX_POWER_PINS {B0, B14}

#define AP2D_BATTERY_PIN C9

// RGB controller on SPI0
#define AP2D_RGB_SCK_PIN B3
#define AP2D_RGB_MOSI_PIN B4
#define AP2D_RGB_MISO_PIN B5
#define AP2D_RGB_CS_PIN B2
#define AP2D_RGB_ENABLE_PIN D3

// LED current limit, 0-255. The official firmware allows 255.
#ifndef AP2D_RGB_GLOBAL_CURRENT
#    define AP2D_RGB_GLOBAL_CURRENT 150
#endif
