// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later
#include "quantum.h"

void board_init(void) {
    // Disable JTAG, keeping SWD, to free B3 and B4 for the matrix
    IOMUX->REMAP |= IOMUX_REMAP_SWJTAG_MUX_JTAGDIS;
}
