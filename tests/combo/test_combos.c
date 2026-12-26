// Copyright 2023 Stefan Kerkmann (@KarlK90)
// Copyright 2023 @filterpaper
// Copyright 2023 Nick Brassel (@tzarc)
// SPDX-License-Identifier: GPL-2.0-or-later
#include "quantum.h"

enum combos { modtest, osmshift, single_key, early_release };

uint16_t const modtest_combo[]       = {KC_Y, KC_U, COMBO_END};
uint16_t const osmshift_combo[]      = {KC_Z, KC_X, COMBO_END};
uint16_t const single_key_combo[]    = {KC_A, COMBO_END};
uint16_t const early_release_combo[] = {KC_C, KC_D, COMBO_END};

// clang-format off
combo_t key_combos[] = {
    [modtest]  = COMBO(modtest_combo, RSFT_T(KC_SPACE)),
    [osmshift] = COMBO(osmshift_combo, OSM(MOD_LSFT)),
    [single_key] = COMBO(single_key_combo, KC_B),
    [early_release] = COMBO(early_release_combo, KC_E),
};
// clang-format on

bool process_combo_key_release(uint16_t combo_index, combo_t *combo, uint8_t key_index, uint16_t keycode) {
    return combo_index == early_release && keycode == KC_C;
}
