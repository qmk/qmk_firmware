// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include_next <board.h>

#undef AT32F402RC
#define AT32F402KB

#undef AT32_HEXTCLK
#define AT32_HEXTCLK 8000000U

// Initialise GPIOC and GPIOD on the smaller packages as well
#define AT32_HAS_GPIOC TRUE
#define AT32_HAS_GPIOD TRUE
