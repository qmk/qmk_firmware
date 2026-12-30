// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t  mode, state, leds, version, battery, status, power_event;
    bool     via_activity;
    uint32_t dropped, invalid;
} wd_status_t;
extern wd_status_t wd;
void               wd_tx(const uint8_t *bytes, uint8_t len);
void               wd_raw(uint8_t *bytes, uint8_t len);
void               wd_receive(uint8_t byte, uint32_t now);
void               wd_tick(uint32_t now);
void               wd_select(uint8_t mode, bool pair);
void               wd_report(uint8_t id, const uint8_t *data, uint8_t len);
void               wd_nkro(uint8_t mods, const uint8_t *bits, uint8_t len);
void               wd_command(uint8_t cmd);
bool               wd_empty(void);
bool               wd_receiving(uint32_t now);
void               wd_service(uint8_t index);
bool               wd_wakes(uint8_t mode, uint8_t reason);
uint8_t            wd_wait_activity(uint8_t mode);
