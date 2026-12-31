// Copyright 2022 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include <ch.h>
#include <hal.h>
#include "hardware_id.h"

__attribute__((weak)) hardware_id_t get_hardware_id(void) {
    hardware_id_t id = {0};
#if defined(RP2040)
    // Forward declare as including "hardware/flash.h" here causes more issues...
    void flash_get_unique_id(uint8_t *);

    flash_get_unique_id((uint8_t *)&id);
#elif defined(K20x) || defined(K60x) || defined(MK66F18)
    id.data[0] = SIM->UIDH;
    id.data[1] = SIM->UIDMH;
    id.data[2] = SIM->UIDML;
    id.data[3] = SIM->UIDL;
#elif defined(KL2x)
    id.data[0] = SIM->UIDMH;
    id.data[1] = SIM->UIDML;
    id.data[2] = SIM->UIDL;
#elif defined(UID_BASE)
    id.data[0] = (uint32_t)(*((uint32_t *)UID_BASE));
    id.data[1] = (uint32_t)(*((uint32_t *)(UID_BASE + 4)));
    id.data[2] = (uint32_t)(*((uint32_t *)(UID_BASE + 8)));
#endif
    return id;
}
