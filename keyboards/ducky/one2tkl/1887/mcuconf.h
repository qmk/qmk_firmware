// Copyright 2026 Igor Klochko
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "nvic.h"

#define HT32F52352_MCUCONF

// The stock firmware runs from the internal 8 MHz oscillator (HSI), PLL x6 = 48 MHz.
// HSI is trimmed against USB start-of-frame, see 1887.c.
#define HT32_CK_HSE_FREQUENCY 8000000UL // PLL reference (HSI is also 8 MHz)
#define HT32_CKCU_SW CKCU_GCCR_SW_PLL
#define HT32_PLL_USE_HSE FALSE
#define HT32_PLL_FBDIV 6
#define HT32_PLL_OTDIV 0
#define HT32_AHB_PRESCALER 1
#define HT32_USART_PRESCALER 1
#define HT32_USB_PRESCALER 1
#define HT32_ST_USE_HCLK TRUE

#define HT32_USB_USE_USB0 TRUE
#define HT32_USB_USB0_IRQ_PRIORITY 5
