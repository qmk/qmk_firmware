// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include_next <board.h>

#undef AT32F415RC
#define AT32F415KB

// Initialise GPIOC and GPIOF on the smaller packages as well
#define AT32_HAS_GPIOC TRUE
#define AT32_HAS_GPIOF TRUE
