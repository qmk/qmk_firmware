// Copyright 2022 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#define CH_CFG_ST_TIMEDELTA 0

#if defined(POWER_SAVING_ENABLE) && !defined(CH_CFG_ST_FREQUENCY)
// The periodic tick would wake the core every 10us at the default frequency
#    define CH_CFG_ST_FREQUENCY 1000
#endif

#include_next <chconf.h>
