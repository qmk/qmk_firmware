// Copyright 2024 @Filios92
// SPDX-License-Identifier: GPL-2.0-or-later
#include "quantum.h"

enum combos { alttab, esc, buffered, held_modifier };

uint16_t const alttab_combo[] = {KC_F, KC_G, COMBO_END};
uint16_t const esc_combo[]    = {KC_H, KC_J, COMBO_END};

uint16_t const buffered_combo[]      = {KC_C, KC_D, COMBO_END};
uint16_t const held_modifier_combo[] = {KC_F, KC_C, COMBO_END};

// clang-format off
combo_t key_combos[] = {
    [alttab]  = COMBO(alttab_combo, KC_NO),
    [esc]     = COMBO(esc_combo, KC_ESC),
    [buffered] = COMBO(buffered_combo, KC_E),
    [held_modifier] = COMBO(held_modifier_combo, KC_LEFT_ALT),
};
// clang-format on

void process_combo_event(uint16_t combo_index, bool pressed) {
    switch (combo_index) {
        case alttab:
            if (pressed) {
                register_mods(MOD_LALT);
                tap_code(KC_TAB);
            } else {
                unregister_mods(MOD_LALT);
            }
            break;
    }
}

bool process_combo_key_repress(uint16_t combo_index, combo_t *combo, uint8_t key_index, uint16_t keycode) {
    switch (combo_index) {
        case alttab:
            switch (keycode) {
                case KC_F:
                    tap_code16(S(KC_TAB));
                    return true;
                case KC_G:
                    tap_code(KC_TAB);
                    return true;
            }
    }
    return false;
}

bool process_combo_key_release(uint16_t combo_index, combo_t *combo, uint8_t key_index, uint16_t keycode) {
    return combo_index == held_modifier && keycode == KC_C;
}
