// Copyright 2026 Igor Klochko
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

void ducky_enter_bootloader(void) __attribute__((noreturn));
void ducky_watchdog_feed(void);
void ducky_mark_healthy(void);
void ducky_clear_failed_boots(void);
