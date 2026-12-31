// Copyright 2026 Mansur Akhmadi (@mansur-akhmadi)
// SPDX-License-Identifier: GPL-2.0-or-later

#include "quantum.h"

// Shift + Backspace sends Delete.
const key_override_t delete_override = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL);
// Both match a tapped RCTL_T(KC_X). The one for the mod-tap keycode itself takes precedence, regardless of the order.
const key_override_t x_override       = ko_make_basic(MOD_MASK_SHIFT, KC_X, KC_Z);
const key_override_t mod_tap_override = ko_make_basic(MOD_MASK_SHIFT, RCTL_T(KC_X), KC_Y);
// No trigger key: Alt alone sends F13, also while other keys are pressed.
const key_override_t modifier_only_override = ko_make_with_layers_negmods_and_options(MOD_BIT_LALT, KC_NO, KC_F13, ~0, 0, ko_options_default | ko_option_no_unregister_on_other_key_down);

const key_override_t *key_overrides[] = {&delete_override, &x_override, &mod_tap_override, &modifier_only_override};
