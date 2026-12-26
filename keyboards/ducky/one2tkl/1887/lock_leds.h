// Copyright 2026 Igor Klochko
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include <stdbool.h>

void lock_leds_start(void);
void lock_leds_stop(void);
void lock_leds_set(bool caps, bool scroll);
