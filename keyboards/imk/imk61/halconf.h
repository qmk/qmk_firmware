// Copyright 2026 IMK studio
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#undef HAL_USE_PWM
#define HAL_USE_PWM TRUE

#undef HAL_USE_PAL
#define HAL_USE_PAL TRUE

#include_next <halconf.h>

