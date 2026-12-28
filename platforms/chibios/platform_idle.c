// Copyright 2026 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include <ch.h>

#include "platform_idle.h"
#include "util.h"

#if defined(MCU_MIMXRT1062)
#    error "POWER_SAVING_ENABLE is not supported on the MIMXRT1062: it hangs when the idle thread sleeps"
#endif

#if defined(PORT_RISCV_ENABLE_WFI_IDLE) && (PORT_RISCV_ENABLE_WFI_IDLE != TRUE)
#    error "POWER_SAVING_ENABLE is not supported on the GD32VF103: the idle thread of its ChibiOS port never sleeps"
#endif

uint32_t platform_idle_ticks(void) {
    return (uint32_t)chVTGetSystemTimeX();
}

uint32_t platform_idle_ticks_since(uint32_t since) {
    return (uint32_t)chTimeDiffX((systime_t)since, chVTGetSystemTimeX());
}

uint32_t platform_idle_us_to_ticks(uint32_t us) {
    uint32_t ticks = (uint32_t)((uint64_t)us * CH_CFG_ST_FREQUENCY / 1000000);
    return MAX(ticks, 1);
}

// The idle thread of the kernel puts the core to sleep meanwhile
void platform_idle_wait(uint32_t ticks) {
    chThdSleep((sysinterval_t)ticks);
}
