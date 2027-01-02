// Copyright 2026 Mansur Akhmadi (@mansur-akhmadi)
// SPDX-License-Identifier: GPL-2.0-or-later

#include "quantum.h"

const key_override_t a_override = ko_make_basic(MOD_MASK_SHIFT, KC_A, KC_B);

const key_override_t *key_overrides[] = {&a_override};
